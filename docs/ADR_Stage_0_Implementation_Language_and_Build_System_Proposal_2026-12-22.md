# ADR Proposal — Stage 0 Implementation Language and Build System — 2026-12-22

**Status:** Accepted by owner on 2026-12-22; E1 bootstrap skeleton implemented and Stage 0 CI-verified; source compilation not implemented  
**Decision scope:** Stage 0 bootstrap compiler implementation language and build/test infrastructure  
**Related authority:** CYR-DOC-0105 v0.2 (SH-001, SH-004, SH-005, SH-011), P1-01 Pre-Gate Engineering Scaffolding Readiness Audit  
**Branch:** `develop`

## 1. Decision summary

**Approved Stage 0 stack: C++20 + CMake + LLVM C++ API + CTest/GoogleTest.**

The owner explicitly approved the complete E0 recommendation on 2026-12-22. E1 implementation was authorized and the bootstrap skeleton has since passed Stage 0 CI #116. This evidence is limited to the Stage 0 host infrastructure; source-to-object compiler functionality remains unimplemented.

The recommendation is based primarily on the first backend being LLVM and the project needing a practical Windows x86-64 bootstrap compiler. It is not based on a claim that C++ is inherently faster, safer or better than Rust for compiler implementation.

## 2. Scope and terminology

- **Stage 0 / host implementation language:** language used to write the initial Cyrastra compiler.
- **Cyrastra language:** the language being designed and compiled; it is not the Stage 0 host language.
- **Target platform:** first emitted object target already accepted as Windows x86-64 COFF with Microsoft x64 ABI.
- **Host platform:** OS/architecture on which Stage 0 compiler itself is built and run. It is a separate decision; Windows target acceptance does not logically force Windows-only host support.
- **Backend integration:** how Stage 0 consumes LLVM functionality. This is separate from the language used to implement Stage 0.

This ADR does not close Gate A or Gate B and does not change the source grammar, source types, logical IR schema, ABI/Smart Passing semantics, runtime, or executable-linking decisions.

## 3. Candidate comparison

### 3.1 C++20

**Strengths**
- LLVM's primary in-process APIs, headers, libraries, examples and most backend integration surfaces are C++.
- Direct access to LLVM IR construction, verification, target initialization and object emission without an additional language binding layer.
- Native fit with the selected Windows/MSVC target family and existing LLVM Windows x64 distribution candidate.
- Mature Windows toolchain support and broad compiler-development ecosystem.
- Straightforward long-term route to a Stage 0 compiler that can later bootstrap a Cyrastra-written Stage 1 compiler.

**Costs / risks**
- Memory safety and ownership discipline must be enforced by design, review, static analysis and tests; C++ does not provide Rust-like compile-time ownership guarantees.
- LLVM API changes can require source updates when the LLVM major version changes.
- Build configuration and component linking can become complex if LLVM components are not isolated behind a backend boundary.
- C++ implementation must avoid leaking LLVM-specific types into frontend and logical IR APIs.

**Assessment:** strongest integration fit for an LLVM-first bootstrap compiler.

### 3.2 Rust

**Strengths**
- Strong ownership and type-safety model for internal compiler data structures.
- Good testing and package-management ecosystem.
- Suitable for compiler architecture and systems software.

**Costs / risks**
- LLVM integration generally uses bindings over LLVM's C or C++ interfaces; version compatibility and binding maintenance become an explicit dependency.
- Some LLVM functionality may require unsafe FFI or a separate C++ shim.
- The project would need to select and validate a binding strategy compatible with the pinned LLVM major and Windows toolchain.
- This adds an integration layer without directly improving Cyrastra language semantics.

**Assessment:** credible alternative if the owner prioritizes Rust's safety model enough to accept the LLVM binding boundary. Not the lowest-risk route to the current LLVM-first P1-01 target.

### 3.3 C

**Strengths**
- LLVM exposes a C API for core IR construction and selected target functionality.
- Small runtime and simple ABI boundary.

**Costs / risks**
- Less expressive for a growing compiler architecture and complex semantic data structures.
- C API coverage is narrower than the C++ API; missing functionality can require C++ shims.
- Manual ownership and error handling remain substantial.

**Assessment:** viable for a narrow LLVM C API consumer, but not preferred for the planned compiler architecture.

### 3.4 Other host languages

Other languages remain possible, but they would need a demonstrated LLVM integration route, Windows x64 toolchain compatibility, dependency provenance, test ecosystem and long-term maintenance plan. No additional candidate is justified strongly enough to expand the initial decision matrix now.

## 4. Recommended E0 stack

| Concern | Recommendation | Qualification |
|---|---|---|
| Stage 0 implementation language | C++20 | Approved by owner |
| Primary build system | CMake | One primary generator/build description; no parallel build systems |
| Build backend | Ninja for CI/developer builds where available | Generator choice should remain configurable |
| LLVM integration | LLVM C++ libraries/API behind a narrow backend adapter | Pin exact LLVM release and components separately |
| Test orchestration | CTest | Native CMake integration |
| Unit-test framework | GoogleTest | Pin exact version and verify provenance before adoption |
| Initial host CI | Windows x86-64 runner | Does not define eventual supported host matrix |
| First emitted target | Existing accepted Windows x86-64 COFF profile | Independent from host language choice |
| Compiler driver | Native C++ executable named `cyrastra` / `cyrastra.exe` | CLI command/flags remain a separate spec decision |

### 4.1 Why C++20 rather than C++17

C++20 offers useful standard-library and language facilities for compiler implementation while remaining supported by the selected modern MSVC toolchain. This is a host implementation choice only; it does not affect Cyrastra source-language semantics.

The implementation should avoid relying on very new or experimental library features where a simple C++20 alternative exists. Exact MSVC minimum version and C++ standard-library requirements must be recorded in the build configuration after the decision is approved.

### 4.2 Why CMake

CMake is the natural single build description for a C++ compiler that consumes LLVM's exported CMake package configuration. It supports Visual Studio and Ninja generators and integrates with CTest.

The project should use one CMake project configuration, not maintain separate handwritten Visual Studio, Make, and Ninja build definitions. Generator selection is a build invocation choice.

### 4.3 LLVM integration boundary

Recommended architecture:

```text
Cyrastra Frontend
       |
Typed / Validated Representation
       |
Cyrastra IR + Verifier
       |
Backend Interface
       |
LLVM Adapter (C++ API)
       |
LLVM TargetMachine / Object Emission
       |
Windows x86-64 COFF
```

Only the backend adapter should depend on LLVM headers and LLVM-specific classes. Frontend, source semantic model, VLU and Cyrastra IR must not include LLVM headers or expose LLVM types in their public interfaces.

The compiler should use LLVM libraries in-process for production backend integration. Command-line tools (`llvm-as`, `opt`, `llc`, `llvm-readobj`) remain valuable for independent tests, diagnostics and toolchain smoke checks, but should not become an accidental permanent subprocess architecture.

The isolated LLVM C++ integration smoke test is now implemented and passed in Stage 0 CI #116 on commit `ee55e3004aac6020e5f4fef2a71bb3a8596bbb26`: the official LLVM 23.1.7 Windows archive hash and provenance were verified, CMake found the exact LLVM package, and the `LLVMCore` / `LLVMSupport` C++ link smoke target built and passed. This proves the bootstrap environment can link the selected LLVM C++ libraries; it does not prove a Cyrastra IR backend or source-to-object compilation.

## 5. Build and artifact layout

Preserve the accepted user-facing build direction:

- one primary executable in `build/`;
- internal build metadata and intermediate state under `.cyrastra/`;
- incremental builds enabled by default after dependency invalidation is correct;
- no scattering of compiler outputs through the source tree.

Candidate developer layout:

```text
Cyrastra/
├── CMakeLists.txt
├── cmake/
├── src/
│   ├── driver/
│   ├── support/
│   └── backend/llvm/
├── tests/
│   ├── unit/
│   └── toolchain/windows-coff/
├── build/
│   └── cyrastra.exe
└── .cyrastra/
    └── dev-build/
        ├── CMakeCache.txt
        ├── generated build files
        └── intermediate objects
```

This is a proposed developer layout, not a public build UX specification. The exact CMake binary directory and executable output directory must be verified on Windows before acceptance.

CMake metadata, compiler object files and test binaries are developer build artifacts. They must not be confused with the compiler's user-facing output layout for compiling Cyrastra programs.

## 6. Dependency policy

- Pin the LLVM release and verify the official artifact hash and provenance using the existing approach.
- Do not depend on whatever LLVM happens to be installed on PATH.
- Pin the test framework version and verify its upstream source/release identity.
- Prefer reproducible dependency acquisition with cache support; avoid unpinned `FetchContent` from moving branches.
- Keep the Stage 0 bootstrap dependency graph small.
- Do not add `nlohmann_json` merely because it was used in a separate experimental project. No requirement for JSON parsing in the first compiler slice has been established.
- The compiler's own project manifest/configuration parser is not part of this ADR.

## 7. Host-platform policy

The first **emitted target** remains Windows x86-64 COFF. The Stage 0 **host** matrix is not automatically identical.

Recommendation for E1: first prove the build on Windows x86-64 CI, because the current toolchain evidence and runner are already there. Keep source/build architecture portable and avoid Windows-only dependencies outside platform/toolchain adapters. Add Linux host CI after the baseline skeleton is reproducible and the user-facing platform scope is approved.

Do not claim Linux host support from source portability alone. It requires a real clean build and test run on a defined Linux distribution/toolchain.

## 8. Test strategy

- CTest is the test orchestration layer.
- GoogleTest is the recommended unit-test framework for support-layer, frontend, IR and backend unit tests.
- Existing PowerShell/LLVM COFF tests remain independent toolchain conformance tests.
- Tests must be layered:
  1. support/unit tests;
  2. frontend tests after Gate A;
  3. IR/verifier tests after Gate B;
  4. backend LLVM/object tests;
  5. compiler-generated source-to-object end-to-end tests only when the full path exists.
- Do not treat the current hand-authored LLVM IR fixtures as compiler tests.

GoogleTest v1.15.2 is pinned to the official release archive SHA-256 `7b42b4d6ed48810c5362c265a17faebe90dc2373c885e5216439d37927f02926`.

## 9. E0 approval checklist

Owner approval is required for:

- [x] C++20 as Stage 0 host implementation language.
- [x] CMake as the single primary build system.
- [x] LLVM C++ API/library integration behind a backend adapter.
- [x] CTest + GoogleTest as the test stack.
- [x] Windows x86-64 as the first verified host CI baseline, with portable architecture and later Linux validation.
- [x] Dependency pinning/provenance policy described above.

The owner may approve the recommendation as a whole or change individual items. No box is considered approved by silence or by this document's creation.

## 10. Consequences if approved

- E1 may create the root CMake project, compiler library/driver skeleton and first unit-test target.
- LLVM library linking can be validated independently before backend implementation.
- Frontend and IR modules remain gated by Gate A/Gate B; empty placeholder modules are not required.
- The first executable is only a driver/skeleton until source compilation is implemented.
- Stage 0 is an external-language bootstrap; Stage 1 remains the long-term Cyrastra-written compiler.
- No changes are made to `main`.

## 11. Status and non-claims

- Accepted by owner on 2026-12-22; E1 bootstrap skeleton implemented and Stage 0 CI-verified; source compilation is not implemented.
- SH-001 accepted: C++20 Stage 0 implementation language.
- SH-004 accepted: in-process LLVM C++ API behind the backend adapter; exact LLVM release/library integration is validated separately by CI.
- SH-005 accepted for the initial E1 host baseline only: Windows x86-64 CI; the complete supported host matrix remains open.
- SH-011 remains Open: this ADR's dependency pinning does not by itself settle the complete bootstrap trust root.
- Gate A and Gate B remain Open.
- E1 source/build/test skeleton is authorized; implementation claims are limited to files and successful CI evidence actually present.
- Stage 0 CI #116 verifies LLVM 23.1.7 archive hash/provenance and builds/runs the LLVM C++ API link smoke target. This is bootstrap integration evidence only; it does not prove Cyrastra backend lowering or compiler-generated COFF output.
- The separate Windows COFF fixture workflow is present, but no run for it was found in the current `develop` Actions history. Hand-authored LLVM IR fixtures must not be presented as Cyrastra compiler conformance.
- The prior C++17/CMake/nlohmann_json experiment belonged to a separate project branch and is not treated as an explicit Cyrastra host-language decision.

## 12. Changelog

- **2026-12-22:** Initial E0 recommendation comparing C++20, Rust and C.
- **2026-12-22:** Owner approved C++20/CMake/LLVM C++ API/CTest/GoogleTest and the initial Windows x86-64 host CI baseline; E1 authorized.
