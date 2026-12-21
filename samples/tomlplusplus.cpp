// tomlplusplus: a TOML configuration read.

#include "Samples.hpp"

#include <toml++/toml.hpp>

#include <iostream>
#include <string>
#include <string_view>

bool samples::tomlplusplus() {
  constexpr std::string_view text = "[camera]\nname = \"left\"\nwidth = 640\n";
  const toml::table config = toml::parse(text);
  const std::string name = config["camera"]["name"].value_or(std::string());
  const int width = config["camera"]["width"].value_or(0);
  std::cout << name << ", " << width << '\n';
  return name == "left" && width == 640;
}
