#include "hex8_element.h"
#include "factory.h"

Declare_Object(ELEMENT, HEX8_ELEMENT, hex8);

HEX8_ELEMENT::HEX8_ELEMENT() : SOLID_ELEMENT()
{
    _dim = 3;
    n_dofs = 24; // 8 nodes * 3 DOFs per node
}

HEX8_ELEMENT::~HEX8_ELEMENT()
{
}

void HEX8_ELEMENT::setup_dofs()
{
    SOLID_ELEMENT::setup_dofs();
}
