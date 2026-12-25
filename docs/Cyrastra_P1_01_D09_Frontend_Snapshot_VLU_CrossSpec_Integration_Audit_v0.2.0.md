# Cyrastra P1-01 D09 / Frontend / Snapshot / VLU Cross-Specification Integration Audit — 2026-12-25

**Version:** 0.2.0

**Document ID:** CYR-P1-01-D09-CROSS-SPEC-AUDIT  
**Version:** 0.1.0  
**Status:** Non-normative integration audit; no owner decisions or implementation authorization  
**Branch:** `develop`

## 1. Scope

Audits the current D09 evidence-schema proposal v0.2.0 against:
- CYR-DOC-0085 v0.2 — frontend pass manager and semantic pipeline;
- CYR-DOC-0086 v0.7 — compiler context/session/snapshot identity;
- CYR-DOC-0088 v0.2 and CYR-DEC-0088-VLU-001 v0.2.0 — lowering boundary and accepted VLU decisions;
- CYR-DEC-SESSION-007/008/009;
- CYR-DEC-GATEB-PLACE-NA-001, CYR-DEC-GATEB-CLEANUP-NA-001 and CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0.

The D09 schema remains Proposed/non-normative. This audit does not make it normative.

## 2. Integration findings

### 2.1 CYR-DOC-0085 — producer lifecycle

**Consistent foundations:**
- §9 requires every downstream semantic fact to have an authoritative producer, subject/scope, snapshot context, prerequisites, validity/invalidation contract, query/representation and failure/unknown state.
- §10 requires each transformation to preserve, update, recompute or invalidate metadata explicitly.
- §11–12 reject invalid/recovery artifacts as successful lowering input and require stage barriers.
- §13 requires conservative invalidation where dependencies are uncertain.

D09 v0.2.1's distinct proof producers, immutable producer results, direct/transitive dependency references, complete role manifests, explicit failure states and independent validators fit these requirements.

**Open integration gaps:**
- FRONT-002/003: exact pass descriptor and input/output artifact schema.
- FRONT-005: semantic fact handle/query schema and authoritative producer registry. D09's producer-result and publication-generation references are opaque placeholders, not approved 0085 fields.
- FRONT-008/009: exact frontend dependency graph, invalidation and incremental dependency protocol.
- FRONT-010/011: stable identity and provenance schemas.
- Atomic publication semantics must align with the accepted VLU atomic acceptance boundary; D09's publication-generation reference does not itself implement atomic publication.

The potential target/configuration invalidation list in 0085 §13 must be interpreted through each fact's declared dependency closure, not as blanket invalidation of every source-semantic fact. SESSION-008 and VLU-OD-09 explicitly preserve target-independent source facts when target dimensions are absent from their dependency closure.

### 2.2 CYR-DOC-0086 — identity and compatibility

**Consistent foundations:**
- SESSION-007 separates SourceFileId, exact SourceRevision, SourceSnapshotId and complete SnapshotId.
- SESSION-008 separates TargetContextId and limits target-only invalidation to target-dependent results.
- SESSION-009 requires default-deny admission and explicit dependency declaration for environment/external-tool inputs.
- SESSION-006 prevents a generic graph revision from substituting for typed owner-defined graph families.

D09 v0.2.0 binds source-semantic and complete snapshot identities separately, preserves source revision/provenance, excludes TargetContextId by default, and includes explicit admitted environment/external-tool dependency references.

**Open integration gaps:**
- SESSION-001: concrete identity encodings, allocation, collision policy, canonical serialization and persistence.
- SESSION-002: exact CompilationUnitId mapping/representation and allocation.
- SESSION-007/008/009: concrete source snapshot, target descriptor and admitted environment/tool dependency schemas.
- SESSION-012 and related cache/reuse decisions: cache integrity, compatibility and cross-session reuse.
- SESSION-006: package/project/workspace graph authorities and graph revision semantics.

The D09 proposal's opaque references must resolve through 0086; it must not mint SnapshotId, SourceUnitId, CompilationUnitId, SourceRevision or dependency-graph identity domains.

### 2.3 CYR-DOC-0088 and VLU owner addendum — consumption

**Accepted decisions aligned by D09 v0.2.0:**
- VLU-OD-01/08: one function VLU plus a separately validated immutable module-validation context.
- VLU-OD-04/05: canonical 0086 snapshot binding and complete transitive dependency closure.
- VLU-OD-06/07: retained immutable lifetime and atomic publication against one pinned consuming snapshot.
- VLU-OD-09: source-semantic VLU payload is target-independent; cross-target reuse requires explicit 0086 compatibility.
- VLU-OD-10: every consumed fact receives explicit Preserve/Recompute/Invalidate disposition.

D09 proof subjects remain complete typed source-unit scoped. Function VLU validates exact membership and consumes a separate module context; it cannot narrow or reissue the unit-level proof.

**Issuing/consuming snapshot distinction:**
- Each D09 proof retains its immutable issuing complete-snapshot reference.
- The VLU binds to the current consuming snapshot.
- CYR-DOC-0086 independently validates source-semantic snapshot and complete declared dependency compatibility between each proof and the consuming snapshot.
- Place and cleanup proofs must cover the same exact typed source unit and source-semantic snapshot.
- Complete-snapshot references may differ only under an explicitly validated compatibility transition, including a target-only SESSION-008 transition.
- The VLU's atomic acceptance is published against the current consuming snapshot and complete closure; proof records are never rewritten/reissued.

**Open integration gaps:**
- CYR-DOC-0088 exact VLU candidate/accepted handle and capability schema.
- Atomic dependency closure pinning and publication algorithm.
- Proof-handle lifetime and reclamation implementation.
- Exact per-fact lowering-preservation record and transformation validation.
- Executable validator and conformance implementation.

## 3. D09 family independence

The two proof families remain non-substitutable:
- Profile Conformance Analysis is the sole PlaceNonApplicability producer.
- Source Ownership/Drop Cleanup Analysis is the sole OwnershipCleanupNonApplicability producer.
- Place proof cannot discharge cleanup obligations.
- Cleanup proof cannot establish Place non-applicability.
- GA-13 normal-return evidence remains a separate dependency.
- Type-level Int64 no-Drop property is necessary but not sufficient for function-level cleanup proof.
- Neither proof establishes purity, no effects, no divergence, or absence of runtime exceptional cleanup.

## 4. Environment and external-tool boundary

SESSION-009 applies to D09 producers and validators:
- no environment or external-tool input is implicit;
- any input capable of affecting a proof must be admitted and represented in the dependency closure;
- undeclared influence makes the affected proof non-reusable;
- secret values must not enter ordinary proof metadata;
- secret-dependent proofs are not reusable across sessions/processes absent a future secure protocol;
- external-tool provenance must identify tool/version, invocation/configuration, inputs and consumed output.

For a producer with no such inputs, the corresponding admitted dependency collections are empty. This is not permission to ignore hidden host-state influence.

## 5. Residual closure order

1. Close the exact 0085 producer-result, publication-generation, pass descriptor and dependency interfaces (FRONT-002/003/005/008/009).
2. Close the 0086 source snapshot, CompilationUnitId, dependency record and compatibility schemas (SESSION-001/002/007/008/009 and relevant cache decisions).
3. Close the 0088 VLU handle, atomic acceptance, current-snapshot compatibility and per-fact preservation contracts.
4. Reconcile D09 v0.2.0 field references with the accepted canonical schemas without introducing competing identity domains.
5. Only after owner schemas close, define executable proof validators and fixtures.
6. Only after Gate A/B authorization, implement the producer and consumer paths.

## 6. Status

- D09 applicability and proof subjects: Accepted within ICP-1 by CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0.
- Place and cleanup producer authority: Accepted within ICP-1 by CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001.
- D09 evidence schema v0.2.1: Proposed/non-normative.
- D09 proof issuance and independent validators: Open.
- FRONT-005/008/009 and 0085 producer lifecycle schemas: Open.
- SESSION-001/002/007/008/009 concrete identity/dependency schemas: Open.
- VLU/0088 implementation and preservation schemas: Open.
- Gate A and Gate B: Open.
- Compiler implementation progress: 1/10 (10%).

## 7. Changelog

- **0.1.0 — 2026-12-25:** Cross-checks D09 v0.2.0 against 0085/0086/0088 and accepted VLU decisions; records aligned invariants and residual integration blockers. No normative decision or implementation authorization.


## 8. Current D09 source/proof/fixture reconciliation — 2026-12-25

The current normative source baseline is CYR-SPEC-P1-01 v0.40.0. The accepted D09 applicability and exact source-unit proof subjects are recorded in CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0. The independent producers remain as selected by CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001.

The D09 evidence schema is now v0.2.1, still Proposed/non-normative. It reconciles the accepted proof-scope, producer, identity, source-snapshot, target-only compatibility, environment-admission and VLU function/module-context decisions. It does not settle the upstream 0085/0086/0088 schemas, proof API/serialization, validator algorithms or implementation.

Conformance Matrix v0.2.47 adds P1-D09-001…014 and updates P1-PLC-007/008 and P1-VER-009 to reflect accepted producer and VLU decisions. The matrix contains 376 unique scenarios, all Blocked. No D09 proof instance, producer, independent validator, VLU implementation or executable conformance is claimed.

Remaining D09 blockers:
- FRONT-002/003/005/008/009: canonical frontend pass descriptor, typed artifact, fact handle, dependency and invalidation interfaces;
- SESSION-001/006/007/009 and SESSION-012: concrete identity, source snapshot, dependency graph, admitted-input and cache compatibility interfaces;
- CYR-DOC-0088: VLU candidate/accepted handle, capability, atomic closure/publication, lifetime and lowering-preservation interfaces;
- CYR-DOC-0027/0083: applicable source ownership/Place/Drop semantic details outside the accepted ICP-1 non-applicability envelope;
- independent Place and cleanup proof validators, executable producer/validator implementation and compiler-generated conformance.

GA-16 public code strings and SCC grouping are accepted; remaining localization/rendering/display/external-coordinate/independent-error precedence decisions are not D09 schema dependencies. Gate A and Gate B remain Open; compiler implementation progress remains 1/10 (10%).

- **0.2.0 — 2026-12-25:** Reconciles D09 with source authority v0.40.0, proof-scope decision v0.2.0, schema v0.2.1 and conformance matrix v0.2.47. No proof issuance, validator implementation or gate closure is claimed.
