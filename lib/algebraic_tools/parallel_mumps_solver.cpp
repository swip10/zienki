#include "parallel_mumps_solver.h"
#include "sparse_mumps.h"
#include <iostream>
#include <cstring>
#include <cmath>

Declare_Object(GLOBAL_MATRIX,SPARSE_MUMPS,mumps);

// ---------------------------------------------------------------------------
// SPARSE_MUMPS constructor (sole definition — sparse_mumps.cpp removed)
// ---------------------------------------------------------------------------
SPARSE_MUMPS::SPARSE_MUMPS() : SPARSE_DIRECT_MATRIX(), pm(nullptr) {}

// ---------------------------------------------------------------------------
// SPARSE_MUMPS::solve() — bridge between GLOBAL_MATRIX and PARALLEL_MUMPS_SOLVER
// ---------------------------------------------------------------------------
void SPARSE_MUMPS::solve()
{
    if (!pm) {
        cerr << "SPARSE_MUMPS::solve(): PARALLEL_MANAGER not set" << endl;
        return;
    }

    PARALLEL_MUMPS_SOLVER solver;
    solver.set_parallel_manager(pm);
    solver.initialize();

    // Only the host (rank 0) provides the matrix and RHS.
    // MUMPS centralized mode: all ranks call dmumps_c but only host reads data.
    if (pm->is_master()) {
        if (nb_dof == 0) {
            cerr << "SPARSE_MUMPS::solve(): system size is 0" << endl;
            return;
        }

        // Extract COO from the dense matrix gm
        vector<int>    rows, cols;
        vector<double> vals;
        rows.reserve(nb_dof * 4);
        cols.reserve(nb_dof * 4);
        vals.reserve(nb_dof * 4);

        for (int i = 0; i < nb_dof; i++)
            for (int j = 0; j < nb_dof; j++) {
                double v = gm(i, j);
                if (v != 0.0) {
                    rows.push_back(i);
                    cols.push_back(j);
                    vals.push_back(v);
                }
            }
        int nnz_count = (int)vals.size();
        cout << "  MUMPS: " << nb_dof << " DOFs, " << nnz_count << " non-zeros" << endl;

        solver.set_system_size(nb_dof);
        solver.set_matrix(rows, cols, vals, nnz_count);
        solver.set_rhs(rhs);
    }

    // All ranks participate in the MUMPS solve
    if (!solver.solve()) {
        if (pm->is_master())
            cerr << "SPARSE_MUMPS::solve(): MUMPS solver failed!" << endl;
        return;
    }

    if (pm->is_master()) {
        if (!solver.get_solution(solution))
            cerr << "SPARSE_MUMPS::solve(): could not retrieve solution" << endl;
    }
}

// ---------------------------------------------------------------------------
PARALLEL_MUMPS_SOLVER::PARALLEL_MUMPS_SOLVER()
    : pm(nullptr), n(0), nnz(0), 
      use_dense_output(true), use_out_of_core(false), icntl_14(20)
{
    // Initialize MUMPS structure
    memset(&id, 0, sizeof(DMUMPS_STRUC_C));
}

PARALLEL_MUMPS_SOLVER::~PARALLEL_MUMPS_SOLVER()
{
    // Finalize MUMPS
    if (pm && id.comm_fortran != -987654) {
        finalize();
    }
}

void PARALLEL_MUMPS_SOLVER::initialize()
{
    if (!pm) {
        cerr << "Error: PARALLEL_MANAGER not set" << endl;
        return;
    }

    // Set MUMPS communicator
    id.comm_fortran = MPI_Comm_c2f(pm->get_communicator());
    id.par = 1;  // Parallel execution (0 for sequential)
    id.sym = 0;  // Unsymmetric (use 1 for symmetric)

    // Job: Initialization (-1)
    id.job = JOB_INIT;
    
    dmumps_c(&id);

    if (id.infog[0] < 0) {
        cerr << "Error: MUMPS initialization failed with error code " 
             << id.infog[0] << endl;
        return;
    }

    set_default_options();

    if (pm->is_master()) {
        cout << "MUMPS initialized successfully" << endl;
    }
}

void PARALLEL_MUMPS_SOLVER::set_default_options()
{
    // Output: keep error stream active so MUMPS can report problems
    id.icntl[0] = -1;  // ICNTL(1): no message stream
    id.icntl[1] = -1;  // ICNTL(2): no warning stream
    id.icntl[2] = -1;  // ICNTL(3): no statistics
    id.icntl[3] = 6;   // ICNTL(4): error output to stdout (6=stdout, -1=suppressed)

    // Matrix and RHS format
    id.icntl[4] = 0;   // ICNTL(5): assembled format
    id.icntl[5] = 0;   // ICNTL(6): no column permutation
    id.icntl[7] = 7;   // ICNTL(8): scaling (7 = automatic)

    // Ordering: use AMD/METIS auto-select (do NOT use 0 = no ordering)
    id.icntl[6] = 7;   // ICNTL(7): ordering auto-select (AMD/METIS/SCOTCH)

    // Memory management
    id.icntl[13] = icntl_14;  // ICNTL(14): memory increase percentage

    // Out-of-core
    if (use_out_of_core) {
        id.icntl[21] = 1;  // ICNTL(22): out-of-core
    }

    // Iterative refinement
    id.icntl[9] = 1;   // ICNTL(10): 1 refinement step

    // Sequential ordering only (no ParMETIS / PT-SCOTCH required)
    id.icntl[27] = 1;  // ICNTL(28): sequential analysis (1=sequential, 2=parallel)
    id.icntl[28] = 0;  // ICNTL(29): sequential ordering tool (0=auto)
}

void PARALLEL_MUMPS_SOLVER::set_matrix(const vector<int>& rows,
                                        const vector<int>& cols,
                                        const vector<double>& vals,
                                        int nz)
{
    nnz = nz;
    
    // Copy data
    irn.assign(rows.begin(), rows.end());
    jcn.assign(cols.begin(), cols.end());
    a.assign(vals.begin(), vals.end());
    
    // Convert to 1-based indexing for MUMPS
    convert_indices_to_1based();
    
    // Set pointers
    id.n = n;
    id.nz = nnz;
    id.irn = irn.data();
    id.jcn = jcn.data();
    id.a = a.data();
}

void PARALLEL_MUMPS_SOLVER::set_rhs(const vector<double>& b)
{
    rhs.assign(b.begin(), b.end());
    id.rhs = rhs.data();
}

bool PARALLEL_MUMPS_SOLVER::analyze_and_factorize()
{
    // Job: Analyze and factorize (2)
    id.job = JOB_ANALYZE_FACTORIZE;
    
    if (pm->is_master()) {
        cout << "Starting MUMPS analysis and factorization..." << endl;
    }
    
    dmumps_c(&id);

    if (id.infog[0] < 0) {
        if (pm->is_master()) {
            cerr << "Error: MUMPS analysis/factorization failed with error " 
                 << id.infog[0] << endl;
        }
        return false;
    }

    if (pm->is_master()) {
        cout << "Analysis and factorization completed" << endl;
        cout << "  Pivots: " << id.infog[9] << endl;
        cout << "  Memory (MB): " << id.infog[16] << endl;
    }

    return true;
}

bool PARALLEL_MUMPS_SOLVER::solve_system()
{
    // Job: Solve (3)
    id.job = JOB_SOLVE;
    
    if (pm->is_master()) {
        cout << "Starting MUMPS solve..." << endl;
    }
    
    dmumps_c(&id);

    if (id.infog[0] < 0) {
        if (pm->is_master()) {
            cerr << "Error: MUMPS solve failed with error " 
                 << id.infog[0] << endl;
        }
        return false;
    }

    if (pm->is_master()) {
        cout << "Solve completed successfully" << endl;
        cout << "  Condition number estimate: " << id.rinfog[10] << endl;
        if (id.rinfog[10] > 1e10) {
            cout << "  WARNING: Large condition number detected!" << endl;
        }
    }

    return true;
}

bool PARALLEL_MUMPS_SOLVER::solve()
{
    if (!pm) {
        cerr << "Error: PARALLEL_MANAGER not set before solve" << endl;
        return false;
    }
    // Only the host holds the matrix — check system size only on master
    if (pm->is_master() && (n == 0 || nnz == 0)) {
        cerr << "Error: System not properly initialized on host before solve" << endl;
        return false;
    }

    pm->barrier();

    // Allocate solution vector
    solution.resize(n);
    
    // Step 1: Analysis and Factorization
    if (!analyze_and_factorize()) {
        return false;
    }

    pm->barrier();

    // Step 2: Solve
    if (!solve_system()) {
        return false;
    }

    pm->barrier();

    // Store solution on master rank
    if (use_dense_output && pm->is_master()) {
        solution.assign(id.rhs, id.rhs + n);
    }

    return true;
}

bool PARALLEL_MUMPS_SOLVER::get_solution(vector<double>& x) const
{
    if (!pm->is_master() || solution.empty()) {
        return false;
    }

    x = solution;
    return true;
}

vector<double> PARALLEL_MUMPS_SOLVER::get_solution_on_rank(int rank) const
{
    vector<double> x;
    
    if (pm->get_rank() == rank) {
        x = solution;
    }

    // Broadcast solution to all ranks
    int size = x.size();
    MPI_Bcast(&size, 1, MPI_INT, rank, pm->get_communicator());
    
    if (pm->get_rank() != rank) {
        x.resize(size);
    }
    
    if (!x.empty()) {
        MPI_Bcast(x.data(), size, MPI_DOUBLE, rank, pm->get_communicator());
    }

    return x;
}

void PARALLEL_MUMPS_SOLVER::convert_indices_to_1based()
{
    // MUMPS expects 1-based indices, but we use 0-based
    for (size_t i = 0; i < irn.size(); ++i) {
        irn[i]++;
        jcn[i]++;
    }
}

void PARALLEL_MUMPS_SOLVER::print_statistics() const
{
    if (!pm->is_master()) return;

    cout << "\n=== MUMPS Solver Statistics ===" << endl;
    cout << "System size: " << n << " x " << n << endl;
    cout << "Non-zeros: " << nnz << endl;
    cout << "Density: " << (100.0 * nnz / (n * n)) << "%" << endl;
    
    if (id.infog[0] >= 0) {
        cout << "Factors size (MB): " << id.infog[16] << endl;
        cout << "Pivots performed: " << id.infog[9] << endl;
    }
}

void PARALLEL_MUMPS_SOLVER::finalize()
{
    if (!pm) return;

    // Job: Finalization (-2)
    id.job = JOB_END;
    dmumps_c(&id);
}
