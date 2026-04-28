#ifndef _ARMADILLO_INTERFACE_H_
#define _ARMADILLO_INTERFACE_H_

#include "sparse_direct_matrix.h"

class ARMADILLO_INTERFACE : public SPARSE_DIRECT_MATRIX
{
protected:

public:
    ARMADILLO_INTERFACE();
    virtual ~ ARMADILLO_INTERFACE() {;}
};

#endif
