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


## 8. Deeper review of surviving master-archive grammar material

A second pass over the accessible master archive confirms that it contains more than the short overview in §4, but the additional material is still explicitly non-final:

- **§27, “Core Grammar Resolution — Phase 1”** labels itself Draft / Proposed and says it is a set of harmonizing decisions and fragments, not a complete EBNF and not a frozen grammar.
- **§27.2** lists GRR-001…GRR-010 as Proposed or Open. These include multiword token handling, block-tail behavior, `for`, nested generic closers, `await`/`spawn`, match patterns, break/continue, tuple/function types, `type` aliases and `Err` naming.
- **§27.3** supplies partial productions for `Type`, `ForStatement`, `AwaitExpression`, `SpawnExpression`, `MatchExpression`, `BreakStatement`, `ContinueStatement`, `ReturnStatement`, `FunctionType` and `TupleType`. It explicitly says these are normalizing fragments, not complete EBNF; `Pattern`, `TypeList`, `Range`, tuple expressions and await precedence still need full rules.
- **§27.4** gives implementation guidance for maximal-munch lexing, multiword constructs, generic-aware parsing, AST category separation, SourceSpan and recovery synchronization. These are requirements/proposals in a Draft section, not verified historical Lexer/Parser authority.
- **§27.5–27.6** enumerate unresolved statement termination, pattern grammar, precedence/associativity, ranges, loop expressions, explicit generic calls, type aliases, tuple consistency and cross-document checks.
- **§24.2** contains generic-function examples such as `function identity<T>(value: T) returns T { return value }`; this is an example inside a Draft / Proposed section and does not by itself define the complete ordinary-function grammar or the first-slice semantics.
- **§3–4** are summary-level type and syntax descriptions. The type list and alias statements coexist with explicitly open overflow, conversion, Float and alias questions.

### 8.1 What this changes

The previous conclusion should be read precisely: **the master archive contains partial grammar fragments and detailed implementation guidance, but no complete, accepted grammar for the proposed P1-01 source subset**. It is therefore inaccurate to say that no grammar fragments survive; it remains accurate that the available fragments do not authorize a conforming lexer/parser.

This evidence narrows the recovery task. A new bounded P1-01 contract can reuse and reconcile the surviving fragments, but must label every adopted rule as a new owner-approved decision unless its historical authority is recovered and verified. In particular, the GRR proposals must not be silently promoted to Accepted.

### 8.2 Library/source availability check

The currently accessible personal Library listing was checked recursively. It exposes the consolidated `Cyrastra_Final_Documents.md`, the registry, history and roadmap, but no standalone files for CYR-DOC-0001, 0002, 0003, 0025, 0026 or 0072. The master archive itself says the earlier v0.1–v1.1 editions were found in Library, but those source files are not present in the current accessible listing. This is a bounded availability observation, **not proof that the originals were deleted or permanently lost**.

Accordingly, keep all six records **Unverified**. Do not change them to Lost without an explicit owner declaration or a verified source-disposition record. The original source documents may still be recoverable from the user's historical exports or another storage location.


## 8.3 Updated historical-authority availability check — 2026-12-22

The separate [Historical Authority Recovery Check](Cyrastra_Gate_A_Historical_Authority_Recovery_Check_2026-12-22.md) rechecked current Library title search/listing and repository trees/search. No standalone original for CYR-DOC-0001/0002/0003/0025/0026/0072 was found in the connected corpus. The consolidated archive remains the only located source carrying the partial/summary evidence used above.

This narrows the operational status of Path A: it is not presently retrievable from connected sources, but may still be completed if the owner supplies an original export or verified external locator. This does not justify changing any record to Lost. Path B remains an owner-authorized new-authority option, not an automatic fallback. The canonical Gate A register remains the decision authority; no path is selected by this audit.

## 8.4 Bounded grammar approval draft — 2026-12-22

The [P1-01 Bounded Source Grammar Approval Draft](Cyrastra_P1_01_Bounded_Source_Grammar_Approval_Draft_2026-12-22.md) was added as a review package, not as a normative authority. It contains candidate EBNF, explicit OPEN productions for unverified call syntax/statement termination, a lexical decision inventory and semantic/diagnostic/traceability requirements. This work does not select Path B or close any Gate A decision. Historical authorities remain Unverified; GA-05 remains blocking; no Lexer/Parser implementation is authorized.

## 9. Conclusion

The blocker is now precisely identified: the repository has a syntax overview and a set of new downstream representation proposals, but not verified source grammar and semantic authorities for the bounded slice. The next valid milestone is **authority recovery or explicit owner approval of a new bounded contract**, not speculative parser code.

**Status:** Gate A Open; Gate B Open; no change to the compiler progress percentage.


## 9.3 Path B owner decision — 2026-12-24

The project owner selected Path B. A new authority was created: [CYR-SPEC-P1-01 v0.1.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.1.0.md). This is a new versioned document, not a reconstruction or replacement of historical CYR-DOC-0001/0002/0003/0025/0026/0072. Those six records remain Unverified. The new document records the bounded P1-01 candidate, accepted Path B provenance decision, and all unresolved grammar/type/call/diagnostic contracts. GA-01…GA-16 have not been blanket-approved. Gate A/B remain Open; no conforming source frontend is authorized.
