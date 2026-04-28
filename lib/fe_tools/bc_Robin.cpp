#include "bc_Robin.h"
#include "element.h"
#include "mesh.h"

BC_ROBIN::BC_ROBIN() : BoundaryCondition(), alpha(1.0), reference_value(0.0)
{
}

BC_ROBIN::BC_ROBIN(string bName, string dofType, double alpha_val, double ref_val)
    : BoundaryCondition(), alpha(alpha_val), reference_value(ref_val)
{
    boundaryName = bName;
    dofType = dofType;
}

BC_ROBIN::~BC_ROBIN()
{
}

void BC_ROBIN::apply_to_element(ELEMENT* elem, MATRIX<double>& stiffness, vector<double>& force_vector)
{
    if (!elem) return;

    int n_nodes = elem->nb_nodes();
    const vector<double>& shape = elem->shape();

    // Add Robin term: K_robin = alpha * integral(N_i * N_j dS)
    // f_robin = alpha * reference_value * integral(N_i dS)
    for (int i = 0; i < n_nodes; i++) {
        for (int j = 0; j < n_nodes; j++) {
            stiffness(i, j) += alpha * shape[i] * shape[j];
        }
        force_vector[i] += alpha * reference_value * shape[i];
    }
}

void BC_ROBIN::apply_to_mesh(MESH* mesh)
{
    if (!mesh || !boundaries) return;

    for (size_t i = 0; i < boundaries->size(); i++) {
        ELEMENT* boundary_elem = (*boundaries)[i];
        int n_dofs = boundary_elem->nb_nodes();
        MATRIX<double> K_robin(n_dofs, n_dofs);
        vector<double> f_robin(n_dofs, 0.0);
        apply_to_element(boundary_elem, K_robin, f_robin);
    }
}
