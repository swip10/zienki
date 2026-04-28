#include "fluid_material.h"

FLUID_MATERIAL::FLUID_MATERIAL() : MATERIAL(), mu(0.001), rho(1.0), kappa(1.0)
{
    mat_name = "fluid";
    properties["mu"] = mu;
    properties["rho"] = rho;
    properties["kappa"] = kappa;
}

FLUID_MATERIAL::FLUID_MATERIAL(double viscosity, double density)
    : MATERIAL(), mu(viscosity), rho(density), kappa(1.0)
{
    mat_name = "fluid";
    properties["mu"] = mu;
    properties["rho"] = rho;
    properties["kappa"] = kappa;
}

FLUID_MATERIAL::~FLUID_MATERIAL()
{
}

void FLUID_MATERIAL::get_stiffness_matrix(MATRIX<double>& C) const
{
    // For fluids, the viscous contribution matrix (not typically called stiffness)
    C.resize(3, 3);
    C.zeros();
    
    for (int i = 0; i < 3; i++) {
        C(i, i) = mu;
    }
}
