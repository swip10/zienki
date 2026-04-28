#include "bc_Dirichlet.h"
#include "element.h"
#include "node.h"
#include "matrix.h"
#include <sstream>
#include <cmath>

Declare_Object(BoundaryCondition, BCDirichlet, dirichlet);

BCDirichlet::BCDirichlet() : BoundaryCondition(), _fixed_value(0.0)
{
}

void BCDirichlet::setInputs(vector<string>* inputs)
{
    if (!inputs) return;
    // Parser tokens (after type key): boundary_name  [DOF_LIST]  value
    // DOF_LIST is optional and comma-separated, e.g. "VX,VY" or "P"
    // If absent, all directional DOFs (last char X/Y/Z) are fixed.
    string name_found;
    string dof_token;
    bool val_set = false;
    for (const string& token : *inputs) {
        if (token.empty() || token.substr(0, 2) == "**") continue;
        if (name_found.empty()) {
            name_found = token;
        } else if (!val_set) {
            try { _fixed_value = stod(token); val_set = true; }
            catch (...) { dof_token = token; }  // not a number → DOF list
        }
    }
    if (!name_found.empty()) boundaryName = name_found;
    // Parse comma-separated DOF names
    if (!dof_token.empty()) {
        stringstream ss(dof_token);
        string item;
        while (getline(ss, item, ',')) {
            if (!item.empty()) _dof_names.push_back(item);
        }
    }
    cout << "  BCDirichlet: boundary='" << boundaryName
         << "', dofs=[";
    for (auto& n : _dof_names) cout << n << " ";
    cout << "], fixed_value=" << _fixed_value << endl;
}

void BCDirichlet::apply_to_mesh(MESH* mesh)
{
    if (!mesh || !boundaries) {
        cout << "  BCDirichlet::apply_to_mesh: skip (boundaries="
             << (boundaries ? "non-null" : "null") << ")" << endl;
        return;
    }

    int n_fixed = 0;
    for (ELEMENT* boundary_elem : *boundaries) {
        if (!boundary_elem) continue;
        for (int in = 0; in < boundary_elem->nb_nodes(); in++) {
            NODE* nd = boundary_elem->get_node(in);
            if (!nd) continue;
            vector<ELEMENT*>* vol_elems = nd->get_elements_it_belongs();
            if (!vol_elems) continue;

            // Find DOFs via adjacent volume elements.
            // Fix only DOFs whose type is in _dof_names (if specified);
            // otherwise fall back to all directional DOFs (last char X/Y/Z).
            for (ELEMENT* ve : *vol_elems) {
                for (uint iD = 0; iD < ve->dof.size(); iD++) {
                    if (ve->map_dof_to_node[iD]->rank() != nd->rank()) continue;
                    DOF* d = ve->dof[iD];
                    if (!d || d->if_fixed) continue;
                    const string& dt = ve->dof_type[iD];
                    bool should_fix = false;
                    if (!_dof_names.empty()) {
                        for (auto& n : _dof_names)
                            if (n == dt) { should_fix = true; break; }
                    } else {
                        char last = dt.empty() ? '\0' : dt.back();
                        should_fix = (last == 'X' || last == 'Y' || last == 'Z');
                    }
                    if (should_fix) {
                        d->if_fixed = true;
                        d->fixed_value = _fixed_value;
                        ++n_fixed;
                    }
                }
            }
        }
    }
    cout << "  BCDirichlet on '" << boundaryName << "': fixed " << n_fixed
         << " DOFs to " << _fixed_value << endl;

    // For mixed formulations (Stokes/NS): when pressure is prescribed,
    // add the boundary integral -p_BC * integral(N_i * n_d * ds) to velocity DOFs.
    // This arises from integration by parts of the pressure term.
    bool has_pressure = false;
    for (auto& n : _dof_names)
        if (n == "P") { has_pressure = true; break; }
    if (has_pressure && _fixed_value != 0.0)
        apply_pressure_boundary_integral();
}

void BCDirichlet::apply_pressure_boundary_integral()
{
    if (!boundaries) return;

    // Velocity DOF names for each physical dimension
    const string vel_names[] = {"VX", "VY", "VZ"};

    int n_applied = 0;
    for (ELEMENT* belem : *boundaries) {
        if (!belem) continue;
        int n_nodes = belem->nb_nodes();
        if (n_nodes < 2) continue;

        int phys_dim = belem->get_node(0)->dim();

        // Build coordinate matrix (phys_dim x n_nodes)
        MATRIX<double> coords(phys_dim, n_nodes);
        for (int in = 0; in < n_nodes; in++) {
            vector<double> c = belem->get_node(in)->get_coords();
            for (int d = 0; d < phys_dim; d++)
                coords(d, in) = c[d];
        }

        // Integrate: f_i^d = -p_BC * integral(N_i * n_d * ds)
        // For 1D boundary in 2D: tangent t = sum(dN/dxi * x_k), normal n*ds = (t_y, -t_x)*dxi
        // So n_x*|J|*w = t_y*w, n_y*|J|*w = -t_x*w
        vector<vector<double>> f_vel(phys_dim, vector<double>(n_nodes, 0.0));

        for (belem->start_boundary(coords, phys_dim);
             belem->ok();
             belem->next_boundary(coords, phys_dim))
        {
            const vector<double>& N = belem->shape();
            const MATRIX<double>& dS = belem->ref_dshape(); // ref_dim x n_nodes
            double w = belem->get_weight() / belem->get_detJ(); // raw quadrature weight

            // Compute tangent vector components
            // t_d = sum_k dN_k/dxi * x_d_k
            vector<double> tangent(phys_dim, 0.0);
            for (int d = 0; d < phys_dim; d++)
                for (int k = 0; k < n_nodes; k++)
                    tangent[d] += dS(0, k) * coords(d, k);

            // Outward normal * ds = rotated tangent (for 2D: n*ds = (t_y, -t_x)*dxi)
            // n_x * |J| * w = t_y * w,  n_y * |J| * w = -t_x * w
            double n_ds[3] = {};
            if (phys_dim == 2) {
                n_ds[0] =  tangent[1] * w;  // n_x * ds
                n_ds[1] = -tangent[0] * w;  // n_y * ds
            } else if (phys_dim == 3) {
                // For 3D, this path handles 1D boundaries (edges)
                // Not typical for Stokes in 3D (would need surface normals)
                // Skipping for now
                continue;
            }

            for (int i = 0; i < n_nodes; i++)
                for (int d = 0; d < phys_dim; d++)
                    f_vel[d][i] += -_fixed_value * N[i] * n_ds[d];
        }

        // Apply forces to velocity DOFs on this boundary
        for (int in = 0; in < n_nodes; in++) {
            NODE* nd = belem->get_node(in);
            if (!nd) continue;
            vector<ELEMENT*>* vol_elems = nd->get_elements_it_belongs();
            if (!vol_elems) continue;

            map<string, DOF*> type_to_dof;
            for (ELEMENT* ve : *vol_elems) {
                for (uint iD = 0; iD < ve->dof.size(); iD++) {
                    if (ve->map_dof_to_node[iD]->rank() == nd->rank())
                        type_to_dof.emplace(ve->dof_type[iD], ve->dof[iD]);
                }
            }

            for (int d = 0; d < phys_dim; d++) {
                auto it = type_to_dof.find(vel_names[d]);
                if (it != type_to_dof.end() && it->second) {
                    it->second->external_force += f_vel[d][in];
                    ++n_applied;
                }
            }
        }
    }
    cout << "  BCDirichlet: pressure boundary integral applied to "
         << n_applied << " velocity DOF contributions" << endl;
}
