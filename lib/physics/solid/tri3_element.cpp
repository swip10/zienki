#include "tri3_element.h"
#include "factory.h"

Declare_Object(ELEMENT, TRI3_ELEMENT, tri3);

TRI3_ELEMENT::TRI3_ELEMENT() : SOLID_ELEMENT()
{
    _dim = 2;
    n_dofs = 6; // 3 nodes * 2 DOFs per node
}

TRI3_ELEMENT::~TRI3_ELEMENT()
{
}

void TRI3_ELEMENT::setup_dofs()
{
    SOLID_ELEMENT::setup_dofs();
}
