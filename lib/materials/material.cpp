#include "material.h"
#include <iostream>

MATERIAL::MATERIAL() : mat_id(-1), mat_name("default")
{
}

MATERIAL::~MATERIAL()
{
}

void MATERIAL::compute_stress(const vector<double>& strain, vector<double>& stress) const
{
    // Default: linear elastic (to be overridden in subclasses)
    stress = strain;
}

void MATERIAL::get_stiffness_matrix(MATRIX<double>& C) const
{
    // Default: identity matrix (to be overridden in subclasses)
    C.identity();
}
