# P1-01 Frontend Stage Applicability Proposal

**Date:** 2026-12-22  
**Status:** Engineering proposal — Draft / Proposed; not normative  
**Branch:** `develop`  
**Scope:** Candidate P1-01 source-to-Windows-x86-64-COFF object slice only.

## 1. Purpose

Gate A proposes a narrow source subset: one source unit, ordinary non-generic explicitly typed functions, statically resolved direct calls, and a straight-line return of an existing parameter or direct-call result. The exact syntax and scalar type inventory remain unresolved.

This note maps that candidate subset against the frontend stage contract in master archive §36.2 and CYR-DOC-0084 v0.2, and against the lowering preconditions in CYR-DOC-0088 v0.2.

It answers a narrow engineering question: **which frontend responsibilities can be omitted, which remain required, and which may be vacuous only after the subset is approved?**

This is not permission to skip semantic authorities or to implement the stages under guessed contracts.

## 2. Governing constraints

1. Archive §36.2 is Draft / Proposed integration material, not a normative replacement for the individual source specifications.
2. CYR-DOC-0084 v0.2 is a representation and authority-boundary proposal. It says its stage map does not mandate a separate tree or pass for every stage.
3. CYR-DOC-0088 v0.2 requires lowering inputs to carry validated semantic facts; lowering may not invent missing answers.
4. A bounded subset can make some analyses trivial or prove some feature families unreachable. It does not automatically make the owning semantic responsibility disappear.
5. The first object-emission target is Windows x86-64 COFF. Existing LLVM IR fixtures verify backend mechanics only; they do not supply source semantics or Cyrastra ABI decisions.

## 3. Stage applicability matrix

| Stage / responsibility | P1-01 applicability | Minimum obligation if subset is approved | May be omitted? |
|---|---|---|---|
| Lexer | Required | Deterministic tokenization, source locations and lexical diagnostics for the approved grammar. | No. |
| Parser | Required | Parse only approved declarations, parameter/result annotations, direct calls and return forms; reject unsupported syntax deterministically. | No. |
| Name / scope resolution | Required | Resolve each parameter and callee reference to a stable declaration identity; reject unresolved/ambiguous names. | No. |
| Type inference / checking | Required | Even with explicit annotations and no inference, validate declarations, call argument count/types, and return compatibility; every consumed expression has a resolved type or explicit error. | No. Inference subfeatures may be absent, but type checking is not. |
| Trait / overload resolution | Conditional / feature-excluded | If overloads, traits, generics and implicit conversions are excluded, no candidate-selection engine is needed for the bounded subset. Calls still require exact statically resolved target references from name resolution. | The general solver may be omitted only after exclusions are approved and the grammar/type rules prove these constructs unreachable. Do not call name resolution “overload resolution.” |
| Control-flow analysis | Required, minimal | Establish function entry/exit, reachable return, absence of fallthrough for the allowed body form, and a minimal CFG or equivalent validated control-flow fact. | No, not if the frontend/lowering contract requires CFG and exit facts. Branch/loop/suspension analyses are out of scope, not the entire control-flow responsibility. |
| Ownership / borrow / initialization / Drop analysis | Conditional / likely vacuous for the approved scalar-only profile | Prove that all admitted types/operations are outside ownership-bearing semantics, or run the relevant checks. Preserve the fact that the slice contains no Places/borrows/Drop obligations if the approved type model supports that conclusion. | Only the advanced analyses may be absent if the exact type and construct inventory proves there are no ownership-bearing values, storage places, borrows, moves or Drop obligations. Cannot assume this before GA-05 and source type rules close. |
| Smart Passing | ABI-dependent; not yet settled | Keep semantic parameter passing separate from physical placement. If the admitted types are proven plain scalar by-value values, the physical plan may be trivial, but the ABI contract still owns argument/result classification. | Cannot be declared unnecessary merely because arguments are scalar. Resolve whether the P1-01 call/ABI path requires a Smart Passing plan and validator. |
| Frontend normalization | Required as a responsibility, not necessarily a separate pass | Produce the validated frontend representation needed by lowering while preserving type, symbol, control-flow and source-provenance facts. | A separate tree/pass may be unnecessary; normalization obligations remain. |
| Cyrastra IR lowering | Required but not implemented | Translate checked frontend facts to the approved IR schema without semantic invention. | No. |
| Cyrastra IR verification | Required before backend entry | Validate function signatures, values, call compatibility, terminators, symbol references and provenance obligations defined by the approved IR contract. | No. The concrete verifier is not implemented. |
| LLVM lowering / LLVM verification | Required for backend path, not implemented | Lower verified Cyrastra IR under explicit target/ABI configuration, then validate LLVM IR before object emission. | No. |
| Target backend / COFF emission | Backend evidence exists only for hand-authored LLVM IR | Emit Windows AMD64 COFF and retain current object-level checks. | No for P1-01 target artifact, but existing harness is not source-to-object compiler proof. |

## 4. Important distinctions

### 4.1 Explicit types do not remove type checking

Requiring explicit parameter and result annotations can remove inference from the initial subset. It does not remove the need to check:
- each annotation is a valid source type;
- each parameter reference has the declared type;
- each direct call resolves to a permitted function;
- argument count and argument types match;
- the returned value matches the declared result type.

The exact rules depend on the still-unverified source type and semantic authorities.

### 4.2 Excluding overloads does not remove name resolution

The candidate subset can exclude overload selection. Every function reference still needs deterministic binding to a declaration identity. The Resolved AST contract in 0084 requires downstream consumers to use that identity rather than repeat textual lookup.

### 4.3 One return does not remove control-flow correctness

A single straight-line return may make CFG analysis very small. It still needs a defined function entry, exit, reachability and no-fallthrough guarantee. The archive's stage contract names Control Flow Analysis separately, and 0088 requires relevant CFG facts before lowering.

### 4.4 Scalar-only does not automatically remove ownership analysis or Smart Passing

The exact scalar inventory is not approved. Even once selected, the source type contract must establish whether these values are copy-only and carry no Drop, borrowing, lifetime, or aliasing obligations. Physical argument/result classification remains an ABI concern. A scalar may make the plan simple; it does not make the ABI contract disappear.

### 4.5 Stage boundaries need not mean separate compiler passes

CYR-DOC-0084 explicitly says the stage map does not require every responsibility to be implemented as a separate tree or pass. The implementation may fuse passes or use a compact representation, provided authority, ordering, diagnostics, and fact provenance are preserved.

## 5. Proposed minimal pipeline shape

The following is a responsibility flow, not an approved data schema or exact pass schedule:

```text
Source
  -> Lexer
  -> Parser / AST
  -> Name + Scope Resolution
  -> Explicit-Type Validation / Type Checking
  -> Minimal Control-Flow Validation
  -> [Ownership / Drop validation if admitted types require it]
  -> [Validated Smart Passing plan if required by selected ABI path]
  -> Validated Frontend Representation
  -> Cyrastra IR Lowering
  -> Cyrastra IR Verifier
  -> LLVM Lowering + LLVM Verification
  -> Windows x86-64 COFF Object
```

The square-bracketed stages are conditional responsibilities, not silent omissions. Their applicability must be resolved from the approved source type/construct inventory and the ABI/Smart Passing contracts.

Trait/overload selection is not shown as a mandatory pass in this minimal path because the proposed subset excludes those features. This exclusion remains conditional on owner approval and source rules that make the features unreachable.

## 6. Decisions required to finalize this matrix

1. Close GA-03/GA-04/GA-05/GA-06/GA-09/GA-10/GA-11/GA-12/GA-13 in the canonical Gate A proposal.
2. Verify or replace the source grammar/type/return authorities; no source syntax is established here.
3. Define the exact source scalar type(s), value semantics and whether any ownership/Drop facts can be proven absent.
4. Resolve the P1-01 ABI and Smart Passing handoff for those types and direct calls.
5. Define the minimal CFG/return contract and its verifier obligations.
6. Approve a concrete frontend pass/fact pipeline under CYR-DOC-0085 and CYR-DOC-0087 authority before claiming implementation conformance.

## 7. Current implementation status

| Component | Status |
|---|---|
| Lexer / parser | No Cyrastra implementation |
| Name resolution | No Cyrastra implementation |
| Type checking | No Cyrastra implementation |
| Control-flow analysis | No Cyrastra implementation |
| Ownership analysis | No Cyrastra implementation |
| Smart Passing implementation / validator | Not established for this slice |
| Frontend normalization | No Cyrastra implementation |
| Cyrastra IR schema / verifier | Draft contracts; no implementation |
| IR → LLVM lowering | Proposal only; no implementation |
| Hand-authored LLVM IR → Windows AMD64 COFF harness | Implemented and CI-tested |
| Cyrastra source → COFF | Not implemented / not end-to-end verified |

## 8. Changelog

- **2026-12-22:** Initial stage-applicability proposal, based on archive §36.2, CYR-DOC-0084 v0.2 and CYR-DOC-0088 v0.2. Draft / Proposed only; no stage was declared skipped or implemented.
