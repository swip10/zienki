#include "boundary_condition.h"

Declare_Object(BoundaryCondition,BoundaryCondition,default);

BoundaryCondition::BoundaryCondition()
{
    value = new BCValue("nan");
    boundaryName = "bad";
    dofType = "val";
}

//BoundaryCondition::BoundaryCondition(): value(BCValue("nan"))
//{
//    boundaryName = "bad";
//    dofType = "val";
//}

//BoundaryCondition::BoundaryCondition(string bName, string dofTypeName, string formula) : value(BCValue(formula))
//{
//    boundaryName = bName;
//    dofType = dofTypeName;
//}

BoundaryCondition::~BoundaryCondition()
{
    delete value;
}

void BoundaryCondition::associateBoundaryElements(MESH *mesh)
{
    boundaries = mesh->getBoundaryByName(boundaryName);
}

void BoundaryCondition::mapDofToNodeIfExists()
{
}

void BoundaryCondition::apply_bc()
{
    ;
}

void BoundaryCondition::setInputs(vector<string> * inputs)
{
    ;
}
