// nlohmann_json: JSON read, changed and written.

#include "Samples.hpp"

#include <nlohmann/json.hpp>

#include <iostream>
#include <string>

bool samples::nlohmannJson() {
  nlohmann::json camera = nlohmann::json::parse(R"({"name": "left", "size": [640, 480]})");
  camera["size"][0] = 1280;
  const std::string text = camera.dump();
  std::cout << text << '\n';
  return text == R"({"name":"left","size":[1280,480]})";
}
