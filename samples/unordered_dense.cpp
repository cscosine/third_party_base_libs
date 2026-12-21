// unordered_dense: a hash map with its values side by side.

#include "Samples.hpp"

#include <ankerl/unordered_dense.h>

#include <iostream>
#include <string>

bool samples::unorderedDense() {
  ankerl::unordered_dense::map<std::string, int> sizes;
  sizes["left"] = 640;
  sizes["right"] = 1280;
  sizes.erase("left");
  for (const auto &[name, size] : sizes) {
    std::cout << name << ": " << size << '\n';
  }
  return sizes.size() == 1 && sizes.at("right") == 1280;
}
