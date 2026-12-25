# Cyrastra P1-01 — Evidence Producer Authority / Conformance Fixture Coverage Audit

**Document ID:** CYR-P1-01-EVIDENCE-FIXTURE-COVERAGE-AUDIT  
**Version:** 0.1.0  
**Date:** 2026-12-25  
**Status:** Engineering audit / Proposed; non-normative; no owner decisions  
**Branch:** `develop`  
**Inputs:** Gate B Evidence Producer Authority Matrix v0.1.0; Conformance Fixture Matrix v0.1.1; Gate A/B canonical decision registers and owning specifications.

## 1. Executive conclusion

The original Conformance Fixture Matrix v0.1.0 contained 84 scenarios. It covered most language and backend domains, but its coverage was not sufficiently explicit for the producer/validator/lifecycle distinctions introduced in the Evidence Producer Authority Matrix.

The matrix has therefore been reconciled as v0.1.1, retaining all original IDs and adding ten blocked fixtures. The result is 94 proposed fixture scenarios. None is executable, implemented or passing. This audit is a traceability assessment, not Gate closure or implementation authorization.

## 2. Coverage mapping

| Authority family | Existing fixture coverage | Coverage assessment | Remaining gap / disposition |
|---|---|---|---|
| EA-01 Snapshot compatibility | P1-VER-003, P1-ABI-006 | Partial | No direct cross-snapshot frontend/VLU evidence test; added P1-VER-009 |
| EA-02 Source-profile conformance | P1-PLC-001/002 indirectly | Insufficient | No general exact-source-unit profile completeness proof; added P1-SEM-019 |
| EA-03 Syntax and recovery | P1-LEX-001…008; P1-PAR-001…006 | Covered at scenario level | Still blocked by grammar/lexical decisions; recovery-to-VLU acceptance needs normative schema |
| EA-04 Declaration and binding | P1-SEM-001…010 | Covered at scenario level | Symbol identity scope and resolver completeness remain owner-open |
| EA-05 Source Type/signature | P1-SEM-011…018; P1-IR-013/014 | Partial | Added explicit producer identity and canonical SourceTypeId scenario P1-SEM-020 |
| EA-06 Selected operation/call graph | P1-SEM-006…014; P1-IR-007…009 | Covered at scenario level | Operation selection and graph-completeness evidence schema remain open |
| EA-07 Source CFG/reachability/exits | P1-CFG-001…009 | Partial | Existing cases cover graph outcomes, not explicit source-CFG producer identity/completeness |
| EA-08 Effects/divergence/normal return | P1-CFG-004…007; P1-IR-012 | Partial | Explicit producer/dependency/freshness requirement added as P1-CFG-010 |
| EA-09 Place/ownership/Move/Borrow/Drop | P1-PLC-005/006; P1-CFG-009 | Partial | Existing cases are obligation-focused; source fact completeness and producer authority remain open |
| EA-10 PlaceNonApplicability | P1-PLC-001…004 | Partial | Evidence sufficiency is tested conceptually, but sole producer authority is unresolved; P1-PLC-007 added |
| EA-11 CleanupNonApplicability | P1-PLC-006; P1-CFG-009 | Insufficient | No independent cleanup non-applicability proof; added P1-PLC-008 |
| EA-12 Source provenance | P1-IR-015; P1-VER-008 | Partial | No explicit provenance producer/snapshot binding fixture; remains an uncovered schema-level obligation |
| EA-13 Source-to-IR mapping | P1-IR-014/015; P1-VER-001/008 | Partial | No complete preserve/recompute/invalidate disposition contract; added P1-IR-016 |
| EA-14 VLU acceptance | Indirectly P1-PLC-002/003 and P1-SP-002 | Insufficient | No atomic boundary test for missing/unknown/conflicting/stale facts; added P1-VER-009 |
| EA-15 Logical IR structure/type/CFG | P1-IR-001…015; P1-CFG-001…009 | Covered at scenario level | Owner schemas and verifier domains remain open |
| EA-16 Post-IR analysis lifecycle | P1-VER-003/008 | Partial | Explicit pass-analysis invalidation fixture added as P1-VER-010 |
| EA-17 PPP validation | P1-SP-001…006 | Partial | Input authority/completeness and selected-route dependency closure made explicit in P1-SP-007 |
| EA-18 ABI classification/result transport | P1-ABI-001…008; P1-SP-005 | Partial | Target-profile mutation/invalidation made explicit in P1-ABI-009 |

## 3. Added fixture inventory

The v0.1.1 matrix adds:
- P1-SEM-019 — exact source-profile conformance coverage.
- P1-SEM-020 — canonical SourceTypeId producer identity.
- P1-CFG-010 — explicit effect/normal-return summary provenance and freshness.
- P1-PLC-007 — owner-selected PlaceNonApplicability proof producer.
- P1-PLC-008 — independent CleanupNonApplicability proof.
- P1-VER-009 — atomic fail-closed VLU acceptance.
- P1-IR-016 — per-fact lowering preservation/recompute/invalidation disposition.
- P1-VER-010 — post-IR analysis invalidation.
- P1-SP-007 — PPP input evidence and route validation.
- P1-ABI-009 — target ABI profile change invalidation.

All ten remain Blocked. Their expected outcomes are conditional and do not resolve any underlying owner decision.

## 4. Explicit residual gaps

The following obligations remain not directly represented by a dedicated fixture and should be addressed only when the owning contracts are stable enough to define exact expected results:

1. **Provenance producer completeness:** exact SourceSpan/SourceOrigin identity, generated/synthetic origin and source-map transformation lineage. Existing P1-IR-015/P1-VER-008 cover loss, not full producer completeness.
2. **Source CFG producer completeness:** exact source CFG identity, edge/exit taxonomy, reachability domain and snapshot binding.
3. **Frontend dependency invalidation:** a single upstream edit invalidates all and only dependent binding/type/call/effect/Place/VLU artifacts. Existing P1-VER-003 covers IR mutation, not full frontend dependency propagation.
4. **Diagnostic provenance:** a rejected evidence object reports the owning producer, fact ID, subject, snapshot and failure state without relying on unstable full diagnostic strings.
5. **Atomic publication and concurrency:** no consumer observes a partially published producer result or mixed-snapshot dependency set.
6. **Unknown vs Unsupported vs Invalid vs Stale:** the error-state distinctions must be testable once the canonical fact/VLU status model is accepted.
7. **Independent validator trust boundary:** malformed or forged producer metadata is rejected; validators do not accept self-asserted authority or silently repair facts.
8. **Cleanup across all admitted exit kinds:** positive and negative cleanup obligations depend on the final call/effect/CFG exit model.

These are audit findings, not authorization to create a speculative evidence schema. They should be added to the fixture matrix after the corresponding owner contracts settle.

## 5. Lifecycle and status controls

- The original 84 IDs are retained without renumbering.
- Ten new fixtures are added; total scenario count is 94.
- All scenarios remain Blocked until their canonical owner decisions and schemas close.
- No fixture is marked Ready-for-implementation, Implemented or Passing.
- The Stage 0 bootstrap CI remains infrastructure-only and cannot be cited as conformance evidence.
- A future test must record spec version, decision IDs, compiler build ID, source/configuration snapshot, target/ABI profile and exact run result.

## 6. Gate and implementation state

- Gate A: Open.
- Gate B: Open.
- GA-05: Open / blocking.
- PlaceNonApplicability sole producer: unresolved owner choice.
- CleanupNonApplicability proof route: unresolved.
- VLU, lowering preservation and post-IR invalidation schemas: Open.
- PPP-vs-ABI-only/no-call route: Open.
- No source compiler implementation or executable conformance tests were added.
- Compiler implementation progress remains **1/10 (10%)**.

## 7. Changelog

- **2026-12-25:** Reconciled the 18 authority families against the existing fixture inventory, identified partial/insufficient coverage and extended the fixture matrix with ten blocked cases. Recorded eight residual coverage gaps. No owner decision, gate status or implementation milestone changed.


## 8. Current D09 producer and fixture coverage reconciliation — 2026-12-25

Sections 2–6 above record the state before the owner decisions completed later on 2026-12-25. Their historical statements that the Place/Cleanup producer authorities were unresolved are superseded by:
- CYR-DEC-GATEB-PLACE-NA-001: Frontend Profile Conformance Analysis is the sole PlaceNonApplicability producer.
- CYR-DEC-GATEB-CLEANUP-NA-001: Source Ownership/Drop Cleanup Analysis is the sole OwnershipCleanupNonApplicability producer.
- CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0: exact complete source-unit subjects, ICP-1 role inventory, independent proof families and single normal-source-exit cleanup coverage are Accepted.

The current evidence schema is CYR-P1-01-D09-EVIDENCE-SCHEMA v0.2.3, Proposed/non-normative. It does not authorize implementation or proof issuance. Independent validators, canonical 0085/0086/0088 hosting interfaces and executable producer/validator paths remain Open.

Conformance Matrix v0.2.49 adds P1-D09-001…014 and updates P1-PLC-007/008 and P1-VER-009. The suite now contains 376 unique scenarios, all Blocked. The ten earlier additions P1-SEM-019…P1-ABI-009 remain design scenarios, not passing tests. Provenance producer completeness, source CFG producer completeness, atomic publication/concurrency and independent validator trust-boundary implementation remain residual Gate B work.

Current status: Gate A and Gate B Open; no D09 proof instance or compiler implementation is claimed; compiler progress remains 1/10 (10%).

- **0.2.0 — 2026-12-25:** Reconciles historical producer-authority findings with accepted D09 producer/scope decisions and matrix v0.2.47. No gate closure or implementation milestone changed.


## 9. Historical fixture-status wording correction — 2026-12-25

Conformance Matrix v0.2.49 corrects the stale historical note that earlier fixture additions did not decide D09 producer authority. Current producer authorities and proof subjects are Accepted by CYR-DEC-GATEB-PLACE-NA-001, CYR-DEC-GATEB-CLEANUP-NA-001 and CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0. Matrix v0.2.49 retains 376 unique scenarios, all Blocked. The current integration audit is v0.2.3 and Evidence Producer Authority Matrix is v0.2.12. No proof issuance, executable validation or implementation is claimed.


## 10. Accepted D09 logical schema coverage — 2026-12-25

CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001 accepts CYR-P1-01-D09-EVIDENCE-SCHEMA v0.3.0 as the normative logical evidence contract. The accepted surface includes immutable shared envelopes, separate Place/Cleanup payloads, complete role coverage, producer outcome versus independent validator verdict, owner-resolved identity references, dependency/freshness rules, VLU consumption and per-fact lowering preservation. Concrete 0085/0086/0088 hosting schemas, algorithms, APIs, proof issuance, independent validator implementation and executable conformance remain Open.

Conformance Matrix v0.2.50 adds P1-D09-015…018, for 380 unique scenarios total, all Blocked. No D09 proof instance or passing executable test is claimed.


## 11. VLU/lowering current-contract reconciliation — 2026-12-25

CYR-DEC-0088-VLU-001 v0.3.1 and CYR-DOC-0088 v0.4.0 now explicitly consume the accepted D09 logical schema v0.3.0 and proof-scope decisions. Remaining gaps are concrete VLU capability/handle schema, atomic publication and dependency pinning, handle lifetime/reclamation, lowering-preservation record encoding, producer/validator algorithms and executable tests. The D09 integration audit is v0.2.5; Evidence Producer Authority Matrix is v0.2.14; Conformance Matrix v0.2.50 contains 380 unique scenarios, all Blocked.
