// tracy: a function measured. The package is on demand: nothing is recorded until the viewer connects.

#include "Samples.hpp"

#include <tracy/Tracy.hpp>

#include <iostream>

bool samples::tracy() {
  ZoneScopedN("the sample of tracy");
  int sum = 0;
  for (int frame = 1; frame <= 3; ++frame) {
    ZoneScopedN("frame");
    sum += frame;
    FrameMark;
  }
  std::cout << (TracyIsConnected ? "a viewer is connected" : "no viewer") << '\n';
  return sum == 6;
}
