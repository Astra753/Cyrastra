# Cyrastra P1-01 — Semantic Producer Closure Package — 2026-12-22

**Status:** Engineering closure package — Draft / Proposed; no owner decisions recorded  
**Branch:** develop  
**Purpose:** Convert the existing semantic fact matrix, minimum-fact audit and dependency graph into a bounded decision sequence for closing P1-01 producer contracts. This package is a work-order and acceptance checklist, not a second decision register and not an implementation authorization.

## 1. Executive conclusion

The first P1-01 implementation slice cannot safely begin by defining generic producer APIs. Producer schemas depend on source-language decisions and semantic authority that remain open.

The critical path is:

1. choose the source authority path (AUTH-01 / Path A or Path B);
2. close GA-05 and the source value/address-identity contract;
3. close the function/call/declaration/control-flow envelope (GA-03/04/06/07/08/09/13/14/15);
4. close the effect, normal-return and cleanup policy for calls;
5. choose the Place/ownership/borrow/Drop treatment: actual facts or a typed profile-scoped non-applicability proof;
6. close artifact identity, source provenance and snapshot/dependency lifecycle;
7. specify producer contracts and VLU acceptance only against those closed semantic rules;
8. define source-to-logical-IR mapping and per-fact lowering preservation;
9. derive conformance fixtures and only then authorize implementation.

**GA-05 remains the first hard blocker.** No source Type inventory, Int64 identity, source-to-IR mapping, Place exclusion or ABI implication is approved by this package.

## 2. Authority and decision-register boundary

This package coordinates, but does not replace, canonical registers:

- Gate A owner decisions: Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md (AUTH-01 and GA-01…GA-16).
- Gate B dependencies: Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md.
- Frontend fact authority/producer responsibilities: Cyrastra_P1_01_Frontend_Semantic_Fact_Producer_Matrix_2026-12-22.md.
- Semantic minimum and exclusion proofs: Cyrastra_P1_01_Semantic_Fact_Minimum_Set_and_Exclusion_Proof_Audit_2026-12-22.md.
- Dependency graph and stage barriers: Cyrastra_P1_01_Frontend_Fact_Dependency_Graph_and_Stage_Barriers_Proposal_2026-12-22.md.
- VLU closure: Cyrastra_P1_01_VLU_Contract_Closure_Review_2026-12-22.md.

Owner decisions must be recorded in the canonical Gate A or Gate B registers with rationale, status and evidence. Recommendations in this package are not selections.

## 3. Decision closure sequence

| Order | Closure bundle | Canonical decisions / authority | Required owner outcome | Blocks |
|---:|---|---|---|---|
| 0 | Source authority | AUTH-01; historical recovery check | Explicit Path A (verified originals) or Path B (new versioned normative authority) | All source grammar and semantic closure |
| 1 | Source type/value foundation | GA-05; CYR-DOC-0025; bounded Int64 source proposal | Closed source type inventory, type identity, literal/operation rules, parameter/result transfer, address observability and conversion rules | Typing, Place, logical IR mapping, ABI |
| 2 | Declaration and binding | GA-03/04/06/07/14/15 | Function/parameter namespace, annotation grammar, call syntax/argument domain, declaration order, stable symbol identity, visibility/linkage | Binding, selected callee and call graph |
| 3 | Control flow and calls | GA-08/09/13; CYR-DOC-0026; Gate B CFG | Recursion policy, body/return semantics, CFG profile, call graph cycle policy, exceptional/diverging behavior | CFG, effect and termination facts |
| 4 | Effects and cleanup | GA-06/08/09/13; source execution authority; CFG/IR verifier | Normal-return/effect profile or explicit representation of divergence, panic, throw/unwind, cancellation and cleanup | Call effect summaries and VLU acceptance |
| 5 | Place/ownership applicability | GA-05; CYR-DOC-0027; CYR-DOC-0083; PLACE-001…025 | Actual Place/ownership facts, or owner-approved typed proof for exact admitted types/operations/profile | Place, Move/init, borrow, Drop, PPP prerequisites |
| 6 | Artifact/snapshot/provenance | CYR-DOC-0084/0085/0086; TAST/FRONT/SESSION decisions | Identity domains, immutable artifact lifetime, provenance, dependency closure, invalidation and recovery states | Every producer and VLU |
| 7 | Producer/VLU contracts | CYR-DOC-0085/0087/0088; VLU-OD-01…11 | Fact schema, scope, producer, prerequisites, validity, unknown/error state, verifier and publication behavior | VLU and lowering |
| 8 | IR/ABI/PPP reconciliation | CYR-DOC-0094/0091; TYPE/ABI/SP; SP-031 | Logical IR mapping, call/result transfer, ABI classifier boundary and PPP scope | Executable backend lowering |
| 9 | Conformance and implementation authorization | CYR-DOC-0087; FPC-001…025; Gate B verifier | Positive/negative fixture oracle, deterministic diagnostics, stage tests, closure evidence | Implementation authorization |

**Ordering note:** rows 2–5 may require coordinated owner review, but producer schema work must not assume unresolved choices. Rows 6–8 have cross-dependencies; use explicit dependency edges and cycle protocols rather than assuming a simple total pass order.

## 4. Minimal producer contract template

Every producer contract must specify all fields below before a C++ API is proposed:

| Field | Required content |
|---|---|
| Producer identity | Stable contract ID and version; owning specification and semantic authority |
| Input artifact | Exact artifact kind, identity domain, snapshot and mutability/lifetime |
| Fact identity | Distinct typed identity; no reuse of NodeId/SymbolId/TypeId/PlaceId/CFGId/address/LLVM values across domains |
| Fact scope | Node, function, module, compilation, target profile or exact operation scope |
| Preconditions | Required upstream facts and accepted states; no implicit lookup or inferred defaults |
| Output | Typed fact schema, provenance and dependency references |
| Completeness | Exact set of entities/operations for which the producer must emit a fact |
| Failure model | Invalid, Error, Unknown, Unsupported, Stale, Conflict and InternalFailure distinctions where applicable |
| Validation | Structural invariants, semantic checks, consistency and completeness checks |
| Invalidation | Upstream changes that invalidate the fact; transitive propagation |
| Determinism | Stable output and diagnostic ordering for the same snapshot/configuration |
| Publication | Atomicity, candidate versus accepted state, and snapshot pinning |
| Consumer contract | What downstream stages may conclude; explicit non-claims |

No producer may encode “not applicable” by absence of a record. Applicability must be explicit and justified by the owning semantic contract.

## 5. Minimum producer closure matrix

| Producer family | Owning authority | Minimum output | Preconditions | Closure status |
|---|---|---|---|---|
| Snapshot/dependency context | CYR-DOC-0086; coordinated by CYR-DOC-0085 | Snapshot identity, source/configuration revisions, dependency closure and freshness verdict | Session and source identity contract | Open |
| Syntax/recovery/provenance | Approved grammar + CYR-DOC-0084 | Parse/recovery status, source origin and explicit synthetic/transformed provenance | AUTH-01, lexical and grammar contract | Blocked |
| Declaration inventory | Gate A; CYR-DOC-0003 | Stable declaration and parameter identities, namespace and duplicate diagnostics | Concrete declarations, identifier and scope rules | Open |
| Name/callee binding | Gate A; CYR-DOC-0003 | Resolved SymbolId, target declaration, binding state and source provenance | Declaration inventory, lookup/order/visibility rules | Open |
| Source typing/operation selection | CYR-DOC-0025 and approved type authorities | Source TypeId, typed expression/place, selected operation, compatibility result | GA-05 and exact type/operator/conversion rules | **Blocked by GA-05** |
| Module call graph | GA-06/07/08/14; source call authority | Resolved caller/callee edges, graph revision and cycle verdict | Complete binding and direct-call domain | Open |
| CFG/reachability/divergence | CYR-DOC-0026; CYR-DOC-0091 for IR CFG | Blocks/edges/terminators, reachability and divergence/exit classification | Approved body/control-flow semantics | Open |
| Call effects/termination | Source execution authority; CFG/IR contract | Call effect summary, normal-return/divergence/exception/cleanup facts | Complete call graph and CFG | Open |
| Canonical Place | CYR-DOC-0083; CYR-DOC-0027 | PlaceId, root identity, typed projections and provenance | Binding, source typing, projection/layout rules | Open |
| Move/init/ownership | CYR-DOC-0027; CYR-DOC-0083 | MovePath/state facts at required CFG points | Canonical Places, CFG, Copy/Move and initialization rules | Open |
| Borrow/reborrow/lifetime | CYR-DOC-0027; CYR-DOC-0083 | BorrowId, region, access, escape and reborrow facts | Places, CFG, call summaries and lifetime rules | Open |
| Drop/cleanup | CYR-DOC-0027; CYR-DOC-0083 | Obligations, transfer/discharge and exit cleanup facts | Type Drop behavior, ownership states and exit/effect model | Open |
| Place/ownership applicability proof | Must be approved by Gate A + CYR-DOC-0027/0083 | Typed, scoped, snapshot-bound proof with rule and complete coverage | Closed source type/value/address-identity rules | **Not established** |
| Source-to-logical-IR mapping | CYR-DOC-0094 + approved source type authority | Total mapping from each admitted SourceTypeId to logical IR type/semantics | GA-05 and logical IR type decisions | **Blocked** |
| Lowering preservation | CYR-DOC-0088 | Per-fact preserve/recompute/invalidate/discharge disposition and evidence reference | Accepted VLU and receiving IR contract | Open |
| VLU validation/publication | CYR-DOC-0088; CYR-DOC-0085/0086 | Candidate, complete dependency verdict and immutable accepted capability | All required facts current and compatible | Open |

The matrix is a proposed minimum contract inventory. It does not mandate that each row become a separate compiler pass; one implementation unit may produce multiple fact families if authority, validation and invalidation remain explicit.

## 6. Non-applicability proof acceptance rule

If the owner chooses to omit a semantic analysis for the bounded profile, the alternative must be a typed proof, not a prose claim or absent fact.

Minimum proof fields:

1. proof identity and schema/version;
2. owning approved source rule and decision IDs;
3. exact source profile and compilation snapshot;
4. complete set of covered source TypeIds and operation/call categories;
5. explicit premises (e.g. value transfer, address non-observability, no Drop, no borrow escape, no hidden cleanup);
6. evidence references proving every premise;
7. producer identity and verifier identity;
8. validity and invalidation dependencies;
9. explicit negative boundary listing unsupported cases;
10. deterministic failure when coverage is incomplete, unknown or stale.

A proof for one type or operation cannot be generalized to an unlisted type, overload, intrinsic, call, or later language profile. A proof of argument transfer does not prove result/return transfer.

## 7. Call/effect closure: mandatory distinctions

The P1-01 one-return proposal must answer all of these independently:

- Is every admitted direct call guaranteed to return normally?
- Can a callee diverge?
- Can a callee panic, throw, unwind or cancel?
- Can a call allocate, create ownership, borrow, retain, or require cleanup?
- Are calls permitted to be recursive or mutually recursive?
- Are argument expressions limited to parameter references, or may they contain nested calls?
- If nested calls are admitted, what is the evaluation order and how are intermediate effects represented?
- Are call-result and function-return transfers part of Smart Passing or the ABI/IR contract?

Until these questions close, a caller's single return statement cannot establish normal termination, purity, absence of cleanup or trivial argument/result transfer.

SP-031 remains separately open. Argument-only PPP must not be used as evidence for result/return semantics.

## 8. Required conformance oracles after owner decisions

Do not create normative source fixtures until grammar and lexical authority is approved. After approval, the fixture plan must include:

- positive: valid declarations, binding, exact type matches, permitted direct calls, acyclic call graph and accepted effect profile;
- binding negatives: unknown/duplicate names, wrong namespace, invalid visibility, prohibited forward reference/cycle;
- typing negatives: unknown source type, argument/result mismatch, unsupported conversion/operator and stale type identity;
- flow/effect negatives: diverging/throwing/panicking/cleanup-bearing callee where excluded, invalid return shape, forbidden recursion;
- ownership negatives: uninitialized/moved read, illegal borrow/escape, unaccounted Drop where applicable;
- proof negatives: missing type coverage, wrong profile/snapshot, stale evidence, unsupported operation, incomplete dependency closure;
- VLU negatives: missing, conflicting, stale, cross-snapshot and internally inconsistent facts;
- lowering negatives: missing source-to-IR mapping or absent preserve/recompute/invalidate disposition.

Each fixture must identify the exact stage oracle and expected diagnostic/verdict, not merely assert that compilation fails.

## 9. Implementation authorization checklist

Implementation may be considered only when all required items are demonstrably closed:

- [ ] AUTH-01 selected and evidence provenance recorded.
- [ ] GA-05 closed with source Type identity, exact value/address semantics and mapping prerequisites.
- [ ] Concrete grammar and lexical rules approved for the P1-01 subset.
- [ ] Declaration, binding, direct-call, order and recursion rules approved.
- [ ] CFG, return, divergence, exception and cleanup semantics approved.
- [ ] Place/ownership analysis or typed non-applicability proof path approved.
- [ ] Artifact identity, provenance, snapshot and invalidation contracts closed.
- [ ] Every required producer has a complete contract using §4.
- [ ] VLU acceptance is fail-closed, atomic and tied to a pinned snapshot.
- [ ] Source-to-logical-IR mapping and lowering preservation are closed.
- [ ] SP-031 and ABI/PPP boundaries are resolved for any implemented call/return path.
- [ ] Positive and negative conformance oracles are approved.
- [ ] Required Gate B verifier decisions are closed for the chosen profile.

A checkbox is not complete because a proposal exists. It requires an owner decision or an explicitly accepted specification plus traceable verification evidence.

## 10. Next executable work after closure

Once the blockers close, implement in this order, subject to the final dependency graph:

1. stable typed fact handles and snapshot-bound dependency references;
2. declaration/binding producer and verifier;
3. source typing/operation-selection producer and verifier;
4. call graph + CFG/effect producer and verifier;
5. Place/ownership facts or approved applicability proof producer;
6. provenance and invalidation integration;
7. VLU candidate assembly, completeness validation and atomic acceptance;
8. source-to-logical-IR mapping and lowering preservation validator;
9. conformance fixtures and only then frontend/IR lowering integration.

This is a candidate work order, not a promise that all producers are separate passes.

## 11. Status and non-claims

- No owner decision is made or inferred.
- AUTH-01 remains unselected; GA-05 remains Open / blocking.
- Gate A and Gate B remain Open.
- Place/ownership non-applicability is not proven.
- Call-effect/termination/cleanup policy remains open.
- SP-031 and PPP-vs-ABI-only remain open.
- No producer API, VLU validator, stage barrier or source frontend implementation is claimed.
- Compiler implementation progress remains 1/10 (10%).

## 12. Changelog

- **2026-12-22:** Consolidated the semantic producer closure sequence, minimum producer contract fields, non-applicability proof requirements, call/effect questions and implementation authorization checklist. No owner decision or implementation status changed.


## 13. GA-05 evidence closure follow-up

The [GA-05 Source Type Identity and Value Semantics Closure Audit](Cyrastra_GA05_Source_Type_Identity_and_Value_Semantics_Closure_Audit_2026-12-22.md) now separates the source-type identity, value/representation, parameter/result transfer, address-observability and ownership/Drop decisions that must precede typing and Place applicability producers. The producer sequence in this package is unchanged: AUTH-01 and GA-05 remain first blockers; no producer API is authorized.


## 14. Minimal compiler-owned proof contract decomposition — 2026-12-23

Gate B Minimal Normative Change-Set Audit §22 defines a bounded engineering decomposition for the P1-01 proof obligations:

1. SnapshotCompatibility — CYR-DOC-0086 session-owned compatibility check, not a semantic producer.
2. CallGraphCompleteness — frontend call/declaration analysis under approved source rules.
3. CallGraphAcyclicity — conditional derived graph proof only if GA-08 prohibits recursion; otherwise recursion requires an explicit fixed-point/effect-summary protocol.
4. CallEffectSummary — source operation/call effect analysis under approved source/control-flow authority.
5. NormalReturnProof — derived proof over the source body/CFG and all transitive callee summaries; not a syntactic return counter.
6. CleanupNonApplicabilityProof — not established; requires closed GA-05 and source ownership/Drop/runtime rules plus an owner-approved producer.

ExceptionalExitClassification is a dimension of source CallEffectSummary/NormalReturnProof and must be distinguished from its later IR CFG encoding. CYR-DOC-0091 owns IR CFG after lowering; it does not replace the source CFG facts needed before lowering. CYR-DOC-0085 owns frontend lifecycle/invalidation, CYR-DOC-0086 snapshot identity, CYR-DOC-0087 conformance, CYR-DOC-0088 lowering handoff and CYR-DOC-0092 post-IR analyses.

PlaceNonApplicability does not imply CleanupNonApplicability. Unknown or absent evidence cannot be promoted to a positive proof. Category-specific schemas, subject scope, dependency closure, provenance, validity and invalidation must be specified before APIs; no universal evidence ledger, pass IDs or C++ interfaces are approved.

This section refines the closure work order only. AUTH-01, GA-05, GA-06/07/08/09/13, FRONT, SESSION, FPC, LOWER, VLU and applicable Gate B decisions remain Open. No implementation authorization changes.
