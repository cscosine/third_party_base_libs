#!/usr/bin/env python3
"""The recipe of third_party_base_libs: the third-party base libraries
built for every platform: checked out, built and released (in the workspace's ``release/``; on GitHub an
artifact of the workflow's run, and a GitHub release when a tag of the version is pushed).

    csorchestrator describe
    csorchestrator generate github
"""

import tomllib
from pathlib import Path

from csorchestrator.api import (
    DEBUG,
    RELEASE,
    CsCMake,
    Host,
    Package,
    Project,
    Recipe,
    Repo,
    Triggers,
    Use,
    cscmake,
    smoke,
)

GIT = "https://github.com/cscosine"
VERSION = tomllib.loads((Path(__file__).parent / "pyproject.toml").read_text(encoding="utf-8"))["project"]["version"]
"""The version of the release, the final one: the project's (``pyproject.toml``)."""
CSCMAKE_REF = "v1.0.0"
"""The first csCMake whose deployments say what to install: the samples need it."""
BRANCH = "main"
"""Of every library: a release's manifest has the commits it was built from."""


def create_recipe() -> Recipe:
    p = Project("third_party_base_libs", variants=cscmake.default_variants(), git=GIT, depth=1, version=VERSION)
    cs_cmake = p.repo("csCMake", ref=CSCMAKE_REF)

    def headers(name: str) -> Repo:
        """A header-only library: built in release, published as its headers."""
        return p.repo(name, ref=BRANCH).build(CsCMake(RELEASE)).publish(Package.HEADERS)

    eigen3 = p.repo("eigen3", ref=BRANCH).build(CsCMake(RELEASE)).publish(Package.HEADERS)
    fmt = p.repo("fmt", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).publish()
    fmt_eigen = p.repo("fmt-eigen", ref=BRANCH).build(CsCMake(RELEASE)).depends_on(eigen3, fmt).publish(Package.HEADERS)
    zstd = p.repo("zstd", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).publish()
    cpptrace = p.repo("cpptrace", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).depends_on(zstd).publish()
    # its libdwarf reads compressed debug information only when zlib is there at its build, then its consumers need it
    # too (macOS has it; no libdwarf on Windows)
    cpptrace.system(apt=["zlib1g-dev"])
    magic_enum = p.repo("magic_enum", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).publish(Package.HEADERS)
    libassert = p.repo("libassert", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).depends_on(cpptrace).publish()
    catch2 = p.repo("Catch2", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).publish()
    named_type = headers("NamedType")
    tl_expected = (
        p.repo("tl-expected", ref=BRANCH)
        .build(CsCMake(RELEASE))
        .depends_on(catch2, use=Use.TEST)
        .publish(Package.HEADERS)
    )
    formats = [headers(name) for name in ("nlohmann_json", "tomlplusplus")]
    cli11 = (
        p.repo("CLI11", ref=BRANCH).build(CsCMake(RELEASE)).depends_on(catch2, use=Use.TEST).publish(Package.HEADERS)
    )
    tools = [headers(name) for name in ("concurrentqueue", "unordered_dense", "nanobench")]
    spdlog = p.repo("spdlog", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).depends_on(fmt).publish()
    tracy = p.repo("tracy", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).publish()
    nanobind = headers("nanobind")
    data = [headers(name) for name in ("stb", "bitsery")]

    # one program with a source for each library, samples/<library>.cpp: built alone on a clean machine against the
    # packages just made, and started on another one. Without nanobind, below
    compiled = [fmt, zstd, cpptrace, libassert, catch2, spdlog, tracy]
    headers_only = [eigen3, fmt_eigen, magic_enum, named_type, tl_expected, cli11, *formats, *tools, *data]
    samples = p.consumer("samples", folder=p.folder("samples"), checkouts=[cs_cmake])
    samples.build(CsCMake(RELEASE)).depends_on(*compiled, *headers_only)
    samples.deployment("samples").smoke("bin/samples", assessor=smoke.output_has("every sample passed"))
    # apart: python3-dev brings zlib1g-dev too, and would hide a library that needs it without saying so
    python = p.consumer("samples_python", folder=p.folder("samples_python"), checkouts=[cs_cmake])
    python.build(CsCMake(RELEASE)).depends_on(nanobind).system(apt=["python3-dev"])
    python.deployment("samples_python").smoke(
        "bin/samples_python", assessor=smoke.output_has("nanobind: passed"), on={Host.WINDOWS: None, Host.MACOS: None}
    )
    # Monday 01:15 CET: the first of the build train
    return p.recipe(triggers=Triggers(branches=("main",), schedule="15 0 * * 1"))
