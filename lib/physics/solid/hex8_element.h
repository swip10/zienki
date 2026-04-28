#ifndef _HEX8_ELEMENT_H_
#define _HEX8_ELEMENT_H_

#include "solid_element.h"

class HEX8_ELEMENT : public SOLID_ELEMENT
{
protected:

public:
    HEX8_ELEMENT();
    virtual ~HEX8_ELEMENT();

    virtual void setup_dofs();
};

#endif
