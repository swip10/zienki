#ifndef _QUADRATURE_RULES_H_
#define _QUADRATURE_RULES_H_

#include <vector>
#include <cmath>

using namespace std;

class QUADRATURE_POINT
{
public:
    double xi, eta, zeta;    // Natural coordinates
    double weight;           // Integration weight
    double jacobian;         // Jacobian at this point

    QUADRATURE_POINT() : xi(0), eta(0), zeta(0), weight(1.0), jacobian(1.0) {}
};

class QUADRATURE_RULE
{
protected:
    vector<QUADRATURE_POINT> points;
    int n_points;

public:
    QUADRATURE_RULE() : n_points(0) {}
    virtual ~QUADRATURE_RULE() {}

    int get_number_of_points() const { return n_points; }
    const QUADRATURE_POINT& get_point(int i) const { return points[i]; }
};

// 1D Gauss quadrature on [-1, 1]
class GAUSS_1D : public QUADRATURE_RULE
{
public:
    GAUSS_1D(int order) { make_rule(order); }
    void make_rule(int order);
};

// 2D Gauss quadrature on [-1,1]x[-1,1] (Triangular and Rectangular)
class GAUSS_2D_QUAD : public QUADRATURE_RULE
{
public:
    GAUSS_2D_QUAD(int order) { make_rule(order); }
    void make_rule(int order);
};

class GAUSS_2D_TRI : public QUADRATURE_RULE
{
public:
    GAUSS_2D_TRI(int order) { make_rule(order); }
    void make_rule(int order);
};

// 3D Gauss quadrature
class GAUSS_3D_HEX : public QUADRATURE_RULE
{
public:
    GAUSS_3D_HEX(int order) { make_rule(order); }
    void make_rule(int order);
};

class GAUSS_3D_TET : public QUADRATURE_RULE
{
public:
    GAUSS_3D_TET(int order) { make_rule(order); }
    void make_rule(int order);
};

#endif
