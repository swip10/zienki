#ifndef _SPARSE_MUMPS_H_
#define _SPARSE_MUMPS_H_

#include "sparse_direct_matrix.h"

class PARALLEL_MANAGER;

class SPARSE_MUMPS : public SPARSE_DIRECT_MATRIX
{
public:
    SPARSE_MUMPS();
    virtual ~SPARSE_MUMPS() {}

    virtual void set_parallel_manager(PARALLEL_MANAGER* p) override { pm = p; }
    virtual void solve() override;

protected:
    PARALLEL_MANAGER* pm = nullptr;
};

#endif
