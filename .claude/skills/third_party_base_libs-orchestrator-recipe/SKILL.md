---
name: third_party_base_libs-orchestrator-recipe
description: >-
  Changes and checks the third_party_base_libs recipe (csorchestrator 1.0, its project
  API): adding or updating a library, its ref, configurations, package kind or
  dependencies, the build matrix; re-generating the GitHub Actions workflow; running
  the checks. Use when inspecting or updating the base-libraries build.
---

# third_party_base_libs recipe

## Overview

[`third_party_base_libs_project.py`](../../../third_party_base_libs_project.py) is the recipe: csorchestrator 1.0's
project API (`csorchestrator.api.project`). Each library is one line:

```python
fmt = p.repo("fmt", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).publish()
p.repo("spdlog", ref=BRANCH).build(CsCMake(DEBUG, RELEASE)).depends_on(fmt).publish()
headers("NamedType")  # header-only: built in release, published as its headers
```

csCMake is a repository as the others, checked out in `<workspace>/src/csCMake`, not built. The variants are
csorchestrator's default ones (`cscmake.default_variants()`). Every published library is in the release (its archive,
the manifest), made in the workspace's `release/`; on GitHub an artifact of the workflow's run. The profiles are the
standard ones (`checkout`, `checkout-build`, `build`, `release`), `all` runs everything.

## Dependencies

- Python 3.11 or newer, `./setup.sh` (csorchestrator of the version of `.copier-answers.yml`), `.venv` active.

## Commands

```bash
csorchestrator --recipe third_party_base_libs_project.py describe              # what each step does
csorchestrator --recipe third_party_base_libs_project.py generate github       # the workflow, after a change
pre-commit run --all-files                                                       # also checks the workflow is current
```

## Changing the recipe

1. A library: its line in `create_recipe()`, with its configurations (`CsCMake(RELEASE)` for a header-only one,
   `CsCMake(DEBUG, RELEASE)` for a compiled one), its package (`publish()`, `publish(Package.HEADERS)`) and what it
   `depends_on` (the libraries of this recipe its CMake package finds; `use=Use.TEST`: for its tests only). A mistake (a dependency not built, a cycle) is
   an error before the run.
2. Regenerate the workflow (`generate github`); review `git diff .github/workflows/third_party_base_libs.yml`.
3. Update [`README.md`](../../../README.md): the included-libraries table, the dependency graph, the build matrix.
4. `pre-commit run --all-files`.

## Local runs

`csorchestrator --recipe third_party_base_libs_project.py run` (`-p <profile>`; `describe` first) runs the variants of
this host only; the others are the workflow's.

## Common mistakes

1. Changing the recipe without regenerating the workflow (the pre-commit hook fails).
2. A library whose CMake package finds another one without `depends_on`: built before it, its configure fails.
