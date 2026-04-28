#include "fluid_solver_config.h"
#include <iostream>

FLUID_SOLVER_CONFIG::FLUID_SOLVER_CONFIG()
    : formulation(FLUID_FORMULATION::NAVIER_STOKES),
      element_type(FLUID_ELEMENT_TYPE::TRI6_P2P1),
      reynolds_number(1.0),
      friction_coefficient(0.0),
      use_stabilization(true),
      stabilization_type("SUPG")
{
}

FLUID_SOLVER_CONFIG::~FLUID_SOLVER_CONFIG()
{
}

bool FLUID_SOLVER_CONFIG::is_element_lbb_stable() const
{
    // LBB stable elements
    return (element_type == FLUID_ELEMENT_TYPE::TRI6_P2P1) ||
           (element_type == FLUID_ELEMENT_TYPE::QUAD9_P2P1);
}

bool FLUID_SOLVER_CONFIG::is_suitable_element() const
{
    // Warn if using non-stable elements
    if (!is_element_lbb_stable()) {
        cerr << "Warning: Selected element type does not satisfy LBB condition" << endl;
        cerr << "Consider using P2/P1 Taylor-Hood elements" << endl;
        return false;
    }
    return true;
}

string FLUID_SOLVER_CONFIG::element_name() const
{
    switch (element_type) {
        case FLUID_ELEMENT_TYPE::TRI3:
            return "TRI3 (P1 velocity)";
        case FLUID_ELEMENT_TYPE::QUAD4:
            return "QUAD4 (Q1 velocity)";
        case FLUID_ELEMENT_TYPE::TRI6_P2P1:
            return "TRI6_P2P1 (P2 velocity, P1 pressure - Taylor-Hood)";
        case FLUID_ELEMENT_TYPE::QUAD9_P2P1:
            return "QUAD9_P2P1 (Q2 velocity, Q1 pressure - Taylor-Hood)";
        default:
            return "Unknown";
    }
}

void FLUID_SOLVER_CONFIG::print_config() const
{
    cout << "\n=== Fluid Solver Configuration ===" << endl;
    
    cout << "Formulation: ";
    switch (formulation) {
        case FLUID_FORMULATION::STOKES:
            cout << "Steady Stokes" << endl;
            break;
        case FLUID_FORMULATION::NAVIER_STOKES:
            cout << "Steady Navier-Stokes" << endl;
            break;
        case FLUID_FORMULATION::UNSTEADY_NAVIER_STOKES:
            cout << "Unsteady Navier-Stokes" << endl;
            break;
    }
    
    cout << "Element Type: " << element_name() << endl;
    cout << "Reynolds Number: " << reynolds_number << endl;
    cout << "Stabilization: " << (use_stabilization ? "Enabled (" : "Disabled") 
         << (use_stabilization ? stabilization_type : "") << ")" << endl;
    
    if (!is_element_lbb_stable()) {
        cout << "⚠️  WARNING: Element does NOT satisfy LBB stability condition!" << endl;
    } else {
        cout << "✓ Element satisfies LBB stability condition" << endl;
    }
    
    cout << "==================================\n" << endl;
}
