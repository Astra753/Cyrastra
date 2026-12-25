# Cyrastra Gate A — Seven Grammar Productions Closure Audit

**Date:** 2026-12-22  
**Branch:** `develop`  
**Status:** Draft / Proposed evidence audit; no owner decisions  
**Scope:** P1-01 concrete source grammar readiness, production completeness and cross-document consistency

## 1. Executive result

The seven required grammar-production areas are still **not implementation-ready**. The surviving archive provides partial examples and summary-level descriptions, while the P1-01 bounded source proposal provides a syntax-neutral category skeleton and several unapproved candidate fragments. Neither is a complete concrete grammar.

The current evidence supports a more precise classification than simply “grammar absent”:

- function declaration, parameter syntax, result annotation, body delimiters and return syntax have partial examples or summary evidence;
- ordinary direct-call syntax still has no suitable recovered source example or complete production;
- visibility and declaration ordering remain semantic/authority choices, not just missing punctuation;
- no complete token/lexical contract exists for the selected subset.

The syntax-neutral grammar in the bounded source proposal is useful as a category inventory. It is intentionally not parseable source grammar. Its placeholder symbols, list separators, lexical terminals, precedence and recovery behavior remain unspecified. It must not be used as a parser implementation specification.

**Conclusion:** Gate A remains Open. The authority path (recover historical originals or approve a new versioned bounded authority) is still a prerequisite. No source fixtures should be promoted to conformance fixtures and no conforming Lexer/Parser work is authorized.

## 2. Evidence and authority boundary

Evidence was compared across:

- [Gate A Source Grammar & Type Evidence Sheet](Cyrastra_Gate_A_Source_Grammar_Type_Evidence_Sheet_2026-12-22.md);
- [P1-01 Bounded Source Language Contract](Cyrastra_P1_01_Bounded_Source_Language_Contract_Proposal_2026-12-22.md);
- [Gate A Source Grammar and Semantic Authority Audit](Cyrastra_Gate_A_Source_Grammar_and_Semantic_Authority_Audit_2026-12-22.md);
- [P1-01 Frontend-to-IR Implementation Contract](Cyrastra_P1_01_Frontend_to_IR_Implementation_Contract_Proposal_2026-12-22.md);
- [P1-01 Frontend Readiness Matrix](Cyrastra_P1_01_Frontend_Readiness_Matrix_2026-12-22.md);
- [P1-01 Frontend Diagnostics Contract](Cyrastra_P1_01_Frontend_Diagnostics_Contract_Proposal_2026-12-22.md).

Authority rules applied:

1. Archive overview statements are descriptive evidence, not automatically normative grammar.
2. The generic function example in archive §24.2 is Draft / Proposed evidence. It shows a surface pattern but does not establish a complete non-generic production.
3. Archive §27 grammar fragments are explicitly Draft / Proposed and incomplete.
4. CYR-DOC-0002, 0003, 0025, 0026 and 0072 remain Unverified in the current source-verification state.
5. The bounded source proposal, readiness matrix, frontend contract and diagnostics proposal are design aids only. None is owner-approved as the new language authority.
6. No source spelling, token rule or semantic rule is promoted by this audit.

## 3. Seven-production closure matrix

| # | Required production area | Available evidence | Exact unresolved grammar/semantic questions | Closure state |
|---:|---|---|---|---|
| 1 | Ordinary function declaration header | Archive overview mentions `function` and `returns Type`; §24.2 has a generic example with a function name, type parameters, parameter clause, result clause and body. | Non-generic top-level production; identifier token; optional visibility/modifiers; exact ordering; attributes; generic exclusion syntax; declaration terminator; whitespace/comments; whether empty parameter clause is legal. | Partial evidence; not closed |
| 2 | Parameter list and parameter declarations | §24.2 examples show typed parameters using `name: Type` and multiple parameters. | Complete parameter production; comma rules; empty list; trailing comma; patterns/defaults/attributes; duplicate parameter policy; parameter-name lexical rules; type annotation grammar. | Partial evidence; not closed |
| 3 | Result type annotation | Examples use `returns Type`; overview mentions the phrase. | Exact annotation production and placement; required vs optional; type-name grammar; interaction with modifiers/generics; termination before body; whether aliases are accepted. | Partial evidence; not closed |
| 4 | Function body and statement grammar | Examples use braces and a return statement; archive notes optional semicolons and block-tail ambiguity. | Body delimiters as exact tokens; statement list grammar; empty body; whitespace/comments; terminator policy; block-tail expression policy; recovery synchronization; permitted body shape for P1-01. | Partial evidence; not closed |
| 5 | Return statement/expression | §24.2 examples show `return value`; §27.3 proposes `return` with optional expression. | Required vs optional operand; expression categories; terminator; whether return is a statement or expression; return completeness/fallthrough; Unit/Void/Never behavior; callee normal-return/effect rules. | Partial evidence; not closed |
| 6 | Direct-call expression and argument list | No suitable ordinary direct-call source example or complete call-expression production was found in the reviewed archive. The bounded proposal contains candidate forms only. | Callee spelling/form; delimiters; separators; empty/trailing argument list; argument expression domain; evaluation order; qualified/indirect/generic call exclusion; resolution and call effects. | Unresolved; not closed |
| 7 | Visibility and declaration ordering | Overview mentions `public`; module-system summaries describe visibility at a broader draft level. GA-07 proposes whole-file collection; GA-15 proposes internal-only. | Default visibility; whether `public` is admitted or rejected; declaration-before-use vs forward calls; duplicate declarations; one-file namespace; recursion; whether visibility syntax is present at all in P1-01. | Unresolved owner policy; not closed |

“Partial evidence” means examples or summary material exist, not that the grammar is recoverable by extrapolation.

## 4. Concrete syntax evidence: what can and cannot be inferred

### 4.1 Function/parameter/result/body/return surface

The generic archive example in §24.2:

```text
function identity<T>(value: T) returns T { return value }
```

is evidence for the coexistence of:
- a `function` introducer;
- an identifier;
- a parenthesized parameter clause;
- a `name: Type` parameter shape;
- a `returns Type` result clause;
- a braced body;
- a `return value` statement.

It does **not** establish:
- the complete production for a non-generic ordinary function;
- comma/trailing-comma/empty-list behavior;
- exact identifier or type-name rules;
- whether a visibility modifier can precede the declaration;
- semicolon and newline behavior;
- comments and whitespace;
- body statement termination;
- complete return-expression grammar.

Removing `<T>` from the example is a plausible bounded adaptation, but it is a new candidate, not recovered historical authority.

### 4.2 Direct-call syntax

The candidate `callee(arg1, arg2)` is conventional and visually consistent with parenthesized parameters, but no reviewed archive evidence proves that this is Cyrastra call syntax. The bounded proposal's narrow candidate grammar is an owner-review option only.

If adopted, the owner must still choose:
- bare identifier vs qualified callee;
- zero arguments and empty parentheses;
- comma and trailing-comma policy;
- parameter references only vs nested call results;
- evaluation order;
- exact argument/type matching;
- forward references and recursion;
- unsupported method, generic, indirect and dynamic call forms.

Do not generate source fixtures using this spelling before approval.

## 5. Abstract grammar contract audit

The bounded source proposal §4 currently lists categories such as:

- `FunctionIntroducer`, `FunctionName`, `ParameterClause`;
- `ParameterName`, `ParameterTypeAnnotation`;
- `ResultTypeAnnotation`;
- `BodyOpen`, `BodyClose`, `ReturnKeyword`;
- `FunctionReference`, `ArgumentClause`, `ArgumentSequence`.

This is appropriately syntax-neutral. However, the placeholders are not defined as terminals or nonterminals in a concrete grammar. In particular:

1. no lexical production defines identifiers, keywords or type names;
2. no production defines parameter/result type annotation syntax;
3. no production defines comma or other list separators;
4. no production defines comments, whitespace or line continuation;
5. no production defines statement terminators or optional semicolons;
6. no production defines declaration modifiers/visibility;
7. no complete call-expression terminal and precedence model exists;
8. no parser ambiguity or recovery policy is derived from concrete productions.

The abstract `ParameterSequence ::= Parameter*` and `ArgumentSequence ::= Argument*` forms express cardinality only. They do not specify source separators and must not be mistaken for concrete comma-separated lists.

This is not a defect in a document explicitly labelled syntax-neutral; it is a hard boundary on what that document can authorize.

## 6. Cross-document consistency findings

| Area | Consistent statements | Residual risk / required correction |
|---|---|---|
| Evidence Sheet vs bounded proposal | Both say seven areas remain incomplete and concrete syntax must not be guessed. | Keep “partial examples exist” distinct from “complete production absent”; do not summarize all seven as equally absent. |
| Bounded proposal vs Frontend-to-IR contract | Both make frontend implementation conditional on approved grammar and semantic facts. | VLU phase table must consume approved profile identity; it cannot substitute for a concrete grammar. |
| Readiness Matrix vs Diagnostics proposal | Both keep lexer/parser and syntax diagnostics blocked until grammar approval. | Diagnostic categories involving specific tokens/constructs remain provisional; no stable codes or recovery points can be frozen. |
| GA-03/GA-04/GA-06/GA-09/GA-15 | Canonical register contains relevant function, annotation, call, return and linkage decisions. | The seven productions cross several GA decisions; one grammar production must not be assumed closed merely because one semantic GA row is discussed. |
| GA-07/GA-08/GA-16 | Forward-call, recursion and cycle diagnostics are now cross-linked. | Concrete grammar and diagnostic authority are still separate blockers; call-graph diagnostics cannot be made normative yet. |
| GA-05 | Type evidence is explicitly separated from LLVM type availability and ABI candidates. | A grammar production referencing `Type` is not closed until source type spelling/identity is approved; GA-05 remains blocking. |

No direct contradiction requiring a source-rule rewrite was found in the compared material. The primary issue is incompleteness and the risk of treating a category-level proposal or example as a parseable grammar.

## 7. Additional lexical contract required

The seven grammar areas are not sufficient by themselves to implement a deterministic lexer. A new authority must also define the lexical subset required by the accepted productions:

- identifier start/continuation rules and case sensitivity;
- keyword inventory and keyword/identifier precedence;
- type-name tokenization;
- punctuation tokens (parentheses, braces, colon, comma, optional semicolon);
- whitespace and line-break handling;
- comment forms and termination;
- whether strings/numeric literals are wholly excluded or lexed for deterministic rejection;
- Unicode and malformed UTF-8 policy;
- BOM handling and source-coordinate units;
- lexical error recovery and source-span convention.

This is not an invitation to define the full language lexer now. The owner-approved P1-01 contract should define the minimum token inventory and explicit rejection behavior for out-of-profile syntax.

## 8. Required closure package

Before parser implementation, the selected authority path must produce one versioned, reviewable package containing:

1. **Authority decision:** Path A recovery of originals or Path B explicit new bounded authority.
2. **Concrete EBNF/PEG or equivalent:** complete productions for all seven areas, including lexical terminals and separators.
3. **Lexical appendix:** identifiers, keywords, punctuation, comments, whitespace, encoding and malformed-input policy.
4. **Semantic appendix:** declaration scope/order, duplicate rules, visibility, parameter resolution, call graph, recursion, exact type rules, return/effects and evaluation order.
5. **Explicit profile exclusions:** every excluded construct has a deterministic rejection category.
6. **Diagnostic contract:** phase ownership, source coordinates, recovery/cascade and stable code policy under recovered CYR-DOC-0008 or a new approved authority.
7. **Traceability:** each production and semantic rule maps to canonical GA decisions and Gate B dependencies.
8. **Conformance fixtures:** only after approval; positive and negative examples with expected parse/semantic result and diagnostic category.

### 8.1 Minimal production acceptance checklist

- [ ] Function declaration header fully specified.
- [ ] Parameter list/declarations fully specified.
- [ ] Result annotation fully specified.
- [ ] Body/statement grammar fully specified.
- [ ] Return grammar and return completeness fully specified.
- [ ] Direct-call and argument grammar fully specified.
- [ ] Visibility and declaration-order policy fully specified.
- [ ] Required lexical terminals and trivia specified.
- [ ] Source encoding/coordinate and malformed-input policy specified.
- [ ] Every grammar production traced to a canonical owner decision.
- [ ] Positive/negative fixture set approved after the authority decision.

## 8.2 Production-to-decision traceability map

The following is a review map, not a new decision register. The canonical GA register remains authoritative.

| Production area | Primary Gate A decisions | Cross-cutting decisions / downstream contract families |
|---|---|---|
| Function declaration header | GA-01, GA-02, GA-03, GA-15 | GA-07 declaration visibility/order; GA-16 diagnostics; declaration identity and internal linkage |
| Parameter list/declarations | GA-03, GA-04, GA-05 | GA-06 call arity/type; GA-14 resolved parameter identity; type/signature and ABI classification |
| Result type annotation | GA-04, GA-05, GA-10 | GA-09 return compatibility; GA-16 type diagnostics; source type identity, IR type and ABI return mapping |
| Function body/statements | GA-09, GA-11, GA-12, GA-13 | GA-16 syntax/recovery; CFG shape, reachability, effects, Place/ownership applicability |
| Return statement/expression | GA-09, GA-10, GA-12, GA-13 | GA-05 type identity; call effects/normal-return; logical return and physical ABI result transfer |
| Direct-call/argument list | GA-06, GA-07, GA-08, GA-14 | GA-05 type identity; GA-09 result compatibility; GA-13 effects; GA-16 cycle/call diagnostics; IR call and ABI classification |
| Visibility/declaration ordering | GA-03, GA-07, GA-14, GA-15 | GA-08 recursion/cycle policy; GA-16 duplicate/unresolved/cycle diagnostics; resolved symbol and linkage contract |

Additional cross-cutting constraints:
- **GA-16** applies to all seven areas, but cannot be closed from category labels alone; it depends on diagnostic authority, source coordinates, recovery and cascade policy.
- **GA-05** blocks any production that names a source type from becoming semantically complete.
- **GA-14** is required before downstream call/type/IR stages can consume references without repeating textual lookup.
- Gate B must not infer source grammar or type rules from IR/ABI structures. It consumes only owner-approved Gate A facts.
- This mapping does not resolve any row, add new canonical IDs or alter decision status.

## 9. Recommended next action

Do not start Lexer/Parser implementation. First ask the project owner to select the authority path. If Path B is selected, create a **new normative, versioned P1-01 Grammar and Lexical Contract** as a separate owner-review artifact, derived from explicit decisions—not by silently promoting the current proposal. That contract should be reviewed alongside GA-01…GA-16 and the diagnostics authority.

If Path A is selected, preserve recovered originals verbatim with provenance and derive the bounded grammar in a separate document, recording every deviation as a new P1-01 restriction.

No path is selected by this audit. No source rule, scalar type, syntax or diagnostic code is accepted here.

## 10. Status

- Gate A: **Open**.
- Gate B: **Open**.
- GA-05: **Open / blocking**.
- Seven grammar production areas: **0 complete; 5 partial evidence; 2 unresolved** (classification is evidence completeness, not a weighted progress score).
- Lexer/Parser: **Not implemented; conforming implementation not authorized**.
- Compiler milestone progress: **1/10 (10%)**, unchanged.
- No source fixtures promoted to normative conformance status.
- No owner decisions changed.

## 11. Changelog

- **2026-12-22:** Initial seven-production closure audit; reconciles evidence strength, abstract grammar limits, lexical dependencies and required authority package. No owner decision or implementation status changed.


## 12. Current lexical disposition reconciliation — 2026-12-25

The historical conclusion that no lexical clause had been accepted is superseded for the bounded ICP-1 profile by CYR-DEC-P1-01-LEX-001 and CYR-SPEC-P1-01 v0.12.0 §5.6. The ASCII source-byte repertoire, BOM rejection, LF/CRLF policy, identifier/keyword rules, whitespace/comment policy, punctuation inventory, excluded token families, fail-fast lexical error and implicit EOF are now Accepted within ICP-1.

This closes the minimum lexical decision inventory for the first profile, not the seven concrete parser productions. The EBNF remains Proposed. Empty-source validity, user-facing coordinates, tab expansion, parser recovery and public diagnostic code/localization policy remain Open. The audit's evidence classifications (5 partial, 2 unresolved) are historical grammar-evidence findings, not the current lexical decision status. Gate A/B remain Open; no Lexer/Parser implementation is authorized.


## 13. Current parser-grammar disposition reconciliation — 2026-12-25

The historical conclusion in §§1–11 that no complete production was approved is superseded for ICP-1 by CYR-DEC-P1-01-GRAMMAR-001 and CYR-SPEC-P1-01 v0.13.0 §§3.4–3.5. All seven concrete parser production areas are Accepted within ICP-1, and the normative EBNF is republished in CYR-P1-01-CONCRETE-GRAMMAR v0.1.0.

The accepted grammar resolves:
- function header, parameter list and result annotation;
- braced one-return body and return operand;
- bare direct-call and non-empty argument list;
- internal-only visibility and whole-unit declaration ordering;
- empty source invalidity and implicit EOF;
- fail-fast parser behavior without recovery or partial AST publication.

The accepted lexical prerequisite is CYR-DEC-P1-01-LEX-001. The old 5-partial/2-unresolved classification remains valid only as an audit of what was present in the historical archive before the new Path B authority was created. It is not the current design status.

Gate A remains Open due GA-05 D09/D11/D12 and GA-16 public diagnostic/presentation subcontracts. Gate B remains Open. No Lexer/Parser implementation is authorized.
