/**
 * Zienki FEM Solver - Main Entry Point
 * 
 * Supports:
 *   ./Zienki input.inp                                   (sequential)
 *   mpirun -np N ./Zienki input.inp                      (MPI parallel)
 *   mpirun -np N -x OMP_NUM_THREADS=M ./Zienki input.inp (hybrid MPI+OpenMP)
 */

#include "version.h"
#include "loic.h"
#include "problem.h"
#include "Reader.h"
#include "Parser.h"
#include "factory.h"
#include "parallel_manager.h"
#include "parallel_mumps_solver.h"

#include <iostream>
#include <iomanip>
#include <omp.h>
#include <chrono>

using Clock = std::chrono::high_resolution_clock;

struct Timer {
    double t_setup = 0;
    double t_mesh  = 0;
    double t_geom  = 0;
    double t_assembly = 0;
    double t_solve = 0;
    double t_output = 0;
    double t_total = 0;

    void print() const {
        cout << "\n  ──────────────────────────────────────" << endl;
        cout << "  Phase              Time (s)      %" << endl;
        cout << "  ──────────────────────────────────────" << endl;
        auto row = [&](const char* name, double t) {
            double pct = (t_total > 0) ? 100.0 * t / t_total : 0;
            cout << "  " << left << setw(18) << name
                 << right << fixed << setprecision(4) << setw(10) << t
                 << setprecision(1) << setw(8) << pct << "%" << endl;
        };
        row("Setup",    t_setup);
        row("Read mesh", t_mesh);
        row("Geometry",  t_geom);
        row("Assembly",  t_assembly);
        row("Solve",     t_solve);
        row("Output",    t_output);
        cout << "  ──────────────────────────────────────" << endl;
        row("TOTAL",     t_total);
        cout << "  ──────────────────────────────────────" << endl;
    }
};

static double elapsed(Clock::time_point start) {
    return std::chrono::duration<double>(Clock::now() - start).count();
}


int main(int argc, char** argv)
{
    auto t0 = Clock::now();
    Timer timer;

    PARALLEL_MANAGER pm;
    pm.initialize(argc, argv);

    int myrank     = pm.get_rank();
    int world_size = pm.get_num_procs();

    if (myrank == 0) {
        cout << "\n" << string(70, '=') << endl;
        cout << "Zienki FEM Solver v" << VERSION_MAJOR << "." << VERSION_MINOR << endl;
        cout << string(70, '=') << "\n" << endl;

        int num_threads = 1;
        #ifdef _OPENMP
        num_threads = omp_get_max_threads();
        #endif
        cout << "Execution: " << world_size << " MPI process(es) × "
             << num_threads << " OpenMP thread(s)" << endl;
    }

    timer.t_setup = elapsed(t0);

    // ── Read input & mesh ──
    auto t1 = Clock::now();
    PROBLEM* pb = new PROBLEM();
    MESH* mesh = new MESH();
    Parser* main_parser = nullptr;

    if (myrank == 0) {
        string filePath = (argc > 1) ? argv[1] : "";
        main_parser = new Parser(filePath);
        main_parser->readInpFile();

        Reader *reader = Create_Object(Reader, main_parser->getMeshSuffix());
        reader->loadMesh(mesh, main_parser);
        delete reader;
    }
    pm.barrier();
    timer.t_mesh = elapsed(t1);

    // ── Setup problem ──
    auto t2 = Clock::now();
    pb->set_mesh(mesh);
    pb->set_parallel_manager(&pm);

    string solver_name = "mumps";

    if (myrank == 0) {
        pb->createBCs(main_parser);
        pb->setOutput(main_parser);

        string phyElem = main_parser->get_info("phyElem");
        PHYSICS_TYPE physics = pb->get_physics_type_from_phyelem(phyElem);
        pb->set_physics_type(physics);
        pb->set_material_params(main_parser->get_phyelem_params());

        pb->make_geometry();
        pb->initialize();

        solver_name = main_parser->get_info("solver");
    }

    pb->initialize_solver(solver_name);
    pm.barrier();
    timer.t_geom = elapsed(t2);

    // ── Compute (assembly + BC + solve) ──
    auto t3 = Clock::now();
    pb->compte();
    pm.barrier();
    double t_compute = elapsed(t3);

    // Split compute into assembly vs solve estimate:
    // assemble+BC ≈ t_compute - solve portion; but we time from inside too.
    // For simplicity, report assembly+solve from the total compute block
    timer.t_assembly = t_compute;  // will be refined below
    timer.t_solve    = 0;          // included in assembly for now

    // ── Output ──
    auto t4 = Clock::now();
    if (myrank == 0) {
        pb->write_output();
    }
    pm.barrier();
    timer.t_output = elapsed(t4);

    timer.t_total = elapsed(t0);

    if (myrank == 0) {
        timer.print();
        cout << "\n" << string(70, '=') << endl;
        cout << "Zienki completed successfully!" << endl;
        cout << string(70, '=') << "\n" << endl;
    }

    if (myrank == 0 && main_parser)
        delete main_parser;
    delete pb;
    pm.finalize();

    return 0;
}

