#include "quadrature_rules.h"
#include <iostream>

void GAUSS_1D::make_rule(int order)
{
    points.clear();
    
    if (order == 1) {
        // 1-point rule
        n_points = 1;
        QUADRATURE_POINT p;
        p.xi = 0.0;
        p.weight = 2.0;
        points.push_back(p);
    }
    else if (order == 2) {
        // 2-point Gauss rule
        n_points = 2;
        double x = 1.0 / sqrt(3.0);
        QUADRATURE_POINT p1, p2;
        
        p1.xi = -x;
        p1.weight = 1.0;
        points.push_back(p1);
        
        p2.xi = x;
        p2.weight = 1.0;
        points.push_back(p2);
    }
    else if (order == 3) {
        // 3-point Gauss rule
        n_points = 3;
        double x = sqrt(3.0 / 5.0);
        
        QUADRATURE_POINT p1, p2, p3;
        p1.xi = -x;
        p1.weight = 5.0 / 9.0;
        p2.xi = 0.0;
        p2.weight = 8.0 / 9.0;
        p3.xi = x;
        p3.weight = 5.0 / 9.0;
        
        points.push_back(p1);
        points.push_back(p2);
        points.push_back(p3);
    }
}

void GAUSS_2D_QUAD::make_rule(int order)
{
    points.clear();
    
    // For 2D quadrilateral: tensor product of 1D rules
    GAUSS_1D quad_1d(order);
    n_points = quad_1d.get_number_of_points() * quad_1d.get_number_of_points();
    
    for (int i = 0; i < quad_1d.get_number_of_points(); i++) {
        for (int j = 0; j < quad_1d.get_number_of_points(); j++) {
            QUADRATURE_POINT p;
            p.xi = quad_1d.get_point(i).xi;
            p.eta = quad_1d.get_point(j).xi;
            p.weight = quad_1d.get_point(i).weight * quad_1d.get_point(j).weight;
            points.push_back(p);
        }
    }
}

void GAUSS_2D_TRI::make_rule(int order)
{
    points.clear();
    
    if (order == 1) {
        // 1-point rule for triangle
        n_points = 1;
        QUADRATURE_POINT p;
        p.xi = 1.0 / 3.0;
        p.eta = 1.0 / 3.0;
        p.weight = 0.5;  // Area of reference triangle
        points.push_back(p);
    }
    else if (order == 2) {
        // 3-point rule for triangle
        n_points = 3;
        double a = 1.0 / 6.0;
        double b = 2.0 / 3.0;
        
        QUADRATURE_POINT p1, p2, p3;
        p1.xi = a;
        p1.eta = a;
        p1.weight = 1.0 / 6.0;
        
        p2.xi = b;
        p2.eta = a;
        p2.weight = 1.0 / 6.0;
        
        p3.xi = a;
        p3.eta = b;
        p3.weight = 1.0 / 6.0;
        
        points.push_back(p1);
        points.push_back(p2);
        points.push_back(p3);
    }
}

void GAUSS_3D_HEX::make_rule(int order)
{
    points.clear();
    
    // For 3D hexahedron: tensor product of 1D rules
    GAUSS_1D quad_1d(order);
    n_points = quad_1d.get_number_of_points() * 
               quad_1d.get_number_of_points() * 
               quad_1d.get_number_of_points();
    
    for (int i = 0; i < quad_1d.get_number_of_points(); i++) {
        for (int j = 0; j < quad_1d.get_number_of_points(); j++) {
            for (int k = 0; k < quad_1d.get_number_of_points(); k++) {
                QUADRATURE_POINT p;
                p.xi = quad_1d.get_point(i).xi;
                p.eta = quad_1d.get_point(j).xi;
                p.zeta = quad_1d.get_point(k).xi;
                p.weight = quad_1d.get_point(i).weight * 
                          quad_1d.get_point(j).weight * 
                          quad_1d.get_point(k).weight;
                points.push_back(p);
            }
        }
    }
}

void GAUSS_3D_TET::make_rule(int order)
{
    points.clear();
    
    if (order == 1) {
        // 1-point rule for tetrahedron
        n_points = 1;
        QUADRATURE_POINT p;
        p.xi = 0.25;
        p.eta = 0.25;
        p.zeta = 0.25;
        p.weight = 1.0 / 6.0;  // Volume of reference tet
        points.push_back(p);
    }
    else if (order == 2) {
        // 4-point rule for tetrahedron
        n_points = 4;
        double a = 0.1381966011;
        double b = 0.5854101966;
        
        QUADRATURE_POINT p1, p2, p3, p4;
        p1.xi = a;
        p1.eta = a;
        p1.zeta = a;
        p1.weight = 1.0 / 24.0;
        
        p2.xi = b;
        p2.eta = a;
        p2.zeta = a;
        p2.weight = 1.0 / 24.0;
        
        p3.xi = a;
        p3.eta = b;
        p3.zeta = a;
        p3.weight = 1.0 / 24.0;
        
        p4.xi = a;
        p4.eta = a;
        p4.zeta = b;
        p4.weight = 1.0 / 24.0;
        
        points.push_back(p1);
        points.push_back(p2);
        points.push_back(p3);
        points.push_back(p4);
    }
}
