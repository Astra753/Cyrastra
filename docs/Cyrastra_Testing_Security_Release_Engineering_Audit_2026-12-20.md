# Cyrastra — Testing, Security & Release Engineering Audit

**Date:** 2026-12-20  
**Status:** Audit working document; not a normative specification or approved policy.

## 1. Evidence limits

Reviewed the current checkpoint Registry, Source Verification Matrix, master archive and integrated dependency audits. The source documents listed below remain Unverified unless otherwise stated. Archive summaries and draft sections establish intended scope, not full original-source recovery, implementation, executable tests or release readiness.

The reviewed repository snapshot contains project documentation and proposed specifications. It does not establish a working compiler/runtime, executable conformance corpus, sanitizer integration, fuzzing infrastructure, CI pipeline, signed release artifacts or production release process.

## 2. Source inventory

| Canonical ID | Area | Source status |
|---|---|---|
| 0008 | Diagnostics & Error Handling | Unverified |
| 0009 | Testing & Quality Assurance | Unverified |
| 0010 | Debugger & Profiling | Unverified |
| 0012 | Security & Safety | Unverified |
| 0016 | Compiler Validation & Testing Infrastructure | Unverified |
| 0049 | Memory Safety & Runtime Verification | Unverified |
| 0052 | Memory Testing & Sanitizer Integration | Unverified; legacy ID collision |
| 0053 | Runtime Diagnostics & Crash Reporting | Unverified |
| 0054 | Logging & Observability | Unverified |
| 0055 | Configuration & Environment Management | Unverified |
| 0059 | Incremental Compilation & Build Cache | Unverified |
| 0060 | Linker & Binary Artifact Model | Unverified |
| 0087 | Frontend Pipeline Conformance & Verification | v0.1 Lost — Owner Declared; v0.2 Draft / Proposed |

The archive overview describes compiler/runtime diagnostics, crash reporting, structured logging, metrics, tracing, configuration, debugger/profiler, IDE/LSP, security, conformance tests, sanitizers and fuzzing. This is a scope inventory, not evidence that these systems exist.

## 3. Testing and conformance architecture

Testing must be designed as a cross-cutting contract before implementation. A single end-to-end “compiler works” test is insufficient.

### 3.1 Test layers

1. Lexing and grammar: accepted/rejected syntax, precedence, recovery, diagnostics and AST shape.
2. Semantic analysis: inference, trait/coherence, overload/conversion ranking, ownership and borrow-check outcomes.
3. Lowering: evaluation order, types, ownership/Drop obligations, effects, source provenance and control-flow preservation.
4. IR verification: structural invariants, type correctness, CFG edges, memory operations, provenance/evidence validity and cleanup obligations.
5. Optimization: semantic equivalence, transformation legality, analysis preservation/invalidation, deterministic output and fallback.
6. ABI/backend: layout, calling convention, target features, FFI signatures, symbol/relocation behavior and artifact validation.
7. Runtime: startup/shutdown, allocation, GC roots, panic/error boundaries, cancellation, synchronization, FFI attachment and cleanup.
8. Toolchain: dependency graph, incremental invalidation, cache correctness, reproducibility, linker and loader validation.
9. Library/platform: public API behavior, OS-resource ownership, capability fallbacks and cross-platform conformance.
10. Release: package contents, metadata, integrity, signatures if policy requires them, provenance and compatibility.

### 3.2 Test classes

- Positive and negative conformance fixtures.
- Versioned AST, typed-AST, IR and diagnostic snapshots.
- Property-based and differential tests for semantic invariants.
- Fuzzing of lexer/parser, type/trait resolution, IR verifier, object/metadata parsers and linker inputs.
- Regression tests for every fixed defect.
- Stress/concurrency tests for races, cancellation, shutdown and unload.
- ABI interoperability tests against independently compiled foreign callers/callees.
- Reproducibility tests across clean builds and controlled toolchains.
- Performance benchmarks with pinned inputs, targets and toolchain identities. Benchmarks do not substitute for correctness evidence.

### 3.3 Test oracle and evidence

Every fixture needs an explicit oracle: expected acceptance/rejection, diagnostics, semantic result, IR invariant or artifact property. “Compilation succeeded” alone is not an adequate oracle.

Record compiler revision/build identity, target and toolchain/SDK versions, corpus revision, fixture identity, build mode, runtime/ABI versions, expected/observed outcome and reproducible failure artifacts.

A test passing on one target does not establish cross-target conformance. A sanitizer run does not establish complete memory safety. Fuzzing without corpus, coverage and failure triage does not establish compiler correctness.

## 4. Security trust boundaries

### 4.1 Inputs and artifacts

Threat surfaces include source files, package manifests/lockfiles, dependency archives, object files, linker inputs, binary metadata, debug sidecars, plugin manifests, module paths, caches and build scripts/toolchain components.

Required validation categories:
- bounded parsing and overflow-safe size/offset calculations;
- path normalization and traversal resistance;
- dependency identity and integrity validation;
- target/ABI/runtime-feature compatibility before execution;
- symbol, relocation and section bounds validation;
- cache-key isolation and untrusted cache-entry handling;
- explicit policy for executable build hooks and generated code;
- provenance and integrity checks for distributed artifacts.

A content hash detects a mismatch against an expected digest; it does not by itself prove publisher identity or trustworthy origin.

### 4.2 Code execution and isolation

- Safe language guarantees must not be extended to unsafe code, FFI or native code without explicit contracts.
- Native in-process plugins execute with process privileges and are not automatically sandboxed.
- Untrusted plugins require a separately defined isolation boundary, such as a sandbox or separate process with constrained IPC/capabilities; exact mechanism remains open.
- WASM isolation depends on host imports, resource limits and host API policy; it is not automatically equivalent to a complete security boundary.
- Package installation, build scripts and toolchain components are code-execution surfaces and need an explicit trust policy.

### 4.3 Signing and release trust

The archive mentions integrity metadata and possible SHA-256/SHA-512 hashes and digital signatures. It distinguishes integrity from authorship. No accepted signing format, key lifecycle, trust root, revocation process, reproducible provenance attestation or release authorization policy is established.

## 5. Release engineering dependencies

A release artifact should be traceable through:

Source Revision → Build Configuration → Toolchain/SDK Identity → Dependency Lock → Build ID → Artifact ID → Target/ABI Metadata → Test Evidence → Release Manifest.

Release checks should verify source revision and declared inputs; exact compiler/linker/LLVM/SDK versions; target/ABI/runtime requirements; locked dependency identities; artifact metadata and debug-symbol association; test evidence for claimed targets/features; package contents; integrity/signature verification under an approved policy; and upgrade/rollback behavior.

Do not claim reproducible builds until repeated clean builds produce the defined equivalent outputs under a documented environment. Do not claim supply-chain security merely because a lockfile or hash exists.

## 6. Cross-cutting dependency findings

| ID | Finding | Dependencies | Priority |
|---|---|---|---|
| TQ-AUD-01 | Conformance suite and test-oracle model must be defined before implementation gates. | 0009, 0016, 0087, G0–G8 | P0 |
| TQ-AUD-02 | Source semantics need positive/negative fixtures for grammar, types, ownership, traits and control flow. | 0002, 0003, 0025–0027, 0087 | P0 |
| TQ-AUD-03 | Lowering/IR/optimizer need semantic-preservation and verifier tests, including exceptional and suspension paths. | 0088–0093, 0074, 0087 | P0 |
| TQ-AUD-04 | ABI/layout/backend require target-specific conformance and foreign interoperability tests. | 0076, 0075, 0094–0097 | P0 |
| TQ-AUD-05 | Runtime tests must cover roots, Drop, cancellation, shutdown, external threads and callback quiescence. | 0041, 0043, 0050–0053, CON/FFI audits | P0 |
| TQ-AUD-06 | Fuzzing and malformed-input tests must cover parsers, IR verifier, linker and artifact metadata. | 0009, 0016, 0052, 0060, 0097–0100 | P0 |
| TQ-AUD-07 | Sanitizer applicability and limits must be documented per target/backend/runtime configuration. | 0049, 0052, 0050, 0051 | P1 |
| TQ-AUD-08 | Security threat model must cover packages, build execution, artifacts, plugins, FFI and caches. | 0012, 0059–0062, 0064–0067 | P0 |
| TQ-AUD-09 | Artifact integrity, signing, publisher identity and trust-root lifecycle are not selected. | 0060, 0098–0100, 0012 | P1 |
| TQ-AUD-10 | Reproducible build and release provenance need a controlled toolchain/dependency environment. | 0059, 0064–0067, 0097–0099, 0105 | P1 |
| TQ-AUD-11 | Diagnostics/source provenance must be stable across compiler stages and represented in test oracles. | 0008, 0084–0096, 0053 | P0 |
| TQ-AUD-12 | Release claims must be scoped to tested target/ABI/features; no implied support beyond evidence. | 0009, 0016, 0013, 0067 | P0 |
| TQ-AUD-13 | Benchmark infrastructure must separate correctness gates from performance claims. | 0010, 0009, 0092, 0096 | P1 |
| TQ-AUD-14 | Release packaging, configuration and environment validation need explicit security and compatibility tests. | 0055, 0060, 0064, 0065 | P1 |

Priorities are audit scheduling priorities, not accepted architecture decisions.

## 7. Minimum evidence gates for the first executable

For a deliberately bounded first target and language subset, minimum evidence should include:
- documented and approved source/semantic authority for the implemented subset;
- parser and semantic positive/negative fixtures;
- ownership/Drop and control-flow tests for supported constructs;
- typed frontend and lowering preservation tests;
- IR verifier with negative malformed-IR tests;
- deterministic backend/ABI tests for the chosen target;
- runtime startup, exit, diagnostics and resource-cleanup tests;
- object/linker/artifact validation;
- clean-build and incremental-build correctness checks;
- end-to-end source-to-executable regression tests;
- recorded toolchain/target identity and reproducible test instructions.

This is a proposed evidence gate, not a declaration that all listed features are necessary for the first minimal executable. The exact language/runtime subset must be selected first.

## 8. Roadmap implications

1. Move test design and conformance fixtures ahead of implementation, while keeping executable test evidence tied to implementation gates.
2. Make diagnostics and source provenance cross-cutting requirements from lexer/parser through backend/runtime.
3. Introduce a security threat-model gate before package execution, native plugins, FFI exposure and artifact distribution.
4. Split sanitizer, fuzzing, stress, ABI interoperability and reproducibility into distinct evidence categories.
5. Define release claims by exact target/ABI/feature matrix; avoid blanket cross-platform claims.
6. Defer signing/trust-root policy until owners decide distribution and threat model, but keep artifact identity and integrity validation in early toolchain contracts.
7. Keep performance benchmarking separate from correctness and conformance acceptance.

## 9. Unresolved decisions

- Conformance corpus format and fixture-oracle schema.
- Diagnostic stability/versioning and snapshot policy.
- Property/differential/fuzz framework and corpus ownership.
- Sanitizer support matrix and limitations.
- Runtime race/stress strategy and deterministic scheduler hooks.
- ABI test harness and foreign toolchain matrix.
- CI providers, required checks, artifact retention and test reproducibility.
- Threat model, security response and vulnerability disclosure policy.
- Package/build-script execution policy and cache trust model.
- Native plugin permissions and untrusted-code isolation mechanism.
- Artifact signing, key management, trust roots, revocation and provenance attestations.
- Release versioning, compatibility guarantees, rollback and supported target matrix.
- Benchmark baselines and performance regression thresholds.

## 10. Conclusion

The project documentation recognizes the major testing, diagnostics, security and release domains, but reviewed evidence does not establish executable infrastructure or a complete accepted policy. The immediate priority is to make conformance and threat-model requirements explicit at each implementation gate, then build evidence for a narrowly defined target rather than claiming broad readiness.
