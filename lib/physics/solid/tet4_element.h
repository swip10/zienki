#ifndef _TET4_ELEMENT_H_
#define _TET4_ELEMENT_H_

#include "solid_element.h"

class TET4_ELEMENT : public SOLID_ELEMENT
{
protected:

public:
    TET4_ELEMENT();
    virtual ~TET4_ELEMENT();

    virtual void setup_dofs();
};

#endif
