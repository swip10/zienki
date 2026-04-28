#include "stokes_element.h"
#include "factory.h"
#include <iostream>
using namespace std;

// ============================================================
// STOKES_ELEMENT — P1/P1 with pressure stabilisation
// ============================================================
Declare_Object(ELEMENT, STOKES_ELEMENT, stokes);

STOKES_ELEMENT::STOKES_ELEMENT() : FLUID_ELEMENT()
{
    mixed_formulation = true;
}

STOKES_ELEMENT::~STOKES_ELEMENT() {}

void STOKES_ELEMENT::setup_dofs()
{
    int n_nodes = nb_nodes();
    n_dofs          = n_nodes * _dim;  // VX,VY (,VZ) per node
    n_pressure_dofs = n_nodes;         // P at every node (P1 stabilised)

    int total = n_dofs + n_pressure_dofs;
    dof_type.resize(total);
    map_dof_to_node.resize(total);
    dof.resize(total);

    const string vel_names[] = {"VX", "VY", "VZ"};
    int idx = 0;
    for (int i = 0; i < n_nodes; i++)
        for (int d = 0; d < _dim; d++) {
            dof_type[idx] = vel_names[d];
            map_dof_to_node[idx] = get_node(i);
            idx++;
        }
    for (int i = 0; i < n_nodes; i++) {
        dof_type[idx] = "P";
        map_dof_to_node[idx] = get_node(i);
        idx++;
    }
}

void STOKES_ELEMENT::compute_internal_reac(MATRIX<double>& stiff,
                                           vector<double>& /*res*/)
{
    validate_material();

    // P1/P1 Stokes with pressure stabilization:
    // [ Kuu   -B^T ] [ u ]   [ fu ]
    // [ B    -τMp  ] [ p ] = [ fp ]

    int n_vel  = n_dofs;
    int n_pres = n_pressure_dofs;
    int total  = n_vel + n_pres;
    int n_nodes = nb_nodes();
    double mu = material->get_viscosity();

    stiff.resize(total, total);
    stiff.zeros();

    // Estimate stabilisation parameter: tau ~ h^2 / mu
    double area = 0.0;
    int n_gp = 0;
    for (start(); ok(); next()) { area += get_weight(); ++n_gp; }
    double tau = (n_gp > 0) ? (area / n_gp) / mu : 0.0;

    // Single Gauss point loop: build Kuu, B, and Mp simultaneously
    for (start(); ok(); next()) {
        const MATRIX<double>& dsh = dshape();
        const vector<double>& N   = shape();
        double w = get_weight();

        // --- Kuu: viscous velocity block ---
        for (int i = 0; i < n_nodes; i++)
            for (int j = 0; j < n_nodes; j++) {
                double grad_dot = 0.0;
                for (int d = 0; d < _dim; d++)
                    grad_dot += dsh(d, i) * dsh(d, j);
                for (int comp = 0; comp < _dim; comp++)
                    stiff(i*_dim+comp, j*_dim+comp) += mu * grad_dot * w;
            }

        // --- B: divergence / pressure-gradient coupling ---
        for (int i = 0; i < n_nodes; i++)
            for (int d = 0; d < _dim; d++) {
                int I = i * _dim + d;
                for (int p = 0; p < n_pres && p < (int)N.size(); p++) {
                    double Bip = dsh(d, i) * N[p] * w;
                    stiff(I,         n_vel + p) -= Bip;   // -B^T (momentum)
                    stiff(n_vel + p, I        ) += Bip;   //  B   (continuity)
                }
            }

        // --- Pressure stabilization: -tau * Mp ---
        for (int i = 0; i < n_pres && i < (int)N.size(); i++)
            for (int j = 0; j < n_pres && j < (int)N.size(); j++)
                stiff(n_vel + i, n_vel + j) -= tau * N[i] * N[j] * w;
    }
}

// ============================================================
// STOKES_P2P1_ELEMENT — true Taylor-Hood P2/P1 (no stabilisation)
// ============================================================
Declare_Object(ELEMENT, STOKES_P2P1_ELEMENT, stokes_p2p1);

STOKES_P2P1_ELEMENT::STOKES_P2P1_ELEMENT() : FLUID_ELEMENT()
{
    mixed_formulation = true;
}

STOKES_P2P1_ELEMENT::~STOKES_P2P1_ELEMENT() {}

void STOKES_P2P1_ELEMENT::setup_dofs()
{
    // Velocity: ALL nodes (P2 — quadratic)
    // Pressure: first (_dim+1) nodes only (P1 — linear, corner nodes)
    int n_nodes = nb_nodes();          // 6 (TRI6) or 10 (TET10)
    n_dofs          = n_nodes * _dim;  // 12 in 2D, 30 in 3D
    n_pressure_dofs = _dim + 1;        //  3 in 2D,  4 in 3D

    int total = n_dofs + n_pressure_dofs;
    dof_type.resize(total);
    map_dof_to_node.resize(total);
    dof.resize(total);

    const string vel_names[] = {"VX", "VY", "VZ"};
    int idx = 0;
    for (int i = 0; i < n_nodes; i++)
        for (int d = 0; d < _dim; d++) {
            dof_type[idx] = vel_names[d];
            map_dof_to_node[idx] = get_node(i);
            idx++;
        }
    // Pressure only at corner nodes (indices 0 … _dim)
    for (int i = 0; i < n_pressure_dofs; i++) {
        dof_type[idx] = "P";
        map_dof_to_node[idx] = get_node(i);  // vertex i
        idx++;
    }
}

void STOKES_P2P1_ELEMENT::compute_internal_reac(MATRIX<double>& stiff,
                                                vector<double>& /*res*/)
{
    validate_material();

    // Pure saddle-point: no pressure stabilisation required (LBB satisfied).
    //   [ Kuu   -B^T ] {u}   {fu}
    //   [  B     0   ] {p} = {fp}

    int n_vel  = n_dofs;
    int n_pres = n_pressure_dofs;   // 3 in 2D  (= _dim + 1)
    int total  = n_vel + n_pres;
    int n_nodes = nb_nodes();       // 6 for TRI6
    double mu = material->get_viscosity();

    stiff.resize(total, total);
    stiff.zeros();

    // Single Gauss point loop: build Kuu and B simultaneously
    for (start(); ok(); next()) {
        const MATRIX<double>& dsh = dshape();             // P2 derivatives (dim x n_nodes)
        const vector<double>& Np  = pressure_shape();     // P1 shapes via pressure ref_element
        double w = get_weight();

        // --- Kuu: viscous velocity block ---
        for (int i = 0; i < n_nodes; i++)
            for (int j = 0; j < n_nodes; j++) {
                double grad_dot = 0.0;
                for (int d = 0; d < _dim; d++)
                    grad_dot += dsh(d, i) * dsh(d, j);
                for (int comp = 0; comp < _dim; comp++)
                    stiff(i*_dim+comp, j*_dim+comp) += mu * grad_dot * w;
            }

        // --- B: divergence / pressure-gradient coupling ---
        for (int i = 0; i < n_nodes; i++)
            for (int d = 0; d < _dim; d++) {
                int I = i * _dim + d;
                for (int p = 0; p < n_pres; p++) {
                    double Bip = dsh(d, i) * Np[p] * w;
                    stiff(I,         n_vel + p) -= Bip;   // -B^T (momentum)
                    stiff(n_vel + p, I        ) += Bip;   //  B   (continuity)
                }
            }
    }
    // Pressure block = 0 — Taylor-Hood is inf-sup stable.
}
