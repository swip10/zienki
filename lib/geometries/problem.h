#ifndef _PROBLEM_H_
#define _PROBLEM_H_

#include <list>
#include "factory.h"
#include "mesh.h"
#include "global_matrix.h"
#include "boundary_condition.h"
#include "Parser.h"
#include "outputs.h"
#include "element_selector.h"
#include "assembler.h"


class PROBLEM
{
protected:
    MESH *mesh;
    GLOBAL_MATRIX *K;
    list<BoundaryCondition*> BCs;
    // do not loose track of following vector to be deleted
    vector<integration_rules*> all_integ;
    vector<shape_functions*> all_shapeFunctions;
    vector<REF_ELEMENT*> all_ref_element;
    Outputs *outputs;
    
    // Element selection by physics
    ELEMENT_SELECTOR element_selector;
    PHYSICS_TYPE physics_type;
    ELEMENT_TYPE element_type;
    
    // Parallel computing support
    class PARALLEL_MANAGER* parallel_manager;
    
    // Material parameters from config file (*rho, *mu, etc.)
    map<string, string> material_params;
    
public:
    PROBLEM();
    virtual ~PROBLEM();

    PROBLEM(const PROBLEM&) = delete;
    void set_mesh(MESH *m) {mesh=m;}
    MESH *get_mesh() {return mesh;}
    
    void set_parallel_manager(class PARALLEL_MANAGER* pm) { parallel_manager = pm; }
    void set_material_params(const map<string, string>& params) { material_params = params; }

    // Element selection by physics
    void set_physics_type(PHYSICS_TYPE phys);
    void set_element_type(ELEMENT_TYPE elem);
    
    // Helper: automatically set physics type from phyElem string
    PHYSICS_TYPE get_physics_type_from_phyelem(const string& phyelem_name);
    
    void suggest_best_element();
    void print_element_options();
    
    bool validate_element_physics();

    void make_geometry();
    void initialize();
    void setup_materials();
    void initialize_solver(string name);

    void createBCs(Parser *parser);
    void setOutput(Parser *parser);

    void compte();

    void do_test() {mesh->get_element(0)->do_test();}

    void write_output() {
        if (outputs) {
            outputs->write(mesh, nullptr);
        }
    }
};

#endif
