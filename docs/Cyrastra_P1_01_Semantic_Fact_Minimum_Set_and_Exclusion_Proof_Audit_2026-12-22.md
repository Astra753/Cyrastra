# Cyrastra P1-01 — Semantic Fact Minimum Set and Exclusion Proof Audit — 2026-12-22

**Status:** Cross-contract applicability audit — Proposed; no owner decisions recorded  
**Branch:** develop  
**Purpose:** Determine the minimum semantic fact families required by the proposed P1-01 bounded source profile, distinguish mandatory facts from facts that may be excluded only by an approved proof, and identify blockers before producer APIs or VLU implementation.

## 1. Executive conclusion

The P1-01 source proposal is intentionally narrow: one compilation unit, ordinary non-generic functions, explicit parameter/result annotations, a body with one return, and a return operand that is a parameter reference or direct call. It excludes many language constructs. However, **a small grammar is not by itself proof that semantic analyses are unnecessary**.

Findings:

1. Snapshot, source provenance, declaration identity, source types, selected call targets, module call graph, call effects/termination, CFG/reachability and lowering preservation are mandatory even for the narrow profile.
2. Place/ownership/borrow/initialization/Drop facts cannot yet be excluded. Candidate type and grammar exclusions are not a formal proof that parameter/result storage identity is unobservable or that no ownership-relevant obligations exist.
3. One return statement does not prove that a called function returns normally. The source contract must exclude divergence, panic, throw/unwind, cleanup and hidden ownership effects, or the IR/CFG must represent them.
4. The proposed Int64 profile remains conditional. GA-05 is blocking; source Type identity, by-value semantics and source-to-logical-IR mapping are not approved.
5. Smart Passing's proposed argument-only scope does not prove call-result/function-return transfer. SP-031 remains open.
6. VLU must validate module-wide premises even if the lowering unit is eventually one function.

**Result:** no semantic producer family can be silently omitted from the first slice. Some families may be discharged by explicit approved profile-scoped proofs, but the proof producer, evidence type and validator remain to be approved.

## 2. Evidence and authority boundary

Reviewed the P1-01 Bounded Source Language Contract, Gate A canonical decision register and GA-05 proposal, Gate B Minimal IR and Int64 IR type proposals, P1-01 Int64 Source/IR/ABI/Smart Passing cross-contract audit, Smart Passing proposal, SP-031 boundary, and CYR-DOC-0083/0084/0085/0086/0088/0091/0092/0094/0095.

All relevant proposals remain Draft / Proposed. This audit makes no owner decision and does not authorize implementation.

## 3. P1-01 profile assumptions under review

The candidate profile currently proposes:
- one source compilation unit;
- ordinary, non-generic functions;
- explicit parameter and result annotations;
- direct statically resolved calls in the same unit;
- exact arity and type matching;
- no implicit conversions, overloads, function values or dynamic dispatch;
- exactly one return statement per function body;
- return operand is a parameter reference or direct-call result;
- no branches, loops, exceptions, panic or defer;
- ownership-bearing/reference/pointer/aggregate/dynamic types excluded unless separately proven admissible.

These are proposed constraints, not accepted source rules. Direct-call syntax, argument expression domain, declaration ordering, recursion, type inventory, effects and diagnostics remain open.

## 4. Minimum required fact families

| Fact family | Required in P1-01? | Reason | Can it be discharged by profile proof? | Current blocker |
|---|---|---|---|---|
| Snapshot/source identity | Yes | Every artifact and fact must be attributable to exact source/configuration state | No; foundational identity | SESSION-001…028 |
| Syntax/recovery state | Yes | VLU must distinguish valid source from parser recovery/error nodes | No; source must be parsed and validated | AUTH-01, grammar/lexical contract |
| Declaration and parameter identity | Yes | Parameter references and callees must resolve to stable declarations, not spelling | No; resolver result required | GA-03/06/07/14; TAST-004 |
| Source Type identity | Yes | Parameter, result, call operand/result compatibility requires authoritative source types | No; source type authority required | GA-05 blocking |
| Selected callee identity | Yes | Direct calls must target the exact resolved declaration | No; resolver result required | GA-06/07/08/14 |
| Module call graph | Yes where order/recursion policy is module-scoped | Proves eligible call targets and any acyclicity restriction | Only if owner-approved rules simplify graph checks; target resolution still required | GA-07/08 |
| CFG/reachability/divergence | Yes | One return syntax node does not prove normal execution or absence of diverging calls | No; CFG/effect proof required | GA-09/13; Gate B CFG |
| Call effects/termination | Yes | Callee may diverge, panic, throw, unwind or require cleanup despite caller's one return | Only under an approved and checked call-effect restriction | GA-06/08/09/13 |
| Source provenance | Yes | Diagnostics and semantic facts need valid source origins | No; provenance must be carried | TAST-002/009/015 |
| Source-to-logical-IR mapping | Yes | Every consumed source type/value/call/result needs a semantics-preserving logical IR representation | No; explicit mapping required | GA-05; TYPE/LOWER |
| Lowering preservation disposition | Yes | Lowering must preserve, recompute or invalidate every relied-upon fact | No; per-fact disposition required | LOWER-014 |
| VLU verdict/dependency freshness | Yes | Prevents stale, incomplete or cross-snapshot facts from being consumed | No; boundary validator required | VLU-OD-03…07 |

## 5. Conditional families: proof required before omission

### 5.1 Place and ownership

The P1-01 proposal excludes reference, pointer, aggregate and ownership-bearing types unless separately proven admissible. That is a useful syntax/type boundary, but not a complete semantic proof.

The Int64 cross-contract audit identifies missing source-level premises:
- explicit plain by-value parameter and result transfer semantics;
- explicit absence of user-observable parameter/result storage address identity;
- no admitted operation can expose or compare those addresses;
- no Drop behavior or ownership-bearing payload;
- no hidden borrow/ownership effects in calls;
- exact source Type identity and operation scope for the applicability proof.

A scalar type is not sufficient evidence. Absence of reference syntax alone is not sufficient evidence. The proof must be compiler-owned, typed and scoped to the approved profile, source Type identity, operation and snapshot.

**Required owner choice:** either (1) approve a bounded source contract proving admitted operations are outside Place/ownership analysis and define a typed PlaceNonApplicability/equivalent proof producer; or (2) run the required Place/ownership analyses and carry their facts.

Until selected and validated, Place/ownership status is **Unknown**, not NotApplicable. CYR-DOC-0083 defines the shared Place/borrow/ownership-to-IR contract; source ownership/lifetime rules remain under CYR-DOC-0027 and applicable language authorities.

### 5.2 Drop and cleanup

Excluding user-defined Drop-bearing types does not prove no cleanup obligations exist. The type profile and call/effect contracts must prove that every admitted value has no Drop obligation and that no called operation creates hidden cleanup obligations. Otherwise Drop analysis facts are required.

### 5.3 Borrow and lifetime

Excluding source references is not enough if parameter passing, result transfer, call boundaries or hidden representation can create observable borrow/address semantics. The source contract must explicitly define value transfer and address observability. Otherwise borrow/lifetime applicability remains Unknown.

### 5.4 CFG and effects

One return statement means the body has one syntactic return, not necessarily one normal execution path. A call may diverge, panic/throw/unwind or require cleanup. The first profile must either explicitly exclude these behaviors and provide a producer/validator proof, or represent them in CFG/IR and verify them. The current one-block proposal cannot erase them.

### 5.5 Smart Passing

The current Smart Passing proposal is argument-only. It does not own source type semantics, Place/ownership proof, call effects or result/return transfer. ABI result classification is separate. Until SP-031 and PPP-vs-ABI-only are decided, do not claim PPP validates the full call/return boundary.

## 6. Proposed minimum proof package for P1-01

| Proof/evidence | Scope | Required producer/authority | Fail-closed condition |
|---|---|---|---|
| Snapshot compatibility | Session/unit/all referenced artifacts | CYR-DOC-0086 session coordinator | Cross-snapshot or unknown dependency |
| Source profile conformance | Whole compilation unit | Owner-approved profile validator | Unsupported syntax/type/construct or unknown grammar status |
| Declaration/binding completeness | Whole unit + each function | Name/scope resolver | Missing, ambiguous or stale Symbol identity |
| Type completeness/compatibility | Parameters, call operands/results and function result | Approved source type analysis | Error/unknown Type or missing exact mapping |
| Call graph validity | Whole unit/module context | Resolved call graph analysis | Unresolved edge, prohibited cycle or stale graph |
| Normal-return/effect proof | Each call and transitive callee dependency | Approved effect analysis or explicit profile proof producer | Divergence/exception/cleanup not excluded or represented |
| Place/ownership applicability | Each type/operation in profile | CYR-DOC-0083/0027 analysis or approved profile proof producer | Unknown applicability; missing Place/ownership/Drop facts |
| Provenance completeness | Every consumed source/semantic entity | Frontend provenance producer | Missing or invalid source/synthetic origin |
| Lowering mapping/preservation | Each consumed source fact/type/operation | CYR-DOC-0088 lowering validator | Missing mapping or preserve/recompute/invalidate disposition |
| VLU freshness/acceptance | Entire dependency closure | Compiler-owned VLU validator | Missing, stale, conflicting or unknown dependency |

A profile-level proof must identify its approved rule, exact scope and dependencies. It cannot be a Boolean flag asserted merely because the grammar excludes a construct.

## 7. Module context remains mandatory

The candidate VLU design uses one function per VLU plus a shared module validation context. This remains a recommendation, but the semantic dependency is clear:
- declaration collection and duplicate-name checks are module-scoped;
- forward references require whole-unit declaration knowledge;
- recursion restrictions require a resolved call graph;
- call-effect/termination proof may depend transitively on callee summaries;
- a function VLU cannot certify those facts using only local AST nodes.

If the owner chooses declaration-before-use and disallows forward calls, the module graph may be simpler, but every call still needs resolved target identity and an approved call/effect rule.

## 8. Required decision closure

| Area | Canonical dependencies | Required result |
|---|---|---|
| Source authority | AUTH-01; historical recovery Path A/B | One explicit authority path |
| Function/declaration/call profile | GA-01…GA-04, GA-06…GA-09, GA-14…GA-16 | Accepted grammar and semantic constraints |
| Type inventory and value semantics | GA-05; bounded Int64 source proposal | Approved source Type identity, parameter/result semantics and observable-address rule |
| CFG/effects/termination | GA-09/GA-13; CYR-DOC-0026 and Gate B CFG/effect contracts | Explicit normal/exceptional/diverging behavior |
| Place/ownership | CYR-DOC-0027; PLACE-001…019 | Required analysis facts or approved typed non-applicability proof |
| Representation and identity | TAST-002/003/004/011/012/017/018 | Typed AST/fact handle and identity-domain contracts |
| Pass/fact lifecycle | FRONT-001…025; SESSION-001…028 | Producer descriptors, dependency graph, freshness and invalidation |
| Lowering | LOWER-001…018 | VLU boundary, source-to-IR mapping and preservation obligations |
| Smart Passing/ABI | SP-031 and PPP-vs-ABI-only; ABI decisions | Separate argument plan, call-result and return ownership |

No item is closed by this audit.

## 9. Implementation guardrails

Until the above decisions close:
- do not implement a PlaceNonApplicability Boolean or shortcut;
- do not mark ownership/borrow/Drop NotApplicable from syntax exclusions alone;
- do not assume one return implies normal termination;
- do not assume direct calls are pure, finite or non-throwing;
- do not use LLVM carrier identity as source Type identity;
- do not use ABI classification or PPP to fill missing source semantic facts;
- do not treat successful structural IR verification as proof of source semantic validity;
- do not create normative source fixtures from unapproved syntax.

## 10. Status and non-claims

- This is a cross-contract audit, not an owner decision.
- No proof producer or semantic analysis implementation is claimed.
- GA-05 remains Open / blocking; AUTH-01 remains unselected.
- PlaceNonApplicability remains unproved.
- SP-031 and PPP-vs-ABI-only remain Open.
- Gate A and Gate B remain Open.
- No VLU validator or source-to-object pipeline is implemented.
- Compiler implementation progress remains 1/10 (10%).

## 11. Changelog

- **2026-12-22:** Audited minimum semantic facts for the bounded P1-01 source profile and proof obligations for excluding Place/ownership/Drop, borrow and effects. Confirmed that narrow syntax and one-return bodies do not discharge those facts. No owner decision or implementation status changed.
