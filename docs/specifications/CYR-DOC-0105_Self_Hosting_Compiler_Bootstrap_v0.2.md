<!-- CYR-DOC-0105 | v0.2 | New edition; original v0.1 owner-declared lost -->

# Cyrastra Self-Hosting & Compiler Bootstrap Specification v0.2

- **Canonical ID:** CYR-DOC-0105
- **Version:** 0.2
- **Lifecycle:** Draft / Proposed
- **Source status:** Original v0.1 — Lost — Owner Declared. This v0.2 is a new edition, not a recovered or reconstructed copy.
- **Provenance:** Authored 2026-12-19 from the surviving Stage 0/1/2 summary in master archive v1.2 Part II, the registry/source-verification summaries, and available build, toolchain, frontend, IR, backend, and startup contracts. The independent original v0.1 text is unavailable.
- **Related specifications:** CYR-DOC-0004 Cyrastra IR; CYR-DOC-0007 Build System & Package Management; CYR-DOC-0013 Cross-Platform & ABI; CYR-DOC-0014 Compiler Optimization; CYR-DOC-0064 Build Orchestration & Task Graph; CYR-DOC-0065 Build Reproducibility & Deterministic Compilation; CYR-DOC-0066 Compiler Toolchain Management; CYR-DOC-0067 SDK & Platform Toolchain Integration; CYR-DOC-0085 Frontend Pass Manager & Semantic Pipeline; CYR-DOC-0086 Compiler Context & Compilation Session; CYR-DOC-0088 Frontend–IR Boundary & Lowering; CYR-DOC-0089 IR Core Instruction Set & Value Model; CYR-DOC-0092 IR Optimization Framework & Pass Manager; CYR-DOC-0096 IR Instruction Selection & Machine Code Generation; CYR-DOC-0097 Linker, Symbol Resolution & Binary Linking; CYR-DOC-0098 Executable Format, Runtime Bootstrap & Program Startup.
- **Last updated:** 2026-12-19

> **Status notice:** Self-hosting is a project development goal, not a claim about the current implementation. The Stage 0 implementation language and initial build/test stack are owner-approved; the minimum Stage 1 language subset, bootstrap trust model, comparison policy, complete host matrix, and conformance gates remain Open. This specification does not claim that any bootstrap stage or self-hosted compiler exists.

## 1. Purpose

This specification defines the staged path from an initial compiler implemented with an external language/toolchain to a compiler implementation written in Cyrastra and capable of rebuilding itself.

The bootstrap chain must be reproducible, auditable, and independently testable. A successful self-rebuild alone is not proof of compiler correctness: each stage must satisfy explicit language, artifact, toolchain, and conformance requirements.

The core invariant is:

**Every compiler artifact must be attributable to its source revision, compiler stage, target, configuration, dependencies, and toolchain; every stage transition must be validated before the resulting compiler is trusted for the next stage.**

## 2. Scope and non-goals

### 2.1 In scope

- Stage 0, Stage 1, and Stage 2 responsibilities.
- Host/target distinction and cross-compilation context.
- Bootstrap build graph and cycle prevention.
- Compiler, IR, toolchain, and artifact version provenance.
- Reproducibility and comparison of bootstrap outputs.
- Trust assumptions and independent validation.
- Stage promotion gates, failure handling, and rollback.
- Integration with build orchestration, toolchain management, linker, and executable metadata.
- Conformance evidence required before declaring self-hosting achieved.

### 2.2 Non-goals

This document does not select the Stage 0 implementation language, define the full Cyrastra language subset, redesign the general build system, define all compiler architecture or IR semantics, select LLVM versions or target ABIs, define runtime process startup, or claim a working compiler.

Compiler bootstrap is distinct from Runtime/Process Bootstrap. Runtime startup and executable initialization remain owned by CYR-DOC-0044 and CYR-DOC-0098.

## 3. Terminology

- **Stage 0 (S0):** the initial compiler/toolchain implementation, built using an external language or toolchain, capable of compiling the Cyrastra subset needed for the next stage.
- **Stage 1 (S1):** a compiler implementation whose compiler source is written in Cyrastra and which is built by S0.
- **Stage 2 (S2):** a compiler built by S1 from the Cyrastra compiler source; it demonstrates that the Cyrastra implementation can compile itself.
- **Bootstrap chain:** the explicit sequence of source, compiler, toolchain, and artifact dependencies used to produce a compiler stage.
- **Bootstrap root:** the initial compiler/toolchain and its declared trust assumptions.
- **Host:** the platform on which a compiler executable runs.
- **Target:** the platform for which the compiler emits code.
- **Stage artifact:** compiler executable and associated metadata produced by one bootstrap stage.
- **Bootstrap comparison:** comparison of outputs from adjacent stages under a declared equivalence/reproducibility policy.
- **Stage promotion:** acceptance of a compiler artifact as the input compiler for the next stage or release process.

## 4. Bootstrap stages

### 4.1 Stage 0 — External implementation

S0 is implemented using an external language and/or toolchain. It supplies the minimum working Cyrastra compiler pipeline needed to compile the S1 compiler source.

S0 is a bootstrap mechanism, not the final language implementation. Its language, architecture, dependency set, supported target matrix, and minimum compiler feature set are Open.

S0 must identify its own source revision, build toolchain, dependencies, target, configuration, and output artifact. It must not conceal host tools or undeclared environment dependencies.

### 4.2 Stage 1 — Cyrastra implementation built by Stage 0

S1 is compiler source written in Cyrastra and compiled by S0.

The S1 source subset and required standard-library/runtime facilities must be explicitly enumerated before implementation. Features unavailable in S0 cannot be assumed to compile themselves.

S1 must produce a compiler artifact with recorded source and toolchain provenance. Its output is eligible for Stage 2 only after S1-specific compiler tests, language conformance tests, and artifact validation pass.

### 4.3 Stage 2 — Self-rebuild

S1 compiles the same declared S1 compiler source to produce S2. S2 must then be capable of compiling the same source again, subject to the selected bootstrap policy.

The project must define how S1 and S2 outputs are compared. Byte-for-byte equality may be required under a strict reproducibility mode, but semantic/compiler-output equivalence and artifact-byte reproducibility are separate properties.

A stable self-rebuild is necessary evidence of self-hosting, but is not sufficient evidence of compiler correctness. Independent tests and trust checks remain mandatory.

### 4.4 Later stages

Future stages (S3 and beyond) may be used for repeated bootstrap verification, release certification, or independent rebuild strategies. Their necessity and acceptance policy remain Open. This document does not mandate an unbounded stage chain.

## 5. Host, target, and cross-compilation

A bootstrap stage must distinguish:
- the host on which the compiler executable runs;
- the target for which that compiler emits code;
- the build host/toolchain used to create the compiler executable;
- the target ABI, SDK, sysroot, linker, and backend used for generated programs.

A native build must not be assumed equivalent to a cross build. Each artifact and comparison must identify its host/target pair and target configuration.

Cross-compiling S1 or S2 requires an explicit statement of which stage runs on the build host and which target the resulting compiler supports. The stage graph must not confuse the host compiler with the target compiler being produced.

## 6. Bootstrap dependency graph

The bootstrap process is a directed dependency graph. Each node represents a source input, tool, generated artifact, compiler stage, or verification result. Each edge must declare the dependency and version/identity relationship.

The graph must:
- have a known root for each bootstrap run;
- prevent undeclared cycles;
- distinguish build-time tools from target runtime dependencies;
- distinguish generated files from checked-in source;
- record compiler, IR, backend, linker, SDK, and sysroot identities where relevant;
- invalidate downstream artifacts when an input dependency changes;
- permit clean rebuilds without relying on hidden outputs from prior stages.

A cycle is permitted only when it is an explicitly defined bootstrap transition with a known already-built compiler artifact. An ordinary dependency cycle must not be mistaken for self-hosting.

## 7. Compiler source and language-subset gates

The minimum Cyrastra subset required to implement S1 is Open. It must be defined as a traceable feature set, not as an informal claim that “most of the language” is supported.

The subset may depend on:
- modules and imports;
- functions, control flow, and data types;
- generics and traits;
- ownership, borrowing, and Drop;
- collections and required standard-library facilities;
- diagnostics and error handling;
- compiler data structures and memory management;
- async/runtime facilities, if required by the compiler implementation.

No feature is automatically required merely because it exists in the language design. Each dependency must be justified by the S1 source architecture.

The S0 compiler must either support the declared subset or reject unsupported constructs deterministically with attributable diagnostics. Unsupported language features cannot be silently miscompiled to make S1 build.

## 8. IR and compiler-stage compatibility

Compiler stages must identify the Cyrastra IR contract and version they produce and consume.

- A compiler must not silently consume an incompatible IR version.
- Any persisted IR or cached intermediate artifact must include the compatibility identity required by the owning IR/build specifications.
- Frontend and IR semantics remain backend-independent.
- LLVM is the selected first backend, but LLVM-specific behavior must not become the source of Cyrastra language semantics.
- A change to IR schema, semantic interpretation, target ABI, or code-generation assumptions must invalidate affected stage artifacts and comparison baselines.

The exact IR versioning and compatibility policy is Open and must be reconciled with CYR-DOC-0004, 0088, 0089, and the backend contracts.

## 9. Toolchain identity and provenance

A bootstrap artifact must be traceable to, as applicable:
- compiler source revision and source-tree identity;
- bootstrap stage and parent compiler artifact identity;
- host and target identities;
- compiler build flags and language edition;
- compiler and IR schema versions;
- LLVM/backend version and configuration;
- linker, assembler, SDK, sysroot, and platform headers/libraries;
- build-system and orchestration versions;
- declared environment inputs;
- generated source and dependency fingerprints;
- test/conformance results and their versions.

A label such as “latest LLVM” or “system compiler” is not a reproducible toolchain identity. Resolved versions and relevant artifact identities must be captured.

## 10. Reproducibility and bootstrap comparison

The project must distinguish at least three comparison questions:

1. **Semantic/compiler equivalence:** do adjacent-stage compilers accept and reject the same supported programs and produce equivalent Cyrastra behavior under the defined test model?
2. **IR/output equivalence:** do they produce equivalent logical IR or other normalized compiler outputs for the same declared inputs?
3. **Artifact reproducibility:** do they produce byte-identical compiler artifacts under a defined reproducible-build environment?

These properties are related but not interchangeable. Normalization may remove only fields explicitly declared non-semantic. It must not hide differences in compiler behavior, semantic facts, target ABI, or generated code.

Comparison policy, allowed nondeterminism, debug metadata, timestamps, absolute paths, randomized identifiers, and artifact signatures remain Open and must be reconciled with CYR-DOC-0065.

## 11. Bootstrap trust and independent validation

The project must declare what is trusted at each stage. The initial S0 compiler and its toolchain form part of the bootstrap root; later stages cannot retroactively make an untrusted root trustworthy merely by reproducing its output.

Required evidence should include:
- compiler conformance tests for the declared subset;
- regression tests and known-defect policy;
- IR and backend verifier results;
- stage-to-stage comparison results;
- dependency and toolchain provenance;
- clean rebuild evidence;
- integrity checks for downloaded or generated toolchain artifacts.

Independent rebuilds, diverse double compilation, signed attestations, hermetic build environments, and external verification may strengthen trust. Which techniques are mandatory, feasible, and supported remains Open; none is silently selected here.

## 12. Stage promotion gates

A stage may be promoted only after all applicable gates pass.

| Gate | Required evidence |
|---|---|
| Source integrity | Declared source revision and dependency identity |
| Toolchain integrity | Resolved host tools, backend, linker, SDK/sysroot and versions |
| Build graph validity | No undeclared dependency cycle or hidden prior-stage artifact |
| Language subset | Required features supported and unsupported cases rejected |
| Compiler conformance | Required positive, negative, regression, and diagnostic tests |
| IR/backend validity | Verifier and backend conformance evidence for the selected target |
| Reproducibility | Results meet the declared reproducibility level |
| Bootstrap comparison | Adjacent-stage comparison meets the declared policy |
| Artifact integrity | Produced compiler artifact is identifiable and verifiable |
| Promotion decision | Explicit accepted/rejected result with evidence and responsible owner |

A failed gate blocks promotion. A partial build is not a successful stage.

## 13. Failure, recovery, and rollback

Failure classes must distinguish source/compiler defect, unsupported language feature, toolchain failure, incompatible IR, target/ABI mismatch, non-reproducible output, failed stage comparison, invalid artifact, and verification infrastructure failure.

Recovery must:
- preserve the failed stage's logs, inputs, and provenance;
- avoid publishing a failed artifact as a valid compiler;
- permit rebuilding from a known-good stage and dependency set;
- invalidate dependent stage artifacts after relevant source/toolchain changes;
- record the reason for retry or rollback;
- avoid silently changing the comparison policy to make a failed bootstrap pass.

Exact retention, retry, and rollback policy remains Open and belongs partly to build orchestration.

## 14. Build system and user-facing artifacts

The bootstrap workflow should integrate with the canonical Cyrastra build configuration and task graph rather than introduce a second independent build system.

Stage artifacts and intermediate outputs should be kept separate from ordinary user-facing program artifacts. The normal project build should expose the intended primary compiler/program outputs; bootstrap intermediates, fingerprints, logs, and caches belong to the compiler/build system's internal artifact area under an explicit retention policy.

Exact directory names, CLI commands, cache layout, and cleanup policy remain owned by the build/package specifications.

## 15. Runtime bootstrap boundary

Compiler bootstrap creates compiler executables. Runtime bootstrap initializes a compiled Cyrastra program when it starts.

The two processes may share toolchain, ABI, artifact, and lifecycle dependencies, but they are not the same contract:
- compiler bootstrap is owned by this document;
- executable format/linking is owned by CYR-DOC-0097 and related artifact contracts;
- program entry, Runtime initialization, main/async main, and shutdown are owned by CYR-DOC-0044/0098.

A successful compiler self-rebuild does not prove that the generated program's Runtime bootstrap is correct.

## 16. Conformance requirements

A future executable bootstrap suite should cover:
- S0 compiling the declared S1 subset;
- unsupported feature rejection and diagnostics;
- S1 compiler conformance on a representative positive/negative corpus;
- S1 compiling the declared compiler source;
- S1 producing S2 and S2 rebuilding the same source;
- stage-to-stage semantic and IR/output comparison;
- strict artifact reproducibility where enabled;
- host/target separation and selected cross-compilation cases;
- toolchain/version/IR mismatch rejection;
- dependency changes invalidating affected artifacts;
- clean build versus incremental build equivalence;
- failed gate blocking stage promotion;
- runtime process bootstrap tested separately from compiler bootstrap.

CYR-DOC-0087 owns the general compiler conformance infrastructure. CYR-DOC-0064/0065 own general build orchestration and reproducibility. This document defines bootstrap-specific test obligations.

## 17. Open decisions

All decisions remain Open:

- **SH-001 — Accepted (2026-12-22):** Stage 0 implementation language is C++20. Primary build system is CMake; test orchestration is CTest with GoogleTest. Exact tool versions are tracked in the Stage 0 ADR and build configuration.
- **SH-002:** Minimum Cyrastra language subset required for Stage 1.
- **SH-003:** S0 compiler architecture and which frontend/backend components it implements.
- **SH-004 — Accepted (2026-12-22):** S0 uses LLVM in-process through the LLVM C++ API, isolated behind the backend adapter. The exact LLVM release/library integration remains subject to pinned dependency and CI verification.
- **SH-005 — Partially accepted (2026-12-22):** Windows x86-64 is the first verified Stage 0 host CI baseline. This does not close the complete supported host matrix or imply that emitted target and host support are identical.
- **SH-006:** Exact Stage 1 source organization and compiler self-hosting boundary.
- **SH-007:** Stage 2 and later-stage bootstrap sequence.
- **SH-008:** Compiler source, generated source, and dependency policy.
- **SH-009:** Cyrastra IR versioning and backward/forward compatibility rules.
- **SH-010:** Compiler executable artifact format and metadata requirements.
- **SH-011:** Bootstrap trust root and trusted external toolchain policy.
- **SH-012:** Whether independent rebuild or diverse double compilation is required.
- **SH-013:** Semantic versus IR versus byte-for-byte comparison policy.
- **SH-014:** Normalization rules for nondeterministic build metadata.
- **SH-015:** Reproducibility levels and required gates by release/stage.
- **SH-016:** Toolchain pinning, acquisition, integrity, and update policy.
- **SH-017:** Host/target cross-compilation and Canadian-cross requirements.
- **SH-018:** Cache/fingerprint schema and invalidation rules for stage artifacts.
- **SH-019:** Stage promotion owner, evidence format, and release approval.
- **SH-020:** Failure retention, retry, rollback, and recovery policy.
- **SH-021:** Bootstrap conformance corpus and supported target matrix.
- **SH-022:** Compiler implementation dependency on Runtime/standard-library facilities.
- **SH-023:** Separation of compiler bootstrap from runtime/process startup in CLI and build orchestration.
- **SH-024:** Artifact attestation, signatures, and long-term provenance retention.

## 18. Cross-specification review — 2026-12-19

### 18.1 Evidence reviewed

- Master archive v1.2 Part II: surviving Stage 0/1/2 summary.
- CYR-DOC-0085 v0.2 — Frontend Pass Manager & Semantic Pipeline.
- CYR-DOC-0086 v0.2 — Compiler Context, Compilation Session & Multi-Project Compilation.
- CYR-DOC-0088 v0.2 — Frontend–IR Boundary & Lowering Contract.
- CYR-DOC-0089 v0.2 — IR Core Instruction Set & Value Model.
- CYR-DOC-0096 v0.2 — IR Instruction Selection & Machine Code Generation.
- Available registry/source-verification summaries for CYR-DOC-0064/0065/0066/0067/0097/0098.

### 18.2 Findings

- **CF-0105-01 — Stage progression:** consistent with the surviving Stage 0/1/2 summary; no Stage 0 language is selected.
- **CF-0105-02 — Frontend and IR:** consistent with CYR-DOC-0085/0088/0089; bootstrap does not redefine semantic or IR contracts.
- **CF-0105-03 — Toolchain and reproducibility:** compatible with the responsibilities summarized for CYR-DOC-0064/0065/0066/0067; full source contracts remain Unverified.
- **CF-0105-04 — Backend:** consistent with CYR-DOC-0096; LLVM remains a backend dependency, not language semantics.
- **CF-0105-05 — Runtime startup:** compiler bootstrap is distinct from CYR-DOC-0044/0098 process/runtime bootstrap.

**Result:** no direct contradiction was identified in available material. This is provisional consistency only, not a full compatibility proof.

### 18.3 Gaps and dependencies

- **GAP-0105-01:** CYR-DOC-0064/0065/0066/0067 are Unverified; full build graph, reproducibility, toolchain, and SDK contracts must be reconciled.
- **GAP-0105-02:** CYR-DOC-0004/0007/0013/0014 remain source-level dependencies for IR, build, target, and optimization behavior.
- **GAP-0105-03:** CYR-DOC-0097/0098 and CYR-DOC-0044 remain separate artifact/runtime-startup authorities and require source reconciliation.
- **GAP-0105-04:** Stage 0 language, Stage 1 feature subset, and trust/comparison policies remain Open.
- **GAP-0105-05:** No compiler stage, bootstrap chain, executable compiler, or passing bootstrap test is established.

## 19. Readiness criteria

Ready for owner review when the Stage 0/1/2 capability boundaries, language subset, bootstrap graph, trust root, comparison policy, toolchain identity, IR compatibility, stage gates, and failure/rollback policy are explicit and reconciled with their source specifications.

Self-hosting may be declared achieved only after an implemented S0→S1→S2 chain, reproducible provenance, required conformance gates, and owner-approved bootstrap evidence exist. A document or successful single self-build is insufficient.

## 20. Changelog and recovery record

### v0.2 — 2026-12-19

- Created a new edition because original v0.1 is Lost — Owner Declared.
- Formalized Stage 0/1/2, host/target separation, bootstrap dependency graph, language subset gates, IR/toolchain provenance, reproducibility/comparison, trust, stage promotion, failure recovery, and runtime-bootstrap boundaries.
- Added SH-001…SH-024 as Open decisions.
- Added provisional cross-specification review and source-verification gaps.
- No compiler implementation, bootstrap chain, or passing tests are claimed.


## 21. Stage 0 host-language and build-stack proposal — 2026-12-22

See `ADR_Stage_0_Implementation_Language_and_Build_System_Proposal_2026-12-22.md`. It recommends C++20 as the Stage 0 host language, CMake as the single primary build system, LLVM C++ libraries behind a narrow backend adapter, and CTest/GoogleTest for test orchestration/unit testing. Windows x86-64 is recommended as the first verified host CI baseline, while host-platform support remains distinct from the already accepted Windows x86-64 emitted target.

This proposal is not an approval. **SH-001 (Stage 0 implementation language), SH-004 (direct LLVM integration strategy), and the relevant SH-005 host-support decision remain Open.** The exact LLVM release/library-link compatibility, MSVC minimum, CMake minimum, test framework pin, dependency acquisition and bootstrap trust policy also require verification and owner decisions. No C++ source tree, CMake build, LLVM C++ library link or compiler executable is claimed to exist.


## 22. Owner approval — Stage 0 host stack — 2026-12-22

The owner approved the Stage 0 recommendation: C++20, CMake as the single primary build system, LLVM C++ API behind a narrow backend adapter, CTest + GoogleTest, and Windows x86-64 as the first verified host CI baseline. The E1 build/test skeleton is authorized. SH-001 and SH-004 are Accepted; SH-005 is only partially accepted for the initial CI baseline. SH-011 bootstrap trust root remains Open. Gate A and Gate B remain Open. This approval does not authorize concrete Cyrastra grammar, type, IR, ABI, runtime, or executable-linking decisions.
