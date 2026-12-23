# Cyrastra P1-01 Bounded Source Language Specification

**Document ID:** CYR-SPEC-P1-01  
**Version:** 0.1.0  
**Status:** Owner-authorized new-authority track; semantic clauses are not yet individually approved  
**Authority path:** Path B — new versioned normative authority  
**Created:** 2026-12-24  
**Branch:** `develop`  
**Supersedes:** Nothing. This document does not reconstruct or replace the historical text of CYR-DOC-0001/0002/0003/0025/0026/0072.  
**Implementation gate:** Gate A Open; Gate B Open

## 1. Purpose and authority

The project owner has selected Path B: Cyrastra will establish a new, versioned bounded source-language authority for the first compiler slice, P1-01.

This document is the controlled home for that new authority. It is derived from the accessible consolidated archive, current repository proposals and audits, and explicit owner decisions. It must not be described as a recovered historical specification.

The Path B selection authorizes creation and development of this specification. It does **not** automatically approve every recommendation, syntax fragment, semantic assumption, or ABI proposal copied or summarized from earlier materials.

### 1.1 Normative status vocabulary

Every clause and decision in this document uses one of these states:

- **Accepted** — explicitly approved by the project owner or already covered by an explicit accepted project decision. It may be relied upon within its stated scope.
- **Proposed** — a concrete candidate awaiting owner approval. It is not a language rule and must not be implemented as one.
- **Open** — an unresolved choice or missing contract.
- **Excluded** — explicitly outside the P1-01 profile. Exclusion does not define the feature's full-language semantics.
- **Conditional** — applies only if a stated prerequisite is accepted.
- **Informative** — explanatory material that creates no normative requirement.

No status may be promoted by implementation convenience, repeated mention, a passing infrastructure test, or an assistant-generated recommendation.

### 1.2 Authority precedence

For P1-01, this versioned specification is the intended future source-language authority once the relevant clauses are individually approved and Gate A is closed. Until then, the existing owner-decision register and explicit Accepted records remain the status source for each decision.

The following evidence is informative unless a clause explicitly adopts it:
- the consolidated master archive;
- draft grammar fragments and examples;
- CYR-DOC-0084…0096 frontend/IR/ABI proposals;
- Gate A and Gate B audits;
- CI fixtures that do not compile Cyrastra source.

### 1.3 Historical records

CYR-DOC-0001, 0002, 0003, 0025, 0026 and 0072 remain **Unverified**. They are not marked Lost, Deleted, Replaced or Superseded. Their absence from currently accessible sources is not proof of permanent loss.

## 2. P1-01 objective and boundary

**Proposed objective:** compile a deliberately small subset of ordinary Cyrastra functions into Windows x86-64 COFF object files. P1-01 is a source-to-object milestone, not a complete executable compiler.

The following boundary is the recommended profile and remains Proposed until the corresponding GA decisions are approved:

| ID | Candidate boundary | Status |
|---|---|---|
| P1-SCOPE-01 | One source file per compilation unit | Proposed (GA-02) |
| P1-SCOPE-02 | Ordinary, non-generic functions only | Proposed (GA-03) |
| P1-SCOPE-03 | Explicit parameter and result type annotations | Proposed (GA-04) |
| P1-SCOPE-04 | Direct calls to statically resolved functions only | Proposed (GA-06) |
| P1-SCOPE-05 | Exact argument arity and canonical source-type identity | Proposed (GA-06/GA-05) |
| P1-SCOPE-06 | Straight-line function bodies with a single return | Proposed (GA-09/GA-13) |
| P1-SCOPE-07 | No local declarations, operators, literals as returned values, branching, loops, exceptions or implicit conversions | Proposed (GA-09…GA-13) |
| P1-SCOPE-08 | No process entry point, runtime startup, executable linking or runtime-dependent facilities | Proposed (GA-01) |
| P1-SCOPE-09 | No imports, modules, packages, cross-file resolution, FFI, closures, methods, async, traits, generics or dynamic dispatch | Proposed (GA-02/GA-03 and related exclusions) |

These are profile restrictions, not claims that the excluded features do not exist in the full Cyrastra design.

## 3. Source grammar authority

### 3.1 Grammar status

**Open:** the exact concrete grammar for the P1-01 subset.

The available archive contains partial productions and implementation guidance, but does not contain a complete accepted grammar for ordinary function declarations, parameter lists, type annotations, blocks, direct calls and returns.

No conforming lexer/parser may be implemented from guessed punctuation or examples.

### 3.2 Required grammar productions

The next grammar revision must specify complete productions and token rules for:

1. ordinary function declaration;
2. parameter list and parameter declaration;
3. source type annotation;
4. function body and block delimiters;
5. direct-call expression and argument list;
6. return statement and return operand;
7. identifiers, reserved keywords, whitespace, comments and token boundaries required by the above.

It must also specify statement termination, block-tail behavior, precedence/associativity for every admitted expression, and deterministic rejection of excluded forms.

### 3.3 Draft syntax

The archive example `function identity<T>(value: T) returns T { return value }` is illustrative only. It is generic and is not an approved P1-01 production. The keywords `function` and `returns` are archive-supported summary evidence, not by themselves a complete declaration grammar.

**Rule:** no example in this document is valid source syntax unless a future approved grammar clause labels it as a conformance fixture.

## 4. Initial source type profile

### 4.1 Profile direction

**Accepted direction:** ICP-1 Option A — the first compiler profile is intentionally restricted to one canonical signed 64-bit source type, with immutable logical by-value parameter/result semantics and explicit exclusions.

This acceptance does not close detailed GA-05.

### 4.2 Detailed type contract

**Open / blocking (GA-05):** the exact source type identity, spelling, value domain, representation guarantees, alias policy, legal positions, transfer semantics and compiler-checkable proof that ownership/Place/Drop machinery is not applicable.

A candidate contract proposes a source type spelled `Int64`, mathematical value domain `−2^63 … 2^63 − 1`, no aliases in P1-01, exact type identity, and use only in explicit function parameter/result positions. These details remain Proposed until adopted by a numbered clause.

### 4.3 Representation separation

The following identities must remain distinct:

- source spelling and source Type identity;
- AST node identity;
- declaration/Symbol identity;
- Cyrastra logical IR Type identity;
- LLVM carrier type;
- target-specific ABI classification.

LLVM `i64` is a backend representation candidate, not the definition of a Cyrastra source type. The accepted Windows x86-64 / Microsoft x64 ABI family does not itself approve the project's detailed function ABI profile.

## 5. Function, name and call semantics

The following topics remain Proposed or Open under the canonical GA register:

- declaration collection and forward references (GA-07);
- recursion and call-graph cycle policy (GA-08);
- exact return shape and normal-return guarantees (GA-09/GA-13);
- exclusion of unit/void/never results (GA-10);
- exclusion of local declarations (GA-11);
- argument expression domain and evaluation order (GA-06);
- stable declaration identity and name resolution (GA-14);
- internal-only visibility/linkage (GA-15);
- deterministic diagnostics and error precedence (GA-16).

A single syntactic return does not prove that a called function returns normally. Any admitted call graph must have explicit treatment of divergence, exceptional exits, cleanup and Drop obligations. These may be excluded only by an approved source/type contract and corresponding verifier checks; they must not be assumed absent.

## 6. Diagnostics and rejection behavior

**Proposed:** P1-01 should reject every source construct outside its approved subset and should provide deterministic diagnostics for malformed syntax, unresolved or ambiguous names, duplicate declarations/parameters, arity mismatch, type mismatch, invalid return, unsupported type and prohibited call-graph cycles.

The exact diagnostic code taxonomy, severity, wording, coordinate units, recovery synchronization and precedence remain Open pending the diagnostic authority and GA-16 closure.

The compiler must not silently reinterpret unsupported syntax as another construct.

## 7. Gate A closure criteria

Gate A may close only when all of the following are satisfied:

1. the P1-01 grammar productions and lexer token rules are complete and individually approved;
2. GA-01…GA-16 decisions are recorded as Accepted, Rejected or explicitly Deferred with a bounded consequence;
3. GA-05 has a complete source-level type contract;
4. name resolution, declaration ordering, visibility, recursion and call semantics are explicit;
5. return, termination, effects and cleanup behavior are explicit for every admitted call;
6. diagnostics and unsupported-form rejection are deterministic enough for conformance fixtures;
7. positive and negative source fixtures can be authored without guessing;
8. the specification version and decision provenance are recorded in the document registry.

Gate A closure does not automatically close Gate B.

## 8. Gate B dependency

Before source-to-IR implementation is called conforming, Gate B must close the minimal contracts for:
- logical IR identity and well-formedness;
- source-to-IR type/signature mapping;
- call target and ordered argument representation;
- effects, termination and control-flow representation;
- verifier invariants and rejection behavior;
- target profile and physical call boundary for emitted COFF objects;
- Smart Passing integration or an explicit approved bounded disposition.

The dependency register remains the canonical checklist. No IR or ABI proposal is promoted merely by reference from this document.

## 9. Implementation prohibition and allowed parallel work

Until Gate A closes, do not implement a conforming Cyrastra lexer/parser, type checker or source-to-IR lowering based on assumed syntax or semantics. Until Gate B closes, do not claim a conforming source-to-object path.

Independent Stage 0 infrastructure, CI, toolchain reproducibility, LLVM/COFF mechanics and test-harness work may continue when kept separate from unapproved language contracts.

## 10. Decision log

| Date | Decision | Status | Effect |
|---|---|---|---|
| 2026-12-24 | Project owner selected Path B: establish a new versioned bounded P1-01 authority instead of treating inaccessible historical originals as recovered | Accepted | Authorizes this new specification track; does not approve GA-01…GA-16 or detailed GA-05 |
| 2026-12-24 | ICP-1 Option A profile direction | Accepted (prior owner decision) | One canonical signed 64-bit source type direction; detailed type contract remains Open |

## 11. Change control

- Patch version: editorial clarification only; no normative meaning changes.
- Minor version: adds or changes bounded-profile clauses without claiming historical recovery; requires explicit owner approval for every normative semantic change.
- Major version: incompatible P1-01 contract change or replacement of the bounded profile; requires explicit owner approval and migration notes.

Every normative change must update the decision log, document registry, roadmap and project history. The compiler progress metric changes only when a defined compiler milestone is actually completed and evidenced.

## 12. Initial conformance fixture plan

Before source syntax is approved, tests must remain abstract and syntax-neutral. After grammar approval, add positive and negative fixtures for:

- function declaration and parameter/result annotations;
- parameter reference returned directly;
- direct call and returned call result;
- exact arity/type match and mismatch;
- unresolved/duplicate declarations;
- unsupported generic/method/async/closure/trait constructs;
- invalid return shape;
- prohibited local/operator/literal/control-flow constructs;
- call-graph cycles if recursion is excluded;
- deterministic diagnostics and source spans.

No concrete Cyrastra fixture is authorized by version 0.1.0 alone.

## 13. Changelog

- **0.1.0 — 2026-12-24:** Initial new-authority document created under owner-selected Path B. Establishes authority provenance, status vocabulary, bounded scope candidate, grammar/type/call/diagnostic blockers and gate exit criteria. No proposed semantic clause is silently promoted to Accepted.


## 14. GA-05 and grammar audit follow-up — 2026-12-24

Added two review artifacts under the Path B authority: `Cyrastra_P1_01_GA05_Closure_Worksheet_v0.1.0.md` and `Cyrastra_P1_01_Grammar_Consistency_Audit_v0.1.0.md`. The worksheet reconciles accepted ICP-1 premises against the still-open detailed D01–D12 decisions. The grammar audit identifies an internal inconsistency: optional empty parameter/argument lists are admitted syntactically although the proposed return-expression domain and acyclic-call restriction provide no terminal value for a zero-parameter function. It also records open namespace, forward-reference, effects and lexical details. The suggested non-empty-list correction remains Proposed; no grammar clause is approved. Gate A/B remain Open.
