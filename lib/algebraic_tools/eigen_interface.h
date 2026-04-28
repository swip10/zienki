#ifndef _EIGEN_INTERFACE_H
#define _EIGEN_INTERFACE_H

#include <Eigen/Dense>

namespace eigen
{
  typedef Eigen::MatrixXd CMatrix;

  inline double determinant(const Eigen::MatrixXd& A) { return A.determinant(); }
  inline Eigen::MatrixXd InverseMatrix(const Eigen::MatrixXd& A) { return A.inverse(); }
  inline Eigen::MatrixXd InverseAndTransposeMatrix(const Eigen::MatrixXd& A) { return (A.inverse()).transpose(); }
}

#endif
