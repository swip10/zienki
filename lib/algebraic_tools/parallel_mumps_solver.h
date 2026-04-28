#ifndef _PARALLEL_MUMPS_SOLVER_H_
#define _PARALLEL_MUMPS_SOLVER_H_

#include <mpi.h>
#include <dmumps_c.h>
#include <vector>
#include "parallel_manager.h"
#include "matrix.h"

using namespace std;

#define JOB_INIT -1
#define JOB_ANALYZE_FACTORIZE 4
#define JOB_SOLVE 3
#define JOB_END -2

/**
 * @brief Parallel direct solver using MUMPS
 * 
 * MUMPS (Multifrontal Massively Parallel Sparse direct Solver)
 * is a robust parallel sparse direct solver suitable for:
 * - Large sparse systems from FEM
 * - Both symmetric and unsymmetric problems
 * - GPU acceleration (optional)
 * 
 * Features:
 * - Distributed or centralized input/output
 * - Automatic symmetric analysis
 * - Out-of-core capability for huge problems
 * - Information about numerical stability
 */
class PARALLEL_MUMPS_SOLVER
{
protected:
    DMUMPS_STRUC_C id;
    PARALLEL_MANAGER* pm;
    
    // Problem data
    int n;                          // System size
    int nnz;                        // Number of non-zeros
    vector<int> irn, jcn;          // Row and column indices (1-based)
    vector<double> a;              // Matrix values
    vector<double> rhs;            // Right-hand side
    vector<double> solution;       // Solution vector
    
    // Options
    bool use_dense_output;         // Gather solution on rank 0
    bool use_out_of_core;          // Use disk for large data
    int icntl_14;                  // Memory percentage increase

public:
    PARALLEL_MUMPS_SOLVER();
    virtual ~PARALLEL_MUMPS_SOLVER();

    /**
     * @brief Set parallel manager
     */
    void set_parallel_manager(PARALLEL_MANAGER* p) { pm = p; }

    /**
     * @brief Initialize solver
     * 
     * Must be called once at the beginning.
     * Sets up MUMPS parameters and MPI communicator.
     */
    void initialize();

    /**
     * @brief Set system size and allocate space
     */
    void set_system_size(int system_size) { n = system_size; }

    /**
     * @brief Input matrix in COO (coordinate) format
     * 
     * @param rows Row indices (0-based, will be converted to 1-based for MUMPS)
     * @param cols Column indices (0-based)
     * @param vals Matrix values
     * @param nz Number of non-zeros
     */
    void set_matrix(const vector<int>& rows, const vector<int>& cols,
                    const vector<double>& vals, int nz);

    /**
     * @brief Set right-hand side vector
     */
    void set_rhs(const vector<double>& b);

    /**
     * @brief Solve the system Ax = b
     * 
     * Performs:
     * 1. Analysis (symbolic factorization)
     * 2. Factorization (numerical factorization)
     * 3. Solve
     * 
     * @return true if solve successful
     */
    bool solve();

    /**
     * @brief Get solution vector
     * 
     * @param x Output solution (on rank 0 only)
     * @return true if retrieved successfully
     */
    bool get_solution(vector<double>& x) const;

    /**
     * @brief Get solution on a specific rank
     */
    vector<double> get_solution_on_rank(int rank) const;

    /**
     * @brief Print solver statistics
     */
    void print_statistics() const;

    /**
     * @brief Get error information
     * @return MUMPS info code
     */
    int get_info_error() const { return id.info[0]; }

    /**
     * @brief Enable/disable out-of-core computation
     */
    void set_out_of_core(bool enable) { use_out_of_core = enable; }

    /**
     * @brief Set memory increase percentage
     */
    void set_memory_increase(int percent) { icntl_14 = percent; }

    /**
     * @brief Finalize solver and free memory
     */
    void finalize();

private:
    /**
     * @brief Analyze and factorize matrix
     */
    bool analyze_and_factorize();

    /**
     * @brief Solve system
     */
    bool solve_system();

    /**
     * @brief Set MUMPS options
     */
    void set_default_options();

    /**
     * @brief Convert 0-based indices to 1-based for MUMPS
     */
    void convert_indices_to_1based();
};

#endif
