#include "assembler.h"
#include "element.h"
#include <iostream>
#include <iomanip>

ASSEMBLER::ASSEMBLER() : mesh(nullptr), global_matrix(nullptr), boundary_conditions(nullptr)
{
}

ASSEMBLER::~ASSEMBLER()
{
}

void ASSEMBLER::assemble()
{
    if (!mesh || !global_matrix) {
        cerr << "Error: Mesh or global matrix not set in assembler" << endl;
        return;
    }

    cout << "Starting assembly..." << endl;

    int nb_dofs = global_matrix->get_number_of_dofs();
    vector<double>& rhs = global_matrix->get_rhs();
    rhs.assign(nb_dofs, 0.0);

    int n_elements = mesh->nb_elements();

    for (int e = 0; e < n_elements; e++) {
        ELEMENT *elem = mesh->get_element(e);
        if (!elem) continue;

        vector<int> local_dofs = elem->get_LocalToGlobal();
        int n_dofs = local_dofs.size();

        MATRIX<double> Ke(n_dofs, n_dofs);
        vector<double> fe(n_dofs, 0.0);

        elem->compute_internal_reac(Ke, fe);

        // Assemble element stiffness once per element
        global_matrix->store(*elem, Ke);

        // Assemble element RHS into global RHS
        for (int i = 0; i < n_dofs; i++) {
            int I = local_dofs[i];
            if (I >= 0 && I < nb_dofs)
                rhs[I] += fe[i];
        }
    }

    cout << "Assembly complete (" << n_elements << " elements, " << nb_dofs << " DOFs)" << endl;
}

void ASSEMBLER::apply_boundary_conditions()
{
    if (!mesh || !global_matrix) return;

    cout << "Applying boundary conditions..." << endl;

    if (boundary_conditions) {
        for (size_t i = 0; i < boundary_conditions->size(); i++) {
            BoundaryCondition *bc = (*boundary_conditions)[i];
            if (bc) bc->apply_to_mesh(mesh);
        }
    }

    // Transfer DOF::external_force (populated by Neumann BCs) into the global RHS
    vector<double>& rhs_vec = global_matrix->get_rhs();
    int nb_dofs = global_matrix->get_number_of_dofs();
    int n_transferred = 0;
    double max_ext = 0.0;
    for (int i = 0; i < mesh->nb_dofs(); i++) {
        DOF* d = mesh->get_dof(i);
        if (d && d->rank() >= 0 && d->rank() < nb_dofs && d->external_force != 0.0) {
            rhs_vec[d->rank()] += d->external_force;
            max_ext = max(max_ext, abs(d->external_force));
            ++n_transferred;
        }
    }
    cout << "  Neumann BCs: " << n_transferred << " DOFs with external_force, "
         << "max|f_ext|=" << max_ext << "  → transferred to RHS" << endl;

    // Apply Dirichlet BCs: eliminate fixed DOF rows/columns from K
    int n_dirichlet = 0;
    for (int i = 0; i < mesh->nb_dofs(); i++) {
        DOF* d = mesh->get_dof(i);
        if (d && d->if_fixed && d->rank() >= 0 && d->rank() < nb_dofs) {
            global_matrix->apply_dirichlet(d->rank(), d->fixed_value);
            ++n_dirichlet;
        }
    }
    cout << "  Dirichlet BCs: " << n_dirichlet << " DOFs eliminated from K" << endl;
}

void ASSEMBLER::solve()
{
    if (!global_matrix) {
        cerr << "Error: Global matrix not set" << endl;
        return;
    }

    cout << "Solving global system..." << endl;
    global_matrix->solve();
}
