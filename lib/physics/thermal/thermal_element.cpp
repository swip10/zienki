#include "thermal_element.h"

Declare_Object(ELEMENT,THERMAL_ELEMENT,thermal);

THERMAL_ELEMENT::THERMAL_ELEMENT() : ELEMENT()
{
    ;
}

void THERMAL_ELEMENT::setup_dofs()
{
    //on choisit 1 dof par noeud
    int nb_dof=nb_nodes();
    dof_type.resize(nb_dof);
    map_dof_to_node.resize(nb_dof);
    dof.resize(nb_dof);

    for(int i=0;i<nb_dof;i++){
        dof_type[i]="TP";
        map_dof_to_node[i]=get_node(i);
    }
}


void THERMAL_ELEMENT::compute_internal_reac(MATRIX<double> &stiff, vector<double> &res)
{
    MATRIX<double> K; K.resize(nb_dofs(), nb_dofs());
    MATRIX<double> mat;
    get_coords(mat);
//    cout<<"coord elem" <<endl; mat.print();
    for(start(); ok(); next())
    {
        MATRIX<double> dsh = dshape();
//        dsh.print();
//        vector<double> sh = shape(); cout<<"shape"<< sh.size()<<endl;
//        for(unsigned int i=0; i<sh.size(); i++) {cout<<sh[i];}
//        cout<<endl;
        for(int inode=0; inode<nb_nodes(); inode++) {
            for(int jnode=0; jnode<nb_nodes(); jnode++) {
                K(inode, jnode) = 0.;
                for(int kdim=0; kdim<dim(); kdim++) {
                    K(inode,jnode) += dsh(kdim,inode)*dsh(kdim,jnode);
                }
            }
        }
        integrate(K);
        stiff+=K;
    }
}
