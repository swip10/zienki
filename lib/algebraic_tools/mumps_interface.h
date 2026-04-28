#ifndef _MUMPS_INTERFACE_H_
#define _MUMPS_INTERFACE_H_

#include<mpi/mpi.h>

#include "factory.h"
#include "dmumps_c.h"

#define JOB_INIT -1
#define JOB_END -2
#define USE_COMM_WORLD -987654

class MUMPS_INTERFACE
{
protected:

public:
    void test_mumps(int argc, char **argv);
    void test_mumps2(int myid);
};

#endif
