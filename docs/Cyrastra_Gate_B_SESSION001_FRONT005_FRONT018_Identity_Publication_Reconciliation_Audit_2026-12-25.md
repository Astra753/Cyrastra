# Cyrastra Gate B — SESSION-001, FRONT-005 and FRONT-018 Identity/Publication Reconciliation Audit

**Document ID:** CYR-GATE-B-SESSION-FRONT-IDENTITY-PUBLICATION-AUDIT  
**Version:** 0.1.3  
**Date:** 2026-12-25  
**Status:** Cross-specification engineering audit / Proposed; no owner decision approved  
**Branch:** `develop`  
**Scope:** CYR-DOC-0085 v0.2, CYR-DOC-0086 v0.2, CYR-DOC-0088 v0.2, the Snapshot Identity and Frontend Fact Lifecycle Owner Resolution Packets, and P1-01 D09 evidence schema v0.1.6.

## 1. Executive conclusion

D09 v0.1.6 correctly avoids inventing canonical identity field names by using opaque owner-resolved references. The remaining problem is not the D09 envelope; it is the incomplete agreement between the identity and publication authorities.

This audit found four material boundaries that must remain explicit:

1. The candidate `SourceSnapshotId` / `CompilationSnapshotId` vocabulary in the snapshot owner packet is not yet the canonical schema of CYR-DOC-0086.
2. Compilation-unit identity is a separate SESSION-002 issue; SESSION-001 cannot by itself resolve D09's source-unit reference.
3. FRONT-005's producer-result handle and FRONT-018's publication generation belong to the frontend fact lifecycle (0085), while snapshot/session compatibility belongs to 0086.
4. FRONT-018 has been summarized inconsistently: 0085 §18 says pass failure recovery and transactional mutation; the owner packet previously described only transactional producer publication. They must be treated as separate obligations.

No implementation or proof issuance is authorized by this audit.

## 2. Authority baseline

| Concern | Canonical owner | Current state |
|---|---|---|
| Compiler context/session/snapshot identity and compatibility | CYR-DOC-0086 | SESSION-001 conceptual semantics Accepted; concrete formats Open |
| Compilation-unit granularity and identity mapping | CYR-DOC-0086 | ICP-1 granularity/identity semantics Accepted; allocation/encoding Open |
| Snapshot contents/source revision inputs | CYR-DOC-0086 | SESSION-007 Open |
| Target/configuration identity | CYR-DOC-0086 | SESSION-008 Open |
| Producer-result handle and producer registry | CYR-DOC-0085 | FRONT-005 Open |
| Pass-local failure recovery and transactional mutation | CYR-DOC-0085 | FRONT-018 Open |
| Immutable producer-result publication lifecycle | CYR-DOC-0085 | FRONT-018 candidate; publication protocol Open |
| Lowering-ready acceptance and pinned VLU view | CYR-DOC-0088 | VLU/LOWER subcontracts Open |
| D09 proof evidence envelope | P1-01 D09 proposal | Proposed; proof issuance Open |

The owner-resolution packets are proposals, not amendments to 0085/0086 and not accepted owner decisions.

## 3. Finding A — canonical snapshot vocabulary is not yet settled

CYR-DOC-0086 v0.2 §5 currently lists a generic Snapshot ID and a separate Configuration/Target Context ID. §6 allows the snapshot to include target triple, ABI profile, toolchain and other inputs. The Snapshot Identity Owner Resolution Packet proposes a more layered candidate model using SourceSnapshotId, TargetContextId and CompilationSnapshotId.

These positions are compatible only after an explicit identity relation is selected. The packet's candidate names must not be treated as already-defined canonical fields.

### Recommended bounded model for owner review

- Compiler-context identity denotes compatibility of compiler-wide services/configuration.
- Compilation-session identity denotes one compilation request/lifecycle, not content identity.
- Source-semantic input identity denotes source contents/revisions, generated source, language/profile and semantic configuration.
- Target/configuration context identity denotes target triple/features, ABI/data layout and relevant toolchain inputs.
- Compilation-snapshot identity binds the applicable source-semantic input, target context where relevant, project/dependency graph revision and admitted external inputs for one compilation view.

The exact mapping from the generic 0086 Snapshot ID to these candidate dimensions remains Open. This audit does not select a canonical field spelling, hash, allocator, persistence format or cache key.

Snapshot identity is not a universal cache key. Reuse requires exact producer/schema compatibility, subject compatibility and a complete dependency-closure verdict.

## 4. Finding B — SESSION-001 cannot close source-unit identity

CYR-DOC-0086 separates SESSION-001 (compiler context/session/snapshot identity formats) from SESSION-002 (compilation-unit granularity and identity allocation).

Therefore:
- D09 `snapshot_identity_ref` must resolve through the 0086 snapshot identity contract.
- D09 `source_unit_identity_ref` must resolve through the 0086 compilation-unit identity contract, including SESSION-002's selected unit granularity/mapping.
- An opaque reference prevents D09 from inventing an ID; it does not itself define the referenced identity or make it resolvable.
- SourceFileId/SourceRevision, CompilationUnitId and a language-level module identity must not be silently treated as interchangeable.

Until SESSION-002 is resolved, D09 proof issuance remains blocked even if SESSION-001's snapshot model is later accepted.

## 5. Finding C — producer-result identity and publication generation are distinct

FRONT-005 owns the semantic fact handle/query schema and authoritative producer registry. A producer-result identity denotes one immutable output for an exact fact family, subject, schema/version and dependency closure.

FRONT-018 is the candidate lifecycle owner for transactional mutation and publication. A publication generation denotes the commit/visibility generation under which a complete result or declared result bundle became visible. It is not:
- the subject identity (SymbolId, TypeId, PlaceId, CFG ID, function or unit);
- the source revision;
- the compilation snapshot identity;
- the producer-result identity itself.

CYR-DOC-0086 supplies the compatible session/snapshot context, but must not mint frontend producer-result identities or publication generations on behalf of 0085.

The exact canonical field names and representations remain Open. D09 v0.1.6's opaque references are the correct interim boundary.

## 6. Finding D — FRONT-018 has two independent transactional obligations

CYR-DOC-0085 v0.2 §18 names FRONT-018 as pass failure recovery and transactional mutation behavior. The Frontend Fact Lifecycle Owner Resolution Packet previously summarized FRONT-018 as transactional producer publication. Treating those as synonyms leaves a correctness gap.

The proposed FRONT-018 closure must contain two independently verifiable obligations:

### 6.1 Pass-local mutation isolation

A pass must not expose partially applied mutations as accepted representation/fact state after failure, cancellation or rejection. Private candidate state, rollback, copy-on-write or another mechanism may satisfy the requirement. No implementation primitive is selected.

### 6.2 Producer-result publication isolation

A producer's candidate output remains invisible to consumers until producer authority, subject, schema, prerequisites, dependency closure, snapshot compatibility and publication generation have been validated. The entire declared publication unit becomes visible atomically. Failed, cancelled, stale or rejected candidates publish nothing.

Passing 6.1 does not prove 6.2, and passing 6.2 does not prove 6.1. They need separate fixtures and evidence.

The publication unit (single fact, producer bundle, SCC, function, module or another scope), duplicate-producer conflict policy, generation representation and exact atomicity mechanism remain Open.

## 7. D09 consequences

D09 schema v0.1.6 should retain these distinct references:
- `snapshot_identity_ref` — resolved by 0086;
- `source_unit_identity_ref` — resolved by 0086 after SESSION-002 establishes unit identity;
- `producer_result_identity_ref` — resolved by 0085 after FRONT-005 establishes the fact handle/result contract;
- `publication_generation_ref` — resolved by 0085 after FRONT-018 establishes the publication lifecycle, bound to compatible 0086 context.

No reference may be interpreted as a locally allocated D09 ID. Opaque references are an authority boundary, not a substitute for the underlying owner contract.

## 8. Required conformance additions

The matrix should separately test:
- candidate source/compilation snapshot names are not silently promoted to canonical 0086 schema;
- SESSION-001 does not stand in for SESSION-002 unit identity;
- producer-result identity and publication generation are distinct;
- pass-local mutation rollback/isolation is tested independently from result-publication atomicity;
- D09 cannot issue evidence while any required referenced identity/result contract remains unresolved.

These scenarios remain Blocked until the relevant owner decisions and executable producers/oracles exist.

## 9. Closure order

1. Reconcile SESSION-001 conceptual identity domains and binding relations.
2. Resolve SESSION-002 compilation-unit granularity and source-unit mapping.
3. Resolve SESSION-007/008 source snapshot, target context and configuration inputs.
4. Resolve FRONT-005 typed fact handle, producer/result identity and query semantics.
5. Resolve FRONT-018's two transactional obligations and publication generation/unit.
6. Reconcile VLU pinned-view acceptance under 0088.
7. Update D09 schema only after the owner contracts stabilize; then authorize implementation and conformance.

This order does not imply that every identity representation must be serialized or hashed before the semantic contracts can be tested.

## 10. Status and non-claims

- SESSION-001, SESSION-002, SESSION-007/008 remain Open.
- FRONT-005 and FRONT-018 remain Open.
- D09 proof issuance remains Open.
- Gate A and Gate B remain Open.
- CYR-DOC-0085/0086/0088 remain Draft / Proposed.
- No producer-result ID schema, snapshot encoding, publication transaction primitive, cache key, scheduler, API or compiler implementation is approved.
- Compiler implementation progress remains 1/10 (10%).

## 11. Changelog

- **0.1.0 — 2026-12-25:** Identified snapshot vocabulary/identity ownership gaps, SESSION-001 versus SESSION-002 boundary, FRONT-005 producer-result versus FRONT-018 publication-generation ownership, and FRONT-018 transactional mutation/publication scope mismatch. No owner decision or implementation status changed.


## 12. Stage 0 implementation boundary — process-local SourceManager identity — 2026-12-25

A source-level inspection of the current implementation confirms that the existing session layer is deliberately narrower than the proposed CYR-DOC-0086 identity model:

- `CompilationSession` owns one `SourceManager`, one diagnostic engine and its `FrontendInvocation` objects.
- Each `FrontendInvocation` owns an AST context and name table and holds a reference to the session's SourceManager.
- `SourceManager::identity()` is allocated from a process-local atomic 64-bit counter.
- `SourceId` is a typed pair of that manager identity and a local 32-bit file index; `SourceManager::get` validates manager ownership and local range.
- Existing unit tests verify session isolation, foreign SourceId rejection, span containment, invocation lifetime/address stability and diagnostic/source integration.

This is appropriate as an in-memory ownership handle for the current Stage 0 foundation. It is **not** a durable or reproducible identity contract. It does not establish CompilerContextId, CompilationSessionId, Snapshot ID, SourceFileId/SourceRevision, CompilationUnitId, TargetContextId or ProducerResultId. It must not be serialized as one of those identities, used as a persistent cache key, or treated as stable across process restarts.

No replacement is required for this internal handle merely because the durable identity model remains Open. The eventual 0086 layer may bind durable typed identities to the in-memory SourceManager/SourceId objects through an explicit mapping, with ownership/lifetime validation. That mapping belongs to the accepted 0086 contract and must not be guessed by the Stage 0 layer.

The current implementation has no immutable source/configuration snapshot, target-context binding, dependency graph revision, producer-result registry, publication generation or cross-session compatibility validator. The existing tests therefore establish only local state ownership and source-handle isolation; they do not prove SESSION-001/002/007/008, FRONT-005/018 or D09 readiness.

This source inspection does not reveal a defect in the current narrow SourceManager contract. It establishes a strict boundary on what its identity can legitimately mean.

- **0.1.1 — 2026-12-25:** Adds a source-level Stage 0 implementation reconciliation: distinguishes process-local SourceManager/SourceId handles from all durable 0085/0086 identity domains and records current implementation/test coverage limits.


## 13. SESSION-001 partial acceptance and implementation boundary — 2026-12-25

Accepted [CYR-DEC-SESSION-001-IDENTITY-001](decisions/CYR-DEC-SESSION-001-IDENTITY-001_Compiler_Context_Session_Snapshot_Identity_v0.1.0.md). This closes the conceptual meanings and separation of CompilerContextId, CompilationSessionId and SnapshotId, but does not close their concrete formats.

The decision explicitly establishes:
- CompilerContextId is a logical context-instance identity, not process identity or a compatibility fingerprint.
- CompilationSessionId identifies one logical compilation request/lifecycle and is not content/cache identity.
- SnapshotId identifies an immutable binding of all admitted inputs relevant to one compilation view; it is not a universal cache key.
- Context equality does not prove cross-context compatibility; session identity does not prove reuse; snapshot equality does not replace dependency-closure validation.
- Source revision, compilation unit, target/configuration context, dependency graph revision and snapshot remain distinct typed domains.

CYR-DOC-0086 v0.3 records this partial disposition. SESSION-001 concrete width/representation/allocation/collision/serialization/persistence/cross-process equality remain Open. SESSION-002/007/008 remain Open, as do cache and publication contracts. D09 references remain opaque and proof issuance remains blocked.

The existing SourceManager identity/SourceId remains an in-memory ownership handle only. The new decision neither replaces nor promotes it to a durable identity.

- **0.1.2 — 2026-12-25:** Records partial acceptance of SESSION-001 conceptual identity semantics; retains the concrete format and dependent identity decisions as Open.


## 14. SESSION-002 partial acceptance — 2026-12-25

Accepted CYR-DEC-SESSION-002-UNIT-001 resolves ICP-1 compilation-unit granularity: one physical source file is exactly one compilation unit per invocation. The canonical 0086 domain is CompilationUnitId, distinct from SourceFile identity, SourceRevision and SnapshotId, opaque and snapshot-scoped within ICP-1.

This partially resolves the earlier D09 source-unit reference concern: `source_unit_identity_ref` must resolve through the 0086 CompilationUnitId domain. It does not become issuable merely because the conceptual domain is selected; concrete allocation/encoding, the actual resolver, snapshot binding and proof validation remain required. The older P1-01 `SourceUnitId` wording is descriptive only and does not create a second ID domain.

SESSION-002 remains Open for concrete ID representation/allocation and future multi-file/module profiles. SESSION-007 remains Open for source file/revision identity and canonical input contents. D09 proof issuance remains blocked.

- **0.1.3 — 2026-12-25:** Records partial SESSION-002 acceptance for ICP-1 granularity and CompilationUnitId semantics; concrete identity resolution remains Open.
