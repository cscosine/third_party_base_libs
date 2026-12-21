// CLI11: the options of a command line.

#include "Samples.hpp"

#include <CLI/CLI.hpp>

#include <iostream>
#include <string>

bool samples::cli11() {
  CLI::App app("the sample of CLI11");
  int count = 0;
  std::string name;
  app.add_option("--count", count, "how many")->required();
  app.add_option("name", name, "of what");
  app.parse("--count 3 images");
  std::cout << count << ' ' << name << '\n';
  return count == 3 && name == "images";
}
