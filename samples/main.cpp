// Runs the sample of every library, also after a failure, and says which ones failed.

#include "Samples.hpp"

#include <exception>
#include <iostream>

namespace {

struct Sample {
  const char *library;
  bool (*run)();
};

constexpr Sample kSamples[] = {
    {"bitsery", samples::bitsery},
    {"Catch2", samples::catch2},
    {"CLI11", samples::cli11},
    {"concurrentqueue", samples::concurrentqueue},
    {"cpptrace", samples::cpptrace},
    {"eigen3", samples::eigen3},
    {"fmt", samples::fmt},
    {"fmt-eigen", samples::fmtEigen},
    {"libassert", samples::libassert},
    {"magic_enum", samples::magicEnum},
    {"NamedType", samples::namedType},
    {"nanobench", samples::nanobench},
    {"nlohmann_json", samples::nlohmannJson},
    {"spdlog", samples::spdlog},
    {"stb", samples::stb},
    {"tl-expected", samples::tlExpected},
    {"tomlplusplus", samples::tomlplusplus},
    {"tracy", samples::tracy},
    {"unordered_dense", samples::unorderedDense},
    {"zstd", samples::zstd},
};

bool passes(const Sample &sample) {
  try {
    return sample.run();
  } catch (const std::exception &error) {
    std::cout << error.what() << '\n';
    return false;
  }
}

} // namespace

int main() {
  int failed = 0;
  for (const Sample &sample : kSamples) {
    std::cout << "== " << sample.library << std::endl;
    const bool passed = passes(sample);
    std::cout << sample.library << (passed ? ": passed" : ": FAILED") << std::endl;
    failed += passed ? 0 : 1;
  }
  std::cout << (failed == 0 ? "every sample passed" : "some samples failed") << '\n';
  return failed == 0 ? 0 : 1;
}
