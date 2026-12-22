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
