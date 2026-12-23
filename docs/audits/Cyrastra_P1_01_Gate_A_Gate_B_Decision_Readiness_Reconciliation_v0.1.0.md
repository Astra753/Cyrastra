# Cyrastra P1-01 — Gate A / Gate B Decision Readiness Reconciliation

**Document ID:** CYR-P1-01-DECISION-READINESS-RECONCILIATION  
**Version:** 0.1.0  
**Date:** 2026-12-24  
**Branch:** `develop`  
**Status:** Audit / Proposed — no owner decisions or normative clauses are approved by this audit  
**Authority:** The canonical Gate A and Gate B decision registers remain authoritative. This document reconciles their current state with Path B and the P1-01 Gate B Minimal Normative Contract Draft.

## 1. Purpose and audit boundary

This audit checks decision status and cross-document consistency after the owner selected Path B on 2026-12-24 and the project created `CYR-SPEC-P1-01 v0.1.0`. It is not a replacement decision register, does not select options, and does not authorize implementation.

Reviewed source authorities:
- `Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md` (canonical GA-01…GA-16 register; includes §17 Path B disposition).
- `Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md` (canonical Gate B dependency register).
- `Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md`.
- `Cyrastra_P1_01_Owner_Decision_Packet_2026-12-22.md`.
- `Cyrastra_P1_01_GA05_Closure_Worksheet_v0.1.0.md`.
- `Cyrastra_GA05_Detailed_Source_Type_Contract_Decision_Packet_2026-12-23.md`.
- `Cyrastra_Initial_Compiler_Profile_A_Decision_2026-12-22.md`.
- `CYR-DOC-0089 v0.2`, `CYR-DOC-0094 v0.2`, `CYR-DOC-0095 v0.2`, and `CYR-DOC-0074 v0.2`.
- `Cyrastra_P1_01_Gate_B_Minimal_Normative_Contract_Draft_v0.1.0.md`.

All v0.2 domain specifications and the Gate B minimal contract remain Draft / Proposed. This audit does not promote them to normative authority.

## 2. Current authoritative status

| Area | Current disposition | What this does not mean |
|---|---|---|
| AUTH-01 authority path | **Path B selected 2026-12-24**; new bounded authority track exists as CYR-SPEC-P1-01 v0.1.0 | Historical originals are not recovered or verified. Their source-verification status remains Unverified. |
| ICP-1 | **Option A direction Accepted** | Detailed GA-05 source Type contract is not closed. |
| GA-05 D01–D12 | Mixed status as recorded in the GA-05 worksheet | The worksheet does not approve its engineering recommendations as normative clauses. |
| GA-01…GA-16 | Gate A remains Open; individual statuses remain in the canonical register | Path B does not approve the candidate subset or source grammar. |
| Gate B | Open | The minimal Gate B contract is a reviewable Draft, not an approved IR/ABI/verifier contract. |
| Lexer/Parser and source-to-IR | Not authorized | Path B is an authority-track decision, not an implementation gate closure. |
| Compiler implementation progress | 1/10 milestones, 10% | Documentation work does not count as a compiler implementation milestone. |

## 3. Reconciliation findings

### R-01 — AUTH-01 status text is stale in older material

The canonical Gate A register now records Path B selected in §17. Its earlier sections (§§1–16 and several later historical follow-ups) contain statements that Path A/Path B remains unselected. Those statements were accurate when written, but are superseded by §17 and its dated reconciliation.

The GA-05 worksheet §1/§7 and the detailed GA-05 packet's dated Path B note already explain the current status correctly. The remaining canonical Gate A text must be read with §17 taking precedence. Historical source documents remain Unverified; Path B creates a new authority and does not authenticate them.

**Required maintenance:** append explicit dated reconciliation notes to canonical dependency documents where their latest summary still says AUTH-01 is unselected or unresolved as an authority-path choice. Do not rewrite historical statements as if they were never true.

### R-02 — GA-05 is a layered decision, not one Boolean status

The accepted ICP-1 Option A direction establishes a narrow profile premise: immutable logical by-value parameter/result semantics, no observable source storage/address identity, and profile exclusions for borrowing/references, ownership-bearing payload, Drop and hidden ownership cleanup, subject to normative wording and compiler-checkable proof.

The GA-05 worksheet separates detailed decisions:
- D01–D05 and D10 remain owner choices (spelling/identity, exact value domain, representation visibility, alias policy, legal positions/expression domain, and compatibility/conversions).
- D06–D09 carry accepted direction/premises but still require precise normative clauses and proof; D07 call applicability and D08 result implementation remain coupled to Gate A/Gate B.
- D11–D12 preserve architectural separation but leave exact schema and PPP/ABI-only route open.

Therefore the correct status is **ICP-1 direction Accepted; detailed GA-05 Open / blocking**. Neither an Int64 candidate nor LLVM i64 can close source Type identity by implication.

### R-03 — Path B does not resolve GA-06/07/08/09/13

The canonical Gate A register still governs these choices:
- GA-06: direct-call argument domain and evaluation order remain open/proposed.
- GA-07: whole-file declaration collection/forward calls remains Open.
- GA-08: recursion exclusion remains Proposed; if selected with forward calls, all cycles require compiler-owned detection.
- GA-09: one straight-line return candidate remains Proposed; it does not prove a callee returns normally.
- GA-13: control-flow exclusion candidate remains Proposed; divergence, exceptional exits, panic/unwind and cleanup require explicit source/IR treatment.

Acyclic call graphs do not establish normal return. No effects, purity, non-divergence or exception guarantees may be inferred from immutable by-value transfer or no-Drop premises.

### R-04 — Empty parameter/argument lists remain a real subset consistency issue

The grammar candidate permits empty parameter and argument lists, while the proposed return forms require a parameter reference or a direct-call result and the proposed profile excludes literals/constants as terminal producers. Under those combined proposals, a zero-parameter function has no admitted terminal value producer; an acyclic call chain can bottom out at such a function.

This is not resolved by the Gate B contract draft. Gate A must either:
1. choose a consistent restriction on empty parameter lists and calls, or
2. admit and specify an approved terminal value producer and its GA-05/IR/ABI consequences.

No option is selected here. The grammar consistency audit remains the place to track the contradiction until the owner records the decision in the canonical Gate A register.

### R-05 — SP-031 must not be used as a proxy for physical ABI result lowering

The Gate B scope audit's correction (§21.2) narrows SP-031 to the question of optional Smart Passing optimization at non-call transfer boundaries (for example returns, aggregates, closure/task captures). It does not own all physical result handling for ordinary calls.

The contracts must keep separate:
- logical source return/result semantics — Gate A/source authority;
- logical IR call result and return terminator — IR/type/verifier contracts;
- physical parameter and result classification/extraction/placement — ABI contract;
- optional Smart Passing optimization on a non-call transfer boundary — SP-031, if selected.

The Gate B minimal contract's argument-only PPP recommendation is Proposed, not Accepted. ABI classification remains mandatory for physical call emission whichever Smart Passing route is later chosen.

### R-06 — Place/ownership non-applicability requires a compiler-checkable proof

The accepted ICP-1 premises are not themselves a proof that every admitted construct avoids Place identity, aliasing, Move/Copy observability, borrow/escape, initialization, Drop or cleanup obligations. The proof must be typed, complete, tied to the exact source/IR snapshot and fail closed. No-Drop is not equivalent to no panic/unwind, no runtime cleanup, or guaranteed normal return.

### R-07 — The Gate B contract draft is internally aligned at the layer-boundary level, but not closable

The draft correctly keeps source Type identity, logical IR Type, LLVM carrier and ABI class distinct; separates call identity/effects/normal return; makes ABI classification mandatory before physical call emission; and keeps PPP conditional. Its unresolved dependencies are still blocking: detailed GA-05; call/effect/termination semantics; Place/ownership proof; exact ABI profile/toolchain fingerprint; SP-031 scope decision; and ordered verifier responsibilities with conformance fixtures.

The draft is a useful review baseline, not a normative contract and not implementation authorization.

## 4. Decision-ready work order

No option below is selected by this audit. The order prevents downstream documents from guessing upstream semantics.

1. **AUTH-01/Path B publication:** maintain CYR-SPEC-P1-01 as the new authority track; record provenance and keep historical originals Unverified.
2. **GA-05 owner choices:** resolve D01–D05 and D10; turn accepted D06–D09/D11–D12 premises into exact normative clauses; prepare source and rejection fixtures.
3. **GA-06/07/08/09/13 coupling:** decide argument domain/evaluation order, declaration visibility, recursion, return and control-flow/effect boundaries as one coherent profile.
4. **Grammar consistency:** resolve empty parameter/argument lists versus available terminal return producers; close exact productions and lexical behavior.
5. **Gate B logical layer:** close IR identity/shape, logical type/signature, call/effect/terminator and verifier contracts using the approved Gate A subset.
6. **Place/ownership proof:** specify producer, evidence schema, invalidation and independent verifier; otherwise preserve applicable facts rather than omitting them.
7. **ABI and Smart Passing:** pin the Windows x64 profile/toolchain tuple and ABI classification; separately decide PPP-vs-ABI-only and SP-031 non-call transfer scope.
8. **Conformance and gate review:** approve positive/negative fixtures, verifier phase ownership, and evidence for Gate A and Gate B closure.
9. **Only after both gates:** authorize conforming Lexer/Parser, typed frontend and source-to-IR implementation.

## 5. Required owner decisions and evidence matrix

| Decision family | Canonical owner | Current blocker | Minimum closure evidence |
|---|---|---|---|
| AUTH-01 | Gate A register §17; CYR-SPEC-P1-01 | Path B chosen; publication/provenance discipline | New authority version, provenance statement, explicit non-recovery of historical originals |
| GA-05 D01–D05, D10 | Gate A register + GA-05 worksheet | Exact source Type choices | Approved clauses, exact identity/value/alias/position/compatibility table, positive and negative source fixtures |
| GA-05 D06–D09, D11–D12 | Gate A + GA-05 worksheet; Gate B downstream owners | Accepted premises need exact rules/proof | Transfer and result semantics, closed construct inventory, compiler-owned Place/ownership proof, independent ABI/PPP mapping |
| GA-06/07/08/09/13 | Canonical Gate A register | Call arguments/order, declaration order, cycles, return/effects/exits | Explicit owner dispositions, call-graph and effect/termination fixtures, source-level semantics |
| IR-001/002/004/005/006/009/012/013 | CYR-DOC-0089 v0.2 + Gate B register | Logical value/call/return/effect/provenance/verifier details | Approved bounded schema and malformed/valid IR fixtures |
| TYPE-001/003/005/006/007/022/028–030 | CYR-DOC-0094 v0.2 | GA-05 mapping and type identity/equality | Source-to-logical mapping table, equality and preservation tests, type verifier fixtures |
| CFG-001/002/004/007/011/017/021 | CYR-DOC-0091 v0.2 | Termination, divergence, exceptional/cleanup boundary | Explicit exit model or approved exclusions; CFG/terminator verifier tests |
| PLACE-001…025 | CYR-DOC-0083 v0.2 | Applicability and proof model | Complete snapshot-bound typed facts or explicit fail-closed non-applicability proof |
| ABI-001…008/010/014…016/024/030/031/034 | CYR-DOC-0095 v0.2 + target ADR | Exact target profile and classification | Versioned profile, toolchain fingerprint, caller/callee parameter/result fixtures, diagnostics |
| SP-008…021, SP-031 | CYR-DOC-0074 v0.2 | PPP-vs-ABI-only, validator/fallback/invalidation, non-call return scope | Owner decision, evidence/validator contract, independent argument and non-call transfer tests |

This matrix is a navigation aid. The canonical owner specifications retain their decision IDs and exact option text.

## 6. Non-decisions

This audit does not:
- approve the `Int64` spelling, aliases, representation, or exact mathematical domain;
- select GA-06/07/08/09/13 options;
- approve the grammar candidate or resolve empty-list consistency;
- select PPP for every call, an ABI-only path, or SP-031 scope;
- close Place/ownership applicability or normal-return/effect semantics;
- approve a concrete ABI profile, LLVM mapping, toolchain tuple, or verifier schema;
- close Gate A or Gate B;
- authorize Lexer/Parser, typed frontend, IR lowering, or source-to-object implementation.

## 7. Changelog

- **0.1.0 — 2026-12-24:** Initial reconciliation after Path B selection and creation of the Gate B minimal contract draft. No owner decision changed; Gate A and Gate B remain Open.
