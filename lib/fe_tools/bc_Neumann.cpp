#include "bc_Neumann.h"
#include "element.h"
#include "mesh.h"
#include "node.h"
#include <sstream>
#include <cmath>

Declare_Object(BoundaryCondition, BC_NEUMANN, neumann);

BC_NEUMANN::BC_NEUMANN() : BoundaryCondition(), _traction_value(0.0)
{
}

BC_NEUMANN::~BC_NEUMANN()
{
}

void BC_NEUMANN::setInputs(vector<string>* inputs)
{
    if (!inputs) return;
    // Tokens after key: boundary_name  [DOF_LIST]  value
    // DOF_LIST is comma-separated, e.g. "VX" or "P"
    string name_found;
    string dof_token;
    bool val_set = false;
    for (const string& token : *inputs) {
        if (token.empty() || token.substr(0, 2) == "**") continue;
        if (name_found.empty()) {
            name_found = token;
        } else if (!val_set) {
            try { _traction_value = stod(token); val_set = true; }
            catch (...) { dof_token = token; }
        }
    }
    if (!name_found.empty()) boundaryName = name_found;
    if (!dof_token.empty()) {
        stringstream ss(dof_token);
        string item;
        while (getline(ss, item, ','))
            if (!item.empty()) _dof_names.push_back(item);
    }
    cout << "  BC_NEUMANN: boundary='" << boundaryName << "', dofs=[";
    for (auto& n : _dof_names) cout << n << " ";
    cout << "], value=" << _traction_value << endl;
}

void BC_NEUMANN::apply_to_mesh(MESH* mesh)
{
    if (!mesh || !boundaries) {
        cout << "  BC_NEUMANN::apply_to_mesh: skip (boundaries null)" << endl;
        return;
    }
    if (_traction_value == 0.0) return;

    cout << "  BC_NEUMANN: applying on boundary '" << boundaryName
         << "' (" << boundaries->size() << " elems, dofs=[";
    for (auto& n : _dof_names) cout << n << " ";
    cout << "], value=" << _traction_value << ")" << endl;

    int n_applied = 0;
    for (ELEMENT* boundary_elem : *boundaries) {
        if (!boundary_elem) continue;
        int n_nodes = boundary_elem->nb_nodes();
        if (n_nodes < 2) continue;

        // Build coordinate matrix for the boundary element (phys_dim x n_nodes)
        int phys_dim = boundary_elem->get_node(0)->dim();
        MATRIX<double> coords(phys_dim, n_nodes);
        for (int in = 0; in < n_nodes; in++) {
            vector<double> c = boundary_elem->get_node(in)->get_coords();
            for (int d = 0; d < phys_dim; d++)
                coords(d, in) = c[d];
        }

        // Integrate f_i = integral( q * N_i * |J| dxi ) using Gauss quadrature
        vector<double> f_nodes(n_nodes, 0.0);
        for (boundary_elem->start_boundary(coords, phys_dim);
             boundary_elem->ok();
             boundary_elem->next_boundary(coords, phys_dim))
        {
            double wJ = boundary_elem->get_weight(); // |J| * w_gp
            const vector<double>& N = boundary_elem->shape();
            for (int i = 0; i < n_nodes; i++)
                f_nodes[i] += _traction_value * N[i] * wJ;
        }

        for (int in = 0; in < n_nodes; in++) {
            NODE* nd = boundary_elem->get_node(in);
            if (!nd) continue;
            vector<ELEMENT*>* vol_elems = nd->get_elements_it_belongs();
            if (!vol_elems) continue;

            // Collect DOFs from adjacent volume elements for this node
            map<string, DOF*> type_to_dof;
            for (ELEMENT* ve : *vol_elems) {
                for (uint iD = 0; iD < ve->dof.size(); iD++) {
                    if (ve->map_dof_to_node[iD]->rank() == nd->rank())
                        type_to_dof.emplace(ve->dof_type[iD], ve->dof[iD]);
                }
            }

            // Apply to matching DOF types
            for (const string& dname : _dof_names) {
                auto it = type_to_dof.find(dname);
                if (it != type_to_dof.end() && it->second) {
                    it->second->external_force += f_nodes[in];
                    ++n_applied;
                }
            }
        }
    }
    cout << "  BC_NEUMANN: applied to " << n_applied << " DOF contributions" << endl;
}
