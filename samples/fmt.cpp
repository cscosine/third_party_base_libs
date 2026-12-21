// fmt: text from a format string checked at compile time, from a range, and from a type of our own.

#include "Samples.hpp"

#include <fmt/format.h>
#include <fmt/ranges.h>

#include <string>
#include <vector>

namespace {

struct Size {
  int width;
  int height;
};

} // namespace

template <> struct fmt::formatter<Size> {
  static constexpr auto parse(const fmt::format_parse_context &context) { return context.begin(); }

  auto format(const Size &size, fmt::format_context &context) const {
    return fmt::format_to(context.out(), "{}x{}", size.width, size.height);
  }
};

bool samples::fmt() {
  const std::vector<int> values{1, 2, 3};
  const std::string text = fmt::format("{:05d} {:#x} {} {}", 42, 42, values, Size{640, 480});
  fmt::println("{}", text);
  return text == "00042 0x2a [1, 2, 3] 640x480";
}
