// tl-expected: a value or the reason there is none, without exceptions.

#include "Samples.hpp"

#include <tl/expected.hpp>

#include <iostream>
#include <string>

namespace {

tl::expected<int, std::string> half(int value) {
  if (value % 2 != 0) {
    return tl::make_unexpected("odd: " + std::to_string(value));
  }
  return value / 2;
}

} // namespace

bool samples::tlExpected() {
  const tl::expected<int, std::string> three = half(12).and_then(half);
  const tl::expected<int, std::string> none = half(6).and_then(half);
  if (!three.has_value() || none.has_value()) {
    return false;
  }
  std::cout << *three << ", " << none.error() << '\n';
  return *three == 3 && none.error() == "odd: 3";
}
