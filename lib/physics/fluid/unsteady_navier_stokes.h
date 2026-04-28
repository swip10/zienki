#ifndef _UNSTEADY_NAVIER_STOKES_H_
#define _UNSTEADY_NAVIER_STOKES_H_

#include "navier_stokes_element.h"

/*
 * Unsteady (time-dependent) Navier-Stokes element — P1/P1, θ-method.
 *
 * Effective element stiffness per time step:
 *   K_eff = M/Δt + θ·(Kuu + Kconv)
 *
 * assembled inside the full mixed system.  The element RHS returns the
 * "inertia" contribution: res[v] = sum_w M(v,w)/Δt · u_n[w].
 * External forces are added by the assembler as usual.
 *
 * θ = 1   → implicit Euler (default)
 * θ = 0.5 → Crank–Nicolson
 *
 * Factory keys: "ns_unsteady"   (primary)
 *               "unsteady_ns"   (backward-compat alias)
 */
class UNSTEADY_NAVIER_STOKES : public NAVIER_STOKES_ELEMENT
{
protected:
    double time_step;
    double theta;   // implicit parameter: 1 = Euler, 0.5 = CN

public:
    UNSTEADY_NAVIER_STOKES();
    virtual ~UNSTEADY_NAVIER_STOKES();

    void set_time_step(double dt) { time_step = dt; }
    void set_theta(double t)      { theta     = t;  }

    // Mass matrix: M(I,J) = ∫ ρ N_i N_j dΩ  (velocity DOFs only)
    virtual void compute_mass_matrix(MATRIX<double>& M);

    virtual void compute_internal_reac(MATRIX<double>& stiff,
                                       vector<double>& res) override;
};

#endif
