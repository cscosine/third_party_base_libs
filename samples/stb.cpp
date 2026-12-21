// stb: an image written as PNG in memory and read back. One source of a program defines the _IMPLEMENTATION macros.

#include "Samples.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

#include <algorithm>
#include <iostream>
#include <memory>
#include <vector>

namespace {

void append(void *file, void *data, int size) {
  const auto *bytes = static_cast<const unsigned char *>(data);
  static_cast<std::vector<unsigned char> *>(file)->insert(static_cast<std::vector<unsigned char> *>(file)->end(), bytes,
                                                          bytes + size);
}

} // namespace

bool samples::stb() {
  const std::vector<unsigned char> grey{0, 50, 100, 150, 200, 250};
  std::vector<unsigned char> png;
  if (stbi_write_png_to_func(append, &png, 3, 2, 1, grey.data(), 3) == 0) {
    return false;
  }

  int width = 0;
  int height = 0;
  int channels = 0;
  const std::unique_ptr<unsigned char, decltype(&stbi_image_free)> read(
      stbi_load_from_memory(png.data(), static_cast<int>(png.size()), &width, &height, &channels, 1), stbi_image_free);
  std::cout << "PNG of " << png.size() << " bytes: " << width << "x" << height << '\n';
  return read != nullptr && width == 3 && height == 2 && std::equal(grey.begin(), grey.end(), read.get());
}
