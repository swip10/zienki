#ifndef _GAUSS_POINTS_H_
#define _GAUSS_POINTS_H_

#include "factory.h"
#include "matrix.h"

class GAUSS_POINT
{
protected:
    MATRIX<double> _dshape;
    double _detJacob;
    double _volume;

public:
    GAUSS_POINT ();
    virtual ~GAUSS_POINT() {;}

    void set_detJacob(double const &detJacob);
    void set_dshape(MATRIX<double> &dshape);
    void set_volume(double &vol) {_volume=vol;}

    const double &get_detJacob() { return _detJacob;}
    const double &get_volume() { return _volume;}
    const MATRIX<double> &dshape() const {return _dshape;}
};

#endif
