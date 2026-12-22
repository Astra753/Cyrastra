<!-- CYR-DOC-0085 | v0.2 | New edition; original v0.1 owner-declared lost -->

# Cyrastra Frontend Pass Manager & Semantic Pipeline Specification v0.2

- **Canonical ID:** CYR-DOC-0085
- **Legacy ID:** 94112
- **Version:** 0.2
- **Lifecycle:** Draft / Proposed
- **Source status:** Original v0.1 — Lost — Owner Declared. This v0.2 is a new edition, not a recovered or reconstructed copy.
- **Provenance:** Authored 2026-12-19 from the surviving registry summary, Source Verification Matrix, master archive integration material, and current frontend/IR contracts. The independent original specification text is unavailable.
- **Related specifications:** CYR-DOC-0002 Lexer & Parser; CYR-DOC-0003 Semantic Analysis; CYR-DOC-0004 Cyrastra IR; CYR-DOC-0014 Compiler Optimization; CYR-DOC-0025 Type Semantics; CYR-DOC-0026 Control Flow & Execution; CYR-DOC-0027 Ownership & Lifetime; CYR-DOC-0072 Grammar Completion; CYR-DOC-0074 Smart Passing; CYR-DOC-0083 Place Model & Borrow Checking IR Contract; CYR-DOC-0084 Typed AST & Frontend IR; CYR-DOC-0086 Compiler Context & Compilation Session; CYR-DOC-0087 Frontend Pipeline Conformance; CYR-DOC-0088 Frontend–IR Boundary & Lowering; CYR-DOC-0092 IR Optimization Framework & Pass Manager.
- **Last updated:** 2026-12-19

> **Status notice:** This document proposes frontend orchestration and semantic-stage contracts. It does not claim that a frontend pipeline, pass manager, incremental compiler, or semantic-analysis implementation exists. Proposed details remain non-normative until reviewed and accepted.

## 1. Purpose

This specification defines how Cyrastra's frontend stages and passes are organized, ordered, validated, and coordinated from source input through semantically checked frontend representations and handoff to lowering.

The core invariant is:

**A frontend pass may refine representation and attach authoritative facts only within its assigned semantic responsibility; it must not silently invent, contradict, or discard facts owned by another stage.**

The frontend pipeline is responsible for making the language meaning of a compilation unit explicit and validated before the lowering boundary. It is not the owner of the backend optimization pipeline.

## 2. Scope and non-goals

### 2.1 In scope

- Frontend stage responsibilities and handoff contracts.
- Frontend pass descriptors, scopes, prerequisites, and outputs.
- Ordering constraints among parsing, resolution, typing, semantic analyses, normalization, and lowering preparation.
- Semantic fact ownership and metadata lifecycle.
- Error recovery and invalid-unit handling.
- Frontend verification boundaries.
- Incremental invalidation and dependency tracking at the contract level.
- Diagnostics, determinism, and safe pass failure.
- Coordination with compilation sessions and the general pass-manager framework.

### 2.2 Explicit non-goals

This document does not finalize:
- the complete language grammar or parser algorithm;
- exact type inference, overload resolution, trait coherence, or ownership rules;
- the internal AST/Typed AST/Frontend IR schema;
- the complete Place, borrow, Move, Drop, or CFG semantics;
- the exact number or names of frontend passes;
- compilation session ownership, project graph, or cache storage architecture;
- Cyrastra IR opcode semantics or backend lowering;
- optimization pipelines after the frontend/IR boundary;
- user-facing diagnostic wording or stable diagnostic code catalogue.

Those matters remain with their designated specifications.

## 3. Terminology

**Frontend stage** — a logical phase with defined input, output, authority, and exit conditions.

**Frontend pass** — a bounded operation within a stage that consumes a declared representation and produces a refined representation, semantic facts, diagnostics, or verification result.

**Semantic fact** — an authoritative result such as symbol binding, resolved type, selected operation, control-flow relation, Place identity, borrow evidence, initialization state, or Drop obligation.

**Compilation snapshot** — the identified source and configuration state against which frontend results are computed. Exact identity and lifecycle are owned by CYR-DOC-0086.

**Invalid node** — a representation node explicitly marked as erroneous or incomplete and therefore restricted from passes that require valid semantic input.

**Stage barrier** — a validation and handoff boundary after which downstream stages may rely on the declared exit conditions.

**Frontend artifact** — an AST, Resolved AST, Typed AST, Frontend IR, semantic fact bundle, diagnostic set, or other explicitly identified output.

## 4. Architecture and authority boundaries

### 4.1 Frontend pipeline

The frontend pipeline coordinates the logical stages from source text to a checked representation suitable for lowering. It may use multiple internal passes per stage, combine implementation stages, or execute independent work concurrently where dependencies permit.

The stage model is a contract map, not a requirement that every stage be a separate executable pass or persistent representation.

### 4.2 Relationship to CYR-DOC-0092

CYR-DOC-0092 defines the general pass-manager and optimization framework for IR passes and analyses. This document defines frontend-specific stage authority and semantic dependencies.

Shared concepts such as pass descriptors, analysis validity, preservation, invalidation, diagnostics, and deterministic scheduling should be aligned with CYR-DOC-0092. Frontend-specific semantic ordering and fact ownership remain defined here and in the relevant semantic specifications.

The frontend must not assume that an IR optimization pass manager can replace frontend semantic analysis.

### 4.3 Authority ownership

| Concern | Normative owner | Frontend responsibility |
|---|---|---|
| Lexical and syntactic structure | CYR-DOC-0002 and grammar specification | Produce syntax representation and parser diagnostics |
| Name/scope resolution | Semantic/name-resolution contracts | Attach resolved symbol identities |
| Type and expression semantics | CYR-DOC-0025 and related type specifications | Compute or consume authoritative type facts |
| Control flow and execution | CYR-DOC-0026 and CFG contracts | Build/use control-flow facts without redefining semantics |
| Place, ownership, borrowing, Move, Drop | CYR-DOC-0027 and CYR-DOC-0083 | Consume and preserve authoritative ownership facts |
| AST and Frontend IR representation | CYR-DOC-0084 | Follow representation and identity contracts |
| Frontend-to-IR translation | CYR-DOC-0088 | Provide validated lowering inputs |
| Compilation snapshot/session | CYR-DOC-0086 | Consume session-owned inputs and identities |
| Frontend conformance | CYR-DOC-0087 | Supply testable stage boundaries and artifacts |
| IR pass manager/optimization | CYR-DOC-0092 | Hand off valid IR; do not conflate frontend semantics with optimization |

### 4.4 No competing semantic authority

A pass may cache or annotate a fact owned by another subsystem, but it must identify the authoritative producer and validity conditions. It must not independently reinterpret a resolved type, selected overload, Place, borrow, or Drop obligation.

## 5. Frontend stage model

The following stages describe logical responsibilities. Exact decomposition, names, and ordering among independent subpasses remain Open.

1. **Source acquisition and snapshot binding:** associate source units with a compilation snapshot and configuration.
2. **Lexing and parsing:** produce syntax representation and parser diagnostics.
3. **Name and scope resolution:** resolve declarations and references to stable semantic identities.
4. **Type and expression analysis:** establish required type facts and resolve operations according to language rules.
5. **Control-flow analysis:** establish the CFG/control-flow facts required by later semantic stages.
6. **Ownership and Place analysis:** establish initialization, move, borrow, reborrow, and Drop facts under their owning contracts.
7. **Semantic validation:** verify required semantic constraints and resolve remaining language-level obligations.
8. **Frontend normalization:** produce or refine the normalized frontend representation while preserving semantic facts.
9. **Lowering preparation and handoff:** validate all prerequisites required by CYR-DOC-0088 and provide a checked input.

This list is a dependency-oriented overview, not an unconditional total ordering. For example, type analysis and control-flow construction may require iterative interaction, and implementations may interleave analyses when the semantic contracts allow it.

## 6. Pass descriptor and execution contract

Each frontend pass should declare:
- stable pass ID and version;
- stage and accepted input representation;
- output representation and semantic facts produced;
- scope (file, module, declaration, function, expression, or another declared unit);
- prerequisites and required analyses;
- semantic authority and specification owner;
- mutation and side-effect capabilities;
- facts preserved, recomputed, or invalidated;
- diagnostics and failure modes;
- configuration and compilation-snapshot dependencies;
- determinism and parallel execution constraints.

The exact descriptor schema and registration API are Open and must be reconciled with CYR-DOC-0092 and CYR-DOC-0086.

A pass must reject an input representation that does not meet its preconditions. It must not silently reinterpret an error node as a valid ordinary construct.

## 7. Dependency graph and stage ordering

### 7.1 Explicit dependencies

Frontend passes form a dependency graph. A pass may execute only when its required inputs and semantic facts are available and valid for the same compatible compilation snapshot.

The scheduler may execute independent passes in parallel only when their read/write scopes and dependencies prove that execution is safe.

### 7.2 Ordering constraints

At minimum:
- Parsing must produce a syntax representation before semantic passes consume it.
- Name resolution must establish required symbol identities before passes that rely on resolved references.
- Type-dependent passes must receive resolved type facts or explicit error states.
- Ownership analysis must consume the required typed/control-flow inputs established by its owning contract.
- Normalization must preserve the semantic meaning and source provenance of its input.
- Lowering preparation must verify the preconditions required by CYR-DOC-0088.
- No invalid or semantically incomplete unit may be marked as successfully checked merely because later passes completed.

Exact scheduling and iterative cycles are Open.

### 7.3 Cyclic semantic dependencies

Where analyses depend on each other's progressively refined facts, the frontend must define an explicit iteration protocol, convergence condition, and failure boundary. A scheduler must not resolve cycles through arbitrary pass ordering or undocumented repeated execution.

The exact protocols for mutually dependent type inference, trait resolution, control flow, and ownership analysis remain with their semantic specifications.

## 8. Representation transitions

### 8.1 AST and Resolved AST

The AST represents syntax. Resolved AST or equivalent semantic annotations identify declarations and references through stable symbol identities. A later pass must not repeat name lookup by spelling when an authoritative resolved identity is required.

### 8.2 Typed AST

A pass that requires typed semantics must receive a resolved type or an explicit error/recovery state for every relevant node. An invalid or unresolved type must not be disguised as an ordinary user-visible type.

### 8.3 Frontend IR

Frontend IR is a normalized, frontend-owned representation as described by CYR-DOC-0084. Its exact data model and persistence strategy remain Open. It must not be conflated with Cyrastra IR or contain backend-specific semantics.

### 8.4 Representation identity

Node IDs, Symbol IDs, Type IDs, Place IDs, CFG identities, and compilation-snapshot identities are distinct domains. A pass must not reuse one identity domain as a substitute for another.

## 9. Semantic fact production and ownership

Every semantic fact consumed downstream must have:
- an identifiable producer or authoritative subsystem;
- a subject and scope;
- a compilation snapshot/revision context;
- explicit prerequisites;
- a validity and invalidation contract;
- a representation or query interface;
- a failure/unknown state where proof is unavailable.

A fact may be referenced by multiple representations, but its authority remains with its designated producer.

Absence of a fact is not positive evidence. An unknown alias, unresolved symbol, missing borrow proof, or unavailable type fact must not be treated as a permissive result.

## 10. Metadata preservation and invalidation

A frontend transformation must declare which metadata it:
- preserves unchanged;
- updates incrementally;
- recomputes;
- invalidates.

If a transformation changes a fact's premises, dependent facts must be invalidated or re-established before use.

Potential dependencies include source identity, symbol bindings, types, overload/trait selections, CFG edges, Place projections, ownership/borrow state, source provenance, and configuration.

A stable node ID alone does not prove that facts attached to the node remain valid. The exact dependency graph and preservation API must align with CYR-DOC-0092 and the session/incremental model in CYR-DOC-0086.

## 11. Error recovery and invalid input

Parser and semantic recovery may retain invalid nodes or partial artifacts to improve diagnostics and editor responsiveness. Such artifacts must carry explicit error state and provenance.

A pass must declare whether it:
- accepts valid-only input;
- can process recovery nodes conservatively;
- can produce diagnostics but no accepted semantic output;
- must stop when encountering invalid input.

A compilation unit with errors may still produce diagnostics or partial analysis results. It must not be reported as successfully semantically validated or passed to normal lowering unless the lowering contract explicitly supports the relevant partial mode.

The exact policy for independent valid units in a compilation containing errors is Open.

## 12. Verification and stage barriers

A stage barrier verifies that the output satisfies the invariants required by its downstream consumers.

Verification may include:
- representation well-formedness and identity consistency;
- resolved-reference validity;
- type fact completeness for the next stage;
- control-flow consistency;
- ownership/Place/borrow fact consistency;
- source provenance completeness;
- metadata freshness;
- lowering-precondition checks.

No single frontend verifier may redefine the rules owned by the type, control-flow, ownership, or lowering specifications.

A failed barrier must prevent affected invalid artifacts from being treated as valid downstream input.

## 13. Incremental compilation and invalidation

The frontend may reuse results across edits only when their dependencies are unchanged or their validity is re-established.

Potential invalidation sources include:
- source text or file identity changes;
- declarations, imports, scopes, or symbol graph changes;
- type definitions, generic constraints, trait implementations, or overload candidate changes;
- control-flow changes;
- ownership-relevant expression or control-flow changes;
- configuration, target, feature, or language-version changes;
- pass implementation or semantic schema version changes.

The exact dependency graph, query model, persistence, cache keys, and cross-session reuse are owned jointly with CYR-DOC-0086 and remain Open here.

A cache miss or uncertain dependency must cause recomputation or conservative invalidation, never optimistic reuse.

## 14. Parallelism and determinism

Independent frontend passes may execute concurrently when declared dependencies and mutation scopes permit it. Concurrent execution must not alter semantic results, diagnostic validity, or invalidation correctness.

The frontend should produce deterministic semantic results for identical source snapshots and declared configuration. Diagnostic ordering and byte-for-byte output determinism require explicit policy.

The frontend scheduler must not assume that each logical task requires a new operating-system thread. The concrete task/executor model remains Open and must align with project concurrency contracts.

## 15. Diagnostics and failure model

Frontend failures should distinguish:
- source syntax errors;
- unresolved names or declarations;
- type/trait/overload errors;
- ownership/control-flow violations;
- stale or missing semantic facts;
- invalid pass input or failed stage barrier;
- resource limits or cancellation;
- internal compiler errors.

Diagnostics should identify the stage/pass, source provenance, relevant semantic subject, and whether the result is recoverable, partial, or invalid for downstream processing.

A recoverable diagnostic must not silently convert an invalid unit into a valid lowering input. Exact diagnostic IDs, severity policy, and message format remain Open.

## 16. Lowering handoff

The frontend-to-lowering handoff is governed by CYR-DOC-0088. Before a lowering unit is accepted, the frontend must provide or make queryable:
- resolved symbol and operation identities required by lowering;
- type facts required by the selected lowering operations;
- control-flow facts required by the lowering unit;
- Place/ownership/borrow/Drop facts and evidence required by the relevant IR contracts;
- source provenance and representation identity;
- explicit error status and validation result;
- compatible configuration and compilation-snapshot identity.

The frontend must not choose target ABI layout or invent Smart Passing physical plans. It may provide validated semantic inputs required by those downstream components.

## 17. Cross-specification authority and integration map

| Specification | Integration rule |
|---|---|
| CYR-DOC-0002 / grammar contracts | Own lexing/parsing and syntax validity |
| CYR-DOC-0003 | Owns semantic-analysis scope not superseded by more specific contracts |
| CYR-DOC-0025 | Owns type semantics and type-resolution rules |
| CYR-DOC-0026 / CYR-DOC-0091 | Own control-flow semantics and CFG facts |
| CYR-DOC-0027 / CYR-DOC-0083 | Own ownership, Place, borrow, Move, initialization, and Drop facts |
| CYR-DOC-0084 | Owns AST, Typed AST, Frontend IR representation contracts |
| CYR-DOC-0086 | Owns compilation context, snapshot/session identity, and multi-project coordination |
| CYR-DOC-0087 | Owns executable frontend conformance and verification criteria |
| CYR-DOC-0088 | Owns frontend-to-Cyrastra-IR lowering boundary |
| CYR-DOC-0092 | Owns general pass-manager analysis lifecycle and preservation/invalidation framework |
| CYR-DOC-0074 / accepted Smart Passing package decision | Owns formal passing semantics and package boundary; compiler remains semantic authority |

## 18. Open decisions

All decisions below remain Open.

- **FRONT-001:** Exact frontend stage decomposition and stable stage identifiers.
- **FRONT-002:** Frontend pass descriptor schema and registration lifecycle.
- **FRONT-003:** Required input/output representation for each pass.
- **FRONT-004:** Exact ordering and iterative interaction of type inference, trait resolution, CFG, and ownership analysis.
- **FRONT-005:** Semantic fact handle/query schema and authoritative producer registry.
- **FRONT-006:** Error/recovery node schema and pass acceptance policy.
- **FRONT-007:** Stage-barrier verifier set and required verification modes.
- **FRONT-008:** Frontend metadata dependency graph and invalidation protocol.
- **FRONT-009:** Incremental compilation granularity and dependency tracking with CYR-DOC-0086.
- **FRONT-010:** Stable identity allocation and persistence across source edits.
- **FRONT-011:** Source provenance schema and coordinate system.
- **FRONT-012:** Parallel frontend scheduling and mutation isolation.
- **FRONT-013:** Deterministic diagnostic ordering and stable diagnostic identifiers.
- **FRONT-014:** Partial compilation policy for independent valid units.
- **FRONT-015:** Frontend task/executor and cancellation model.
- **FRONT-016:** Boundary between CYR-DOC-0003 general semantic analysis and stage-specific contracts.
- **FRONT-017:** Exact lowering-ready predicate and validation artifact schema.
- **FRONT-018:** Pass failure recovery and transactional mutation behavior.
- **FRONT-019:** Frontend cache identity, persistence, and cross-session reuse.
- **FRONT-020:** Integration of macro/procedural expansion if supported by the language.
- **FRONT-021:** Generic/trait resolution staging and coherence dependency protocol.
- **FRONT-022:** Required handling of async/control-flow semantic facts before lowering.
- **FRONT-023:** Frontend pass conformance fixture format and reference corpus.
- **FRONT-024:** Compatibility/versioning policy for serialized frontend artifacts.
- **FRONT-025:** Shared pass descriptor and analysis interfaces with CYR-DOC-0092.

## 19. Cross-specification review — 2026-12-19

### 19.1 Reviewed material

- CYR-DOC-0084 v0.2 — Typed AST & Frontend IR.
- CYR-DOC-0088 v0.2 — Frontend–IR Boundary & Lowering Contract.
- CYR-DOC-0089 v0.2 — IR Core Instruction Set & Value Model.
- CYR-DOC-0092 v0.2 — IR Optimization Framework & Pass Manager.
- CYR-DOC-0083 v0.2 — Place Model & Borrow Checking IR Contract, at integration-contract level.
- Registry and Source Verification Matrix summaries for CYR-DOC-0002/0003/0025/0026/0027/0086/0087.

### 19.2 Findings

- **CF-0085-01 — Representation stages:** consistent with CYR-DOC-0084; AST, Typed AST, and Frontend IR remain distinct representations.
- **CF-0085-02 — Semantic authority:** consistent with CYR-DOC-0084/0088; frontend passes may carry facts but may not invent competing type, ownership, or lowering semantics.
- **CF-0085-03 — Lowering readiness:** consistent with CYR-DOC-0088; missing or stale prerequisites cause rejection or reanalysis, not guessing.
- **CF-0085-04 — General pass manager:** consistent with CYR-DOC-0092 at the contract level; frontend-specific stage semantics remain distinct from IR optimization.
- **CF-0085-05 — Ownership facts:** consistent with CYR-DOC-0083; Place/borrow/Move/Drop authority remains external to generic frontend orchestration.
- **CF-0085-06 — IR boundary:** consistent with CYR-DOC-0089; frontend orchestration does not define Cyrastra IR opcode or SSA semantics.

**Result:** no direct contradiction was identified in the available material. This is provisional consistency, not a complete compatibility proof. Full original specifications for several semantic owners remain unavailable, and no frontend implementation or passing conformance suite is established.

### 19.3 Gaps and dependencies

- **GAP-0085-01:** Full CYR-DOC-0003 and CYR-DOC-0025 review is needed to assign exact semantic-stage ownership and ordering.
- **GAP-0085-02:** CFG/ownership analysis iteration requires full CYR-DOC-0026/0027 reconciliation and precise dependency contracts.
- **GAP-0085-03:** CYR-DOC-0086 must define snapshot/session identity, incremental dependencies, and cache ownership.
- **GAP-0085-04:** CYR-DOC-0087 must define executable stage-barrier and frontend conformance tests.
- **GAP-0085-05:** The shared pass descriptor, analysis validity, and invalidation API must be reconciled with CYR-DOC-0092.
- **GAP-0085-06:** The lowering-ready predicate must be jointly checked against CYR-DOC-0088 and Smart Passing validation requirements.

## 20. Required follow-up

1. Reconcile stage authority with full semantic-analysis and type-semantics specifications.
2. Reconcile this pipeline with the CYR-DOC-0086 v0.2 snapshot/session and incremental-dependency draft; close shared identity and invalidation decisions.
3. Implement executable frontend stage-barrier tests from the CYR-DOC-0087 v0.2 conformance draft.
4. Reconcile the shared pass descriptor and invalidation interfaces with the CYR-DOC-0092 v0.2 optimizer draft.
5. Validate the lowering-ready predicate against CYR-DOC-0088.
6. Implement frontend orchestration only after semantic owners and conformance gates are reviewed and approved.

## 21. Changelog and recovery record

### v0.2 — 2026-12-19

- Created as a new edition after the owner-declared loss of the original v0.1.
- Authored from surviving registry/archive summaries and current frontend/IR integration contracts; not represented as a reconstruction.
- Defined frontend stages, pass descriptors, dependency ordering, semantic fact ownership, representation transitions, invalidation, error recovery, verification barriers, incremental compilation boundaries, diagnostics, and lowering handoff.
- Separated frontend semantic orchestration from the general IR optimization pass manager.
- Added FRONT-001…FRONT-025 as Open decisions.
- Added provisional cross-specification review and explicit unresolved dependencies.
- No implementation or passing conformance-test completion is claimed.


## 22. P1-01 evidence pipeline reconciliation — 2026-12-22

The [Gate B Evidence Pipeline Authority Reconciliation Audit](../Cyrastra_Gate_B_Evidence_Pipeline_Authority_Reconciliation_Audit_2026-12-22.md) maps the P1-01 candidate evidence lifecycle to this specification's frontend stage/fact ownership. Frontend semantic facts and their invalidation remain in the frontend domain; CYR-DOC-0086 owns snapshot/session identity, CYR-DOC-0088 owns the lowering handoff and CYR-DOC-0092 owns the post-IR analysis/pass-manager lifecycle. This is a cross-link only; FRONT-001…025 remain Open and this v0.2 edition remains Draft / Proposed.


## 23. P1-01 semantic fact producer matrix — 2026-12-22

The [Frontend Semantic Fact Producer Matrix](../Cyrastra_P1_01_Frontend_Semantic_Fact_Producer_Matrix_2026-12-22.md) operationalizes §9 as an audit checklist: every downstream fact needs a semantic authority, identifiable producer, subject/scope, snapshot/revision, prerequisites, validity/invalidation contract, representation/query interface and failure/unknown state.

The matrix distinguishes semantic authority from producer and from this specification's lifecycle-coordination role. It identifies incomplete producer interfaces for binding, typing, call graph, CFG/effects, Place/ownership and provenance. FRONT-001…025 remain Open; this v0.2 edition remains Draft / Proposed and does not claim a frontend pass manager or producer implementation exists.


## 24. P1-01 frontend fact dependency graph and stage barriers — 2026-12-22

The [Frontend Fact Dependency Graph and Stage Barriers Proposal](../Cyrastra_P1_01_Frontend_Fact_Dependency_Graph_and_Stage_Barriers_Proposal_2026-12-22.md) derives a candidate dependency graph and B0–B7 barrier checklist from §9 and the P1-01 fact matrix. It reinforces that the stage list in §5 is dependency-oriented, not an unconditional total ordering, and that semantic cycles require explicit iteration/convergence/failure contracts.

This proposal does not create pass IDs, APIs or executable barriers. FRONT-001…025 remain Open; this v0.2 edition remains Draft / Proposed.
