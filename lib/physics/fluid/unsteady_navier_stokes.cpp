#include "unsteady_navier_stokes.h"
#include "factory.h"
using namespace std;

Declare_Object(ELEMENT, UNSTEADY_NAVIER_STOKES, ns_unsteady);
Declare_Object(ELEMENT, UNSTEADY_NAVIER_STOKES, unsteady_ns);   // backward-compat

UNSTEADY_NAVIER_STOKES::UNSTEADY_NAVIER_STOKES()
    : NAVIER_STOKES_ELEMENT(), time_step(0.01), theta(1.0) {}

UNSTEADY_NAVIER_STOKES::~UNSTEADY_NAVIER_STOKES() {}

// ---------------------------------------------------------------------------
// Mass matrix: M(I,J) = ∫ ρ N_i N_j dΩ  (velocity DOFs only, n_dofs × n_dofs).
// ---------------------------------------------------------------------------
void UNSTEADY_NAVIER_STOKES::compute_mass_matrix(MATRIX<double>& M)
{
    M.resize(n_dofs, n_dofs);
    M.zeros();
    for (start(); ok(); next()) {
        const vector<double>& N = shape();
        double w = get_weight();
        int nn = nb_nodes();
        for (int i = 0; i < nn; i++)
            for (int j = 0; j < nn; j++)
                for (int d = 0; d < _dim; d++) {
                    int I = i * _dim + d,  J = j * _dim + d;
                    M(I, J) += rho * N[i] * N[j] * w;
                }
    }
}

// ---------------------------------------------------------------------------
// Full mixed system for one time step (θ-method, implicit Euler by default).
// ---------------------------------------------------------------------------
void UNSTEADY_NAVIER_STOKES::compute_internal_reac(MATRIX<double>& stiff,
                                                   vector<double>& res)
{
    int n_vel  = n_dofs;
    int n_pres = n_pressure_dofs;
    int total  = n_vel + n_pres;

    // --- velocity-level matrices ---
    MATRIX<double> Kuu(n_vel, n_vel);  compute_velocity_matrix(Kuu);
    MATRIX<double> M  (n_vel, n_vel);  compute_mass_matrix(M);
    MATRIX<double> Kc (n_vel, n_vel);  Kc.zeros();
    if (!velocity_n.empty()) compute_convection_matrix(Kc);

    // --- assemble full mixed stiffness ---
    stiff.resize(total, total);
    stiff.zeros();

    // Velocity block: M/Δt + θ·(Kuu + Kc)
    for (int i = 0; i < n_vel; i++)
        for (int j = 0; j < n_vel; j++)
            stiff(i, j) = M(i,j)/time_step + theta*(Kuu(i,j) + Kc(i,j));

    // Pressure coupling: -B^T (momentum) and B (continuity)
    MATRIX<double> B(n_vel, n_pres);  compute_B_matrix(B);
    for (int i = 0; i < n_vel; i++)
        for (int p = 0; p < n_pres; p++) {
            stiff(i,        n_vel + p) = -B(i, p);
            stiff(n_vel + p, i       ) =  B(i, p);
        }

    // Pressure stabilisation: -τ·Mp  (τ = h²/μ)
    double mu  = material ? material->get_viscosity() : 1.0;
    double h2  = 0.0;  int n_gp = 0;
    for (start(); ok(); next()) { h2 += get_weight(); ++n_gp; }
    if (n_gp > 0) h2 /= n_gp;
    double tau = h2 / mu;

    MATRIX<double> Mp(n_pres, n_pres);  Mp.zeros();
    for (start(); ok(); next()) {
        const vector<double>& N = shape();
        double w = get_weight();
        for (int i = 0; i < n_pres && i < (int)N.size(); i++)
            for (int j = 0; j < n_pres && j < (int)N.size(); j++)
                Mp(i, j) += N[i] * N[j] * w;
    }
    for (int i = 0; i < n_pres; i++)
        for (int j = 0; j < n_pres; j++)
            stiff(n_vel+i, n_vel+j) -= tau * Mp(i, j);

    // --- RHS: inertia from previous time step (M/Δt)·u^n ---
    res.assign(total, 0.0);
    if ((int)velocity_n.size() == n_vel)
        for (int i = 0; i < n_vel; i++)
            for (int j = 0; j < n_vel; j++)
                res[i] += M(i, j) / time_step * velocity_n[j];
}
