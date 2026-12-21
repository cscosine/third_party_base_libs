// libassert: a failed assertion that says the values, given to a handler of our own instead of ending the program.

#include "Samples.hpp"

#include <libassert/assert.hpp>

#include <iostream>
#include <stdexcept>
#include <string>

namespace {

[[noreturn]] void throwing(const libassert::assertion_info &info) { throw std::runtime_error(info.to_string()); }

} // namespace

bool samples::libassert() {
  const libassert::handler_ptr before = libassert::get_failure_handler();
  libassert::set_failure_handler(throwing);
  std::string said;
  try {
    const int answer = 41;
    ASSERT(answer == 42, "the answer is wrong");
  } catch (const std::runtime_error &error) {
    said = error.what();
  }
  libassert::set_failure_handler(before);
  std::cout << said << '\n';
  return said.find("the answer is wrong") != std::string::npos;
}
