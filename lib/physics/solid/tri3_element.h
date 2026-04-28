#ifndef _TRI3_ELEMENT_H_
#define _TRI3_ELEMENT_H_

#include "solid_element.h"

class TRI3_ELEMENT : public SOLID_ELEMENT
{
protected:

public:
    TRI3_ELEMENT();
    virtual ~TRI3_ELEMENT();

    virtual void setup_dofs();
};

#endif
