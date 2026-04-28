#ifndef _FLUID_MATERIAL_H_
#define _FLUID_MATERIAL_H_

#include "material.h"

class FLUID_MATERIAL : public MATERIAL
{
protected:
    double mu;       // Dynamic viscosity
    double rho;      // Density
    double kappa;    // Bulk modulus (for compressible flows)

public:
    FLUID_MATERIAL();
    FLUID_MATERIAL(double viscosity, double density);
    virtual ~FLUID_MATERIAL();

    void set_viscosity(double mu_val) { mu = mu_val; properties["mu"] = mu_val; }
    void set_density(double rho_val) { rho = rho_val; properties["rho"] = rho_val; }
    void set_bulk_modulus(double kappa_val) { kappa = kappa_val; properties["kappa"] = kappa_val; }

    double get_viscosity() const { return mu; }
    double get_density() const { return rho; }
    double get_bulk_modulus() const { return kappa; }

    virtual void get_stiffness_matrix(MATRIX<double>& C) const;
};

#endif
