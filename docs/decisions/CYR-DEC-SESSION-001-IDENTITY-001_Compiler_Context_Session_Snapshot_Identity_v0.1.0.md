# CYR-DEC-SESSION-001-IDENTITY-001 — Compiler Context, Compilation Session and Snapshot Identity Semantics

**Decision ID:** CYR-DEC-SESSION-001-IDENTITY-001  
**Version:** 0.1.0  
**Date:** 2026-12-25  
**Status:** Accepted — conceptual identity semantics only; concrete representation/encoding remains Open  
**Authority:** Project-owner delegated technical decision authority  
**Scope:** CYR-DOC-0086 SESSION-001; does not close SESSION-002/007/008 or any cache, persistence, concurrency or publication decision  
**Branch:** `develop`

## 1. Decision

The three identity domains are accepted as distinct, opaque, strongly typed identities with the following meanings.

### 1.1 CompilerContextId

Identifies one logical Compiler Context instance and its ownership/lifetime boundary.

- It is not the operating-system process ID.
- It is not a compiler-version string or a context-compatibility fingerprint.
- Equality of CompilerContextId means the same context identity under the eventual 0086 identity implementation; it does not prove that two different contexts are compatible.
- Compatible reuse across different contexts requires an explicit compatibility check over the relevant immutable/versioned compiler services and configuration. Context compatibility is not inferred from ID equality or from matching display strings.

### 1.2 CompilationSessionId

Identifies one logical compilation operation/request and its lifecycle.

- It is distinct from process, context and snapshot identity.
- It attributes session-owned mutable work, diagnostics, cancellation/resource accounting and staged outputs to one operation.
- It is not source-content identity, cache identity or proof of cross-session compatibility.
- A retry, IDE supersession or separately submitted request is a separate logical session unless an explicit future retry/resume contract says otherwise; SESSION-026 remains the owner of retry/resume semantics.

### 1.3 SnapshotId

Identifies one immutable binding of the complete admitted inputs relevant to a compilation view.

- The binding is immutable after it is admitted to a session.
- It resolves to a versioned descriptor of relevant source/source-revision inputs, generated inputs, language/compiler profile, project/dependency inputs, configuration and admitted environment inputs, plus target/configuration context references where those affect the requested result.
- Source revision identity, Compilation Unit ID, Target/Configuration Context ID, Dependency Graph Revision and SnapshotId remain separate typed domains; the snapshot descriptor binds references to them rather than collapsing them into one ID.
- A changed admitted input requires a different snapshot identity.
- Two independently created snapshots with apparently equal content are not assumed to have equal IDs. Canonical content identity/deduplication is a SESSION-007 decision.
- SnapshotId is not a universal cache key. Reuse requires the consumer to validate the producer's complete dependency closure, schema/version, subject and all relevant compatibility constraints.

## 2. Cross-domain invariants

1. Identity domains are non-interchangeable. No implicit cast, numeric coincidence, string formatting or structural reinterpretation may convert one domain into another.
2. Paths, filenames, display names, memory addresses, process IDs and Stage 0 process-local SourceManager/SourceId handles are not substitutes for these identities.
3. Identity equality is meaningful only within the same declared identity domain and its owner-defined namespace/lifetime rules.
4. A session binds an immutable snapshot view before snapshot-dependent work is accepted. A changed input view is represented by a new snapshot, not by mutating an existing snapshot.
5. Snapshot equality alone neither proves nor is required for every possible result reuse; exact dependency compatibility remains mandatory.
6. Session and context IDs provide attribution/ownership, not semantic compatibility. Snapshot and dependency contracts provide input compatibility.
7. These identity semantics do not authorize persistence, cross-process comparison, remote cache exchange, stable serialization or reproducible ID generation.

## 3. Explicitly not decided

The following remain Open under their existing owners:

- bit layout, width, encoding, allocator, collision policy, serialization and persistence for all three IDs;
- deterministic/content-addressed snapshot IDs, digest algorithm, canonical descriptor encoding and deduplication (SESSION-007);
- source-file/source-revision identity and generated-input revision semantics (SESSION-007 and source/build authorities);
- target/configuration context identity/versioning and its exact binding into snapshots (SESSION-008);
- compilation-unit granularity and CompilationUnitId allocation/mapping (SESSION-002);
- compiler context service inventory and context lifecycle/reuse (SESSION-003/004/027);
- environment and external-tool input admission (SESSION-009);
- dependency graph schema/revision (SESSION-006);
- cache namespaces, cache keys, cross-session/process reuse and trust (SESSION-011…014);
- session state machine, publication, scheduling, cancellation, retry and multi-project failure policy (SESSION-015…018/026).

No candidate `SourceSnapshotId` or `CompilationSnapshotId` type is introduced by this decision. These labels may be used descriptively in proposals only, not as canonical fields.

## 4. Consequences

- CYR-DOC-0086 may rely on the conceptual separation and semantics above, while retaining Open status for concrete ID representation and encoding.
- D09 and frontend/IR evidence may retain opaque owner-resolved references; they may not mint local substitutes.
- The current Stage 0 SourceManager/SourceId runtime handles remain valid for in-memory ownership and are not replaced by this decision.
- No cache, serialization, cross-process, compiler daemon or frontend producer implementation is authorized.
- SESSION-001 is partially resolved at the conceptual level, not fully closed.
- Gate A and Gate B remain Open. Compiler implementation progress is unchanged.

## 5. Conformance obligations

Future tests must reject:
- cross-domain ID substitution;
- treating context equality as compatibility;
- treating session identity as content/cache identity;
- mutating a snapshot after admission;
- treating equal source paths as equal revisions;
- treating equal snapshot IDs as sufficient proof for result reuse;
- using Stage 0 process-local source handles as durable identity;
- promoting candidate SourceSnapshotId/CompilationSnapshotId names to canonical schema without owner approval.

## 6. Changelog

- **0.1.0 — 2026-12-25:** Accepts the conceptual semantics and separation of CompilerContextId, CompilationSessionId and SnapshotId under delegated technical authority. Concrete formats, allocation, persistence, source/target binding details, unit identity and cache compatibility remain Open.
