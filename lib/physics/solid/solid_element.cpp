#include "solid_element.h"
#include "factory.h"

Declare_Object(ELEMENT, SOLID_ELEMENT, solid);

SOLID_ELEMENT::SOLID_ELEMENT() : ELEMENT(), material(nullptr), n_dofs(0)
{
}

SOLID_ELEMENT::~SOLID_ELEMENT()
{
}

void SOLID_ELEMENT::setup_dofs()
{
    // 2 DOFs per node (ux, uy) for 2D, 3 DOFs per node (ux, uy, uz) for 3D
    int dofs_per_node = (_dim == 3) ? 3 : 2;
    n_dofs = nb_nodes() * dofs_per_node;
    
    dof_type.resize(n_dofs);
    map_dof_to_node.resize(n_dofs);
    dof.resize(n_dofs);

    int dof_index = 0;
    for (int inode = 0; inode < nb_nodes(); inode++) {
        for (int idir = 0; idir < dofs_per_node; idir++) {
            dof_type[dof_index] = (idir == 0) ? "UX" : ((idir == 1) ? "UY" : "UZ");
            map_dof_to_node[dof_index] = get_node(inode);
            dof_index++;
        }
    }
}

void SOLID_ELEMENT::compute_B_matrix(MATRIX<double>& B_mat)
{
    // B matrix (strain-displacement) - to be computed from shape function derivatives
    // B = [dN1/dx  0     dN2/dx  0     ... ]
    //     [0     dN1/dy  0     dN2/dy  ...]
    //     [dN1/dy dN1/dx dN2/dy dN2/dx ...]
    
    const MATRIX<double>& dsh = dshape();
    int n_nodes = nb_nodes();
    
    B_mat.resize(3, 2 * n_nodes);
    B_mat.zeros();
    
    for (int i = 0; i < n_nodes; i++) {
        B_mat(0, 2*i)     = dsh(0, i);      // dNi/dx
        B_mat(1, 2*i+1)   = dsh(1, i);      // dNi/dy
        B_mat(2, 2*i)     = dsh(1, i);      // dNi/dy
        B_mat(2, 2*i+1)   = dsh(0, i);      // dNi/dx
    }
}

void SOLID_ELEMENT::compute_element_stiffness(MATRIX<double>& Ke)
{
    if (!material) {
        cerr << "Error: Material not set for solid element" << endl;
        return;
    }

    Ke.resize(n_dofs, n_dofs);
    Ke.zeros();

    MATRIX<double> C;
    material->get_stiffness_matrix_2d_plane_strain(C);

    for (start(); ok(); next()) {
        MATRIX<double> B_mat;
        compute_B_matrix(B_mat);
        
        // Ke += B^T * C * B * detJ
        MATRIX<double> CB = C * B_mat;
        MATRIX<double> BtCB = B_mat.transpose() * CB;
        
        Ke += BtCB;
    }
}

void SOLID_ELEMENT::compute_internal_reac(MATRIX<double> &stiff, vector<double> &res)
{
    compute_element_stiffness(stiff);
}
