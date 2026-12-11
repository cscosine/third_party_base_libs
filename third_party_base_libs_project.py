#!/usr/bin/env python3
"""third_party_base_libs on csorchestrator 1.0 (branch ``feature/csorchestrator-1.0``): the third-party base libraries
built for every platform: checked out, built and released (locally, in the workspace's ``release/``; the GitHub
workflow builds only, until csorchestrator's S3f).

    csorchestrator --recipe third_party_base_libs_project.py describe
    csorchestrator --recipe third_party_base_libs_project.py generate github
"""

import tomllib
from pathlib import Path

from csorchestrator.api.project import Project
from csorchestrator.api.recipe import Recipe
from csorchestrator.domain.package import Package
from csorchestrator.domain.platform import Architecture, Compiler, Generator, Host, OsVersion
from csorchestrator.domain.scope import Variant
from csorchestrator.toolbox import cscmake
from csorchestrator.toolbox.cscmake import DEBUG, RELEASE, CsCMake

GIT = "https://github.com/cscosine"
VERSION = tomllib.loads((Path(__file__).parent / "pyproject.toml").read_text(encoding="utf-8"))["project"]["version"]
"""The version of the release: the project's (``pyproject.toml``)."""
CSCMAKE_REF = "v1.4.0-rc3"
"""The first csCMake with csCMake in ``<workspace>/src/csCMake`` (its ``src`` layout)."""
BRANCH = "feature/csorchestrator-1.0"
"""The libraries on csCMake's ``src`` layout: a branch of each until the move to 1.0 is released, then their tags."""


def _variants() -> tuple[Variant, ...]:
    """Ubuntu 22.04 / 24.04 / 26.04 (x64: Ninja Multi-Config, arm64: Ninja; gcc and clang), Windows (Visual Studio
    2022 and 2026; MSVC and clang-cl), macOS 15 / 26 (arm64, Apple Clang; Ninja Multi-Config and Xcode)."""
    linux = tuple(
        cscmake.variant(Host.LINUX, os_version, architecture, compiler, generator)
        for os_version in (OsVersion.UBUNTU_22_04, OsVersion.UBUNTU_24_04, OsVersion.UBUNTU_26_04)
        for architecture, generator in (
            (Architecture.X64, Generator.NINJA_MULTI_CONFIG),
            (Architecture.ARM64, Generator.NINJA),
        )
        for compiler in (Compiler.GCC, Compiler.CLANG)
    )
    windows = tuple(
        cscmake.variant(Host.WINDOWS, OsVersion.WINDOWS_10, Architecture.X64, compiler, generator)
        for compiler in (Compiler.MSVC, Compiler.MSVC_CLANG)
        for generator in (Generator.VISUAL_STUDIO_2022, Generator.VISUAL_STUDIO_2026)
    )
    macos = tuple(
        cscmake.variant(Host.MACOS, os_version, Architecture.ARM64, Compiler.APPLE_CLANG, generator)
        for os_version in (OsVersion.MACOS_15, OsVersion.MACOS_26)
        for generator in (Generator.NINJA_MULTI_CONFIG, Generator.XCODE)
    )
    return (*linux, *windows, *macos)


def create_recipe() -> Recipe:
    p = Project("third_party_base_libs", variants=_variants(), git=GIT, depth=1, version=VERSION)
    p.repo("csCMake", ref=CSCMAKE_REF)

    def headers(name: str) -> None:
        """A header-only library: built in release, published as its headers."""
        p.repo(name, ref=BRANCH).build(CsCMake(RELEASE)).publish(Package.HEADERS)

    eigen3 = p.repo("eigen3", ref=BRANCH).build(CsCMake(RELEASE)).publish(Package.HEADERS)
    fmt = p.repo("fmt", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).publish()
    p.repo("fmt-eigen", ref=BRANCH).build(CsCMake(RELEASE)).depends_on(eigen3, fmt).publish(Package.HEADERS)
    zstd = p.repo("zstd", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).publish()
    cpptrace = p.repo("cpptrace", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).depends_on(zstd).publish()
    p.repo("magic_enum", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).publish(Package.HEADERS)
    p.repo("libassert", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).depends_on(cpptrace).publish()
    catch2 = p.repo("Catch2", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).publish()
    headers("NamedType")
    # Catch2: for its tests (a test dependency, ``test_depends_on`` later)
    p.repo("tl-expected", ref=BRANCH).build(CsCMake(RELEASE)).depends_on(catch2).publish(Package.HEADERS)
    for name in ("nlohmann_json", "tomlplusplus"):
        headers(name)
    p.repo("CLI11", ref=BRANCH).build(CsCMake(RELEASE)).depends_on(catch2).publish(Package.HEADERS)  # its tests
    for name in ("concurrentqueue", "unordered_dense", "nanobench"):
        headers(name)
    p.repo("spdlog", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).depends_on(fmt).publish()
    p.repo("tracy", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).publish()
    for name in ("nanobind", "stb", "bitsery"):
        headers(name)
    return p.recipe()
