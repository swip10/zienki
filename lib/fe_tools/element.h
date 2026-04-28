#ifndef _ELEMENT_H_
#define _ELEMENT_H_

#include "node.h"
#include "integration.h"
#include "dof.h"

class NODE;

class ELEMENT
{
protected:
    //list<ELEMENT*> subElems;
    //MATRIX<double> coords; //ou MATRIX<double> coords =MATRIX<double>(0,0);
    vector<NODE*> nodes;
    int _dim;

    INTEGRATION *integration;
    REF_ELEMENT *pressure_ref_elem;

    virtual void start(MATRIX<double> &coords);
    virtual void next(MATRIX<double> &coords);
    virtual void start();
    virtual void next();

public:
    ELEMENT ();
    ELEMENT (vector<NODE*> *nds);
    virtual ~ELEMENT();

    virtual void set_nodes(vector<NODE*> *nds);
    void get_coords(MATRIX<double> &mat); //on fait le choix de ne pas la stocker
    NODE* get_node(int n) {return nodes[n];}
    vector<int> get_LocalToGlobal(); //TODO based on nodes id

    int nb_nodes() {return nodes.size();}
    int dim() const {return _dim; }
    virtual int ok();

    const vector<double>& shape() {return integration->shape();}
    const MATRIX<double> &dshape() {return integration->dshape();}
    const MATRIX<double>& ref_dshape() {return integration->ref_dshape();}
    
    // Accessor methods for current Gauss point
    double get_weight() {return integration->get_volume();}  // Returns detJ * weight
    double get_detJ() {return integration->get_detJ();}        // Returns just detJ

    void set_ref_element(REF_ELEMENT *ref_el) {integration->set_ref_element(ref_el);}
    void set_pressure_ref_element(REF_ELEMENT *ref_el) {pressure_ref_elem = ref_el;}
    const vector<double>& pressure_shape() {return pressure_ref_elem->get_ref_gp(integration->get_current_ip())->shape();}

    void integrate(double &res) {integration->integrate(res);}
    void integrate(MATRIX<double> &res) {integration->integrate(res);}
    void build_volume();

    // Boundary element iteration (1D element in phys_dim-D space)
    void start_boundary(MATRIX<double> &coords, int phys_dim) {integration->start_boundary(coords, phys_dim);}
    void next_boundary(MATRIX<double> &coords, int phys_dim) {integration->next_boundary(coords, phys_dim);}

    virtual void setup_dofs(); //a surcharger pour declarer des elements
    // Returns interpolation order for a given DOF field name (1=P1, 2=P2)
    virtual int get_field_order(const string& /*field_name*/) const { return (pressure_ref_elem) ? 2 : 1; }
    // initial dof in element with these two vectors
    // then create a vector in mesh class to create all the dof and affect rank
    vector<NODE*> map_dof_to_node;
    vector<string> dof_type;
    vector<DOF*> dof;
    uint nb_dofs() {return dof.size();}
    vector<double> get_dof_values();
    void set_dof_internal_reaction(vector<double> internal_reac);


    void do_test();
    virtual void compute_internal_reac(MATRIX<double> &stiff, vector<double> &res);
};

// *************** ELEMENT_2DP1 ***************
class ELEMENT_2DP1 : public ELEMENT
{
protected:
public:
    ELEMENT_2DP1();
    ELEMENT_2DP1 (vector<NODE*> *nds);
    virtual ~ELEMENT_2DP1() {}
};

// *************** ELEMENT_2DP2 ***************
class ELEMENT_2DP2 : public ELEMENT
{
protected:
public:
    ELEMENT_2DP2() {;}
    virtual ~ELEMENT_2DP2() {}
};

// *************** ELEMENT_3DP1 ***************
class ELEMENT_3DP1 : public ELEMENT
{
protected:
public:
    ELEMENT_3DP1() {;}
    virtual ~ELEMENT_3DP1() {}
};

// *************** ELEMENT_3DP2 ***************
class ELEMENT_3DP2 : public ELEMENT
{
protected:
public:
    ELEMENT_3DP2() {;}
    virtual ~ELEMENT_3DP2() {}
};

#endif
