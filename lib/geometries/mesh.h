#ifndef _MESH_H_
#define _MESH_H_

#include "element.h"
#include "global_matrix.h"
#include "dof.h"
#include <set>
#include <map>

class GLOBAL_MATRIX;

class MESH
{
protected:
    vector<ELEMENT*> elements; //elements list
    vector<NODE*> nodes; //nodes list
    vector<DOF*> dof;
    map<string, vector<ELEMENT*>> boundaries;

public:
    MESH();
    virtual ~MESH();

    MESH(const MESH&) = delete;
    void make_femTools(); //give pointer for integrations and shape to elements

    void add_node(NODE* nd) {nd->set_rank(nb_nodes()); nodes.push_back(nd);}
    NODE * get_node(int i) {return nodes[i];}
    int nb_nodes() {return nodes.size();}

    void get_nodes(vector<int> ids, vector<NODE*> &nds);

    void add_elem(ELEMENT* el) {elements.push_back(el);}
    void add_boundary_elem(const string& name, ELEMENT* elem) { boundaries[name].push_back(elem); }
    ELEMENT * get_element(int i) {return elements[i];}
    int nb_elements() {return elements.size();}

    void init() {build_elements(); create_dofs(); build_volumes();
                initializeBoundaries();}
    void compute_internal_reaction(GLOBAL_MATRIX *K);

    DOF *get_dof(int i) {return dof[i];}
    int nb_dofs() {return dof.size();}

    vector<ELEMENT*>* getBoundaryByName(string name);
    void assign_boundary_ref_elements(REF_ELEMENT* ref_1d_P1, REF_ELEMENT* ref_1d_P2,
                                       REF_ELEMENT* ref_2d_P1, REF_ELEMENT* ref_2d_P2);

private:
    void build_elements(); //setup dofs
    void create_dofs();    //create dofs and store them in *this
    void build_volumes();  //setup integration
    void initializeBoundaries();
};

#endif
