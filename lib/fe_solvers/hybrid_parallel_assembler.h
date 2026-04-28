#ifndef _HYBRID_PARALLEL_ASSEMBLER_H_
#define _HYBRID_PARALLEL_ASSEMBLER_H_

#include "assembler.h"
#include "parallel_manager.h"
#include <omp.h>

// Hybrid MPI+OpenMP assembler.
// All ranks share the full mesh. Each rank assembles a round-robin
// subset of elements with OpenMP threads, then contributions are
// reduced across ranks. Works with 1 or N processes, 1 or M threads.
class HYBRID_PARALLEL_ASSEMBLER : public ASSEMBLER
{
protected:
    PARALLEL_MANAGER* pm;
    int num_threads;

public:
    HYBRID_PARALLEL_ASSEMBLER();
    virtual ~HYBRID_PARALLEL_ASSEMBLER();

    void set_parallel_manager(PARALLEL_MANAGER* p) { pm = p; }

    void assemble() override;
    void apply_boundary_conditions() override;
    void solve() override;
};

#endif
