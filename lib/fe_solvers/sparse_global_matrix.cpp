#include "sparse_global_matrix.h"


SPARSE_GLOBAL_MATRIX::SPARSE_GLOBAL_MATRIX() : GLOBAL_MATRIX() {;}

double& SPARSE_GLOBAL_MATRIX::operator() (int i, int j)
{
    cout << i << j << "to do" << endl;
    throw zienkiError::NotImplementedException();
}

void SPARSE_GLOBAL_MATRIX::initialise_structure()
{
    // to do
    // boucle sur les elements et regarder si les ranki rankj existent ou les ajouter
}

//check_if_exist()
// cout << "The position of 20 using lower_bound "
//"(in multiple occurrence case) : ";
//cout << lower_bound(arr2.begin(), arr2.end(), 20)

void SPARSE_GLOBAL_MATRIX::store(ELEMENT& ele, MATRIX<double>& mat)
{
    // a ameliorer avec un vrai stockage
    int igm, jgm;
    for(unsigned int idof=0; idof<mat.m(); idof++) {
        igm=ele.dof[idof]->rank();
        for(unsigned int jdof=0; jdof<mat.n(); jdof++) {
            jgm=ele.dof[jdof]->rank();
            gm(igm,jgm)+=mat(idof,jdof);
        }
    }
    return;
    //to do - avec surcharge de l operateur ()
    SPARSE_GLOBAL_MATRIX sgm=*this;
    for(unsigned int idof=0; idof<mat.m(); idof++) {
        igm=ele.dof[idof]->rank();
        for(unsigned int jdof=0; jdof<mat.n(); jdof++) {
            jgm=ele.dof[jdof]->rank();
            sgm(igm,jgm)+=mat(idof,jdof);
        }
    }
}
