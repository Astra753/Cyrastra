# Gate B — Closure Decision Dependency Register

**Date:** 2026-12-22  
**Status:** Draft / Proposed — dependency analysis, not a decision or approval  
**Branch:** `develop`  
**Scope:** Gate B for the candidate P1-01 one-unit, function/parameter/direct-call/return IR slice.

## 1. Purpose and authority

This register consolidates the unresolved decisions that can block or shape Gate B. It is a dependency map, not a replacement for the decision tables in the owning specifications and not a second Gate A register.

Primary authorities reviewed:
- CYR-DOC-0089 v0.2 — IR core and SSA value model (IR-001…IR-018).
- CYR-DOC-0094 v0.2 — IR types and layout (TYPE-001…TYPE-030).
- CYR-DOC-0095 v0.2 — logical function signatures and ABI (ABI-001…ABI-034).
- CYR-DOC-0091 v0.2 — CFG and dominance (CFG-001…CFG-022).
- CYR-DOC-0083 v0.2 — Place, ownership, borrow, initialization and Drop contract.
- CYR-DOC-0074 v0.2 — Smart Passing semantics and plan validation (SP-001…SP-032).
- CYR-DOC-0084/0088 v0.2 — typed frontend facts and lowering boundary.

All six primary specifications remain Draft / Proposed. Their decision IDs remain Open unless their owners explicitly close them. This register does not infer approval from a proposed narrow subset.

## 2. Gate B dependency layers

| Layer | Required outcome | Depends on | Gate B treatment |
|---|---|---|---|
| A — source contract | Exact accepted source grammar, admitted types, call/return semantics | Canonical Gate A register GA-01…GA-16 and source authority evidence | Hard prerequisite. Gate B cannot freeze source-to-IR mapping before this. |
| B1 — IR identity and structure | Module/function/block containment, SSA identity, parameter definitions, terminator contract | IR-001, IR-002, IR-004; relevant CFG-001/002/017 | Close only the one-block profile now; preserve extensibility. |
| B2 — logical types and signatures | Type identity/equality, primitive subset, function signature, parameter/result compatibility | TYPE-001/003/005/006/022; ABI-001/002 | Hard prerequisite for typed call/return IR; exact primitive set remains Gate A-owned. |
| B3 — calls and effects | Direct callee identity, ordered arguments, result shape, conservative effects | IR-005/006/013; ABI-006; source call rules | Hard prerequisite for call IR. Unknown effects must remain conservative. |
| B4 — CFG and control-flow | One-block validity, termination, divergence and exceptional/cleanup boundary | IR-004/009/017; CFG-003/004/007/011/017/021; source control-flow rules | One-block dominance algorithms can be deferred; termination/divergence semantics cannot be assumed away. |
| B5 — Place/ownership | Prove non-applicability or preserve Place/Move/Borrow/init/Drop facts | Gate A type/construct inventory; IR-007/008; CYR-DOC-0083; LOWER contract | Conditional hard prerequisite. Never omit solely because a type is called scalar. |
| B6 — physical call boundary | ABI classification and lowering handoff | ABI-003/004/007/008/024; TYPE-016/017/019; Windows target ADR | Hard prerequisite before physical call emission; detailed ABI cases outside admitted types can be deferred. |
| B7 — Smart Passing | Decide whether PPP is in the selected pipeline and validate if used | SP-001/008/010/013/014/015/020; ABI-025 | Conditional. ABI classification is always required; explicit PPP use is not yet established. |
| B8 — verifier and conformance | Structural/type/semantic verifier outcomes and positive/negative fixtures | IR-009; TYPE-029/030; ABI-030/034; CFG-017; frontend conformance | Hard prerequisite to claiming Gate B closure. |

## 3. Decision matrix — core IR

| Decision IDs | Minimal-slice relevance | Proposed bounded resolution | Prerequisite / closure evidence |
|---|---|---|---|
| IR-001 | Required | Define module → function → one entry block containment; defer nested regions if not used. | Gate A unit/function scope; approved identity/containment schema and malformed-structure tests. |
| IR-002 | Required | Define unique SSA identity and one definition; parameter positions are explicit definitions; operation results define values. | TYPE-001 and function signature contract; duplicate-definition/use-before-definition fixtures. |
| IR-003 | Deferred in positive subset | No inter-block edges means no block arguments instantiated; do not delete the general feature from core IR. | Close only when multi-block CFG is admitted; edge-to-argument fixtures then. |
| IR-004 | Required | Define the normal return terminator for the slice and explicitly state whether non-returning/exceptional exits are excluded or represented. | Gate A control-flow/call semantics; terminator verifier fixtures. |
| IR-005 | Required | Define only the call operation and return terminator needed by the slice; no invented opcode catalogue. | IR-006/013, ABI-006, exact type rules; operation arity/type/result fixtures. |
| IR-006 | Required | Unknown call effects are explicit and conservative; no purity assumption. | Source call-effect authority and reconciliation with 0090/0092; effect-preservation tests. |
| IR-007 | Conditional | Preserve a typed mapping from SSA values to semantic Places only where required; otherwise record a proof of non-applicability for the admitted constructs. | Gate A exact type/construct inventory; Place/SSA identity mapping or non-applicability proof. |
| IR-008 | Conditional | Include ownership operations/facts only if admitted source semantics require them; do not assume omission from “scalar”. | Gate A + CYR-DOC-0083; Move/Borrow/init/Drop fixtures or explicit exclusion proof. |
| IR-009 | Required | Specify verifier phase responsibilities and handoff to type, CFG, ownership and ABI validators. | All applicable verifier owners; negative tests proving invalid IR cannot be marked verified. |
| IR-010/011 | Deferred | Nested regions and constants are outside the current positive subset. | Reopen if literals, structured control flow or nested regions are admitted. |
| IR-012 | Required | Preserve source provenance or explicit synthetic origin for diagnostic-relevant entities. | CYR-DOC-0084/0088; source-to-IR provenance tests. |
| IR-013 | Required | Define a direct-call reference to resolved function identity; indirect calls remain excluded. | ABI-006, Gate A name/call rules; cross-reference and mismatch tests. |
| IR-014/016/017 | Deferred/conditional | Runtime ops, multi-result aggregate operations and exceptional CFG are not in the positive subset, but any call divergence/cleanup behavior must be explicitly classified. | Gate A and runtime/exception semantics; no silent fallthrough assumption. |
| IR-015/018 | Deferred for internal in-memory contract; required before stable external serialization | Do not block an in-memory prototype on textual syntax, but freeze version compatibility before persisted interchange. | Explicit product requirement and producer/verifier/backend compatibility tests. |

## 4. Decision matrix — types and logical signatures

| Decision IDs | Minimal-slice relevance | Proposed bounded resolution | Prerequisite / closure evidence |
|---|---|---|---|
| TYPE-001/002 | Required | Define Type identity and its scope for a single module/context; avoid premature global interning guarantees. | IR identity model; duplicate/foreign Type reference tests. |
| TYPE-003 | Required and Gate A-blocked | Select only the exact owner-approved primitive set; no convenience choice of Int/Int64 or LLVM type. | Gate A GA-05 and verified source type authority; source-to-IR type mapping table. |
| TYPE-004/005 | Conditional on admitted types | Define representation/semantics only for admitted Boolean/character/integer types. | Gate A type decisions; signedness/width/conversion negative and boundary tests. |
| TYPE-006/007 | Required | Define type compatibility/equality and canonicalization behavior for admitted types. | TYPE-001/003; equality and identity conformance tests. |
| TYPE-008…021 | Mostly deferred | Recursive, opaque, unsized, aggregate, pointer and layout features are outside the proposed subset unless Gate A admits them. | Reopen on feature admission; no dependency on unadmitted categories. |
| TYPE-022 | Required | Define function-type/signature relation only to the extent needed for direct calls. | ABI-001/002 and IR-013; signature/call compatibility tests. |
| TYPE-023…027 | Deferred | Variants, objects, overlapping fields, endian-sensitive aggregates and generics are excluded. | Reopen with corresponding source feature. |
| TYPE-028 | Required | Define preservation of type identity/metadata through the minimal lowering/verifier path. | IR-009/012; metadata-preservation test. |
| TYPE-029/030 | Required at closure | Separate target-independent type verification from target-aware layout/ABI checks; define fixture shape. | Verifier phase contract and reproducible positive/negative fixtures. |

## 5. Decision matrix — ABI and Smart Passing

| Decision IDs | Minimal-slice relevance | Proposed bounded resolution | Prerequisite / closure evidence |
|---|---|---|---|
| ABI-001/002 | Required | Define logical signature and identity, independent of physical ABI lowering. | Gate A exact function/type rules; signature identity and call-target tests. |
| ABI-003/004/005 | Required | Bind the logical call to the selected Windows x86-64 ABI family/profile; version identity must be explicit. | Existing target ADR plus a bounded ABI profile; profile mismatch test. |
| ABI-006 | Required | Define direct-call reference and logical argument/result association; indirect calls deferred. | IR-013; callee identity, arity and type mismatch tests. |
| ABI-007/008 | Required before physical call emission | Define parameter/result classification for admitted types only. | TYPE-003/005/022 and Windows profile; caller/callee classification fixtures. |
| ABI-009…023 | Mostly deferred | Aggregate, float/vector, hidden params, varargs, FFI, unwind and tail-call details only if admitted. | Reopen only when feature scope requires them; exception/cleanup cannot be silently ignored if reachable. |
| ABI-024 | Required | Place ABI lowering after logical IR validation and before target-specific call emission. | Agreed pipeline diagram and phase-boundary test. |
| ABI-025 | Conditional | Define PPP/ABI validation interface only if Smart Passing is selected for the call boundary. | SP-010/013/014/020 and ABI classifier contract. |
| ABI-026…034 | Mostly deferred, selected items required later | Physical temporary cleanup, cache, cross-module ABI, diagnostics and fixtures follow once corresponding features and release promises are scoped. | Gate C / release requirements; do not claim stable external ABI now. |
| SP-001…007 | Conditional on Smart Passing use | Do not redefine semantic passing in Gate B; source/ownership authority remains higher. | Gate A and ownership/type contracts. |
| SP-008/009/011/014/015 | Conditional | If PPP is used, define plan identity/evidence/validator/invalidation contract; otherwise document the direct ABI path. | ABI-025 and pass-manager 0092; validator/fallback/invalidation tests. |
| SP-010/013/020 | Required decision even if PPP omitted | Decide exact placement, unknown-evidence policy and ABI ownership; conservative behavior is mandatory. | Pipeline reconciliation and explicit owner decision. |
| SP-016…019/021…032 | Deferred unless feature admitted | Partial moves, custom Drop, storage reuse, aggregates, FFI, async, unwind and optimization policy remain outside the bounded positive subset. | Reopen with relevant language/runtime/target feature. |

## 6. CFG and Place boundary

The one-block profile does **not** require a full dominator-tree implementation, dominance frontiers, loop analysis, or block-argument encoding. It still requires:
- a well-formed entry block;
- ordered operations and same-block SSA definition-before-use;
- exactly one final terminator;
- no operation after the terminator;
- a defined policy for reachable normal return, divergence/non-returning calls, and any exceptional or cleanup behavior the source subset can express.

Therefore CFG-001/002/017 and the applicable parts of CFG-004/007/011/021 remain relevant to the core contract. CFG-003/005/006/008/009/010/012/014/015/016/018/019/020 can be deferred only to the extent that their edge, multi-block, async, loop, or tooling features are not instantiated. CFG-013 versioning/invalidation becomes necessary when CFG-mutating passes exist; it need not block the first immutable one-block IR representation.

CYR-DOC-0083 cannot be bypassed by choosing SSA. SSA value identity is not Place identity. The Gate A type/construct inventory must either establish that Place/ownership/borrow/initialization/Drop facts are inapplicable or the IR must preserve sufficient Place identity and those facts for verification and lowering.


### Place/ownership decision IDs

CYR-DOC-0083 adds an independent Open decision set. For the bounded slice, the most relevant conditional blockers are:
- **PLACE-001 / PLACE-003:** Place identity and conservative alias relation, if any admitted construct creates semantic Places or requires overlap reasoning.
- **PLACE-006 / PLACE-007:** Move-path and initialization-state model, if ownership-bearing values or partial initialization are admitted.
- **PLACE-009 / PLACE-010:** Borrow fact/region and NLL model, only if borrow-bearing constructs are admitted.
- **PLACE-012:** call escape summaries, if call semantics or borrowed values require interprocedural lifetime/escape facts.
- **PLACE-013 / PLACE-014:** Drop obligation and cleanup behavior, if any admitted type can require destruction or exceptional/cancellation cleanup.
- **PLACE-017 / PLACE-018 / PLACE-025:** ownership metadata in IR, verifier placement, and semantic-fact preservation/invalidation whenever those facts apply.

PLACE-002/004/005/008/011/015/016/019…024 can remain deferred only while their projection, aggregate, custom-Drop, async, unsafe, class/alias and advanced diagnostic/cache feature families are excluded. Their Open status is not a blanket proof that the minimal slice needs their full algorithms; conversely, exclusion must be established from Gate A's approved construct/type inventory, not inferred from a one-block or scalar label.

## 7. Gate B closure sequence

1. **Close Gate A first.** Approve source grammar, exact types, call evaluation/effects, return and control-flow constraints. Do not write source fixtures before this.
2. **Freeze the logical type/signature core.** Resolve TYPE-001/003/005/006/022 and ABI-001/002 for the admitted types.
3. **Freeze the minimal structural core.** Resolve IR-001/002/004/005/009/012/013 and the one-block applicable CFG rules.
4. **Resolve semantic obligations.** Close IR-006 and determine Place/ownership applicability under IR-007/008 and CYR-DOC-0083.
5. **Resolve the physical call handoff.** Define ABI-003/004/006/007/008/024 and decide whether Smart Passing/PPP is used (SP-010/013/014/020; ABI-025).
6. **Specify conformance.** Define positive and negative IR fixtures, verifier diagnostics/phase ownership, and source provenance assertions.
7. **Owner review.** Gate B remains Open until the contract and evidence are explicitly approved.

## 8. Items explicitly not blocking the first slice

Unless Gate A expands the feature set, the following are not prerequisites for the initial positive profile: block arguments and inter-block dominance; loops and dominance frontiers; constants/literals; arithmetic; aggregates/variants; pointers/address spaces; generic substitution; indirect calls; FFI; varargs; async; runtime operations; full textual IR serialization; optimization cache persistence; stable cross-module ABI guarantees.

This deferral is scoped, not deletion. A feature must not become implicitly supported merely because a draft contains a general model for it.

## 9. Current implementation status

No decision is closed by this register. No Cyrastra IR, Type registry, verifier, source frontend, ABI lowering or source-to-object compiler stage is implemented by this document. The LLVM IR → COFF fixtures remain hand-authored backend conformance evidence only.

## 10. Changelog

- **2026-12-22:** Initial consolidated Gate B dependency register, mapping the Open decisions in CYR-DOC-0089/0094/0095/0091/0083/0074 to the bounded P1-01 slice and its Gate A prerequisites.
- **2026-12-22:** Corrected the CYR-DOC-0091 decision range to CFG-001…CFG-022 after checking the v0.2 source decision table; CFG-022 is P1/deferred for the one-block positive profile, not absent from the source specification.


## 6. GA-05 source type candidate and ABI dependency follow-up — 2026-12-22

Historical status when this investigation was written: the candidate one-type profile had not yet been selected. **Superseded in part by ICP-1 owner decision:** the narrow immutable by-value Int64 profile direction is now Accepted for the first compiler only. CYR-DOC-0025 remains Unverified; exact source/logical IR Type identity, source mapping, parameter/result transfer and ABI classification remain open. Existing hand-authored LLVM IR COFF fixtures still do not establish source-to-IR mapping or a compiler ABI classifier. Detailed GA-05 remains a hard prerequisite for B2/B6 closure.


## 7. GA-05 bounded Int64 proposal dependency refinement — 2026-12-22

The bounded dependency set in the cited proposal was originally conditional on owner approval. **ICP-1 Option A direction is now Accepted**, but this does not approve every detailed proposal term or close any Gate B ID. The exact source/logical Type contract, signed-value preservation, ABI classification and SP-010/013/014/020 disposition remain open. Arithmetic/overflow/conversion can be deferred only if excluded from ICP-1. Place/ownership/Drop omission requires the compiler-checkable profile/snapshot-scoped proof and reconciliation with CYR-DOC-0083. This remains dependency mapping, not Gate B closure.


## 8. Conditional Int64 IR type profile proposal — 2026-12-22

Created `Cyrastra_Gate_B_Int64_IR_Type_Profile_Proposal_2026-12-22.md` as a conditional proposal before ICP-1 selection. ICP-1 now accepts the profile direction, but the proposal's detailed Type identity/equality, source-to-IR mapping, signature/call/return validation and provenance terms still require normative closure. Type ID schema/allocation, serialization, opcodes, data layout, LLVM attributes and ABI lowering remain outside that proposal. Relevant Gate B IDs remain Open; no TYPE/ABI/SP decision is closed by this historical proposal.


## 9. Windows x64 Int64 ABI profile proposal — 2026-12-22

Created `Cyrastra_Gate_B_Windows_x64_Int64_ABI_Profile_Proposal_2026-12-22.md`. It proposes a versioned project profile for the already accepted Windows x86-64 / Microsoft x64 target family, limited to fixed-prototype functions with the candidate signed Int64 type. It records positional integer argument registers, stack arguments, shadow space, alignment, RAX scalar return and relevant GPR preservation duties, with Microsoft Learn sources.

The proposal also compares three Smart Passing integration modes: PPP for every call; ABI-classifier-only path for formally trivial scalar calls; or a uniform Smart Passing boundary returning a canonical identity plan. It recommends considering the uniform identity-plan path only if GA-05's plain-scalar/by-value semantics and non-applicability evidence are explicitly approved. No option is selected. ABI-001…008/010/014/015/016/025 and SP-008/009/010/011/013/014/020/021 remain Open.


## 10. Minimal Smart Passing Int64 contract proposal — 2026-12-22

Created `Cyrastra_Gate_B_Smart_Passing_Minimal_Int64_Contract_Proposal_2026-12-22.md`. It applies only if GA-05 and the conditional IR/ABI profiles are approved. It proposes a minimal `DirectValueIdentity` plan for the bounded direct-call argument boundary, with no Smart Passing-created address, temporary, copy, move, borrow, split, coercion or storage reuse. Physical register/stack placement remains exclusively with the ABI classifier.

The proposal makes plain by-value/no-Drop/no-reference semantics explicit preconditions, requires authoritative evidence and exact snapshot identity, separates package proposal from compiler-owned validation, and fails closed on missing/unknown/stale evidence. It does not authorize an ABI-only fallback. Result/return scope remains open under SP-031. SP-001/008/009/010/011/013/014/015/020/031 and ABI-025 are not closed.


## 11. Cross-contract audit findings — 2026-12-22

The integrated review is recorded in `Cyrastra_P1_01_Int64_Source_IR_ABI_Smart_Passing_Cross_Contract_Audit_2026-12-22.md`. It found no direct contradiction among the candidate source type, logical IR type, Windows x64 ABI and Smart Passing proposals, but identified seven unresolved closure areas: explicit source by-value/address-identity semantics; source-to-LLVM signed-value preservation; compiler-owned Place/ownership/Drop non-applicability evidence; call-result/return ownership under SP-031; PPP mandatory versus ABI-only path; call effects/divergence/exception/cleanup for the one-block profile; and deterministic ABI profile versus toolchain/layout/cache identity.

The audit proposes a dependency-ordered minimum owner decision set and implementation order. It does not close any Gate A/Gate B/TYPE/ABI/SP decision. All proposals remain Draft / Proposed.

## 12. P1-01 decision-ID scope audit — 2026-12-22

The detailed P1-01 relevance classification for IR-001…IR-018, CFG-001…CFG-022, TYPE-001…TYPE-030, ABI-001…ABI-034, PLACE-001…PLACE-025, SP-001…SP-032 and LOWER-001…LOWER-018 is recorded in [Gate B P1-01 Decision-ID Scope and Readiness Audit](Cyrastra_Gate_B_P1_01_Decision_ID_Scope_and_Readiness_Audit_2026-12-22.md).

The audit does not change the Open status of any decision. It distinguishes full-specification priority from P1-01 slice relevance: a general algorithm may be deferred while the bounded semantic invariant or exclusion proof remains mandatory. In particular, same-block SSA ordering, direct-call identity, source provenance, call effects, non-returning/exceptional behavior, type mapping, target ABI classification and verifier conformance remain bounded-slice requirements. Place/ownership and Smart Passing are conditional on the owner-approved source semantics and pipeline choice. ABI classification remains mandatory even if PPP is omitted.


## 13. Result and return transfer closure audit — 2026-12-22

The [Gate B Result and Return Transfer Closure Audit](Cyrastra_Gate_B_Result_Return_Transfer_Closure_Audit_2026-12-22.md) separates logical result semantics, logical IR call-result/return validation, physical ABI result classification, caller extraction/callee placement and Smart Passing scope.

SP-031 remains Open. The audit identifies three non-binding owner alternatives: argument-only PPP with ABI lowering owning result transfer; PPP extended to result/return; or a strictly specified ABI-only path. It recommends none as an accepted decision. If argument-only PPP is selected, result-side ownership and verifier obligations must be explicit in ABI/IR contracts. GA-05 remains Open / blocking; Gate A/B remain Open.


## 14. Place / ownership non-applicability proof audit — 2026-12-22

The [Gate B Place / Ownership Non-Applicability Proof Audit](Cyrastra_Gate_B_Place_Ownership_NonApplicability_Proof_Audit_2026-12-22.md) defines the evidence needed before omitting Place, initialization, Move/Copy, Borrow, Drop and ownership facts from the bounded P1-01 profile. It separates source binding identity, semantic Place identity, logical SSA Value identity, physical address, Smart Passing carrier identity and ABI location.

The audit requires an owner-approved closed type/operation profile plus compiler-checkable, exact-scope and current evidence; otherwise the relevant Place/ownership facts must be preserved. It records non-binding alternatives (profile-level proof, minimum Place/ownership facts, expanded semantics, or deferring calls/Smart Passing). No option is selected. GA-05 remains Open / blocking; Place/ownership non-applicability is not proven; SP-031 remains separately Open.


## 15. Compiler-owned evidence pipeline audit — 2026-12-22

The [Gate B Compiler-Owned Evidence Pipeline Audit](Cyrastra_Gate_B_Compiler_Owned_Evidence_Pipeline_Audit_2026-12-22.md) maps evidence authorities, producers, consumers, snapshot dependencies, phase ownership and invalidation for Place/ownership non-applicability evidence and dependent PPP/ABI decisions.

It recommends (non-binding) a compiler-owned evidence ledger over immutable compilation snapshots, with typed evidence handles and explicit failure states. It distinguishes normative profile approval from per-compilation conformance proof, and PPP proposal from compiler validation. The exact schema, producer authority, VLU lifecycle and pass-manager invalidation protocol remain unresolved. No API or implementation is approved. GA-05 remains Open / blocking; Gate A/B remain Open.


## 16. Evidence lifecycle and invalidation contract proposal — 2026-12-22

The [Gate B Evidence Lifecycle and Invalidation Contract Proposal](Cyrastra_Gate_B_Evidence_Lifecycle_and_Invalidation_Contract_Proposal_2026-12-22.md) turns the compiler-owned evidence pipeline audit into a candidate lifecycle contract: distinct identity domains, typed evidence handles, explicit outcomes, named producers, dependency closure, immutable snapshots, VLU acceptance, IR evidence preservation, mutation classes and invalidation/preservation certificates.

This remains Draft / Proposed and non-normative. It does not choose the PlaceNonApplicability producer, approve an evidence schema, VLU API, pass-manager protocol or preservation-certificate verifier. AUTH-01 and GA-05 remain open; Gate A/B remain open; no implementation is authorized.


## 17. Evidence pipeline authority reconciliation — 2026-12-22

The [Evidence Pipeline Authority Reconciliation Audit](Cyrastra_Gate_B_Evidence_Pipeline_Authority_Reconciliation_Audit_2026-12-22.md) reconciles the candidate lifecycle model with CYR-DOC-0083/0085/0086/0088/0092. It assigns session/snapshot identity to 0086, frontend fact lifecycle to 0085, semantic fact authority to the owning semantic specifications, frontend-to-IR handoff to 0088 and post-IR analysis invalidation/preservation to 0092. It explicitly rejects treating the evidence ledger or either pass manager as an alternative source of language semantics.

CYR-DOC-0085/0086/0092 v0.2 are new Draft / Proposed editions after owner-declared loss of v0.1 originals; their cross-spec reviews remain provisional and decision IDs remain Open. The audit recommends domain-owned evidence lifecycles joined by session identity. No owner decision or implementation status changes.


## 18. P1-01 VLU contract closure review — 2026-12-22

The [P1-01 VLU Contract Closure Review](Cyrastra_P1_01_VLU_Contract_Closure_Review_2026-12-22.md) identifies the unresolved VLU boundary decisions: lowering-unit granularity/module context, Typed AST versus Frontend IR, acceptance-state model, canonical snapshot binding, dependency closure, lifetime, atomic publication, target independence and evidence-to-IR preservation. It reconciles the proposal with CYR-DOC-0084/0085/0086/0088/0092.

The recommendations are non-binding. No Gate B decision is closed; GA-05 remains blocking; SP-031 and PPP-vs-ABI-only remain open. VLU implementation is not authorized.


## 19. P1-01 semantic fact minimum-set audit — 2026-12-22

The [Semantic Fact Minimum Set and Exclusion Proof Audit](Cyrastra_P1_01_Semantic_Fact_Minimum_Set_and_Exclusion_Proof_Audit_2026-12-22.md) identifies mandatory P1-01 evidence families and the proof obligations for excluding Place/ownership/borrow/Drop, effects and cleanup. It confirms that source-to-IR mapping, CFG/effects, call graph and lowering preservation remain mandatory; grammar exclusions and one-return syntax are not sufficient proofs. GA-05 remains blocking; SP-031 and PPP-vs-ABI-only remain open. No Gate B decision is closed.


## 20. P1-01 frontend fact dependency graph and stage barriers — 2026-12-22

The [Frontend Fact Dependency Graph and Stage Barriers Proposal](Cyrastra_P1_01_Frontend_Fact_Dependency_Graph_and_Stage_Barriers_Proposal_2026-12-22.md) maps the P1-01 fact families into a candidate prerequisite graph and B0–B7 barrier checklist. It identifies module call graph, CFG/effects, Place/ownership and VLU acceptance dependencies, as well as possible semantic cycles requiring explicit iteration/convergence contracts.

This proposal does not close any Gate B decision or authorize pass implementation. GA-05 remains blocking; FRONT/SESSION/PLACE/LOWER dependencies remain open.


## 21. P1-01 semantic producer closure package — 2026-12-22

The [Semantic Producer Closure Package](Cyrastra_P1_01_Semantic_Producer_Closure_Package_2026-12-22.md) sequences the Gate B dependencies after source authority, GA-05, call/CFG/effect and Place/ownership decisions. It requires typed producer contracts, explicit non-applicability evidence, source-to-logical-IR mapping, per-fact lowering preservation and conformance oracles before implementation authorization.

No Gate B decision is closed by this package. GA-05 remains blocking; SP-031 and PPP-vs-ABI-only remain open.


## 22. GA-05 decision simulation — 2026-12-22

The [GA-05 Decision Simulation](Cyrastra_GA05_Decision_Simulation_2026-12-22.md) compares the downstream dependency cost of a typed non-applicability proof (Option A), actual Place/ownership facts (Option B), or deferring the Int64 source path and re-scoping P1-01 (Option C). It explicitly preserves TYPE, PLACE, ABI, SP, SP-031, CFG/effect and VLU dependencies.

No Gate B decision is closed by the simulation. GA-05 remains blocking; SP-031 and the PPP/ABI boundary remain open.


## 23. Owner-selected initial compiler profile — 2026-12-22

The owner selected Option A for the first working compiler (ICP-1): narrow immutable by-value Int64, with no observable address identity, borrowing/references, ownership-bearing payload, Drop or hidden cleanup in the initial profile. This is a temporary profile boundary, not a permanent restriction on Cyrastra; later profiles must add the documented richer language semantics when their authorities/contracts are closed.

Gate B consequences remain mandatory: exact source/logical Type identity and mapping, typed profile/snapshot-bound Place/ownership non-applicability proof, call/effect/termination validation, ABI classification and SP-031 result/return transfer closure. The compiler architecture must preserve extension points for later Place/ownership/borrow/Drop/effect facts. No producer API is authorized yet. AUTH-01 remains open; GA-05 detailed closure remains blocking; Gate A/B remain open.


## 24. ICP-1 owner decision reconciliation — 2026-12-22

The owner has selected ICP-1 Option A (narrow immutable by-value Int64) for the first working compiler only. This selection fixes the intended profile direction and the profile-level exclusions; it does not close any Gate B decision ID. Gate B remains Open. The exact source-to-logical-Type mapping, Type identity/equality, signed-value preservation, profile/snapshot-bound Place/ownership non-applicability evidence, call effects/termination, verifier, Windows x64 ABI and Smart Passing boundary remain required. SP-031 result/return transfer remains Open, and PPP-versus-ABI-only remains unresolved. The full language feature vision and later-profile extension points must be preserved. See [Initial Compiler Profile A Decision](Cyrastra_Initial_Compiler_Profile_A_Decision_2026-12-22.md).


## 25. Call-effect and SP-031 ownership clarification — 2026-12-23

A primary-text review of CYR-DOC-0074 §18, CYR-DOC-0089 §11, CYR-DOC-0091 §§6/11 and CYR-DOC-0095 §§8/11/16/17 clarifies the dependency boundary:

- IR-006 owns the core IR effect classification and conservative treatment of unknown effects; source-level call behavior remains Gate A / CYR-DOC-0026 authority (original remains Unverified).
- CFG-004/007/011/017/021 own the relevant reachability, exit, cleanup/unwind, verifier and non-returning-call treatment.
- ABI-008/CYR-DOC-0095 own physical result classification, caller extraction and callee placement, subject to the selected target ABI and source/IR logical result contracts.
- SP-031 specifically asks whether Smart Passing may optimize non-call transfer boundaries (returns, aggregates, closure/task captures). It does not itself own call-effect inference or all call-site result extraction.
- A one-block/one-return profile still requires an owner-approved normal-return/effect restriction plus compiler-checkable call-graph/effect evidence, or explicit CFG/IR representation of unsupported exits.

This is a clarification of ownership and scope only. No Gate B decision status changes; IR-006, CFG-004/007/011/017/021, ABI-008 and SP-031 remain Open.


## 26. Minimal P1-01 proof contract dependency map — 2026-12-23

Gate B audit §22 proposes six proof/fact contract families and their ownership boundaries. This register entry is a traceability map only; it does not create or close a Gate B decision.

| Candidate contract | Primary dependencies | Decision/authority blockers |
|---|---|---|
| SnapshotCompatibility | CYR-DOC-0086 identity/session/dependency/cache contracts; FRONT/SESSION | SESSION-001…028; FRONT-008/009/018/019; exact snapshot and compatibility schema |
| CallGraphCompleteness | declaration inventory, binding, visibility, call syntax, complete source unit/module scope | AUTH-01; GA-03/04/06/07/14/15; CYR-DOC-0003 and source authority |
| CallGraphAcyclicity | complete resolved call graph and recursion policy | GA-08; if recursion permitted, fixed-point/convergence/failure protocol under CYR-DOC-0085 §7.3 |
| CallEffectSummary | resolved calls, source operations, source CFG, transitive callee summaries, external/runtime contracts | GA-06/08/09/13; CYR-DOC-0026 source semantics; IR-006 after lowering; CFG-021 for IR exit analysis |
| NormalReturnProof | CallGraphCompleteness, applicable recursion proof/protocol, local body/CFG facts, every transitive CallEffectSummary | GA-09/13; IR-004/017 and CFG-007/021 for later IR validation; ABI-021/022 where exceptional ABI/runtime paths apply |
| CleanupNonApplicabilityProof | exact source Type and parameter/result transfer rules, Place/ownership/Drop applicability, call effects and runtime cleanup rules | GA-05; CYR-DOC-0027/0083; PLACE-001…019; SP-024/runtime cleanup; source authority recovery |

Authority clarifications:
- SnapshotCompatibility is a CYR-DOC-0086 compatibility decision, not a new semantic producer.
- Source call graph/effect/normal-return facts must exist before lowering and are frontend facts coordinated by CYR-DOC-0085. CYR-DOC-0091 owns the later IR CFG model and cannot replace source CFG facts.
- CYR-DOC-0087 tests conformance; fixtures do not produce semantic truth.
- CYR-DOC-0088 validates handoff and preservation; it does not re-resolve or manufacture source facts.
- CYR-DOC-0092 owns post-IR analysis validity/invalidation.
- PlaceNonApplicability and CleanupNonApplicability are independent proof obligations.

All listed dependencies remain Open where previously marked Open. This mapping is not a decision, closure proof or implementation authorization.


## 27. ICP-1 ownership cleanup proof scope and Place applicability — 2026-12-23

The focused Place/Ownership audit §14 supplies the current P1-01 applicability matrix. The key dependencies are:

- GA-05 must define immutable/mutable parameter binding, semantic Place/root applicability, source address observability, exact canonical Int64 identity, no-Drop/no-reference payload, and logical value transfer.
- GA-06/09 must close direct-call argument and result semantics, including implicit borrow, retention/escape and transfer behavior.
- GA-07/08 must make the callee set complete and settle declaration visibility/recursion policy before transitive call proofs.
- GA-13 plus runtime/IR exit contracts must handle divergence, panic, unwind, abort, cancellation and exceptional continuations. A no-Drop property does not waive these.
- PLACE-001/006/007/009/010/012/013/014/015/016/017/018/025 remain individually applicable, conditionally excludable or open as classified in the audit; no blanket "ownership N/A" flag is permitted.

The candidate CleanupNonApplicabilityProof is too broad unless narrowed to source ownership/Drop cleanup only. Suggested working name: OwnershipCleanupNonApplicabilityProof. This does not certify no runtime cleanup or normal return. No PLACE or Gate B status changes.


## 28. GA-05 detailed source Type decision crosswalk — 2026-12-23

The [GA-05 Detailed Source Type Contract Decision Packet](Cyrastra_GA05_Detailed_Source_Type_Contract_Decision_Packet_2026-12-23.md) defines review cards D01–D12 and separates source-owner decisions from Gate B closure. The principal downstream mapping is:

- D01/D02/D03/D04/D10: TYPE-001/002/003/005/006/007/022/028; logical Type identity, signed width/domain, representation-preservation, alias/equality and signature references.
- D05: IR-004/005/006/013 and TYPE-022/028; admitted operation/position inventory and rejection before lowering.
- D06: PLACE-001/003/006/007 and stable declaration/binding identity; source parameter binding is not interchangeable with SSA value identity.
- D07: ABI-006/007/008, SP-010/013/020, PLACE-009/010/012 and closed call/effect dependencies.
- D08: ABI-007/008, IR-005/006/009/013 and SP-031; result/return transfer remains independent from argument-only PPP.
- D09: PLACE-013/014/017/018/025, IR-007/008/009, CYR-DOC-0083/0088/0092, CallEffectSummary and NormalReturnProof.
- D11/D12: logical signature and type identity remain distinct from LLVM carrier, ABI-lowered signature and Smart Passing implementation.

This is a dependency crosswalk, not closure. AUTH-01 remains unselected; detailed GA-05 and all listed Gate B decisions remain Open unless their canonical register states otherwise. No implementation is authorized.


## 29. ICP-1 Smart Passing strategy-legality crosswalk — 2026-12-23

The [Smart Passing Architecture Audit §11](Smart_Passing_Architecture_Audit.md#11-2026-12-23--icp-1-smart-passing-strategy-legality-matrix) consolidates the candidate strategy legality boundary for ICP-1. This entry is a dependency crosswalk, not a Gate B decision.

- The only bounded PPP candidate currently described is `DirectValueIdentity` for resolved direct-call arguments, conditional on the complete precondition set in the minimal Int64 proposal.
- The identity plan introduces no address, temporary, copy, move, borrow, split, coercion or storage reuse. It does not assign physical registers, stack slots, shadow space, return registers or LLVM attributes.
- Direct register, stack, indirect, split/coerced and result transport are physical ABI/backend concerns. ABI classification remains mandatory independently of PPP.
- Place/ownership facts may be omitted only after a compiler-checkable, profile- and snapshot-bound proof; source syntax omission or LLVM scalar representation is not proof.
- Unknown/stale evidence rejects the identity plan. No ABI-only fallback is implied or approved.
- The conservative proposed scope is argument-only PPP; SP-031 remains Open and ABI lowering must own result extraction/return placement if that option is selected.
- CallGraphCompleteness, CallEffectSummary, NormalReturnProof and source ownership-cleanup proof are distinct obligations. A no-Drop proof does not establish normal return or absence of runtime exceptional cleanup.

No status changes: AUTH-01 remains unselected; detailed GA-05 and Gate A/B remain Open; SP-008/009/010/011/013/014/015/020/031 and ABI-025 remain Open. This crosswalk does not authorize implementation.

## 2026-12-23 — GA-05 D01–D12 cross-contract reconciliation

See [GA-05 D01–D12 Consistency and Closure Audit](Cyrastra_GA05_D01_D12_Consistency_and_Closure_Audit_2026-12-23.md). The audit confirms that D05 depends jointly on GA-03/04/06/09/11/12/13; D07 requires call-graph, recursion and call-effect closure; D08 separates source result meaning from ABI result extraction and SP-031 PPP scope; D09 is limited to source ownership/Drop cleanup and cannot establish normal return or runtime cleanup. No TYPE/IR/CFG/PLACE/ABI/SP decision is closed. No producer API, VLU, verifier or frontend implementation is authorized.

## 2026-12-23 — Integrated Gate A call/effect closure cross-reference

See [Integrated GA-06/07/08/09/13 Closure Audit](Cyrastra_GA06_GA07_GA08_GA09_GA13_Integrated_Closure_Audit_2026-12-23.md). The audit separates CallGraphCompleteness, conditional CallGraphAcyclicity, CallEffectSummary, NormalReturnProof and source OwnershipCleanupNonApplicabilityProof. These are conceptual evidence categories, not approved APIs or pass IDs. Snapshot compatibility, producer ownership, dependency closure and invalidation are mandatory. PlaceNonApplicability and no-Drop evidence cannot establish normal return or absence of runtime exceptional cleanup. Gate B remains Open.


## 2026-12-23 — GA-14/15/16 dependency update

The integrated GA-14/15/16 audit identifies additional Gate B prerequisites: binding evidence must carry stable SymbolId ownership and compatible snapshot/profile provenance; visibility decisions must be settled before a resolved call graph is considered complete; object-format linkage must consume an approved compiler linkage decision rather than infer source semantics; and diagnostic/recovery states must prevent invalid or stale frontend facts from entering VLU acceptance. These are dependency clarifications only. No EvidenceRecord schema, SymbolId API, pass ID or validator contract is frozen. Gate B remains Open.


## 2026-12-23 — Integrated Gate B readiness cross-reference

See [Integrated Gate B TYPE / IR / ABI / Smart Passing / Evidence Readiness Audit](Cyrastra_Gate_B_Integrated_TYPE_IR_ABI_SmartPassing_Evidence_Readiness_Audit_2026-12-23.md). This cross-reference consolidates the dependency chain without changing any IR/TYPE/CFG/PLACE/ABI/SP/VLU decision status. The key distinction is retained: approved source semantics and compiler-produced semantic evidence precede VLU and logical IR; verifier phases remain separate; Smart Passing proposals are untrusted until compiler validation; ABI classification is independently required; and source ownership/Drop non-applicability does not establish normal return or absence of runtime cleanup. All Gate B decisions remain as previously recorded.


## 2026-12-23 — Identity, snapshot and VLU cross-specification audit

See `Cyrastra_P1_01_Identity_Snapshot_VLU_Cross_Spec_Contradiction_Audit_2026-12-23.md`. The audit adds no Gate B decision and does not change any disposition. It clarifies that the Symbol→Function→LogicalSignature→ABI-lowered Signature mapping, module-context dependency, snapshot/target compatibility, atomic VLU acceptance, verifier stage claims and conditional Place/Drop proof route must be closed in their existing owner specifications. Keep Gate B Open.


## 8. Authority-path reconciliation — 2026-12-24

Historical sections of this register that describe AUTH-01 Path A/Path B as unselected predate the owner decision in the canonical Gate A register §17. **Path B is now selected**: the project is creating a new versioned bounded P1-01 source authority, CYR-SPEC-P1-01 v0.1.0. The historical source records remain Unverified and are not recovered. This changes only the authority-path status; it does not close Gate A, detailed GA-05, any GA-06…GA-16 decision, or any Gate B decision. All dependent Gate B IDs remain Open unless their owning specification explicitly records closure. See `Cyrastra_P1_01_Gate_A_Gate_B_Decision_Readiness_Reconciliation_v0.1.0.md`.
## 9. Targeted historical crosswalk reconciliation — 2026-12-24

Section 8 establishes the current authority-path status and takes precedence over earlier dated crosswalk entries. For avoidance of doubt, the following two passages in this register are historical and their AUTH-01 wording is superseded:

- The 2026-12-23 GA-05 D01–D12 cross-contract reconciliation near the former §28 entry says “AUTH-01 remains unselected”.
- The 2026-12-23 ICP-1 Smart Passing strategy-legality crosswalk near the former §29 entry says “AUTH-01 remains unselected”.

Both statements described the state when written. **Current status: Path B selected; CYR-SPEC-P1-01 v0.1.0 is the new bounded authority track; historical source records remain Unverified and are not recovered.** The substantive dependency findings in those two crosswalks remain applicable. This targeted note changes no GA, IR, TYPE, CFG, PLACE, ABI, SP or VLU decision status. Detailed GA-05 remains Open / blocking; Gate A and Gate B remain Open; no conforming implementation is authorized.

See [CYR-P1-01 Canonical Decision Register Reconciliation](audits/Cyrastra_P1_01_Canonical_Decision_Register_Reconciliation_v0.1.0.md).


## 30. P1-01 non-applicability producer authority decisions — 2026-12-25

The owner-delegated engineering decisions CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001 resolve the producer-authority choices previously left open in the evidence producer authority matrix.

- **EA-10 PlaceNonApplicability:** the sole producer is Frontend Profile Conformance Analysis under CYR-DOC-0085. It proves exact profile membership and Place non-applicability only for a complete typed subject and an explicit, approved operation/type applicability catalog. Positive Place, initialization, Move, borrow/reborrow and ownership facts remain with the source Place/ownership analyses under CYR-DOC-0027/0083. A syntax-only allowlist, scalar carrier or missing Place record is not proof.
- **EA-11 OwnershipCleanupNonApplicability:** the sole producer is Source Ownership/Drop Cleanup Analysis as a distinct result in the source ownership/Drop analysis domain under CYR-DOC-0027/0083, coordinated by CYR-DOC-0085. It must cover the complete typed value/type/operation/call subject and the exits required by the approved ownership contract. It cannot be inferred by Profile Conformance or substituted by PlaceNonApplicability.
- **CYR-DOC-0086** remains the owner of compilation snapshot/session identity and compatibility. **CYR-DOC-0085** coordinates frontend scheduling and invalidation but does not create semantic truth. **CYR-DOC-0088/VLU** validates the boundary and consumes evidence but does not produce either semantic proof. CYR-DOC-0092 remains post-IR lifecycle authority.
- OwnershipCleanupNonApplicability is limited to source ownership/Drop cleanup. It does not prove no panic, throw, unwind, abort, cancellation, runtime cleanup, side effects, divergence or normal return. Those remain separate runtime, CFG and call-effect contracts.

The decisions select producer authority only. Exact profile/operation inventory, proof subjects, exit coverage, schemas, validators, conformance closure and implementation remain Open. Gate A and Gate B remain Open; GA-05 remains Open/blocking; no compiler implementation milestone is earned.

