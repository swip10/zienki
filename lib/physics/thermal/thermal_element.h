#ifndef _THERMAL_ELEMENT_H_
#define _THERMAL_ELEMENT_H_

#include "element.h"

class THERMAL_ELEMENT : public ELEMENT
{
protected:
    //list<ELEMENT*> subElems;
public:
    THERMAL_ELEMENT ();
    //virtual ~THERMAL_ELEMENT();

    virtual void setup_dofs(); //a surcharger pour declarer des elements

    virtual void compute_internal_reac(MATRIX<double> &stiff, vector<double> &res);
};

#endif
