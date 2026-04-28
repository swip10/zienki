lc = 2e-1 ;

// Quadratic (second-order) elements for P2/P1 Taylor-Hood
Mesh.ElementOrder = 2;

Point(1) = {0, 0, 0, lc} ;
Point(2) = {1, 0, 0, lc} ;
Point(3) = {1, 1, 0, lc} ;
Point(4) = {0, 1, 0, lc} ;

Line(1) = {1, 2} ;
Line(2) = {2, 3} ;
Line(3) = {3, 4} ;
Line(4) = {4, 1} ;
 
Line Loop(1) = {1, 2, 3, 4} ;
 
Plane Surface(1) = {1} ;
 
Physical Line("bottom") = {1} ;
Physical Line("right") = {2} ;
Physical Line("top") = {3} ;
Physical Line("left") = {4} ;
 
Physical Surface("all") = {1} ;

