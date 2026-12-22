# Gate A — Closure Dependency and Evidence Readiness Review

**Date:** 2026-12-22  
**Status:** Draft / Proposed — readiness analysis only; no owner decisions recorded  
**Branch:** develop  
**Authority:** The canonical Gate A decision register remains docs/Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md (GA-01…GA-16). The grammar/type evidence inventory remains docs/Cyrastra_Gate_A_Source_Grammar_Type_Evidence_Sheet_2026-12-22.md. The owner review checklist remains docs/Cyrastra_Gate_A_Source_Subset_Owner_Decision_Worksheet_2026-12-22.md.

## 1. Purpose

This review determines which Gate A decisions are:
- **owner-decidable now** as explicit new restrictions or milestone boundaries;
- **evidence-blocked** because they depend on missing source grammar or semantics;
- **type/ABI-blocked** because source type identity and physical representation are not established;
- **coupled** and should be reviewed together.

It does not approve any decision, reconstruct missing grammar, or create a competing decision register. Every GA item remains at the status recorded in the canonical proposal.

## 2. Readiness summary

| Readiness class | Decisions | Meaning |
|---|---|---|
| Owner-decidable as bounded project policy | GA-01, GA-02, GA-03, GA-04, GA-08, GA-10, GA-11, GA-12, GA-13, GA-15 | The owner can explicitly choose these restrictions for P1-01, provided they are recorded as new bounded decisions where source authority is absent. They are not already accepted language rules. |
| Source-evidence / new grammar decision required | GA-03, GA-04, GA-06, GA-07, GA-09, GA-13, GA-14, GA-16 | Concrete source syntax, lookup, calls, return completeness and diagnostics cannot be implemented from current evidence. Owner may authorize new bounded specs instead of recovering missing historical sources. |
| Type and ABI blocking | GA-05; dependencies from GA-04, GA-06, GA-09, GA-10, GA-14 | Exact source type identity, spelling, representation and ABI classification are not established. Do not select types from archive summaries or LLVM convenience. |
| Coupled decisions | GA-03/04/05; GA-06/07/08/14/15; GA-09/10/13; GA-14/16 | These should be reviewed as coherent groups to avoid individually approved decisions that conflict. |

The labels above describe the work needed, not acceptance status. Some decisions appear in more than one readiness class because a project restriction can be owner-approved while its source syntax or semantic implementation remains evidence-blocked.

## 3. Decision-by-decision readiness

| ID | Readiness | What can be decided now | What must be supplied before implementation |
|---|---|---|---|
| GA-01 | Owner-decidable | P1-01 stops at Windows AMD64 COFF object emission; executable startup/linking/runtime remain later milestones. | Explicit owner approval of milestone boundary. |
| GA-02 | Owner-decidable | Restrict P1-01 to one source file and no imports/packages/cross-file lookup. | Explicit approval; a source-unit identity rule for diagnostics/build invocation. |
| GA-03 | Owner-decidable + grammar-dependent | Restrict to ordinary, non-generic functions and exclude methods/closures/async/variadics/traits/generics. | Exact ordinary-function declaration production, or an owner-approved new bounded grammar. |
| GA-04 | Owner-decidable + type-dependent | Require explicit parameter and result annotations; exclude inference/coercions. | Parameter and result annotation productions and source type authority. |
| GA-05 detailed contract | Blocking | ICP-1 Option A direction is accepted, but the exact source Type contract is not closed. | Verified CYR-DOC-0025 source or a new owner-approved source type specification; canonical identity/aliases, source spelling, value semantics and Windows ABI mapping. |
| GA-06 | Coupled + grammar-dependent | Exclude overloads, indirect calls and dynamic dispatch; direct calls only is a viable bounded policy. | Call-expression/argument-list grammar, argument evaluation order, name binding and exact arity/type rules. |
| GA-07 | Owner decision + evidence gap | Choose declaration collection and forward-reference policy explicitly. | Historical authority or new rule for visibility, declaration order, scope and same-file forward calls. |
| GA-08 | Owner-decidable | Exclude direct and mutual recursion from first conformance profile, if desired. | Explicit restriction and a testable call-graph rule; if included, recursion semantics and termination are separate. |
| GA-09 | Grammar/semantics blocked | A straight-line single-return profile is viable as a restriction. | Function body and return grammar; result compatibility, return completeness, fallthrough and non-returning-call rules. |
| GA-10 | Owner-decidable + type-dependent | Exclude Unit/Void/Never result forms from the first profile. | Exact positive result type from GA-05 and explicit rejection behavior for excluded result categories. |
| GA-11 | Owner-decidable | Exclude local declarations and local storage. | Explicit restriction; ensure parser grammar rejects or frontend diagnoses local declarations deterministically. |
| GA-12 | Owner-decidable | Exclude operators, casts and literal return expressions; permit only approved name/call forms. | Expression and call grammar sufficient to recognize admitted forms and reject excluded ones. |
| GA-13 | Owner-decidable + semantics-dependent | Exclude branches, loops, exceptions, panic, defer and early returns. | Verified or newly approved statement/body grammar; define whether calls can diverge or trigger cleanup. |
| GA-14 | Representation-supported, lookup-blocked | Require resolved references to stable declaration identities before type checking/lowering. | Source scope/name lookup, duplicate declaration and ambiguity rules; Symbol ID lifecycle/identity owner decision. |
| GA-15 | Owner-decidable + linkage-dependent | Restrict all source functions to compilation-unit-internal linkage. | Explicit source visibility restriction and mapping to object-level symbol policy; do not infer from external COFF fixture. |
| GA-16 | Owner-decidable + diagnostics-dependent | Approve required diagnostic categories. | Source spans/coordinate units, parser recovery policy, deterministic ordering and test oracle rules. |

## 4. Coupled decision groups

### Group A — function and type surface (GA-03, GA-04, GA-05)

This group determines what a function declaration means and what types may appear in its signature. GA-03 and GA-04 can be approved as restrictions, but they do not produce a usable parser/type checker without grammar productions and a source-level type authority.

**Required closure evidence:**
- ordinary function declaration production;
- parameter declaration and type annotation production;
- result annotation placement;
- exact source type spelling and identity;
- approved source-to-IR Type mapping;
- Windows x64 ABI classification for each admitted type.

### Group B — calls, lookup and symbols (GA-06, GA-07, GA-08, GA-14, GA-15)

These decisions form one semantic path from a source identifier to a call target and eventually an object symbol.

**Required closure evidence:**
- direct-call and argument-list production;
- declaration collection and scope/visibility policy;
- duplicate and ambiguous name behavior;
- recursion inclusion/exclusion;
- stable declaration identity contract;
- source-level linkage restriction and later object-symbol mapping.

The existing CYR-DOC-0084 Symbol ID proposal is a downstream representation boundary. It does not define the source lookup algorithm or authorize forward references.

### Group C — return and body (GA-09, GA-10, GA-13)

A single-return, straight-line body is a suitable candidate only if its source grammar and control semantics are explicit.

**Required closure evidence:**
- function body and statement grammar;
- return statement/expression production;
- result type compatibility;
- explicit policy for missing return/fallthrough;
- explicit policy for calls that do not return;
- exclusion or representation of panic, exceptions, cleanup and Drop.

The one-block IR proposal cannot settle these source semantics.

### Group D — exclusions and diagnostics (GA-01, GA-02, GA-11, GA-12, GA-16)

These are mostly owner-controlled product restrictions. They still need implementable rejection behavior.

**Required closure evidence:**
- source-unit boundary;
- syntax/semantic rejection categories for excluded constructs;
- diagnostic source-span convention;
- deterministic diagnostic ordering/recovery policy;
- positive and negative source test plan.

## 5. Minimum source contract required before parser implementation

The seven grammar productions in the existing Evidence Sheet remain the minimum set:

1. ordinary function declaration header;
2. parameter list and parameter declarations;
3. result type annotation placement;
4. function body and statement grammar;
5. return statement/expression;
6. direct-call expression and argument list;
7. visibility and declaration ordering.

The repository does not currently have verified complete productions for these forms. There are two legitimate paths:

**Path A — recover historical authority.** Obtain the original source records for CYR-DOC-0002, 0003, 0025, 0026 and 0072 and verify the relevant clauses and versions.

**Path B — define a new bounded language contract.** If the historical originals cannot be recovered, author a new versioned Draft specification containing only the P1-01 grammar and semantics, mark every new rule as a deliberate owner decision, and explicitly supersede or scope it relative to the Unverified historical records.

Do not mix the paths by presenting archive summaries or proposed §27 fragments as verified original grammar.

## 6. Minimum source type contract required before typed frontend implementation

GA-05 remains the principal hard blocker. At minimum, the owner-approved source type contract must define:
- the exact admitted source type spelling(s);
- canonical identity and alias normalization;
- signedness and bit width where applicable;
- whether parameter passing and return are legal for the type without arithmetic;
- literal policy (or explicit exclusion of literals from the positive subset);
- source-to-IR type mapping;
- Windows x64 ABI classification and return convention;
- stable diagnostics for unsupported or mismatched types.

A fixed-width integer may be a candidate, but no type is selected here. Int, Int64, Bool and LLVM integer types must not be chosen by convenience.

## 7. Recommended closure sequence

1. Owner reviews and records GA-01…GA-04 as approved, edited or rejected project-scope decisions.
2. Owner resolves GA-07/08/15 policy choices for lookup, recursion and linkage.
3. Recover primary grammar/type authority or authorize the new bounded specification path.
4. Close GA-05 with source type identity and ABI evidence.
5. Close GA-06/09/10/11/12/13/14 as a consistent source subset, with syntax and semantic rules.
6. Close GA-16 diagnostics and source-span contract.
7. Produce syntax-grounded positive/negative fixtures and verify that each rejected construct is rejected at the intended phase.
8. Only after these steps mark Gate A closed and allow implementation of parser and typed frontend against the approved contract.

## 8. Explicit non-claims

- No GA decision is approved by this review.
- No missing source grammar is reconstructed.
- No source type is selected.
- No parser, type checker, name resolver or source conformance fixture is implemented.
- Gate A remains Open; Gate B remains Open.
- Existing LLVM IR → COFF fixtures remain hand-authored backend evidence only.

## 8.1 Call graph and effects closure update — 2026-12-22

The [P1-01 Call Graph, Effects and Termination Closure Audit](Cyrastra_P1_01_Call_Graph_Effects_and_Termination_Closure_Audit_2026-12-22.md) sharpens the closure evidence for the coupled groups:

| Decision | Newly explicit dependency | Readiness consequence |
|---|---|---|
| GA-06 | Call argument domain: parameter references only vs nested call results; argument evaluation order | Exact arity/type alone is insufficient; concrete grammar and semantic domain remain open |
| GA-07 + GA-08 | Forward-call policy plus recursion exclusion | If both are selected, resolved call-graph cycle detection is mandatory |
| GA-09 | A call result may fail to return normally | Single-return body does not prove normal completion; callee effects must be excluded or represented |
| GA-13 | Divergence, exceptional exits, cleanup and Drop | Must be source-proven absent for the bounded profile or retained in Gate B IR/CFG/ownership contracts |
| GA-14 | Resolved declaration identity consumed by graph analysis | Call edges must reference stable resolved identities, not repeat textual lookup |
| GA-16 | Cycle diagnostics and deterministic call diagnostics | Cycle grouping, primary edge, secondary labels and diagnostic precedence remain open |

The narrow candidate of parameter-reference-only call arguments is recommended for owner review, not accepted. Acyclicity is not by itself a universal termination theorem: it only supports a bounded normal-return argument when every other admitted operation/callee is also shown to be finite and free of exceptional or cleanup behavior. If that proof cannot be established, the relevant effect/termination/ownership analysis remains required.

This update does not change any GA status, select a source type, approve PPP, or authorize implementation. Gate A and Gate B remain Open.

## 9. Changelog

- **2026-12-22:** Initial decision-by-decision readiness and dependency analysis for GA-01…GA-16. Preserves the canonical Gate A register and evidence sheet as sources of truth.


## 10. ICP-1 status reconciliation — 2026-12-22

This readiness review predates the owner decision selecting ICP-1 Option A direction. Its statement that the profile/type direction is unselected is historical. Current status: ICP-1 Option A direction Accepted; AUTH-01 Path A/Path B unselected; detailed GA-05 remains Open / blocking; Gate A and Gate B remain Open. The accepted profile direction narrows the source-type decision but does not replace the required normative Type identity/value/alias/transfer contract, ABI mapping, grammar, diagnostics or Place/ownership proof.
