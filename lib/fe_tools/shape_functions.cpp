#include "shape_functions.h"
#include <iostream>
#include "configuration.h"

//      *************** P0 1d *****************************

Declare_Object(shape_functions,shape_functions_P01d,1);

shape_functions_P01d::shape_functions_P01d() : shape_functions()
{
  space_dim = 1;
  approx_basis_dim = 1;
  nb_shape = 1;
  
  shape = new double[nb_shape];
  grad_shape = new double[nb_shape*space_dim];
  
  shape[0] = 1; grad_shape[0] = 0;
}

double* shape_functions_P01d::evaluate_functions(const double* coord) const
{
  double* res = new double[1];
  res[0] = 1;  
  return res;
}

double* shape_functions_P01d::evaluate_grads(const double* coord) const
{
  double* res = new double[1];
  res[0] = 0;  
  return res;
}


//      *************** P0 2d *****************************

Declare_Object(shape_functions,shape_functions_P02d,2);

shape_functions_P02d::shape_functions_P02d() : shape_functions()
{
  space_dim = 2;
  approx_basis_dim = 1;
  nb_shape = 1;
  
  shape = new double[nb_shape];
  grad_shape = new double[nb_shape*space_dim];
  
  shape[0] = 1; grad_shape[0] = 0; grad_shape[1] = 0;
}

double* shape_functions_P02d::evaluate_functions(const double* coord) const
{
  double* res = new double[1];
  res[0] = 1;  
  return res;
}

double* shape_functions_P02d::evaluate_grads(const double* coord) const
{
  double* res = new double[2];
  res[0] = 0; res[1] = 0;  
  return res;
}

//      *************** P0 3d *****************************

Declare_Object(shape_functions,shape_functions_P03d,3);

shape_functions_P03d::shape_functions_P03d() : shape_functions()
{
  space_dim = 3;
  approx_basis_dim = 1;
  nb_shape = 1;
  
  shape = new double[nb_shape];
  grad_shape = new double[nb_shape*space_dim];
  
  shape[0] = 1; grad_shape[0] = 0; grad_shape[1] = 0; grad_shape[2] = 0;
}

double* shape_functions_P03d::evaluate_functions(const double* coord) const
{
  double* res = new double[1];
  res[0] = 1;  
  return res;
}

double* shape_functions_P03d::evaluate_grads(const double* coord) const
{
  double* res = new double[3];
  res[0] = 0; res[1] = 0; res[2] = 0;
  return res;
}


//      *************** P1 1d *****************************

Declare_Object(shape_functions,shape_functions_P11d,11);

shape_functions_P11d::shape_functions_P11d() : shape_functions()
{
  space_dim = 1;
  approx_basis_dim = 2;
  nb_shape = 2;
  
  shape = new double[nb_shape*approx_basis_dim];
  grad_shape = new double[nb_shape*space_dim];
  
  // N1 = 0.5 - 0.5*x; N2 = 0.5 + 0.5*x on [-1,+1]
  shape[0] = 0.5; shape[1] = -0.5; shape[2] = shape[3] = 0.5;
  grad_shape[0] = -0.5; grad_shape[1] = 0.5;  
}


double* shape_functions_P11d::evaluate_functions(const double* coord) const
{
  double* res = new double[nb_shape];
  res[0] = shape[0] + shape[1]*coord[0];
  res[1] = shape[2] + shape[3]*coord[0];
  
  return res;
}

double* shape_functions_P11d::evaluate_grads(const double* coord) const
{
  double* res = new double[nb_shape*space_dim];
  res[0] = grad_shape[0]; res[1] = grad_shape[1];
  
  return res;
}


//      *************** P1 2d *****************************

Declare_Object(shape_functions,shape_functions_P12d,12);

shape_functions_P12d::shape_functions_P12d() : shape_functions()
{
  space_dim = 2;
  approx_basis_dim = 3;
  nb_shape = 3;
  
  shape = new double[nb_shape*approx_basis_dim];
  grad_shape = new double[nb_shape*space_dim];
  
  // N1 = 1-x-y; N2 = x, N3 = y; on the unit right triangle
  shape[0] = 1; shape[1] = -1; shape[2] = -1;
  shape[3] = 0; shape[4] = 1; shape[5] = 0;
  shape[6] = 0; shape[7] = 0; shape[8] = 1;
  
  grad_shape[0] = -1; grad_shape[1] = -1;  // for dN1/dx and dN1/dy
  grad_shape[2] = 1; grad_shape[3] = 0;
  grad_shape[4] = 0; grad_shape[5] = 1;
}

double* shape_functions_P12d::evaluate_functions(const double* coord) const
{
  double* res = new double[nb_shape];
  for (int i=0; i<nb_shape; i++)
  {
    const double* p_sh = shape + i*approx_basis_dim;
    res[i] = p_sh[0] + p_sh[1]*coord[0] + p_sh[2]*coord[1];
  }
  
  return res;
}

double* shape_functions_P12d::evaluate_grads(const double* coord) const
{
  double* res = new double[nb_shape*space_dim];
  for (int i=0; i<nb_shape*space_dim; i++)
    res[i] = grad_shape[i];
  
  return res;
}

//      *************** P1 3d *****************************

Declare_Object(shape_functions,shape_functions_P13d,13);

shape_functions_P13d::shape_functions_P13d() : shape_functions()
{
  space_dim = 3;
  approx_basis_dim = 4;
  nb_shape = 4;
  
  shape = new double[nb_shape*approx_basis_dim];
  grad_shape = new double[nb_shape*space_dim];
  
  // N1 = 1-x-y-z; N2 = x, N3 = y; N4 = z; on the unit right tetrahedron
  shape[0] = 1; shape[1] = -1; shape[2] = -1; shape[3] = -1;
  shape[4] = 0; shape[5] = 1; shape[6] = 0; shape[7] = 0;
  shape[8] = 0; shape[9] = 0; shape[10] = 1; shape[11] = 0;
  shape[12] = 0; shape[13] = 0; shape[14] = 0; shape[15] = 1;
  
  grad_shape[0] = -1; grad_shape[1] = -1; grad_shape[2] = -1; // dN1/dx, dN1/dy, dN1/dz
  grad_shape[3] = 1;  grad_shape[4] = 0;  grad_shape[5] = 0;  // dN2
  grad_shape[6] = 0;  grad_shape[7] = 1;  grad_shape[8] = 0;  // dN3 (N3=y)
  grad_shape[9] = 0;  grad_shape[10] = 0; grad_shape[11] = 1; // dN4 (N4=z)
}

double* shape_functions_P13d::evaluate_functions(const double* coord) const
{
  double* res = new double[nb_shape];
  for (int i=0; i<nb_shape; i++)
  {
    const double* p_sh = shape + i*approx_basis_dim;
    res[i] = p_sh[0] + p_sh[1]*coord[0] + p_sh[2]*coord[1] + p_sh[3]*coord[2];
  }
  return res;
}

double* shape_functions_P13d::evaluate_grads(const double* coord) const
{
  
  double* res = new double[nb_shape*space_dim];
  for (int i=0; i<nb_shape*space_dim; i++)
    res[i] = grad_shape[i];
  
  return res;
}

//      *************** P2 1d *****************************

Declare_Object(shape_functions,shape_functions_P21d,21);

shape_functions_P21d::shape_functions_P21d() : shape_functions()
{
  space_dim = 1;
  approx_basis_dim = 3;
  nb_shape = 3;
  
  shape = new double[nb_shape*approx_basis_dim];
  grad_shape = new double[nb_shape*space_dim*2];
  
  // N1 = x(x-1)/2, N2 = x(x+1)/2, N3 = 1-x*x, basis = 1, x, x*x
  shape[0] = 0; shape[1] = -0.5; shape[2] = 0.5;
  shape[3] = 0; shape[4] = 0.5; shape[5] = 0.5;
  shape[6] = 1; shape[7] = 0; shape[8] = -1;
  
  grad_shape[0] = -0.5; grad_shape[1] = 1;  
  grad_shape[2] = 0.5; grad_shape[3] = 1;
  grad_shape[4] = 0; grad_shape[5] = -2;
}

double* shape_functions_P21d::evaluate_functions(const double* coord) const
{
  double* res = new double[nb_shape];
  double x = coord[0];
  
  for (int i=0; i<nb_shape; i++)
  {
    const double* p_sh = shape + i*approx_basis_dim;
    res[i] = p_sh[0] + p_sh[1]*x + p_sh[2]*x*x;
  }
    
  return res;
}

double* shape_functions_P21d::evaluate_grads(const double* coord) const
{
  double* res = new double[nb_shape*space_dim];
  
  for (int i=0; i<nb_shape; i++)
  {
    const double* p_grad = grad_shape + i*2;
    res[i] = p_grad[0] + p_grad[1]*coord[0];
  }  
  
  return res;
}


//      *************** P2 2d *****************************

Declare_Object(shape_functions,shape_functions_P22d,22);

shape_functions_P22d::shape_functions_P22d() : shape_functions()
{
  space_dim = 2;
  approx_basis_dim = 6;
  nb_shape = 6;
  
  shape = new double[nb_shape*approx_basis_dim];
  grad_shape = new double[nb_shape*space_dim*3];
  
  // N1 = -λ(1-2λ), N2 = -x(1-2x), N3 = -y(1-2y), N4 = 4xλ, N5 = 4yx, N6 = 4yλ, avec λ = 1-x-y
    
  shape[0] = 1; shape[1] = -3; shape[2] = -3; shape[3] = 4; shape[4] = 2; shape[5] = 2; // N1, 1, x, y, xy, x², y²
  shape[6] = 0; shape[7] = -1; shape[8] = 0; shape[9] = 0; shape[10] = 2; shape[11] = 0;
  shape[12] = 0; shape[13] = 0; shape[14] = -1; shape[15] = 0; shape[16] = 0; shape[17] = 2;
  shape[18] = 0; shape[19] = 4; shape[20] = 0; shape[21] = -4; shape[22] = -4; shape[23] = 0;
  shape[24] = 0; shape[25] = 0; shape[26] = 0; shape[27] = 4; shape[28] = 0; shape[29] = 0;
  shape[30] = 0; shape[31] = 0; shape[32] = 4; shape[33] = -4; shape[34] = 0; shape[35] = -4;

  
  grad_shape[0] = -3; grad_shape[1] = 4; grad_shape[2] = 4; // dN1/dx
  grad_shape[3] = -3; grad_shape[4] = 4; grad_shape[5] = 4; // dN1/dy
  
  grad_shape[6] = -1; grad_shape[7] = 4; grad_shape[8] = 0;
  grad_shape[9] = 0; grad_shape[10] = 0; grad_shape[11] = 0;
  
  grad_shape[12] = 0; grad_shape[13] = 0; grad_shape[14] = 0;
  grad_shape[15] = -1; grad_shape[16] = 0; grad_shape[17] = 4;
  
  grad_shape[18] = 4; grad_shape[19] = -8; grad_shape[20] = -4;
  grad_shape[21] = 0; grad_shape[22] = -4; grad_shape[23] = 0;
  
  grad_shape[24] = 0; grad_shape[25] = 0; grad_shape[26] = 4;
  grad_shape[27] = 0; grad_shape[28] = 4; grad_shape[29] = 0;
  
  grad_shape[30] = 0; grad_shape[31] = 0; grad_shape[32] = -4;
  grad_shape[33] = 4; grad_shape[34] = -4; grad_shape[35] = -8;  
}

double* shape_functions_P22d::evaluate_functions(const double* coord) const
{
  double* res = new double[nb_shape];
  double x = coord[0], y = coord[1];
  
  for (int i=0; i<nb_shape; i++)
  {
    const double* p_sh = shape + i*approx_basis_dim;
    res[i] = p_sh[0] + p_sh[1]*x + p_sh[2]*y + p_sh[3]*x*y + p_sh[4]*x*x + p_sh[5]*y*y;
  }
    
  return res;
}

double* shape_functions_P22d::evaluate_grads(const double* coord) const
{
  double* res = new double[nb_shape*space_dim];
  double x = coord[0], y = coord[1];
  
  for (int i=0; i<nb_shape; i++)
  {
    for (int j=0; j<space_dim; j++)
    {
      const double* p_grad = grad_shape + i*space_dim*3 + j*3;
      res[i*space_dim+j] = p_grad[0] + p_grad[1]*x + p_grad[2]*y;
    }
  }  
  
  return res;
}
