<!-- CYR-DOC-0087 | v0.2 | New edition; original v0.1 owner-declared lost -->

# Cyrastra Frontend Pipeline Conformance & Verification Specification v0.2

- **Canonical ID:** CYR-DOC-0087
- **Legacy ID:** 94114
- **Version:** 0.2
- **Lifecycle:** Draft / Proposed
- **Source status:** Original v0.1 — Lost — Owner Declared. This v0.2 is a new edition, not a recovered or reconstructed copy.
- **Provenance:** Authored 2026-12-19 from the surviving registry summary, Source Verification Matrix, master archive v1.2, and current frontend, session, lowering, and IR contracts. The independent original specification text is unavailable.
- **Related specifications:** CYR-DOC-0002, 0003, 0008, 0009, 0011, 0016, 0025, 0026, 0027, 0083, 0084, 0085, 0086, 0088, 0092, 0093.
- **Last updated:** 2026-12-19

> **Status notice:** This document proposes frontend-specific conformance and verification contracts. It does not claim that a test harness, compiler frontend, test corpus, fuzzing infrastructure, or executable conformance suite is implemented. New requirements remain Draft / Proposed until reviewed and accepted.

## 1. Purpose

This specification defines how Cyrastra frontend behavior is verified across individual passes, semantic stages, representation transitions, compilation sessions, and the frontend-to-IR boundary.

**A frontend result is conformant only when its representation, semantic facts, diagnostics, provenance, and validity state satisfy the contract of the stage that produced it and remain valid for the compilation snapshot in which they are consumed.**

It turns frontend stage and representation contracts into testable obligations. It does not replace project-wide QA or compiler-wide validation infrastructure.

## 2. Scope and non-goals

### 2.1 In scope

- Conformance levels for frontend passes, stages, representations, sessions, and lowering handoff.
- Fixture identity, provenance, configuration, and expected-result declarations.
- Structural, semantic, diagnostic, differential, property-based, fuzz, and regression oracles.
- Stage-barrier and representation-invariant verification.
- Semantic fact ownership, preservation, invalidation, and recomputation tests.
- Error recovery and invalid-input behavior.
- Determinism, reproducibility, isolation, and incremental invalidation tests.
- Cross-stage and frontend-to-IR integration tests.
- Failure classification, evidence capture, and regression promotion.

### 2.2 Explicit non-goals

This document does not define the complete QA process, test runner, CI service, report schema, source grammar, type/ownership rules, concrete AST/IR schema, parser/type-checker implementation, general IR optimizer suite, or target-specific machine-code/LLVM conformance.

CYR-DOC-0009 owns general QA strategy; CYR-DOC-0016 owns compiler-wide validation infrastructure. CYR-DOC-0087 owns frontend-specific test obligations and their expected semantic oracles.

## 3. Terminology

- **Conformance fixture:** identified input plus source/configuration context, execution mode, and expected observations.
- **Pass conformance test:** verifies one pass against its preconditions, outputs, authority, diagnostics, and invalidation contract.
- **Stage conformance test:** verifies a stage's input/output contract and stage-barrier invariants.
- **Pipeline integration test:** verifies composition of stages and consistency of shared semantic facts.
- **Lowering conformance test:** verifies checked frontend artifacts against CYR-DOC-0088.
- **Oracle:** independently specified method for deciding whether an observed result is acceptable.
- **Expected diagnostic:** assertion over stable diagnostic identity/category/severity and source attribution; wording is not the primary compatibility key.
- **Reference semantics:** independently defined evaluator or trusted model for a deliberately bounded language subset.
- **Test provenance:** source version, fixture revision, compiler build, target/configuration, and oracle identity needed to reproduce a result.

## 4. Responsibility and authority boundaries

| Concern | Normative owner | CYR-DOC-0087 responsibility |
|---|---|---|
| General test strategy | CYR-DOC-0009 | Specialize for frontend behavior |
| Compiler-wide validation infrastructure | CYR-DOC-0016 | Declare frontend harness capabilities and evidence needs |
| Lexing, parsing, syntax AST | CYR-DOC-0002 | Test parser outputs and recovery without redefining grammar |
| Semantic analysis | CYR-DOC-0003 | Test results against authoritative rules |
| Type and expression semantics | CYR-DOC-0025 and dependents | Test type facts and explicit error states |
| Control flow | CYR-DOC-0026 and CFG contracts | Test control-flow and evaluation facts |
| Place, ownership, borrow, Move, Drop | CYR-DOC-0027 and 0083 | Test facts without inventing their semantics |
| Representation identity/provenance | CYR-DOC-0084 | Assert identity and source provenance |
| Frontend stages and pass lifecycle | CYR-DOC-0085 | Derive test boundaries from pass/stage contracts |
| Snapshot/session isolation | CYR-DOC-0086 | Test compatibility, isolation, cancellation, invalidation |
| Frontend-to-IR lowering | CYR-DOC-0088 | Verify handoff and semantic preservation |
| IR analysis/pass lifecycle | CYR-DOC-0092/0093 | Ensure frontend facts are consumed only under valid contracts |

A test oracle must obtain expected language behavior from the specification that owns it. A fixture is evidence of an expected result, not an independent normative specification. If a fixture conflicts with its owner specification, report the conflict; do not make disputed behavior normative by repetition.

## 5. Conformance levels

Passing a lower level does not imply passing a higher one.

1. **Representation:** structural, identity, type-annotation, and provenance invariants.
2. **Pass:** declared input, output, authority, mutation, diagnostics, and invalidation contracts.
3. **Stage:** exit conditions and stage-barrier verifier.
4. **Pipeline:** semantic consistency across composed stages and representation transitions.
5. **Session:** snapshot attribution and isolation across incompatible projects/sessions.
6. **Lowering boundary:** checked-input acceptance and semantic preservation.
7. **Robustness:** safe behavior for malformed, incomplete, cancelled, or mutated inputs.

A report must state the level exercised. A pass-level test is not end-to-end conformance.

## 6. Fixture contract

Each maintained fixture should identify:
- stable fixture ID and revision;
- test category and conformance level;
- source files/generated inputs;
- language edition and feature flags;
- target/configuration where relevant;
- expected stage/pass and artifact kind;
- structural assertions and semantic facts, including explicit unknown/error states;
- expected diagnostics and source attribution;
- expected success, rejection, or partial-recovery outcome;
- oracle type/version;
- fixture dependencies, provenance, and update rationale.

The serialized manifest format is Open. Until approved, implementations may use different formats if required information can be preserved and exported.

Fixtures should be minimal while preserving the semantic condition under test. Multi-feature fixtures must declare their interaction dependencies. The corpus must distinguish valid, invalid, recoverable/partial, boundary, and unsupported/unresolved inputs. Negative tests pass only when rejection or recovery matches the owning contract. Exact diagnostic wording is asserted only when wording itself is under test.

## 7. Required test levels and coverage

### 7.1 Pass-level tests

For each frontend pass, test accepted/rejected input representations, prerequisites and missing-fact behavior, output invariants, produced facts, mutation scope, preservation claims, invalidation, determinism, diagnostics, failure propagation, and recovery-node behavior. A pass does not pass merely because it does not crash.

### 7.2 Stage-level tests

For every logical stage in CYR-DOC-0085, verify preconditions, input/output representation, exit conditions, semantic authority, provenance, stage-barrier behavior, diagnostics/failure state, and handling of missing, stale, or invalid dependencies. Logical stages need not map one-to-one to executable test targets.

### 7.3 Representation-transition tests

At minimum, test:
- source text → syntax AST;
- AST → resolved representation;
- resolved → typed representation;
- Typed AST → Frontend IR;
- checked Frontend IR → lowering input.

Assert preservation or explicitly specified transformation of identities, source spans, synthetic provenance, type facts, symbol bindings, control-flow facts, Place/ownership facts, and error states under CYR-DOC-0084/0088.

### 7.4 Pipeline integration tests

Exercise interactions not validated by isolated passes: name resolution followed by type analysis; type analysis/control-flow interaction; ownership/Place analysis over branches, loops, and partial initialization; normalization preserving evaluation order; recovery followed by independent analysis; incremental edits invalidating dependent stages; checked frontend artifacts crossing the lowering boundary. Version the feature matrix as accepted language semantics evolve.

### 7.5 Session and incremental tests

Tests derived from CYR-DOC-0086 must cover projects with overlapping names but distinct identities; concurrent/interleaved incompatible snapshots; source/configuration mutation and invalidation; cache reuse only with compatible dependencies; stale artifact rejection by lowering; cancellation/failure without false-success publication; and equivalent clean/incremental compilations producing equivalent frontend semantics. These validate contracts, not a particular executor/cache implementation.

## 8. Oracle model

- **Structural oracle:** representation well-formedness, identity-domain separation, graph consistency, required fields, verifier invariants. Structural validity alone does not prove semantic correctness.
- **Semantic oracle:** facts checked against the owning specification or an independently maintained reference model; proven facts must be distinguished from unknown, unresolved, invalid, and recovery states.
- **Diagnostic oracle:** stable identity/category, severity, source span, related locations, and snapshot/session attribution. Wording/order are tested only when required.
- **Differential oracle:** compare observable behavior with an independent reference evaluator for a bounded subset; record excluded features, runtime assumptions, and limitations. Two paths sharing the same defect do not constitute independent proof.
- **Property-based/metamorphic oracle:** generate constrained inputs and assert invariants or approved equivalence relations. Never assume reordering is harmless unless the language contract guarantees it.
- **Fuzzing oracle:** target parser robustness, recovery invariants, semantic-analysis termination, verifiers, and safe malformed-input rejection. Findings require reproducible inputs and classification.

## 9. Semantic fact and invalidation verification

For each fact under test, identify its authoritative producer, subject/scope, snapshot/revision, prerequisites, relevant consumers, expected validity after mutations, and whether it is preserved, recomputed, or invalidated.

Required negative assertions:
- missing evidence is not positive permission;
- stale type, symbol, CFG, Place, borrow, or alias facts are not consumed as current;
- changing a dependency invalidates dependent results before reuse;
- stable node identity does not automatically preserve attached semantic facts;
- invalid/recovery nodes cannot cross valid-only barriers as ordinary valid nodes.

## 10. Error recovery and failure behavior

Distinguish expected program rejection, recoverable frontend error with partial artifacts, internal compiler error, verifier failure, stale/incompatible artifact rejection, cancellation/resource-limit termination, and harness/oracle failure.

A harness failure is not a compiler pass. A compiler crash is not an expected diagnostic unless a crash-containment test explicitly requires process isolation. Invalid input must not yield an artifact marked fully checked or published for normal lowering.

## 11. Determinism and reproducibility

Equivalent source/configuration snapshots, compiler builds, and target contexts should produce equivalent frontend semantics and stable outcomes. Detect order-dependent resolution where determinism is required, nondeterministic diagnostic attribution, stale cache results, session contamination, hidden filesystem/scheduling dependencies, and irrelevant environmental inputs.

Normalize only explicitly non-semantic fields; normalization must not hide differences in semantic facts, identity relations, diagnostic attribution, or lowering obligations. Failure reports must capture compiler build, fixture revision, snapshot, target, configuration, and relevant dependency state.

## 12. Regression lifecycle

A confirmed defect should become a minimal regression fixture when practical. Record the violated contract/owner, failure class, affected stage/pass, reproducer, expected corrected observation, and test/oracle category.

When a specification changes, affected fixtures must be reviewed. Updating expected output requires a linked decision or rationale; silently changing it to make a failing test pass is prohibited.

## 13. Minimum conformance matrix

| Area | Minimum assertion | Required evidence |
|---|---|---|
| Parser output | Syntax tree and recovery states satisfy parser contract | Structural fixtures |
| Name resolution | References bind to correct stable symbol identity | Semantic fixtures |
| Type analysis | Resolved types and explicit error states are correct | Semantic fixtures |
| Control flow | Branch/loop/exit facts match source semantics | CFG fixtures |
| Ownership and Place | Move/borrow/initialization/Drop follow owner contracts | Ownership fixtures |
| Normalization | Evaluation order and provenance are preserved | Transition fixtures |
| Stage barriers | Invalid/incomplete outputs are not marked fully checked | Verifier tests |
| Fact invalidation | Mutations invalidate dependent facts before reuse | Incremental tests |
| Session isolation | Incompatible sessions/projects do not share mutable semantic results | Isolation tests |
| Diagnostics | Stable identity and source/session attribution are correct | Diagnostic fixtures |
| Lowering handoff | Only compatible checked artifacts are accepted | Integration tests |
| Robustness | Malformed inputs fail safely and reproducibly | Fuzz/regression corpus |

This is a minimum contract, not evidence of implementation coverage.

## 14. Open decisions

All remain Open:

- **FPC-001:** Canonical fixture manifest format/schema versioning.
- **FPC-002:** Stable fixture ID allocation/naming.
- **FPC-003:** Granularity of pass-level versus stage-level targets.
- **FPC-004:** Reference semantics scope and trusted implementation.
- **FPC-005:** Diagnostic compatibility fields/normalization.
- **FPC-006:** Golden artifact serialization/semantic comparison.
- **FPC-007:** Property-testing framework and generation constraints.
- **FPC-008:** Fuzzing engines, limits, corpus storage, minimization.
- **FPC-009:** Approved metamorphic relations per construct.
- **FPC-010:** Differential testing model and supported subset.
- **FPC-011:** Incremental mutation matrix/cache observability.
- **FPC-012:** Determinism guarantees across targets/hosts/schedules.
- **FPC-013:** Failure taxonomy mapping to CYR-DOC-0008/0016.
- **FPC-014:** Conformance report schema/evidence retention.
- **FPC-015:** Promotion criteria for provisional tests.
- **FPC-016:** Coverage thresholds and semantic coverage measurement.
- **FPC-017:** Flaky-test quarantine/re-enablement.
- **FPC-018:** Trust/isolation for third-party fixtures.
- **FPC-019:** Multi-target fixture selection/expected results.
- **FPC-020:** Partial compilation and independent valid-unit policy.
- **FPC-021:** Fixture/oracle compatibility across compiler versions.
- **FPC-022:** Expected-result updates after accepted semantic changes.
- **FPC-023:** Cross-checking frontend results against lowering/runtime.
- **FPC-024:** Publication/retention of fuzz/property/regression corpora.
- **FPC-025:** Exit criteria for frontend conformance.

## 15. Cross-specification review — 2026-12-19

### 15.1 Evidence reviewed

CYR-DOC-0084/0085/0086/0088/0092/0093 v0.2; available registry summaries for CYR-DOC-0002/0003/0008/0009/0011/0016; master archive v1.2 and the surviving registry summary for original CYR-DOC-0087.

### 15.2 Findings

- **CF-0087-01 — Frontend-specific scope:** consistent with general QA/compiler validation ownership; this document defines frontend obligations rather than a second general test infrastructure.
- **CF-0087-02 — Pass/stage boundaries:** consistent with CYR-DOC-0085; logical stages need not map one-to-one to executable targets.
- **CF-0087-03 — Representation assertions:** consistent with CYR-DOC-0084; identity, provenance, and facts are tested without redefining representation semantics.
- **CF-0087-04 — Snapshot and invalidation:** consistent with CYR-DOC-0086; tests require snapshot attribution and reject stale reuse.
- **CF-0087-05 — Lowering handoff:** consistent with CYR-DOC-0088; integration tests verify checked-input preconditions and semantic preservation.
- **CF-0087-06 — Analysis lifecycle:** compatible with CYR-DOC-0092/0093; frontend tests do not take over IR analysis authority.

**Result:** no direct contradiction was identified in available material. This is provisional consistency, not a complete compatibility proof. Full original semantic, diagnostics, QA, and validation specifications remain to be reconciled. No implementation or passing conformance suite is established.

### 15.3 Gaps and dependencies

- **GAP-0087-01:** Full CYR-DOC-0002/0003 review is required for authoritative parser/semantic oracles.
- **GAP-0087-02:** CYR-DOC-0008 must define stable diagnostic identity and attribution.
- **GAP-0087-03:** CYR-DOC-0009/0016 must be reconciled for harness ownership, report schema, and CI integration.
- **GAP-0087-04:** CYR-DOC-0011 must define IDE-specific partial/recovery expectations.
- **GAP-0087-05:** Ownership/type/control-flow matrices require accepted language semantics before expected outcomes can be finalized.
- **GAP-0087-06:** An executable fixture corpus and independent oracle implementations are required before conformance can be claimed.

## 16. Readiness criteria

Ready for owner review when scope is reconciled with CYR-DOC-0009/0016; each frontend stage/transition has an owner and testable exit condition; fixture metadata and oracles support implementation planning; semantic expectations trace to authoritative specifications; invalidation/isolation/diagnostic/lowering tests have explicit dependencies; and open decisions have reviewed statuses.

The frontend itself may be declared conformant only after an implementation exists, required fixtures are executable, results are reproducible, and agreed gates pass. Document completion alone is insufficient.

## 17. Changelog and recovery record

### v0.2 — 2026-12-19

- Created a new edition because original v0.1 is Lost — Owner Declared.
- Defined frontend-specific conformance levels, fixture obligations, oracle categories, invalidation, session isolation, lowering-boundary tests, and regression lifecycle.
- Separated frontend test obligations from general QA and compiler-wide validation.
- Added FPC-001…FPC-025 and provisional cross-spec findings.
- No implementation, executable test corpus, or passing conformance suite is claimed.


## 18. P1-01 semantic fact producer matrix — 2026-12-22

The [Frontend Semantic Fact Producer Matrix](../Cyrastra_P1_01_Frontend_Semantic_Fact_Producer_Matrix_2026-12-22.md) supplies a cross-specification checklist for conformance ownership: each fixture must identify the semantic authority, producer responsibility, subject/scope, snapshot/revision, prerequisites, result state, invalidation dependencies and consumer. It also distinguishes a producer result from a Typed AST annotation and from a VLU acceptance verdict.

This cross-link does not close FPC-001…025 or create executable fixtures. Producer APIs, independent semantic oracles and normative source fixtures remain dependent on the corresponding owner decisions and approved source profile. CYR-DOC-0087 v0.2 remains Draft / Proposed.
