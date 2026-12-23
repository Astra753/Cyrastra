# Cyrastra P1-01 — GA-05 Closure Worksheet

**Document ID:** CYR-P1-01-GA05-WORKSHEET  
**Version:** 0.1.0  
**Status:** Engineering decision worksheet — no new detailed GA-05 clause is approved here  
**Authority:** CYR-SPEC-P1-01 v0.1.0 (Path B selected 2026-12-24)  
**Canonical decision register:** `Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md`  
**Created:** 2026-12-24  
**Gate:** A Open; dependent Gate B contracts Open

## 1. Why this worksheet exists

The owner selected Path B. This closes the authority-path choice only: the project may create a new versioned P1-01 source authority. It does not approve the twelve detailed GA-05 choices in the 2026-12-23 decision packet.

This worksheet reconciles that packet with the new authority and separates:
- already accepted ICP-1 premises;
- detailed owner choices still requiring an explicit disposition;
- specification clauses required after a choice;
- compiler/Gate B evidence required before a closure claim.

The packet-local labels D01–D12 remain review identifiers, not canonical GA IDs.

## 2. Binding premises already accepted

The following are carried forward from the accepted ICP-1 Option A direction. They must be expressed precisely in the normative specification and verified; this worksheet does not broaden them.

1. The first compiler profile is intentionally bounded to a narrow source subset.
2. Parameter and result semantics are immutable logical by-value semantics.
3. Source code in this profile cannot observe parameter/result address or storage identity.
4. Borrowing/references, ownership-bearing payload, Drop and hidden ownership cleanup are excluded from the admitted profile, subject to exact normative wording and compiler-checkable proof.
5. The above does not imply purity, non-divergence, absence of exceptions/unwind, cancellation safety, or guaranteed normal return.
6. Source type identity, logical IR type identity, LLVM carrier and target ABI classification are separate identity/representation layers.
7. Windows x86-64 / Microsoft x64 ABI family is the accepted initial target direction; detailed project ABI profile remains Gate B work.
8. Smart Passing is a separate internal component/package architecture; this does not approve its API, PPP schema, applicability predicate or invocation path.

## 3. Detailed GA-05 decision matrix

Recommendations below are engineering recommendations only. Every row marked Owner choice remains Open until the owner records a disposition in the canonical GA register and a versioned normative clause is approved.

| Packet ID | Subject | Current authority state | Engineering recommendation | Remaining blocker |
|---|---|---|---|---|
| D01 | Source spelling and canonical Type identity | Open | Approve exact spelling `Int64` and one canonical built-in source Type identity | Owner spelling/identity choice; identity scope and version rule |
| D02 | Width, signedness and value domain | Open detail; signed-64 direction is accepted | Approve signed fixed-width 64-bit and domain `−2^63 … 2^63−1` | Owner confirms exact source domain; representation mapping |
| D03 | Value semantics vs bit representation | Open | Representation-independent mathematical value semantics for P1-01; no implied bitwise behavior | Owner choice; exact preservation relation |
| D04 | Alias policy | Open | No aliases in P1-01; reject `Int`, `Long` and unlisted spellings in this profile | Owner choice; full-language alias status stays outside P1-01 |
| D05 | Legal positions and expression domain | Open | Explicit function parameter/result annotations; parameter references and approved direct-call results only | Grammar, calls, result semantics and complete rejection inventory |
| D06 | Parameter binding mutability/storage identity | Accepted direction | Immutable logical binding; no observable address/storage identity | Normative wording and compiler enforcement; no new semantic choice unless revising ICP-1 |
| D07 | Argument transfer/borrowing/retention | Accepted direction; exact call applicability open | By-value logical transfer; no borrow/retention/escape; restrict to resolved calls inside the approved profile | GA-06/07/08 call closure; effect/ownership proof |
| D08 | Result transfer/aliasing | Accepted direction; implementation boundary open | Pure logical by-value result with no borrow/alias/retention | Explicit result semantics; SP-031 result/return coverage decision |
| D09 | Drop/ownership payload/cleanup | Accepted direction; exact proof open | No ownership-bearing payload, user Drop or source ownership cleanup in P1-01 | Type/operation proof; separate exceptional/unwind/effect contracts |
| D10 | Type compatibility/conversions | Open | Exact canonical source Type identity; no promotions/conversions/casts in P1-01 | Owner choice; equality predicate and verifier behavior |
| D11 | Source/IR/LLVM/ABI identity boundary | Architectural separation accepted as a project invariant; exact schema open | Preserve distinct identity domains and explicit mappings | Gate B Type/IR schema, provenance and verification |
| D12 | Target mapping/Smart Passing boundary | Separation accepted as project architecture; specific path open | GA-05 stays target-independent; ABI classifier owns physical mapping; PPP-vs-ABI-only remains separate | ABI profile and SP-008…SP-031 decisions |

## 4. Normative clauses required for GA-05

A future approved version of CYR-SPEC-P1-01 must state at least:

- exact source spelling and lexical treatment;
- canonical Type identity and equality predicate;
- exact width, signedness and mathematical domain;
- whether bit representation is opaque or source-visible;
- exact legal annotation positions;
- closed expression allowlist and exclusions;
- immutable parameter binding and no-address-observability rules;
- argument value-transfer, borrow/escape/retention rules;
- result value-transfer and aliasing rules;
- no-Drop/no-ownership-payload scope;
- no implicit conversions or alias canonicalization in P1-01;
- explicit separation of source, logical IR, LLVM and target ABI identities;
- source-level conformance and deterministic rejection requirements.

No clause may be inferred solely from `Int64`, “scalar”, LLVM `i64`, or Microsoft ABI behavior.

## 5. Compiler-checkable evidence required

Before the compiler claims GA-05's bounded type is outside Place/ownership/Drop handling, the implementation must validate:

1. Exact approved source Type identity and profile version.
2. Every admitted source construct belongs to the closed P1-01 allowlist.
3. Every parameter reference resolves to a stable declaration identity.
4. Every call edge resolves to an eligible direct callee with exact ordered arity/type correspondence.
5. No admitted operation creates a borrow, address, escape, retention or source-observable storage identity.
6. No admitted type or operation carries a Drop/ownership cleanup obligation.
7. Result provenance contains a logical value, not a reference/alias to caller storage.
8. Evidence is tied to the exact source/IR snapshot and invalidated when dependencies change.
9. Exceptional exits, divergence, panic/unwind and normal-return facts are handled by separate effect/CFG contracts rather than inferred from the no-Drop proof.
10. A compiler-owned verifier independently checks all claims; package-produced flags are not trusted as proof.

## 6. Gate B dependency map

| Dependency family | Must consume from GA-05 | Must remain independently specified |
|---|---|---|
| TYPE-001/002/003/005/006/007/022/028 | Source Type identity, signedness/width, equality, signature membership, provenance | IR Type entity schema, interning/canonicalization and verifier rules |
| IR-004/005/006/013 | Closed typed source forms and type provenance | Value/operand/definition identity, function/call/return invariants |
| PLACE-001…025 | Approved no-address/no-borrow/no-Drop premises | Proof schema, applicability, invalidation and verifier |
| ABI-001…016 | Logical signature shape and type identity | Versioned Windows x64 physical classifier, frame/register obligations |
| SP-008…021 | Semantic passing mode and authoritative applicability evidence | PPP schema/API, validator, unknown/fallback behavior and cache invalidation |
| SP-031 | Result is logical by-value | Whether Smart Passing covers call results/function returns or only arguments |
| CFG/effects | No ownership cleanup is not a normal-return guarantee | Divergence, exceptional exits, unwind, cleanup and call-effect semantics |

## 7. Required correction to stale pre-Path-B records

The 2026-12-23 detailed decision packet and earlier GA-05 audits contain statements that AUTH-01 Path A/Path B remains unselected. Those statements were accurate when written but are now historical. They must be amended with a dated reconciliation note:

- Path B was selected by the owner on 2026-12-24.
- CYR-SPEC-P1-01 v0.1.0 is the new authority track.
- No historical original was recovered or superseded.
- D01–D05 and D10 remain detailed owner choices; D06–D09 and D11–D12 have accepted direction/premises but still require precise normative wording and compiler proof.
- Gate A and Gate B remain Open.
- No Lexer/Parser or source-to-IR implementation is authorized by the Path B choice alone.

## 8. Changelog

- **0.1.0 — 2026-12-24:** Initial reconciliation worksheet after owner-selected Path B. No detailed GA-05 choice is promoted to Accepted by this document.
