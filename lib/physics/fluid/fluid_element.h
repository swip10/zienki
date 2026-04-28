#ifndef _FLUID_ELEMENT_H_
#define _FLUID_ELEMENT_H_

#include "element.h"
#include "fluid_material.h"
#include <stdexcept>

class FLUID_ELEMENT : public ELEMENT
{
protected:
    FLUID_MATERIAL *material;
    int n_dofs;
    int n_pressure_dofs;
    bool mixed_formulation;  // true for velocity-pressure (P2/P1), false for standard
    
    /**
     * @brief Validate that material property is set
     * @throws std::runtime_error if material is nullptr
     */
    void validate_material() const {
        if (!material) {
            throw std::runtime_error(
                "FLUID_ELEMENT: Material property not set. "
                "Call set_material() before computing matrices."
            );
        }
    }

public:
    FLUID_ELEMENT();
    virtual ~FLUID_ELEMENT();

    void set_material(FLUID_MATERIAL *mat) { material = mat; }
    FLUID_MATERIAL* get_material() { return material; }

    void set_mixed_formulation(bool is_mixed) { mixed_formulation = is_mixed; }
    bool is_mixed() const { return mixed_formulation; }

    virtual void setup_dofs();
    virtual void compute_internal_reac(MATRIX<double> &stiff, vector<double> &res);

    // Compute velocity-pressure coupling matrix (non-const because they iterate through integration)
    virtual void compute_velocity_matrix(MATRIX<double>& Kuu);
    virtual void compute_pressure_matrix(MATRIX<double>& Kpp);
    virtual void compute_coupling_matrix(MATRIX<double>& Kup);

    // Mixed formulation matrices (non-const due to iteration)
    virtual void compute_global_mixed_matrix(MATRIX<double>& K_mixed);
    virtual void compute_B_matrix(MATRIX<double>& B);
    virtual void compute_BT_matrix(MATRIX<double>& BT);

    int get_n_dofs() const { return n_dofs; }
    int get_n_pressure_dofs() const { return n_pressure_dofs; }
};

#endif
