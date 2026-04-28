#ifndef _SOLID_ELEMENT_H_
#define _SOLID_ELEMENT_H_

#include "element.h"
#include "elastic_material.h"

class SOLID_ELEMENT : public ELEMENT
{
protected:
    ELASTIC_MATERIAL *material;
    int n_dofs;

public:
    SOLID_ELEMENT();
    virtual ~SOLID_ELEMENT();

    void set_material(ELASTIC_MATERIAL *mat) { material = mat; }
    ELASTIC_MATERIAL* get_material() { return material; }

    virtual void setup_dofs(); 
    virtual void compute_internal_reac(MATRIX<double> &stiff, vector<double> &res);
    
    // Compute strain-displacement matrix B
    virtual void compute_B_matrix(MATRIX<double>& B_mat);
    
    // Compute element stiffness matrix
    virtual void compute_element_stiffness(MATRIX<double>& Ke);
    
    int get_n_dofs() const { return n_dofs; }
};

#endif
