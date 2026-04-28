#ifndef _QUAD4_ELEMENT_H_
#define _QUAD4_ELEMENT_H_

#include "solid_element.h"

class QUAD4_ELEMENT : public SOLID_ELEMENT
{
protected:

public:
    QUAD4_ELEMENT();
    virtual ~QUAD4_ELEMENT();

    virtual void setup_dofs();
};

#endif
