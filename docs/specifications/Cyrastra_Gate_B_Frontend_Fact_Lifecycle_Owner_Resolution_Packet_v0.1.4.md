# Cyrastra Gate B — Frontend Fact Lifecycle Owner Resolution Packet

**Document ID:** CYR-GATE-B-FRONTEND-FACT-LIFECYCLE-OWNER-PACKET  
**Version:** 0.1.4  
**Date:** 2026-12-30  
**Status:** Owner-resolution packet / Proposed — non-normative; reconciled against accepted SESSION/D09/VLU decisions; no concrete FRONT-005 hosting API approved  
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


## 16. FRONT-005 concrete contract candidate — 2026-12-30

This section turns the earlier recommendations into a typed, reviewable conceptual contract. It remains a proposal: names below are **domain labels**, not approved C++ types, serialized field names, public APIs or pass IDs. Owners may rename or partition them while preserving the invariants.

### 16.1 Identity domains

| Domain label | Meaning | Owner | Must not be substituted with |
|---|---|---|---|
| FactFamilyId | Semantic category of a fact | Semantic owner / 0085 registry | schema version, producer ID |
| FactSchemaId + FactSchemaVersion | Shape and interpretation of one fact payload | Fact semantic owner | producer implementation version |
| ProducerId | Stable logical identity of the authoritative producer | 0085 registry, subject to owner authority | pass execution ID, result ID |
| ProducerAuthorityVersion | Version of the semantic authority/contract under which the result is valid | Semantic owner | compiler build/version |
| ProducerImplementationVersion | Version of the implementation that computed the result | Producer implementation metadata | semantic authority version |
| FactSubjectRef | Typed reference to the exact semantic subject and declared scope | Representation/domain owner; unit/snapshot resolution by 0086 | ProducerResultId |
| SnapshotId | Immutable compilation-input view | 0086 | source revision, unit identity, result ID |
| ProducerResultId | Identity of one immutable producer result | 0085 lifecycle | subject, snapshot or publication generation |
| PublicationGenerationId | Identity of the atomic visibility generation containing a publication unit | 0085 lifecycle | ProducerResultId or SnapshotId |
| DependencyRef | Typed reference to an exact prerequisite result or owner-defined input revision | 0085 coordinates; source owner defines meaning | untyped string/hash alone |

A subject reference must resolve to one canonical CompilationUnitId and SnapshotId through 0086. The subject's domain-specific identity (for example, function, parameter, call or source-unit proof subject) remains distinct. ICP-1 must not require a project/package graph revision; it must still carry the complete frontend semantic-fact dependency closure.

### 16.2 Producer registry candidate

A registry entry is conceptually keyed by (FactFamilyId, FactSchemaId, FactSchemaVersion, subject-scope kind, ProducerAuthorityVersion). It declares exactly one authoritative ProducerId for that tuple, plus implementation version metadata and the producer's direct prerequisite contract.

Candidate invariants:

1. Registration is rejected if the authority, schema, supported scope, prerequisite contract or result-state contract is incomplete.
2. Two active producers claiming the same authoritative tuple are a conflict. Registration order, priority, “last writer wins” and silent fallback are prohibited.
3. Replacing a producer requires an explicit registry revision and compatibility/invalidation decision; it must not rewrite the identity of already published results.
4. A producer may emit only fact families and subject scopes explicitly declared by its registry entry.
5. The registry records semantic authority, but does not confer authority on the implementation or permit it to invent payload semantics.
6. Unsupported profile/scope is an explicit outcome, not absence of a producer and not an empty successful result.

**Open owner choice:** whether registry conflict/replacement is represented as a global registry revision, a scoped registry snapshot, or another immutable registration view. No storage format is selected.

### 16.2.1 Identity and lookup clarification — proposed

The tuple in §16.2 is a **claim-conflict key**, not a replacement for the individual identity domains and not the identity of a producer implementation. Its dimensions must be interpreted as follows:

- `FactFamilyId` identifies the semantic result family; it is not a schema or producer identity.
- `FactSchemaId` and `FactSchemaVersion` identify the payload contract and its exact interpretation. Schema versions remain independently owned by the fact-family authority; a new schema version does not silently rename the producer.
- The subject-scope kind constrains where the producer may issue results. It does not identify a particular subject instance; the typed subject reference and its owner remain separate.
- The authority dimension identifies the exact semantic authority/contract under which the fact is admissible. It must not be conflated with the producer's implementation version.
- `ProducerId` is the stable logical identity of the selected producer. `ProducerImplementationVersion` identifies the implementation/version that computed a result. Neither is `ProducerResultId` or `PublicationGenerationId`.

For clarity, the proposed label `ProducerAuthorityVersion` in the identity inventory (§16.1) is ambiguous: it can be read as either a semantic-authority version or a producer implementation version. Do not use that label as a canonical field. The next revision should use separately named semantic-authority identity/version and producer identity/implementation-version dimensions, then reconcile those names with the accepted D09 envelope fields (`producer_authority_id`, `producer_version`, and `semantic_authority_refs`). D09's accepted field meanings take precedence; this packet must not reinterpret them.

The registry should resolve an exact accepted tuple to one stable `ProducerId`, then validate schema compatibility and implementation-version acceptance as separate checks. It must not use a schema-version bump as an implicit producer replacement, nor treat implementation-version equality as proof of semantic-authority compatibility. Multiple schema versions may coexist only where the owning fact authority explicitly supports them and each exact tuple has an unambiguous producer binding.

**Implementation-shape recommendation (Proposed):** use an immutable built-in registry view for compiler-core producers, with descriptors available before pass scheduling. This fits ICP-1's bounded producer set, avoids runtime registration mutation and lookup-order dependence, and permits deterministic conflict checks. It is a recommendation, not an accepted architecture decision: generated descriptors or a future controlled extension mechanism remain possible, but no runtime plugin ABI, dynamic registration, or third-party authority delegation is implied. The registry must not add per-fact runtime overhead to the compiler's hot path; resolve producer descriptors at pipeline construction and pass stable references into execution.

This clarification does not close registry revision, schema compatibility, registration API, or publication questions and does not authorize implementation.


### 16.3 Typed query and handle candidate

A consumer query conceptually supplies:

- exact FactFamilyId and accepted FactSchemaId/version (or an owner-approved compatibility range);
- exact subject reference and scope;
- pinned SnapshotId;
- required ProducerId/authority version, where the semantic owner requires an exact producer;
- required dependency/publication view and freshness policy.

The returned typed handle conceptually carries ProducerResultId, family/schema identity, producer/authority identity, subject/scope, SnapshotId, PublicationGenerationId, outcome/completeness and immutable payload/provenance references.

A query must fail closed if any required identity cannot be resolved, if multiple incompatible results match, or if the result is stale, incomplete, foreign to the pinned snapshot, or produced under an unaccepted schema/authority version. A handle is not a capability to mutate producer storage. The consumer may retain it only for the lifetime guaranteed by the owning 0085/0086 contracts.

**Open owner choice:** exact typed-handle lifetime, reclamation and query error encoding. Do not select pointer/reference-count/arena/epoch mechanisms here.

### 16.4 Result state must follow the owning fact schema

The four-axis state model suggested in v0.1.2 is not a universal accepted FRONT-005 enum contract and must not override existing owner decisions.

For the two ICP-1 D09 proof families, the normative logical model is already accepted by CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001 and D09 schema v0.3.0:

- immutable **producer outcome**: Unknown, Unsupported, Invalid, Cancelled, InternalFailure, Conflicting, Partial, Rejected or Established; NotRun/Missing are lookup states, not proof records;
- independent **validator verdict**: NotValidated, Accepted, Missing, Unknown, Stale, Invalid, Conflicting, Rejected, Cancelled or InternalFailure;
- current freshness/compatibility is resolved externally against the owner-controlled snapshot and dependency state; it does not mutate the immutable proof;
- only Established + independently Accepted can satisfy a required D09 proof input;
- VLU acceptance is a third, separate verdict governed by VLU-OD-03/07.

For other fact families, 0085 must not impose D09-specific states without the relevant semantic owner decision. The universal producer registry/query contract must preserve each family's accepted outcome and validation semantics rather than flattening them into one boolean or one invented global enum.

### 16.5 Dependency closure and freshness

Each result declares a complete set of direct typed dependencies. The coordinator validates that each dependency resolves to an exact result/input revision and derives or independently checks transitive closure. The producer may not omit dependencies merely because it considers them implementation details.

For ICP-1, the minimum semantic chain is source/snapshot → parsed complete declarations → declaration/parameter identities and exact types → resolved calls/ordered argument bindings → complete acyclic call graph → GA-13 summaries → both D09 proof families → D11 mapping/VLU prerequisites. This is a logical dependency order, not a mandatory pass decomposition.

A result is stale if any dependency in its validated closure changes, its producer authority/schema becomes incompatible, its subject is no longer covered, or its pinned snapshot is incompatible. An owner-approved Preserve disposition may retain a result only when its proof explicitly establishes that all relevant dependencies are unchanged. Unknown impact means invalidate/recompute.

### 16.6 Atomic D09 publication boundary

The two accepted sole producer authorities remain separate:

- Frontend Profile Conformance Analysis produces PlaceNonApplicability.
- Source Ownership/Drop Cleanup Analysis produces OwnershipCleanupNonApplicability.

Each proof result has its own family/schema, producer authority, complete source-unit subject, ProducerResultId, dependency closure, validator verdict and freshness. A D09-consuming VLU must resolve and validate both independently against one pinned compatible snapshot/publication view. One proof cannot satisfy, repair, narrow, clone or reissue the other.

The exact D09 issuance and validator payload schemas remain owned by their accepted decisions and 0088 integration. This packet does not replace them. The 0085 publication contract only ensures complete immutable visibility and identity/lifecycle coordination.

### 16.7 FRONT-018 boundary remains separate

FRONT-005 result publication does not solve pass-local representation mutation. FRONT-018(a) still requires failed/cancelled/rejected pass candidate mutations to remain invisible as accepted AST/Typed AST/Frontend IR state. FRONT-018(b) requires the entire declared producer result publication unit to appear atomically under one PublicationGenerationId. Each has an independent oracle and neither can serve as evidence for the other.

## 17. Proposed focused conformance additions

The following IDs are proposed for the next matrix edition. All remain Blocked until owners accept the corresponding contracts and executable producers/validators exist.

| Fixture ID | Scenario | Expected outcome |
|---|---|---|
| P1-VER-084 | Two active producers claim the same fact family/schema/scope/authority tuple | Reject the conflicting registry state; do not resolve by registration order or last-writer-wins |
| P1-VER-085 | A typed query requests a fact with a foreign subject, mismatched schema/authority version or incompatible pinned SnapshotId | Reject the handle/query; do not coerce identities or infer compatibility |
| P1-VER-086 | A producer result omits a direct prerequisite or its transitive closure contains an unresolved/foreign result reference | Reject as incomplete/unverifiable; no VLU-valid capability is published |
| P1-VER-087 | A result has Established outcome but Partial completeness, Stale freshness or a non-Accepted required validator verdict | Reject consumption; producer outcome alone cannot satisfy complete/current validated evidence |
| P1-VER-088 | A source/profile/producer-schema/prerequisite revision changes after publication | Invalidate dependent results transitively unless an explicit owner-approved Preserve proof validates the exact closure |
| P1-VER-089 | A producer emits multiple required facts but one member or cross-reference fails validation before commit | Publish none of the declared atomic result unit; no partial PublicationGenerationId becomes visible |
| P1-VER-090 | D09 Place and cleanup results are published under different incompatible snapshots or publication views | Reject VLU acceptance; each proof remains separately validated and both must bind to one compatible pinned view |

These fixtures supplement, rather than replace, P1-VER-078/079 (pass mutation isolation), P1-VER-012/013/028 (publication/stale/cancellation), and P1-VER-083 (D09 family non-substitution).

## 18. Owner questions required for closure

1. **Registry authority:** what exact tuple uniquely selects an authoritative producer, and how are scoped replacement and conflicts versioned?
2. **Subject typing:** which stable typed subject handles are owned by 0084 versus semantic domains, and how are they resolved against 0086 CompilationUnitId/SnapshotId?
3. **Schema compatibility:** is compatibility exact-version only, or may a fact owner publish explicit compatibility relations? How are required semantics distinguished from additive optional fields?
4. **Dependency closure:** which component declares direct dependencies, which independently validates transitive closure, and what is the canonical identity of the closure view?
5. **Publication unit:** is the atomic unit one producer result, a fact bundle, a pass output set, or a separately declared scope? Which cross-producer bundles require a shared publication barrier?
6. **State model:** which outcome/completeness/freshness/validation dimensions are normative, and which combinations are legal for each fact family?
7. **Lifetime:** what guarantees keep a typed handle and its immutable payload valid while VLU/consumers retain it, and how is reclamation coordinated?
8. **Invalidation:** what exact owner-approved evidence can establish Preserve after source/profile/schema/dependency changes, and who validates it?
9. **D09 integration:** how do the separate proof producers and validators publish independent results while allowing VLU to pin one compatible view without merging proof families?
10. **Failure precedence:** how are Missing, Ambiguous, Stale, Unsupported, Conflicting, Invalid and InternalFailure prioritized and diagnosed deterministically?

No owner question is silently resolved by this packet. A resolution requires an explicit owner decision and reconciliation into CYR-DOC-0085/0086/0088 and CYR-DOC-0087 fixtures.

## 19. Changelog

- **0.1.2 — 2026-12-30:** Adds a concrete conceptual FRONT-005 contract candidate covering identity domains, producer registry, typed query/handle, multidimensional result state, dependency closure/freshness and atomic D09 publication. Adds P1-VER-084…090 as blocked fixture proposals. Remains non-normative and Proposed; no API, serialization, enum, registry implementation or transaction primitive is approved.


## 20. Cross-owner reconciliation of FRONT-005 questions — 2026-12-30

This section supersedes any broader/open-ended interpretation of §18 where a later accepted owner decision already governs the question. It does not convert an accepted logical contract into an implemented hosting API.

### 20.1 Reconciliation table

| §18 question | Current owner disposition | Still open for FRONT-005 |
|---|---|---|
| 1. Registry authority | No accepted generic producer-registry key/revision model was found. D09 does select one sole producer authority per proof family. | Generic FactFamily/schema/scope/authority registration key, registry revision namespace, conflict detection and replacement policy. D09 authority must be represented exactly, not reselected by a generic registry. |
| 2. Subject typing | SESSION-002 accepts the conceptual CompilationUnitId domain; D09 requires compilation_unit_identity_ref plus a complete typed subject manifest. VLU-OD-01/08 fixes function VLU plus separate module context. | Concrete typed handles for declaration/function/parameter/call/operation and the generic FactSubjectRef-to-owner identity mapping. Do not invent SourceUnitId or collapse Symbol/Node/Type/Place identities. |
| 3. Schema compatibility | D09 v0.3.0 §10 and its accepted decision require separate Place/Cleanup schema IDs/versions, explicit owner-authorized additive compatibility, rejection of unknown required semantics, and explicit producer-version compatibility plus validator acceptance or recomputation. | General compatibility registry/algorithm and its hosting in 0085; D09 rules themselves are not open for reinterpretation. |
| 4. Dependency closure | VLU-OD-05 assigns direct dependency declaration to producers, frontend edge validation/maintenance to the 0085 lifecycle coordinator, and completeness/currentness/compatibility check to the VLU validator. D09 requires an owner-resolved validated transitive closure reference. | Concrete direct-dependency record, closure identity/view, coordinator/validator API and independent oracle. 0086 owns snapshot compatibility; it does not replace 0085's semantic fact graph. |
| 5. Publication unit | VLU-OD-07 accepts atomic VLU capability publication; D09 schema requires immutable producer results and publication-generation references. FRONT-018 separately requires atomic producer-result publication. | Exact 0085 producer publication unit (single result vs declared bundle/pass output set), cross-producer coordination, conflict/retry behavior and publication-generation allocation. Do not assume VLU atomicity closes producer publication. |
| 6. State model | D09's producer outcome, validator verdict and external freshness semantics are accepted; VLU candidate/Accepted/Rejected/Stale is separately accepted by VLU-OD-03. | State contract for non-D09 fact families and exact 0085 query/error mapping. Do not impose one generic enum that erases owner distinctions. |
| 7. Lifetime | VLU-OD-06 accepts a retained immutable snapshot/artifact lifetime token or equivalent owning handle; bare borrowed pointer/span is insufficient without a full-use lifetime guarantee. | 0085 producer-result/handle retention contract, storage ownership and reclamation coordination. The VLU decision does not select a global memory-management primitive. |
| 8. Invalidation | 0085 §10 requires declared Preserve/update/Recompute/Invalidate dispositions; D09 defines conservative invalidation and validated compatibility; SESSION-008/009 define target/environment dependency boundaries. | Exact preservation-proof schema, producer dependency fingerprint/closure identity and who validates generic Preserve claims. Unknown impact remains fail-closed. |
| 9. D09 integration | Accepted D09 schema and VLU-OD-01/03/04/05/06/07/08/09/10 settle separate proof families, exact source-unit coverage, separate module context, snapshot binding, dependency closure, retained immutable lifetime and atomic VLU acceptance. | Only concrete 0085/0086/0088 hosting interfaces, proof issuance, independent validator algorithms and executable conformance remain open. No new D09 semantic model is needed. |
| 10. Failure precedence | D09 distinguishes producer outcomes, validator verdicts and lookup states; VLU preserves distinct rejection reasons. | Generic deterministic precedence among missing, ambiguous, stale, unsupported, conflicting, invalid and internal failure, plus public diagnostic mapping. Do not collapse distinct states in storage or query results. |

### 20.2 Authoritative ownership split

The following split is the current design constraint:

1. **CYR-DOC-0085** owns frontend pass/producer registration, producer-result identity and publication generation, direct semantic-fact dependency declaration/edge lifecycle, producer-result publication and frontend fact invalidation coordination.
2. **CYR-DOC-0086** owns CompilerContext/CompilationSession/Snapshot identity, CompilationUnitId, source and target snapshot dimensions, admitted input compatibility and cross-snapshot/session validation. It does not own the frontend semantic-fact graph.
3. **CYR-DOC-0088** owns VLU capability and its acceptance verdict, the retained immutable lifetime token/equivalent handle, atomic acceptance against one pinned snapshot/complete closure, module-validation context consumption and per-fact lowering disposition.
4. **Fact semantic owners** own fact meaning, producer authority, family-specific payload and validator semantics. The generic lifecycle coordinator cannot mint semantic authority.
5. **CYR-P1-01-D09-EVIDENCE-SCHEMA v0.3.0** is already the accepted logical D09 evidence envelope. Its fields are logical typed references, not approved C++ types, serialized field layouts, allocators or wire encodings.

### 20.3 Identity corrections to §16.1

The identity table in §16.1 is conceptual and must be read with these owner corrections:

- CompilationUnitId is the accepted canonical unit identity concept; D09's compilation_unit_identity_ref resolves to it. No parallel SourceUnitId is permitted.
- SnapshotId, SourceSnapshotId, SourceRevision, TargetContextId, CompilationUnitId, ProducerResultId and PublicationGenerationId remain distinct. The SourceSnapshotId label is an accepted SESSION-007 conceptual domain, while its concrete schema/encoding remains open.
- D09's producer-result and publication-generation refs resolve through 0085 and are bound to 0086 session/snapshot context. D09 does not establish a second EvidenceId domain.
- FactSubjectRef remains only a proposed generic conceptual label. For D09, use the accepted owner-defined CompilationUnitId reference and typed subject manifest; do not make FactSubjectRef a new canonical identity domain.
- The earlier label `ProducerAuthorityVersion` is ambiguous and is not a canonical field. Keep semantic-authority identity/version separate from `ProducerId` and `ProducerImplementationVersion`; the D09 logical schema's actual `producer_authority_id`, `producer_version` and `semantic_authority_refs` meanings remain controlling. No generic registry field spelling is approved.

### 20.4 No overreach from accepted decisions

Accepted logical D09/VLU decisions do not close:
- FRONT-002/003/005/008/009 generic pass/fact/producer/dependency hosting interfaces;
- SESSION-001 concrete identity allocation/encoding, SESSION-007 concrete source snapshot composition, SESSION-008 compatibility implementation or SESSION-009 dependency schemas;
- VLU capability representation, proof-handle reclamation, atomic publication algorithms, validators, proof issuance or executable implementation.

The ICP-1 exclusion of a project/package dependency graph remains unchanged. The frontend semantic-fact dependency graph, same-unit call graph and IR-analysis dependency graph remain distinct and required where their owners specify them.

### 20.5 Changelog

- **0.1.3 — 2026-12-30:** Reconciles FRONT-005 questions against accepted SESSION-001/002/007/008/009, D09 logical evidence schema v0.3.0 and VLU-OD decisions. Corrects the generic result-state proposal to preserve the accepted D09 producer-outcome / independent-validator / external-freshness model. Distinguishes settled D09/VLU obligations from still-open generic 0085 producer hosting, registry, publication-unit, handle lifetime and invalidation interfaces. No implementation API or primitive is approved.


- **0.1.4 — 2026-12-30:** Clarifies registry identity dimensions and records a non-normative immutable built-in registry recommendation. No API or implementation is approved.
