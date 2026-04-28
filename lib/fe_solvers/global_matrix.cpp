#include "global_matrix.h"
#include "element.h"
#include <iostream>

GLOBAL_MATRIX::GLOBAL_MATRIX() : nb_dof(0), mesh(nullptr)
{
}

void GLOBAL_MATRIX::initialize(int n_dofs)
{
    nb_dof = n_dofs;
    gm.resize(nb_dof, nb_dof);
    gm.zeros();
    
    rhs.resize(nb_dof, 0.0);
    solution.resize(nb_dof, 0.0);
}

void GLOBAL_MATRIX::store(ELEMENT& ele, MATRIX<double>& mat)
{
    cout<<"ERROR SHOULD NOT GO THERE global matrix "<<endl;
}

void GLOBAL_MATRIX::solve()
{
    cout<<"ERROR SHOULD NOT GO THERE global matrix "<<endl;
}

void GLOBAL_MATRIX::set_associated_mesh(MESH *m)
{
    mesh = m;
    if (mesh) {
        nb_dof = mesh->nb_dofs();
        gm.resize(nb_dof, nb_dof);
        gm.zeros();
        rhs.assign(nb_dof, 0.0);
        solution.assign(nb_dof, 0.0);
    }
}

void GLOBAL_MATRIX::print()
{
    gm.print();
}

void GLOBAL_MATRIX::reset()
{
    gm.zeros();
    fill(rhs.begin(), rhs.end(), 0.0);
    fill(solution.begin(), solution.end(), 0.0);
}

void GLOBAL_MATRIX::apply_dirichlet(int dof_rank, double value)
{
    // Elimination method: modify RHS of other equations
    // then zero row and column, set diagonal to 1.
    for (int j = 0; j < nb_dof; j++) {
        if (j != dof_rank) {
            rhs[j] -= gm(j, dof_rank) * value;
            gm(j, dof_rank) = 0.0;
            gm(dof_rank, j) = 0.0;
        }
    }
    gm(dof_rank, dof_rank) = 1.0;
    rhs[dof_rank] = value;
}

