#include "elastic_material.h"
#include <cmath>

ELASTIC_MATERIAL::ELASTIC_MATERIAL() : MATERIAL(), E(1.0), nu(0.3)
{
    mat_name = "elastic_isotropic";
    properties["E"] = E;
    properties["nu"] = nu;
}

ELASTIC_MATERIAL::ELASTIC_MATERIAL(double young_modulus, double poisson_ratio)
    : MATERIAL(), E(young_modulus), nu(poisson_ratio)
{
    mat_name = "elastic_isotropic";
    properties["E"] = E;
    properties["nu"] = nu;
}

ELASTIC_MATERIAL::~ELASTIC_MATERIAL()
{
}

void ELASTIC_MATERIAL::compute_stress(const vector<double>& strain, vector<double>& stress) const
{
    // For 2D plane strain: stress = C * strain
    // sigma_x = lambda*(eps_x+eps_y) + 2*mu*eps_x
    // sigma_y = lambda*(eps_x+eps_y) + 2*mu*eps_y
    // tau_xy = 2*mu*gamma_xy

    double lambda = get_lambda();
    double mu = get_mu();

    if (strain.size() >= 3) {
        stress.resize(3);
        stress[0] = lambda * (strain[0] + strain[1]) + 2.0 * mu * strain[0];
        stress[1] = lambda * (strain[0] + strain[1]) + 2.0 * mu * strain[1];
        stress[2] = 2.0 * mu * strain[2];
    }
}

void ELASTIC_MATERIAL::get_stiffness_matrix_2d_plane_strain(MATRIX<double>& C) const
{
    double lambda = get_lambda();
    double mu = get_mu();

    C.resize(3, 3);
    
    // Isotropic elasticity matrix for plane strain
    C(0, 0) = lambda + 2.0 * mu;
    C(0, 1) = lambda;
    C(0, 2) = 0.0;
    C(1, 0) = lambda;
    C(1, 1) = lambda + 2.0 * mu;
    C(1, 2) = 0.0;
    C(2, 0) = 0.0;
    C(2, 1) = 0.0;
    C(2, 2) = mu;
}

void ELASTIC_MATERIAL::get_stiffness_matrix_3d(MATRIX<double>& C) const
{
    double lambda = get_lambda();
    double mu = get_mu();

    C.resize(6, 6);
    
    // Isotropic elasticity matrix for 3D
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
            C(i, j) = 0.0;
        }
    }

    C(0, 0) = lambda + 2.0 * mu;
    C(1, 1) = lambda + 2.0 * mu;
    C(2, 2) = lambda + 2.0 * mu;
    C(0, 1) = lambda;
    C(0, 2) = lambda;
    C(1, 0) = lambda;
    C(1, 2) = lambda;
    C(2, 0) = lambda;
    C(2, 1) = lambda;
    C(3, 3) = mu;
    C(4, 4) = mu;
    C(5, 5) = mu;
}
