#ifndef _FLUID_SOLVER_CONFIG_H_
#define _FLUID_SOLVER_CONFIG_H_

#include <string>
#include "fluid_element.h"

using namespace std;

/*
 * Configuration and selection for Fluid Dynamics solvers
 * Helps manage different formulations and element types
 */

enum class FLUID_FORMULATION {
    STOKES,                // Steady linear Stokes problem
    NAVIER_STOKES,        // Steady nonlinear Navier-Stokes
    UNSTEADY_NAVIER_STOKES // Time-dependent Navier-Stokes
};

enum class FLUID_ELEMENT_TYPE {
    TRI3,         // P1 velocity, no pressure (not recommended)
    QUAD4,        // Q1 velocity, no pressure (not recommended)
    TRI6_P2P1,    // P2 velocity, P1 pressure (stable - Taylor-Hood)
    QUAD9_P2P1    // Q2 velocity, Q1 pressure (stable - Taylor-Hood)
};

class FLUID_SOLVER_CONFIG
{
private:
    FLUID_FORMULATION formulation;
    FLUID_ELEMENT_TYPE element_type;
    double reynolds_number;
    double friction_coefficient;
    bool use_stabilization;
    string stabilization_type;  // "SUPG", "PSPG", "VMS"

public:
    FLUID_SOLVER_CONFIG();
    virtual ~FLUID_SOLVER_CONFIG();

    // Setters
    void set_formulation(FLUID_FORMULATION form) { formulation = form; }
    void set_element_type(FLUID_ELEMENT_TYPE elem) { element_type = elem; }
    void set_reynolds_number(double Re) { reynolds_number = Re; }
    void enable_stabilization(bool enable) { use_stabilization = enable; }
    void set_stabilization_type(string type) { stabilization_type = type; }

    // Getters
    FLUID_FORMULATION get_formulation() const { return formulation; }
    FLUID_ELEMENT_TYPE get_element_type() const { return element_type; }
    double get_reynolds_number() const { return reynolds_number; }
    bool is_stabilization_enabled() const { return use_stabilization; }
    string get_stabilization_type() const { return stabilization_type; }

    // Validation
    bool is_element_lbb_stable() const;
    bool is_suitable_element() const;
    
    // Get element name
    string element_name() const;
    
    // Print configuration
    void print_config() const;
};

#endif
