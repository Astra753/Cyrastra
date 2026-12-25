# Cyrastra P1-01 — Call Graph, Effects and Termination Closure Audit

**Date:** 2026-12-22  
**Status:** Engineering audit / Draft follow-up — no owner decision or implementation status changed by this audit; later ICP-1 reconciliation is recorded in §7  
**Branch:** develop  
**Scope:** Gate A GA-06…GA-09 and GA-13, with Gate B CFG/call-effect/Place/Smart Passing dependencies.

## 1. Executive result

The current P1-01 proposals have a plausible route to a minimal, one-block, normal-returning call profile, but they do not yet establish a complete source-level proof that admitted calls are finite, non-throwing and free of cleanup/ownership obligations.

The missing facts are related but distinct:

1. **Call argument domain:** the proposals allow a direct call as a return operand, but do not consistently freeze whether each call argument may itself be a nested call result or must be a parameter reference.
2. **Call effects:** the one-block body shape does not prove that a callee returns normally or has no exceptional/cleanup behavior.
3. **Recursion:** if forward calls are allowed and recursion is excluded, the compiler needs a call-graph acyclicity check. Declaration collection alone is insufficient.
4. **Return boundary:** a call result is a logical result value; ABI result extraction and function return classification are distinct from the argument-only Smart Passing proposal while SP-031 remains open.

No Gate A or Gate B decision is closed by this audit. No source syntax, scalar type, ABI profile or Smart Passing path is selected.

## 2. Evidence and authority boundary

The following existing materials were cross-checked:

- Canonical Gate A register: Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md, especially GA-06…GA-09 and GA-13.
- Bounded source proposal: Cyrastra_P1_01_Bounded_Source_Language_Contract_Proposal_2026-12-22.md, especially §§3, 6, 8, 10 and 16–17.
- GA-05 candidate: Cyrastra_GA05_Bounded_Int64_Source_Type_Contract_Proposal_2026-12-22.md, especially §§2–3.
- Gate B CFG/Place/Smart Passing reconciliation: Cyrastra_Gate_B_CFG_Place_Smart_Passing_Reconciliation_2026-12-22.md.
- Cross-contract audit: Cyrastra_P1_01_Int64_Source_IR_ABI_Smart_Passing_Cross_Contract_Audit_2026-12-22.md.
- Gate B minimal IR and Smart Passing proposals.

These are Draft / Proposed or audit materials. Their content is evidence of current proposals, not accepted source rules.

## 3. Findings

### F-01 — Direct-call argument grammar and semantic domain are not closed

The bounded source proposal admits a return operand that is either a parameter reference or a direct call. It also requires exact call arity and type matching. However, the exact expression domain of each direct-call argument is not consistently stated as a closed rule.

The current candidate material leaves at least two possible readings:

- **Narrow:** every direct-call argument is a parameter reference from the caller's parameter scope.
- **Broader:** a direct-call argument may itself be a direct-call result, allowing nested calls.

The broader reading creates additional obligations for argument evaluation order, nested call effects, call-result typing and provenance. The narrow reading keeps each admitted function body to at most one call operation and makes argument evaluation a sequence of side-effect-free parameter reads, provided the source type/effect restrictions are also approved.

**Recommendation for owner review:** restrict each call argument to a parameter reference in P1-01. Do not treat this recommendation as accepted. If nested call results are admitted, explicitly define evaluation order and the full effect/termination chain before implementation.

### F-02 — One return statement does not prove normal return

A function body containing exactly one return statement can still fail to complete normally if its return operand calls a non-returning or exceptional callee. The one-block CFG proposal cannot erase such behavior.

The bounded source contract already recognizes that call effects, divergence and exceptional behavior must either be excluded by source contract or represented downstream. The Gate B reconciliation independently states that one-block form does not prove absence of divergence, non-returning calls, unwind, cleanup or Drop.

**Closure requirement:** choose an explicit P1-01 call-effect profile. Either:
- prove the admitted call graph and body forms are finite and normal-returning under the approved source restrictions; or
- represent the admitted non-returning/exceptional behavior in the logical IR, CFG and verifier.

A silent assumption that all direct calls return normally is not acceptable.

### F-03 — Forward calls plus recursion exclusion require graph validation

GA-07 proposes whole-file declaration collection and forward calls; GA-08 proposes excluding direct and mutual recursion. These decisions can coexist, but only if the compiler rejects every cycle in the resolved direct-call graph.

Required cases include:
- direct self-cycle;
- two-function mutual cycle;
- a cycle involving three or more functions;
- an acyclic forward-call chain, which must remain accepted if forward calls are selected.

The existing bounded source proposal §17 correctly notes this dependency. The implementation sequence must preserve it: collect declarations, resolve direct-call edges, validate acyclicity, then type-check/lower calls. A declaration-collection pass by itself does not establish recursion exclusion.

**Closure requirement:** owner approval of GA-07 and GA-08 together, plus a deterministic cycle-validation rule and negative conformance cases. If recursion is instead admitted, its semantic and IR requirements must be reopened rather than silently accepting cycles.

### F-04 — Acyclicity is a conditional termination proof, not a universal language theorem

For the proposed restricted profile, a structural normal-return argument is possible only if all of these conditions are approved and mechanically enforced:

1. one source unit, with all eligible functions internal to it;
2. no foreign, indirect, callback, async or dynamically dispatched calls;
3. every body contains exactly one return and no other statement;
4. every return operand is either a parameter reference or one direct call;
5. every call argument is a parameter reference (if the narrow recommendation is selected);
6. the resolved direct-call graph is acyclic;
7. no admitted operation can panic, throw, unwind, cancel, allocate an ownership-bearing value or trigger cleanup/Drop;
8. the admitted source type has approved plain-value semantics and no hidden ownership obligations.

Under those conditions, every function performs a finite number of parameter reads and at most one call; the acyclic call graph bounds the call chain. This is a candidate proof for the bounded profile only. It is not a claim about full Cyrastra termination and does not replace source type/ownership authority.

If any condition is not approved or cannot be proven from compiler-owned facts, the compiler must retain the corresponding effect/termination/ownership analysis or reject the profile.

### F-05 — Argument passing and result transfer have different owners

The minimal Smart Passing proposal is argument-only unless SP-031 is explicitly resolved to include call-result/return transfer. The ABI proposal separately classifies the scalar result. Therefore the following boundaries must remain distinct:

- source parameter binding and logical argument identity;
- Smart Passing proposal/validation for arguments, if selected;
- ABI physical argument classification;
- logical call-result creation and type validation;
- ABI return extraction;
- source function return and backend result placement.

Do not state that an argument-only PPP proves result/return transfer. Until SP-031 is resolved, the narrow option is to keep result handling owned by logical IR and ABI lowering, with no PPP claim for the result side.

### F-06 — Evaluation-order requirements depend on the chosen argument domain

If call arguments are restricted to parameter references, their reads have no source-visible evaluation side effects in the proposed profile, but the parser and logical IR must still preserve positional argument order for signature matching and ABI classification.

If nested calls or other expressions are admitted, evaluation order becomes observable and must be specified. The compiler must not reorder those expressions based only on the one-block CFG shape or the fact that the final call is direct.

## 4. Closure matrix

| Topic | Current state | Required closure |
|---|---|---|
| Call target | Direct, statically resolved target proposed | GA-06 approval and exact call grammar |
| Call arguments | Exact arity/type proposed; expression domain not frozen consistently | Choose parameter-reference-only or define nested-expression semantics |
| Forward calls | Whole-file collection proposed, Open | GA-07 owner decision |
| Recursion | Exclusion proposed, not accepted | GA-08 owner decision plus call-graph cycle rule |
| Call effects | One-block shape insufficient | Explicit normal-return/effect contract or IR representation |
| Return | Single straight-line return proposed | GA-09 grammar and result/fallthrough semantics |
| Exceptional exits/cleanup | Excluded only as a candidate restriction; not proven | GA-13 and source type/ownership proof |
| Argument PPP | Conditional; PPP-vs-ABI-only remains open | SP-013/SP-014/SP-020 decision and compiler validation contract |
| Result/return PPP | Open under SP-031 | Explicit result-boundary owner; do not infer from argument PPP |
| ABI classification | Required for physical calls | Approved target profile and compiler-owned classifier |

## 5. Proposed conformance obligations after owner approval

Do not write concrete source fixtures until the grammar is approved. Once it is, the minimum semantic fixture families should include:

1. parameter-return leaf function;
2. direct call with parameter-reference arguments;
3. later-declared callee if forward calls are allowed;
4. direct self-cycle;
5. two-function cycle;
6. longer call-graph cycle;
7. acyclic forward-call chain;
8. nested call as argument, accepted or rejected according to the selected argument domain;
9. non-function callee and unresolved callee;
10. arity and per-position type mismatch;
11. return mismatch;
12. a rejected non-returning/exceptional/cleanup-requiring operation if the profile excludes it;
13. deterministic cycle diagnostic selection and stable source provenance.

The verifier must check the resolved call identity, ordered arguments, logical signature, result type, source provenance and any required effect/termination evidence. Hand-authored LLVM IR → COFF fixtures do not satisfy these source/frontend conformance obligations.

## 6. Required updates to the canonical decision path

Record any owner decisions only in the canonical Gate A register:

- **GA-06:** exact call target, argument domain, arity/type behavior and evaluation-order dependency.
- **GA-07:** declaration collection and forward-call policy.
- **GA-08:** recursion inclusion/exclusion and the required cycle rule.
- **GA-09:** return grammar, result compatibility, fallthrough and call-result behavior.
- **GA-13:** exclusion or representation of panic, exceptions, cleanup, Drop and non-returning behavior.
- **GA-14:** resolved stable declaration identity consumed by the call graph and later IR.
- **GA-16:** deterministic diagnostics for unresolved calls, cycles and invalid call/return forms.

Gate B must retain its own authority for logical call/result operations, CFG termination/effects, ABI classification and Smart Passing validation. This audit is a cross-register dependency map, not a second decision register.

## 7. Status and non-claims

- Gate A remains Open.
- Gate B remains Open.
- GA-05 remains Open / blocking for the detailed source Type contract. The ICP-1 Option A direction (one canonical signed 64-bit source type, immutable logical by-value parameter/result semantics, and no observable source address identity in the initial profile) was accepted after this audit's original drafting. The accepted direction does not close exact Type identity, value domain, alias policy, representation, transfer contract or source-to-IR mapping.
- GA-06…GA-09 and GA-13 remain Proposed/Open as recorded in the canonical register.
- No call-effect, termination, recursion or ownership rule is accepted by this audit.
- No Lexer, Parser, call-graph analysis, CFG analysis, IR verifier, ABI classifier, Smart Passing API/validator or source-to-COFF compiler is implemented by this document.
- Compiler progress remains 1/10 (10%).

## 8. Changelog

- **2026-12-22:** Initial call-graph/effects/termination closure audit. Identified the unresolved call-argument domain, conditional structural termination proof, call-graph acyclicity obligation and argument/result passing boundary. No owner decision or implementation status changed.


## 9. Post-audit ICP-1 status reconciliation — 2026-12-22

This document predates the owner's acceptance of the ICP-1 Option A initial-profile direction. Its earlier statement that Int64 was only a candidate is historical and is superseded as to direction only. Current controlling state:

- ICP-1 Option A direction is Accepted for the first working compiler only.
- GA-05 remains Open / blocking for the detailed source Type identity, exact value domain, alias policy, representation, parameter/result transfer and source-to-IR mapping.
- GA-06, GA-07, GA-08, GA-09 and GA-13 remain Proposed/Open in the canonical Gate A register. GA-14 and GA-16 remain as separately recorded dependencies.
- AUTH-01 remains Open; Path A/Path B is unselected; Gate A and Gate B remain Open.
- No call/effect/termination/recursion/cleanup rule was accepted by the ICP-1 direction decision.
- No implementation authorization follows from the accepted direction.

This reconciliation changes no historical analysis in §§1–6; it updates only the current status interpretation.


## 10. Call-effect closure and SP-031 scope clarification — 2026-12-23

The call/effect/termination boundary is independent of Smart Passing. CYR-DOC-0089 §11 requires unknown effects to remain conservative; CYR-DOC-0095 §16 requires normal and exceptional continuation to be explicit in IR or a separately validated call-effect model; CYR-DOC-0091 §§6 and 11 distinguish normal return, divergence, unwind, abort, suspension and cleanup. A one-block body and one syntactic return do not prove any callee is normal-returning.

A bounded normal-return-only profile could be proven only after owner approval of its premises and compiler-owned evidence: complete direct-call graph; acyclicity when recursion is excluded; restricted local bodies/operations; current per-callee effect/exit summaries; and fail-closed rejection of unknown, stale or unsupported summaries. If any call may diverge, panic, throw, unwind, cancel or require cleanup, the profile must represent that behavior or reject the affected call.

**SP-031 scope correction:** CYR-DOC-0074 §18 defines SP-031 as the question whether Smart Passing optimizes non-call transfer boundaries (returns, aggregates, closure/task captures). It is not the owner of call-effect inference or the entire physical call-result path. Logical call-result creation belongs to IR; physical caller extraction/callee placement belongs to ABI-008/CYR-DOC-0095; source return semantics belong to Gate A. SP-031 remains a separate optional decision for non-call return/result transfer. No effect, termination or SP decision was selected.


## 11. Current decision reconciliation — 2026-12-25

The original findings and recommendations in §§1–6 remain historical audit evidence. The owner-authorized bounded ICP-1 disposition is now recorded in CYR-DEC-GA-CALL-RETURN-001 and CYR-SPEC-P1-01 v0.8.1:

- GA-06: direct same-unit calls; exact arity/type; ordered ParameterReference-only arguments; nested calls in argument positions excluded.
- GA-07: whole-unit declaration collection; forward calls within the same unit permitted.
- GA-08: recursion excluded; every cycle in the complete resolved graph rejected.
- GA-09: exactly one return as the only executable body operation; operand is a same-function parameter reference or one direct-call result; non-empty parameter list required.
- GA-13: empty source-effect set and compositional, snapshot-bound normal-return evidence; unknown/stale/incomplete/foreign/contradictory evidence fails closed.

The earlier empty-list contradiction is resolved semantically by the non-empty parameter requirement. Concrete grammar implementing it remains Open. The source-level guarantee excludes host/environment failures such as process termination, hardware faults and resource exhaustion. The decision does not waive independent D09 Place/Cleanup proofs or select Gate B effect-summary schemas, CFG/IR/VLU implementation, ABI or Smart Passing route.

Gate A and Gate B remain Open. No source frontend, call-graph validator, effect analysis or source-to-object implementation is claimed.
