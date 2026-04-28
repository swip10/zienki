#include "navier_stokes_element.h"
#include "factory.h"
#include <cmath>
using namespace std;

Declare_Object(ELEMENT, NAVIER_STOKES_ELEMENT, navier_stokes);

NAVIER_STOKES_ELEMENT::NAVIER_STOKES_ELEMENT() : STOKES_ELEMENT(), rho(1.0) {}

NAVIER_STOKES_ELEMENT::~NAVIER_STOKES_ELEMENT() {}

// ---------------------------------------------------------------------------
// Convection matrix: K_c(I,J) = ∫ ρ N_i (u_n·∇N_j) dΩ,  I,J ∈ velocity DOFs.
// ---------------------------------------------------------------------------
void NAVIER_STOKES_ELEMENT::compute_convection_matrix(MATRIX<double>& Kc)
{
    Kc.resize(n_dofs, n_dofs);
    Kc.zeros();

    if (velocity_n.empty()) return;

    const double VT2 = FLUID_CONSTANTS::VELOCITY_THRESHOLD *
                       FLUID_CONSTANTS::VELOCITY_THRESHOLD;

    for (start(); ok(); next()) {
        const MATRIX<double>& dsh  = dshape();
        const vector<double>& N    = shape();
        double                w    = get_weight();
        int                   n    = nb_nodes();

        // Interpolate convection velocity at this Gauss point
        vector<double> u(_dim, 0.0);
        for (int i = 0; i < n && i * _dim < (int)velocity_n.size(); i++)
            for (int d = 0; d < _dim; d++)
                u[d] += N[i] * velocity_n[i * _dim + d];

        double vel2 = 0.0;
        for (int d = 0; d < _dim; d++) vel2 += u[d] * u[d];
        if (vel2 < VT2) continue;   // negligible velocity — skip GP

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                // (u_n · ∇) N_j
                double ugrad = 0.0;
                for (int d = 0; d < _dim; d++) ugrad += u[d] * dsh(d, j);

                for (int di = 0; di < _dim; di++) {
                    int I = i * _dim + di;
                    int J = j * _dim + di;
                    Kc(I, J) += rho * N[i] * ugrad * w;
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Full P1/P1 Stokes system + convection block added to velocity partition.
// ---------------------------------------------------------------------------
void NAVIER_STOKES_ELEMENT::compute_internal_reac(MATRIX<double>& stiff,
                                                  vector<double>& res)
{
    // 1. Build stabilised Stokes mixed system  [ Kuu -B^T / B -τMp ]
    STOKES_ELEMENT::compute_internal_reac(stiff, res);

    // 2. Add convection to the velocity-velocity block (top-left n_dofs×n_dofs)
    if (!velocity_n.empty()) {
        MATRIX<double> Kc(n_dofs, n_dofs);
        compute_convection_matrix(Kc);
        for (int i = 0; i < n_dofs; i++)
            for (int j = 0; j < n_dofs; j++)
                stiff(i, j) += Kc(i, j);
    }
}
