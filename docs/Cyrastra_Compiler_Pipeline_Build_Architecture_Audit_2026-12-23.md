# Cyrastra — Compiler Pipeline & Build Architecture Audit — 2026-12-23

**Status:** Non-normative implementation/repository audit. No source-language rule, owner decision, gate closure or implementation authorization.  
**Branch:** develop  
**Reviewed:** recursive repository tree; CMakeLists.txt; Stage 0, Windows COFF and documentation workflows; compiler driver; Stage 0 ADR; LLVM lowering proposal; toolchain/artifact audit; current progress and roadmap.

## 1. Executive summary

The repository has a working Stage 0 C++20/CMake bootstrap skeleton and a Windows x64 CI path. It does not yet have a Cyrastra source compilation pipeline.

The current implementation is foundational infrastructure: source storage and spans, manager-qualified IDs, diagnostics, compilation sessions, frontend invocation ownership, name interning, generic AST graph storage and version reporting. The driver supports help/version and explicitly reports that source compilation is not implemented.

The build layout partially satisfies the low-artifact requirement for Stage 0: the primary executable is emitted to repository build/, while the Stage 0 CMake build tree and its ordinary intermediate/test artifacts are placed under .cyrastra/dev-build/. This is not yet a user-facing project build/cache contract.

No unconditional contradiction was found between the current bootstrap implementation and the intended high-level pipeline. Seven gaps/risks require explicit treatment before implementation expands.

## 2. Current repository implementation

### 2.1 Present source components

- src/source: source file storage, source manager and source coordinate/span implementation.
- src/diagnostics: diagnostic records and engine.
- src/compiler: compilation session and frontend invocation lifetime boundary.
- src/names: name interning/table.
- src/support: version and foundational utilities.
- include/cyrastra/ast: generic AST context/node identity storage, not a language-specific syntax tree.
- include/cyrastra/symbols: symbol identity type only; no complete resolver/binding pipeline.
- src/driver/main.cpp: argument dispatch for help/version only.

### 2.2 Missing compiler stages

No implementation was found for:
- Cyrastra source decoding/lexing or a language Lexer;
- Parser or grammar-driven syntax tree;
- language-specific AST node schema;
- declaration collection, name resolution or semantic type checking;
- ownership/Place/borrow analysis;
- typed frontend result/VLU acceptance;
- Cyrastra logical IR module/function/instruction builder or verifier;
- CFG construction and semantic effect/exit analysis;
- Smart Passing package/API/PPP validator;
- target ABI classifier integrated with Cyrastra logical signatures;
- Cyrastra IR → LLVM lowering;
- source-to-object or source-to-executable compilation;
- user-facing cyrastra build, project configuration or incremental cache.

Hand-authored LLVM IR COFF fixtures and the LLVM C++ link smoke are backend/toolchain integration evidence only. They are not Cyrastra IR tests and do not demonstrate source compilation.

## 3. Current build graph

The CMake graph currently contains:
- cyrastra_support static library for foundational infrastructure;
- cyrastra executable linked against that library;
- optional GoogleTest-backed unit-test executable;
- optional cyrastra_llvm_link_smoke executable.

There are no separate Lexer, Parser, semantic analysis, IR, optimizer, Smart Passing, ABI lowering or backend implementation targets. This is appropriate for the current skeleton; adding empty placeholder targets would not improve architecture.

The current CMake file pins GoogleTest 1.15.2 by archive SHA-256. LLVM 23.1.7 is found only for the optional C++ link smoke, with exact version selection. The Stage 0 workflow downloads the official Windows LLVM archive and verifies both SHA-256 and GitHub attestation. zlib/zstd are installed from the runner-provided vcpkg registry without a repository-pinned baseline/manifest; this remains a reproducibility risk already recorded in the toolchain review.

### CMake test-option seam

The project defines both CYRASTRA_BUILD_TESTS and CTest's BUILD_TESTING, but uses them inconsistently:
- GoogleTest FetchContent and the unit-test executable are controlled by CYRASTRA_BUILD_TESTS;
- the CLI CTest registrations are controlled by both CYRASTRA_BUILD_TESTS AND BUILD_TESTING;
- gtest_discover_tests is registered under CYRASTRA_BUILD_TESTS without the same combined condition.

This can produce confusing behavior when a user sets BUILD_TESTING=OFF but leaves CYRASTRA_BUILD_TESTS=ON: unit-test dependencies/targets may still be configured and GoogleTest discovery may still register tests, while the CLI tests are omitted. This seam was corrected in commit cd0df10: the GoogleTest FetchContent, unit-test target and discovery now share the combined CYRASTRA_BUILD_TESTS AND BUILD_TESTING condition. A configure-matrix run is still useful to verify both disabled/enabled combinations on CI. This is a build-system cleanup, not a compiler-language decision.

## 4. Pipeline boundary and required future graph

The intended logical compiler path remains:

1. Driver / command and project configuration.
2. Source loading, decoding and coordinate mapping.
3. Lexer and Parser under approved grammar authority.
4. Declaration collection and stable symbol resolution.
5. Type checking and semantic analyses (ownership/Place/effects as applicable).
6. Immutable typed frontend result and evidence acceptance.
7. Frontend-to-logical-IR lowering.
8. Independent logical IR structural/type/semantic verification.
9. Optional Smart Passing proposal and compiler-owned plan validation, only if the owner selects PPP for the operation class.
10. Independent ABI classification and ABI lowering.
11. LLVM lowering and LLVM verification.
12. Target object emission.
13. Linker/artifact production under the approved target/runtime contract.

This is a dependency/order model, not an instruction to create all these targets now. Exact pass ordering and ownership remain subject to the existing Gate A/Gate B and specification closure requirements. In particular:
- frontend implementation remains blocked by AUTH-01 and detailed GA-05/source grammar decisions;
- IR construction/lowering remains blocked by Gate B;
- Smart Passing package API, PPP route, validator and strategy legality remain Open;
- ABI profile and source-to-IR/IR-to-ABI mappings remain Open.

LLVM verification is necessary but cannot establish Cyrastra semantic equivalence. Each earlier semantic boundary requires its own verifier/evidence.

## 5. Artifact layout assessment

| Area | Current evidence | Status |
|---|---|---|
| Primary Stage 0 executable | CMake runtime output directory is repository build/; workflow checks build/cyrastra.exe | Implemented for Stage 0 |
| CMake build tree | Workflow configures under .cyrastra/dev-build/ | Implemented in CI configuration |
| Intermediate objects and test binaries | Normally reside in the CMake binary tree | Stage 0 layout only |
| Root cleanliness | /build/ and /.cyrastra/ are ignored | Implemented by .gitignore |
| User project build command | No cyrastra build command | Not implemented |
| Project-local cache | No accepted cache schema, key or invalidation contract | Not implemented |
| Final artifact policy | One primary executable is the stated ordinary UX, but no end-to-end source/link path exists | Not proven |
| Cleanup/recovery | No user-facing clean/prune/recovery policy | Not implemented |

Do not treat .cyrastra/dev-build/ as the future project cache. The development build tree is a CMake implementation detail; future project build state needs a separate contract and may use a different subdirectory layout.

The user requirement is best preserved as: normal compilation should leave the final executable in build/; compiler-owned intermediate and reusable state belongs under .cyrastra/; temporary files should not be scattered through the source tree. Exact multi-target, debug-symbol, static-library and shared-library output rules remain open.

## 6. CI and platform coverage

### Stage 0 workflow
The workflow runs on Windows 2025 with MSVC x64 and C++20. It verifies the LLVM archive hash and provenance, installs zlib/zstd, configures CMake, builds the bootstrap compiler/unit tests/LLVM C++ link smoke, runs CTest and smoke-tests the driver.

The last confirmed successful source-code Stage 0 run in the continuity record was #124 against code commit 2d37c388, with 58/58 CTest tests passing. Later commits in that sequence were documentation-only. This does not establish a successful run on the current documentation HEAD.

### Windows COFF workflow
The COFF workflow invokes LLVM tools against hand-authored LLVM IR fixtures. It validates LLVM-to-COFF object behavior, symbols/relocations and target-tool availability. It does not call Cyrastra's driver or lower Cyrastra IR.

### Host portability
The first emitted target is Windows x86-64 COFF / Microsoft x64 ABI. The Stage 0 CI currently exercises a Windows host. The ADR correctly distinguishes host platform from emitted target platform. Linux/macOS host builds are not demonstrated by the inspected workflows; host portability remains unverified, not rejected.

### Documentation workflow
The docs workflow validates local Markdown links. It is not a C++ build, compiler test or specification conformance run.

## 7. Findings and required actions

### PIPE-01 — Source compilation pipeline is absent (expected current milestone boundary)

**Finding:** No language frontend, logical IR, lowering or source-to-object path exists.  
**Action:** Preserve the existing gates. Do not start Lexer/Parser or positive source fixtures before source authority closure.  
**Owner:** Gate A/Gate B and their owning specifications.  
**Disposition:** Blocking by design; no immediate code action.

### PIPE-02 — CMake test option semantics are ambiguous

**Finding:** CYRASTRA_BUILD_TESTS and BUILD_TESTING are not applied consistently.  
**Action:** Define one authoritative switch or make the relationship explicit; ensure tests, FetchContent and discovery are all disabled consistently when testing is disabled. Add configure-matrix checks for ON/OFF combinations.  
**Owner:** Build system.  
**Disposition:** Corrected in develop; CI/configuration-matrix verification remains.

### PIPE-03 — Build target boundaries should follow contracts, not placeholders

**Finding:** Current cyrastra_support is a single foundational library. There is no reason to split semantic targets before their APIs and ownership boundaries exist.  
**Action:** When authorized, split targets along stable dependency boundaries: support/source/diagnostics/session, frontend, semantic analyses, IR/verifier, optional Smart Passing, ABI/lowering/backend. Avoid circular dependencies and ensure domain authorities are not duplicated.  
**Owner:** Compiler architecture.  
**Disposition:** Deferred until API/contract closure.

### PIPE-04 — LLVM link smoke is not backend implementation evidence

**Finding:** The optional LLVM C++ smoke proves API headers/libraries link; COFF fixtures prove LLVM tools process supplied IR. Neither proves Cyrastra IR lowering.  
**Action:** Preserve separate test layers: LLVM toolchain smoke → Cyrastra IR verifier → Cyrastra IR-to-LLVM tests → frontend-to-IR tests → source-to-object end-to-end tests.  
**Owner:** Backend/IR.  
**Disposition:** Add tests as implementation stages become authorized.

### PIPE-05 — Toolchain dependency reproducibility is incomplete

**Finding:** LLVM and GoogleTest are pinned/verified, but zlib/zstd resolve from runner vcpkg without a repository baseline/manifest. Runner image/tool versions are recorded but are not fully locked.  
**Action:** Decide a supported dependency policy and pin vcpkg baseline/manifest or another reproducible resolution mechanism. Do not silently pin arbitrary versions; check compatibility with LLVM's exported CMake dependencies and Windows triplet.  
**Owner:** Build/release engineering.  
**Disposition:** Open maintenance decision.

### PIPE-06 — Host CI matrix is narrower than platform architecture

**Finding:** Stage 0 build is exercised on Windows only; Linux host build is not evidenced.  
**Action:** After confirming supported host policy, add a Linux C++20/CMake CI lane and keep target backend conformance separate. Do not infer that Windows target support means Windows-only host.  
**Owner:** Build/release engineering.  
**Disposition:** Host support decision required.

### PIPE-07 — User-facing artifact/cache UX is not implemented

**Finding:** Current output layout is bootstrap-only. There is no project configuration, normal build command, cache key/invalidation, cleanup or end-to-end artifact guarantee.  
**Action:** Keep the future CLI/artifact milestone distinct from Stage 0. Define project root discovery, build directory, private cache, multi-configuration output, diagnostics and cleanup after the first source-to-object path is contractually ready.  
**Owner:** Driver/build system and artifact authorities.  
**Disposition:** Later roadmap milestone.

## 8. Recommended implementation sequence

1. Close AUTH-01 and Gate A source profile/type/grammar decisions.
2. Close Gate B frontend identity, typed IR, verifier, ABI and lowering contracts.
3. Implement approved frontend and logical IR in separately testable targets.
4. Add IR verifier and IR-to-LLVM tests before connecting source frontend.
5. Implement ABI classification/lowering and the bounded Windows x64 object path.
6. Connect approved source subset to object emission and validate end-to-end.
7. Implement user-facing build command and final artifact layout.
8. Add project-local incremental cache only after clean-build correctness and complete dependency identity/invalidation contracts.
9. Expand host/target CI matrix according to approved platform policy.
10. Add packaging/release reproducibility and provenance evidence.

The CMake option consistency correction and dependency-policy decision can be handled independently of language frontend authorization.

## 9. Status

- Stage 0 C++20/CMake bootstrap: implemented.
- Windows x64 Stage 0 CI: demonstrated by prior successful run #124 on code commit 2d37c388; current docs HEAD not covered by that code run.
- LLVM 23.1.7 acquisition and C++ link smoke: CI-tested; not a Cyrastra backend.
- Windows COFF toolchain fixtures: LLVM/COFF smoke only.
- Cyrastra Lexer/Parser/semantic frontend: not implemented and still gated.
- Cyrastra IR/verifier/lowering: not implemented and still gated.
- Smart Passing: accepted internal package architecture, no implementation/API/target.
- User-facing build/cache/artifact UX: not implemented.
- Linux host CI: not evidenced.
- Gate A/B remain Open.
- Compiler milestone progress remains 1/10 (10%).

## 10. Changelog

- **2026-12-23:** Audited actual repository tree, CMake build graph, driver, Stage 0/COFF/docs workflows and existing build/toolchain contracts. Recorded seven findings. The CMake test-option seam was corrected in develop commit cd0df10; CI/configuration-matrix verification remains. No compiler implementation or normative decision changed.
