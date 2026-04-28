#ifndef _DOF_H_
#define _DOF_H_

#include "factory.h"

class DOF
{
protected:
    int _rank; //rank du dof in vector in mesh

public:
    bool if_fixed;
    double fixed_value;
    double iter_dof; // increment of dof during iterations
    double incr_dof; // increment of dof during time increment
    double d_dof_tot;// total incremental value of the dof
    double d_dof_tot_ini;// total incremental value of the dof at the beginning of the increment
    double initial_value; // initial value of the dof
    double internal_reaction;  // previously stfor;
    double external_reaction;  // previously tofor;
    double external_force;  // used to store applied external nodal force. This is useful to keep this value even when it corresponds to a fixed dof (the work of this force is 0). We sometimes need this, it is the case for example with Dirichlet-Neumann coupling.
    double residual; // internal_reaction - external_reaction (stfor-tofor)

    DOF () {cerr<<"ERROR SHOULD STOP HERE!"<<endl;}
    DOF (int rk) {
        set_rank(rk);
        if_fixed = false;
        fixed_value = 0.0;
        iter_dof = 0.0;
        incr_dof = 0.0;
        d_dof_tot = 0.0;
        d_dof_tot_ini = 0.0;
        initial_value = 0.0;
        internal_reaction = 0.0;
        external_reaction = 0.0;
        external_force = 0.0;
        residual = 0.0;
    }
    virtual ~DOF() {;}

    void add_fixed_dof(double value) { fixed_value+=value; if_fixed=true; }
    void reinit() { d_dof_tot_ini=d_dof_tot; iter_dof=0.; }
    double dof_value() const { return(d_dof_tot+initial_value); }
    void reset();
    int rank()const { return _rank; }
    void set_rank(int rank) { _rank=rank; }
    void set_internal_reaction(double internal_reac) {internal_reaction = internal_reac;}
};

#endif
