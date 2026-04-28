#ifndef _INTEGRATION_H_
#define _INTEGRATION_H_

#include "gauss_point.h"
#include "ref_element.h"
#include "eigen_interface.h"
#include <math.h>

class INTEGRATION
{
protected:
    vector<GAUSS_POINT*> gp;
    GAUSS_POINT *cgp;
    int current_ip;

    REF_ELEMENT *ref_elem;

public:
    INTEGRATION ();
    virtual ~INTEGRATION();

    void set_ref_element(REF_ELEMENT *ref_el);

    void compute_jacob(MATRIX<double> &coords);
    void compute_jacob_boundary(MATRIX<double> &coords, int phys_dim);

    void start(MATRIX<double> &coords);
    void start_boundary(MATRIX<double> &coords, int phys_dim);
    void next(MATRIX<double> &coords);
    void next_boundary(MATRIX<double> &coords, int phys_dim);
    int ok();
    void start();
    void next();

    const vector<double> &shape() const {return ref_elem->get_ref_gp(current_ip)->shape();}
    const MATRIX<double>& dshape() const {return cgp->dshape();}
    const MATRIX<double>& ref_dshape() const {return ref_elem->get_ref_gp(current_ip)->dS();}
    
    // Accessor methods for current Gauss point properties
    double get_volume() const {return cgp->get_volume();}  // Returns detJ * weight
    double get_detJ() const {return cgp->get_detJacob();}   // Returns just detJ

    void integrate(double &res) {res*=cgp->get_volume();}
    void integrate(MATRIX<double> &res) {res*=cgp->get_volume();}

    int nb_gp() {return gp.size();}
    int nb_shapes() const {return ref_elem->nb_shape();}
    int dim() {return ref_elem->dim();}
    int get_current_ip() const {return current_ip;}
};

#endif
