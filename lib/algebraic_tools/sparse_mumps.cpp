#include "sparse_mumps.h"

// Declare_Object is in parallel_mumps_solver.cpp which provides the full implementation

SPARSE_MUMPS::SPARSE_MUMPS() : SPARSE_DIRECT_MATRIX(), pm(nullptr) {}
