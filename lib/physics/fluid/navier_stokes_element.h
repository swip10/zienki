#ifndef _NAVIER_STOKES_ELEMENT_H_
#define _NAVIER_STOKES_ELEMENT_H_

#include "stokes_element.h"
#include "fluid_solver_constants.h"
#include <vector>

/*
 * Steady Navier-Stokes element — P1/P1 stabilised + linearised convection.
 *
 * System per element (Oseen linearisation around velocity_n):
 *   [ Kuu+Kconv  -B^T ] {u}   {fu}
 *   [     B      -τMp ] {p} = {fp}
 *
 * Inherits DOF setup and pressure-stabilised Stokes assembly from STOKES_ELEMENT.
 * Factory key: "navier_stokes"
 */
class NAVIER_STOKES_ELEMENT : public STOKES_ELEMENT
{
protected:
    vector<double> velocity_n;  // linearisation point (previous iteration / step)
    double rho;                 // fluid density [kg/m³]

public:
    NAVIER_STOKES_ELEMENT();
    virtual ~NAVIER_STOKES_ELEMENT();

    void set_density(double density)                        { rho = density; }
    void set_previous_velocity(const vector<double>& v)    { velocity_n = v; }
    double get_density() const                             { return rho; }

    // Convection matrix: ∫ ρ (u_n·∇)N_j · N_i dΩ  (velocity DOFs only)
    virtual void compute_convection_matrix(MATRIX<double>& Kc);

    virtual void compute_internal_reac(MATRIX<double>& stiff,
                                       vector<double>& res) override;
};

#endif
