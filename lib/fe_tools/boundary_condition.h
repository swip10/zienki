#ifndef _BoundaryCondition_H_
#define _BoundaryCondition_H_

#include "factory.h"
#include "bc_Value.h"
#include "mesh.h"
#include "matrix.h"

class BoundaryCondition
{
protected:
    string boundaryName;
    string dofType;
    BCValue *value;
    vector<ELEMENT*> *boundaries;

public:

    BoundaryCondition();
//    BoundaryCondition(string bName, string dofTypeName, string formula);
    virtual ~BoundaryCondition();

    virtual void apply_to_element(ELEMENT* elem) {}
    virtual void apply_to_mesh(MESH* mesh) {}

    void associateBoundaryElements(MESH *mesh);
    void mapDofToNodeIfExists();
    virtual void apply_bc();
    virtual void setInputs(vector<string> * inputs);
};

#endif
