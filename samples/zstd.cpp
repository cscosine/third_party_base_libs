// zstd: a text compressed and read back.

#include "Samples.hpp"

#include <zstd.h>

#include <iostream>
#include <string>

bool samples::zstd() {
  const std::string text(1000, 'a');
  std::string packed(ZSTD_compressBound(text.size()), '\0');
  const std::size_t size = ZSTD_compress(packed.data(), packed.size(), text.data(), text.size(), ZSTD_CLEVEL_DEFAULT);
  if (ZSTD_isError(size) != 0U) {
    std::cout << ZSTD_getErrorName(size) << '\n';
    return false;
  }
  std::cout << text.size() << " bytes in " << size << '\n';

  std::string unpacked(text.size(), '\0');
  const std::size_t read = ZSTD_decompress(unpacked.data(), unpacked.size(), packed.data(), size);
  return read == text.size() && unpacked == text;
}
