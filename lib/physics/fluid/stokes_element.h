#ifndef _STOKES_ELEMENT_H_
#define _STOKES_ELEMENT_H_

#include "fluid_element.h"

/*
 * P1/P1 Stokes element with pressure stabilisation (τ·Mp).
 * Valid on any mesh; suitable for low-order coarse-mesh runs.
 * Factory key: "stokes"
 */
class STOKES_ELEMENT : public FLUID_ELEMENT
{
public:
    STOKES_ELEMENT();
    virtual ~STOKES_ELEMENT();

    virtual void setup_dofs() override;
    virtual void compute_internal_reac(MATRIX<double>& stiff,
                                       vector<double>& res) override;
};

/*
 * True Taylor-Hood P2/P1 element (inf-sup stable — no stabilisation).
 *
 *  2D (TRI6)  : 6 vel nodes × 2 = 12 vel DOFs  +  3 pres DOFs = 15
 *  3D (TET10) : 10 vel nodes × 3 = 30 vel DOFs  +  4 pres DOFs = 34
 *
 * Pressure DOFs sit on the corner nodes only (first _dim+1 nodes).
 * The pure saddle-point system assembled is:
 *   [ Kuu   -B^T ] {u}   {fu}
 *   [  B     0   ] {p} = {fp}
 *
 * Factory key: "stokes_p2p1"
 */
class STOKES_P2P1_ELEMENT : public FLUID_ELEMENT
{
public:
    STOKES_P2P1_ELEMENT();
    virtual ~STOKES_P2P1_ELEMENT();

    // Velocity DOFs at ALL nodes (P2), pressure only at corner nodes (P1).
    virtual void setup_dofs() override;

    // Pure saddle-point — no pressure stabilisation.
    virtual void compute_internal_reac(MATRIX<double>& stiff,
                                       vector<double>& res) override;

    // Pressure is P1, velocity is P2
    virtual int get_field_order(const string& field_name) const override {
        return (field_name == "P") ? 1 : 2;
    }
};

#endif
