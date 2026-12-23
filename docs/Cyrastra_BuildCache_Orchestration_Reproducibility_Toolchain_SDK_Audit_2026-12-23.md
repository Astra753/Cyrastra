# Cyrastra — Build Cache, Orchestration, Reproducibility, Toolchain & SDK Boundary Audit — 2026-12-23

**Status:** Non-normative implementation/evidence and source-availability audit. No build/cache/toolchain specification is approved by this document.
**Branch:** `develop`
**Audited baseline:** `c3ae0b92b4df76af9d086c3ad4b0df6517932698`

## 1. Scope and source limitations

Reviewed:
- canonical `Cyrastra_Document_Registry.md` rows for CYR-DOC-0059, 0064, 0065, 0066 and 0067;
- `Cyrastra_Specification_Recovery_Plan.md` authority mapping and bootstrap dependencies;
- `Cyrastra_Toolchain_Linker_Artifacts_Release_Pipeline_Audit_2026-12-20.md`;
- `Cyrastra_Compiler_Pipeline_Build_Architecture_Audit_2026-12-23.md`;
- `CMakeLists.txt`, Stage 0 workflow, Windows COFF smoke workflow and Windows x86-64 candidate toolchain profile.

**Critical limitation:** the registry classifies all five original v0.1 documents as Source Verification **Unverified**, Design status **Not established**. No standalone specification files for these five documents were found in the inspected `develop` tree. Existing audits and recovery notes preserve high-level scope assignments, not authenticated complete originals. Therefore this is not a clause-level compatibility audit and cannot prove that the five specifications agree or conflict in their missing clauses.

## 2. Available evidence

| Area | Registry / recovery role | Current evidence |
|---|---|---|
| CYR-DOC-0059 — Incremental Compilation & Build Cache | Fingerprinting and invalidation | Roadmap and toolchain audit summaries only; original unverified |
| CYR-DOC-0064 — Build Orchestration & Task Graph | General build task graph/orchestration | Recovery Plan assigns this ownership; original unverified |
| CYR-DOC-0065 — Build Reproducibility & Deterministic Compilation | Fingerprints and reproducibility policy | Recovery Plan and toolchain audit summaries; original unverified |
| CYR-DOC-0066 — Compiler Toolchain Management | Toolchain discovery/versioning and compiler/LLVM management | Recovery Plan and proposed Windows profile; original unverified |
| CYR-DOC-0067 — SDK & Platform Toolchain Integration | SDK/sysroot/platform integration | Recovery Plan and proposed Windows profile; original unverified |

These roles are provisional based on registry titles and surviving cross-document summaries. They are not verified normative clauses.

## 3. Current implementation evidence

### 3.1 Stage 0 build system

- CMake builds `cyrastra_support` and the `cyrastra` driver; it does not compile Cyrastra source.
- The user-facing Stage 0 executable is emitted to `build/cyrastra.exe`.
- CMake metadata, objects, fetched dependencies and test executables live under `.cyrastra/dev-build/`.
- GoogleTest 1.15.2 is pinned by archive SHA-256.
- LLVM 23.1.7 is required exactly for the optional C++ API link smoke; CI downloads the official Windows x64 archive, checks SHA-256 and verifies the published attestation.
- zlib/zstd are installed from the hosted runner's vcpkg registry without a repository-pinned vcpkg baseline/manifest.
- The Stage 0 job uses a hosted `windows-2025` image and Visual Studio generator. The runner image and installed MSVC/SDK are not pinned to immutable image digests by this workflow.
- Windows COFF smoke tests exercise hand-authored LLVM IR and LLVM tools. They validate LLVM/COFF behavior, not Cyrastra frontend, IR lowering or a Cyrastra source-to-object pipeline.
- Documentation checks validate local Markdown links only.

### 3.2 Consequences

The repository has a useful verified Stage 0 build path, but no implemented project build graph, source dependency scanner, incremental compiler cache, SDK resolver, final Cyrastra object/link pipeline, reproducible artifact pipeline or release provenance system.

## 4. Findings

### BCRT-01 — Missing originals prevent clause-level reconciliation

All five specifications remain Unverified and absent as standalone source files in the inspected tree. The Recovery Plan gives broad role assignments but cannot substitute for full normative text.

**Disposition:** locate/authenticate the originals, or obtain explicit owner authorization for new versioned editions. Do not mark the documents recovered based on registry titles or summary notes.

### BCRT-02 — Build task graph and semantic dependency graph require strict separation

CYR-DOC-0064 is assigned general build orchestration/task graph ownership; CYR-DOC-0085 and IR domain authorities own compiler pass/fact dependencies; CYR-DOC-0086 owns compilation snapshot/session identity. These graphs can be connected but cannot share an untyped edge model or validity authority.

**Disposition:** distinguish at least:
- build task graph (tasks and declared build inputs/outputs);
- package/project dependency graph;
- source module/import graph;
- frontend semantic fact dependency graph;
- IR analysis dependency graph;
- compiler call/declaration graph.

The build scheduler may schedule compiler tasks but must not infer semantic validity from task completion or timestamps.

### BCRT-03 — Incremental cache must not become a second semantic authority

A build cache can reuse task outputs only when its key covers all declared relevant inputs and the compiler's domain owners certify the semantic facts/results are reusable for the matching snapshot. A matching path or source timestamp is insufficient.

**Disposition:** CYR-DOC-0059 should consume versioned identities and dependency declarations from build, snapshot, frontend, IR, ABI and toolchain owners. It must not invent or collapse their dependency rules. Cache correctness requires clean/incremental equivalence plus targeted invalidation tests.

### BCRT-04 — Deterministic compilation and reproducible artifacts are different claims

Deterministic compiler decisions/output for fixed semantic inputs do not automatically imply byte-for-byte identical executables. Linker timestamps, archive member ordering, debug paths, build IDs, SDK libraries, toolchain versions, environment and signing can affect final artifacts.

**Disposition:** CYR-DOC-0065 must define separate reproducibility levels and comparison domains, for example semantic/output equivalence, deterministic intermediate/object output, and byte-identical final artifacts. A level must be claimed only with repeated clean-build evidence under a controlled environment.

### BCRT-05 — Toolchain identity must include more than an LLVM version string

The proposed Windows profile identifies LLVM 23.1.7 as a candidate and records a verified archive digest/attestation. The effective toolchain also includes host compiler, linker, SDK/sysroot, target ABI, runtime libraries and relevant configuration. Friendly names or hosted runner labels are not immutable identities.

**Disposition:** CYR-DOC-0066 should own discovery and exact tool component identity/versioning; CYR-DOC-0067 should own SDK/sysroot/provider resolution. CYR-DOC-0086 should bind opaque, versioned identities into the compilation snapshot without owning installation policy.

### BCRT-06 — SDK selection and target deployment baseline must remain separate

The proposed Windows SDK 10.0.26100 candidate does not itself define Cyrastra's minimum supported Windows version. Likewise, the CI host OS is not the target OS, and a cross-compiler host need not match its output target.

**Disposition:** define host, target, SDK family/servicing version, sysroot and deployment baseline as separate fields/contracts. Do not infer the deployment baseline from the installed SDK or GitHub runner.

### BCRT-07 — Current dependency reproducibility is incomplete

LLVM and GoogleTest have explicit version/digest checks, but zlib/zstd are installed through the runner's vcpkg without a repository-pinned baseline/manifest. The runner image is mutable. MSVC and SDK exact versions are not asserted in the Stage 0 workflow.

**Disposition:** decide a dependency policy before pinning arbitrary versions. Evaluate vcpkg manifest/baseline compatibility with LLVM's exported CMake dependencies and Windows triplet; capture exact MSVC/SDK versions and runner image version. Treat any lock/baseline as dependency reproducibility evidence, not by itself as a supply-chain trust guarantee.

### BCRT-08 — Toolchain acquisition, installation and build execution have different trust boundaries

Downloading and verifying an LLVM archive, selecting a local toolchain, resolving an SDK, running build scripts and consuming compiler outputs are distinct operations. A digest alone establishes content identity relative to a trusted expected digest, not publisher identity; an attestation verification adds provenance evidence but does not prove compiler correctness.

**Disposition:** keep acquisition/provenance checks in toolchain management; SDK selection in platform integration; build-script/package execution policy in project/build security; compiler conformance in compiler tests. Do not overstate SHA-256 or attestation as proof of end-to-end compiler trust.

### BCRT-09 — First clean build must precede incremental reuse

The existing toolchain/artifact audit already places incremental build after a working one-target clean build. This ordering is necessary: otherwise cache behavior can hide missing dependencies and make the first correctness baseline ambiguous.

**Disposition:** implement a deterministic clean build and artifact publication path first. Then add local incremental reuse, prove equivalence and invalidation, and only later consider remote/shared caches and trust isolation.

### BCRT-10 — Compiler-private cache and CMake development build must remain distinct

`.cyrastra/dev-build/` is currently the CMake development tree. The future project cache is a separate compiler/build-system responsibility. The user-facing artifact arrangement remains `build/` for final outputs and `.cyrastra/` for private compiler state.

**Disposition:** preserve the namespace distinction. Do not reuse the CMake build tree as the compiler cache or scatter generated files into source directories. The eventual build tool may coordinate both but must define separate ownership and cleanup rules.

### BCRT-11 — CI evidence currently proves a narrow Windows Stage 0 slice

The Stage 0 workflow proves MSVC x64/C++20 infrastructure, CTest, CLI smoke and LLVM C++ link integration. The COFF workflow proves selected hand-authored IR fixtures through LLVM 23.1.7. Neither proves a Cyrastra compiler, general linker compatibility, SDK-integrated executable output, Linux/macOS host portability or reproducible final binaries.

**Disposition:** expand CI in dependency order: current Windows Stage 0; approved source-to-object and object conformance; one Windows executable-link path; then additional host/target combinations and reproducibility jobs. State the tested layer precisely.

### BCRT-12 — Build output publication and cache commit require coordinated but distinct transactions

The session/result lifecycle, build task completion and final artifact publication have different owners. A task may succeed while its overall build is cancelled or another input revision supersedes it. A cache entry may be valid even when publication of a user-facing executable fails.

**Disposition:** define staging and atomic publication boundaries across CYR-DOC-0064/0065, CYR-DOC-0086 and artifact/linker owners. Do not let a stale or partially completed task publish over a newer build.

## 5. Provisional responsibility matrix

| Concern | Primary owner candidate | Boundary |
|---|---|---|
| Build task graph, scheduling, task lifecycle | CYR-DOC-0064 | Schedules work; does not decide compiler semantic validity |
| Input fingerprints and cache/reuse policy | CYR-DOC-0059 / CYR-DOC-0065 | Consumes complete identities and dependency declarations from domain owners |
| Deterministic compilation/reproducibility levels | CYR-DOC-0065 | Defines what equivalence is claimed and how it is evidenced |
| Compiler/LLVM discovery and component versions | CYR-DOC-0066 | Owns toolchain selection/acquisition identity |
| SDK/sysroot/platform provider integration | CYR-DOC-0067 | Owns SDK/platform resolution and target support inputs |
| Compiler snapshot/session identity | CYR-DOC-0086 | Binds exact immutable inputs and target/toolchain identities |
| Frontend fact dependencies/invalidation | CYR-DOC-0085 + semantic domain owners | Owns semantic facts and safe reuse |
| IR analysis dependencies/invalidation | CYR-DOC-0092 + IR domain owners | Owns IR facts and safe reuse |
| ABI/object/link/artifact format | CYR-DOC-0075, 0095–0099 and target authority | Owns binary compatibility and output structure |
| User-facing output destinations | Project/build and artifact authorities | Owns requested paths and publication policy |

This matrix is provisional because the v0.1 originals are unverified.

## 6. Recommended closure order

1. Recover/authenticate CYR-DOC-0059, 0064, 0065, 0066 and 0067, or obtain owner approval for new versioned editions.
2. Reconcile build task graph and package/project graph with CYR-DOC-0007 and workspace authority.
3. Reconcile snapshot/session identity with CYR-DOC-0086.
4. Define typed dependency records connecting build tasks to frontend/IR facts without merging their validity authorities.
5. Define host/target/toolchain/SDK/sysroot identity with CYR-DOC-0066/0067 and target/ABI owners.
6. Define reproducibility levels and controlled environment requirements.
7. Deliver a clean one-target compile/link build and atomic artifact publication.
8. Add local incremental cache with clean-vs-incremental equivalence and dependency invalidation tests.
9. Add remote/shared cache only after authentication, namespace isolation and untrusted-entry validation.
10. Expand host/target CI and reproducible-build evidence.

## 7. Implementation guardrails

Until the owners close these contracts:
- do not implement a cache key based only on paths, timestamps or source hashes;
- do not add a generic build graph that also represents semantic facts or calls;
- do not let the scheduler mark semantic evidence valid;
- do not claim deterministic compilation from stable CMake configuration alone;
- do not treat a runner label or SDK family as a deployment baseline;
- do not pin arbitrary zlib/zstd/MSVC/SDK versions without compatibility evidence and owner approval;
- do not merge CMake development artifacts with future project cache artifacts;
- do not claim LLVM COFF smoke fixtures are Cyrastra code generation;
- do not add speculative build/cache/toolchain APIs while source authorities and Gate A/B remain open.

## 8. Status

- CYR-DOC-0059/0064/0065/0066/0067 original v0.1 source: Unverified; standalone files not found in inspected tree.
- Direct clause-level compatibility among these five: not assessable from current evidence.
- Current Stage 0 CMake build: implemented; source compilation not implemented.
- Incremental compiler cache: not implemented.
- General project build task graph: not implemented.
- Reproducible final Cyrastra artifacts: not demonstrated.
- LLVM 23.1.7 Windows archive digest/attestation checks: present in CI; this is toolchain acquisition evidence, not compiler correctness.
- SDK/MSVC exact reproducible provisioning: not established.
- AUTH-01 and Gate A/B remain Open.
- Compiler milestone progress remains 1/10 (10%).

## 9. CI observation improvement — 2026-12-23

Added `tests/cmake/record-windows-toolchain.ps1` and a Stage 0 workflow step after vcpkg installation. The script records the selected Visual Studio installation/version, MSVC toolset version, `cl.exe /Bv`, `link.exe` banner, all discovered Windows SDK 10.0.* include versions and roots, CMake/CTest versions, vcpkg version and installed package inventory. It validates that the expected toolchain components are discoverable but does not enforce the proposed MSVC 14.52 or SDK 10.0.26100 servicing candidate. These are observations only; WTP-02/WTP-03 and deployment baseline remain owner decisions.

## 9. Changelog

- **2026-12-23:** Added BCRT-01…BCRT-12 after inspecting registry/recovery ownership, current CMake/CI and toolchain/artifact evidence. No owner decision, production code, cache API or gate status changed.

## 10. Inventory script correction — 2026-12-23

The first CI execution of the inventory step successfully discovered Visual Studio 18.13.12503.80 and MSVC toolset 14.52.37025, but failed when invoking `cl.exe /Bv` through a nested `cmd.exe`/`vcvarsall.bat` command. The failure occurred before CMake configuration and does not indicate a compiler or project build failure. The script now resolves `cl.exe` and `link.exe` directly under the selected MSVC toolset and reads their PE file/product version metadata, avoiding shell activation and compiler exit-code ambiguity. This is a diagnostic-only correction; the next Stage 0 run must verify it.

## 12. CMake cache parser and exit-state correction — 2026-12-24

The first run of the resolved-configuration capture followed a successful CMake configure, but the PowerShell parser reported ordinary CMake cache fields as absent and the workflow then failed on a stale `$LASTEXITCODE` check. The failure occurred in the evidence-collection step, before build/test execution. Reworked cache parsing to split each cache record at its first `:` and `=`, added generated compiler/system metadata-file inspection, and removed the unrelated native-process exit-code check after invoking the PowerShell script. Required-file and parsing failures remain terminating errors. The script reports missing optional fields honestly; it does not infer a selected SDK from the installed SDK list. Stage 0 verification is pending.

## 13. vcpkg manifest/baseline assessment — 2026-12-24

Added `Cyrastra_vcpkg_Manifest_Baseline_Adoption_Assessment_2026-12-24.md`. Based on current Microsoft vcpkg documentation, manifest mode is the stronger candidate for repository-owned dependency declaration and version resolution, but it does not pin the vcpkg executable, runner image, MSVC, SDK, CMake or target triplet. Proposed next step is an isolated CI experiment for the existing zlib/zstd set, keeping LLVM on its independently verified official archive. Current classic-mode workflow remains unchanged pending proof and owner acceptance.

## 14. Visual Studio generator metadata location correction — 2026-12-24

The successful Stage 0 run proved that the revised CMake inventory step no longer blocks configuration, but its log showed that Visual Studio generator did not place compiler metadata at the assumed flat `CMakeFiles/CMakeCXXCompiler.cmake` paths. It also left several compiler/SDK fields absent from `CMakeCache.txt`. The script is now changed to search recursively under `CMakeFiles/` for compiler/system metadata and inspect generated `.vcxproj` files for `WindowsTargetPlatformVersion` and `PlatformToolset`. This corrects the observation paths; it does not change build configuration or select a deployment SDK. Verification is pending.
