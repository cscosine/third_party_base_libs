// NamedType: a type of its own for a number, so that it is not taken for another one.

#include "Samples.hpp"

#include <NamedType/named_type.hpp>

#include <iostream>

namespace {

using Width = fluent::NamedType<int, struct WidthTag, fluent::Addable>;
using Height = fluent::NamedType<int, struct HeightTag>;

int area(const Width &width, const Height &height) { return width.get() * height.get(); }

} // namespace

bool samples::namedType() {
  const int found = area(Width(2) + Width(3), Height(4)); // area(Height(4), Width(5)) does not compile
  std::cout << "area: " << found << '\n';
  return found == 20;
}
