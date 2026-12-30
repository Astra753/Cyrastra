<!-- CYR-DOC-0086 | v0.2 | New edition; original v0.1 owner-declared lost -->

# Cyrastra Compiler Context, Compilation Session & Multi-Project Compilation Specification v0.2

- **Canonical ID:** CYR-DOC-0086
- **Legacy ID:** 94113
- **Version:** 0.8
- **Lifecycle:** Draft / Proposed
- **Source status:** Original v0.1 — Lost — Owner Declared. This v0.2 is a new edition, not a recovered or reconstructed copy.
- **Provenance:** Authored 2026-12-19 from the surviving registry summary, Source Verification Matrix, Recovery Plan, master archive integration material, and current frontend/IR contracts. The independent original specification text is unavailable.
- **Related specifications:** CYR-DOC-0007 Package Manager & Build System; CYR-DOC-0008 Diagnostics & Error Handling; CYR-DOC-0011 IDE & Language Server; CYR-DOC-0016 Compiler Validation & Testing Infrastructure; CYR-DOC-0017 Compatibility & Versioning; CYR-DOC-0025 Type Semantics; CYR-DOC-0026 Control Flow & Execution; CYR-DOC-0027 Ownership & Lifetime; CYR-DOC-0083 Place Model & Borrow Checking IR Contract; CYR-DOC-0084 Typed AST & Frontend IR; CYR-DOC-0085 Frontend Pass Manager & Semantic Pipeline; CYR-DOC-0087 Frontend Pipeline Conformance; CYR-DOC-0088 Frontend–IR Boundary & Lowering; CYR-DOC-0092 IR Optimization Framework & Pass Manager.
- **Last updated:** 2026-12-30

> **Status notice:** This document proposes compiler-context and compilation-session contracts. It does not claim that a compiler server, incremental compilation engine, project graph, shared cache, or multi-project scheduler is implemented. All newly introduced rules remain Draft / Proposed until reviewed and accepted.

## 1. Purpose

This specification defines the identity, lifetime, ownership, isolation, and coordination model for compiler contexts and compilation sessions.

The central invariant is:

**Every compilation result and reusable fact must be attributable to an explicit source/configuration snapshot and a compatible compiler context; state from one incompatible session or project must never leak into another.**

The specification provides the coordination layer used by frontend passes, IR passes, diagnostics, incremental compilation, IDE services, and multi-project builds. It does not own language semantics or the internal representation of AST, Frontend IR, or Cyrastra IR.

## 2. Scope and non-goals

### 2.1 In scope

- Compiler process/context versus compilation-session responsibilities.
- Session and snapshot identity.
- Compilation-unit identity and project/workspace relationships.
- Configuration and target context.
- Ownership and lifetime of session-local and reusable state.
- Dependency tracking and invalidation boundaries.
- Incremental compilation and cache validity.
- Multi-project isolation and shared dependency reuse.
- Parallel work scheduling boundaries and cancellation.
- Diagnostics, artifacts, failure states, and reproducibility.
- Integration with frontend and IR pass managers.

### 2.2 Explicit non-goals

This document does not finalize:
- package resolution, dependency version selection, or build graph semantics;
- source-language module/import semantics;
- AST, Typed AST, Frontend IR, Cyrastra IR, or opcode schemas;
- semantic analysis, type, ownership, borrow, Drop, or CFG rules;
- the internal cache database format or distributed cache protocol;
- a concrete thread pool, executor, or operating-system process model;
- command-line UX, IDE protocol, daemon transport, or public compiler API;
- exact build artifact layout or linker behavior;
- a requirement that every compilation task create a new OS thread.

Those concerns remain with their designated specifications and implementations.

## 3. Terminology

**Compiler Process** — an operating-system process hosting one or more compiler contexts or services.

**Compiler Context** — a bounded environment containing compiler-wide services and immutable or versioned configuration shared by compatible sessions.

**Compilation Session** — a logical operation that compiles a specified set of units under a particular source/configuration snapshot and target context.

**Compilation Unit** — the smallest independently identified compilation input defined by the language/build contracts; its exact granularity remains Open.

**Project** — a build and semantic boundary containing units, configuration, and dependency relationships as defined by the package/build system.

**Workspace** — a collection of related projects presented to compiler tooling; it is not automatically one semantic or cache-isolation domain.

**Snapshot** — an immutable identity for the relevant source contents and configuration inputs used by a compilation operation.

**Dependency Record** — a versioned relationship stating that one result depends on another input, semantic fact, artifact, or configuration item.

**Session Artifact** — a result owned by one session, such as diagnostics, IR, object output, or a query result.

**Reusable Cache Entry** — a result eligible for reuse only when its complete declared dependencies and compatibility conditions match.

## 4. Architectural layers

### 4.1 Compiler process

The process is a hosting and resource boundary. It may host a command-line invocation, a long-lived IDE/compiler service, or multiple logical sessions. Process lifetime does not define semantic identity.

### 4.2 Compiler context

A context provides compatible shared services, such as:
- compiler build/version identity;
- immutable language and target definitions;
- pass and analysis registries;
- diagnostic infrastructure;
- target/toolchain descriptors;
- read-only standard-library or compiler resource indexes;
- cache access services with explicit namespace and validity checks.

Mutable compilation-specific state must not be stored in an unversioned global context field.

### 4.3 Compilation session

A session binds:
- one or more project/unit inputs;
- source and configuration snapshots;
- language/compiler version context;
- target and feature configuration;
- dependency graph revision;
- requested outputs and validation mode;
- cancellation and resource-budget context.

A session owns the mutable state and result publication for that compilation operation.

### 4.4 Session isolation

Two sessions may share immutable data or validated cache entries. They must not share mutable semantic state unless a concurrency-safe, versioned protocol explicitly permits it.

## 5. Identity model

The following identity domains are distinct and must not be substituted for one another:

- Compiler Context ID.
- Compilation Session ID.
- Snapshot ID.
- Project ID.
- Compilation Unit ID.
- Source File ID and source revision.
- Configuration/Target Context ID.
- Dependency Graph Revision.
- Artifact ID.
- Cache Namespace/Entry ID.

A stable path, filename, project display name, or memory address is not by itself a sufficient semantic identity.

Identity allocation, persistence, collision resistance, and cross-process encoding remain Open.

## 6. Snapshot and configuration binding

A session must bind a snapshot that identifies all inputs capable of affecting the requested result.

Depending on the compilation mode, the snapshot may include:
- source contents and source-file identity;
- generated source inputs and their generators/versions;
- project and dependency manifests;
- compiler and language version;
- feature flags and conditional compilation settings;
- target triple, target features, ABI profile, and toolchain identity;
- relevant environment inputs explicitly admitted by the build contract;
- macro/procedural expansion inputs, if supported;
- imported interface/module metadata.

Untracked environmental state must not silently affect reusable results. If an environmental input affects semantics or output, it must be declared or force the result to be non-cacheable.

A session must not combine semantic facts computed against incompatible snapshots.

## 7. Project and compilation-unit model

### 7.1 Project boundary

A project owns its compilation configuration and declared dependency relationships. Exact project identity and manifest semantics are owned by the package/build specification.

### 7.2 Unit boundary

A compilation unit is identified within a project and snapshot. Its exact granularity (file, module, package partition, or another unit) must be defined by language and build contracts.

A unit result must identify the project and snapshot to which it belongs.

### 7.3 Workspace

A workspace may coordinate multiple projects, but workspace membership does not imply shared mutable semantic state or a single unified namespace.

Cross-project references must follow declared dependency/interface contracts.

## 8. Multi-project compilation and isolation

### 8.1 Dependency graph

A multi-project session must bind owner-defined, typed project/package dependency graph revision(s) when those inputs are admitted. This specification does not define package/project node or edge semantics, graph revision encoding, interface selection or cycle legality. CYR-DOC-0007 and CYR-DOC-0063 source verification is currently Unverified; the high-level coordination statement here is not approval of a universal dependency graph.

Graph families must remain distinct: workspace membership, package/project dependencies, source module/imports, build task scheduling, frontend semantic-fact dependencies, IR analysis dependencies, declaration/name resolution and call graph. Their nodes, edges, revision domains, cycle policies and validity authorities are not interchangeable. The owning specifications define each family. A graph revision for one family cannot prove another family's completeness, freshness or acyclicity.

Cycles must be handled according to the owning graph family's explicit rules. This document does not define whether particular project/package/module/build/semantic cycles are legal.

### 8.2 Isolation

Project-local configuration, symbol resolution, diagnostics, generated outputs, and mutable analysis state must remain scoped to their owning project/session unless a declared interface makes them shareable.

A project must not accidentally resolve a dependency using another project's undeclared local configuration or source overlay.

### 8.3 Shared dependencies

Read-only dependency artifacts may be shared if their identity, version, target compatibility, and provenance are validated. Mutable build outputs must have explicit ownership and conflict handling.

### 8.4 Failure isolation

A failure in one project may prevent dependent projects from proceeding, but must not corrupt unrelated project state. The exact policy for independent branches of the project graph is Open.

## 9. Session lifecycle and state machine

A session conceptually moves through:
1. Created.
2. Inputs bound.
3. Dependency graph validated.
4. Work scheduled.
5. Frontend and compilation stages executing.
6. Required validation completed.
7. Outputs staged.
8. Results committed/published, or failed/cancelled.

The implementation may use a different internal state machine, but it must distinguish incomplete, valid, failed, and cancelled results.

A session must not publish partially written artifacts as successful final outputs. Publication should use an atomic or otherwise recoverable commit boundary where the platform permits it.

Exact states, retry semantics, and transactional publication mechanism remain Open.

## 10. Context and session state ownership

### 10.1 Context-owned state

Potential context-owned state includes immutable compiler metadata, pass registries, target descriptions, and thread-safe service handles.

### 10.2 Session-owned state

Session-owned state includes:
- snapshot bindings;
- dependency graph revision;
- mutable frontend/IR work products;
- pass execution state;
- analysis results not independently validated for reuse;
- diagnostics and progress state;
- cancellation token and resource accounting;
- pending output artifacts.

### 10.3 No untracked global mutation

A pass, analysis, or compiler service must not write compilation-specific facts into process-global mutable state without a declared namespace, synchronization, identity, and invalidation contract.

## 11. Incremental compilation and dependency tracking

### 11.1 Reuse principle

A prior result may be reused only when every dependency relevant to that result is unchanged or its validity has been re-established.

A source file remaining at the same path does not prove its contents or semantic dependencies are unchanged.

### 11.2 Dependency records

A reusable result should record dependencies such as:
- source and generated-input revisions;
- imported symbol/interface identities;
- type, trait, generic, and overload resolution inputs;
- project/dependency graph revision;
- compiler/pass/analysis versions;
- language features and configuration;
- target/ABI/toolchain context;
- relevant semantic facts and analysis fingerprints;
- environment inputs explicitly admitted by the build contract.

The exact dependency schema and hashing algorithm remain Open.

### 11.3 Invalidation

Changes to a dependency must invalidate or revalidate all downstream results whose validity depends on it. Unknown dependency impact must be treated conservatively.

The session/cache layer coordinates invalidation but does not replace the detailed fact-dependency contracts of CYR-DOC-0085 and CYR-DOC-0092.

### 11.4 Incremental granularity

The compiler may reuse work at unit, declaration, function, module, project, or other levels only where dependency contracts prove the result is reusable. The chosen granularity is Open.

## 12. Cache architecture and validity

Caches may exist at process, user, workspace, project, or remote scopes. Scope alone does not establish validity.

Each cache entry must carry or resolve:
- entry kind and schema/version;
- producer compiler/pass/analysis version;
- input snapshot/dependency fingerprint;
- target and configuration identity where relevant;
- project and namespace identity;
- dependency records;
- integrity/complete-write state.

A cache hit is a candidate for reuse, not proof of validity. The consumer must validate compatibility before use.

Corrupt, incomplete, stale, or unverifiable entries must be discarded or recomputed. Cache failure must not change program semantics.

Cache eviction policy, persistence format, remote protocol, and security model remain Open.

## 13. Parallel execution and resource ownership

A session may schedule independent compilation tasks concurrently when dependency and mutation boundaries permit it.

The scheduler must ensure:
- each mutable result has a clear owner;
- shared read-only data is safe for concurrent access;
- conflicting writes are serialized or rejected;
- task completion and cancellation are observable;
- diagnostics and artifact publication are associated with the correct session;
- parallel scheduling does not alter semantic results.

This specification does not prescribe one OS thread per task. The executor may use a worker pool, cooperative tasks, processes, or another implementation consistent with the project concurrency model.

Exact scheduler, fairness, priorities, and resource limits remain Open.

## 14. Cancellation, timeout, and failure handling

Cancellation may originate from a user, IDE request supersession, build orchestration, resource limits, or process shutdown.

Cancellation must:
- stop or safely drain work according to the task's cancellation contract;
- prevent incomplete outputs from being published as successful;
- release session-owned resources;
- preserve already committed valid artifacts;
- avoid corrupting shared caches or other sessions.

A cancelled session is distinct from a compilation that completed with source errors.

Timeouts and resource exhaustion must produce explicit session outcomes. Exact cancellation propagation and cleanup semantics remain Open and must align with async/runtime contracts.

## 15. Diagnostics and result attribution

Every diagnostic produced during a session must be attributable to:
- session and snapshot;
- project and compilation unit where applicable;
- source identity/revision and provenance;
- producing phase/pass;
- diagnostic identity and severity;
- partial/failed/cancelled status where relevant.

A diagnostic from an obsolete snapshot must not be presented as if it describes the current source state without explicit stale-result marking.

Diagnostic code taxonomy and rendering are owned by CYR-DOC-0008.

## 16. Artifact staging and publication

Artifacts should be staged under an identity that includes the owning project/session and relevant target/configuration.

Publication must:
- validate that the producing session is still eligible to publish;
- avoid overwriting outputs owned by an incompatible concurrent session;
- distinguish temporary from committed outputs;
- make failure/cancellation cleanup safe;
- preserve provenance linking artifacts to their input snapshot and toolchain.

Exact artifact layout and atomic rename/commit rules belong to build, linker, and deployment specifications.

## 17. Reproducibility and environment

A compilation result should be reproducible from its declared inputs and toolchain context. Any undeclared input that can affect semantic output or artifact bytes undermines reproducibility and cache validity.

The compiler should distinguish semantic reproducibility from byte-for-byte artifact reproducibility. Timestamps, absolute paths, randomized identifiers, environment variables, and external tools require explicit treatment.

## 18. Cross-specification authority map

| Concern | Normative owner | Session/context relationship |
|---|---|---|
| Package/project dependency resolution | CYR-DOC-0007 and build contracts | Supplies validated project graph and dependency versions |
| Diagnostics taxonomy and rendering | CYR-DOC-0008 | Associates diagnostics with session/snapshot/source |
| Language and type semantics | Language specifications, including CYR-DOC-0025 | Must be consistent across all units in a compatible context |
| Ownership, borrow, Place, Move, Drop | CYR-DOC-0027 and CYR-DOC-0083 | Stores/reuses only validated facts with correct snapshot identity |
| Typed AST and Frontend IR | CYR-DOC-0084 | Owns representation; session supplies snapshot scope |
| Frontend stages and fact invalidation | CYR-DOC-0085 | Session supplies dependency and snapshot context |
| Frontend conformance | CYR-DOC-0087 | Tests session isolation, invalidation, and reproducibility |
| Frontend-to-IR lowering | CYR-DOC-0088 | Accepts only compatible checked artifacts |
| IR pass/analysis lifecycle | CYR-DOC-0092 | Uses session-scoped analysis/cache validity |
| IDE/LSP behavior | CYR-DOC-0011 | May supersede sessions and request snapshot-bound queries |
| Build outputs and deployment | CYR-DOC-0007 / CYR-DOC-0018 and linker contracts | Own artifact destination and publication semantics |

This specification coordinates identity and lifecycle; it does not take over semantic authority from these documents.

## 19. Open decisions

Status summary reconciled on 2026-12-30: SESSION-001, SESSION-002, SESSION-007, SESSION-008 and SESSION-009 have accepted conceptual decisions within their explicitly bounded scopes. SESSION-006 has an accepted ICP-1-only project/package graph non-applicability disposition; its general multi-project graph schema, cycle policy and revisioning remain Open. Concrete schemas, allocation/encoding, implementation and conformance remain Open where stated below. All other listed decisions remain Open.

- **SESSION-001:** Conceptual CompilerContextId, CompilationSessionId and SnapshotId meanings Accepted; exact formats, allocation, collision policy, serialization and persistence remain Open.
- **SESSION-002:** ICP-1 one-physical-source-file/one-unit granularity and CompilationUnitId semantics Accepted; allocation/encoding and future multi-file model remain Open.
- **SESSION-003:** Boundary between compiler process, compiler context, daemon, and session.
- **SESSION-004:** Which compiler services are context-owned versus session-owned.
- **SESSION-005:** Project/workspace identity and cross-project namespace rules.
- **SESSION-006:** Project/package graph non-applicability is Accepted within ICP-1 because the profile admits one physical source file, one CompilationUnitId, no imports/modules/packages/cross-unit references and only same-unit direct calls. General workspace/project/package graph schemas, dependency resolution, cycle policy and graph revisioning remain Open.
- **SESSION-007:** SourceFileId/SourceRevision/SourceSnapshotId meanings and source snapshot composition Accepted; concrete schemas, hashing, canonical serialization, rename/move and persistence remain Open.
- **SESSION-008:** TargetContextId semantics and target-only invalidation boundary Accepted; concrete schema, target descriptor canonicalization and reuse implementation remain Open.
- **SESSION-009:** Default-deny environment admission, explicit dependency declaration, secret non-reuse and external-tool provenance semantics Accepted; concrete schema, sandboxing and implementation remain Open.
- **SESSION-010:** Incremental compilation granularity and invalidation algorithm.
- **SESSION-011:** Cache scope hierarchy and namespace isolation.
- **SESSION-012:** Cache entry schema, integrity, and compatibility validation.
- **SESSION-013:** Cross-session and cross-process cache reuse rules.
- **SESSION-014:** Remote/distributed cache protocol and trust model.
- **SESSION-015:** Session state machine and transactional publication mechanism.
- **SESSION-016:** Parallel executor, worker model, fairness, and resource budgets.
- **SESSION-017:** Cancellation propagation, timeout, and cleanup contract.
- **SESSION-018:** Failure isolation and partial success policy for multi-project graphs.
- **SESSION-019:** Diagnostic stale-result handling and session attribution schema.
- **SESSION-020:** Artifact staging namespace and concurrent publication conflict policy.
- **SESSION-021:** Reproducible build requirements and treatment of timestamps/paths.
- **SESSION-022:** Session lifecycle integration with IDE/LSP requests and supersession.
- **SESSION-023:** Semantic fact serialization and compatibility across compiler versions.
- **SESSION-024:** Security/isolation boundaries for untrusted project inputs and shared caches.
- **SESSION-025:** Session observability, tracing, metrics, and privacy policy.
- **SESSION-026:** Retry and resume semantics after recoverable tool/process failures.
- **SESSION-027:** Context reuse across targets and incompatible language configurations.
- **SESSION-028:** Conformance fixtures for concurrent sessions, project isolation, and cache invalidation.

## 20. Cross-specification review — 2026-12-19

### 20.1 Reviewed material

- CYR-DOC-0084 v0.2 — Typed AST & Frontend IR.
- CYR-DOC-0085 v0.2 — Frontend Pass Manager & Semantic Pipeline.
- CYR-DOC-0088 v0.2 — Frontend–IR Boundary & Lowering Contract.
- CYR-DOC-0092 v0.2 — IR Optimization Framework & Pass Manager.
- Recovery Plan and Registry summaries for CYR-DOC-0007, 0008, 0011, 0016, 0017.
- Current project-level decisions on compiler architecture and backend independence.

### 20.2 Findings

- **CF-0086-01 — Snapshot-bound frontend facts:** consistent with CYR-DOC-0084/0085; representation facts require source/configuration context and explicit invalidation.
- **CF-0086-02 — Pass lifecycle:** consistent with CYR-DOC-0085/0092; session scheduling does not replace pass-specific dependency and preservation contracts.
- **CF-0086-03 — Lowering input validity:** consistent with CYR-DOC-0088; stale or incompatible frontend artifacts must not be accepted as current lowering input.
- **CF-0086-04 — Project isolation:** compatible with the project/build boundary at the architectural level; exact module and package graph semantics remain with CYR-DOC-0007.
- **CF-0086-05 — Cache conservatism:** consistent with frontend and IR invalidation rules; cache reuse requires full dependency compatibility.
- **CF-0086-06 — Task concurrency:** consistent with the project distinction between logical tasks and OS threads; concrete executor policy remains Open.

**Result:** no direct contradiction was identified in the available material. This is provisional consistency, not a complete compatibility proof. Full original build, diagnostics, IDE, concurrency, and semantic specifications remain to be reconciled. No compiler context/session implementation or passing conformance suite is established.

### 20.3 Gaps and dependencies

- **GAP-0086-01:** Full CYR-DOC-0007 review is required to align project identity, dependency graph, build units, and artifact ownership.
- **GAP-0086-02:** CYR-DOC-0008 must define stable diagnostic identity and stale-result presentation.
- **GAP-0086-03:** CYR-DOC-0011 must define IDE request supersession, query snapshots, and long-lived service interactions.
- **GAP-0086-04:** Concurrency/task cancellation and resource cleanup require reconciliation with runtime and scheduler contracts.
- **GAP-0086-05:** CYR-DOC-0087 must provide executable tests for isolation, invalidation, cancellation, and multi-project behavior.
- **GAP-0086-06:** Cache dependency schemas must align with CYR-DOC-0085 and CYR-DOC-0092 without duplicating their analysis authority.

## 21. Required follow-up

1. Reconcile project and dependency graph ownership with CYR-DOC-0007.
2. Define compiler context/session/snapshot identity and lifecycle APIs.
3. Align semantic fact and analysis cache validity with CYR-DOC-0085 and CYR-DOC-0092.
4. Define IDE/LSP request supersession and stale diagnostic handling with CYR-DOC-0011.
5. Define task cancellation and cleanup with the project concurrency/runtime contracts.
6. Implement executable isolation, incremental invalidation, and multi-project tests from the CYR-DOC-0087 v0.2 conformance draft.
7. Implement session orchestration only after identity, cache, and concurrency contracts are reviewed and approved.

## 22. Changelog and recovery record

### v0.2 — 2026-12-19

- Created as a new edition after the owner-declared loss of the original v0.1.
- Authored from surviving registry/archive summaries and current frontend/IR integration contracts; not represented as a reconstruction.
- Defined compiler context, session, snapshot, unit/project identity, multi-project isolation, state ownership, incremental dependencies, cache validity, parallel execution, cancellation, diagnostics, and artifact publication.
- Added SESSION-001…SESSION-028 as Open decisions.
- Added provisional cross-specification review and explicit unresolved dependencies.
- No implementation or passing conformance-test completion is claimed.


## 23. P1-01 evidence pipeline reconciliation — 2026-12-22

The [Gate B Evidence Pipeline Authority Reconciliation Audit](../Cyrastra_Gate_B_Evidence_Pipeline_Authority_Reconciliation_Audit_2026-12-22.md) clarifies that evidence records and VLU/IR artifacts must reference this specification's session/snapshot identity rather than invent a competing CompilationSnapshotId scheme. Session coordination validates snapshot compatibility but does not replace frontend or IR-domain fact invalidation. SESSION-001…028 remain Open; this v0.2 edition remains Draft / Proposed.


## 24. P1-01 semantic fact producer matrix — 2026-12-22

The [Frontend Semantic Fact Producer Matrix](../Cyrastra_P1_01_Frontend_Semantic_Fact_Producer_Matrix_2026-12-22.md) treats CYR-DOC-0086 as the authority for canonical session/snapshot identity and compatibility, not for semantic fact production. Frontend and IR facts must reference the canonical snapshot and declare their own artifact/fact revisions and dependencies; the session layer coordinates compatibility and invalidation but does not compute binding, type, CFG, Place or ownership facts.

SESSION-001…028 remain Open. Identity allocation/encoding, dependency schema, cache validity, reuse granularity and publication/lifetime details are not closed by this cross-link.


## 25. P1-01 frontend fact dependency graph — 2026-12-22

The [Frontend Fact Dependency Graph and Stage Barriers Proposal](../Cyrastra_P1_01_Frontend_Fact_Dependency_Graph_and_Stage_Barriers_Proposal_2026-12-22.md) treats snapshot binding as the foundational B0 barrier and requires every downstream fact/artifact to reference the canonical snapshot and compatible dependency revision. It keeps session identity/invalidation coordination separate from semantic fact production and frontend stage ordering.

SESSION-001…028 remain Open. No snapshot schema, cache key or stage barrier is approved by this cross-link.


## 26. SESSION-001 conceptual identity semantics — 2026-12-25

Accepted [CYR-DEC-SESSION-001-IDENTITY-001](../decisions/CYR-DEC-SESSION-001-IDENTITY-001_Compiler_Context_Session_Snapshot_Identity_v0.1.0.md). The conceptual meanings and separation of CompilerContextId, CompilationSessionId and SnapshotId are now Accepted:

- CompilerContextId identifies one logical context instance, not a process ID or compatibility fingerprint.
- CompilationSessionId identifies one logical compilation request/lifecycle, not content/cache identity.
- SnapshotId identifies one immutable binding of all admitted inputs relevant to a compilation view. It is not a universal cache key.
- Context/session/snapshot identity equality does not imply compatibility across contexts or reuse of semantic facts.
- Source revision, compilation unit, target/configuration context, dependency graph revision and snapshot remain distinct typed domains.

This is a **partial SESSION-001 disposition**. Concrete ID widths, representations, allocation, collision policy, serialization, persistence and cross-process equality remain Open. SESSION-002/007/008 and the related dependency/cache/publication decisions remain Open. No implementation is authorized by this decision. The Stage 0 SourceManager/SourceId process-local handles remain unchanged and must not be used as durable identities.

- **0.3 — 2026-12-25:** Records the accepted conceptual SESSION-001 identity semantics. Concrete identity formats/encoding and dependent SESSION decisions remain Open.


## 27. SESSION-002 ICP-1 compilation-unit granularity and identity semantics — 2026-12-25

Accepted [CYR-DEC-SESSION-002-UNIT-001](../decisions/CYR-DEC-SESSION-002-UNIT-001_P1-01_Compilation_Unit_Identity_v0.1.0.md). Within ICP-1, one physical source file is exactly one compilation unit per invocation. Multi-file units, imports, modules, packages and cross-unit references are excluded.

The canonical identity domain is CompilationUnitId, distinct from SourceFile identity, SourceRevision, SnapshotId, CompilationSessionId, project identity and declaration identity. For ICP-1 it is opaque and snapshot-scoped; cross-snapshot persistence/stability is not promised. The older descriptive `SourceUnitId` wording in P1-01 decisions refers to this 0086-owned compilation-unit identity concept and does not create a second canonical ID domain.

Concrete CompilationUnitId allocation, width, representation, collision policy, serialization and persistence remain Open. SourceFileId/SourceRevision and content/rename policy remain with SESSION-007 and source/build authorities. Future multi-file/module identity remains outside this bounded decision.

- **0.4 — 2026-12-25:** Records accepted ICP-1 compilation-unit granularity and conceptual CompilationUnitId semantics; concrete identity representation remains Open.


## 28. SESSION-007 source revision and source-snapshot semantics — 2026-12-25

Accepted [CYR-DEC-SESSION-007-SOURCE-SNAPSHOT-001](../decisions/CYR-DEC-SESSION-007-SOURCE-SNAPSHOT-001_Source_Revision_and_Snapshot_Semantics_v0.1.0.md).

- SourceFileId identifies a logical source-file resource in its owning project/source model; it is not a path, CompilationUnitId or content digest.
- SourceRevision identifies the exact admitted immutable source byte sequence; it is not a locator or source-unit identity. Source spans/diagnostics remain bound to that exact revision.
- SourceSnapshotId identifies an immutable binding of source-semantic inputs, including source file/revision references, generated source and provenance, source profile/rule versions and admitted source-semantic configuration.
- SnapshotId (SESSION-001) identifies the complete compilation-input view and binds SourceSnapshotId, relevant TargetContextId, CompilationUnitId/source revision references, project/dependency graph state and admitted build inputs.
- The candidate label CompilationSnapshotId is not adopted as a separate canonical ID domain.
- Generated source must retain generated identity, exact bytes/revision, generator/version and declared input provenance.
- Exact-byte revision identity does not prescribe a digest/hash, canonical serializer, collision policy or persistence format.

SESSION-007 is partially disposed for identity meanings and composition only. SourceFileId/SourceRevision/SourceSnapshotId concrete schemas, allocation, digest, canonical serialization, rename/move semantics and persistence remain Open. SESSION-006 owns dependency graph identity; SESSION-008 owns TargetContextId. No cache or implementation authorization is implied.

## 29. SESSION-008 target-context identity and invalidation boundary — 2026-12-25

Accepted [CYR-DEC-SESSION-008-TARGET-CONTEXT-001](../decisions/CYR-DEC-SESSION-008-TARGET-CONTEXT-001_Target_Context_Identity_v0.1.0.md).

TargetContextId identifies an immutable, versioned target/configuration context, including as relevant target triple, features, data layout, ABI profile/version, backend capabilities and toolchain components that affect target analysis or physical output. It is not equivalent to target triple alone, SourceSnapshotId or SnapshotId.

Source-semantic settings belong to SourceSnapshotId; target/ABI/backend settings belong to TargetContextId; project/dependency graph and admitted environment inputs remain distinct domains. SnapshotId binds the applicable dimensions for one compilation view.

A target-only change invalidates/revalidates ABI classification, physical call/result plans, target-dependent PPP, lowering and target artifacts. It does not automatically invalidate source lex/parse/binding/types/CFG/effects/Place/Cleanup or target-independent logical IR when the complete dependency closure excludes target dimensions. Unknown dependency impact is conservative invalidation. VLU cross-target acceptance reuse remains CYR-DOC-0088 authority and is not granted here.

SESSION-008 is partially disposed for conceptual identity and invalidation semantics. Concrete descriptor schema, allocation, serialization, toolchain inventory, feature canonicalization, cross-target cache/reuse and VLU acceptance remain Open. No backend/cache implementation is authorized.

- **0.5 — 2026-12-25:** Records partial SESSION-007 and SESSION-008 decisions; separates source-semantic snapshot, target context and complete compilation SnapshotId.


## 30. SESSION-009 admitted environment and external-tool input semantics — 2026-12-25

Accepted [CYR-DEC-SESSION-009-ENV-INPUT-001](../decisions/CYR-DEC-SESSION-009-ENV-INPUT-001_Environment_and_External_Tool_Input_Semantics_v0.1.0.md).

Environment and external-tool state is default-deny: a value/observation that can affect a reusable result must be explicitly admitted and recorded in that result's dependency closure. Undeclared environment, filesystem, clock, locale, process-global or external-tool influence makes the affected result non-reusable. Changed admitted inputs invalidate only dependent results and their transitive dependents; unknown dependency impact is conservative.

Secret values must not enter ordinary snapshot descriptors, diagnostics, logs or cache metadata. A result whose output depends on a secret is non-reusable across sessions/processes unless a future secure dependency protocol is approved. External-tool results require provenance for tool identity/version, invocation/configuration, inputs and exact consumed output. Toolchain/backend components relevant to target analysis remain TargetContextId dependencies under SESSION-008.

SESSION-009 is partially disposed for admission and reuse semantics. Concrete schemas, allowlist syntax, sandboxing, secure secret protocol, filesystem capture, cache and reproducibility implementation remain Open. No compiler implementation is authorized.

- **0.6 — 2026-12-25:** Records SESSION-009 environment/external-tool semantics and corrects status summary for accepted SESSION decisions.


## 31. SESSION-006 dependency-graph taxonomy audit — 2026-12-25

The non-normative [SESSION-006 Dependency-Graph Taxonomy and Authority Audit](../Cyrastra_SESSION006_Dependency_Graph_Taxonomy_Audit_2026-12-25.md) identifies distinct graph families and source-verification blockers.

SESSION-006 remains Open. CYR-DOC-0007 and CYR-DOC-0063 originals remain Unverified/not found as standalone sources in the inspected tree. No ProjectId, PackageId, WorkspaceId, generic DependencyGraphRevision schema, package/project edge model, interface selection or cycle policy is accepted here. This specification only binds typed owner-defined graph revision references once their owners are established.

- **0.7 — 2026-12-25:** Clarifies graph-family separation and SESSION-006 blockers; does not create graph schemas or close SESSION-006.


## 32. SESSION-006 ICP-1 project/package graph non-applicability — 2026-12-30

Accepted [CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001](../decisions/CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001_P1-01_Graph_NonApplicability_v0.1.0.md) establishes that no project/package dependency graph input or graph revision is required for an ICP-1 compilation invocation. The accepted profile admits exactly one physical source file and one CompilationUnitId, excludes imports, modules, packages and cross-unit references, and restricts direct calls to the same source unit.

This is a typed non-applicability boundary, not a generic graph schema. It does not remove the frontend semantic-fact dependency graph owned by CYR-DOC-0085, the same-unit source call graph, build-task graph or IR analysis dependency graph. Each remains a separate graph family with its own owner and validity evidence. VLU acceptance still requires complete transitive frontend fact dependency closure.

General SESSION-006 remains Open for workspace membership, project/package identity and dependency edges, interface/version selection, graph revisioning, cycle policy, multi-project isolation and shared dependency/cache trust. CYR-DOC-0007 and CYR-DOC-0063 remain Unverified; no clauses or schemas are inferred from their registry titles. No implementation or Gate A/B closure is claimed.

- **0.8 — 2026-12-30:** Records the ICP-1-only project/package graph non-applicability decision; general SESSION-006 and all broader project/workspace graph contracts remain Open.
