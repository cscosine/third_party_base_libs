// fmt-eigen: Eigen's matrices printed with fmt.

#include "Samples.hpp"

#include <fmt-eigen/fmt_eigen.h>

#include <Eigen/Core>

#include <string>

bool samples::fmtEigen() {
  const std::string text = fmt::format("{}", Eigen::RowVector3i(1, 2, 3));
  fmt::println("{}", text);
  return text.find('2') != std::string::npos;
}
