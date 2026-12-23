# Cyrastra — Stage 0 Testing, CI, Fuzzing, Sanitizer & Conformance Evidence Audit — 2026-12-23

**Status:** Non-normative implementation/evidence audit. No QA policy, test framework, conformance schema, sanitizer support promise, security policy or release criterion is approved by this document.
**Branch:** develop
**Audited baseline:** 8379bb83e2afaa417e7bbda6cb84bbc394b8bd74
**Scope:** Actual Stage 0 test inventory, CMake/CTest wiring, GitHub Actions workflows, LLVM COFF smoke tests, existing QA/conformance specifications and the gap between current evidence and future compiler correctness.

## 1. Executive summary

Stage 0 currently has a real, useful C++ infrastructure test suite and Windows x64 CI. The latest recorded Stage 0 run #127 passed 59/59 CTest tests. The 59 cases are:
- 56 GoogleTest unit cases covering Stage 0 support infrastructure;
- 2 CLI smoke/failure tests;
- 1 LLVM C++ API link-smoke test.

The separate Windows COFF workflow tests hand-authored LLVM IR through LLVM 23.1.7 and inspects emitted AMD64 COFF objects. It validates selected LLVM/toolchain object-format properties. It does not compile Cyrastra source, exercise Cyrastra IR lowering, invoke a final linker, or run a generated Cyrastra executable.

The Documentation workflow validates local Markdown links only. It is not a compiler build or semantic conformance check.

No Cyrastra Lexer, Parser, semantic analyzer, typed frontend, Cyrastra IR, IR verifier, optimizer, ABI classifier, runtime, Standard Library, source-to-object path, fuzz target, sanitizer configuration, differential evaluator or executable language-conformance corpus is present in the inspected tree. This matches the current implementation/gate status; the audit does not treat the absence as a surprise defect or authorize premature implementation.

## 2. Evidence and reviewed files

Reviewed at the audited develop baseline:
- `CMakeLists.txt`;
- `.github/workflows/stage0-build.yml`;
- `.github/workflows/windows-coff-smoke.yml`;
- `.github/workflows/docs-check.yml`;
- all ten files under `tests/unit/`;
- `tests/cmake/expect_cli_failure.cmake`;
- `tests/toolchain/llvm-cpp/link-smoke.cpp`;
- `tests/toolchain/windows-coff/*`, including `verify-coff.ps1` and the hand-authored LLVM IR fixtures;
- `docs/Cyrastra_Testing_Security_Release_Engineering_Audit_2026-12-20.md`;
- `docs/Windows_x86_64_COFF_Conformance_Plan.md`;
- `docs/specifications/CYR-DOC-0087_Frontend_Pipeline_Conformance_Verification_v0.2.md`;
- registry, progress and roadmap records.

The original CYR-DOC-0009 Testing & QA, CYR-DOC-0016 Compiler Validation & Testing Infrastructure, CYR-DOC-0052 Memory Testing & Sanitizer Integration and CYR-DOC-0012 Security & Safety remain Unverified in the Document Registry. CYR-DOC-0087 v0.2 is Draft / Proposed; its original v0.1 is Lost — Owner Declared. This audit is an evidence report, not a substitute authority.

## 3. Exact current test inventory

### 3.1 GoogleTest unit cases — 56

| Test file | Cases | Coverage represented |
|---|---:|---|
| `version_test.cpp` | 2 | Version value and development marker |
| `source_manager_test.cpp` | 5 | Source IDs, manager provenance, spans/slices, byte-based line index, stable source addresses |
| `diagnostic_engine_test.cpp` | 4 | Stored payload/order, error count, clear behavior, location-free diagnostics |
| `compilation_session_test.cpp` | 2 | Session isolation and const views |
| `frontend_invocation_test.cpp` | 6 | Invocation-owned AST/name state, source provenance, span bounds, stable addresses, indexing, child-edge boundary |
| `frontend_session_integration_test.cpp` | 5 | Shared session sources/diagnostics, isolation, clearing diagnostics, span validation, empty EOF span |
| `arena_test.cpp` | 6 | Construction, over-alignment, raw bytes, reset/reuse, alignment rejection, constructor exception |
| `name_table_test.cpp` | 8 | Exact byte interning, case distinction, UTF-8 byte preservation, stable views, invalid IDs, table provenance, embedded NUL |
| `strong_id_test.cpp` | 1 | Strong ID type-domain separation |
| `ast_context_test.cpp` | 17 | AST identity/provenance, reset epoch, child edges, graph/cycle verification, ordered traversal, shared nodes, deep graph, mutation guard, exception cleanup |
| **Total** | **56** | Stage 0 infrastructure only |

These cases do not test language syntax, name resolution, type checking, ownership, borrow checking, Cyrastra IR, optimization, code generation or runtime behavior.

### 3.2 CTest cases — 59

| Layer | Count | What it establishes |
|---|---:|---|
| GoogleTest unit cases | 56 | Stage 0 C++ infrastructure behavior |
| CLI smoke tests | 2 | `--help` and rejection of extra arguments |
| LLVM C++ API link smoke | 1 | Selected LLVM C++ API headers/libraries compile and link in the configured environment |
| **Total** | **59** | Latest Stage 0 run #127 recorded 59/59 passing |

The LLVM C++ link smoke is conditionally added when `CYRASTRA_ENABLE_LLVM_LINK_SMOKE=ON`; the normal Stage 0 CI enables it. A successful link smoke is not evidence that Cyrastra IR is lowered to LLVM.

### 3.3 Windows COFF fixture suite

The separate workflow:
- downloads LLVM 23.1.7 and verifies a pinned SHA-256 plus GitHub attestation;
- runs `llc` over hand-authored LLVM IR fixtures;
- inspects AMD64 COFF headers, symbols, relocations, sections and disassembly;
- covers selected direct calls, stack-passed arguments, shadow space/alignment, return register, external symbol relocation, data sections, and a negative ARM64 architecture discriminator.

This is meaningful backend/toolchain smoke evidence. It is not a Cyrastra compiler backend test because the input fixtures are already LLVM IR. The negative ARM64 fixture proves the harness can distinguish that object architecture; it does not prove a future Cyrastra target-selection diagnostic.

## 4. CMake and test harness findings

### QA-CI-01 — Test option wiring is now internally consistent
The CMake test blocks use `CYRASTRA_BUILD_TESTS AND BUILD_TESTING` for CLI CTest registration, GoogleTest FetchContent, unit-test target and GoogleTest discovery. This reflects the prior CMake correction. No new defect was found in the reviewed conditions.

### QA-CI-02 — Test dependency pinning is partial but meaningful
GoogleTest 1.15.2 is downloaded by exact release URL and SHA-256. LLVM 23.1.7 is version-pinned, archive-hash checked and attestation-verified. zlib/zstd are installed from the runner's vcpkg environment without a repository-pinned vcpkg baseline/manifest. The latter remains a reproducibility gap, not evidence of a current test failure.

### QA-CI-03 — CTest has no explicit per-test timeout policy
The reviewed CMake does not set project-wide or per-test TIMEOUT properties. Current tests are small, but future fuzz, parser, verifier and integration tests need bounded execution and clear timeout classification. Add timeout values when test categories and expected runtime are known; do not guess a global limit now.

### QA-CI-04 — Test labels are now partially structured
At the audited baseline the CTest list had no explicit labels. A follow-up CMake change now labels GoogleTest cases `unit`, the two driver checks `cli`, and the LLVM C++ link smoke `toolchain;llvm-link`. This enables selective CTest runs and label summaries for the current 59-case Stage 0 suite. COFF smoke remains a separate workflow; integration, sanitizer, fuzz and language-conformance labels await those test layers.

### QA-CI-05 — No coverage instrumentation/reporting is configured
No compiler coverage flags, coverage collection, report generation or threshold policy appears in the reviewed CMake/workflows. Coverage percentage alone is not a correctness oracle; first define target coverage and semantic evidence needs.

### QA-CI-06 — No static-analysis job is configured
The project enables MSVC `/W4 /permissive- /Zc:__cplusplus` and non-MSVC warning flags in CMake, but the reviewed workflows do not run clang-tidy, clang static analyzer, CodeQL or another explicit static-analysis configuration. Warning flags are useful but not equivalent to static analysis. Tool selection and policy remain open.

### QA-CI-07 — CMake option interaction is now configure-tested for disabled modes
The Stage 0 workflow now runs a configure-only PowerShell matrix for `CYRASTRA_BUILD_TESTS=OFF` with CTest enabled, `BUILD_TESTING=OFF` with the project option enabled, and both disabled. Each case asserts zero registered CTest cases and that GoogleTest was not fetched. The normal CI configuration separately exercises both options enabled with LLVM link smoke enabled. This covers the test-registration/dependency truth table without building redundant configurations. LLVM link-smoke on/off remains exercised by the main CI and default CMake behavior rather than a full independent matrix.

### QA-CI-08 — Unit test registration depends on GoogleTest discovery
`gtest_discover_tests` creates CTest cases from the test executable. The current workflow builds and runs them successfully. Future test binary startup/discovery failures should be reported distinctly from individual assertion failures.

### QA-CI-09 — No test artifact retention policy is defined
The workflows print tool versions and failure output, but no explicit artifact upload is configured for test logs, generated COFF objects, inspection output, crash reproducer bundles or coverage data. Retention and redaction policy should be selected before adding sensitive or large artifacts.

## 5. CI workflow findings

### QA-CI-10 — Stage 0 CI covers only Windows x64/MSVC
The workflow runs on `windows-2025` with the Visual Studio 18 2026 generator, x64, C++20 and LLVM 23.1.7. This validates the accepted first host/target environment. It does not establish Linux/macOS host portability or cross-host builds. Those remain unverified, not rejected.

### QA-CI-11 — Runner image and Visual Studio environment are moving inputs
The runner label and generator select a hosted image/toolchain that can evolve. The workflow records host tool versions and image version, which improves traceability, but does not freeze the complete image. A future reproducibility policy should decide between hosted-image pinning where available, containerized/toolchain provisioning, or an explicitly supported moving runner with captured identities.

### QA-CI-12 — Workflow path filters are intentionally scoped but need maintenance
Stage 0 triggers on CMake, include/src, unit/CMake/LLVM C++ tests and its workflow; COFF smoke triggers on its fixtures/plan/workflow; docs check triggers on Markdown. This separation reduces unnecessary builds. Every new build-relevant script, generated source, dependency manifest or test harness must be added to the relevant path filters or CI can silently skip required validation. The Stage 0 push filter includes the Stage 0 ADR while the pull-request filter does not; this asymmetry should be reviewed when that ADR changes in a PR.

### QA-CI-13 — Documentation CI is only a local-link checker
The docs workflow scans Markdown files and checks local relative targets. It does not validate Markdown syntax comprehensively, remote URLs, specification registry consistency, duplicated IDs, required metadata, normative status labels, or code examples. Its success must not be reported as compiler or QA conformance.

### QA-CI-14 — Local-link checker is a lightweight regex-based validator
The checker uses regular expressions rather than a Markdown parser. It is useful for ordinary relative links but may not correctly interpret every Markdown construct (nested parentheses, reference-style links, unusual titles, encoded fragments or raw HTML). This is an accuracy limitation of the docs check, not a reason to replace it before the corpus requires stronger coverage.

### QA-CI-15 — LLVM provenance is stronger than dependency closure
LLVM archive hash and attestation are verified. GoogleTest archive hash is pinned. vcpkg zlib/zstd identities are not repository-locked, and the runner's CMake/MSVC/SDK details are not fully declared as a versioned toolchain manifest. Do not equate one verified dependency with a fully reproducible toolchain.

### QA-CI-16 — Workflow actions are referenced by major tags
The reviewed workflows use actions such as `actions/checkout@v4`. Major tags are convenient but are mutable references; a future supply-chain policy may require full commit-SHA pinning and automated update management. No policy change is made by this audit.

## 6. Missing compiler QA layers

### QA-LANG-01 — No executable language conformance corpus
There are no Cyrastra source positive/negative fixtures or source compiler command path. CYR-DOC-0087 v0.2 defines proposed frontend-specific fixture/oracle concepts, but is Draft / Proposed and not implemented. AUTH-01 and Gate A/B remain open, so positive source fixtures must not be invented before language authority approval.

### QA-LANG-02 — No Lexer/Parser tests or malformed-source fuzzing
No lexer/parser exists in the source tree. Once authorized, tests must cover token boundaries, grammar, error recovery, EOF/empty files, encoding and resource limits using only approved language rules. Fuzz targets should be added with deterministic crash reproduction and corpus minimization.

### QA-LANG-03 — No semantic-analysis or name/type/ownership conformance tests
No declaration resolver, type checker, control-flow analysis, Place/Borrow analysis or semantic fact producer exists. Future tests must have independent oracles tied to owner specifications and include negative cases; fixtures must not become de facto language law.

### QA-LANG-04 — No Cyrastra IR verifier or malformed-IR test target
The current LLVM COFF tests do not exercise a Cyrastra IR. Gate B requires verifier phases and evidence lifecycle closure before source lowering. The future verifier needs both positive structural/type tests and negative malformed/stale/missing-evidence tests.

### QA-LANG-05 — No optimizer correctness or differential testing
No Cyrastra optimizer exists. When added, every transformation needs a legality/effect/invalidation contract and tests for semantic preservation. A bounded reference interpreter/evaluator or translation-validation strategy may be useful; independent-oracle design must be explicit. Benchmark wins cannot substitute for equivalence evidence.

### QA-LANG-06 — No generated Cyrastra object, final link or executable test
The COFF fixtures are hand-authored LLVM IR. No source-to-object, object-to-EXE, process startup, generated main, exit status, runtime initialization or cleanup path exists. The first end-to-end conformance test must compile an approved Cyrastra source fixture, link it, run it and verify observable behavior and artifact metadata.

### QA-LANG-07 — No ABI interoperability harness
No independently compiled caller/callee matrix exists for a Cyrastra-generated object. The current COFF smoke is object-format inspection only. Once source ABI is approved, test both directions (Cyrastra→foreign and foreign→Cyrastra), target-specific register/stack behavior, symbols, relocations, data layout and error/ownership boundaries.

### QA-LANG-08 — No runtime, Standard Library or platform integration tests
These subsystems are not implemented. Future suites must test deterministic resource cleanup, process/file handle errors, allocator failure, startup/shutdown, cancellation and target capability fallbacks only after the relevant contracts are approved.

## 7. Fuzzing, sanitizers, stress and security

### QA-HARD-01 — No fuzzing infrastructure or maintained corpus
No libFuzzer/AFL++/honggfuzz target, seed corpus, dictionary, coverage-guided job, time budget, crash triage or corpus minimization workflow is present. Select framework per compiler host/toolchain and define which inputs are trusted/untrusted before adding targets.

### QA-HARD-02 — No sanitizer CI configuration
No AddressSanitizer, UndefinedBehaviorSanitizer, MemorySanitizer, ThreadSanitizer or platform-specific sanitizer build is configured. Applicability differs by compiler, platform and runtime. In particular, do not claim sanitizer support on MSVC merely because an equivalent Clang/GCC mode exists; define a supported host matrix first.

### QA-HARD-03 — No explicit static-analysis or security scanning policy
The current workflows do not configure dependency scanning, CodeQL, secret scanning, SAST or vulnerability reporting. This audit does not prescribe a product or claim a security defect. Threat model, severity policy and reporting owner remain open.

### QA-HARD-04 — No adversarial artifact/parser validation suite
No Cyrastra object/metadata parser or linker-input validation exists. When introduced, fuzz and boundary tests should cover integer overflow, section/symbol/relocation bounds, malformed metadata, path traversal, decompression limits, archive bombs and cache poisoning. These are future requirements, not present code vulnerabilities established by this audit.

### QA-HARD-05 — No concurrency stress/race tests
The current implementation is intentionally single-session/simple and does not provide same-session concurrency contracts. No race detector or stress test should imply concurrent mutation is supported. First approve concurrency semantics and API boundaries; then test only the promised concurrency model.

### QA-HARD-06 — No resource-exhaustion and cancellation test harness
No configurable memory/CPU/input limits, cancellation injection or deterministic fault-injection harness is present. Parser/optimizer/runtime resource policies must be specified before tests can assert bounded behavior.

## 8. Benchmark and performance evidence

### QA-PERF-01 — No benchmark suite or baseline
No benchmark target, stable workload corpus, baseline storage or regression threshold is present. The project is performance-first, but current C++ support test results provide no performance evidence about Cyrastra compilation or generated programs.

### QA-PERF-02 — Separate compiler throughput from generated-code performance
Future benchmarks must separately measure frontend/IR/compiler wall time, memory/peak allocation, incremental rebuild cost, generated binary size and runtime workload performance. Smart Passing and optimization claims require matched semantics and correctness gates before performance comparisons.

### QA-PERF-03 — Pin benchmark environment and avoid noisy gates
Record compiler revision, optimization mode, target CPU/features, OS, toolchain, input corpus, warm/cold state and repetitions. Use statistical comparison and broad regression thresholds; do not fail CI on noisy microbenchmarks until variance and baseline maintenance are understood.

## 9. Release and artifact evidence

### QA-REL-01 — No compiler release pipeline
No source compiler exists, and no release packaging/signing workflow is present. Stage 0 build output is a CI artifact of the current infrastructure, not a distributable Cyrastra compiler release.

### QA-REL-02 — No end-to-end artifact provenance chain
LLVM input archive identity is checked, but no complete chain records Cyrastra source revision → build configuration → dependency lock → compiler build ID → generated object/EXE → target/ABI metadata → conformance evidence → release manifest.

### QA-REL-03 — No cross-target release matrix
Only Windows x64 Stage 0 host CI is established. Linux/macOS portability, cross-compilation, deployment baseline and target support must be claimed only when separately built and tested.

### QA-REL-04 — No package integrity/signing/trust-root policy
No release signing, key lifecycle, revocation, publisher identity or attestation verification policy for Cyrastra artifacts is implemented. Keep integrity, provenance and publisher authenticity as separate claims.

## 10. Prioritized remediation sequence

| Priority | Work | Prerequisite | Safe timing |
|---|---|---|---|
| P0 | Preserve current Stage 0 unit/CLI/LLVM smoke suite and exact evidence scope | Current | Ongoing |
| P0 | Finalize source authorities and Gate A/B before positive source conformance corpus | AUTH-01, GA-05, Gate A/B | Before frontend implementation |
| P0 | Approve conformance fixture/oracle ownership and diagnostic/source provenance requirements | CYR-DOC-0009/0016/0087 owner review | Before lexer/parser |
| P1 | Add CMake option matrix, CTest labels and bounded test timeouts | CI design and expected durations | Before test suite expansion |
| P1 | Define static analysis and sanitizer host/target matrix | Toolchain support policy | Alongside frontend implementation |
| P1 | Add fuzzing framework, corpus and triage process for each approved parser/verifier boundary | Parser/verifier implementation and limits | With each parser/verifier |
| P1 | Add end-to-end source→object→EXE→run tests | Frontend, IR, ABI, linker, runtime | First executable milestone |
| P1 | Add differential/property testing for approved semantic subset and optimizer transforms | Independent oracle and semantic contracts | With semantic implementation/optimization |
| P1 | Add ABI interop and cross-target matrix | ABI/FFI authorities | Before claiming ABI/host support |
| P2 | Add benchmark suite and controlled baselines | Stable correct workloads | After correctness oracles |
| P2 | Add artifact manifest/provenance/signing policy | Release/distribution owner decisions | Before public release |

## 11. Gate and implementation implications

- This audit does not close or modify AUTH-01, Gate A, Gate B, GA-01…GA-16 or any Gate B decision.
- No positive Cyrastra source fixture is authorized by this audit.
- No Lexer/Parser, semantic analyzer, Cyrastra IR, verifier, optimizer, backend, Runtime, Standard Library or QA package is authorized by this audit.
- Stage 0 C++ infrastructure remains distinct from the eventual source compiler.
- Current Stage 0 test count is evidence of infrastructure behavior only; it is not a compiler correctness percentage.
- Windows x64 CI is evidence for the current host/toolchain path only; it does not establish cross-host portability.
- Performance-first claims require later correctness-gated measurements; no benchmark claim is made here.
- `main` is not changed.

## 12. Changelog

- **2026-12-23:** Added QA-CI-01…QA-CI-16, QA-LANG-01…QA-LANG-08, QA-HARD-01…QA-HARD-06, QA-PERF-01…QA-PERF-03 and QA-REL-01…QA-REL-04. Counted the current 56 GoogleTest cases plus two CLI and one LLVM C++ link-smoke case (59 CTest total); separated hand-authored LLVM IR COFF evidence from Cyrastra compiler evidence; audited workflow scope, dependency pinning, missing conformance/fuzz/sanitizer/static-analysis/benchmark/release layers. No production code, source rule, owner decision or gate status changed.


## 13. Implementation follow-up — CTest labels

**2026-12-23:** Added CTest labels without changing test behavior:
- GoogleTest-discovered cases: `unit`;
- driver help and argument-rejection cases: `cli`;
- LLVM C++ API link smoke: `toolchain;llvm-link`.

This is a low-risk Stage 0 harness improvement. It does not create missing compiler tests or imply language conformance. Stage 0 CI must execute on the resulting code commit before the change is considered verified.

## 14. CMake test-option matrix implementation — 2026-12-23

Added `tests/cmake/verify-test-options.ps1` and wired it into Stage 0 CI. It configures all three disabled combinations of `CYRASTRA_BUILD_TESTS` and `BUILD_TESTING`, verifies that CTest enumerates zero tests, and verifies GoogleTest is not fetched. The main Stage 0 configuration exercises both options enabled and LLVM link smoke enabled. This closes the previous QA-CI-07 configure-matrix gap for test registration and unnecessary dependency fetching. The new workflow run is the required verification; no compiler language behavior changed.

## 15. Windows toolchain inventory follow-up — 2026-12-23

Added `tests/cmake/record-windows-toolchain.ps1` to capture the actual Visual Studio installation/version, MSVC toolset version, compiler/linker banners, installed Windows SDK versions/roots, CMake/CTest, vcpkg version and package inventory in Stage 0 logs. This improves evidence and drift diagnosis without pinning a proposed version or changing the accepted toolchain profile. Verification is pending on the new CI run.

## 16. Resolved CMake configuration identity — 2026-12-23

Added `tests/cmake/record-cmake-configure-identity.ps1` and a Stage 0 step immediately after CMake configure. It reads the generated CMake cache and reports the actual generator instance/platform/toolset, selected Windows SDK cache entry when present, system version, compiler identity/version, toolchain file, vcpkg triplets/manifest mode and LLVM_DIR. This closes the evidence gap between enumerating installed SDKs and observing the SDK selected by CMake. It does not enforce a particular version. Verification is pending.

## 17. CMake configuration inventory parser correction — 2026-12-24

Corrected the CMake cache parser to use explicit delimiter positions and inspect generated compiler/system metadata files. Removed a stale `$LASTEXITCODE` check after the PowerShell script invocation; PowerShell terminating errors still fail the step. The previous failure was limited to the inventory step after successful configure, so no compiler build or CTest result was produced for that run. Verification of the correction is pending.
