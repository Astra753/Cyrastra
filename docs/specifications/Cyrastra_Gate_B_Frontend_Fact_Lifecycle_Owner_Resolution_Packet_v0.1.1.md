# Cyrastra Gate B — Frontend Fact Lifecycle Owner Resolution Packet

**Document ID:** CYR-GATE-B-FRONTEND-FACT-LIFECYCLE-OWNER-PACKET  
**Version:** 0.1.1  
**Date:** 2026-12-25  
**Status:** Owner-resolution packet / Proposed — non-normative; no FRONT decision approved  
**Canonical owner:** CYR-DOC-0085  
**Related owners:** CYR-DOC-0086, CYR-DOC-0087, CYR-DOC-0088, CYR-DOC-0092 and source semantic authorities  
**Branch:** `develop`

## 1. Purpose and non-claims

This packet prepares a bounded owner review for FRONT-001…025 in CYR-DOC-0085. It reconciles the frontend pass-manager contract with the Snapshot Identity Owner Resolution Packet, Evidence Producer Authority Matrix, Frontend Semantic Fact Producer Matrix and current P1-01 fixture matrix.

This is not a normative amendment to CYR-DOC-0085. It does not approve pass IDs, descriptor schemas, producer APIs, state enums, scheduling algorithms, concurrency primitives, cache formats or implementation. Every recommendation remains Proposed/Open. Gate A and Gate B remain Open.

The central rule is:

**CYR-DOC-0085 coordinates frontend work and frontend fact lifecycle; it does not become the semantic authority or producer for facts owned by source type, binding, CFG/effects, Place/ownership or other language contracts.**

## 2. Role separation

| Role | Responsibility | Authority boundary |
|---|---|---|
| Semantic authority | Defines meaning and admissibility of a fact | The owning language/semantic specification |
| Producer | Computes a typed result for an exact subject and dependency scope | One declared producer per fact family/result domain |
| Representation owner | Defines how facts are referenced by AST/Typed AST/Frontend IR | CYR-DOC-0084 and domain contracts |
| Frontend lifecycle coordinator | Schedules passes, tracks dependencies and coordinates frontend invalidation/publication | CYR-DOC-0085; cannot invent semantic facts |
| Session/snapshot coordinator | Issues/binds snapshot identities and checks compatibility | CYR-DOC-0086; cannot redefine fact semantics |
| Post-IR analysis coordinator | Manages IR analysis validity and invalidation | CYR-DOC-0092; frontend lifecycle remains with 0085 |
| Boundary validator | Checks completeness, authority, scope, snapshot compatibility and freshness | May reject; may not fill missing facts |
| Conformance oracle | Checks implementation against an accepted contract | CYR-DOC-0087; not a production semantic producer |

## 3. Proposed pass descriptor contract

CYR-DOC-0085 §6 already lists the needed descriptor dimensions. The following grouping makes those dimensions reviewable without choosing a serialized schema.

| Descriptor group | Required declaration |
|---|---|
| Identity/version | Stable pass identity, descriptor schema version, pass semantic/implementation version |
| Stage/representation | Logical stage, accepted input representation/version, produced representation/version |
| Scope | Unit of execution: source unit, module, declaration, function, expression or explicitly defined scope |
| Outputs | Fact families/results produced, subject domains, completeness conditions |
| Prerequisites | Required representations, facts, producer/schema versions and compatibility conditions |
| Authority | Semantic authority for each produced fact; no unowned fact family |
| Dependencies | Direct input facts, source revisions, profile/configuration/environment inputs and transitive closure reference |
| Access/mutation | Read scope, write scope, mutation capabilities, external side effects and transactional boundary |
| Failure/recovery | Unsupported input, invalid input, diagnostics, cancellation, internal failure and recovery-node policy |
| Preservation | Per-output disposition for consumed metadata: preserve, update, recompute or invalidate |
| Scheduling | Parallel-safety constraints, ordering edges, cycle membership/protocol if any |
| Determinism | Determinism claim and inputs that can affect output/diagnostic ordering |

**Recommendation FL-01:** require a complete descriptor before a pass can be scheduled in a conformance-relevant pipeline. Missing authority, prerequisite, mutation or dependency declarations are descriptor-invalid, not permissive defaults.

**Open choice:** whether descriptors are static compile-time registrations, generated metadata, runtime registrations or a combination. This packet does not choose.

## 4. Proposed fact result contract

A producer result must be distinguishable from its subject identity and from the snapshot that contains it.

Candidate required information:
- fact family and schema version;
- producer identity and producer semantic/implementation version;
- semantic authority identity/version;
- subject identity and scope;
- source/artifact revision and relevant CompilationSnapshotId;
- exact prerequisite result references and declared dependency closure;
- explicit outcome and completeness state;
- provenance and diagnostics;
- immutable publication/generation identity;
- preservation/recompute/invalidation disposition for transformations.

**Recommendation FL-02:** keep ProducerResultId, subject identity, CompilationSnapshotId and fact-family identity distinct. A SymbolId, TypeId, CFG ID or Place ID is not a producer result ID.

**Recommendation FL-03:** consumers receive immutable published results or typed references to them. They must not observe a producer's mutable working buffer.

**Open choice:** canonical result-state vocabulary and representation. At minimum, the contract must not collapse Valid, Error, Unknown, Unsupported, Invalid, Stale, Cancelled and InternalFailure into one success/failure boolean. Whether these are one enum or structured dimensions remains open.

## 5. Dependency and invalidation model

Each pass declares direct dependencies. The coordinator derives or validates the transitive dependency closure; it must not treat a partial declaration as complete.

**Recommendation FL-04:**
1. A pass may run only when all required inputs are available and compatible with the same accepted dependency context.
2. A result is reusable only when producer/schema compatibility, subject identity and complete dependency closure are proven.
3. A changed prerequisite invalidates dependent candidates transitively unless an owner-approved preservation rule is independently verified.
4. Unknown dependency impact causes conservative invalidation/recomputation.
5. A target-only change invalidates target-dependent facts/physical analyses but not source-semantic facts whose full dependency closure excludes target dimensions.
6. Invalidation is not a semantic producer and cannot convert an absent/unknown fact into NotApplicable.

**Boundary:** CYR-DOC-0086 owns snapshot identity and cross-snapshot compatibility. CYR-DOC-0085 owns frontend dependency lifecycle and invalidation propagation. Each semantic producer owns the meaning and correctness of its own output. CYR-DOC-0092 owns the corresponding post-IR analysis lifecycle.

## 6. Transactional publication and generation consistency

A producer may need to emit several mutually dependent facts, diagnostics and representation updates. Publishing them one by one risks exposing a mixed state.

**Recommendation FL-05:** define an explicit publication transaction for each declared producer output unit:
- compute into a private candidate result;
- validate producer identity, subject/scope, prerequisites, dependency closure and snapshot compatibility;
- verify all required outputs and internal cross-references;
- publish the complete candidate atomically as one immutable generation;
- on failure/cancellation/staleness, publish none of the candidate bundle;
- preserve the previous complete generation only if it remains valid for the current request; otherwise mark it unavailable/stale and schedule recomputation.

The exact transaction granularity (per pass, per function, per module or another declared scope) is an owner decision. No partial subset may be presented as complete merely because some outputs were produced.

**Recommendation FL-06:** every consumer query must bind to one compatible publication generation. A consumer must not combine fact A from generation N with fact B from generation N+1 unless an explicit compatibility relation proves the combination valid.

**Open choices:** commit protocol, storage model, rollback mechanics, memory reclamation and concurrent publication primitive. No lock-free or database transaction mechanism is selected.

## 7. Concurrency and mutation isolation

CYR-DOC-0085 allows independent passes to run concurrently only where dependencies and mutation scopes permit it.

**Recommendation FL-07:** scheduling eligibility requires:
- complete read and write scopes;
- no unresolved read/write or write/write conflict;
- immutable shared inputs or explicit synchronization/ownership;
- compatible snapshot and prerequisite generations;
- deterministic conflict resolution where order affects diagnostics or output;
- cancellation and failure propagation that cannot publish partial results.

A pass that mutates shared AST/Typed AST/Frontend IR state must declare that capability and its transaction scope. Prefer candidate outputs or disjoint write regions; do not assume two passes are safe because they target different logical stages.

Task, executor and OS-thread policy remain governed by the wider concurrency architecture and FRONT-015; this packet does not equate a task with a thread.

## 8. Stage barriers and downstream acceptance

A stage barrier is not merely “all scheduled passes finished”. It must validate the exact required output closure for the next consumer.

**Recommendation FL-08:** each barrier declares:
- the required representation and version;
- required fact families and exact subject coverage;
- accepted producer/schema versions;
- required snapshot/dependency compatibility;
- permitted recovery/error states;
- required freshness and provenance checks;
- validators and their authority;
- the downstream capabilities it may publish on success.

Barrier outcomes must preserve distinct states such as Accepted, Rejected, Incomplete, Unsupported and Stale (exact representation open). No barrier may convert Unknown or Missing into success.

A failed barrier blocks only the affected scope unless an approved transaction/module rule requires wider rejection. Partial compilation of independent valid units remains FRONT-014 and is not decided here.

## 9. Cyclic analyses and convergence

CYR-DOC-0085 §7.3 correctly forbids arbitrary pass ordering or undocumented repeated execution when semantic analyses depend cyclically on one another.

**Recommendation FL-09:** a cycle may be scheduled only after its owning semantic authorities define:
- the exact participating analyses and fact families;
- the monotonic/refinement relation or other convergence argument;
- the initial state and iteration semantics;
- a convergence/fixed-point predicate;
- resource/iteration bound;
- cancellation and non-convergence behavior;
- atomic publication rule for the converged result;
- invalidation dependencies when any cycle input changes.

The scheduler may coordinate an approved iterative protocol but may not invent the lattice, fixed point or semantic interpretation. Until an authority defines the protocol, the cycle is blocked rather than repeatedly executed heuristically.

## 10. Recovery, cancellation and diagnostics

**Recommendation FL-10:**
- Recovery artifacts must carry explicit invalid/error provenance and cannot satisfy valid-only prerequisites.
- A pass may produce diagnostics without producing accepted semantic facts.
- Cancellation before publication yields no new published generation.
- Cancellation after successful atomic publication does not retroactively corrupt the committed generation; subsequent invalidation follows normal dependency rules.
- InternalFailure is not equivalent to a source error and must not be cached as a valid semantic result.
- Diagnostics must be bound to producer/version, snapshot/source revision and valid source provenance.
- Final diagnostic order must be deterministic under an owner-approved ordering contract, regardless of pass completion order.

Exact diagnostic identifiers, severity, recovery-node schema and deterministic ordering tuple remain with the relevant owners and FRONT-006/011/013.

## 11. FRONT decision resolution table

| Decision | Candidate resolution | Canonical owner | Status |
|---|---|---|---|
| FRONT-001 | Define stable logical stage IDs separately from implementation pass IDs; exact decomposition remains profile/semantic-owner driven | 0085 | Proposed / Open |
| FRONT-002 | Require complete pass descriptor groups in §3; registration mechanism remains open | 0085, aligned 0092 | Proposed / Open |
| FRONT-003 | Each pass declares exact representation/version and subject scope; no implicit representation coercion | 0085/0084 | Proposed / Open |
| FRONT-004 | Semantic authorities define cyclic dependencies; coordinator schedules only approved protocols | 0085 plus semantic owners | Proposed / Open |
| FRONT-005 | Typed fact references include producer, subject, snapshot, prerequisites, state and query contract; schema remains open | 0085 and fact owners | Proposed / Open |
| FRONT-006 | Recovery/error states are explicit and accepted per pass; no recovery node becomes valid by omission | 0085/0084 and diagnostic owner | Proposed / Open |
| FRONT-007 | Barriers validate complete downstream-required fact closure and freshness | 0085/0087 | Proposed / Open |
| FRONT-008 | Dependency graph tracks direct and transitive dependencies; unknown impact invalidates conservatively | 0085 | Proposed / Open |
| FRONT-009 | Reuse/invalidation granularity follows declared subject/dependency scope and 0086 compatibility | 0085/0086 | Proposed / Open |
| FRONT-010 | Stable identities are domain-specific and revision-bound; preservation across edits requires proof | 0084/0086 and fact owners | Proposed / Open |
| FRONT-011 | Provenance is source-revision-bound; coordinate schema remains with source/diagnostic contracts | 0084 and source owner | Proposed / Open |
| FRONT-012 | Parallelism requires declared scopes, immutable inputs and conflict-free access | 0085 | Proposed / Open |
| FRONT-013 | Diagnostic identity/provenance/order are stable and independent of scheduling order | 0085 and diagnostic owner | Proposed / Open |
| FRONT-014 | Partial compilation is explicit per unit/module transaction; no implicit valid-unit publication | 0085/0087/0088 | Proposed / Open |
| FRONT-015 | Tasks/executors/cancellation align with concurrency model; Task is not Thread | 0085 and concurrency owner | Proposed / Open |
| FRONT-016 | General semantic-analysis authority remains with 0003 unless superseded by specific semantic owner | 0003/0085 | Proposed / Open |
| FRONT-017 | Lowering-ready capability is an atomic 0088-owned VLU verdict over 0085-produced facts | 0085/0088 | Proposed / Open |
| FRONT-018 | Two independently verifiable transactional boundaries: (a) pass-local mutation/recovery isolation; (b) immutable producer-result publication with no partial visibility. Failed/cancelled/stale candidates publish nothing | 0085 | Proposed / Open |
| FRONT-019 | Frontend cache/reuse requires 0086 compatibility and complete producer dependency closure | 0085/0086 | Proposed / Open |
| FRONT-020 | Macro/procedural expansion, if admitted, must declare generated-source provenance and dependency scope | 0085 and language feature owner | Proposed / Open |
| FRONT-021 | Generic/trait resolution staging and coherence dependencies belong to type/trait semantic authorities | 0085 coordinates | Proposed / Open |
| FRONT-022 | Async/control-flow facts must be produced under their semantic owners before lowering consumes them | 0085 and async/CFG owners | Proposed / Open |
| FRONT-023 | Conformance fixtures must test producer, barrier, invalidation and transaction outcomes against accepted contracts | 0087/0085 | Proposed / Open |
| FRONT-024 | Serialized artifact compatibility requires explicit producer/schema/compiler compatibility and 0086 snapshot checks | 0085/0086 | Proposed / Open |
| FRONT-025 | Shared pass/analysis interface must preserve distinct frontend and post-IR lifecycle authorities | 0085/0092 | Proposed / Open |

No FRONT decision is approved by this packet.

## 12. Fixture coverage and remaining evidence gaps

The existing matrix already includes:
- P1-VER-011 for frontend dependency invalidation and mixed-snapshot rejection;
- P1-VER-012/013 for atomic publication and stale concurrent producer rejection;
- P1-CFG-011/012 for explicit cycle admission and convergence/resource failure;
- P1-VER-014/015 for distinct non-success states and partial ownership/cleanup evidence;
- P1-VER-017/018 for diagnostic provenance and deterministic ordering;
- P1-VER-021…024 for cross-session/target/environment/schema compatibility.

This packet does not duplicate those scenarios. It identifies four additional conformance gaps that exercise the descriptor/barrier/access contract itself:

| Proposed fixture | Scenario | Expected outcome |
|---|---|---|
| P1-VER-025 | A pass descriptor omits semantic authority, prerequisite, dependency, subject scope or mutation capability required by its declared outputs | Reject registration/scheduling before execution; do not infer permissive defaults |
| P1-VER-026 | Two passes execute concurrently with overlapping write scopes or an undeclared read/write dependency | Scheduler rejects or serializes the conflicting execution; result must match the approved deterministic dependency order |
| P1-VER-027 | A stage barrier is presented with a missing required subject/fact, stale producer generation or mixed snapshot closure | Reject the barrier and publish no downstream-valid capability |
| P1-VER-028 | A producer is cancelled or fails after creating candidate outputs but before publication, while a previous generation may exist | No partial candidate becomes visible; prior generation is retained only if still compatible/current, otherwise consumers see unavailable/stale |

These fixtures remain Blocked and are conditional on accepted descriptor, publication and barrier contracts. They do not specify APIs or concrete concurrency primitives.

## 13. Safe work and blocked work

### Safe without owner decisions
- Cross-document consistency and traceability audits.
- Non-normative pass/fact dependency maps.
- Test harness architecture that can later execute accepted fixtures.
- Stage 0 infrastructure and tooling that does not claim Cyrastra source compilation.

### Blocked
- Implementing pass registration or a normative descriptor schema.
- Implementing the frontend fact store/publication transaction.
- Selecting a concrete concurrency algorithm or pass executor.
- Implementing cyclic type/trait/CFG/ownership analyses before their semantic owners define protocols.
- Publishing VLU or source-to-IR acceptance from proposed facts.
- Claiming frontend conformance or compiler progress from documentation.

## 14. Gate B exit criteria for frontend lifecycle

Before FRONT lifecycle can be considered closed for P1-01:
- [ ] Gate A source profile and upstream semantic contracts are accepted.
- [ ] Each required fact family has one authoritative producer and exact subject/scope.
- [ ] Pass descriptors and producer result contracts are accepted and versioned.
- [ ] Snapshot and dependency compatibility rules are accepted by CYR-DOC-0086.
- [ ] Direct/transitive invalidation and conservative unknown-dependency behavior are testable.
- [ ] Publication is atomic and consumers cannot observe mixed generations.
- [ ] Concurrent execution is constrained by declared read/write scopes and dependencies.
- [ ] Stage barriers check exact completeness, provenance, freshness and error/recovery states.
- [ ] Cyclic analyses have owner-defined convergence and failure contracts.
- [ ] Cancellation, recovery and diagnostics cannot publish invalid facts as accepted.
- [ ] P1-01 conformance fixtures have executable producers and independent oracles.

## 15. Changelog

- **0.1.0 — 2026-12-25:** Initial owner-resolution packet for FRONT-001…025. Consolidates descriptor, fact result, dependency/invalidation, transactional publication, concurrency, stage barrier, cycle, recovery and diagnostic recommendations. All decisions remain Proposed/Open; no implementation authorization.


## 15. FRONT-018 transactional boundary clarification — 2026-12-25

A cross-specification audit found that CYR-DOC-0085 §18 currently names FRONT-018 as **pass failure recovery and transactional mutation behavior**, while this packet previously summarized it only as **transactional producer publication**. These are related but non-equivalent guarantees.

The proposed FRONT-018 contract is clarified as two independently testable obligations:

1. **Pass-local mutation isolation:** failed, cancelled or rejected pass execution must not leave partially applied mutable representation/fact changes observable as accepted state. The implementation may use private candidate state, copy-on-write, rollback or another mechanism; no primitive is selected here.
2. **Producer-result publication isolation:** candidate outputs remain private until authority, subject, schema, prerequisite/dependency closure, snapshot and publication-generation checks pass. Publication exposes the complete declared publication unit atomically. Failed, cancelled, stale or rejected candidates publish nothing.

Passing one obligation is not evidence that the other passes. A pass can correctly roll back its AST mutation and still publish an incomplete result bundle; conversely, atomic publication does not prove that the pass's private mutations were semantically safe.

Producer-result identity, publication-generation identity, subject identity and snapshot identity remain distinct. The exact result/generation schemas and publication unit remain Open. This clarification does not approve FRONT-018 or authorize implementation.

- **0.1.1 — 2026-12-25:** Clarifies FRONT-018 as separate pass-local mutation and immutable result-publication obligations after finding a mismatch between CYR-DOC-0085 §18 and the earlier packet summary. No FRONT decision approved.
