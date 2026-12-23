# Cyrastra P1-01 — Gate A Owner Decision Sheet

**Date:** 2026-12-22  
**Version:** 0.1-draft  
**Status:** Decision aid / Proposed — no owner decisions recorded  
**Branch:** `develop`  
**Authority:** The canonical Gate A decision register remains [Gate A Source Subset Owner Decision Proposal](Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md). This sheet is a review aid, not a second decision register.

## 1. Purpose and decision protocol

This sheet converts the unresolved Gate A topics into explicit owner choices. It is intended to make each choice reviewable against source syntax, AST/frontend consequences, diagnostics, and Gate B dependencies.

For every row:
- **Options** are mutually distinguishable policy directions, not accepted rules, except where a later owner decision explicitly records an accepted disposition.
- **Engineering recommendation** is advice only; it is not an owner decision.
- **Consequences** identify downstream work that must be reconciled if an option is selected.
- Record the final choice, rationale, date, and any conditions in the canonical Gate A register. Do not treat this sheet, a checked box, or an engineering recommendation as approval.

No choice is preselected. “Recommended” never means “accepted”.

## 2. Authority path

| ID | Owner choice | Options | Engineering recommendation | Consequences |
|---|---|---|---|---|
| AUTH-01 | Authority for P1-01 source rules | **A.** Recover and verify the historical originals; **B.** approve a new, versioned bounded P1-01 authority; **C.** defer source-language work pending further evidence. | A if exact originals become available; otherwise B is the practical route, but only with explicit owner approval. | A requires provenance and reconciliation against originals. B requires a new normative spec, explicit exclusions, changelog and approval. C keeps Lexer/Parser and source fixtures blocked. |

## 3. Canonical Gate A decisions

| ID | Owner choice and options | Engineering recommendation (not approval) | Consequences for grammar, AST, diagnostics and Gate B |
|---|---|---|---|
| GA-01 | **Compilation boundary:** one source file per P1-01 invocation; or multi-file module/package boundary. | One source file for the bounded first slice. | Defines compilation-unit production, source ownership, declaration collection and cross-file diagnostics. Multi-file requires module identity, import/linkage and cross-file symbol resolution in IR. |
| GA-02 | **Unit model:** one compilation unit contains only top-level declarations; or permits nested/module declarations. | Top-level declarations only. | Determines AST root shape, declaration traversal and duplicate-name scope. Nested declarations add lexical scopes and more complex symbol identity. |
| GA-03 | **Function category/modifiers:** ordinary non-generic functions only; or include modifiers such as async/public/generic/extern. | Ordinary non-generic functions only; no implicit semantics from modifiers. | Establishes function-declaration grammar and AST fields. Every admitted modifier needs semantic validation, diagnostics and corresponding IR/effect/linkage behavior. |
| GA-04 | **Annotations:** require explicit parameter and result annotations; or infer some/all annotations. | Require explicit annotations in P1-01. | Explicit annotations simplify type checking and function signatures. Inference adds constraint solving, inference diagnostics and possibly signature-cycle rules. |
| GA-05 | **Source type inventory and mapping:** keep empty/unselected; approve a minimal source scalar set with explicit source-to-IR/ABI mapping; or adopt a broader type system. | Keep unselected until source semantics, layout and ABI are jointly reconciled. | **Blocking.** No source type may be inferred from LLVM types. Selection controls type grammar, AST type representation, literal rules, diagnostics, IR types, layout, parameter/result lowering and ABI conformance. |
| GA-06 | **Direct calls:** exclude calls from P1-01; allow direct calls with a concrete approved syntax and exact arity/type; choose parameter-reference-only arguments or allow nested expressions/calls. | If calls are required, allow only same-unit resolved direct calls and parameter-reference arguments in the first slice. Syntax must be explicitly approved; `callee(...)` remains only a candidate. | Determines call/argument productions, AST CallExpr shape, resolution and type diagnostics. Nested calls require evaluation-order rules, call graph analysis and richer IR sequencing. |
| GA-07 | **Declaration order:** declaration-before-use only; or allow forward references after whole-unit declaration collection. | Whole-unit collection followed by resolution, if the owner wants forward calls. | Changes grammar-independent semantic passes, unresolved-name diagnostics and call graph construction. Forward references require stable symbol identities before body validation. |
| GA-08 | **Recursion:** prohibit all recursion; or permit direct/mutual recursion. | Prohibit recursion in the minimal one-block profile unless termination/effects are explicitly modeled. | Acyclicity requires resolved call-graph validation and cycle diagnostics. Allowing recursion invalidates structural finite-termination assumptions and affects verifier/effect guarantees. |
| GA-09 | **Body and return:** exactly one return and no other statements; or permit a bounded statement subset and control flow. | Exactly one return for P1-01. | Determines body grammar, AST statement variants, missing/duplicate/unreachable-return diagnostics and CFG shape. Richer bodies require branch/merge/termination semantics. |
| GA-10 | **Unit/Void/Never:** exclude all three; choose one explicit result model; or distinguish Unit, Void and Never. | Do not conflate these categories. For the minimal profile, choose one explicit result policy only after the type/IR contract is agreed. | Affects result annotation grammar, return checking, function signatures, terminators and IR function result representation. Never requires non-returning control-flow semantics. |
| GA-11 | **Locals:** no local declarations; or include `let`/immutable locals; or include mutable locals too. | Exclude locals from P1-01. | Locals add declaration grammar, scopes, binding IDs, initialization/use diagnostics, mutability rules and Place/ownership/SSA implications. |
| GA-12 | **Literals and operators:** parameter references only; or add a specifically enumerated literal/operator subset. | Keep expressions narrow; add operators only with explicit typing, precedence and overflow semantics. | Changes expression grammar and AST; requires precedence/associativity, literal typing, overflow/conversion rules and operator diagnostics. Gate B needs exact operation semantics. |
| GA-13 | **Control flow and exceptional behavior:** no branches/loops/exceptions; or admit a bounded subset. | Exclude branches, loops, panic/throw/unwind/cancel from P1-01. | Keeps the CFG one-block and simplifies termination proof. Any admitted construct requires CFG rules, dominance/merge semantics, effect/cleanup policy and verifier tests. |
| GA-14 | **Symbol identity:** stable resolved symbol IDs for declarations/references; or name-based references through later stages. | Stable context-qualified symbol identity. | Requires symbol table and resolution pass; AST references carry resolved identity or explicit unresolved state. Diagnostics can point to declarations/references. IR lowering must consume resolved symbols, not repeat name lookup. |
| GA-15 | **Visibility/linkage:** all P1-01 functions internal; or expose public/external declarations. | Internal linkage only for the first object-only slice. | Determines modifier grammar, symbol visibility, object symbol emission and linker contract. External/public declarations require ABI compatibility and cross-module semantics. |
| GA-16 | **Diagnostics authority:** adopt an existing verified diagnostic spec; create a new bounded diagnostic contract; or defer diagnostics standardization. | Verify/recover the source authority first; otherwise approve a new versioned contract before conformance fixtures. | Must define codes, severity, message parameters, spans, ordering, recovery and exit behavior. Existing DiagnosticEngine infrastructure does not itself establish source-language diagnostic policy. |

## 4. Lexical contract decisions

| ID | Owner choice | Options / issue | Engineering recommendation | Downstream consequences |
|---|---|---|---|---|
| LEX-01 | Encoding | UTF-8 only; UTF-8 plus defined recovery for malformed sequences; or broader encodings. | UTF-8 with explicit malformed-input diagnostics. | Lexer input validation, byte offsets and diagnostic rendering. |
| LEX-02 | BOM | Reject; ignore only at byte zero; or preserve as source character. | Ignore a single UTF-8 BOM only at file start, if accepted by owner. | Initial token offset and source mapping. |
| LEX-03 | Newlines | LF only; LF/CRLF; or LF/CRLF/standalone CR. | Recognize LF and CRLF; explicitly decide standalone CR. | Line index, diagnostics and cross-platform fixture expectations. |
| LEX-04 | Coordinates | Byte offsets only; or byte offsets plus Unicode/display columns. | Preserve byte spans; keep display-column mapping as a separate presentation layer. | SourceSpan remains stable; diagnostic renderer needs tab/Unicode column policy. |
| LEX-05 | Tabs | Fixed tab stops; count as one column; or byte-only internal coordinates. | Define display tab stops separately from byte spans. | Diagnostic caret alignment and editor integration. |
| LEX-06 | Identifiers | ASCII subset; Unicode identifier classes; or other explicit grammar. | ASCII subset for P1-01 unless Unicode identifiers are a requirement. | Lexer tables, normalization/confusable policy and name identity. |
| LEX-07 | Keywords/types | Exact reserved words and contextual-keyword rules; case sensitivity. | Case-sensitive fixed keyword set, with type names specified separately. | Token kinds and identifier-vs-keyword diagnostics. |
| LEX-08 | Whitespace/comments | Whitespace set; line/block comments; nesting policy. | Whitespace plus line comments only unless block comments are required. | Trivia skipping, unterminated-comment diagnostics and recovery. |
| LEX-09 | Separators/terminators | Commas, colons, braces, parentheses; semicolon/newline/implicit termination. | Require one explicit, unambiguous statement-termination rule. | Concrete EBNF, parser recovery and fixture stability. |
| LEX-10 | Literals/operators | Exact literal forms, escapes, numeric bases/suffixes, operator tokens and maximal-munch rules. | Admit only the minimum set required by selected GA-12. | Tokenization, precedence, type checking and overflow diagnostics. |
| LEX-11 | Invalid input/EOF | Invalid-character behavior, truncated token handling, EOF and recovery synchronization. | Specify deterministic lexical errors and EOF behavior before parser implementation. | Diagnostic codes/spans, parser recovery and no-cascade guarantees. |

## 5. Cross-cutting Gate B decisions

These are not new Gate A decisions, but Gate A approval cannot be considered implementation-ready until their dependencies are closed.

| Topic | Owner/architecture question | Required closure evidence |
|---|---|---|
| Value vs address identity | Can source values expose observable address identity or require addressable storage? | Source semantics plus Place/ownership and IR representation decision. |
| Call effects | Are all admitted calls guaranteed normal-returning, non-throwing and cleanup-free? | Effect profile, call graph proof or explicit IR/CFG representation. |
| Argument transfer | Is parameter passing argument-only, and what are its value/address rules? | Smart Passing contract and ABI mapping. |
| Result/return transfer | How are call results and function returns transferred? | Explicit decision closing SP-031; do not infer from argument PPP. |
| CFG/verifier | Is a one-block profile sufficient, and what exact invariants are verified? | Minimal IR, CFG and verifier contracts with positive/negative fixtures. |
| Physical ABI | What is the target-specific ABI for every selected source type and call result? | Source-type-to-IR-to-ABI mapping and Windows x64 conformance evidence. |

## 6. Recommended review order

1. AUTH-01: select authority path.
2. GA-01…GA-04: approve the source-unit and function envelope.
3. GA-05: decide source types and mapping; this remains a hard blocker.
4. GA-06…GA-10: close calls, order, recursion, bodies and result semantics.
5. GA-11…GA-16: close expressions, control flow, symbol identity, linkage and diagnostics.
6. LEX-01…LEX-11: approve the complete lexical contract.
7. Close Gate B dependencies, especially value/address identity, effects, SP-031 result transfer, CFG and ABI.
8. Only after normative promotion and conformance fixture approval, authorize Lexer/Parser and source-to-IR implementation.

## 7. Current status

- All choices in this sheet are **unselected**.
- This sheet does not modify the canonical GA-01…GA-16 decision register.
- Path A/Path B remains unselected.
- GA-05 remains Open / blocking.
- Gate A and Gate B remain Open.
- No normative source grammar or lexical policy has been approved.
- No source fixtures, Lexer, Parser or source-to-IR implementation is authorized.
- Compiler implementation progress remains 1/10 (10%).

## 8. Changelog

- **2026-12-22:** Initial decision aid assembled. Options and recommendations are non-binding; no owner decisions recorded.


## 10. Current-state reconciliation — 2026-12-22

This sheet was assembled before the ICP-1 owner decision. Its statement that all choices are unselected is historical and is superseded only for the initial compiler profile direction: ICP-1 Option A is Accepted. AUTH-01 Path A/Path B remains unselected. GA-05 detailed source Type identity/value/alias/transfer contract remains Open / blocking. All other GA decisions retain their individually recorded statuses; this addendum does not blanket-approve the sheet's recommendations. Gate A and Gate B remain Open, and implementation remains gated.


## 11. GA-06 / GA-07 / GA-08 / GA-09 / GA-13 decision packet — 2026-12-22

The expanded [Gate A Owner Decision Consolidation Packet](Cyrastra_Gate_A_Owner_Decision_Consolidation_Packet_2026-12-22.md) §§12–16 now provides explicit alternatives, minimum conformance cases, Gate B consequences and a decision-record template for these five items. It does not select an option.

Current individual states remain:
- GA-06 — Proposed; no option selected.
- GA-07 — Open; no option selected.
- GA-08 — Proposed; no option selected.
- GA-09 — Proposed; no option selected.
- GA-13 — Proposed; no option selected.

The packet's review sequence is non-binding. A continuation request does not constitute a choice. Final dispositions must be recorded in the canonical Gate A register. ICP-1 Option A remains Accepted as a profile direction only; detailed GA-05 remains Open / blocking. AUTH-01, Gate A and Gate B remain Open. No implementation is authorized.


## 12. GA-05 detailed source Type review — 2026-12-23

The [GA-05 Detailed Source Type Contract Decision Packet](Cyrastra_GA05_Detailed_Source_Type_Contract_Decision_Packet_2026-12-23.md) now supplies twelve focused review cards. Read it together with canonical Gate A register §24: ICP-1 Option A direction is Accepted, but the detailed GA-05 source Type contract remains Open / blocking. The packet is a review aid only; D01–D12 are not new canonical IDs, no owner dispositions are recorded, and AUTH-01 Path A/Path B remains unselected.
