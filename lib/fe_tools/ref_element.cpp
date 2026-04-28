#include "ref_element.h"

REF_ELEMENT::REF_ELEMENT() {}

REF_ELEMENT::~REF_ELEMENT() {
    for (std::vector< REF_GAUSS_POINT* >::iterator it = ref_gp.begin() ; it != ref_gp.end(); ++it)
        delete (*it);
    ref_gp.clear();
}

void REF_ELEMENT::set_integration_rule(integration_rules *inte) {
    integ=inte;
    int nb_GaussPts = integ->get_number_of_points();
    ref_gp.resize(nb_GaussPts);
    for(int iGp=0;iGp<nb_GaussPts;iGp++) {
        if(ref_gp[iGp])
            delete ref_gp[iGp];
        ref_gp[iGp]= new REF_GAUSS_POINT;
    }
}

void REF_ELEMENT::set_shape_functions(shape_functions *sF)
{
    sf=sF;
}

void REF_ELEMENT::init()
{
    for(int nip=0; nip<(int)ref_gp.size(); nip++)
    {
        compute_shapes(nip);
        set_weight(nip);
    }
}

void REF_ELEMENT::compute_shapes(int &ip)
{
    if(!integ || !sf)
        cout<< "STOPP CRITICAL ERROR "<<endl;

    double *val;
    val=sf->evaluate_functions(integ->get_coordinates(ip));
    REF_GAUSS_POINT *cref_gp; cref_gp=get_ref_gp(ip);
    cref_gp->set_shape(val,sf->get_nb_shape_functions());
    delete [] val;

    val=sf->evaluate_grads(integ->get_coordinates(ip));
    cref_gp->set_ds(val,sf->get_nb_shape_functions(), sf->get_space_dim());
    delete [] val;
}


void REF_ELEMENT::set_weight(int &ip)
{
    get_ref_gp(ip)->set_weight(integ->get_weight(ip));
}
