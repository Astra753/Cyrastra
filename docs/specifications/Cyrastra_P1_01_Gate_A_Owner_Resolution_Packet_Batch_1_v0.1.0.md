# Cyrastra P1-01 — Gate A Owner Resolution Packet, Batch 1

**Document ID:** CYR-P1-01-GATE-A-OWNER-RESOLUTION-BATCH-1  
**Version:** 0.1.0  
**Date:** 2026-12-24  
**Status:** Owner review packet / Proposed — no decisions approved  
**Branch:** `develop`  
**Authority:** Canonical Gate A register and CYR-SPEC-P1-01 v0.1.0 remain authoritative. This packet proposes a coherent resolution set for explicit owner review; it is not a second decision register.

## 1. Objective and boundary

This packet converts the current Gate A evidence into a compact, internally consistent candidate for the first source-to-object compiler slice. It focuses on the blocking GA-05 type contract and the coupled GA-06/07/08/09/13 call/return profile.

It does not approve any option, change a canonical status, close Gate A, or authorize Lexer/Parser, typed frontend, IR lowering or source-to-object implementation. Recommendations are engineering defaults only.

### Evidence reviewed

- Canonical Gate A owner decision register, including the 2026-12-24 Path B disposition.
- Gate A Owner Decision Sheet.
- GA-05 Detailed Source Type Contract Decision Packet D01–D12.
- P1-01 GA-05 Closure Worksheet v0.1.0.
- P1-01 Grammar Candidate v0.1.0 and Grammar Consistency Audit.
- Integrated GA-06/07/08/09/13 closure audit.
- P1-01 Gate B Decision Readiness Reconciliation v0.1.0.
- Gate B Minimal Normative Contract Draft v0.1.0.

## 2. Status rules

- **Accepted direction** means the owner already accepted a high-level ICP-1 premise; exact clauses and compiler proof can still be open.
- **Proposed recommendation** means an engineering default for owner review only.
- **Open/blocking** means downstream implementation must not infer the missing rule.
- The canonical Gate A register is the only place to record owner dispositions. After approval, the normative wording belongs in a new CYR-SPEC-P1-01 version and the owning Gate B specifications.

## 3. GA-05 detailed type decisions

| Packet choice | Current state | Recommended owner disposition (not approval) | Required normative output / test |
|---|---|---|---|
| D01 — spelling and canonical source identity | Open | **A:** choose one canonical built-in spelling `Int64` and one profile-scoped source Type identity. | Exact case-sensitive token/name, identity scope/version, equality rule; accept canonical spelling and reject unknown spellings. |
| D02 — width, signedness, value domain | Open | **A:** signed fixed-width 64-bit mathematical domain `−2^63 … 2^63−1`. | Explicit source value domain; tests must not infer it from host width, LLVM or ABI. |
| D03 — representation visibility | Open | **A:** representation-independent mathematical value semantics; physical representation is private. | Define lowering value-preservation relation; do not imply two's-complement or bitwise operations absent a separate decision. |
| D04 — aliases | Open | **A:** empty alias set in P1-01; `Int`, `Long` and all unlisted names rejected in this profile. | Exact empty alias table and deterministic rejection; this does not decide full-language aliases. |
| D05 — legal positions / expression domain | Open | **A:** parameter and result annotations on ordinary functions; expressions limited to parameter references and approved direct-call results. | Closed positive allowlist and negative inventory; no literals, locals, operators, casts, aggregates, pointers or references. |
| D06 — parameter binding | Accepted direction; exact wording open | Confirm immutable logical by-value binding with no source-observable address/storage identity. | Reject assignment/rebinding, address-taking, address comparison and implicit borrowing; stable parameter declaration identity. |
| D07 — argument transfer | Accepted direction; call applicability open | Confirm logical by-value transfer only for resolved, eligible in-profile direct calls; no borrow, retention, escape or external/indirect call. | Call-edge validation, exact ordered argument/type mapping and no-borrow/no-escape proof tied to the compilation snapshot. |
| D08 — result transfer | Accepted direction; implementation boundary open | Confirm pure logical by-value result with no alias/borrow/retention. | Separate logical result identity and source semantics from physical ABI result extraction/placement. Do not make SP-031 responsible for ordinary ABI result lowering. |
| D09 — ownership / Drop | Accepted direction; proof open | Confirm no ownership-bearing payload, user Drop or source ownership cleanup for the exact closed type/operation inventory. | Compiler-owned, snapshot-bound, fail-closed proof. Must not claim absence of panic, divergence, exception, unwind or runtime cleanup. |
| D10 — compatibility / conversions | Open | **A:** exact canonical source Type identity only; no promotion, implicit conversion, cast or reinterpretation. | Explicit equality predicate and negative tests; equal LLVM carriers do not imply equal source types. |
| D11 — source/IR/LLVM/ABI identity | Architectural separation accepted; schema open | Confirm four distinct identity domains and explicit mappings. | Source Type ID → logical IR Type ID → LLVM carrier → target ABI class, with provenance and verifier checks at each boundary. |
| D12 — target / Smart Passing boundary | Architectural separation accepted; path open | Confirm GA-05 remains target-independent; ABI owns physical classification; PPP-vs-ABI-only and SP-031 remain separate decisions. | Source contract must not encode register/stack policy; test logical signature preservation and target-profile mismatch. |

### GA-05 closure condition

Do not mark GA-05 closed after owner choices alone. Closure additionally requires:
1. exact normative source clauses in CYR-SPEC-P1-01;
2. a complete allowlist and exclusion inventory;
3. compiler-owned proof for parameter/call/result/ownership claims;
4. source-to-logical-IR mapping and preservation obligations;
5. separate ABI classification and Smart Passing decisions;
6. positive and negative conformance fixtures.

## 4. Coupled call and return decisions

The following set is recommended as one package. Selecting only a subset can create contradictions.

| Canonical decision | Recommended candidate (not approval) | Why it is coupled | Required compiler evidence |
|---|---|---|---|
| GA-06 — direct calls | Same-unit direct calls only; statically resolved target; exact arity and canonical Type identity; each argument is a parameter reference; no nested call argument. | Restricts evaluation-order and sequencing requirements. | Resolved callee identity, ordered arguments, exact arity/type checks, rejection of nested calls and external/indirect targets. |
| GA-07 — declaration visibility | Collect all top-level function declarations before binding bodies; permit forward references within the one source file. | Must pair with a complete call-graph pass if recursion is prohibited. | Stable FunctionId assignment before body checking; unresolved/duplicate target diagnostics. |
| GA-08 — recursion | Prohibit every call-graph cycle, including self, mutual and longer cycles. | Required if the selected profile relies on finite acyclic call structure. | Complete graph construction and cycle detection after all direct-call edges are resolved; deterministic diagnostics. |
| GA-09 — return | Exactly one return per function; operand is a parameter reference or a direct-call result; exact declared result Type identity. | Depends on GA-05 result semantics and GA-06 call forms. | Every function has one typed return; call result type is checked independently; return provenance is retained. |
| GA-10 — unit/void/never | Exclude Unit/Void/Never; every admitted function has the selected concrete scalar result. | Keeps function signatures and return model bounded. | Reject absent/unit/never result annotations; verifier checks non-unit logical result. |
| GA-11 — locals | Exclude local declarations and local storage. | Avoids initialization, mutability, Place and definite-assignment semantics. | Reject local declaration forms; no local Place facts silently omitted. |
| GA-12 — expressions | Exclude literals, operators, casts, conversions and all expressions beyond parameter references/direct-call results. | Avoids integer literal typing, overflow, precedence and evaluation semantics. | Closed AST variant allowlist; reject unsupported expression nodes before lowering. |
| GA-13 — control flow/effects | One straight-line return body; no branches, loops, panic/throw/unwind/cancel/defer or explicit exceptional exits. Additionally, define admitted internal calls as normally returning under the profile, or represent divergence/exceptional exits explicitly downstream. | Acyclicity and one return statement alone do not prove normal return. | Call-effect/normal-return contract or explicit IR effects/CFG; do not infer normal return from no-Drop proof. |

### Critical qualification: normal return

The candidate must not claim “acyclic call graph implies termination” without an execution contract. A finite acyclic call graph plus a single return per function provides a structural argument only if every admitted call is itself guaranteed to return normally and the language/runtime profile excludes unrepresented divergence and exceptional exits. If that guarantee cannot be justified, Gate B must represent the corresponding effects and exits.

## 5. Empty parameter and argument lists

The current EBNF makes both lists optional. The candidate return grammar, however, has no integer literal, constant, global or other terminal value producer: a function must return a parameter reference or a direct-call result.

Recommended coherent restriction for this narrow slice:
- every function has at least one parameter;
- every direct call supplies at least one argument;
- argument count equals the callee's parameter count;
- functions may return one of their own parameters, so an acyclic call graph has an admitted terminal form.

This restriction is narrower than the language's eventual function model. It must be an explicit owner-approved P1-01 rule, not an accidental parser constraint. Alternative: add a terminal value producer, but that expands GA-05/GA-12 and requires literal/constant typing, value semantics and new IR fixtures. No alternative is selected here.

## 6. Name and symbol identity constraints

The current decision sheet calls for stable declaration identities but leaves some details open. Before a positive source fixture is normative, the owner decision and specification must also state:
- whether function names and parameter names occupy separate namespaces;
- whether a parameter may share a spelling with a function;
- whether duplicate parameter names are rejected within a function;
- whether duplicate top-level function names are rejected across the whole file;
- whether lookup is case-sensitive;
- how a reference is bound when a parameter and function name collide;
- that every resolved reference carries a stable, compilation-context-qualified identity.

Engineering recommendation: case-sensitive identifiers; one file-level function namespace; one per-function parameter namespace; duplicate declarations rejected within their namespace; parameter references resolve only in the current function's parameter namespace, while direct-call callee references resolve only in the file-level function namespace. This is a proposed disambiguation rule, not accepted.

## 7. Minimal conformance matrix

| Fixture family | Positive case | Negative cases |
|---|---|---|
| Source Type | Canonical admitted Type in parameter/result positions | Unknown spelling, alias, different width/signedness, same LLVM carrier but different source identity |
| Type equality | Exact canonical identity accepted | Implicit conversion, promotion, cast, reinterpretation |
| Parameter binding | Immutable parameter reference resolves to correct declaration | Rebinding, address-taking, borrow, foreign/stale ParameterId |
| Calls | Resolved direct call with exact ordered arity/type | Unknown callee, wrong arity, wrong type, indirect/external call, nested call argument |
| Declaration order | Forward call after whole-file collection | Duplicate function identity, unresolved function |
| Recursion | Acyclic graph accepted | Self-cycle, two-node cycle, longer cycle |
| Return | Parameter return; direct-call result return | Missing/multiple return, wrong result Type, unsupported operand |
| Effects | Admitted call with proven normal-return contract | Unknown effect summary, divergent/exceptional callee when not represented |
| Ownership | Exact closed-profile no-Drop proof | Missing, stale, partial or producer-forged proof |
| Empty lists | One-or-more parameters/arguments | Zero-parameter declaration; zero-argument call |

These are fixture families, not approved source spellings or ready-to-run source files. Concrete source fixtures wait for grammar approval.

## 8. Required edits after owner review

If the owner accepts any recommendation:
1. Record each disposition and rationale in the canonical Gate A register, with date and exact scope.
2. Update CYR-SPEC-P1-01 in a new version; do not mutate v0.1.0 silently.
3. Update the grammar candidate and grammar consistency audit to match the accepted decisions.
4. Update Gate B owner specifications for logical types, calls/effects/CFG, Place/ownership, ABI and Smart Passing.
5. Add positive/negative fixture definitions and verifier responsibilities.
6. Re-run the cross-contract audit and documentation CI.

No source implementation should begin until Gate A and the minimum Gate B contracts are closed.

## 9. Explicit non-decisions

This packet does not approve:
- the `Int64` spelling, width, value domain, representation or empty alias set;
- any D01–D12 recommendation;
- GA-06/07/08/09/10/11/12/13/14/15/16 options;
- a normal-return/effect guarantee;
- namespace collision behavior;
- PPP-vs-ABI-only or SP-031;
- concrete grammar, lexical coordinates, diagnostics or recovery;
- Gate A/B closure or implementation authorization.

## 10. Changelog

- **0.1.0 — 2026-12-24:** Initial owner-resolution batch consolidating the detailed GA-05 packet, call/return closure audits and grammar consistency findings. Recommendations remain Proposed; no owner decisions changed.
