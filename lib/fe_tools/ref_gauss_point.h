#ifndef _REF_GAUSS_POINTS_H_
#define _REF_GAUSS_POINTS_H_

#include "factory.h"
#include "matrix.h"

class REF_GAUSS_POINT
{
protected:
    vector<double> _shape;
    MATRIX<double> _dS; //dshape (dNj/dxi)
    double _weight;

public:
    REF_GAUSS_POINT ();
    virtual ~REF_GAUSS_POINT() {;}

    void set_weight(double weight) {_weight=weight;}
    void set_shape(double const * const sh, int const &nb_shape);
    void set_ds(double const * const dS, int const &nb_shape,int const &dim);

    const double &weight() { return _weight; }
    const vector<double> &shape() {return _shape;}
    const MATRIX<double> &dS() {return _dS;}
};

#endif
