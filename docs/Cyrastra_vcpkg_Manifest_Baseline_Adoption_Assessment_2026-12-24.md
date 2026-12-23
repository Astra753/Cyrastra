# Cyrastra — vcpkg Manifest / Baseline Adoption Assessment — 2026-12-24

**Status:** Non-normative dependency-management assessment. No dependency versions or policy are approved by this document.
**Branch:** `develop`
**Audited baseline:** `bcb3c9ce846266e35dce5e4bfefeba52cf960eaa`

## 1. Scope

Evaluate the current Stage 0 dependency installation and determine whether vcpkg manifest mode with a pinned registry baseline is a better reproducibility boundary than the current classic-mode install command.

Current workflow:
- vcpkg is supplied by the hosted Windows runner;
- CI runs `vcpkg install zlib:x64-windows zstd:x64-windows` without repository manifest or baseline;
- CMake uses the runner's `vcpkg.cmake` toolchain;
- CMake explicitly resolves `ZLIB` and `zstd` because the official LLVM 23.1.7 exported CMake targets refer to them;
- LLVM 23.1.7 itself is acquired separately from its official release archive and verified by SHA-256 and GitHub attestation.

## 2. External behavior confirmed from vcpkg documentation

1. Manifest mode declares project dependencies in a top-level `vcpkg.json`, installs them into a project-specific `vcpkg_installed` tree, and is required for versioning and custom registries. Microsoft recommends it for most projects.
2. `builtin-baseline` identifies the built-in registry commit used for version resolution. Baselines establish the registry's version floor; they are not equivalent to a pin of the vcpkg executable or the compiler/SDK.
3. `version>=` expresses a minimum version constraint. `overrides` forces a particular package version when the dependency is in the resolved graph. These mechanisms should be used intentionally, not as arbitrary duplicated pins.
4. The vcpkg CMake toolchain integrates manifest installation with CMake configuration. A manifest can therefore put dependency installation into the existing configure step and the install tree under the build directory.

Official references:
- [Manifest mode](https://learn.microsoft.com/vcpkg/users/manifests)
- [Versioning and baselines](https://learn.microsoft.com/vcpkg/users/versioning)
- [vcpkg CMake integration](https://learn.microsoft.com/vcpkg/consume/manifest-mode)
- [vcpkg.json reference](https://learn.microsoft.com/vcpkg/reference/vcpkg-json)

## 3. Option comparison

| Criterion | Current classic mode | Manifest + pinned baseline |
|---|---|---|
| Dependency declaration | In workflow command line | Repository-owned manifest |
| Versioning support | No manifest version resolution | Built-in registry versioning |
| Install isolation | Shared vcpkg instance tree | Per-project manifest install tree |
| CMake integration | Manual install before configure | CMake toolchain can install during configure |
| Reviewability | Package list buried in workflow | Dependency graph visible in repository |
| Baseline control | Runner registry state | Explicit registry commit in manifest/config |
| Tool executable identity | Runner-provided vcpkg | Still must be pinned independently |
| Reproducibility | Low; registry/tool can drift | Better; still requires pinned tool, triplet, host compiler and SDK |

## 4. Recommended direction (proposal only)

Prefer **manifest mode plus a repository-controlled baseline**, subject to a proof-of-compatibility branch/CI run.

Proposed direct manifest dependency set is only:
- `zlib`
- `zstd`

This mirrors the current explicit package installation. Do not add LLVM to vcpkg: LLVM continues to be downloaded from its separately verified official release archive.

The baseline commit and vcpkg executable/tool version must be controlled as separate identities. Prefer provisioning vcpkg from an exact reviewed repository commit and using a compatible registry baseline; do not assume that the hosted runner's mutable installation is an immutable toolchain. The selected `x64-windows` triplet must be recorded and held constant for this Stage 0 profile.

Use `version>=` only when a real minimum compatibility requirement exists. Use `overrides` only when an exact package version is required to resolve a demonstrated incompatibility or reproducibility requirement. Avoid inventing exact zlib/zstd versions before testing LLVM's exported package requirements.

## 5. CMake and artifact layout implications

Manifest mode should be configured so that the vcpkg install tree resides beneath `.cyrastra/dev-build/` (or another explicitly owned private build directory), not the repository root. This is compatible with the existing artifact rule:
- final Stage 0 executable: `build/cyrastra.exe`;
- CMake build tree and manifest-installed dependencies: `.cyrastra/dev-build/`;
- future Cyrastra project cache: separate owner and namespace under `.cyrastra/`, not the CMake tree.

The existing manual `vcpkg install zlib zstd` step should only be removed after the manifest-based configure run proves that both imported targets are available to the LLVM link-smoke target.

## 6. Required proof before adoption

A dedicated CI experiment must demonstrate:
1. the chosen vcpkg tool version and baseline commit are both recorded and compatible;
2. manifest resolution selects zlib/zstd versions deterministically for `x64-windows`;
3. CMake configure installs into the intended private directory;
4. `find_package(ZLIB REQUIRED)` and `find_package(zstd CONFIG REQUIRED)` still resolve the expected targets;
5. LLVM 23.1.7 C++ link smoke builds and runs;
6. all unit tests and CLI smoke tests pass;
7. a second clean runner/configure produces the same resolved package versions and triplet;
8. the installed package inventory and relevant ABI/compiler metadata are captured in logs.

Do not infer byte-identical package binaries from matching version strings: package ABI also depends on triplet, compiler/toolset, features and build options.

## 7. Remaining limits

Manifest mode alone does not make the entire Stage 0 build reproducible. The hosted runner image, vcpkg executable, MSVC toolset, Windows SDK, CMake version, LLVM archive, environment and target triplet remain separate inputs. Pinning the registry baseline does not pin these other components.

A baseline also should not be described as a complete lockfile for the entire compiler environment. Keep the resolved package inventory and build-tool identities as separate evidence.

## 8. Decision

**Recommendation:** run a non-production manifest-mode CI experiment on `develop`; retain the current classic-mode path until the experiment passes and the owner accepts the dependency policy.

No `vcpkg.json`, `vcpkg-configuration.json`, baseline, override, package version, tool version or production workflow change is authorized by this assessment.

No compiler source code, language rule, Gate A/B disposition or user-facing build behavior is changed.
