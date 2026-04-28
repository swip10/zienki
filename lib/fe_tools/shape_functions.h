#ifndef _SHAPE_FUNCTIONS_H_
#define _SHAPE_FUNCTIONS_H_

#include "constants.h"
#include "factory.h"

// Rajouter les Q1 et Q2

class shape_functions
{
public:
  shape_functions() : shape(0), grad_shape(0) { ; }
  virtual ~shape_functions() { delete[] shape; delete[] grad_shape; }
  
  virtual double* evaluate_functions(const double* coord) const = 0;
  virtual double* evaluate_grads(const double* coord) const = 0;
  
  int get_nb_shape_functions() const { return nb_shape; }
  int get_space_dim() const { return space_dim; }
  
protected:
  double* shape;
  double* grad_shape;
  int nb_shape, space_dim, approx_basis_dim;
};

// ********** P0 - 1d  ************

class shape_functions_P01d : public shape_functions
{
public:
  shape_functions_P01d();
  virtual ~shape_functions_P01d() { ; }
  
  virtual double* evaluate_functions(const double* coord) const;
  virtual double* evaluate_grads(const double* coord) const;  
};

// ********** P0 - 2d  ************

class shape_functions_P02d : public shape_functions
{
public:
  shape_functions_P02d();
  virtual ~shape_functions_P02d() { ; }
  
  virtual double* evaluate_functions(const double* coord) const;
  virtual double* evaluate_grads(const double* coord) const;
};

// ********** P0 - 3d  ************

class shape_functions_P03d : public shape_functions
{
public:
  shape_functions_P03d();
  virtual ~shape_functions_P03d() { ; }
  
  virtual double* evaluate_functions(const double* coord) const;
  virtual double* evaluate_grads(const double* coord) const;  
};


// ********** P1 - 1d  ************

class shape_functions_P11d : public shape_functions
{
public:
  shape_functions_P11d();
  virtual ~shape_functions_P11d() { ; }
  
  virtual double* evaluate_functions(const double* coord) const;
  virtual double* evaluate_grads(const double* coord) const;
};

// ********** P1 - 2d  ************

class shape_functions_P12d : public shape_functions
{
public:
  shape_functions_P12d();
  virtual ~shape_functions_P12d() { ; }
  
  virtual double* evaluate_functions(const double* coord) const;
  virtual double* evaluate_grads(const double* coord) const;
};

// ********** P1 - 3d  ************

class shape_functions_P13d : public shape_functions
{
public:
  shape_functions_P13d();
  virtual ~shape_functions_P13d() { ; }
  
  virtual double* evaluate_functions(const double* coord) const;
  virtual double* evaluate_grads(const double* coord) const;
};

// ********** P2 - 1d  ************

class shape_functions_P21d : public shape_functions
{
public:
  shape_functions_P21d();
  virtual ~shape_functions_P21d() { ; }
  
  virtual double* evaluate_functions(const double* coord) const;
  virtual double* evaluate_grads(const double* coord) const;
};

// ********** P2 - 2d  ************

class shape_functions_P22d : public shape_functions
{
public:
  shape_functions_P22d();
  virtual ~shape_functions_P22d() { ; }
  
  virtual double* evaluate_functions(const double* coord) const;
  virtual double* evaluate_grads(const double* coord) const;
};


#endif
