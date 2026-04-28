#include "fluid_element.h"
#include "fluid_solver_constants.h"
#include "factory.h"
#include <iostream>
using namespace std;

Declare_Object(ELEMENT, FLUID_ELEMENT, fluid);

FLUID_ELEMENT::FLUID_ELEMENT() : ELEMENT(), material(nullptr), n_dofs(0), 
                                 n_pressure_dofs(0), mixed_formulation(false)
{
}

FLUID_ELEMENT::~FLUID_ELEMENT()
{
}

void FLUID_ELEMENT::setup_dofs()
{
    // For Stokes/Navier-Stokes: velocity DOFs at nodes
    // Pressure DOFs at element center or nodes depending on formulation
    int vel_dofs_per_node = (_dim == 3) ? 3 : 2;
    
    n_dofs = nb_nodes() * vel_dofs_per_node;  // velocity DOFs
    
    dof_type.resize(n_dofs);
    map_dof_to_node.resize(n_dofs);
    dof.resize(n_dofs);

    int dof_index = 0;
    for (int inode = 0; inode < nb_nodes(); inode++) {
        for (int idir = 0; idir < vel_dofs_per_node; idir++) {
            string dof_name = (idir == 0) ? "VX" : ((idir == 1) ? "VY" : "VZ");
            dof_type[dof_index] = dof_name;
            map_dof_to_node[dof_index] = get_node(inode);
            dof_index++;
        }
    }
}

void FLUID_ELEMENT::compute_velocity_matrix(MATRIX<double>& Kuu)
{
    validate_material();

    Kuu.resize(n_dofs, n_dofs);
    Kuu.zeros();

    double mu = material->get_viscosity();

    for (start(); ok(); next()) {
        const MATRIX<double>& dsh = dshape();
        double w = get_weight();
        int n_nodes = nb_nodes();

        for (int i = 0; i < n_nodes; i++) {
            for (int j = 0; j < n_nodes; j++) {
                double grad_dot = 0.0;
                for (int d = 0; d < _dim; d++)
                    grad_dot += dsh(d, i) * dsh(d, j);
                for (int comp = 0; comp < _dim; comp++) {
                    int I = i * _dim + comp;
                    int J = j * _dim + comp;
                    Kuu(I, J) += mu * grad_dot * w;
                }
            }
        }
    }
}

void FLUID_ELEMENT::compute_pressure_matrix(MATRIX<double>& Kpp)
{
    Kpp.resize(1, 1);
    Kpp(0, 0) = 0.0;
}

void FLUID_ELEMENT::compute_coupling_matrix(MATRIX<double>& Kup)
{
    Kup.resize(n_dofs, 1);
    Kup.zeros();

    for (start(); ok(); next()) {
        const MATRIX<double>& dsh = dshape();
        int n_nodes = nb_nodes();

        // Divergence constraint: integral of (-N_i * div_N_j)
        for (int i = 0; i < n_nodes; i++) {
            for (int dj = 0; dj < _dim; dj++) {
                int I = i * _dim + dj;
                Kup(I, 0) -= dsh(dj, i);
            }
        }
    }
}

void FLUID_ELEMENT::compute_internal_reac(MATRIX<double> &stiff, vector<double> &res)
{
    if (mixed_formulation) {
        compute_global_mixed_matrix(stiff);
    } else {
        compute_velocity_matrix(stiff);
    }
}

void FLUID_ELEMENT::compute_global_mixed_matrix(MATRIX<double>& K_mixed)
{
    // Saddle-point system for P1/P1 Stokes with pressure stabilization:
    // [ Kuu   B^T ] [ u ]   [ fu ]
    // [ B    -Kpp ] [ p ] = [ fp ]
    // Kpp = tau * Mp prevents zero pressure block (needed for P1/P1 inf-sup)

    int n_vel_dofs = n_dofs;
    int n_pres_dofs = n_pressure_dofs;
    int total_dofs = n_vel_dofs + n_pres_dofs;

    K_mixed.resize(total_dofs, total_dofs);
    K_mixed.zeros();

    // --- Velocity block Kuu ---
    MATRIX<double> Kuu(n_vel_dofs, n_vel_dofs);
    compute_velocity_matrix(Kuu);
    for (int i = 0; i < n_vel_dofs; i++)
        for (int j = 0; j < n_vel_dofs; j++)
            K_mixed(i, j) = Kuu(i, j);

    // --- Coupling blocks B and B^T ---
    MATRIX<double> B(n_vel_dofs, n_pres_dofs);
    compute_B_matrix(B);
    for (int i = 0; i < n_vel_dofs; i++)
        for (int p = 0; p < n_pres_dofs; p++) {
            K_mixed(i,              n_vel_dofs + p) = -B(i, p);   // -B^T: pressure gradient (momentum)
            K_mixed(n_vel_dofs + p, i             ) =  B(i, p);   //  B:   divergence (continuity)
        }

    // --- Pressure stabilization: -tau * Mp (consistent penalty) ---
    // tau ~ h^2 / mu; for simplicity use element volume / mu
    double mu = material ? material->get_viscosity() : 1.0;
    // Estimate element size from first Gauss-point weight
    double h2 = 0.0;
    int n_gp = 0;
    for (start(); ok(); next()) { h2 += get_weight(); ++n_gp; }
    if (n_gp > 0) h2 /= n_gp;   // average Gauss weight ≈ area/n_gp
    double tau = h2 / mu;

    MATRIX<double> Mp(n_pres_dofs, n_pres_dofs);  Mp.zeros();
    for (start(); ok(); next()) {
        const vector<double>& N = shape();
        double w = get_weight();
        for (int i = 0; i < n_pres_dofs && i < (int)N.size(); i++)
            for (int j = 0; j < n_pres_dofs && j < (int)N.size(); j++)
                Mp(i, j) += N[i] * N[j] * w;
    }
    for (int i = 0; i < n_pres_dofs; i++)
        for (int j = 0; j < n_pres_dofs; j++)
            K_mixed(n_vel_dofs + i, n_vel_dofs + j) -= tau * Mp(i, j);
}

void FLUID_ELEMENT::compute_B_matrix(MATRIX<double>& B)
{
    // B(vel_i_d, p_j) = integral( dN_i/dx_d * N_p_j ) dV
    // Couples velocity divergence to pressure test function.
    int n_vel_nodes = nb_nodes();
    int n_pres = max(1, n_pressure_dofs);

    B.resize(n_dofs, n_pres);
    B.zeros();

    for (start(); ok(); next()) {
        const MATRIX<double>& dsh = dshape();
        const vector<double>& N   = shape();  // shape functions at current GP
        double w = get_weight();

        for (int i = 0; i < n_vel_nodes; i++) {
            for (int d = 0; d < _dim; d++) {
                int I = i * _dim + d;
                for (int p = 0; p < n_pres && p < (int)N.size(); p++) {
                    B(I, p) += dsh(d, i) * N[p] * w;
                }
            }
        }
    }
}

void FLUID_ELEMENT::compute_BT_matrix(MATRIX<double>& BT)
{
    compute_B_matrix(BT);
    // BT is just the transpose
    MATRIX<double> B_temp = BT;
    int n_vel_dofs = n_dofs;
    int n_pres_dofs = max(1, n_pressure_dofs);
    
    BT.resize(n_pres_dofs, n_vel_dofs);
    for (int i = 0; i < n_vel_dofs; i++) {
        for (int j = 0; j < n_pres_dofs; j++) {
            BT(j, i) = B_temp(i, j);
        }
    }
}
