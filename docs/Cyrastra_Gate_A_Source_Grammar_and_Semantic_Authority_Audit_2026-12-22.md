# Cyrastra Gate A — Source Grammar and Semantic Authority Audit

**Date:** 2026-12-22  
**Branch:** `develop`  
**Status:** Engineering audit; no source-language decision is approved by this document  
**Scope:** Determine whether the repository contains enough authoritative source-language evidence to implement the proposed first P1-01 slice: ordinary functions, typed parameters/results, direct calls and returns.

## 1. Executive result

**Gate A remains open.** The current repository does not contain a verified, complete source grammar or accepted source-level semantic contracts sufficient to implement a conforming lexer/parser/type checker for the proposed first slice.

This is not merely an implementation backlog. The missing items are authority and decision gaps. Writing a parser now would require inventing token productions, declaration syntax, type annotation syntax, return syntax, call syntax, and potentially semantic rules. Such code could compile examples chosen by the implementation author while still being incompatible with Cyrastra's intended language.

The narrowest safe next step is to recover the historical source authorities or explicitly approve a new bounded P1-01 specification set. The current proposals are useful review artifacts but remain Proposed.

## 2. Source verification evidence

The canonical document registry currently records these source authorities as **Unverified**, with design and implementation status not established:

| ID | Registered authority | Registry status | P1-01 relevance |
|---|---|---|---|
| CYR-DOC-0001 | Technical Language Specification v1.0 | Unverified | Overall source language authority |
| CYR-DOC-0002 | Lexer & Parser Specification v0.1 | Unverified | Tokens, productions, precedence, grammar |
| CYR-DOC-0003 | Semantic Analysis Specification v0.1 | Unverified | Scope, name resolution and semantic validation |
| CYR-DOC-0025 | Type Semantics Specification v0.1 | Unverified | Source types and type compatibility |
| CYR-DOC-0026 | Control Flow & Execution Semantics Specification v0.1 | Unverified | Return, evaluation order, block/fallthrough semantics |
| CYR-DOC-0072 | Language Grammar Completion Specification v0.1 | Unverified | Grammar completion and unresolved productions |

The registry also records the original diagnostics authority CYR-DOC-0008 as Unverified. The separate source-recovery review found no recoverable complete standalone normative text. The new frontend/IR specifications CYR-DOC-0084…0096 are Draft / Proposed and do not replace the missing source-language authorities.

## 3. What the archive establishes — and what it does not

The master archive contains a compact overview. It identifies high-level syntax forms including:
- `function`;
- `let` and `var`;
- references and mutable references;
- `implement`;
- `public`;
- `async function`;
- `returns Type`;
- brace-delimited blocks;
- optional semicolons;
- a naming-style convention;
- overload resolution by parameter types/count rather than return type.

The archive also lists a lambda sketch and explicitly names unresolved grammar topics, including multiword tokens, block trailing expressions, `for` grammar, nested generic closing tokens, `await`/`spawn` expression grammar, match patterns, break-with-expression, function types/tuples, aliases, and the `Err`/`Error` naming choice.

This material is a **syntax summary**, not a grammar. It does not provide complete productions for ordinary function declarations, parameter lists, type annotations, function bodies, calls, or return expressions. It is not sufficient to construct normative lexer/parser fixtures.

The archive's type overview lists `Int8/16/32/64/128`, unsigned integer types and floating-point types, and says integer literals default to `Int` with `Int = Int64`. It also records open questions around overflow, checked/wrapping arithmetic, conversions, floating-point semantics and other type details. This is not a complete source type contract.

The archive-level summaries must not be silently promoted to Accepted language rules.

## 4. P1-01 subset reconciliation

The current bounded vertical-slice proposal intentionally excludes arithmetic, branching, locals, pointers, aggregates, generics and runtime entry. It proposes ordinary non-generic functions with explicit scalar parameter/result types, direct calls and returns.

That narrowing is sound as a planning technique, but several minimum facts remain unspecified:

| Required fact | Evidence found | Remaining blocker |
|---|---|---|
| Function declaration production | Keyword `function` and `returns Type` mentioned in overview | Exact declaration, visibility, parameter and body productions |
| Parameter syntax | Lambda sketch contains a typed parameter | No authoritative ordinary-function parameter production |
| Return syntax | `returns Type` mentioned | No authoritative return-statement/expression production |
| Direct call syntax | General language overview mentions functions/calls in surrounding design | No complete call grammar or argument-list production |
| Type annotation syntax | `returns Type` and lambda annotation sketch | No complete parameter/result annotation grammar |
| Semicolon and block-tail behavior | Semicolons described as optional; trailing-expression ambiguity listed | Statement termination and block result rules unresolved |
| Scope/name resolution | New CYR-DOC-0084 requires resolved symbol identities | Source-level declaration, scope, shadowing and visibility rules remain unverified |
| Initial scalar | Archive lists Int64 and aliases | GA-05 Int64 profile remains Proposed and owner decision required |
| Type compatibility | New typed-AST/IR proposals require typed facts | Exact source type equality/conversion rules for the bounded subset remain Proposed |
| Evaluation order | Archive-level invariant says IR must preserve established order | Source evaluation order is not established by a verified authority |
| Diagnostics/recovery | CYR-DOC-0084 contains frontend requirements | CYR-DOC-0008 source unavailable; error/recovery contract remains open |

## 5. Existing proposals are not approvals

The following current documents are valuable decision material but remain non-normative:

- `Cyrastra_Bounded_Compiler_Vertical_Slice_Proposal.md`
- `Cyrastra_GA05_Bounded_Int64_Source_Type_Contract_Proposal_2026-12-22.md`
- `Cyrastra_Gate_B_Windows_x64_Int64_ABI_Profile_Proposal_2026-12-22.md`
- `Cyrastra_First_IR_Slice_Specification_Reconciliation_2026-12-22.md`
- `Cyrastra_First_Vertical_Slice_Reconciliation_Audit_2026-12-21.md`

In particular:
- `Int64` is a candidate bounded source type, not an approved source type.
- LLVM `i64` is a candidate representation, not a source-language definition.
- The accepted Windows x86-64 platform/ABI family does not approve the proposed project ABI profile.
- No opcode names, source syntax examples, diagnostic codes or parser recovery points should be invented by implementation.
- The absence of arithmetic in the first slice does not settle the semantics of arithmetic for the full language.

## 6. Recommended closure path

Two legitimate paths exist. They must not be conflated.

### Path A — Recover historical source authorities

1. Recover CYR-DOC-0001, 0002, 0003, 0025, 0026 and 0072 from their original source/export location.
2. Preserve each recovered document verbatim with provenance, version, date and checksum.
3. Reconcile contradictions and unresolved points without rewriting the historical source.
4. Derive a bounded P1-01 profile from the recovered authorities.
5. Produce concrete positive/negative source fixtures only after exact productions and semantics are verified.

### Path B — Approve a new bounded source contract

If the historical originals cannot be recovered, the project owner may explicitly choose to create new, versioned P1-01 authorities. This is a new design decision, not a reconstruction of the missing originals.

At minimum, the new bounded contract must define:
1. exact productions for ordinary function declarations, parameter lists, type annotations, blocks, direct calls and returns;
2. exact identifier and keyword token rules needed by those productions;
3. visibility and declaration restrictions for the slice;
4. one approved source scalar type and exact type-identity/compatibility rules;
5. parameter, call and return validation;
6. evaluation order for all admitted expressions/calls;
7. statement termination and block-tail behavior;
8. deterministic compile-time error/recovery requirements sufficient for fixtures;
9. an explicit list of unsupported constructs and required rejection behavior.

The owner decision must record the authority path, accepted document versions and decision IDs. No assistant-generated proposal should be treated as owner approval.

## 7. Implementation boundary

Until Gate A is closed:
- do not implement a conforming Lexer or Parser;
- do not create golden source fixtures from guessed syntax;
- do not encode unapproved `Int64` assumptions in typed AST or IR;
- do not claim the first source-to-IR milestone has started;
- continue work on independent infrastructure, target-toolchain evidence and test harnesses where contracts are already stable.

Once Gate A is closed, Gate B must still close the minimal IR/type/call/return/verifier contracts before source-to-IR implementation is considered conforming.

## 8. Conclusion

The blocker is now precisely identified: the repository has a syntax overview and a set of new downstream representation proposals, but not verified source grammar and semantic authorities for the bounded slice. The next valid milestone is **authority recovery or explicit owner approval of a new bounded contract**, not speculative parser code.

**Status:** Gate A Open; Gate B Open; no change to the compiler progress percentage.
