#!/usr/bin/env python3
"""third_party_base_libs on csorchestrator 1.0 (branch ``feature/csorchestrator-1.0``): the third-party base libraries
built for every platform: checked out, built and released (in the workspace's ``release/``; on GitHub an
artifact of the workflow's run, and a GitHub release when a tag of the version is pushed).

    csorchestrator --recipe third_party_base_libs_project.py describe
    csorchestrator --recipe third_party_base_libs_project.py generate github
"""

import tomllib
from pathlib import Path

from csorchestrator.api.project import Project, standard_profiles
from csorchestrator.api.recipe import Recipe
from csorchestrator.backends.github_workflow import FromGit
from csorchestrator.domain.package import Package, Use
from csorchestrator.toolbox import cscmake
from csorchestrator.toolbox.cscmake import DEBUG, RELEASE, CsCMake

GIT = "https://github.com/cscosine"
VERSION = tomllib.loads((Path(__file__).parent / "pyproject.toml").read_text(encoding="utf-8"))["project"]["version"]
"""The version of the release, the final one: the project's (``pyproject.toml``)."""
CSCMAKE_REF = "v1.4.0-rc3"
"""The first csCMake with csCMake in ``<workspace>/src/csCMake`` (its ``src`` layout)."""
BRANCH = "feature/csorchestrator-1.0"
"""The libraries on csCMake's ``src`` layout: a branch of each until the move to 1.0 is released, then their tags."""


def create_recipe() -> Recipe:
    p = Project("third_party_base_libs", variants=cscmake.default_variants(), git=GIT, depth=1, version=VERSION)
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
    p.repo("tl-expected", ref=BRANCH).build(CsCMake(RELEASE)).depends_on(catch2, use=Use.TEST).publish(Package.HEADERS)
    for name in ("nlohmann_json", "tomlplusplus"):
        headers(name)
    p.repo("CLI11", ref=BRANCH).build(CsCMake(RELEASE)).depends_on(catch2, use=Use.TEST).publish(Package.HEADERS)
    for name in ("concurrentqueue", "unordered_dense", "nanobench"):
        headers(name)
    p.repo("spdlog", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).depends_on(fmt).publish()
    p.repo("tracy", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).publish()
    for name in ("nanobind", "stb", "bitsery"):
        headers(name)
    return p.recipe(profiles=standard_profiles(), csorchestrator=FromGit("next"))
