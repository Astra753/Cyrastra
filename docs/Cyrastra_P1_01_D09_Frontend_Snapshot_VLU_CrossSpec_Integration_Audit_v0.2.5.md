# Cyrastra P1-01 D09 / Frontend / Snapshot / VLU Cross-Specification Integration Audit — 2026-12-25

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
- CYR-DEC-GATEB-PLACE-NA-001, CYR-DEC-GATEB-CLEANUP-NA-001 and CYR-DEC-P1-01-D09-PROOF-SCOPE-001.

The D09 schema remains Proposed/non-normative. This audit does not make it normative.

## 2. Integration findings

### 2.1 CYR-DOC-0085 — producer lifecycle

**Consistent foundations:**
- §9 requires every downstream semantic fact to have an authoritative producer, subject/scope, snapshot context, prerequisites, validity/invalidation contract, query/representation and failure/unknown state.
- §10 requires each transformation to preserve, update, recompute or invalidate metadata explicitly.
- §11–12 reject invalid/recovery artifacts as successful lowering input and require stage barriers.
- §13 requires conservative invalidation where dependencies are uncertain.

D09 v0.2.0's distinct proof producers, immutable producer results, direct/transitive dependency references, complete role manifests, explicit failure states and independent validators fit these requirements.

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

D09 v0.2.2 binds source-semantic and complete snapshot identities separately, preserves source revision/provenance, excludes TargetContextId by default, and includes explicit admitted environment/external-tool dependency references.

**Open integration gaps:**
- SESSION-001: concrete identity encodings, allocation, collision policy, canonical serialization and persistence.
- SESSION-002: CompilationUnitId conceptual meaning is Accepted; concrete representation, allocation, collision policy, serialization and persistence remain Open.
- SESSION-007/008/009: concrete source snapshot, target descriptor and admitted environment/tool dependency schemas.
- SESSION-012 and related cache/reuse decisions: cache integrity, compatibility and cross-session reuse.
- SESSION-006: package/project/workspace graph authorities and graph revision semantics.

The D09 proposal's opaque references must resolve through 0086. CompilationUnitId is the accepted conceptual ICP-1 unit identity under SESSION-002; the D09 schema does not define its representation or mint a competing domain. SnapshotId, SourceRevision, SourceSnapshotId, dependency-graph identities and TargetContextId remain separate owner-defined domains.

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
4. Complete field-by-field conformance review of D09 v0.2.2 against the canonical 0085/0086/0088 owner schemas once their concrete interfaces are approved; do not introduce competing identity domains.
5. The proof fixture design is now mapped in Conformance Matrix v0.2.47; after owner schemas close, define and implement independent executable validators.
6. Only after Gate A/B authorization, implement the producer and consumer paths.

## 6. Status

- D09 applicability and proof subjects: Accepted within ICP-1.
- Place and cleanup producer authority: Accepted within ICP-1.
- D09 evidence schema v0.2.0: Proposed/non-normative.
- D09 proof issuance and independent validators: Open.
- FRONT-005/008/009 and 0085 producer lifecycle schemas: Open.
- SESSION-001/002/007/008/009 concrete identity/dependency schemas: Open.
- VLU/0088 implementation and preservation schemas: Open.
- Gate A and Gate B: Open.
- Compiler implementation progress: 1/10 (10%).

## 7. Changelog

- **0.1.0 — 2026-12-25:** Cross-checks D09 v0.2.0 against 0085/0086/0088 and accepted VLU decisions; records aligned invariants and residual integration blockers. No normative decision or implementation authorization.


## 8. Current D09 identity and schema status — 2026-12-25

SESSION-002 accepts the conceptual ICP-1 CompilationUnitId domain and one-physical-source-file/one-unit granularity. Its concrete representation, allocation, collision policy, serialization and persistence remain Open. D09 uses an opaque typed reference to that owner-defined domain; it does not create SourceUnitId or a competing CompilationUnitId.

D09 schema v0.3.0 corrects the residual historical v0.29.0 source-baseline note and the stale statement that CompilationUnitId itself is unaccepted. It remains a Proposed logical schema, not a wire format. The 0085 producer-result/publication and pass/fact lifecycle interfaces, 0086 concrete identity/dependency/compatibility schemas and 0088 VLU capability/atomic acceptance/preservation interfaces remain upstream blockers.

The D09 conformance fixture design is mapped in matrix v0.2.50 (376 unique scenarios, all Blocked). The 14 new P1-D09 fixtures exercise proof completeness, family independence, source exits, GA-13 dependency, snapshot compatibility, target-only reuse, environment admission, module context and atomic publication. These remain unexecuted scenarios.

- **0.2.1 — 2026-12-25:** Corrects CompilationUnitId status, updates D09 schema to v0.2.2 and records the mapped 14-fixture D09 coverage. No proof issuance, executable validator or gate closure is claimed.


## 9. D09 current schema-field and fixture baseline — 2026-12-25

The current Proposed schema is v0.2.3. Its current unit reference field is compilation_unit_identity_ref, resolving to the accepted conceptual CompilationUnitId domain under SESSION-002. The field is an opaque typed reference; concrete identity representation and allocation remain Open. The current conformance matrix is v0.2.49 with 376 unique Blocked scenarios. No proof schema, producer or validator implementation has been accepted or executed.

- **0.2.2 — 2026-12-25:** Updates D09 schema to v0.2.3 and conformance baseline to v0.2.48; clarifies current unit-reference field name.


## 10. Historical fixture-note reconciliation — 2026-12-25

Conformance Matrix v0.2.49 clarifies that its early v0.1.1 statement that D09 producer authority was undecided is historical and superseded by the accepted Place/Cleanup producer and proof-scope decisions. The matrix still contains 376 unique scenarios, all Blocked. D09 evidence schema v0.3.0 remains Proposed; VLU and proof issuance remain unimplemented.

- **0.2.3 — 2026-12-25:** Updates current matrix baseline to v0.2.49 and corrects historical D09 producer-status wording.


## 11. Accepted logical D09 schema and current conformance baseline — 2026-12-25

CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001 accepts D09 evidence schema v0.3.0 as the normative logical contract for the two proof families. This closes the logical envelope, payload, status, completeness, invalidation, VLU consumption and lowering-preservation design. It does not close concrete 0085/0086/0088 interfaces, identity encoding, APIs, algorithms, proof issuance, independent validator implementation or executable conformance.

Conformance Matrix v0.2.50 contains 380 unique scenarios, all Blocked, including P1-D09-015…018 for schema versioning, producer/validator state separation, owner-resolved identity references and lowering preservation.

- **0.2.4 — 2026-12-25:** Records accepted logical D09 schema v0.3.0 and conformance matrix v0.2.50; implementation/issuance remain Open.


## 12. VLU addendum and lowering-owner specification reconciliation — 2026-12-25

CYR-DEC-0088-VLU-001 v0.3.1 now reconciles its "not decided" list with accepted ICP-1 source/ABI/D09 decisions. Remaining Open items are explicitly scoped to general-language extensions and implementation beyond the accepted ICP-1 profile. CYR-DOC-0088 v0.4.0 adds a current D09 integration section: accepted proof scope, separate producers, normative logical schema v0.3.0, function-VLU/module-context consumption and the remaining concrete hosting interfaces.

The current logical D09 schema is accepted; the concrete VLU capability/handle, atomic dependency pinning/publication algorithm, lifetime/reclamation and lowering-preservation record encoding remain Open. The current conformance matrix remains v0.2.50 with 380 unique scenarios, all Blocked.

- **0.2.5 — 2026-12-25:** Records VLU addendum v0.3.1 and CYR-DOC-0088 v0.4.0 current D09 reconciliation. No proof issuance or implementation claimed.
