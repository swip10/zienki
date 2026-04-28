#include "mumps_interface.h"

void MUMPS_INTERFACE::test_mumps(int argc, char** argv)
{
    DMUMPS_STRUC_C id;
    MUMPS_INT n = 2;
    MUMPS_INT8 nnz = 2;
    MUMPS_INT irn[] = {1,2};
    MUMPS_INT jcn[] = {1,2};
    double a[2];
    double rhs[2];

    MUMPS_INT myid;

    int error = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &myid);
    /* Define A and rhs */
    rhs[0]=1.0;rhs[1]=4.0;
    a[0]=1.0;a[1]=2.0;

    /* Initialize a MUMPS instance. Use MPI_COMM_WORLD */
    id.comm_fortran=USE_COMM_WORLD;
    id.par=1; id.sym=0;
    id.job=JOB_INIT;
    dmumps_c(&id);

    /* Define the problem on the host */
    if (myid == 0) {
      id.n = n; id.nnz =nnz; id.irn=irn; id.jcn=jcn;
      id.a = a; id.rhs = rhs;
    }
  #define ICNTL(I) icntl[(I)-1] /* macro s.t. indices match documentation */
    /* No outputs */
    id.ICNTL(1)=-1; id.ICNTL(2)=-1; id.ICNTL(3)=-1; id.ICNTL(4)=0;

    /* Call the MUMPS package (analyse, factorization and solve). */
    id.job=6;
    dmumps_c(&id);
    if (id.infog[0]<0) {
      cout<<" (PROC ) ERROR RETURN: \tINFOG(1)= \n\t\t\t\tINFOG(2)= \n"<<myid<<id.infog[0]<< id.infog[1]<<endl;
      error = 1;
    }

    /* Terminate instance. */
    id.job=JOB_END;
    dmumps_c(&id);
    if (myid == 0) {
      if (!error) {
        cout<<"Solution is : ("<<rhs[0]<<" " << rhs[1]<<endl;
      } else {
        cout<<"An error has occured, please check error code returned by MUMPS."<<endl;
      }
    }
    MPI_Finalize();
}

void MUMPS_INTERFACE::test_mumps2(int myid)
{
    DMUMPS_STRUC_C id;
    MUMPS_INT n = 2;
    MUMPS_INT8 nnz = 2;
    MUMPS_INT irn[] = {1,2};
    MUMPS_INT jcn[] = {1,2};
    double a[2];
    double rhs[2];

//    MUMPS_INT myid, ierr;

    int error = 0;

//    ierr = MPI_Init(&argc, &argv);
//    ierr = MPI_Comm_rank(MPI_COMM_WORLD, &myid);
    /* Define A and rhs */
    rhs[0]=1.0;rhs[1]=4.0;
    a[0]=1.0;a[1]=2.0;

    /* Initialize a MUMPS instance. Use MPI_COMM_WORLD */
    id.comm_fortran=USE_COMM_WORLD;
    id.par=1; id.sym=0;
    id.job=JOB_INIT;
    dmumps_c(&id);

    /* Define the problem on the host */
    if (myid == 0) {
      id.n = n; id.nnz =nnz; id.irn=irn; id.jcn=jcn;
      id.a = a; id.rhs = rhs;
    }
  #define ICNTL(I) icntl[(I)-1] /* macro s.t. indices match documentation */
    /* No outputs */
    id.ICNTL(1)=-1; id.ICNTL(2)=-1; id.ICNTL(3)=-1; id.ICNTL(4)=0;

    /* Call the MUMPS package (analyse, factorization and solve). */
    id.job=6;
    dmumps_c(&id);
    if (id.infog[0]<0) {
      cout<<" (PROC ) ERROR RETURN: \tINFOG(1)= \n\t\t\t\tINFOG(2)= \n"<<myid<<id.infog[0]<< id.infog[1]<<endl;
      error = 1;
    }

    /* Terminate instance. */
    id.job=JOB_END;
    dmumps_c(&id);
    if (myid == 0) {
      if (!error) {
        cout<<"Solution is : ("<<rhs[0]<<" " << rhs[1]<<endl;
      } else {
        cout<<"An error has occured, please check error code returned by MUMPS."<<endl;
      }
    }
}
