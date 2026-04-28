#ifndef _BC_ROBIN_H_
#define _BC_ROBIN_H_

#include "boundary_condition.h"

class BC_ROBIN : public BoundaryCondition
{
protected:
    double alpha;        // Robin coefficient (penalty parameter)
    double reference_value;  // Reference value for constraint

public:
    BC_ROBIN();
    BC_ROBIN(string bName, string dofType, double alpha_val, double ref_val = 0.0);
    virtual ~BC_ROBIN();

    void set_robin_coefficient(double a) { alpha = a; }
    void set_reference_value(double val) { reference_value = val; }

    double get_alpha() const { return alpha; }
    double get_reference_value() const { return reference_value; }

    virtual void apply_to_element(ELEMENT* elem, MATRIX<double>& stiffness, vector<double>& force_vector);
    virtual void apply_to_mesh(MESH* mesh);
};

#endif
