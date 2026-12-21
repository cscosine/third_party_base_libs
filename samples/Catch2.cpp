// Catch2: a test, run by a main of our own (Catch2::Catch2WithMain brings one).

#include "Samples.hpp"

#include <catch2/catch_session.hpp>
#include <catch2/catch_test_macros.hpp>

#include <vector>

TEST_CASE("a vector grows") {
  std::vector<int> values;
  REQUIRE(values.empty());
  values.push_back(1);
  CHECK(values.size() == 1);
}

bool samples::catch2() { return Catch::Session().run() == 0; }
