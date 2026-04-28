#include "quad4_element.h"
#include "factory.h"

Declare_Object(ELEMENT, QUAD4_ELEMENT, quad4);

QUAD4_ELEMENT::QUAD4_ELEMENT() : SOLID_ELEMENT()
{
    _dim = 2;
    n_dofs = 8; // 4 nodes * 2 DOFs per node
}

QUAD4_ELEMENT::~QUAD4_ELEMENT()
{
}

void QUAD4_ELEMENT::setup_dofs()
{
    SOLID_ELEMENT::setup_dofs();
}
