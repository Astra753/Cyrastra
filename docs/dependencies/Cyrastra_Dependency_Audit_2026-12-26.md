# Cyrastra Dependency and Toolchain Audit

**Audit date:** 2026-12-26  
**Branch:** `develop`  
**Audited baseline:** `ed0b1ab6bbbe30e7fa4b5c99af54117ac8bbdae0`  
**Scope:** CMake dependency declarations, CI workflows, vcpkg experiment, Windows toolchain scripts, C++ include graph, unit-test dependencies and artifact boundaries.

## 1. Executive result

The current Stage 0 dependency surface is small and mostly explicit. LLVM and GoogleTest have archive hashes; LLVM provenance is also checked with GitHub attestations. The principal reproducibility gap is the runner-provided vcpkg installation and its unpinned registry/tool identity for zlib and zstd. The manifest-mode experiment is useful but does not yet prove cross-runner reproducibility.

One source-level include-hygiene defect was found: `src/source/source_file.cpp` uses `std::distance` but does not directly include `<iterator>`. This audit corrects that include.

No new external dependency is introduced by this audit. No vcpkg manifest or baseline is adopted: the existing assessment explicitly leaves that decision open pending proof and owner acceptance.

## 2. CMakeLists.txt — line-by-line dependency review

| Lines | Current behavior | Assessment |
|---|---|---|
| 1–5 | CMake 3.25 minimum, C++ project, CTest inclusion | Clear; exact CMake executable version is supplied by the runner, not pinned in-repo |
| 7–8 | Unit tests default ON; LLVM link smoke default OFF | Good separation of test and optional LLVM integration |
| 10–12 | C++20 required, extensions disabled | Explicit and appropriate for current bootstrap |
| 14–20 | Compiler warning helper: MSVC /W4 and strict conformance; GCC/Clang warning set | Good baseline; warnings are not errors |
| 22–35 | `cyrastra_support` static library built from support/source/diagnostics/session/name files; public build include path; C++20 | No third-party link dependency; internal library boundary is small |
| 37–40 | Skeleton executable links only `cyrastra_support` | LLVM is not linked into the production driver |
| 42–59 | CLI CTest checks and test-option gates | Unit/CLI checks are registered only when both project tests and CTest are enabled |
| 61–69 | Main executable emitted to `build/` for all configurations | Preserves the single visible executable UX |
| 71–84 | GoogleTest FetchContent, shared CRT setting, GTest install and GMock disabled, exact v1.15.2 URL and SHA-256 | Version/hash pinned; fetched only for enabled unit tests |
| 85–105 | Ten unit-test translation units linked to `GTest::gtest_main`; discovered by CTest | Test-only dependency; no GMock or extra framework |
| 107–146 | Optional LLVM C++ link smoke; ZLIB and zstd config packages; compatibility imported target; exact LLVM 23.1.7; link smoke links LLVMCore/LLVMSupport | Correctly isolated from compiler support and driver; alias should remain documented because it bridges exported target naming |
| 148 | End of project configuration | No install/package export yet, which is consistent with the current skeleton stage |

### Dependency edges

```text
cyrastra_support
  └── C++20 standard library only

cyrastra (skeleton driver)
  └── cyrastra_support

cyrastra_unit_tests
  ├── cyrastra_support
  └── GoogleTest 1.15.2 (test-only)

cyrastra_llvm_link_smoke (optional)
  ├── LLVM 23.1.7: LLVMCore + LLVMSupport
  ├── zlib (LLVM exported dependency)
  └── zstd (LLVM exported dependency; target-name compatibility shim)
```

No direct source dependency on Boost, fmt, spdlog, ICU, OpenSSL, Python, Node, or another external C++ framework was found in the Stage 0 build graph. Do not add such libraries without a concrete requirement and a dependency/ABI/security review.

## 3. External dependency inventory

| Dependency | Version / identity | Used by | Pin quality |
|---|---|---|---|
| C++ standard library | C++20 | All compiled C++ targets | Language mode pinned; compiler implementation/version is runner-observed |
| CMake | Minimum 3.25 | Configure/build | Minimum pinned; exact binary version not pinned |
| LLVM | 23.1.7 official Windows x64 MSVC archive | Optional C++ smoke; COFF fixture tooling | Strong: exact version, SHA-256 `525654af41500b4ead89a02f1657d23fc1351ffb3950a936155fd19bf77c5322`, GitHub attestation verification |
| GoogleTest | 1.15.2 release archive | Unit tests only | Strong archive URL + SHA-256 `7b42b4d6ed48810c5362c265a17faebe90dc2373c885e5216439d37927f02926` |
| zlib | Runner vcpkg package, `x64-windows` triplet | LLVM CMake imported dependency | Weak: no repository manifest/baseline or exact version |
| zstd | Runner vcpkg package, `x64-windows` triplet | LLVM CMake imported dependency | Weak: no repository manifest/baseline or exact version |
| vcpkg executable/registry | Runner installation and checkout | zlib/zstd provisioning | Weak: tool version and registry baseline are observed, not repository-pinned |
| MSVC / Visual Studio | Runner installation; workflow asks for `Visual Studio 18 2026` | Host compiler and Windows x64 build | Observed by script, not pinned |
| Windows SDK | Installed runner SDK | Target headers/libs and linker | Observed, not exact pinned deployment/servicing baseline |
| GitHub Actions checkout | `actions/checkout@v4` | All workflows | Tag reference, not immutable full commit SHA |

## 4. vcpkg and manifest-mode assessment

### Production Stage 0 workflow

The main Stage 0 workflow installs:

```powershell
vcpkg install zlib:x64-windows zstd:x64-windows
```

It uses the runner's `VCPKG_INSTALLATION_ROOT` and toolchain file. There is no root `vcpkg.json` or `vcpkg-configuration.json` at the audited baseline. Therefore:

- the direct package list is visible in CI, not in a repository-owned manifest;
- resolved package versions depend on the runner's vcpkg registry state;
- the vcpkg executable itself is runner-provided;
- `x64-windows` is selected by package install command but should be recorded as a controlled toolchain input;
- package inventory is logged, but logging is not pinning.

### Manifest experiment

The experiment workflow:

1. Reads the current vcpkg checkout HEAD from the runner.
2. Creates a temporary `vcpkg.json` under `.cyrastra/dev-build/manifest-experiment/manifest/`.
3. Sets `builtin-baseline` to that observed runner checkout commit.
4. Declares only zlib and zstd.
5. Performs two separate clean configure/build/test runs on the same hosted runner.
6. Compares selected package versions and architectures from the two installed status files.

This proves repeatability for two builds under one runner/tool/baseline observation. It does **not** prove reproducibility across independent runners, future runner images, or an independently provisioned vcpkg executable. The baseline is not committed to the repository. The experiment is not the production dependency policy.

The 2026-12-24 assessment recommends manifest mode plus a repository-controlled baseline, but explicitly leaves it as a proposal. It requires a compatibility experiment and owner acceptance before production adoption. Do not add a guessed baseline or arbitrary exact zlib/zstd overrides.

### Required closure evidence before adoption

- Pin/provision the vcpkg executable from a reviewed commit.
- Commit a reviewed registry baseline and manifest.
- Fix the triplet and record features/options.
- Demonstrate LLVM 23.1.7 CMake target compatibility.
- Compare package inventories on at least two independent clean runners.
- Capture compiler, MSVC toolset, Windows SDK, CMake, vcpkg, triplet, package versions and relevant build options.
- Preserve the private install directory beneath `.cyrastra/dev-build/`.
- Only then replace the classic-mode production install step.

## 5. LLVM and GoogleTest integrity

### LLVM

Both LLVM workflows download the official LLVM 23.1.7 Windows x64 MSVC archive, verify the expected SHA-256, verify the GitHub attestation bundle, then extract it. This is a strong integrity boundary. LLVM is intentionally acquired separately rather than added to vcpkg.

The LLVM C++ link smoke constructs and verifies a tiny LLVM module. The Windows COFF harness compiles hand-authored LLVM IR fixtures with `llc` and inspects object headers, symbols, relocations and sections. These tests establish toolchain/COFF facts only; they do not compile Cyrastra source or prove Cyrastra ABI lowering.

### GoogleTest

GoogleTest is a test-only FetchContent dependency with a pinned release URL and SHA-256. `gtest_force_shared_crt` avoids a known MSVC CRT mismatch; GMock and installation targets are disabled. The option-matrix script verifies that GoogleTest is not fetched when tests are disabled. Keep this dependency out of production targets.

## 6. Workflow and toolchain findings

| Finding | Evidence | Risk / action |
|---|---|---|
| vcpkg tool and baseline are runner-controlled | Stage 0 workflow installs packages through `VCPKG_INSTALLATION_ROOT` | Reproducibility gap; close through a pinned manifest/toolchain decision |
| Manifest experiment baseline is dynamic | Temporary manifest uses current runner checkout HEAD | Does not establish repository-controlled baseline |
| Two manifest runs share one runner | Both run steps use the same job/runner | Add independent-runner evidence before claiming cross-runner reproducibility |
| MSVC/SDK versions are recorded, not enforced | `record-windows-toolchain.ps1` logs installed versions and explicitly calls them observations | Pin exact tuple only after target compatibility decision |
| CMake configuration recorder is observational | Missing values are printed as unavailable; no pin is enforced | Useful evidence collection, not a reproducibility gate |
| Actions use `actions/checkout@v4` tags | All current workflows | Consider immutable SHA pinning with reviewed Dependabot/update policy |
| Attestation permissions differ | Manifest experiment declares `attestations: read`; Stage 0/COFF workflows declare `contents: read` | Verify whether public attestation reads require the extra permission in the current GitHub Actions environment; do not broaden permissions without confirming |
| Docs check validates local links only | Node script skips HTTP(S), mailto and anchors | It does not validate external URL availability, Markdown anchor existence, or semantic cross-document consistency |
| Workflow path filters are scoped | Stage 0, COFF and docs workflows each have explicit path lists | When adding a dependency manifest or CMake module, ensure the relevant build workflow triggers on those paths |

The CI currently uses `windows-2025` while requesting generator `Visual Studio 18 2026`. The inventory script detects the installed Visual Studio version/toolset; the workflow should fail clearly if the requested generator is unavailable. Confirm this tuple remains valid when the hosted image changes.

## 7. C++ internal include graph and hygiene

The source-level graph is acyclic and reasonably layered:

```text
SourceId -> SourceSpan -> SourceFile -> SourceManager
NameId -> NameTable
AstNodeId -> AstNodeHeader -> AstContext -> Arena
SourceManager + NameTable + AstContext -> FrontendInvocation
FrontendInvocation + SourceManager + DiagnosticEngine -> CompilationSession
version -> driver
```

The main support library has no LLVM link dependency. The AST generic graph substrate is deliberately separate from language-specific AST schema and semantic verification.

### Finding DEP-CXX-001 — missing direct standard header

`src/source/source_file.cpp` calls `std::distance` while including `<algorithm>` and `<utility>`, but not `<iterator>`, which declares `std::distance`. Relying on a transitive include is non-portable. This audit adds the direct `#include <iterator>`.

### Existing API boundaries to retain

- `SourceSpan` validates well-formedness, but source membership/range validation belongs to a source-aware owner.
- `FrontendInvocation::create_node_header` performs source membership/range validation.
- `CompilationSession::report_diagnostic(..., span)` performs source membership/range validation.
- Low-level `AstContext::create_header` and `DiagnosticEngine::report(..., span)` do not independently validate source membership/range; this is a documented boundary gap, not an external dependency issue.
- `AstContext` documents single-thread confinement. The other mutable Stage 0 managers/session types should receive equally explicit concurrency documentation before concurrent frontend work.
- `Arena` uses the C++ standard `std::pmr` facility; it is not a third-party allocator and must not be repurposed as the Cyrastra runtime allocator or storage for Drop-requiring values.

## 8. Artifact and workspace hygiene

The current output policy matches the project requirement:

- `build/cyrastra.exe`: the visible compiler executable.
- `.cyrastra/dev-build/`: CMake metadata, object files, fetched dependencies and test executables.
- `.cyrastra/test-options/`: temporary CMake option matrix.
- `$RUNNER_TEMP`: extracted LLVM and COFF test objects.
- `.gitignore` excludes build, internal state, target/dist, IDE and temporary files.

Do not move generated dependencies into the repository root or vendor LLVM. Future compiler caches must have their own namespace and identity/invalidation contract rather than being conflated with CMake's build tree.

## 9. Prioritized actions

### P0 — fix now

- [x] Add the direct `<iterator>` include for `std::distance`.
- [x] Record the current dependency graph and exact reproducibility gaps.

### P1 — before declaring Stage 0 reproducible

- [ ] Decide and adopt a repository-pinned vcpkg tool + manifest + registry baseline after independent-runner proof and owner acceptance.
- [ ] Pin or explicitly govern GitHub Actions by immutable action SHAs.
- [ ] Decide the exact MSVC/SDK/CMake/runner toolchain identity policy.
- [ ] Verify and align attestation-read permissions across LLVM workflows.
- [ ] Extend docs checks to validate local anchors and optionally external URLs in a separately controlled job.

### P2 — when compiler implementation begins

- [ ] Keep LLVM isolated behind backend/toolchain boundaries.
- [ ] Add dependencies only after a concrete semantic/runtime/tooling need and license/security/performance review.
- [ ] Make target, compiler, SDK, dependency and environment identities explicit in build fingerprints before incremental cache implementation.
- [ ] Add clean-build and cross-runner dependency equivalence checks before release provenance claims.

## 10. Audit limits

This is a repository-state audit of the tracked Stage 0 CMake/build/workflow/dependency surface and all current Stage 0 production headers/sources and unit-test translation units. It is not a runtime benchmark, independent Windows build execution, license/legal audit, external dependency vulnerability scan, or proof that the compiler can compile Cyrastra programs.

The current CI evidence remains authoritative for whether the existing workflows passed. Stage 0 workflow run [51926987602](https://github.com/Astra753/Cyrastra/actions/runs/51926987602) on the source-fix commit completed successfully, including configure, build, CTest and driver smoke. This audit does not claim that a local build was executed in this session.
