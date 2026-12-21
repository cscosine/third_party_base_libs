// spdlog: a logger with a pattern, here into a text.

#include "Samples.hpp"

#include <spdlog/sinks/ostream_sink.h>
#include <spdlog/spdlog.h>

#include <iostream>
#include <memory>
#include <sstream>
#include <string>

bool samples::spdlog() {
  std::ostringstream written;
  spdlog::logger logger("camera", std::make_shared<spdlog::sinks::ostream_sink_mt>(written));
  logger.set_pattern("[%n] [%l] %v");
  logger.debug("not said: below the level");
  logger.info("frame {} of {}", 3, 10);
  std::cout << written.str();
  return written.str().find("[camera] [info] frame 3 of 10") == 0;
}
