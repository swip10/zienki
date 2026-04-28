#ifndef _REF_ELEMENT_H_
#define _REF_ELEMENT_H_

#include "integration_rules.h"
#include "shape_functions.h"
#include "ref_gauss_point.h"

class REF_ELEMENT
{
protected:
    vector<REF_GAUSS_POINT*> ref_gp;

    integration_rules *integ;
    shape_functions *sf;

public:
    REF_ELEMENT ();
    virtual ~REF_ELEMENT();

    int number_ref_gauss() {return ref_gp.size();}
    int nb_shape() const {return sf->get_nb_shape_functions();}
    int dim() {return sf->get_space_dim();}

    void set_integration_rule(integration_rules *inte);
    void set_shape_functions(shape_functions *sF);

    REF_GAUSS_POINT* get_ref_gp(int i) {return ref_gp[i];}

    void init();

protected:
    void compute_shapes(int &ip);
    void set_weight(int &ip);
};

#endif
