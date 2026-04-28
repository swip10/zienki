#ifndef _ELASTIC_MATERIAL_H_
#define _ELASTIC_MATERIAL_H_

#include "material.h"

class ELASTIC_MATERIAL : public MATERIAL
{
protected:
    double E;  // Young's modulus
    double nu; // Poisson's ratio

public:
    ELASTIC_MATERIAL();
    ELASTIC_MATERIAL(double young_modulus, double poisson_ratio);
    virtual ~ELASTIC_MATERIAL();

    void set_young_modulus(double E_val) { E = E_val; properties["E"] = E_val; }
    void set_poisson_ratio(double nu_val) { nu = nu_val; properties["nu"] = nu_val; }

    double get_young_modulus() const { return E; }
    double get_poisson_ratio() const { return nu; }

    // Get Lamé parameters
    double get_lambda() const { return E * nu / ((1.0 + nu) * (1.0 - 2.0 * nu)); }
    double get_mu() const { return E / (2.0 * (1.0 + nu)); }

    // Constitutive relation for isotropic linear elasticity
    virtual void compute_stress(const vector<double>& strain, vector<double>& stress) const;

    // 2D plane strain stiffness matrix
    virtual void get_stiffness_matrix_2d_plane_strain(MATRIX<double>& C) const;

    // 3D stiffness matrix
    virtual void get_stiffness_matrix_3d(MATRIX<double>& C) const;

    virtual void get_stiffness_matrix(MATRIX<double>& C) const { get_stiffness_matrix_3d(C); }

};

#endif
