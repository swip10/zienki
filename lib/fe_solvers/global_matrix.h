#ifndef _GLOBAL_MATRIX_H_
#define _GLOBAL_MATRIX_H_

//#include "element.h"
#include "mesh.h"
#include "matrix.h"
#include <vector>

class MESH;
class ELEMENT;

class GLOBAL_MATRIX
{
protected:
    int nb_dof;
    MESH *mesh;
    MATRIX<double> gm; //pas fou mais j arrive pas a faire une matrice creuse
    vector<double> solution;
    vector<double> rhs;

public:
    GLOBAL_MATRIX();
    virtual ~ GLOBAL_MATRIX() {;}

    void set_associated_mesh(MESH *m);
    void set_number_of_dofs(int n) { nb_dof = n; }

    int get_number_of_dofs() const { return nb_dof; }
    vector<double>& get_solution() { return solution; }
    vector<double>& get_rhs() { return rhs; }

    virtual void set_parallel_manager(class PARALLEL_MANAGER*) {}

    virtual void initialize(int n_dofs);
    virtual void store(ELEMENT& ele, MATRIX<double>& mat);
    virtual void apply_dirichlet(int dof_rank, double value);
    virtual void solve();
    virtual void print();
    virtual void reset();
};

#endif
