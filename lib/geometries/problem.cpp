#include "problem.h"
#include "parallel_manager.h"
#include "assembler.h"
#include "hybrid_parallel_assembler.h"
#include "../physics/fluid/fluid_element.h"
#include "../physics/fluid/fluid_material.h"

PROBLEM::PROBLEM()
{
    parallel_manager = nullptr;
}

PROBLEM::~PROBLEM()
{
    for (vector< integration_rules* >::iterator it = all_integ.begin() ; it != all_integ.end(); ++it)
        delete (*it);
    all_integ.clear();

    for (vector< shape_functions* >::iterator it = all_shapeFunctions.begin() ; it != all_shapeFunctions.end(); ++it)
        delete (*it);
    all_shapeFunctions.clear();

    for (vector< REF_ELEMENT* >::iterator it = all_ref_element.begin() ; it != all_ref_element.end(); ++it)
        delete (*it);
    all_ref_element.clear();

    for (list<BoundaryCondition*>::iterator it = BCs.begin() ; it != BCs.end(); ++it)
        delete (*it);
    BCs.clear();

    if (K) {delete K;}
    if (outputs) {delete outputs;}
    if (mesh) {delete mesh;}
}

void PROBLEM::set_physics_type(PHYSICS_TYPE phys)
{
    physics_type = phys;
    cout << "Physics type set to: ";
    switch(physics_type) {
        case PHYSICS_TYPE::SOLID_ELASTICITY:
            cout << "SOLID ELASTICITY" << endl;
            break;
        case PHYSICS_TYPE::FLUID_STOKES:
            cout << "FLUID STOKES" << endl;
            break;
        case PHYSICS_TYPE::FLUID_NAVIER_STOKES:
            cout << "FLUID NAVIER-STOKES (STEADY)" << endl;
            break;
        case PHYSICS_TYPE::FLUID_UNSTEADY_NS:
            cout << "FLUID NAVIER-STOKES (UNSTEADY)" << endl;
            break;
        case PHYSICS_TYPE::THERMAL:
            cout << "THERMAL" << endl;
            break;
        default:
            cout << "UNKNOWN" << endl;
    }
}

void PROBLEM::set_element_type(ELEMENT_TYPE elem)
{
    element_type = elem;
    if (!validate_element_physics()) {
        cout << "WARNING: Selected element may not be optimal for this physics type!" << endl;
        cout << "Recommended element: ";
        element_selector.suggest_element(physics_type);
    }
}

PHYSICS_TYPE PROBLEM::get_physics_type_from_phyelem(const string& phyelem_name)
{
    // Map phyElem string to PHYSICS_TYPE automatically
    if (phyelem_name == "stokes" || phyelem_name == "stokes_p2p1") {
        return PHYSICS_TYPE::FLUID_STOKES;
    } else if (phyelem_name == "navier_stokes") {
        return PHYSICS_TYPE::FLUID_NAVIER_STOKES;
    } else if (phyelem_name == "ns_unsteady" || phyelem_name == "unsteady_ns") {
        return PHYSICS_TYPE::FLUID_UNSTEADY_NS;
    } else if (phyelem_name == "thermal") {
        return PHYSICS_TYPE::THERMAL;
    } else if (phyelem_name == "solid") {
        return PHYSICS_TYPE::SOLID_ELASTICITY;
    } else {
        // Default fallback
        cout << "WARNING: Unknown physics element type '" << phyelem_name << "'. Using default." << endl;
        return PHYSICS_TYPE::CUSTOM;
    }
}

void PROBLEM::suggest_best_element()
{
    cout << "\nSuggesting best element for physics type..." << endl;
    element_type = element_selector.suggest_element(physics_type);
    cout << "Best element selected." << endl;
}

void PROBLEM::print_element_options()
{
    cout << "\n============================================" << endl;
    cout << "Available elements for this physics type:" << endl;
    cout << "============================================" << endl;
    element_selector.set_physics(physics_type);
    element_selector.print_available_elements();
    cout << "============================================\n" << endl;
}

bool PROBLEM::validate_element_physics()
{
    element_selector.set_physics(physics_type);
    element_selector.set_element_type(element_type);
    return element_selector.is_element_suitable();
}

void PROBLEM::createBCs(Parser *parser)
{
    // lire le parser avec le noms des BC à créer + donner le type de dof aux elements
    // BC.associateBoundaryElements(mesh);
    cout << endl << "Boundary Conditions creation section " << endl;
    vector<pair<string, vector<string>>>* bcs = parser->get_bcs();
    for (auto& bcEntry : *bcs) {
        string bcName = bcEntry.first;
        cout << "  **Creating "<< bcName << " type boundary condition " << endl;
        BoundaryCondition *bc;
        bc=Create_Object(BoundaryCondition, bcName);
        vector<string> inputData = bcEntry.second;
        bc->setInputs(&inputData);
        bc->associateBoundaryElements(mesh);
        BCs.push_back(bc);
    }
}

void PROBLEM::setOutput(Parser *parser)
{
    string output = parser->get_info("output");
    if (output == "vtu")
    {
        outputs=Create_Object(Outputs, "VTU");
        // Set the output file path
        try {
            string filePath = parser->get_info("fileOutput");
            if (filePath != "NULL" && !filePath.empty()) {
                outputs->setFilePath(filePath);
                cout << "Output file set to: " << filePath << endl;
            }
        } catch (...) {
            cout << "WARNING: Unable to get output file path from parser" << endl;
        }
    }
    else
    {
        throw invalid_argument( "output file is unknown" + output );
    }
}

void PROBLEM::make_geometry()
{
    // Detect spatial dimension from mesh
    int sdim = mesh->get_node(0)->dim();  // 2 or 3
    cout << "Spatial dimension: " << sdim << "D" << endl;

    // Integration rule / shape function IDs follow the convention:
    //   integration_rules: 1D=1, 2D=2, 3D=3
    //   shape_functions:   P1_1d=11, P1_2d=12, P1_3d=13, P2_1d=21, P2_2d=22
    int integ_vol_id  = sdim;            // 2 or 3
    int sf_P1_vol_id  = 10 + sdim;       // 12 or 13
    int integ_bnd_id  = sdim - 1;        // 1 or 2
    int sf_P1_bnd_id  = 10 + sdim - 1;   // 11 or 12

    // Number of nodes for P2 elements:
    //   2D: TRI6=6    3D: TET10=10
    int n_nodes_P2 = (sdim == 2) ? 6 : 10;

    // P2 shape function ID (22 for 2D — P2 3D not implemented yet)
    int sf_P2_vol_id = (sdim == 2) ? 22 : -1;
    int sf_P2_bnd_id = (sdim == 2) ? 21 : 22;  // boundary P2: 1D→21, 2D→22

    // --- P1 volume ref element ---
    integration_rules* integrator_P1 = Create_Object(integration_rules, IDconst(integ_vol_id));
    all_integ.push_back(integrator_P1);
    integrator_P1->activate_rule(integration::order::P2);

    shape_functions* sF_P1 = Create_Object(shape_functions, IDconst(sf_P1_vol_id));
    all_shapeFunctions.push_back(sF_P1);

    REF_ELEMENT *ref_elem_P1 = new REF_ELEMENT;
    all_ref_element.push_back(ref_elem_P1);
    ref_elem_P1->set_integration_rule(integrator_P1);
    ref_elem_P1->set_shape_functions(sF_P1);
    ref_elem_P1->init();

    // --- P2 volume ref element (if available) ---
    REF_ELEMENT *ref_elem_P2 = nullptr;
    REF_ELEMENT *ref_elem_P1_on_P2GP = nullptr;
    integration_rules* integrator_P2 = nullptr;

    if (sf_P2_vol_id > 0) {
        integrator_P2 = Create_Object(integration_rules, IDconst(integ_vol_id));
        all_integ.push_back(integrator_P2);
        integrator_P2->activate_rule(integration::order::P3);

        shape_functions* sF_P2 = Create_Object(shape_functions, IDconst(sf_P2_vol_id));
        all_shapeFunctions.push_back(sF_P2);

        ref_elem_P2 = new REF_ELEMENT;
        all_ref_element.push_back(ref_elem_P2);
        ref_elem_P2->set_integration_rule(integrator_P2);
        ref_elem_P2->set_shape_functions(sF_P2);
        ref_elem_P2->init();

        // P1 shapes evaluated at P2 Gauss points (for P2/P1 Taylor-Hood pressure)
        ref_elem_P1_on_P2GP = new REF_ELEMENT;
        all_ref_element.push_back(ref_elem_P1_on_P2GP);
        ref_elem_P1_on_P2GP->set_integration_rule(integrator_P2);
        ref_elem_P1_on_P2GP->set_shape_functions(sF_P1);
        ref_elem_P1_on_P2GP->init();
    }

    // --- Assign volume ref elements to elements ---
    for (int ielem = 0; ielem < mesh->nb_elements(); ielem++) {
        ELEMENT *elem = mesh->get_element(ielem);
        if (elem->nb_nodes() == n_nodes_P2 && ref_elem_P2) {
            elem->set_ref_element(ref_elem_P2);
            elem->set_pressure_ref_element(ref_elem_P1_on_P2GP);
        } else {
            elem->set_ref_element(ref_elem_P1);
        }
    }

    // --- Boundary ref elements (dimension sdim-1) ---
    // P1 boundary
    integration_rules* integrator_bnd_P1 = Create_Object(integration_rules, IDconst(integ_bnd_id));
    all_integ.push_back(integrator_bnd_P1);
    integrator_bnd_P1->activate_rule(integration::order::P2);

    shape_functions* sF_bnd_P1 = Create_Object(shape_functions, IDconst(sf_P1_bnd_id));
    all_shapeFunctions.push_back(sF_bnd_P1);

    REF_ELEMENT *ref_elem_bnd_P1 = new REF_ELEMENT;
    all_ref_element.push_back(ref_elem_bnd_P1);
    ref_elem_bnd_P1->set_integration_rule(integrator_bnd_P1);
    ref_elem_bnd_P1->set_shape_functions(sF_bnd_P1);
    ref_elem_bnd_P1->init();

    // P2 boundary
    integration_rules* integrator_bnd_P2 = Create_Object(integration_rules, IDconst(integ_bnd_id));
    all_integ.push_back(integrator_bnd_P2);
    integrator_bnd_P2->activate_rule(integration::order::P4);

    shape_functions* sF_bnd_P2 = Create_Object(shape_functions, IDconst(sf_P2_bnd_id));
    all_shapeFunctions.push_back(sF_bnd_P2);

    REF_ELEMENT *ref_elem_bnd_P2 = new REF_ELEMENT;
    all_ref_element.push_back(ref_elem_bnd_P2);
    ref_elem_bnd_P2->set_integration_rule(integrator_bnd_P2);
    ref_elem_bnd_P2->set_shape_functions(sF_bnd_P2);
    ref_elem_bnd_P2->init();

    // Assign boundary ref elements
    mesh->assign_boundary_ref_elements(ref_elem_bnd_P1, ref_elem_bnd_P2,
                                       ref_elem_bnd_P1, ref_elem_bnd_P2);
}

void PROBLEM::initialize()
{
    mesh->init();
    for(auto bc = BCs.begin(); bc != BCs.end(); ++bc)
    {
        (*bc)->mapDofToNodeIfExists();
    }
    // Setup material properties for all elements
    setup_materials();
}

void PROBLEM::initialize_solver(string name)
{
    K = Create_Object(GLOBAL_MATRIX,name);
    K->set_associated_mesh(mesh);
    K->set_parallel_manager(parallel_manager);
}

void PROBLEM::setup_materials()
{
    // Read material parameters from config
    double mu_val  = 1.0;
    double rho_val = 1.0;
    if (material_params.count("mu"))  mu_val  = stod(material_params.at("mu"));
    if (material_params.count("rho")) rho_val = stod(material_params.at("rho"));

    // Assign material to elements based on physics type
    switch(physics_type) {
        case PHYSICS_TYPE::FLUID_STOKES:
        case PHYSICS_TYPE::FLUID_NAVIER_STOKES:
        case PHYSICS_TYPE::FLUID_UNSTEADY_NS:
        {
            cout << "Material: mu=" << mu_val << "  rho=" << rho_val << endl;
            for(int ielem = 0; ielem < mesh->nb_elements(); ielem++) {
                ELEMENT* elem = mesh->get_element(ielem);
                FLUID_ELEMENT* fluid_elem = dynamic_cast<FLUID_ELEMENT*>(elem);
                if (fluid_elem) {
                    FLUID_MATERIAL* mat = new FLUID_MATERIAL(mu_val, rho_val);
                    fluid_elem->set_material(mat);
                }
            }
            break;
        }
        case PHYSICS_TYPE::THERMAL:
        {
            // TODO: Setup thermal materials
            // For now, thermal elements don't require material in the same way
            break;
        }
        case PHYSICS_TYPE::SOLID_ELASTICITY:
        {
            // TODO: Setup solid/elastic materials
            break;
        }
        default:
            // Unknown physics type - no material setup
            break;
    }
}

void PROBLEM::compte()
{
    int num_procs = 1;
    int rank = 0;
    bool use_parallel = false;

    if (parallel_manager) {
        num_procs = parallel_manager->get_num_procs();
        rank = parallel_manager->get_rank();
        use_parallel = (num_procs > 1);
    }

    if (use_parallel) {
        // ===== PARALLEL: hybrid MPI+OpenMP assembler =====
        HYBRID_PARALLEL_ASSEMBLER assembler;
        assembler.set_mesh(mesh);
        assembler.set_global_matrix(K);
        assembler.set_parallel_manager(parallel_manager);
        vector<BoundaryCondition*> bcs_vec(BCs.begin(), BCs.end());
        if (!bcs_vec.empty())
            assembler.set_boundary_conditions(&bcs_vec);

        assembler.assemble();
        parallel_manager->barrier();

        assembler.apply_boundary_conditions();
        parallel_manager->barrier();

        assembler.solve();
        parallel_manager->barrier();

        if (rank == 0) {
            vector<double>& sol = K->get_solution();
            if ((int)sol.size() == mesh->nb_dofs()) {
                for (int i = 0; i < mesh->nb_dofs(); i++) {
                    DOF* d = mesh->get_dof(i);
                    if (d) d->d_dof_tot = sol[d->rank()];
                }
            }
        }
    } else {
        // ===== SEQUENTIAL =====
        ASSEMBLER assembler;
        assembler.set_mesh(mesh);
        assembler.set_global_matrix(K);
        vector<BoundaryCondition*> bcs_vec(BCs.begin(), BCs.end());
        if (!bcs_vec.empty())
            assembler.set_boundary_conditions(&bcs_vec);

        assembler.assemble();
        assembler.apply_boundary_conditions();
        assembler.solve();

        vector<double>& sol = K->get_solution();
        if ((int)sol.size() == mesh->nb_dofs()) {
            for (int i = 0; i < mesh->nb_dofs(); i++) {
                DOF* d = mesh->get_dof(i);
                if (d) d->d_dof_tot = sol[d->rank()];
            }
        }
    }
}
