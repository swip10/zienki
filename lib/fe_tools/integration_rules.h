#ifndef _INTEGRATION_RULES_H_
#define _INTEGRATION_RULES_H_

#include "constants.h"

class integration_rules
{
public:
  integration_rules() : coordinates(0), p_c(0), weights(0), p_w(0), number_of_points(0) { ; }
  
  virtual ~integration_rules() { delete[] coordinates; delete[] weights; }
  static integration_rules* create(int space_dim);
  
  int get_number_of_points() const { return number_of_points; }
  const double& get_weight(int& i) const { return p_w[i]; }
  const double* get_coordinates(int& i) const { return p_c + i*spatial_dim; }
  int get_spatial_dimension() const { return spatial_dim; }
  
  virtual void activate_rule(integration::order lorder) = 0;
  
protected:
  double* coordinates, *p_c;
  double* weights, *p_w;
  int number_of_points;
  int spatial_dim;
};


// ********** Integration rules 1d on [-1,1]  ************

class integration_rules_1d : public integration_rules
{
public:
  integration_rules_1d();
  virtual ~integration_rules_1d() { ; }
  
  virtual void activate_rule(integration::order lorder);
};


// ********** Integration rules 2d on [(0,0) (1,0) (0,1)]  ************

class integration_rules_2d : public integration_rules
{
public:
  integration_rules_2d();
  virtual ~integration_rules_2d() { ; }
  
  virtual void activate_rule(integration::order lorder);
};

// ********** Integration rules 3d ************

class integration_rules_3d : public integration_rules
{
public:
  integration_rules_3d();
  virtual ~integration_rules_3d() { ; }
  
  virtual void activate_rule(integration::order lorder);
};

#endif
