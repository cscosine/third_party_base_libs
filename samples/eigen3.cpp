// Eigen: a linear system solved with a Cholesky decomposition.

#include "Samples.hpp"

#include <Eigen/Cholesky>
#include <Eigen/Core>

#include <iostream>

bool samples::eigen3() {
  Eigen::Matrix3d A;
  A << 4, 1, 0, //
      1, 3, 1,  //
      0, 1, 2;
  const Eigen::Vector3d expected(1, -2, 3);
  const Eigen::Vector3d b = A * expected;

  const Eigen::Vector3d x = A.ldlt().solve(b);
  std::cout << "solution: " << x.transpose() << '\n';
  return x.isApprox(expected);
}
