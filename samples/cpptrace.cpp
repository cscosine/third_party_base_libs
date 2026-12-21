// cpptrace: the stack trace of this point, and an exception that carries the trace of where it was thrown.

#include "Samples.hpp"

#include <cpptrace/cpptrace.hpp>

#include <iostream>

namespace {

void load(int index) {
  if (index < 0) {
    throw cpptrace::runtime_error("negative index");
  }
}

} // namespace

bool samples::cpptrace() {
  const cpptrace::stacktrace here = cpptrace::generate_trace();
  here.print(std::cout);

  try {
    load(-1);
  } catch (const cpptrace::exception &error) {
    std::cout << "caught: " << error.message() << '\n';
    error.trace().print(std::cout);
    return !here.empty() && !error.trace().empty();
  }
  return false;
}
