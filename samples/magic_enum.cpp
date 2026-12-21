// magic_enum: the names of an enum's values, both ways.

#include "Samples.hpp"

#include <magic_enum/magic_enum.hpp>

#include <iostream>

namespace {

enum class Colour { kRed, kGreen, kBlue };

} // namespace

bool samples::magicEnum() {
  for (const Colour colour : magic_enum::enum_values<Colour>()) {
    std::cout << magic_enum::enum_name(colour) << '\n';
  }
  return magic_enum::enum_name(Colour::kGreen) == "kGreen" && magic_enum::enum_cast<Colour>("kBlue") == Colour::kBlue;
}
