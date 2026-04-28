#include "dof.h"

void DOF::reset()
{
  d_dof_tot=d_dof_tot_ini;
  incr_dof=iter_dof=0.;
}
