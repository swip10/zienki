#include "ref_gauss_point.h"

REF_GAUSS_POINT::REF_GAUSS_POINT() {}

void REF_GAUSS_POINT::set_shape(double const * const sh, int const &nb_shape)
{
    _shape.resize(nb_shape);
    for(int i=0;i<nb_shape;i++) {
        _shape[i]=*(sh + i);
    }
}

void REF_GAUSS_POINT::set_ds(double const * const dS, int const &nb_shape, int const &dim)
{
    _dS.resize(dim,nb_shape);
    for(int i=0;i<dim;i++) {
        for(int j=0;j<nb_shape;j++) {
            _dS(i,j)=*(dS+(i+j*dim));
        }
    }
}
