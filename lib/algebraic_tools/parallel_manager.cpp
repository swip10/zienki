#include "parallel_manager.h"
#include <cstring>

PARALLEL_MANAGER::PARALLEL_MANAGER() : myrank(0), numprocs(1), communicator(MPI_COMM_WORLD)
{
}

PARALLEL_MANAGER::~PARALLEL_MANAGER()
{
}

void PARALLEL_MANAGER::initialize(int& argc, char**& argv)
{
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(communicator, &myrank);
    MPI_Comm_size(communicator, &numprocs);

    if (is_master()) {
        cout << "MPI initialized: " << numprocs << " processes" << endl;
    }
}

void PARALLEL_MANAGER::finalize()
{
    MPI_Finalize();
}

void PARALLEL_MANAGER::broadcast_int(int* data, int count)
{
    MPI_Bcast(data, count, MPI_INT, 0, communicator);
}

void PARALLEL_MANAGER::broadcast_double(double* data, int count)
{
    MPI_Bcast(data, count, MPI_DOUBLE, 0, communicator);
}

void PARALLEL_MANAGER::broadcast_vector_int(vector<int>& data)
{
    int size = data.size();
    MPI_Bcast(&size, 1, MPI_INT, 0, communicator);
    
    if (!is_master()) {
        data.resize(size);
    }
    
    MPI_Bcast(data.data(), size, MPI_INT, 0, communicator);
}

void PARALLEL_MANAGER::broadcast_vector_double(vector<double>& data)
{
    int size = data.size();
    MPI_Bcast(&size, 1, MPI_INT, 0, communicator);
    
    if (!is_master()) {
        data.resize(size);
    }
    
    MPI_Bcast(data.data(), size, MPI_DOUBLE, 0, communicator);
}

void PARALLEL_MANAGER::sum_int(int& local_val, int& global_val)
{
    MPI_Reduce(&local_val, &global_val, 1, MPI_INT, MPI_SUM, 0, communicator);
}

void PARALLEL_MANAGER::sum_double(double& local_val, double& global_val)
{
    MPI_Reduce(&local_val, &global_val, 1, MPI_DOUBLE, MPI_SUM, 0, communicator);
}

void PARALLEL_MANAGER::sum_vector(vector<double>& local_vec, vector<double>& global_vec)
{
    global_vec.resize(local_vec.size());
    MPI_Reduce(local_vec.data(), global_vec.data(), local_vec.size(), 
               MPI_DOUBLE, MPI_SUM, 0, communicator);
}

void PARALLEL_MANAGER::all_sum_double(vector<double>& local_vec, vector<double>& global_vec)
{
    global_vec.resize(local_vec.size());
    MPI_Allreduce(local_vec.data(), global_vec.data(), local_vec.size(),
                  MPI_DOUBLE, MPI_SUM, communicator);
}

string PARALLEL_MANAGER::get_processor_name() const
{
    char name[MPI_MAX_PROCESSOR_NAME];
    int resultlen;
    MPI_Get_processor_name(name, &resultlen);
    return string(name);
}

void PARALLEL_MANAGER::print_message(const string& msg)
{
    if (is_master()) {
        cout << msg << endl;
    }
}
