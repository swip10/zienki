#ifndef _BC_NEUMANN_H_
#define _BC_NEUMANN_H_

#include "boundary_condition.h"

class BC_NEUMANN : public BoundaryCondition
{
protected:
    vector<string> _dof_names;   // DOF types to receive force, e.g. {"VX"} or {"P"}
    double _traction_value;      // Traction / pressure value

public:
    BC_NEUMANN();
    virtual ~BC_NEUMANN();

    virtual void apply_to_mesh(MESH* mesh) override;
    virtual void setInputs(vector<string>* inputs) override;
};

#endif
