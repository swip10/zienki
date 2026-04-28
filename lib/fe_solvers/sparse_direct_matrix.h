#ifndef _SPARSE_DIRECT_MATRIX_H_
#define _SPARSE_DIRECT_MATRIX_H_

#include "sparse_global_matrix.h"

class SPARSE_DIRECT_MATRIX : public SPARSE_GLOBAL_MATRIX
{
protected:

public:
    SPARSE_DIRECT_MATRIX();
    virtual ~ SPARSE_DIRECT_MATRIX() {;}
};

#endif
