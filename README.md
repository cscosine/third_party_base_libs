# third_party_base_libs

Eigen, fmt, cpptrace, libassert, magic_enum, Catch2, ... built for every platform

Automated cross-platform build system and CI pipeline recipe for **third-party base C/C++ libraries** (Eigen3, fmt, Catch2, and more), powered by [**csorchestrator**](https://github.com/cscosine/csorchestrator).

---

<!-- cs-template:begin (this block is owned by cs-project-template: do not edit; the rest of the file is the project's) -->
## Getting started

Requires Python 3.11 or newer, Git and [uv](https://docs.astral.sh/uv/getting-started/installation/).

```bash
./setup.sh                    # Windows: .\setup.ps1
source .venv/bin/activate     # Windows: .\.venv\Scripts\Activate.ps1
```

`setup.sh` creates `.venv`, installs the project with its development tools and csorchestrator, and installs the
pre-commit hooks. It installs with uv, which is faster than pip and keeps each package once on the disk for all the
projects. Without uv: `./setup.sh --pip` (Windows: `.\setup.ps1 -Pip`).

csorchestrator, with its GUI and TUI: `setup.sh` installs the pinned version (v1.0.0-rc1). Another one:
`./setup.sh --csorchestrator=<tag or branch>`; a local clone, editable: `./setup.sh --csorchestrator=../csorchestrator`
(Windows: `.\setup.ps1 -CsOrchestrator <...>`).

The recipe, `third_party_base_libs_project.py`, says what is built and released. It runs here, and the GitHub workflow is
generated from it (a pre-commit hook does it at every commit):

```bash
csorchestrator --recipe third_party_base_libs_project.py describe         # its steps and profiles
csorchestrator --recipe third_party_base_libs_project.py run              # the variants of this machine (--variant gcc: one compiler)
csorchestrator --recipe third_party_base_libs_project.py gui              # the same from a window (tui: in the terminal)
csorchestrator --recipe third_party_base_libs_project.py generate github  # the workflow, after a change of the recipe
```

In VS Code, "Tasks: Run Task": check out everything, check out and build, build, open the GUI.

Generated files, never edited by hand:

| Path | Made by | |
|---|---|---|
| `.github/workflows/third_party_base_libs.yml` | `generate github` | Edit the recipe, then regenerate |
| `.github/workflows/third_party_base_libs-retry.yml` | the same command | Runs again the jobs GitHub had no runner for |
| `_csw/` *(git-ignored)* | a local run | Sources, builds, installs, releases; `csorchestrator --recipe third_party_base_libs_project.py clean all` deletes it |

Checks and tests:

```bash
pre-commit run --all-files
pytest                        # --run-all: every test, as CI; --run=<marker>: an opt-in group (tests/conftest.py)
```

The shared files (setup, checks, CI, agent rules) come from
[cs-project-template](https://github.com/cscosine/cs-project-template); to bring them to its latest version, on a
branch: `copier update --defaults`.

## Working in VS Code

`./open-code.sh [filter]` (Windows: `.\open-code.ps1 [filter]`) opens VS Code with the venv active. When the project has
C++ sources of its own (a `CMakeLists.txt` and a `csCMakeProjectSetup.json`), it attaches the window to one of their
builds, made by a local run of the recipe (`csorchestrator --recipe third_party_base_libs_project.py run`); before the first build it opens a
Python-only window. Without C++ sources it opens the folder.
The filter is a part of the build folder name or of the compiler (`gcc`, `clang`, `msvc`, `clang-cl`),
needed when there are several builds.

The script writes a **workspace file** for the chosen build, `<build>/third_party_base_libs.code-workspace`, and opens it
(not the folder): it holds the build's settings (build folder, configurations, IntelliSense, debugger). The window title
shows `third_party_base_libs - <build>`. To come back: run the script again, or File > Open Recent and pick that
workspace. Opening the folder itself (`code .`) gives a window without the build: CMake Tools would ask for a kit and
configure a new build of its own. Each build has its own workspace file and window, so gcc and clang can be open side
by side. The builds are found from the csCMake layout of `csCMakeProjectSetup.json`; CMake is the one that made the
build (its path is in the build's `CMakeCache.txt`).

Needs VS Code with its `code` command on the PATH (the Linux packages and the Windows installer add it; otherwise the
script says which file to open by hand) and, on Linux, gdb to debug.

The first time in a window (VS Code remembers it):

1. CMake Tools asks "Select a kit": pick **`[Unspecified]`**, the build keeps its own compiler. CMake Tools then
   configures (Output, CMake).
2. Linux: clangd asks to install itself, or to disable the other IntelliSense: yes. Windows (Visual Studio builds):
   nothing to do, IntelliSense comes from CMake Tools.

Every day:

- The configuration (those of the build) and Build (F7): the status bar.
- Tests: the Testing view (Catch2: one entry per test case), run or debug one.
- The launch target (status bar): Run and Debug, "Debug the launch target" (F5, it builds first); with Catch2 also
  "Debug the launch target (Catch2 test spec)" (a test name or a `[tag]`).
- Install (for the next libraries, the deployments): command palette, "CMake: Install".
<!-- cs-template:end -->

## Overview

Building cross-platform third-party C/C++ libraries from source across multiple platforms (Linux, Windows and macOS) and architectures (`x64` and `arm64`) can be complex and error-prone. **third_party_base_libs** defines a declarative build and packaging recipe in Python using the `csorchestrator` framework.

With this setup:
- The libraries, how each is built and what depends on what are described in Python, with csorchestrator 1.0's
  project API.
- The cross-platform CI workflow ([`.github/workflows/third_party_base_libs.yml`](.github/workflows/third_party_base_libs.yml))
  is generated from it.
- This branch (`feature/csorchestrator-1.0`) checks out, builds and makes the release (archives, manifest), on GitHub
  an artifact of the workflow's run. The version is the one of `pyproject.toml`, the final one (`0.2.0`): the tag
  `v0.2.0-rc1` builds and publishes a pre-release, `v0.2.0` on the same commit publishes the files of the last candidate
  as the final release, nothing built again.

---

## Architecture & Build Pipeline

The core build recipe is defined in [`third_party_base_libs_project.py`](third_party_base_libs_project.py) and executes across the matrix generated by `csorchestrator`.

### Version

The project version is the one of [`pyproject.toml`](pyproject.toml).

### What a run does

The recipe, [`third_party_base_libs_project.py`](third_party_base_libs_project.py), declares each library once:

```python
fmt = p.repo("fmt", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).publish()
p.repo("spdlog", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).depends_on(fmt).publish()
```

1. **Checkouts**: csCMake (the tag of the recipe) into `<workspace>/src/csCMake`, where the libraries' presets find it
   (csCMake's `src` layout), and every library into `<workspace>/src/<name>` (the last commit of its ref).
2. **Builds**, in every variant of the matrix, each library after the ones it depends on: configure (once for a
   multi-config generator), then build, install and test each configuration (`RELEASE`, or `DEBUG` and `RELEASE`),
   phase by phase, into `<workspace>/build/<variant>/<name>` and `<workspace>/install/<variant>/<name>`.
3. **Release**: in every variant, a package of each library (a header-only one once per system) and the variant's
   record, into `<workspace>/release/<variant>`; then all merged into `<workspace>/release/<project>-<version>`, the
   manifest and the archives.

The workspace is `_csw/`, locally and on GitHub. One job of the workflow per variant (a matrix), then the `release` job,
which merges their packages.

### Included Libraries

Each library is built from `cscosine/<repo>`, at the ref of [`third_party_base_libs_project.py`](third_party_base_libs_project.py)
(on this branch: `feature/csorchestrator-1.0` of each, the csCMake presets on the `src` layout; a tag once a release
of this project built it). Most are forks: `main` is an upstream release (stb: upstream
`master`, it has no releases) plus our commits, one per reason (the csCMake presets, tests offline or off, compiler
fixes), listed in the fork's `cscosine/README.md`; tags `v<upstream>-cs.<n>`; syncing with a new upstream release: the
`cs-fork-sync` skill. fmt-eigen and NamedType are copies of our own (upstream inactive) and stb a package of
ours around upstream headers: they carry versions of our own. Our fixes stay ours (no pull requests upstream). The
version below is the one of the installed CMake package.

| Repository | Version | Upstream | Licence | Kind | BuildConfig |
|---|---|---|---|---|---|
| eigen3 | 5.0.1 | [libeigen/eigen](https://gitlab.com/libeigen/eigen) | MPL-2.0 | header-only | `RELEASE` |
| fmt | 12.2.1 | [fmtlib/fmt](https://github.com/fmtlib/fmt) | MIT | compiled | `DEBUG_RELEASE` |
| fmt-eigen | 1.0.1 | (no releases; author Yunfan REN) | MIT | header-only | `RELEASE` |
| zstd | 1.6.0 | [facebook/zstd](https://github.com/facebook/zstd) | BSD-3-Clause | compiled (static) | `DEBUG_RELEASE` |
| cpptrace | 1.0.4 | [jeremy-rifkin/cpptrace](https://github.com/jeremy-rifkin/cpptrace) | MIT | compiled | `DEBUG_RELEASE` |
| libassert | 2.2.1 | [jeremy-rifkin/libassert](https://github.com/jeremy-rifkin/libassert) | MIT | compiled | `DEBUG_RELEASE` |
| magic_enum | 0.10.0 | [Neargye/magic_enum](https://github.com/Neargye/magic_enum) | MIT | header-only | `DEBUG_RELEASE` |
| Catch2 | 3.16.1 | [catchorg/Catch2](https://github.com/catchorg/Catch2) | BSL-1.0 | compiled | `DEBUG_RELEASE` |
| NamedType | 1.1.0 | [joboccara/NamedType](https://github.com/joboccara/NamedType) | MIT | header-only | `RELEASE` |
| tl-expected | 1.3.1 | [TartanLlama/expected](https://github.com/TartanLlama/expected) | CC0-1.0 | header-only | `RELEASE` |
| nlohmann_json | 3.12.0 | [nlohmann/json](https://github.com/nlohmann/json) | MIT | header-only | `RELEASE` |
| tomlplusplus | 3.5.1 | [marzer/tomlplusplus](https://github.com/marzer/tomlplusplus) | MIT | header-only | `RELEASE` |
| CLI11 | 2.7.2 | [CLIUtils/CLI11](https://github.com/CLIUtils/CLI11) | BSD-3-Clause | header-only | `RELEASE` |
| concurrentqueue | 1.0.5 | [cameron314/concurrentqueue](https://github.com/cameron314/concurrentqueue) | BSD-2-Clause / BSL-1.0 | header-only | `RELEASE` |
| unordered_dense | 5.3.3 | [martinus/unordered_dense](https://github.com/martinus/unordered_dense) | MIT | header-only | `RELEASE` |
| nanobench | 4.6.0 | [martinus/nanobench](https://github.com/martinus/nanobench) | MIT | header-only | `RELEASE` |
| spdlog | 1.17.0 | [gabime/spdlog](https://github.com/gabime/spdlog) | MIT | compiled | `DEBUG_RELEASE` |
| tracy | 0.15.0 | [wolfpld/tracy](https://github.com/wolfpld/tracy) | BSD-3-Clause | compiled (client) | `DEBUG_RELEASE` |
| nanobind | 3.1.0 | [wjakob/nanobind](https://github.com/wjakob/nanobind) | BSD-3-Clause | sources + CMake | `RELEASE` |
| stb | 1.0.0 | [nothings/stb](https://github.com/nothings/stb) (version of our own) | MIT / public domain | header-only | `RELEASE` |
| bitsery | 5.2.5 | [fraillt/bitsery](https://github.com/fraillt/bitsery) | MIT | header-only | `RELEASE` |

What we build and what we leave to upstream:

- **Configurations**: Debug and Release only (`DEBUG_RELEASE` for the compiled libraries, `RELEASE` for the header-only
  ones). The other configurations of the csCMake projects (e.g. paranoid, sanitizers) are theirs: they link the
  Release or Debug build of these libraries.
- **Compiled forks**: position independent code (linked into shared libraries) and the Debug postfix `d`, set in each
  fork (its `csCMakeProjectSetup.json` or its own options); macOS 13.3 as deployment target, recorded in the package
  (`share/cscmake/`).
- **Tests**: upstream's tests run where they build offline (with the Catch2 of this project, no downloads), off
  otherwise (nlohmann_json, nanobind); none of ours, except the smoke test of the stb package. Build warnings, header
  self-containment and the code are upstream's.
- **Notes per library**: spdlog on our fmt (`SPDLOG_FMT_EXTERNAL`); tracy: the client library only
  (`Tracy::TracyClient`, profiling on demand), the viewer is the upstream release of the same version (the protocol
  must match); nanobind: the package is its headers, sources and `nanobind-config.cmake`, compiled by the consumer,
  which calls `find_package(Python … Development.Module)` first (its `ext/robin_map` is vendored in the fork:
  csorchestrator does not clone submodules); stb: `stb::stb` with `stb_image.h` and `stb_image_write.h` only, one
  source of the consumer defines the `*_IMPLEMENTATION` macros; bitsery rather than zpp_bits (C++20).

### Library Dependency Graph

The graph below captures the **actual compile / link-time dependencies** between the libraries,
derived from each repository's `CMakeLists.txt` and the installed CMake package configs
(`*Config.cmake` / `*Targets.cmake`) produced by the build.

```mermaid
%%{init: {"flowchart": {"curve": "basis"}} }%%
graph TD
    %% Edge convention: A --> B  ⇒  "A depends on B"
    %% Solid arrow   = compile / link-time dependency
    %% Dotted arrow  = test-only dependency

    classDef consumer fill:#e1f5fe,stroke:#0288d1,stroke-width:2px;
    classDef leaf    fill:#e8f5e9,stroke:#2e7d32,stroke-width:2px;

    subgraph dependents["Dependent libraries"]
        fmt_eigen["fmt-eigen"]
        libassert["libassert"]
        spdlog["spdlog"]
    end

    subgraph link_deps["Link-time dependencies"]
        eigen3["eigen3"]
        fmt["fmt"]
        cpptrace["cpptrace"]
        zstd["zstd"]
    end

    subgraph test_users["Test-only consumers"]
        tl_expected["tl-expected"]
        cli11["CLI11"]
    end

    subgraph foundation["Foundation / standalone"]
        catch2["Catch2"]
        others["magic_enum, NamedType, nlohmann_json, tomlplusplus,<br/>concurrentqueue, unordered_dense, nanobench,<br/>tracy, nanobind, stb, bitsery"]
    end

    fmt_eigen --> eigen3
    fmt_eigen --> fmt
    libassert --> cpptrace
    spdlog --> fmt
    cpptrace --> zstd

    tl_expected -. "tests only" .-> catch2
    cli11 -. "tests only" .-> catch2

    %% invisible links force each group onto its own row (strict vertical layout)
    dependents ~~~ link_deps ~~~ test_users ~~~ foundation

    class fmt_eigen,libassert,spdlog consumer;
    class eigen3,fmt,cpptrace,zstd,catch2,others,tl_expected,cli11 leaf;
```

**Edge legend:**

| Edge | Kind | Evidence |
|---|---|---|
| `fmt-eigen` → `eigen3` | link | [`_csw/src/fmt-eigen/fmt-eigen/CMakeLists.txt`](_csw/src/fmt-eigen/fmt-eigen/CMakeLists.txt): `cs_find_package(... Eigen3 REQUIRED CONFIG)`, links `Eigen3::Eigen` |
| `fmt-eigen` → `fmt` | link | same file: `cs_find_package(... fmt REQUIRED CONFIG)`, links `fmt::fmt`; re-declared via `find_dependency(fmt)` in `fmt-eigenConfig.cmake` |
| `libassert` → `cpptrace` | link | [`_csw/src/libassert/CMakeLists.txt`](_csw/src/libassert/CMakeLists.txt): `target_link_libraries(... PUBLIC cpptrace::cpptrace)`, the cpptrace package of this recipe (`LIBASSERT_USE_EXTERNAL_CPPTRACE` `ON` in the fork: libassert installs itself only, not a copy of cpptrace); exported as `find_dependency(cpptrace REQUIRED)` in `libassert-config.cmake` |
| `spdlog` → `fmt` | link | the spdlog fork: `SPDLOG_FMT_EXTERNAL` `ON`, links `fmt::fmt`; `find_dependency(fmt)` in `spdlogConfig.cmake` |
| `cpptrace` → `zstd` | link | the cpptrace fork: `CPPTRACE_USE_EXTERNAL_ZSTD` `ON`, cpptrace and the libdwarf it builds use the zstd package of this recipe; its package config finds `zstd` |
| `CLI11` → `Catch2` | **tests only** | the CLI11 tests on the Catch2 package (offline) |
| `tl-expected` → `Catch2` | **tests only** | [`_csw/src/tl-expected/CMakeLists.txt`](_csw/src/tl-expected/CMakeLists.txt): `find_package(Catch2 3 REQUIRED CONFIG)` |

**Notes:**

- **Leaf / foundation libraries** (every library outside the "Dependent libraries" group, `cpptrace` apart: it links `zstd`) have no dependencies on any of the other libraries in this recipe.
- **`csCMake` is intentionally not in the graph**: it is build *tooling* used by the `csCMake`-based repos (`fmt-eigen`) at **configure time** via their `cs_*` macros — it is checked out in `<workspace>/src/csCMake`, not built, and it is **not** a runtime / install-time dependency of any installed library.
- **`magic_enum` is not an actual dependency of `libassert` in this build.** It is only an *optional, compile-time enhancement* (better enum printing in assertion diagnostics) guarded by `LIBASSERT_USE_MAGIC_ENUM` in `src/libassert/include/libassert/stringification.hpp` (in the workspace). That macro is only enabled when libassert's tests are built, which is **off** here — the installed `libassert-config.cmake` wraps it in `if(OFF)` and `libassert-targets.cmake` links only `cpptrace::cpptrace`. `cpptrace` itself has **no** reference to `magic_enum` anywhere in its source tree or installed config.
- `cpptrace` builds `libdwarf` (pinned, `FetchContent` at configure: the network is needed at configure) on the `zstd` package of this recipe and installs it, static, in its package; libdwarf links the **zlib of the system**: the consumers of cpptrace / libassert need `zlib1g-dev` on Linux (macOS: the system zlib; Windows: no libdwarf, `dbghelp`). The other system libraries of the packages: `dl` (Linux). No Homebrew, no absolute paths.
- Test-only copies inside upstream sources, not shipped: fmt `test/gtest`, magic_enum `test/3rdparty/doctest`.
- Compiled libraries (static): `fmt`, `zstd`, `cpptrace`, `libassert`, `Catch2`, `spdlog`, `tracy`. The others are header-only (nanobind: sources compiled by the consumer).

---

## Supported Build Matrix

csorchestrator's default variants (`cscmake.default_variants()`), each a GitHub-hosted runner:

| OS | Version | Architecture | Compiler | Generator |
|---|---|---|---|---|
| **Linux** | Ubuntu 22.04 | `x64` | GCC (default) | Ninja Multi-Config |
| **Linux** | Ubuntu 22.04 | `x64` | Clang (default) | Ninja Multi-Config |
| **Linux** | Ubuntu 22.04 | `arm64` | GCC (default) | Ninja |
| **Linux** | Ubuntu 22.04 | `arm64` | Clang (default) | Ninja |
| **Linux** | Ubuntu 24.04 | `x64` | GCC (default) | Ninja Multi-Config |
| **Linux** | Ubuntu 24.04 | `x64` | Clang (default) | Ninja Multi-Config |
| **Linux** | Ubuntu 24.04 | `arm64` | GCC (default) | Ninja |
| **Linux** | Ubuntu 24.04 | `arm64` | Clang (default) | Ninja |
| **Linux** | Ubuntu 26.04 | `x64` | GCC (default) | Ninja Multi-Config |
| **Linux** | Ubuntu 26.04 | `x64` | Clang (default) | Ninja Multi-Config |
| **Linux** | Ubuntu 26.04 | `arm64` | GCC (default) | Ninja |
| **Linux** | Ubuntu 26.04 | `arm64` | Clang (default) | Ninja |
| **macOS** | macOS 15 | `arm64` | Apple Clang | Ninja Multi-Config |
| **macOS** | macOS 15 | `arm64` | Apple Clang | Xcode |
| **macOS** | macOS 26 | `arm64` | Apple Clang | Ninja Multi-Config |
| **macOS** | macOS 26 | `arm64` | Apple Clang | Xcode |
| **Windows** | Windows 10 | `x64` | MSVC 2022 (v17) | Visual Studio 17 2022 |
| **Windows** | Windows 10 | `x64` | MSVC 2026 (v18) | Visual Studio 18 2026 |
| **Windows** | Windows 10 | `x64` | MSVC-Clang (v17) | Visual Studio 17 2022 |
| **Windows** | Windows 10 | `x64` | MSVC-Clang (v18) | Visual Studio 18 2026 |

macOS: the binaries run on macOS 13.3 and newer (`CMAKE_OSX_DEPLOYMENT_TARGET` of the csCMake presets); the runners
of Ubuntu 26.04 (`ubuntu-26.04`, `ubuntu-26.04-arm`) are newer than the actionlint release of pre-commit:
[`.github/actionlint.yaml`](.github/actionlint.yaml).

---

## Repository Structure

```
third_party_base_libs/
├── third_party_base_libs_project.py   # The recipe (csorchestrator 1.0 project API): libraries, builds, variants
├── .github/workflows/
│   └── third_party_base_libs.yml      # [Generated] its GitHub workflow (a pre-commit hook keeps it current)
├── .claude/skills/
│   └── third_party_base_libs-orchestrator-recipe/ # Agent skill: changing the recipe, regenerating the workflow
├── pyproject.toml                     # Project packaging, Ruff, MyPy, and Pytest configuration
├── setup.sh / setup.ps1               # Environment bootstrap (Linux / Windows): the venv with csorchestrator
├── open-code.sh / open-code.ps1       # Helper scripts to launch VS Code inside the virtualenv
├── .pre-commit-config.yaml            # Pre-commit checks (Ruff, MyPy, Actionlint, the workflow regenerated)
└── tests/
    └── third_party_base_libs/         # Placeholder tests (extend later)
```

## Agent Skills

This repository includes a project-specific agent skill under [`.claude/skills/`](.claude/skills/), where Claude Code finds it:

* [**`third_party_base_libs-orchestrator-recipe`**](.claude/skills/third_party_base_libs-orchestrator-recipe/SKILL.md): Guides AI coding assistants in auditing recipe consistency (checking that extra files exist, verifying version and repository-list alignment), re-generating the GitHub Actions workflow (`csorchestrator --recipe third_party_base_libs_project.py generate github`), and running pre-commit quality checks.

### How to Use the Skill

* **Automatic Activation (Natural Language)**: Claude Code loads the skills of `.claude/skills/` and follows this one when given relevant prompts, such as:
  * *"Audit the third_party_base_libs recipe consistency"*
  * *"Add a new library to the recipe and re-generate the workflow"*
  * *"Add a new build variant to the matrix"*
* **Explicit Invocation**: Prompt the assistant directly:
  * *"Use the `third_party_base_libs-orchestrator-recipe` skill to audit the build recipe"*
* **Human Developer Runbook (Standard Operating Procedure / SOP)**: For manual work without an AI assistant, [`.claude/skills/third_party_base_libs-orchestrator-recipe/SKILL.md`](.claude/skills/third_party_base_libs-orchestrator-recipe/SKILL.md) serves as a concise checklist for the recipe and the workflow re-generation commands.

---

## License

This project is licensed under the [MIT License](LICENSE).
