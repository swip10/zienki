#ifndef _PARALLEL_MANAGER_H_
#define _PARALLEL_MANAGER_H_

#include <mpi.h>
#include <vector>
#include <iostream>

using namespace std;

class PARALLEL_MANAGER
{
protected:
    int myrank;
    int numprocs;
    MPI_Comm communicator;

public:
    PARALLEL_MANAGER();
    virtual ~PARALLEL_MANAGER();

    // Initialize MPI
    void initialize(int& argc, char**& argv);

    // Finalize MPI
    void finalize();

    // Get rank and size
    int get_rank() const { return myrank; }
    int get_num_procs() const { return numprocs; }
    MPI_Comm get_communicator() const { return communicator; }

    // Check if master rank
    bool is_master() const { return myrank == 0; }

    // Synchronization
    void barrier() { MPI_Barrier(communicator); }

    // Broadcast data from master
    void broadcast_int(int* data, int count);
    void broadcast_double(double* data, int count);
    void broadcast_vector_int(vector<int>& data);
    void broadcast_vector_double(vector<double>& data);

    // Reduce operations
    void sum_int(int& local_val, int& global_val);
    void sum_double(double& local_val, double& global_val);
    void sum_vector(vector<double>& local_vec, vector<double>& global_vec);

    // All-reduce
    void all_sum_double(vector<double>& local_vec, vector<double>& global_vec);

    // Get processor name
    string get_processor_name() const;

    // Print message from master
    void print_message(const string& msg);
};

#endif
