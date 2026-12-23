# Cyrastra P1-01 — Frontend Fact Dependency Graph and Stage Barriers Proposal — 2026-12-22

**Status:** Engineering proposal / Draft — non-normative; no owner decisions recorded  
**Branch:** develop  
**Purpose:** Translate the semantic fact producer matrix into a candidate dependency graph and stage-barrier contract for P1-01, without inventing a total pass order or overriding the semantic authorities.

## 1. Executive conclusion

The P1-01 fact families cannot be produced as an arbitrary sequence. The minimum dependency structure is:

1. bind one canonical compilation snapshot;
2. parse source and preserve explicit recovery/provenance;
3. collect declarations and resolve names to stable identities;
4. establish approved source types and selected operations;
5. construct the source CFG and resolve module-scoped call dependencies;
6. establish call effects/termination and Place/ownership facts under their owning contracts;
7. validate source-to-logical-IR mappings and lowering preservation obligations;
8. publish an Accepted VLU only after the complete transitive dependency closure passes validation.

This is a dependency graph, not a requirement for eight separate executable passes. Independent work may be combined or parallelized where the owning contracts permit it.

The graph contains potential semantic cycles. CYR-DOC-0085 explicitly requires an iteration protocol, convergence condition and failure boundary for cyclic analyses; arbitrary pass ordering is not acceptable. The exact cycle protocols remain open. No stage barrier is considered implemented.

## 2. Authority boundary

- CYR-DOC-0086 owns session/snapshot identity and compatibility.
- CYR-DOC-0002 and approved grammar authority own lexical/syntactic recognition.
- CYR-DOC-0003 and applicable semantic contracts own name/scope resolution.
- CYR-DOC-0025 and related type authorities own source type and operation-selection semantics.
- CYR-DOC-0026 owns source control-flow/execution semantics; CYR-DOC-0091 owns IR CFG structure.
- CYR-DOC-0027 and CYR-DOC-0083 own source ownership/Place/borrow/Drop semantic boundaries.
- CYR-DOC-0084 owns frontend representation and identity requirements.
- CYR-DOC-0085 coordinates frontend stages, facts, dependencies and invalidation.
- CYR-DOC-0088 owns the frontend-to-IR boundary and preservation obligations.
- CYR-DOC-0092 owns post-IR analysis lifecycle.

The frontend pass manager is not the semantic authority for every fact, and the VLU validator is not a replacement semantic analyzer.

## 3. Candidate dependency graph

```mermaid
flowchart TD
  S[Session snapshot and configuration] --> P[Lexing / parsing / recovery state]
  P --> D[Declaration collection and module scope]
  D --> R[Name and callee resolution]
  R --> T[Source typing and selected operations]
  R --> CG[Resolved module call graph]
  T --> C[Source CFG / reachability / divergence]
  CG --> E[Call effects and termination]
  C --> E
  T --> PL[Canonical Place construction]
  C --> O[Ownership / init / Move / borrow / Drop]
  PL --> O
  T --> O
  T --> M[Source-to-logical-IR type mapping]
  S --> V[Provenance and dependency freshness]
  P --> V
  R --> V
  T --> V
  CG --> V
  E --> V
  O --> V
  M --> V
  V --> A[Atomic VLU acceptance]
  A --> L[Lowering under CYR-DOC-0088]
```

This graph is a candidate dependency map. It does not settle the exact ordering of independent analyses, the representation of intermediate facts, or whether any semantic analysis uses a fixed-point algorithm.

## 4. Dependency edges and rationale

| Upstream fact | Downstream fact/barrier | Reason | Closure dependency |
|---|---|---|---|
| Snapshot identity | Every artifact and fact | All results must belong to one compatible source/configuration state | SESSION-001…028 |
| Parsed declarations | Declaration collection | Module-wide uniqueness and declaration inventory require parsed source | AUTH-01, GA-01…03 |
| Declaration collection | Name/callee resolution | Every use must resolve to a stable declaration identity | GA-06/07/14; TAST-004 |
| Resolved identities | Source typing and selected operations | Type analysis must know declaration, parameter and callee identities | GA-04/05/06; source type authority |
| Resolved calls | Module call graph | Call edges require selected callee identities, not spellings | GA-06/07/08/14 |
| Typed operations | Source CFG/effects | CFG and effects must model the selected operations and their semantics | GA-09/12/13; CYR-DOC-0026 |
| Call graph + CFG | Call effects/termination | Transitive call effects and normal-return proofs depend on graph and local control flow | GA-07/08/09/13 |
| Typed Places + CFG | Ownership/borrow/init/Drop | Ownership dataflow requires typed canonical Places and control-flow points/edges | CYR-DOC-0027; PLACE-001…019 |
| Source Type identity | Source-to-IR type mapping | Mapping must preserve approved source semantics and cannot be inferred from LLVM carrier | GA-05; TYPE/LOWER decisions |
| All consumed facts + snapshot | VLU acceptance | Acceptance requires complete, current, compatible dependency closure | VLU-OD-02…07 |
| Accepted VLU + IR contract | Lowering | Lowering consumes validated facts and records preserve/recompute/invalidate dispositions | LOWER-001…018 |

## 5. Candidate stage barriers

| Barrier | Minimum checks | Failure consequence |
|---|---|---|
| B0 — Snapshot bound | Canonical snapshot identity, source/configuration set and dependency graph revision are fixed | No semantic result may be published as current |
| B1 — Syntax/declaration valid | Parser status explicit; declaration inventory and scope context complete | Invalid/recovery source cannot enter normal semantic path |
| B2 — Binding complete | Every required reference/callee has stable resolved identity or explicit error | No type/call/lowering consumer may guess by spelling |
| B3 — Typed facts complete | Every consumed expression/place/call has a valid source Type and selected operation; no hidden ErrorType | No ownership or lowering acceptance |
| B4 — Flow/call context complete | CFG/reachability/divergence and module call graph are complete for the profile | No normal-return claim without required effect proof |
| B5 — Ownership applicability complete | Required Place/ownership/borrow/init/Drop facts exist, or an approved typed profile-scoped non-applicability proof exists | Unknown applicability rejects VLU |
| B6 — Lowering evidence complete | Source-to-IR mapping, provenance and per-fact preservation dispositions are complete | No lowering acceptance |
| B7 — VLU accepted | All dependencies current, compatible and atomically published for the pinned snapshot | Only this barrier grants normal lowering capability |

Barrier names are proposed. They are not existing pass IDs or implemented verifier stages.

## 6. Cycles and iterative analyses

Potential cycles must be explicit, not hidden by pass ordering:

- **Type inference ↔ trait/overload resolution:** if candidate selection depends on inferred types and inference depends on selected operations, the owning type/trait specifications must define iteration and convergence.
- **CFG ↔ ownership:** ownership dataflow consumes CFG; transformations or semantic elaboration that alter control flow may require ownership recomputation.
- **Call graph ↔ effect summaries:** recursion or mutually recursive functions can require fixed-point effect analysis. If the bounded profile rejects all call-graph cycles, the owner must approve that restriction and the resolver must verify acyclicity.
- **Normalization ↔ semantic facts:** desugaring may alter node identity/provenance and fact dependencies. The transformation must preserve, recompute or invalidate each affected fact under CYR-DOC-0084/0085.
- **Incremental invalidation ↔ cache reuse:** a cache hit is not proof; dependency completeness and snapshot compatibility must be re-established under CYR-DOC-0086/0085.

For every admitted cycle, the eventual contract must specify: participating analyses, iteration order or worklist model, monotonicity/termination assumptions, convergence condition, resource bound, diagnostics and failure behavior. Until defined, a pass manager must not resolve the cycle through arbitrary repeated execution.

## 7. Function VLU and module validation context

A function-scoped VLU is only viable if it references a separately validated module context. The module context must carry or reference:
- declaration inventory and uniqueness result;
- declaration-order/forward-reference policy result;
- resolved module call graph;
- recursion/cycle policy verdict;
- module-wide call/effect summaries required by the function;
- shared snapshot and dependency revision.

The function VLU then references its own Typed AST/artifact nodes and per-function semantic facts, plus the exact module-context identity. It cannot certify module-scoped facts from local nodes alone.

This is an engineering recommendation consistent with VLU-OD-01/08, not an accepted owner decision.

## 8. Invalidation propagation

The candidate invalidation direction is conservative:

- Source/configuration/snapshot change → invalidate all dependent frontend facts and VLU capabilities.
- Declaration/import/scope change → invalidate affected binding, type, call graph and downstream facts.
- Type definition or type-rule change → invalidate source type, selected operation, Place projection, ownership and type mapping facts.
- Call target/signature change → invalidate call graph, call effects, caller/callee VLU dependencies and downstream IR.
- CFG/control-flow change → invalidate reachability, effects, ownership/borrow/init/Drop and VLU facts depending on them.
- Place/type/layout change → invalidate Place projections, overlap/ownership evidence and dependent lowering facts.
- Provenance transformation change → invalidate affected source-map and diagnostic provenance records.
- IR mutation after lowering → CYR-DOC-0092 owns post-IR analysis preservation/invalidation; it does not retroactively validate stale frontend facts.

A stable Node ID alone does not preserve semantic facts. Unknown dependency impact must invalidate or force recomputation.

## 9. Open decisions and traceability

- AUTH-01 and GA-01…GA-16, with GA-05 blocking.
- FRONT-001…025: pass descriptors, dependencies, cycles, stage barriers, fact lifecycle and invalidation.
- SESSION-001…028: snapshot identity, dependency graph, lifetime, cache and reuse.
- TAST-002/003/004/009/011/012/014/015/017/018: artifact identity, provenance, fact references and mutability.
- PLACE-001…019: Place, MovePath, BorrowFact, NLL, Drop and verifier obligations.
- LOWER-001…018: lowering unit, source-to-IR mapping, preservation and VLU acceptance.
- FPC-001…025: conformance fixtures, stage oracles and verification.
- SP-031 and PPP-vs-ABI-only remain separate downstream decisions.

No decision is closed by this proposal.

## 10. Required next work

1. Owner-close AUTH-01 and GA-05 before selecting concrete source Type facts.
2. Resolve GA-06/07/08/09/13 as one call/CFG/effect dependency bundle.
3. Choose Place/ownership facts versus typed profile-scoped non-applicability proof under CYR-DOC-0027/0083.
4. Define the first admitted fact-family schemas and producer interfaces only after those semantic decisions.
5. Define stage-barrier test oracles under CYR-DOC-0087.
6. Reconcile frontend invalidation with CYR-DOC-0085 and session/snapshot identity with CYR-DOC-0086.
7. Only then specify C++ pass descriptors, fact storage and VLU validator APIs.

## 11. Status and non-claims

- This is a proposed dependency/barrier model, not an accepted pipeline.
- No pass IDs, C++ APIs, semantic producers or stage barriers are implemented.
- No iterative semantic-analysis algorithm is selected.
- GA-05 remains Open / blocking; Gate A/B remain open.
- No PlaceNonApplicability proof producer exists.
- VLU and frontend pass manager remain unimplemented.
- Compiler implementation progress remains 1/10 (10%).

## 12. Changelog

- **2026-12-22:** Derived a candidate dependency graph and stage barriers from the semantic fact producer matrix and P1-01 profile. Identified semantic cycles, module-context requirements and conservative invalidation dependencies. No owner decision or implementation status changed.


## 13. Source proof contracts versus post-IR analyses — 2026-12-23

Gate B audit §22 refines the candidate proof families without changing the B0–B7 proposal:

- SnapshotCompatibility is coordinated by CYR-DOC-0086.
- CallGraphCompleteness and (if GA-08 excludes recursion) CallGraphAcyclicity are frontend/module facts coordinated by CYR-DOC-0085.
- CallEffectSummary and NormalReturnProof are source-level facts over approved source operations, source CFG and transitive callee summaries.
- ExceptionalExitClassification is a dimension of those source facts; its later encoding as IR terminators/edges belongs to CYR-DOC-0089/0091/0095 and applicable runtime contracts.
- CleanupNonApplicabilityProof is separate from PlaceNonApplicability and remains unavailable pending GA-05 and source ownership/Drop/runtime closure.

This corrects a possible reading of the previous graph: CYR-DOC-0091's IR CFG analysis is not the producer of the source CFG needed to decide whether frontend lowering is valid. CYR-DOC-0092 owns post-IR analysis lifecycle; CYR-DOC-0087 is a conformance oracle, not a semantic producer; CYR-DOC-0088 validates lowering handoff.

If recursion is permitted, the call graph/effect dependency cycle requires the explicit iteration/convergence/failure protocol described by CYR-DOC-0085 §7.3. No producer APIs, pass IDs, owner decisions or implementations are added.
