# GA-05 D01–D12 — Consistency and Closure Audit — 2026-12-23

**Status:** Engineering audit / Proposed — no owner disposition recorded  
**Branch:** develop  
**Scope:** Cross-check of the twelve detailed GA-05 review cards against the canonical Gate A register, bounded Int64 proposal, Gate B Place/ownership and evidence contracts, P1-01 semantic-fact audit, and Smart Passing proposal.  
**Authority boundary:** This audit is not a source-language specification, does not select AUTH-01 Path A/B, and does not close GA-05 or any Gate B decision.

## 1. Executive result

The D01–D12 packet is internally coherent as a decision aid and does not reveal a reason to change the accepted ICP-1 Option A direction. It does, however, contain several dependencies that must be treated as hard gates rather than as a simple sequence of twelve independent approvals.

The most important result is that **D05, D07, D08 and D09 cannot be approved or implemented in isolation**:
- D05's admitted expression set must match the still-open GA-06 argument domain and GA-09 return operand rules.
- D07's direct-call transfer rule requires resolved callee identity, call-graph completeness, and explicit call/effect behavior; the source transfer rule alone cannot prove normal return.
- D08's logical by-value result rule is a source semantic decision, while physical result extraction/return placement is separately owned by ABI contracts; SP-031 decides only whether PPP covers additional non-call transfer boundaries.
- D09's no-Drop/ownership-cleanup proof must not be used as evidence of no panic, divergence, exception, unwind, cancellation, runtime cleanup, or normal return.

No source implementation should begin from the candidate package. The currently safe work is contract reconciliation, abstract conformance planning, and authority recovery/decision preparation.

## 2. Reconciled state

| Area | Audited state | Consequence |
|---|---|---|
| ICP-1 Option A | Accepted profile direction only | Keep the narrow immutable logical by-value profile; do not reopen Option A/B/C without owner action. |
| AUTH-01 | Path A/Path B unselected | No new normative source authority may be silently created. |
| GA-05 | Detailed source Type contract Open / blocking | D01–D12 remain review cards, not accepted clauses. |
| CYR-DOC-0025 | Unverified | Neither archive summary nor LLVM/ABI mapping supplies source Type authority. |
| Gate A | Open | Grammar, function/call/return/effect decisions remain prerequisites. |
| Gate B | Open | TYPE/IR/PLACE/CFG/ABI/SP evidence contracts remain conditional. |
| Place/ownership non-applicability | Not proven | Unknown is not NotApplicable; profile syntax exclusions are insufficient. |
| PPP | Candidate only | Package proposal remains untrusted; compiler validation is independent. |
| ABI | Mandatory for physical call emission | ABI classification is required whether PPP is used or not. |
| SP-031 | Open | Argument-only PPP does not imply PPP result/return coverage. |

## 3. D01–D12 consistency matrix

| Card | Reconciliation finding | Blocking dependency / safe disposition |
|---|---|---|
| D01 — spelling and canonical Type identity | Int64 is a candidate spelling, not an accepted source token or Type identity. | AUTH-01; source lexical/type authority. Keep open. |
| D02 — width, signedness, value domain | Signed 64-bit mathematical domain is a coherent candidate independent of target pointer width. | Owner must approve exact domain and normative preservation relation. Keep open. |
| D03 — representation | Representation-independent mathematical value semantics are compatible with LLVM i64, provided lowering proves value preservation. | Do not infer two's-complement language semantics from LLVM. Keep open. |
| D04 — aliases | Empty alias set is a coherent bounded-profile restriction. | Must reject unapproved spellings through all source/import/metadata paths; full-language alias vision remains separate. Keep open. |
| D05 — legal positions and expressions | Candidate parameter-reference/direct-call-result expression set is not yet aligned with GA-06's open call-argument domain and GA-09's open return rules. | Resolve the positive grammar/semantic allowlist jointly with GA-03/04/06/09/11/12/13. No concrete fixtures yet. |
| D06 — parameter binding | Immutable logical binding/no observable address identity matches accepted ICP-1 direction. Physical register/spill location is not a source Place. | Requires exact binding, address-observability and declaration-identity clauses plus Place proof. Keep open. |
| D07 — argument transfer | Logical by-value/no-borrow/no-retention is coherent but depends on a closed, resolved same-profile callee set. | GA-06/07/08/14/15, call graph and call-effect proof. Do not equate direct syntax with a valid resolved call. |
| D08 — result transfer | Logical by-value/no-alias result semantics are consistent with the accepted direction. | Distinguish source result semantics, logical IR result, ABI extraction/placement, and PPP scope. SP-031 remains open; implementation owner must be explicit. |
| D09 — Drop/ownership cleanup | No ownership payload/Drop is a bounded semantic claim, not a consequence of scalar spelling or one-block syntax. | Requires exact type/operation proof. Scope only source ownership/Drop cleanup; effects and exceptional/runtime cleanup remain separate. |
| D10 — compatibility/conversions | Exact canonical source Type identity with no conversions is coherent for one-type ICP-1. | Must not compare spellings or LLVM carrier types; Gate B Type verifier and provenance required. |
| D11 — identity domains | Source Type, declaration/binding, logical IR Type, LLVM carrier and ABI-lowered signature must remain distinct. | Preserve explicit mapping and provenance; do not collapse identity domains. |
| D12 — target and Smart Passing boundary | Source semantics stay target-independent; Windows x64 classification and PPP route remain downstream. | ABI profile/version and PPP-vs-ABI-only remain Gate B/SP decisions; no target details in GA-05 semantics. |

## 4. Dependency findings

### 4.1 D05 must be reconciled with GA-06 and GA-09

The GA-05 proposal admits parameter references and direct-call results as expression forms, while the canonical Gate A register explicitly leaves the GA-06 call-argument domain open (parameter references only versus nested call results) and leaves GA-09 return semantics proposed. A single shared allowlist must answer, independently:
- which expressions may appear as call arguments;
- whether a direct-call result may itself be passed as an argument;
- which expressions may appear as a function return operand;
- whether a direct-call result may be returned;
- whether nested calls are admitted and how evaluation order is defined.

Do not infer that admitting a call result as a return operand also admits it as a call argument. These are separate grammar/semantic positions.

### 4.2 D07 needs graph/effect closure

A resolved direct call is not proof of an eligible callee or normal return. The required proof chain includes:
- complete declaration and call-target resolution for the whole approved source unit;
- exact same-profile callee membership;
- recursion policy and graph validation;
- call effects and divergence/exception/cleanup treatment;
- source-to-IR mapping and preservation of the facts consumed downstream.

If the profile excludes non-returning or exceptional calls, that exclusion needs an approved source rule and compiler-owned transitive proof. Otherwise IR/CFG must represent those exits. A single syntactic return does not establish normal return.

### 4.3 D08 and SP-031 are related but not identical

D08 is a source-language decision: a function result is a logical by-value value and cannot borrow, alias or retain caller/callee storage. SP-031 is a Smart Passing scope decision for non-call transfer boundaries (such as returns, aggregates or captures). ABI-008 separately owns physical result classification and caller extraction/callee placement under the selected target profile. Therefore:
- D08 can define source result meaning without selecting PPP result optimization;
- ABI result handling remains mandatory;
- SP-031 must explicitly state whether PPP covers result/return boundaries;
- argument-only PPP, if selected, must leave result transfer to a specified ABI/IR path.

### 4.4 D09 proof must remain narrowly scoped

Use a name such as OwnershipCleanupNonApplicabilityProof only if its contract explicitly covers source ownership/Drop obligations. It must not be named or consumed as a generic “no cleanup” or “normal return” proof. Keep separate evidence families for:
- Place/ownership applicability;
- source ownership/Drop cleanup;
- call effects;
- CFG reachability/termination and normal-return behavior;
- exceptional/runtime cleanup.

A no-Drop result cannot establish that a call returns normally or that no runtime cleanup occurs.

### 4.5 Evidence authority and lifecycle

The candidate evidence ledger is a transport/lifecycle design, not a semantic authority. Every evidence kind needs one named producer authority, exact subject/profile/snapshot scope, dependency closure, outcome, and invalidation rule. In particular:
- approved profile is an immutable authority input, not per-file conformance;
- source conformance is produced by compiler-owned analysis;
- PlaceNonApplicability must not be asserted by Smart Passing;
- PPP proposal is untrusted until independent compiler validation;
- VLU validates freshness/completeness but cannot manufacture source facts;
- lowering preserves/recomputes/invalidates facts under explicit rules.

The precise producer choice for PlaceNonApplicability remains open pending CYR-DOC-0083/0088 authority and owner profile approval.

## 5. Safe work now versus blocked work

**Safe now**
1. Preserve this crosswalk as non-normative engineering analysis.
2. Maintain the canonical Gate A register as the sole owner-decision register.
3. Prepare abstract positive/negative conformance cases (not concrete Cyrastra source fixtures).
4. Continue source-authority recovery for CYR-DOC-0025 and AUTH-01 provenance.
5. Specify dependency/traceability matrices and identify evidence producer ownership candidates without freezing APIs.
6. Continue generic Stage 0 infrastructure maintenance only when independently justified and tested.

**Blocked**
1. Lexer/parser grammar and concrete source fixtures.
2. Canonical source Type registry or Type checker.
3. Parameter/call/result semantic producer APIs.
4. PlaceNonApplicability or OwnershipCleanup proof implementation.
5. VLU acceptance/API and evidence-ledger implementation.
6. Cyrastra IR lowering/verifier semantics for this slice.
7. Smart Passing package API, PPP validator, ABI-only fallback or physical call lowering.

These blockers are authority dependencies, not merely missing coding tasks.

## 6. Recommended owner-decision order (non-binding)

1. Resolve AUTH-01 Path A or Path B explicitly.
2. Decide D01–D04 as one source Type identity/value package.
3. Decide D05 jointly with GA-03/04/06/09/11/12/13; publish one closed expression/declaration allowlist.
4. Decide D06–D08 jointly with call graph, recursion, call effects, normal-return and SP-031 boundary.
5. Decide D09 with Place/ownership/Drop applicability and separate exceptional/runtime cleanup treatment.
6. Decide D10–D12 and close source-to-IR identity, target-independent semantics and downstream ABI/PPP ownership.
7. Only then authorize normative spec revisions and dependent Gate B closure work.

This ordering is a recommendation, not an approval and not a selection of Path B.

## 7. Closure criteria

This audit is complete as a consistency review when:
- every D-card has an explicit source authority dependency;
- Gate A and Gate B owners remain unambiguous;
- no proposal is promoted to accepted semantics by cross-reference;
- D05/D07/D08/D09 boundaries are kept distinct;
- all evidence is profile-, subject- and snapshot-scoped;
- concrete source implementation remains blocked until source authority and gates close.

GA-05 remains Open / blocking. Gate A/B remain Open. ICP-1 Option A remains the accepted profile direction only. Overall compiler milestone progress remains 10%.

## 8. Changelog

- **2026-12-23:** Added a cross-contract consistency audit for GA05-D01…D12. Reconciled the decision packet with Gate A GA-05/06/09, Place/ownership proof, semantic-fact minimum set, evidence lifecycle, ABI and Smart Passing boundaries. No owner decision, gate status or implementation status changed.
