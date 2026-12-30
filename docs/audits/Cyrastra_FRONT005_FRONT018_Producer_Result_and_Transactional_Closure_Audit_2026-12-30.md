# Cyrastra FRONT-005 / FRONT-018 Producer-Result and Transactional Closure Audit — 2026-12-30

**Document ID:** CYR-AUDIT-FRONT005-FRONT018-2026-12-30  
**Version:** 0.1.0  
**Status:** Non-normative closure-readiness audit; FRONT-005 and FRONT-018 remain Open  
**Canonical owner:** CYR-DOC-0085  
**Related owners:** CYR-DOC-0084, CYR-DOC-0086, CYR-DOC-0087, CYR-DOC-0088, CYR-DOC-0092 and source semantic authorities  
**Branch:** `develop`

## 1. Executive conclusion

The current 0085 v0.2 text and the v0.1.1 Frontend Fact Lifecycle Owner Resolution Packet establish a coherent architectural direction, but not a concrete producer-result contract or executable transaction protocol.

Two distinctions are essential:

1. **FRONT-005:** a semantic fact's subject identity, producer-result identity, producer authority/version, snapshot identity, prerequisite/dependency closure and publication-generation identity are separate dimensions.
2. **FRONT-018:** pass-local mutation isolation and producer-result publication atomicity are independent transactional guarantees. One does not imply the other.

The owner packet correctly recommends immutable published results, complete dependency closure, one compatible generation per consumer view and fail-closed handling of stale/cancelled/failed candidates. These recommendations remain Proposed. No fact-store API, descriptor encoding, ID allocator, transaction primitive, scheduler or concurrency algorithm is approved.

## 2. Current authority and status

| Concern | Owner | Current status |
|---|---|---|
| Frontend fact handle/query schema and authoritative producer registry | CYR-DOC-0085 / FRONT-005 | Open |
| Semantic meaning and correctness of each fact family | Relevant source/type/CFG/ownership specification | Must remain with each semantic owner |
| Producer-result identity and schema/version | CYR-DOC-0085 / FRONT-005 | Open |
| Pass-local mutation isolation and recovery | CYR-DOC-0085 / FRONT-018 | Open |
| Immutable publication unit and generation consistency | CYR-DOC-0085 / FRONT-018 | Open |
| Snapshot and session identity/compatibility | CYR-DOC-0086 | Conceptual SESSION-001/002/007/008/009 and bounded SESSION-006 decisions accepted; concrete schemas/validation remain open |
| VLU candidate, acceptance verdict and read-only capability | CYR-DOC-0088 | VLU-OD-01…10 accepted; concrete hosting schemas/API and implementation remain open |
| Executable producer/barrier conformance | CYR-DOC-0087 | Open / no executable frontend oracle |

The Frontend Fact Lifecycle Owner Resolution Packet v0.1.1 is Proposed and non-normative. This audit does not promote its FL-01…FL-10 recommendations to accepted decisions.

## 3. FRONT-005: minimum semantic distinctions

A concrete contract must not collapse these dimensions:

- **Fact family/schema:** what kind of semantic fact is represented and which schema version interprets it.
- **Semantic authority:** the specification/decision that defines the fact's meaning and admissibility.
- **Producer identity/version:** the unique authorized producer implementation for that fact family and its semantic/implementation compatibility.
- **Subject identity/scope:** the declaration, function, expression, source unit or other subject to which the result applies. Subject identity is not result identity.
- **ProducerResultId:** identity of one immutable producer output for an exact fact family, subject/scope and dependency context.
- **SnapshotId:** the 0086-owned complete compilation-input view. A producer must reference it, not mint a competing snapshot identity.
- **Prerequisite references and dependency closure:** exact direct prerequisites plus a validated complete transitive closure. A partial producer-declared list cannot be treated as complete.
- **Outcome/completeness:** valid, error, unknown/unavailable, unsupported, stale, invalidated, cancelled and internal failure must not collapse into one Boolean.
- **PublicationGenerationId:** identity of the visibility/commit generation under which a complete declared publication unit became available. It is not ProducerResultId, SnapshotId or subject identity.
- **Provenance/diagnostics:** source-revision-bound provenance and producer origin; diagnostics may exist without accepted semantic output.

A consumer must receive an immutable published result or typed reference to one. It must not read mutable producer working storage. Consumer queries must resolve against a single compatible publication generation, unless an explicit owner-approved compatibility relation permits a combination.

### 3.1 Producer registry

The registry must answer, at minimum: which producer is authoritative for a fact family; which schema and semantic-authority versions it emits; what subject scopes it supports; which prerequisites and configuration inputs it requires; and which result states it can produce.

A duplicate or conflicting producer registration must not be resolved by registration order or last-writer-wins. The exact rejection and replacement policy remains Open.

### 3.2 Dependency completeness

For each result, the direct dependency declarations must be complete and typed. The owning coordinator may derive or validate transitive closure, but cannot infer missing semantic dependencies. Unknown dependency impact must invalidate or force recomputation. VLU acceptance must continue to reject incomplete transitive frontend fact closure even though ICP-1 does not require a project/package dependency graph.

## 4. FRONT-018: two independent transactional boundaries

### 4.1 Pass-local mutation isolation

A pass that transforms AST, Typed AST, Frontend IR or shared fact state must not leave partially applied mutations observable as accepted state after failure, cancellation or rejection.

The contract must define:
- the candidate/mutation boundary and its declared write scope;
- what state is visible to concurrent readers during execution;
- failure/cancellation behavior before commit;
- rollback or discard semantics for candidate changes;
- whether an earlier complete state remains valid for the active snapshot;
- how diagnostics from a failed pass survive without making candidate semantic facts visible.

Private candidate state, copy-on-write, rollback or another implementation may satisfy the obligation. No primitive is selected here.

### 4.2 Producer-result publication isolation

A producer's candidate result bundle remains invisible until its authority, subject/scope, schema, prerequisites, dependency closure, snapshot compatibility and internal cross-references have been validated.

The complete declared publication unit must become visible atomically under one publication generation. Failed, cancelled, stale or rejected candidates publish none of that unit. An earlier generation may remain visible only if it is still compatible and current for the consumer's pinned snapshot.

The exact publication unit (fact, pass result bundle, function, module or another declared scope), generation representation, conflict policy and atomic publication mechanism remain Open.

### 4.3 Independence proof

- A pass can correctly roll back its representation mutation while still publishing an incomplete or mixed-generation fact bundle.
- A producer can atomically publish a complete result bundle even though its pass has already corrupted shared mutable representation state.
- Therefore, each obligation requires separate conformance evidence. A single “transaction succeeded” flag cannot prove both.

## 5. Concurrency and stale-generation invariants

A concurrent producer may publish only if the pinned snapshot and every prerequisite generation remain valid at commit validation. A result computed against a superseded dependency generation must not replace or contaminate the current generation.

Readers must not observe:
- partially mutated AST/Typed AST/Frontend IR state;
- a subset of a declared atomic result bundle;
- facts from incompatible snapshots;
- a mixture of publication generations without an explicit compatibility proof;
- a stale result published after a newer dependency generation has been committed.

The scheduler must validate declared read/write scopes and dependencies before concurrent execution. This audit does not select locks, atomics, RCU, MVCC, copy-on-write or another mechanism.

## 6. Dependency and ownership map

| Dependency | Required relationship |
|---|---|
| CYR-DOC-0084 | Owns frontend representation and identity requirements; 0085 must not invent AST/Typed-AST identity semantics |
| CYR-DOC-0086 | Owns CompilerContextId, CompilationSessionId, SnapshotId and compatibility; 0085 owns producer results and publication generations |
| CYR-DOC-0087 | Supplies executable conformance criteria and independent oracles; it is not a production semantic producer |
| CYR-DOC-0088 | Consumes validated frontend facts through VLU; accepted VLU requires complete transitive dependency closure and atomic acceptance against one pinned snapshot |
| CYR-DOC-0092 | Owns post-IR analysis lifecycle; must not replace frontend fact lifecycle or source semantic authority |
| Source/type/CFG/ownership owners | Define fact semantics and producer correctness; 0085 coordinates lifecycle but cannot invent facts |
| D09 evidence schema | Carries opaque references to owner-defined snapshot, producer result and publication generation; it does not mint those identities or issue proofs |

The accepted SESSION-006 ICP-1 project/package graph non-applicability decision does not waive frontend semantic-fact dependency closure. These are different graph families.

## 7. Existing conformance coverage and gap

The current P1-01 Conformance Matrix v0.2.51 contains 384 unique fixture rows, all Blocked. Relevant existing coverage includes:

- P1-VER-011: transitive invalidation and mixed-snapshot rejection;
- P1-VER-012: atomic publication of a multi-fact bundle;
- P1-VER-013: stale concurrent producer rejection;
- P1-VER-025: incomplete pass descriptor rejection;
- P1-VER-026: overlapping/undeclared concurrent access;
- P1-VER-027: incomplete/stale/mixed-generation barrier rejection;
- P1-VER-028: cancellation/failure before producer publication;
- P1-CFG-011/012: cycle admission and convergence/resource failure.

**Identified gap:** the matrix has no separate fixture proving that a failed or cancelled pass cannot leak partial mutations to shared AST/Typed AST/Frontend IR state. P1-VER-012 and P1-VER-028 primarily cover producer-result publication and do not prove pass-local mutation rollback/isolation.

Two new blocked fixtures, P1-VER-078 and P1-VER-079, are added in Conformance Matrix v0.2.52 for failure and cancellation paths of pass-local mutation isolation. They do not select an implementation primitive.

## 8. Required closure sequence

1. Close FRONT-005 fact-family/producer registry and typed handle/query/result contract, while preserving all identity domains.
2. Close FRONT-018 pass-local mutation isolation separately from result-publication atomicity.
3. Define publication unit, generation consistency and stale/duplicate producer conflict behavior.
4. Reconcile all 0085 result/snapshot references with accepted 0086 identity semantics and concrete compatibility validators.
5. Define exact VLU host interfaces in 0085/0086/0088 and verify complete transitive dependency closure.
6. Add executable independent conformance oracles under 0087.
7. Only after owner decisions and Gate B exit evidence, implement the producer registry, fact storage and publication mechanism.

This sequence does not require one service/process per owner. The boundaries are semantic and type-level; an optimized implementation may fuse components if it preserves those contracts.

## 9. Non-claims

- FRONT-005 and FRONT-018 remain Open.
- The owner-resolution packet remains Proposed.
- No producer-result schema, publication-generation encoding, fact-store API, transaction primitive, concurrency algorithm or cache protocol is approved.
- No frontend pass manager, producer registry, semantic producer, VLU host or proof issuer is implemented by this audit.
- All new fixtures remain Blocked.
- Gate A and Gate B remain Open.
- Compiler implementation progress remains 1/10 (10%).

## 10. Changelog

- **0.1.0 — 2026-12-30:** Reconciles FRONT-005/018 authority boundaries with current 0085/0086/0088 contracts; separates pass-local mutation isolation from immutable result publication; identifies missing conformance coverage and records two additional blocked fixtures. No owner decision or implementation status changed.
