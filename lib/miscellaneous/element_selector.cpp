#include "element_selector.h"
#include <iostream>

ELEMENT_SELECTOR::ELEMENT_SELECTOR() : physics(PHYSICS_TYPE::CUSTOM), 
                                       element_type(ELEMENT_TYPE::UNKNOWN)
{
    // Initialize factory name mapping
    element_factory_names[ELEMENT_TYPE::TRI3_SOLID] = "tri3";
    element_factory_names[ELEMENT_TYPE::QUAD4_SOLID] = "quad4";
    element_factory_names[ELEMENT_TYPE::TET4_SOLID] = "tet4";
    element_factory_names[ELEMENT_TYPE::HEX8_SOLID] = "hex8";
    
    element_factory_names[ELEMENT_TYPE::FLUID_STOKES]        = "stokes";
    element_factory_names[ELEMENT_TYPE::FLUID_STOKES_P2P1]   = "stokes_p2p1";
    element_factory_names[ELEMENT_TYPE::FLUID_NAVIER_STOKES] = "navier_stokes";
    element_factory_names[ELEMENT_TYPE::FLUID_UNSTEADY_NS]   = "ns_unsteady";
    
    element_factory_names[ELEMENT_TYPE::TRI3_THERMAL] = "thermal";
    element_factory_names[ELEMENT_TYPE::QUAD4_THERMAL] = "thermal";
}

ELEMENT_SELECTOR::~ELEMENT_SELECTOR()
{
}

string ELEMENT_SELECTOR::get_factory_name() const
{
    auto it = element_factory_names.find(element_type);
    if (it != element_factory_names.end()) {
        return it->second;
    }
    return "";
}

ELEMENT_TYPE ELEMENT_SELECTOR::suggest_element(PHYSICS_TYPE phys, bool /*is_2d*/)
{
    switch (phys) {
        case PHYSICS_TYPE::SOLID_ELASTICITY:
            return ELEMENT_TYPE::QUAD4_SOLID;
        case PHYSICS_TYPE::FLUID_STOKES:
            return ELEMENT_TYPE::FLUID_STOKES_P2P1;
        case PHYSICS_TYPE::FLUID_NAVIER_STOKES:
            return ELEMENT_TYPE::FLUID_NAVIER_STOKES;
        case PHYSICS_TYPE::FLUID_UNSTEADY_NS:
            return ELEMENT_TYPE::FLUID_UNSTEADY_NS;
        case PHYSICS_TYPE::THERMAL:
            return ELEMENT_TYPE::TRI3_THERMAL;
        default:
            return ELEMENT_TYPE::UNKNOWN;
    }
}

bool ELEMENT_SELECTOR::is_element_suitable() const
{
    switch (physics) {
        case PHYSICS_TYPE::SOLID_ELASTICITY:
            return element_type == ELEMENT_TYPE::TRI3_SOLID ||
                   element_type == ELEMENT_TYPE::QUAD4_SOLID ||
                   element_type == ELEMENT_TYPE::TET4_SOLID  ||
                   element_type == ELEMENT_TYPE::HEX8_SOLID;
        case PHYSICS_TYPE::FLUID_STOKES:
            return element_type == ELEMENT_TYPE::FLUID_STOKES ||
                   element_type == ELEMENT_TYPE::FLUID_STOKES_P2P1;
        case PHYSICS_TYPE::FLUID_NAVIER_STOKES:
            return element_type == ELEMENT_TYPE::FLUID_NAVIER_STOKES;
        case PHYSICS_TYPE::FLUID_UNSTEADY_NS:
            return element_type == ELEMENT_TYPE::FLUID_UNSTEADY_NS;
        case PHYSICS_TYPE::THERMAL:
            return element_type == ELEMENT_TYPE::TRI3_THERMAL ||
                   element_type == ELEMENT_TYPE::QUAD4_THERMAL;
        default:
            return true;
    }
}

string ELEMENT_SELECTOR::get_element_description() const
{
    switch (element_type) {
        case ELEMENT_TYPE::TRI3_SOLID:          return "TRI3 - 3 noeuds (solide)";
        case ELEMENT_TYPE::QUAD4_SOLID:         return "QUAD4 - 4 noeuds (solide)";
        case ELEMENT_TYPE::TET4_SOLID:          return "TET4 - 4 noeuds (solide 3D)";
        case ELEMENT_TYPE::HEX8_SOLID:          return "HEX8 - 8 noeuds (solide 3D)";
        case ELEMENT_TYPE::FLUID_STOKES:        return "Stokes P1/P1 stabilisé";
        case ELEMENT_TYPE::FLUID_STOKES_P2P1:   return "Stokes P2/P1 Taylor-Hood (LBB stable)";
        case ELEMENT_TYPE::FLUID_NAVIER_STOKES: return "Navier-Stokes P1/P1 stabilisé";
        case ELEMENT_TYPE::FLUID_UNSTEADY_NS:   return "Navier-Stokes instationnaire P1/P1 stabilisé";
        case ELEMENT_TYPE::TRI3_THERMAL:        return "TRI3 thermique";
        case ELEMENT_TYPE::QUAD4_THERMAL:       return "QUAD4 thermique";
        default:                                return "Inconnu";
    }
}

bool ELEMENT_SELECTOR::satisfies_lbb() const
{
    return element_type == ELEMENT_TYPE::FLUID_STOKES_P2P1;
}

vector<ELEMENT_TYPE> ELEMENT_SELECTOR::get_compatible_elements() const
{
    vector<ELEMENT_TYPE> compatible;
    
    switch (physics) {
        case PHYSICS_TYPE::SOLID_ELASTICITY:
            compatible = { ELEMENT_TYPE::TRI3_SOLID, ELEMENT_TYPE::QUAD4_SOLID,
                          ELEMENT_TYPE::TET4_SOLID, ELEMENT_TYPE::HEX8_SOLID };
            break;
        
        case PHYSICS_TYPE::FLUID_STOKES:
            compatible = { ELEMENT_TYPE::FLUID_STOKES, ELEMENT_TYPE::FLUID_STOKES_P2P1 };
            break;
        
        case PHYSICS_TYPE::FLUID_NAVIER_STOKES:
            compatible = { ELEMENT_TYPE::FLUID_NAVIER_STOKES };
            break;
        
        case PHYSICS_TYPE::FLUID_UNSTEADY_NS:
            compatible = { ELEMENT_TYPE::FLUID_UNSTEADY_NS };
            break;
        
        case PHYSICS_TYPE::THERMAL:
            compatible = { ELEMENT_TYPE::TRI3_THERMAL, ELEMENT_TYPE::QUAD4_THERMAL };
            break;
        
        default:
            break;
    }
    
    return compatible;
}

void ELEMENT_SELECTOR::print_available_elements() const
{
    cout << "\n=== Available Elements for Physics: ";
    
    switch (physics) {
        case PHYSICS_TYPE::SOLID_ELASTICITY:
            cout << "Solid Mechanics ===" << endl;
            break;
        case PHYSICS_TYPE::FLUID_STOKES:
            cout << "Stokes ===" << endl;
            break;
        case PHYSICS_TYPE::FLUID_NAVIER_STOKES:
            cout << "Navier-Stokes ===" << endl;
            break;
        case PHYSICS_TYPE::FLUID_UNSTEADY_NS:
            cout << "Unsteady Navier-Stokes ===" << endl;
            break;
        case PHYSICS_TYPE::THERMAL:
            cout << "Thermal ===" << endl;
            break;
        default:
            cout << "Custom ===" << endl;
    }
    
    auto compatible = get_compatible_elements();
    for (size_t i = 0; i < compatible.size(); i++) {
        ELEMENT_SELECTOR temp;
        temp.set_element_type(compatible[i]);
        cout << "  [" << (i+1) << "] " << temp.get_element_description();
        if (temp.satisfies_lbb()) {
            cout << " ✓ LBB Stable";
        }
        cout << endl;
    }
    cout << endl;
}
