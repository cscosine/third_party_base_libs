# The sample of nanobind: a program with Python inside, which imports a module made with nanobind. Built as a user of
# the package builds it, alone on a clean machine (third_party_base_libs_project.py).
#
# Not in samples/: the development package of Python brings others with it (zlib's), which a library there could need
# without saying so. On Linux only: elsewhere a clean machine has no Python, and the program says so.
#
# Layout standalone: its workspace, _csw, is filled by csorchestrator.
cmake_minimum_required(VERSION 3.31)
include(csCMakeSetup)
cs_macos_deployment_target(13.3)
project(samples_python VERSION 1.0.0 LANGUAGES CXX)

include(csCMake)

cs_initialize_project(
  NAMESPACE samples_python
  CXX_STANDARD 17
  DEFAULT_CONFIG Release
  DEFAULT_COMPILE_PROFILES cscmake_checks_standard
)

cs_add_executable(samples_python)
if(LINUX)
  # Python first, by who uses nanobind: a module is for the version of Python it is built with
  cs_find_package(samples_python PRIVATE Python 3.10 REQUIRED COMPONENTS Interpreter Development)
  cs_find_package(samples_python PRIVATE nanobind REQUIRED CONFIG)
  # nanobind_add_module makes a module Python loads from a file; here the module is in the program
  nanobind_build_library(nanobind-static AS_SYSINCLUDE)
  cs_target_sources(samples_python PRIVATE nanobind.cpp)
  cs_target_link_libraries(samples_python PRIVATE nanobind-static Python::Python)
else()
  cs_target_sources(samples_python PRIVATE no_python.cpp)
endif()

cs_deployment(samples_python TARGETS samples_python)
