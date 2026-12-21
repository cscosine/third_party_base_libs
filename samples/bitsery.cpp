// bitsery: a structure into bytes and back.

#include "Samples.hpp"

#include <bitsery/adapter/buffer.h>
#include <bitsery/bitsery.h>
#include <bitsery/traits/string.h>
#include <bitsery/traits/vector.h>

#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Camera {
  std::string name;
  std::vector<std::int32_t> size;
};

template <typename S> void serialize(S &serializer, Camera &camera) {
  serializer.text1b(camera.name, 100); // at most: what is read is checked
  serializer.container4b(camera.size, 2);
}

using Buffer = std::vector<std::uint8_t>;

} // namespace

bool samples::bitsery() {
  const Camera camera{"left", {640, 480}};
  Buffer buffer;
  const std::size_t size = bitsery::quickSerialization<bitsery::OutputBufferAdapter<Buffer>>(buffer, camera);
  std::cout << size << " bytes\n";

  Camera read;
  const auto [error, complete] =
      bitsery::quickDeserialization<bitsery::InputBufferAdapter<Buffer>>({buffer.begin(), size}, read);
  return error == bitsery::ReaderError::NoError && complete && read.name == camera.name && read.size == camera.size;
}
