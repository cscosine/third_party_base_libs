# The samples of the libraries, one source each: built as a user of their packages builds them, alone on a clean machine
# (third_party_base_libs_project.py).
#
# Layout standalone: its workspace, _csw, is filled by csorchestrator.
cmake_minimum_required(VERSION 3.31)
include(csCMakeSetup)
cs_macos_deployment_target(13.3)
project(samples VERSION 1.0.0 LANGUAGES CXX)

include(csCMake)

cs_initialize_project(
  NAMESPACE samples
  CXX_STANDARD 17
  DEFAULT_CONFIG Release
  DEFAULT_COMPILE_PROFILES cscmake_checks_standard
)

cs_add_executable(samples)
# The libraries that depend on others first (fmt-eigen, libassert, spdlog, cpptrace): a package that does not find its
# own dependencies fails here, instead of using what another one has found.
cs_find_package(samples PRIVATE fmt-eigen REQUIRED CONFIG)
cs_find_package(samples PRIVATE libassert REQUIRED CONFIG)
cs_find_package(samples PRIVATE spdlog REQUIRED CONFIG)
cs_find_package(samples PRIVATE cpptrace REQUIRED CONFIG)
cs_find_package(samples PRIVATE Bitsery REQUIRED CONFIG)
cs_find_package(samples PRIVATE Catch2 REQUIRED CONFIG)
cs_find_package(samples PRIVATE CLI11 REQUIRED CONFIG)
cs_find_package(samples PRIVATE concurrentqueue REQUIRED CONFIG)
cs_find_package(samples PRIVATE Eigen3 REQUIRED CONFIG)
cs_find_package(samples PRIVATE fmt REQUIRED CONFIG)
cs_find_package(samples PRIVATE magic_enum REQUIRED CONFIG)
cs_find_package(samples PRIVATE NamedType REQUIRED CONFIG)
cs_find_package(samples PRIVATE nanobench REQUIRED CONFIG)
cs_find_package(samples PRIVATE nlohmann_json REQUIRED CONFIG)
cs_find_package(samples PRIVATE stb REQUIRED CONFIG)
cs_find_package(samples PRIVATE tl-expected REQUIRED CONFIG)
cs_find_package(samples PRIVATE tomlplusplus REQUIRED CONFIG)
cs_find_package(samples PRIVATE Tracy REQUIRED CONFIG)
cs_find_package(samples PRIVATE unordered_dense REQUIRED CONFIG)
cs_find_package(samples PRIVATE zstd REQUIRED CONFIG)
cs_target_sources(
  samples
  PRIVATE
    main.cpp
    Samples.hpp
    bitsery.cpp
    Catch2.cpp
    CLI11.cpp
    concurrentqueue.cpp
    cpptrace.cpp
    eigen3.cpp
    fmt.cpp
    fmt-eigen.cpp
    libassert.cpp
    magic_enum.cpp
    NamedType.cpp
    nanobench.cpp
    nlohmann_json.cpp
    spdlog.cpp
    stb.cpp
    tl-expected.cpp
    tomlplusplus.cpp
    tracy.cpp
    unordered_dense.cpp
    zstd.cpp
)
cs_target_link_libraries(
  samples
  PRIVATE
    Bitsery::bitsery
    Catch2::Catch2
    CLI11::CLI11
    concurrentqueue::concurrentqueue
    cpptrace::cpptrace
    Eigen3::Eigen
    fmt::fmt
    fmt-eigen::fmt-eigen
    libassert::assert
    magic_enum::magic_enum
    NamedType
    nanobench::nanobench
    nlohmann_json::nlohmann_json
    spdlog::spdlog
    stb::stb
    tl::expected
    tomlplusplus::tomlplusplus
    Tracy::TracyClient
    unordered_dense::unordered_dense
    zstd::libzstd
)

cs_deployment(samples TARGETS samples)
