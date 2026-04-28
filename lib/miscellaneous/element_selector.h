#ifndef _ELEMENT_SELECTOR_H_
#define _ELEMENT_SELECTOR_H_

#include <string>
#include <map>
#include "element.h"

using namespace std;

enum class PHYSICS_TYPE {
    SOLID_ELASTICITY,
    FLUID_STOKES,              // Steady Stokes
    FLUID_NAVIER_STOKES,       // Steady Navier-Stokes
    FLUID_UNSTEADY_NS,         // Unsteady Navier-Stokes
    THERMAL,
    CUSTOM
};

enum class ELEMENT_TYPE {
    // Solid mechanics
    TRI3_SOLID,
    QUAD4_SOLID,
    TET4_SOLID,
    HEX8_SOLID,

    // Fluid
    FLUID_STOKES,        // P1/P1 stabilisé   (clé usine : "stokes")
    FLUID_STOKES_P2P1,   // Taylor-Hood P2/P1  (clé usine : "stokes_p2p1")
    FLUID_NAVIER_STOKES, // NS stabilisé       (clé usine : "navier_stokes")
    FLUID_UNSTEADY_NS,   // NS instationnaire  (clé usine : "ns_unsteady")

    // Thermal
    TRI3_THERMAL,
    QUAD4_THERMAL,

    UNKNOWN
};

/*
 * Element Selector - Choose appropriate element based on physics and geometry
 * =========================================================================
 * 
 * This class provides:
 * 1. Element selection based on physics type
 * 2. Validation of element choice
 * 3. Element name mapping
 * 4. Stability checking for fluid elements (LBB condition)
 */
class ELEMENT_SELECTOR
{
private:
    PHYSICS_TYPE physics;
    ELEMENT_TYPE element_type;
    map<ELEMENT_TYPE, string> element_factory_names;

public:
    ELEMENT_SELECTOR();
    virtual ~ELEMENT_SELECTOR();

    // Set physics type
    void set_physics(PHYSICS_TYPE phys) { physics = phys; }
    PHYSICS_TYPE get_physics() const { return physics; }

    // Set element type  
    void set_element_type(ELEMENT_TYPE elem) { element_type = elem; }
    ELEMENT_TYPE get_element_type() const { return element_type; }

    // Get factory name for Create_Object
    string get_factory_name() const;

    // Suggest best element for given physics
    ELEMENT_TYPE suggest_element(PHYSICS_TYPE phys, bool is_2d = true);

    // Validate that element is suitable for physics
    bool is_element_suitable() const;

    // Get element description
    string get_element_description() const;

    // Check LBB stability for fluid elements
    bool satisfies_lbb() const;

    // Get all elements suitable for physics type
    vector<ELEMENT_TYPE> get_compatible_elements() const;

    // Print available options
    void print_available_elements() const;
};

#endif
