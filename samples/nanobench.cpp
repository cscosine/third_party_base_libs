// nanobench: the time of a small piece of code. One source of a program defines ANKERL_NANOBENCH_IMPLEMENT.

#include "Samples.hpp"

#define ANKERL_NANOBENCH_IMPLEMENT
#include <nanobench.h>

#include <cstdint>
#include <iostream>

bool samples::nanobench() {
  std::uint64_t value = 1;
  ankerl::nanobench::Bench bench;
  bench.output(&std::cout).epochs(3).minEpochIterations(100);
  bench.run("multiply", [&value] { ankerl::nanobench::doNotOptimizeAway(value *= 3); });
  return bench.results().size() == 1;
}
