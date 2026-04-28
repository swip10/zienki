#include "hybrid_parallel_assembler.h"
#include "element.h"
#include <omp.h>

HYBRID_PARALLEL_ASSEMBLER::HYBRID_PARALLEL_ASSEMBLER()
    : ASSEMBLER(), pm(nullptr), num_threads(1)
{
}

HYBRID_PARALLEL_ASSEMBLER::~HYBRID_PARALLEL_ASSEMBLER()
{
}

void HYBRID_PARALLEL_ASSEMBLER::assemble()
{
    if (!mesh || !global_matrix) return;

    // Only rank 0 owns the mesh and assembles
    if (pm && !pm->is_master()) return;

    int nb_dofs  = global_matrix->get_number_of_dofs();
    int n_elements = mesh->nb_elements();

    vector<double>& rhs = global_matrix->get_rhs();
    rhs.assign(nb_dofs, 0.0);

    #ifdef _OPENMP
    num_threads = omp_get_max_threads();
    #endif

    // Per-thread RHS to avoid race conditions
    vector<vector<double>> thread_rhs(num_threads, vector<double>(nb_dofs, 0.0));

    #pragma omp parallel num_threads(num_threads)
    {
        int tid = omp_get_thread_num();

        #pragma omp for schedule(dynamic)
        for (int e = 0; e < n_elements; e++) {
            ELEMENT* elem = mesh->get_element(e);
            if (!elem) continue;

            vector<int> ltg = elem->get_LocalToGlobal();
            int ndof = ltg.size();

            MATRIX<double> Ke(ndof, ndof);
            vector<double> fe(ndof, 0.0);
            elem->compute_internal_reac(Ke, fe);

            #pragma omp critical
            {
                global_matrix->store(*elem, Ke);
            }

            for (int i = 0; i < ndof; i++) {
                int I = ltg[i];
                if (I >= 0 && I < nb_dofs)
                    thread_rhs[tid][I] += fe[i];
            }
        }
    }

    // Merge thread-local RHS
    for (int t = 0; t < num_threads; t++)
        for (int i = 0; i < nb_dofs; i++)
            rhs[i] += thread_rhs[t][i];

    cout << "Assembly complete (" << n_elements << " elements, "
         << nb_dofs << " DOFs, " << num_threads << " threads)" << endl;
}

void HYBRID_PARALLEL_ASSEMBLER::apply_boundary_conditions()
{
    if (pm && !pm->is_master()) return;
    ASSEMBLER::apply_boundary_conditions();
}

void HYBRID_PARALLEL_ASSEMBLER::solve()
{
    if (!global_matrix) return;
    // All ranks must call solve() for MUMPS distributed factorization
    global_matrix->solve();
}
