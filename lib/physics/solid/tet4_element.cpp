#include "tet4_element.h"
#include "factory.h"

Declare_Object(ELEMENT, TET4_ELEMENT, tet4);

TET4_ELEMENT::TET4_ELEMENT() : SOLID_ELEMENT()
{
    _dim = 3;
    n_dofs = 12; // 4 nodes * 3 DOFs per node
}

TET4_ELEMENT::~TET4_ELEMENT()
{
}

void TET4_ELEMENT::setup_dofs()
{
    SOLID_ELEMENT::setup_dofs();
}
