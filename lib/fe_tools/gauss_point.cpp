#include "gauss_point.h"

GAUSS_POINT::GAUSS_POINT() {}

void GAUSS_POINT::set_detJacob(double const &detJacob)
{
    _detJacob=detJacob;
}

void GAUSS_POINT::set_dshape(MATRIX<double> &dshape)
{
    _dshape.resize(dshape.m(),dshape.n());
    _dshape=dshape;
}
