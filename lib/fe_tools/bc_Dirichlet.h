#ifndef _BCDirichlet_H_
#define _BCDirichlet_H_

#include "factory.h"
#include "boundary_condition.h"


class BCDirichlet : public BoundaryCondition
{
protected:
    double _fixed_value;
    vector<string> _dof_names; // DOF types to fix, e.g. {"VX","VY"} or {"P"}

    // For pressure Dirichlet in mixed formulations: add boundary integral
    // -p_BC * integral(N_i * n_d * ds) to velocity DOFs
    void apply_pressure_boundary_integral();

public:
    BCDirichlet();
    virtual ~BCDirichlet() {;}

    virtual void setInputs(vector<string>* inputs) override;
    virtual void apply_to_mesh(MESH* mesh) override;
};

#endif
