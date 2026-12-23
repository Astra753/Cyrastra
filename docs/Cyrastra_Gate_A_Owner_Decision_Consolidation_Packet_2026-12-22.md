# Cyrastra Gate A — Owner Decision Consolidation Packet — 2026-12-22

**Status:** Review packet — Draft / Proposed; superseded in part by the accepted ICP-1 owner decision (§11)  
**Canonical register:** `Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md` (GA-01…GA-16)  
**Evidence authority:** `Cyrastra_Gate_A_Source_Grammar_Type_Evidence_Sheet_2026-12-22.md`  
**Readiness analysis:** `Cyrastra_Gate_A_Closure_Dependency_Evidence_Readiness_Review_2026-12-22.md`  
**Scope:** P1-01 compile-to-Windows-x86-64-COFF object only.

## 1. Purpose and authority

This packet consolidates the existing Gate A work into a decision sequence. It is not a replacement decision register and does not change any GA status. The canonical proposal remains the only register for GA-01…GA-16.

The packet separates:
- **Policy decision:** a project owner can choose a deliberate restriction for P1-01.
- **Contract dependency:** implementation still needs a precise grammar/semantic/type/diagnostic contract.
- **Evidence blocker:** available historical material is insufficient; recover the original authority or approve a new versioned contract.
- **Implementation gate:** no frontend stage should be treated as conforming until its input contract is closed and tested.

An owner may approve a scope restriction without claiming it was always part of Cyrastra's historical language. Any such choice must be recorded as a new, explicitly scoped P1-01 decision.

## 2. Decision disposition summary

| Disposition | Decisions | Meaning |
|---|---|---|
| Suitable for explicit project-policy approval | GA-01, GA-02, GA-03, GA-04, GA-08, GA-10, GA-11, GA-12, GA-13, GA-15 | These can be selected as bounded P1-01 restrictions. Approval does not supply missing grammar or semantic details. |
| Approve only together with a precise contract | GA-06, GA-07, GA-09, GA-14, GA-16 | The policy direction can be chosen, but implementation needs the linked syntax, lookup, return, identity or diagnostics rules. |
| Hold as hard blocker | GA-05 detailed contract | ICP-1 Option A direction is accepted, but exact source Type identity/value/alias/transfer contract and target ABI mapping remain open. Requires verified source authority or a new approved versioned contract plus Gate B closure. |

The dispositions are recommendations for review, not recorded approvals.

## 3. Consolidated decisions

| ID | Recommended owner disposition | Proposed P1-01 boundary | What approval does not settle |
|---|---|---|---|
| GA-01 | Approve as milestone boundary | P1-01 ends at Windows AMD64 COFF object; executable linking, process entry and runtime startup remain later milestones. | Compiler implementation or successful source-to-object pipeline. |
| GA-02 | Approve as project restriction | One source file per compilation unit; no imports, modules, packages or cross-file lookup. | Source snapshot identity, file encoding and build invocation details. |
| GA-03 | Approve as project restriction | Ordinary non-generic functions only; exclude methods, closures, async, variadics, traits and generic parameters. | Concrete function declaration grammar and tokenization. |
| GA-04 | Approve as project restriction | Explicit parameter and result annotations; no inference or implicit conversion in this slice. | Annotation grammar, exact types and type equality rules. |
| GA-05 | Hold detailed contract closure | ICP-1 selects the narrow Option A direction: one canonical signed 64-bit type with immutable logical by-value parameter/result semantics. | Exact source Type identity, spelling, value domain, alias policy, signed-value preservation, source-to-IR mapping and Windows x64 ABI classification remain open. |
| GA-06 | Approve policy direction with contract dependency | Direct calls only; statically resolved target; exact arity/type match; no overloads, indirect calls, function values or dynamic dispatch. | Call syntax, argument evaluation order, resolution, call effects and precise type compatibility. |
| GA-07 | Owner choice required | Choose whole-file declaration collection/forward calls or declaration-before-use. | Scope, duplicate handling, visibility and interaction with recursion. Current evidence does not establish either policy. |
| GA-08 | Approve as project restriction, conditional on GA-07 | Exclude direct and mutual recursion from first source conformance profile. | Cycle detection and diagnostic policy if forward calls remain allowed; recursion semantics if exclusion is rejected. |
| GA-09 | Approve semantic restriction only with body/return contract | One straight-line body with exactly one return; return operand limited to an admitted parameter reference or direct-call result. | Concrete body/return grammar, result compatibility, missing-return/fallthrough, non-returning calls and cleanup semantics. |
| GA-10 | Approve as project restriction | Exclude Unit/Void/Never result categories initially. | The positive scalar result type still depends on GA-05. |
| GA-11 | Approve as project restriction | Exclude local declarations and local storage. | Concrete rejection phase and diagnostic behavior. |
| GA-12 | Approve as project restriction | Exclude operators, casts and literal return operands; keep only the narrow admitted name/call forms. | Expression grammar and diagnostics for excluded forms. |
| GA-13 | Approve as project restriction with semantic guard | Exclude branches, loops, break/continue, defer, panic and exceptions. | Calls may still diverge or have exceptional behavior unless call-effect semantics explicitly rule that out. |
| GA-14 | Approve representation requirement with lookup contract | Every accepted parameter/function reference resolves to a stable declaration identity before typing/lowering. | Source lookup, duplicate/ambiguous name rules, ID lifecycle and parameter scope. |
| GA-15 | Approve as project restriction | Functions have compilation-unit-internal linkage; no exported/public ABI or external declarations in P1-01. | Exact object symbol naming and linker policy; the COFF external-symbol fixture is not source-level evidence. |
| GA-16 | Approve diagnostic obligations only after authority path chosen | Require deterministic diagnostics for syntax, resolution, arity, argument-type and return-type errors. | Full diagnostic code namespace, severity taxonomy, coordinates, recovery, ordering and rendering. CYR-DOC-0008 is not recovered. |

## 4. Coupled decisions — do not approve in isolation

### 4.1 Function and type surface: GA-03 / GA-04 / GA-05

GA-03 and GA-04 can be accepted as restrictions, but they cannot produce a working typed parser without:
- function header and parameter productions;
- result annotation production;
- a concrete source type inventory;
- canonical type identity and source-to-IR mapping;
- Windows x64 ABI classification for every admitted type.

**Blocker:** GA-05. Do not select `Int`, `Int64`, `Bool` or an LLVM type by convenience.

### 4.2 Calls and symbol path: GA-06 / GA-07 / GA-08 / GA-14 / GA-15

The decision must form one coherent path from source spelling to a resolved function identity and later object symbol.

The owner must explicitly choose:
- whether forward references are allowed;
- whether recursion is excluded;
- duplicate function and parameter behavior;
- parameter scope and function lookup;
- internal linkage boundary.

If forward calls are allowed and recursion excluded, the compiler must reject direct, mutual and longer call-graph cycles. Whole-file declaration collection alone does not enforce acyclicity.

### 4.3 Body and return: GA-09 / GA-10 / GA-13

A single-return, straight-line profile is only sound when the contract also defines:
- whether every admitted function returns normally;
- whether calls can diverge, panic or exit exceptionally;
- whether cleanup/Drop can be required;
- how missing return/fallthrough is rejected.

A one-block IR does not itself prove these source-level properties.

### 4.4 Diagnostics: GA-14 / GA-16

Stable symbol identity and source provenance must survive into diagnostics. CYR-DOC-0084 gives partial span/provenance/recovery constraints, but the full CYR-DOC-0008 authority is not available. The owner must choose either to recover the original authority or approve a new versioned diagnostic specification. The existing P1-01 diagnostics proposal is not normative.

## 5. Historical authority versus new bounded contract

For missing source authorities CYR-DOC-0002, 0003, 0025, 0026 and 0072, there are only two defensible paths:

**Path A — recover and verify originals**
- obtain the original versioned documents;
- preserve provenance and version;
- verify the exact clauses needed for P1-01;
- record conflicts with current proposals without silently resolving them.

**Path B — approve a new bounded P1-01 language contract**
- create a new versioned specification;
- explicitly identify every new syntax/semantic rule as an owner decision;
- scope it to P1-01 and state how it relates to the unverified historical records;
- approve exact grammar and source type rules before parser/type-checker implementation.

Do not combine the paths by presenting archive summaries or Draft / Proposed examples as recovered normative grammar.

## 6. Recommended owner review order

1. **Milestone and scope:** GA-01, GA-02.
2. **Function and annotation restrictions:** GA-03, GA-04.
3. **Lookup/call/linkage model:** GA-06, GA-07, GA-08, GA-14, GA-15.
4. **Body and result restrictions:** GA-09, GA-10, GA-13.
5. **Excluded constructs:** GA-11, GA-12.
6. **Type contract:** GA-05 — hold until source authority or a new type specification and ABI mapping are available.
7. **Diagnostics:** GA-16 — after choosing the CYR-DOC-0008 recovery/new-authority path.
8. Convert every approved choice into exact grammar/semantic clauses and positive/negative test cases. Then re-evaluate Gate A exit criteria.

## 6.1 Call graph/effects closure clarification — 2026-12-22

The [P1-01 Call Graph, Effects and Termination Closure Audit](Cyrastra_P1_01_Call_Graph_Effects_and_Termination_Closure_Audit_2026-12-22.md) adds the following explicit review requirements to §4.2 and §4.3:

- GA-06 must select whether direct-call arguments are parameter references only or may include nested call results; exact arity/type matching does not settle this.
- GA-07 and GA-08 must be reviewed together. If forward references are allowed and recursion excluded, every cycle in the resolved call graph must be rejected.
- GA-09 and GA-13 must define whether all admitted calls return normally and whether panic, exception, divergence, cleanup or Drop can occur. One return statement and one-block CFG are not proofs of these properties.
- GA-14 must provide stable resolved declaration identities for call-graph edges.
- GA-16 must define deterministic cycle/call diagnostic behavior after the diagnostic authority path is selected.

The audit's parameter-reference-only argument domain is a narrow recommendation, not an accepted decision. Acyclicity only supports a conditional termination argument when all other admitted operations and types have no hidden effects or ownership obligations. If this cannot be proven from the approved source contract, the required Gate B effect/CFG/Place analysis must not be omitted.

This clarification changes neither the canonical GA register nor any decision status. The canonical register remains the only place to record owner dispositions.

## 7. Minimum implementation release gate

Even if the owner approves all project-policy recommendations, **do not start conforming frontend implementation** until all of these are available:

- concrete grammar for the seven required productions;
- exact source scalar type identity and ABI mapping;
- explicit declaration, lookup, forward-reference and recursion behavior;
- exact call and return semantics, including effects/divergence/cleanup;
- stable symbol identity and source provenance contract;
- diagnostic code/severity/span/recovery/test contract;
- positive and negative syntax-grounded conformance fixtures;
- Gate B minimal IR and verifier obligations aligned with the approved frontend output.

Non-normative scaffolding may proceed separately, but must be labelled prototype-only and must not claim Cyrastra conformance.

## 8. Owner decision recording protocol

For each GA item, the canonical decision register should be updated with:
- final disposition: Approved / Approved with edits / Rejected / Deferred;
- owner and decision date;
- exact normative clause or linked versioned specification;
- evidence path (historical source or explicitly new decision);
- affected dependencies and tests.

No status should be changed solely because this packet recommends a disposition. Gate A remains Open until its documented exit criteria are satisfied.

## 9. Status

This packet consolidates existing decisions and readiness findings only. It does not create new language rules, approve any GA item, select a source type, close Gate A or authorize parser implementation. Gate A and Gate B remain Open.


## 10. GA-05 evidence update — 2026-12-22

The GA-05 investigation is recorded in `Cyrastra_GA05_Source_Scalar_Type_and_Windows_ABI_Investigation_2026-12-22.md`. Int64 is a plausible single-type candidate, not an approved source type. Microsoft Learn confirms the Windows x64 platform-side integer argument/result convention, but source identity, aliases, IR mapping and exact ABI lowering remain unresolved. Keep GA-05 in the Hold / hard-blocker group until the source-type authority is recovered or a new bounded contract is approved and its Gate B mapping is closed.


## 11. Current-state reconciliation — 2026-12-22

The packet's original recommendations and status statements describe the state before ICP-1 was accepted. Current owner disposition: ICP-1 Option A direction Accepted for the first compiler only. AUTH-01 Path A/Path B remains unselected. GA-05 is split: profile direction Accepted; detailed source Type identity/value/alias/transfer contract remains Open / blocking. Gate A and Gate B remain Open. This decision does not approve every GA recommendation in this packet and does not authorize conforming frontend implementation. Historical recommendations above remain useful as dependency analysis but are not current status statements where they conflict with this section.


## 12. Focused owner decision cards — GA-06 / GA-07 / GA-08 / GA-09 / GA-13

This section makes the five outstanding decisions reviewable as a single call/control-flow package. The alternatives are not preselected. Any final choice must be recorded in the canonical Gate A register and, where needed, a new versioned normative contract.

### 12.1 GA-06 — direct-call argument domain and evaluation

**Already proposed boundary:** direct, statically resolved calls; exact arity and exact type match; no overload selection, indirect calls, function values or dynamic dispatch. This boundary itself remains Proposed.

| Option | Rule shape | Consequences |
|---|---|---|
| A — no calls | Exclude call expressions from P1-01. | Simplest first compiler slice; removes call graph, call result, callee effects and call ABI obligations, but changes the intended function-call scope. |
| B — parameter-reference arguments | Admit direct calls whose arguments are references to parameters of the current function only. | Restricts evaluation to reading already-typed parameters; nested call sequencing is excluded. Still requires exact call grammar, target resolution, arity/type checking, call/result IR and effect/termination guarantees. |
| C — nested call results | Permit direct-call results as arguments to other direct calls. | Requires an explicit left-to-right or otherwise defined argument evaluation order, intermediate SSA values, nested call diagnostics, and transitive effect/termination handling. |

**Open subchoices:** concrete call syntax; zero-argument form; argument evaluation order; whether argument expressions can be anything beyond the options above; exact result compatibility. Do not infer these from examples in §27.

**Minimum conformance cases:** valid direct call; unknown target; target declared in another unit; wrong arity; wrong argument type; zero arguments; argument referring to a non-parameter; nested call as argument (accepted/rejected according to the selected option); deterministic diagnostic location when multiple arguments are invalid.

**Gate B impact:** resolved callee identity, ordered logical arguments, logical result type, call operation and verifier checks. If calls are admitted, ABI classification and SP-031 result/return transfer remain separate Gate B obligations.

### 12.2 GA-07 — declaration visibility and forward references

| Option | Rule shape | Consequences |
|---|---|---|
| A — declaration-before-use | A function may be called only after its declaration has appeared in the same source unit. | One-pass or staged source-order visibility can be defined; forward-call fixtures must be rejected. Duplicate and scope rules still need definition. |
| B — whole-unit collection | Collect eligible top-level declarations for the entire source unit before checking bodies; forward calls are permitted. | Requires a declaration collection pass, stable declaration identities before body checking, duplicate detection and unresolved-call diagnostics. Must be paired with an explicit recursion policy. |

**Open subchoices:** whether only top-level functions are visible; duplicate function handling; namespace/case normalization; parameter visibility; whether declarations in different compilation units are ever visible (the proposed P1-01 one-unit boundary suggests no, but that is not independently approved).

**Minimum conformance cases:** call to earlier declaration; call to later declaration; unknown function; duplicate function declaration; parameter name used as a callee; parameter reference in its own function; inaccessible parameter from another function; same spelling in distinct permitted scopes.

**Gate B impact:** stable function identity must be carried into typed frontend and IR. Gate B must not repeat textual name lookup. Cross-unit calls would additionally require module/linkage and symbol-resolution contracts.

### 12.3 GA-08 — recursion policy

| Option | Rule shape | Consequences |
|---|---|---|
| A — prohibit recursion | Reject every direct, mutual and longer cycle in the resolved call graph. | If GA-07 permits forward calls, requires complete graph construction and cycle validation after target resolution. Deterministic cycle diagnostics and cycle witness policy must be specified. |
| B — permit recursion | Admit recursive strongly connected components. | Requires explicit recursive call semantics, CFG/IR call representation, stack/runtime assumptions and termination/effect policy. No finite-termination claim may rely on acyclicity. |

**Minimum conformance cases:** direct self-cycle; two-function mutual cycle; longer cycle; acyclic forward-call chain; disconnected acyclic components; cycle with an unrelated valid function; duplicate/unresolved declarations must be diagnosed before or according to an explicitly chosen deterministic precedence rule.

**Gate B impact:** for Option A, the verifier/lowering boundary needs evidence that the validated call graph is acyclic and that call targets cannot escape the checked unit. For Option B, recursive calls remain ordinary call edges but termination cannot be inferred structurally; any additional runtime or effect guarantees need separate contracts.

### 12.4 GA-09 — function body and return contract

| Option | Rule shape | Consequences |
|---|---|---|
| A — one return | Exactly one straight-line return per function body; no other statements. Return operand follows the selected GA-06 expression domain. | Smallest grammar/CFG; still requires a precise result type, operand rule, fallthrough rejection and callee normal-return guarantee. |
| B — bounded statements | Admit an explicitly enumerated statement subset (to be listed in the normative contract). | Every statement needs grammar, typing, evaluation order, diagnostics and CFG semantics. No vague “simple statements” category. |
| C — control flow | Permit branch/loop/early-return constructs. | Requires CFG construction, reachability, merge, dominance, divergence and cleanup semantics; incompatible with treating the first slice as inherently one-block. |

**Open subchoices:** whether result annotations are mandatory; exact return operand category; whether Unit/Void/Never exist in ICP-1; whether a result-less return is valid; missing return and fallthrough behavior; whether a call result can be returned directly; exact result transfer contract.

**Minimum conformance cases:** correct return type; mismatched return type; missing return; duplicate return; unreachable return (if statements permit it); bare return; direct-call result return; callee with unresolved or invalid result; return at the end of the function; explicit rejection of any unlisted statement.

**Gate B impact:** logical function result type, return operand SSA value, terminator shape, normal-return invariant and source-to-IR mapping. Physical result extraction and ABI classification are not settled by GA-09; SP-031 remains open.

### 12.5 GA-13 — control-flow and effect boundary

| Option | Rule shape | Consequences |
|---|---|---|
| A — straight-line, effect-restricted | Exclude branches, loops, break/continue, defer, panic, throw/unwind, cancellation and other non-returning/cleanup constructs; require admitted calls to satisfy the same approved normal-return/effect boundary. | Can support a minimal CFG only after the source contract and typed proof establish that no hidden divergence, exceptional exit or cleanup obligation remains. |
| B — represent effects | Permit selected constructs/effects only when the source semantics and Gate B CFG/effect model explicitly represent them. | Requires effect facts, exceptional/non-returning edges, cleanup obligations and verifier coverage for every admitted construct. |
| C — defer calls/control flow | Exclude calls and all nontrivial control flow from P1-01. | Reduces the proof surface but changes the intended first source subset and must be reconciled with the roadmap/milestone objective. |

**Minimum conformance cases:** straight-line return; direct call to a function in the same unit; recursive and unresolved call rejection/handling per GA-07/08; explicit rejection of each excluded control-flow/effect construct; a proof/test that every admitted call has no unrepresented exceptional exit, divergence or cleanup obligation. A syntax-only test is not sufficient for the last item.

**Gate B impact:** CFG terminators and reachability; call-effect summaries; exceptional/non-returning behavior; cleanup/Drop obligations; verifier acceptance. The Gate B Place/ownership non-applicability proof must remain typed, profile- and snapshot-bound. ICP-1's accepted profile direction alone does not prove that these obligations are absent.

## 13. Cross-decision acceptance logic

The following implications are conditional, not automatic approvals:

1. If GA-07 Option B (forward calls) and GA-08 Option A (recursion prohibited) are selected, the compiler must resolve all call edges to stable declaration IDs and reject every cycle.
2. If GA-06 Option C (nested call results) is selected, the normative contract must define argument evaluation order and Gate B must preserve it.
3. If GA-09 Option A (one return) and GA-13 Option A (straight-line/effect-restricted) are selected, the project still needs a proof that every admitted callee returns normally and has no unrepresented exceptional/cleanup behavior. One syntactic return is not that proof.
4. Any admitted call must have a defined logical result type and source-to-IR result transfer. The physical ABI result and SP-031 boundary remain separately open.
5. The accepted ICP-1 Option A direction does not select any of the options above.

## 14. Recommended decision sequence (non-binding)

For an efficient review, decide in this order while recording each disposition in the canonical register:

1. GA-07 declaration visibility and unit boundary.
2. GA-08 recursion policy, jointly with GA-07.
3. GA-06 call admission and argument domain.
4. GA-09 body and return contract.
5. GA-13 effect/control-flow boundary, jointly with the selected call and return rules.

This sequence is a review aid, not a normative pass order. AUTH-01 must also be resolved independently: recovery of historical authority or explicit approval to create a new bounded authority. No option is accepted by this sequence.

## 15. Owner decision record template

For each item, record the following in the canonical Gate A register:

- **Disposition:** Approved / Approved with edits / Rejected / Deferred.
- **Selected option and exact clause:** quote the option label and identify the normative clause/version.
- **Scope:** ICP-1 only; state any later-profile preservation requirement.
- **Rationale:** source evidence, project policy or implementation constraint; distinguish these categories.
- **Dependencies:** affected GA IDs, Gate B IDs, ABI and Smart Passing obligations.
- **Conformance evidence:** positive and negative fixtures, diagnostic expectations and verifier/proof evidence.
- **Owner and date:** explicit project-owner decision metadata.

A short “Продолжай” or continuation request is not a selection among these options. Until the owner records a disposition, all listed alternatives remain unselected.

## 16. Status after this packet update — 2026-12-22

This packet now provides decision-ready alternatives and acceptance criteria, but remains a review aid. The canonical Gate A register remains authoritative.

- GA-06: Proposed; no option selected.
- GA-07: Open; no option selected.
- GA-08: Proposed; no option selected.
- GA-09: Proposed; no option selected.
- GA-13: Proposed; no option selected.
- ICP-1 Option A direction: Accepted; detailed GA-05 remains Open / blocking.
- AUTH-01 Path A/Path B: unselected.
- Gate A and Gate B: Open.
- No normative source rule, conformance fixture or implementation permission is created by this packet.


## 17. Gate B decision-ID crosswalk — 2026-12-22

This crosswalk was checked against the current Gate B Closure Decision Dependency Register. It is a dependency map, not a declaration that every listed item must be fully implemented for the one-block slice. The owning specification and Gate B register retain authority.

| Gate A item | Gate B decision IDs / obligations | Closure interpretation |
|---|---|---|
| GA-06 — calls | IR-005/006/013; ABI-006; TYPE-022; ABI-007/008 before physical call emission; SP-010/013/020 and ABI-025 if Smart Passing is selected; SP-031 for result/return transfer | Define call operation, resolved callee identity, ordered logical arguments, result association, conservative effects, logical signature compatibility and physical classification. SP-031 is not closed by an argument-only contract. |
| GA-07 — declaration order | IR-013; ABI-001/002; stable resolved declaration identity consumed by typed frontend and IR | Gate B must receive a resolved function identity. It must not repeat textual name lookup. Cross-unit visibility would expand module/linkage requirements and is not implied by this packet. |
| GA-08 — recursion | No dedicated recursion decision ID was identified in the checked Gate B register; downstream dependencies include IR-013, IR-006 and the applicable CFG termination/effect obligations | If recursion is prohibited, Gate A/frontend must validate call-graph acyclicity and carry trustworthy validation evidence. If recursion is admitted, no finite-termination guarantee may be inferred from graph acyclicity; recursive call/effect/runtime behavior needs an explicit contract. |
| GA-09 — return | IR-004/005/009; TYPE-022; ABI-001/002/006/007/008; SP-031 | Define logical return terminator, call result shape, result type compatibility, verifier handoff and physical result transfer. SP-031 remains Open. |
| GA-13 — effects/control flow | IR-004/006/009/014/016/017; CFG-003/004/007/011/017/021 as applicable; IR-007/008 and CYR-DOC-0083 for Place/ownership facts; PLACE-013/014 for Drop/cleanup where applicable | The one-block positive profile still needs explicit normal-return, divergence, exceptional-exit and cleanup policy. Excluding a source construct is not enough unless the approved type/operation inventory and compiler-owned evidence prove the corresponding facts inapplicable. |

### 17.1 Gate B boundaries that remain separate

- **Logical source/IR result versus physical ABI result:** GA-09 defines source-level return behavior; Gate B owns logical call/result representation and physical classification. SP-031 remains open.
- **Call graph versus CFG:** GA-07/08 determine declaration visibility and recursion policy. CFG/effect contracts determine function-local control flow and call effects. Acyclicity alone does not prove absence of panic, divergence, exceptional exits or cleanup.
- **SSA versus Place:** a resolved SSA value is not proof that Place/ownership facts are inapplicable. IR-007/008 and CYR-DOC-0083 remain conditional obligations.
- **Smart Passing versus ABI:** argument semantic passing and physical register/stack placement are distinct. The packet does not choose PPP, ABI-only or any Smart Passing mode.

The crosswalk does not close IR, CFG, TYPE, ABI, PLACE or SP decisions. Gate B remains Open.


## 18. Gate B readiness by owner option — 2026-12-22

The option-by-option review is recorded in [Gate B Readiness — GA-06 / GA-07 / GA-08 / GA-09 / GA-13 Options Audit](Cyrastra_Gate_B_Readiness_GA06_GA07_GA08_GA09_GA13_Options_Audit_2026-12-22.md).

| Gate A item | Gate B readiness finding |
|---|---|
| GA-06 | Partial and option-dependent. Drafts cover call shape, identity, effects, signatures and ABI boundaries, but not a closed source argument/evaluation/result contract. Nested call results add explicit evaluation-order and sequencing requirements. |
| GA-07 | Partial. IR-013 and ABI-001/002 consume stable resolved identities; they do not define source visibility, declaration collection or forward-reference policy. |
| GA-08 | No dedicated Gate B recursion decision ID found. Acyclicity proof is required if recursion is prohibited; recursive runtime/call semantics are required if it is admitted. |
| GA-09 | Partial. Return terminator, logical type and ABI result boundaries are represented in drafts, but exact source grammar, fallthrough/all-path behavior and callee normal-return guarantee remain open. |
| GA-13 | Partial and option-dependent. General effect, exceptional-exit and cleanup concepts exist, but no closed source effect set or compiler-owned proof establishes the straight-line restricted profile. |

**Decision boundary:** owner profile restrictions can choose which constructs are admitted, but still require normative wording, deterministic rejection and conformance tests. IR/TYPE/ABI/CFG/PLACE/SP schemas, verifier obligations, evidence lifecycle and target classification require technical specification and proof; they cannot be closed by owner preference alone.

No option is selected by this review. ICP-1 Option A remains Accepted as a profile direction only; detailed GA-05, Gate A and Gate B remain Open. No Gate B decision ID is closed and no implementation is authorized.


## 19. Minimal normative change-set review — 2026-12-22

The [Gate B Minimal Normative Change-Set Audit](Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md) maps current v0.2 draft coverage to the smallest P1-01 additions by owning specification. It distinguishes reusable invariants from profile-specific narrowing and genuinely missing contracts. Key findings:

- IR-006 already states unknown effects must remain conservative; refine its profile summary instead of duplicating the rule.
- IR-009 already provides a minimum structural rejection boundary; add explicit verifier phase ownership and fail-closed state transitions.
- TYPE-001/003/005/006/022 still require the exact ICP-1 type/signature contract; GA-05 remains upstream and blocking.
- ABI-003/004/005/007/008 require a versioned target profile and concrete parameter/result classification; do not infer Windows x64 rules from the host toolchain.
- CFG-017/021 remain hard boundaries; CFG-007/011 may be deferred only with a valid termination and Place/Drop non-applicability proof.
- PLACE-013/014/017/018/025 require either a compiler-owned exact-profile proof or preservation/validation of applicable facts.
- SP-010/013/014/020/031 remain conditional/open; PPP versus ABI-only and argument-only versus result/return scope are not selected.
- GA-08 recursion needs a separate interprocedural call-graph contract; CFG dominance is not a substitute.

This is a proposed change set, not normative approval. No owner option or Gate B ID is closed; AUTH-01 and detailed GA-05 remain open; implementation remains unauthorized.


### ABI target-profile completeness refinement — 2026-12-22

A cross-check of the minimum change-set audit against the full TYPE/ABI decision tables clarified that Windows x64 profile identity and Int64 parameter/result classification alone are insufficient for physical call emission. The exact admitted signature range also requires TYPE-016/017/018/019 (layout-environment identity and Int64 size/alignment facts) plus ABI-014/015/016 (caller/callee frame responsibilities, register assignment and preserved/clobbered sets, stack alignment and outgoing argument area). ABI-012/013 may be deferred only if the approved profile explicitly excludes hidden parameters and indirect results with rejection fixtures; ABI-031 is conditional on target-feature-dependent classification; ABI-034 is required for executable target conformance. See §15 of `Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md`. This is a coverage correction, not an ABI selection or closure. Gate B remains Open; no implementation authorized.


### Frontend identity and lowering-boundary completeness refinement — 2026-12-22

A further cross-check of the minimum Gate B change set against CYR-DOC-0084/0088 and the semantic producer closure package found that source declaration/type identity, provenance, source-to-logical-IR mapping, effect/evaluation preservation and VLU/lowering handoff must be explicit in the owning frontend/lowering contracts. The minimal set therefore includes CYR-DOC-0084 (TAST-004/005/009/010/011/012/014/015/017/018 as applicable) and CYR-DOC-0088 (LOWER-001/002/007/008/009/014/015/016), coordinated with CYR-DOC-0085/0086. This is a coverage correction, not closure or implementation authorization. See §17 of `Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md`.


### Source-to-IR mapping authority overlap — 2026-12-22

The CYR-DOC-0094 §17 authority map assigns source-to-IR type mapping to the type specification, while CYR-DOC-0088 LOWER-002 also owns the canonical source-to-IR mapping and ErrorType rejection contract. The minimum change-set audit §17.1 records a proposed split: 0094 owns logical IR Type semantics; 0088 owns the total source-boundary mapping and rejection/provenance handoff; GA-05/AUTH-01 owns source Type meaning. This is an unresolved cross-document authority overlap, not an accepted reassignment. The owners must reconcile the two normative documents and avoid duplicated mapping tables. No Gate B decision is closed.


### Correction: source-to-IR mapping authority — 2026-12-22

The preceding note misstated CYR-DOC-0094 §17. Its authority map assigns source-to-IR mapping to CYR-DOC-0088. The actual contradiction is that CYR-DOC-0088 §6.1 and §13.2 LOWER-CF-02 defer exact/concrete mapping to CYR-DOC-0094, while LOWER-002 requires the canonical mapping and ErrorType rejection. The corrected audit §17.1 proposes (for owner review only) one canonical mapping definition/table in CYR-DOC-0094, with CYR-DOC-0088 specifying total consumption, rejection, provenance and version validation; CYR-DOC-0084 owns frontend references/lifecycle, while GA-05/AUTH-01 own source meaning and admitted inventory. This is not approved authority reassignment. Both 0094 §17 and 0088 §§4/6.1/13.2/LOWER-002 require consistent reconciliation. No decision is closed.


### Clause-level mapping authority reconciliation proposal — 2026-12-22

The Gate B minimal change-set audit §17.2 now provides a bounded clause-level proposal for CYR-DOC-0094/0088/0084: 0094 defines the canonical source-semantic-Type to logical-IR-Type mapping; 0088 consumes and validates it; 0084 carries typed frontend references and ErrorType lifecycle without owning the mapping table. It includes proposed replacement text for the relevant authority-map, LOWER-CF-02, LOWER-002 and TAST-005/007/018 clauses, plus shared conformance obligations. This is owner-review material only; the normative specifications remain Draft / Proposed and were not edited. No TYPE/TAST/LOWER decision is closed.


### Type and logical-signature identity interaction audit — 2026-12-22

The Gate B minimal normative change-set audit §18 now cross-checks TYPE-001/003/005/006/007/022 against ABI-001/002. It separates SourceTypeId, logical IR Type ID, function declaration/Symbol ID, LogicalSignatureId, ABI-lowered signature identity and backend/LLVM function type. It identifies the unresolved TYPE-022 ↔ ABI-001/002 relationship: 0094 should own the function-type constructor; 0095 should own the logical callable signature record and its identity, subject to owner approval. P1-01 minimum closure cases and dependency order are recorded. All decisions remain Open; this audit does not infer detailed GA-05 semantics or authorize implementation.


### End-to-end direct-call identity chain audit — 2026-12-23

Gate B minimal change-set audit §19 traces CYR-DOC-0084 → 0088 → 0089 → 0094 → 0095 and backend/linkage boundary. It distinguishes Source Symbol ID, IR Function ID, IR Type ID, LogicalSignatureId, SSA Value ID, ABI-lowered signature identity and backend symbol/linkage identity. The direct-call verifier's minimum invariants and negative fixtures are recorded. Current drafts do not yet define the complete source Symbol → IR Function binding edge or the exact Function/LogicalSignatureId relationship. TAST/LOWER/TYPE/IR/ABI decisions remain Open; GA-05/AUTH-01 remain blocking. No normative spec or implementation was changed.


### Direct-call identity clause redline proposal — 2026-12-23

Gate B minimal change-set audit §20 proposes a bounded P1-01 direct-call identity model: each IR Function has one LogicalSignatureId; multiple functions may share a signature; a direct call references FunctionId and ordered SSA operands/result, obtaining its signature through the Function entity. CYR-DOC-0094 Function Type is proposed as a wrapper/reference to LogicalSignatureId, subject to owner approval. CYR-DOC-0088 owns the validated SourceSymbolId → IR FunctionId provenance/binding edge; 0089 owns Function/call structure and verifier; 0095 owns logical signature identity and ABI derivation. This is owner-review redline only; no normative spec changed and TAST/LOWER/TYPE/IR/ABI decisions remain Open.


### Correction to direct-call redline decision mapping — 2026-12-23

A primary-text reread of CYR-DOC-0088 §14 corrected the target IDs in audit §20.3: LOWER-001 is only lowering-unit granularity (function/module/region), not declaration-to-IR-Function binding. The binding/provenance proposal targets §§5, 6.2, 7.2, 9–11 and LOWER-014/015/016, with LOWER-009 where call/return handoff is affected. LOWER-002 remains source-to-IR Type mapping only. No new decision ID was invented and none was closed.


### Direct-call snapshot/pass authority cross-check — 2026-12-23

Audit §20.10 cross-checks CYR-DOC-0085/0086: 0086 owns canonical session/snapshot identity and artifact publication; 0085 owns frontend pass/fact lifecycle and invalidation coordination; name/scope resolution remains the Symbol fact producer; 0084 owns frontend Symbol-reference representation; 0088 consumes validated Symbol and snapshot context and creates the IR binding/provenance edge; 0089 owns IR Function/call structure. No parallel snapshot ID or per-function transaction API is introduced. SESSION/FRONT decisions remain Open.


### Direct-call audit scope clarification — 2026-12-23

The §19 heading and scope statement now explicitly include CYR-DOC-0088 between frontend representation (0084) and core IR (0089). The audit had already analyzed 0088's lowering/binding role; this correction aligns the heading and enumerated primary-text review scope with the actual chain 0084 → 0088 → 0089 → 0094 → 0095.


### Call effects, termination and SP-031 boundary review — 2026-12-23

Gate B audit §21 now maps IR-004/005/006/013/017, CFG-004/007/011/017/021, ABI-006/008/021/022/024 and SP-024/031 to their required P1-01 evidence. A one-block body with one return does not prove normal return; a candidate bounded proof requires a complete acyclic direct-call graph (if recursion is excluded), restricted local operations, current compiler-owned callee effect/exit summaries and fail-closed handling of unknown evidence.

A primary-text clarification also narrows SP-031: CYR-DOC-0074 §18 defines it as Smart Passing over non-call transfer boundaries (returns, aggregates, closure/task captures). Logical call-result creation remains IR-owned; physical call-result extraction and callee placement remain ABI-008/CYR-DOC-0095-owned; source return semantics remain Gate A-owned. No source rule or Gate B decision has been approved by this audit.


### Minimal compiler-owned proof contract decomposition — 2026-12-23

Gate B audit §22 now defines a bounded, non-normative decomposition: SnapshotCompatibility (0086), CallGraphCompleteness, conditional CallGraphAcyclicity, CallEffectSummary, NormalReturnProof and CleanupNonApplicabilityProof. ExceptionalExitClassification is a dimension of source call-effect/normal-return facts, not a separate semantic authority. Source CFG facts before lowering are distinct from CYR-DOC-0091's IR CFG. PlaceNonApplicability does not imply CleanupNonApplicability.

The decomposition preserves the owners: 0085 frontend fact lifecycle; 0086 snapshot/session identity; 0087 conformance; 0088 lowering handoff; 0092 post-IR analysis lifecycle. It creates no API, pass ID, universal EvidenceRecord schema or implementation permission. AUTH-01, GA-05 and GA-06/07/08/09/13 remain Open.


### ICP-1 Place/ownership and cleanup applicability review — 2026-12-23

Gate B Place/Ownership Non-Applicability Audit §14 now evaluates the actual bounded Int64 candidate. Aggregate projections, borrow/NLL, partial moves, user-defined Drop, async ownership, unsafe/raw-pointer and FFI machinery are potentially profile-excludable only after owner approval and compiler-enforced membership. Source binding identity, exact Type identity, parameter semantics, call/result transfer, call escape policy and closed direct-call resolution remain required or unresolved.

GA-05 still does not close parameter binding mutability, source storage/address observability, implicit borrowing, Copy/Move observability or external-call boundaries. The candidate no-Drop property is not accepted. A no-Drop proof cannot prove normal return or absence of panic/unwind/abort/cancellation/runtime cleanup.

The candidate CleanupNonApplicabilityProof should be scoped to source ownership/Drop cleanup only (suggested working name OwnershipCleanupNonApplicabilityProof). This is a specification recommendation, not an approved owner decision or API. No PLACE decision closes; Option A remains unselected.


## 18. GA-05 detailed source Type decision packet — 2026-12-23

The [GA-05 Detailed Source Type Contract Decision Packet](Cyrastra_GA05_Detailed_Source_Type_Contract_Decision_Packet_2026-12-23.md) now provides twelve review cards (D01–D12) for the detailed source Type contract. It explicitly treats ICP-1 Option A direction as already Accepted and does not reopen the A/B/C profile-direction choice.

The packet distinguishes accepted ICP-1 premises from unresolved details: exact source spelling/identity, signed width/domain, representation model, alias set, legal positions/expressions, parameter binding, argument and result transfer, ownership/Drop, exact compatibility, identity-layer mapping and ABI/Smart Passing boundary. It separates owner-decidable profile restrictions from normative clauses and compiler/Gate B proof obligations.

This is a review aid, not a second decision register. AUTH-01 Path A/Path B remains unselected; detailed GA-05 remains Open / blocking; no D01–D12 owner disposition is recorded; no implementation is authorized.
