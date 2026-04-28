#ifndef _HOMEMADE_INTERFACE_H
#define _HOMEMADE_INTERFACE_H

#include "sparse_direct_matrix.h"
#include <math.h>
#include <float.h>

//----------------------------------------------------------------------------
// Symmetric sparse storage by line
// Indexes are for C/C++ (ie. beginning with 0)
// column_pointers : cumulative size of the upper triangle rows
//                   (beginning with and including the diagonal term)
// not_null        : column indexes of non_zero elements
//                   by increasing order
//
// Example:
//
// * *   * *         column_pointers: 0 4 7 10 11 13 14
//   * *     *       not_null: 0 1 3 4 1 2 5 2 4 5 3 4 5 5
//     *   * *
//       *
//         * *
//           *
//
//----------------------------------------------------------------------------

/*
  A generic sparse solver. This core may then be used for other various classes.
*/

class HOMEMADE_INTERFACE : public SPARSE_DIRECT_MATRIX
{
protected:

public:
    HOMEMADE_INTERFACE() {;}
    virtual ~ HOMEMADE_INTERFACE() {;}

    struct INFO {
      double piv_min,piv_max;
      double apiv_min,apiv_max;
      string diagnostic;
    };

    virtual int  position_sparse(int col,int begin,int end,int*);
    virtual bool factorize_sparse(int, int, int*, int*, int*, double*, double*, int* inverse_dof_order=NULL, INFO *info=NULL);
    virtual bool solve_sparse(int,int,const int*,const int*,const double*,const double*,double*);
    virtual bool solve_sparse_from(int,int,int,int*,int*,double*,double*,double*);

    virtual void solve_kernel_sparse(int,int,int*,int*,double*,double*);
    virtual void prepare_kernel_sparse(int dim,int ker,int* column_pointers, int* not_null,double* triangle);
    virtual void end_kernel_sparse(int, int, int*, int*, double*);

};

#endif
