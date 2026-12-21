# Gate A — Owner Decision Review Checklist

**Date:** 2026-12-22  
**Status:** Review aid — Draft / Proposed; not normative  
**Branch:** `develop`  
**Canonical decision register:** `Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md`  
**Evidence inventory:** `Cyrastra_Gate_A_Source_Grammar_Type_Evidence_Sheet_2026-12-22.md`

## 1. Purpose and document authority

This file is a compact review checklist for the existing Gate A decision proposal. It is not a second decision register and introduces no new language rules.

Use the **Owner Decision Proposal** as the canonical register for GA-01…GA-16. Use the **Evidence Sheet** for the source-backed grammar/type findings. This checklist maps the required review topics to those canonical records and identifies the closure evidence needed before implementation.

All recommendations remain Draft / Proposed. No source grammar or type semantics are accepted by this checklist.

## 2. Review checklist

| Review topic | Canonical decision(s) | Evidence / dependency | Closure evidence |
|---|---|---|---|
| P1-01 ends at COFF object, not executable | GA-01 | P1-02/P1-03 boundary; existing Windows target ADR | Explicit owner approval of milestone boundary |
| One source file; no imports/modules/packages | GA-02 | Module system and frontend session contracts | Approved source-unit restriction |
| Ordinary non-generic functions only | GA-03 | Unverified grammar sources 0002/0072 | Approved function category and exclusions |
| Explicit parameter and result types | GA-04 | Unverified type/semantic sources 0003/0025 | Approved annotation policy; no inferred types in slice |
| Exact scalar type inventory | GA-05 | Evidence Sheet §4; 0025 unverified; 0094/0095 downstream drafts | Explicit source type identity, spelling, representation and ABI mapping |
| Direct calls, exact arity/type | GA-06 | Evidence Sheet §5; 0003/0025 unverified; 0084 resolved-symbol boundary | Approved call semantics and source grammar |
| Declaration order / forward calls | GA-07 | Evidence Sheet §5; no verified rule found | Explicit lookup and declaration visibility policy |
| Recursion | GA-08 | Call-graph and recursion semantics | Explicit inclusion or exclusion |
| One straight-line return | GA-09 | Evidence Sheet §§3 and 5; 0026 unverified | Exact return grammar and result compatibility |
| Unit/Void/Never excluded | GA-10 | Evidence Sheet §4 | Explicit subset restriction |
| Locals excluded | GA-11 | Initialization, mutability, scopes and definite assignment | Explicit subset restriction |
| Operators and literal expressions excluded | GA-12 | Numeric semantics and evaluation rules | Explicit subset restriction |
| Branches/loops/exceptions excluded | GA-13 | 0026 unverified; 0091 is IR-level only | Explicit subset restriction |
| Stable resolved symbol identity | GA-14 | CYR-DOC-0084 v0.2 (Draft / Proposed) | Agreed symbol handoff contract and source lookup policy |
| Internal-only symbols; no external linkage | GA-15 | Source linkage/mangling authority; COFF fixture is backend-only | Explicit subset restriction and future linkage owner |
| Deterministic error categories | GA-16 | Diagnostics authority and 0084 coordinate/recovery gaps | Approved diagnostic classes, spans and test oracle policy |

## 3. Seven grammar productions still requiring evidence

The Evidence Sheet identifies these missing or incomplete productions:

1. Ordinary function declaration header.
2. Parameter list and parameter declarations.
3. Result type annotation placement.
4. Function body and statement grammar.
5. Return statement/expression.
6. Direct-call expression and argument list.
7. Visibility and declaration ordering.

Do not create source fixtures by guessing the syntax. The archive's overview is summary evidence; proposed fragments in §27 are not a complete accepted EBNF.

## 4. Recommended review order

1. **GA-01…GA-04:** approve the milestone, source-unit and function/type-annotation boundaries.
2. **GA-05:** keep blocked until source type identity and ABI mapping are evidenced. Do not select `Int`, `Int64`, `Bool` or LLVM types by convenience.
3. **GA-06…GA-09:** approve direct-call, declaration-order, recursion and return restrictions together; these decisions interact.
4. **GA-10…GA-13:** approve exclusions for unit-like results, locals, operators/literals and control flow.
5. **GA-14…GA-16:** define symbol handoff, linkage boundary and diagnostics obligations.
6. Record each decision and its owner in the canonical proposal. Update the Evidence Sheet only when new source evidence is found.

## 5. Gate A exit criteria

Gate A remains **Open** until:

- each GA-01…GA-16 decision in the canonical proposal is explicitly approved, revised or rejected;
- the seven required grammar productions are supported by verified primary-source text or a new owner-approved bounded grammar proposal;
- the exact source scalar type set is approved with a documented ABI dependency;
- name lookup, declaration order, recursion, call and return behavior are unambiguous;
- positive and negative source fixtures can be authored without guessed syntax or semantics.

Until then, do not implement a parser against inferred syntax. Gate B may continue as a dependency review only; it must not freeze source syntax or a scalar type list.

## 6. Changelog

- **2026-12-22:** Reframed this file as a review checklist to avoid duplicating the canonical GA-01…GA-16 register. The decision proposal and evidence sheet remain the sources of truth. No owner decision was made or promoted.
