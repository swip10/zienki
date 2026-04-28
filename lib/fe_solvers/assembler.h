#ifndef _ASSEMBLER_H_
#define _ASSEMBLER_H_

#include <vector>
#include "mesh.h"
#include "global_matrix.h"
#include "boundary_condition.h"

using namespace std;

class ASSEMBLER
{
protected:
    MESH *mesh;
    GLOBAL_MATRIX *global_matrix;
    vector<double> force_vector;
    vector<BoundaryCondition*> *boundary_conditions;

public:
    ASSEMBLER();
    virtual ~ASSEMBLER();

    void set_mesh(MESH *m) { mesh = m; }
    void set_global_matrix(GLOBAL_MATRIX *gm) { global_matrix = gm; }
    void set_boundary_conditions(vector<BoundaryCondition*> *bcs) { boundary_conditions = bcs; }

    // Assemble global system by looping over elements
    virtual void assemble();

    // Apply boundary conditions to system
    virtual void apply_boundary_conditions();

    // Get assembled force vector
    vector<double>& get_force_vector() { return force_vector; }

    // Solve the assembled system
    virtual void solve();
};

#endif
