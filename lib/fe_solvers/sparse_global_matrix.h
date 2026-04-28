#ifndef _SPARSE_GLOBAL_MATRIX_H_
#define _SPARSE_GLOBAL_MATRIX_H_

#include "global_matrix.h"
#include "constants.h"

class SPARSE_GLOBAL_MATRIX : public GLOBAL_MATRIX
{
protected:
    vector<int> irn;
    vector<int> jcn;
    vector<double> a,rh;

public:
    SPARSE_GLOBAL_MATRIX();
    virtual ~ SPARSE_GLOBAL_MATRIX() {;}

    double& operator() (int i, int j);
    virtual void initialise_structure();

    // to do virtual void global_matrix_structure_change();

    virtual void store(ELEMENT& ele, MATRIX<double>& mat);
    virtual void solve() {;}
};

#endif
