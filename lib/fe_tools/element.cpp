#include "element.h"
#include <iostream>
using namespace std;

Declare_Object(ELEMENT,ELEMENT,default);

ELEMENT::ELEMENT()
{
    _dim=0; nodes.resize(0);
    integration= new INTEGRATION;
    pressure_ref_elem = nullptr;
    map_dof_to_node.resize(0); dof_type.resize(0);
}

ELEMENT::ELEMENT(std::vector<NODE *> *nds): nodes(*nds), _dim(nodes[0]->dim()) {
    integration= new INTEGRATION;
    map_dof_to_node.resize(0); dof_type.resize(0);
}

ELEMENT::~ELEMENT()
{
    nodes.clear(); //nodes delete by the mesh
    delete integration;
}

void ELEMENT::set_nodes(std::vector<NODE*> *nds) {
    _dim=(*nds)[0]->dim();
    for(vector<NODE*>::iterator it = nds->begin(); it != nds->end(); ++it) {
        nodes.push_back(*it);
    }
}

void ELEMENT::start(MATRIX<double> &coords) {
    integration->start(coords);
}

void ELEMENT::next(MATRIX<double> &coords) {
    integration->next(coords);
}

void ELEMENT::start() {
    integration->start();
}

void ELEMENT::next() {
    integration->next();
}

int ELEMENT::ok() {
    return integration->ok();
}

void ELEMENT::get_coords(MATRIX<double> &mat)
{
    //return node_j in direction i
    mat.resize(dim(),nb_nodes());
    vector<double> vec;
    for(int j=0;j<nb_nodes();j++) {
        vec=get_node(j)->get_coords();
        for(int i=0;i<dim();i++) {
            mat(i,j)=vec[i];
        }
    }
}

void ELEMENT::do_test()
{
    for(start();ok();next())
    {
        cout<<"hello "<<endl;
    }
}

void ELEMENT::build_volume()
{
    double vol=0.;
    //build shape functions at all gauss points && compute det(jacob) and dshape
    MATRIX<double> coord;
    get_coords(coord);
    for(start(coord);ok();next(coord)) {
        double v=1.;
        integrate(v);
        vol+=v;
    }
}

vector<double> ELEMENT::get_dof_values()
{
    vector<double> res;
    for(vector<DOF*>::iterator it = dof.begin(); it != dof.end(); ++it) {
        res.push_back((*it)->dof_value());
    }
    if(nb_dofs() != res.size()) cerr << "ERROR when getting dof values " << endl;
    return res;
}

vector<int> ELEMENT::get_LocalToGlobal()
{
    vector<int> global_dofs;
    for(vector<DOF*>::iterator it = dof.begin(); it != dof.end(); ++it) {
        global_dofs.push_back((*it)->rank());
    }
    return global_dofs;
}

void ELEMENT::set_dof_internal_reaction(vector<double> internal_reac)
{
    uint i = 0;
    for(vector<DOF*>::iterator it = dof.begin(); it != dof.end(); ++it) {
        (*it)->set_internal_reaction(internal_reac[i]);
        i++;
    }
}

void ELEMENT::setup_dofs()
{
    cout<<"a surcharger en declarant le node et le nom du dof associe"<<endl;
    cout<<"remplir map_dof_to_node et dof_type"<<endl;
    cout<<"ERROR SHOULD NOT GO THERE !!!"<<endl;
}

void ELEMENT::compute_internal_reac(MATRIX<double> &stiff, vector<double> &res)
{
    cout<<"ERROR SHOULD NOT GO THERE compute internal reac !!!"<<endl;
}



//**************** ELEMENT_2DP1 **************

Declare_Object(ELEMENT,ELEMENT_2DP1,TRIANGLE);

ELEMENT_2DP1::ELEMENT_2DP1()
{
    _dim=2; nodes.resize(3);
}

ELEMENT_2DP1::ELEMENT_2DP1(std::vector<NODE *> *nds): ELEMENT(nds) {}

//**************** ELEMENT_2DP2 **************
Declare_Object(ELEMENT,ELEMENT_2DP1,Q_TRIANGLE);


//**************** ELEMENT_3DP1 **************
Declare_Object(ELEMENT,ELEMENT_2DP1,TETRA);


//**************** ELEMENT_3DP2 **************
Declare_Object(ELEMENT,ELEMENT_3DP2,Q_TETRA);
