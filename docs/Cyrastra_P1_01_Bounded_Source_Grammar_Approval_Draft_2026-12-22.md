# Cyrastra P1-01 — Bounded Source Grammar Approval Draft

**Date:** 2026-12-22  
**Version:** 0.1-draft  
**Status:** Draft / Proposed — not normative, not owner-approved  
**Authority path:** Path B candidate only; Path B has not been selected  
**Branch:** `develop`

## 1. Purpose

This document turns the existing P1-01 source-language proposal into a reviewable grammar approval package. It assembles:

- candidate EBNF for the narrow function/call/return subset;
- a lexical-contract decision inventory;
- syntax-to-semantics constraints;
- explicit unresolved grammar alternatives;
- diagnostics and recovery requirements;
- traceability to canonical Gate A decisions and Gate B dependencies;
- a staged approval and conformance plan.

It is deliberately **not** a normative grammar. It does not claim that Path B has been approved, that any syntax below is accepted Cyrastra, or that the historical CYR-DOC-0001/0002/0003/0025/0026/0072 originals have been replaced.

The draft is designed to expose the remaining owner decisions in one place. Where archive evidence is incomplete, productions are labelled candidate or left open rather than silently completed by convention.

## 2. Authority and evidence boundary

### 2.1 Available evidence

The consolidated archive contains a generic function example in §24.2 with the following visible shape:

```text
function identity<T>(value: T) returns T { return value }
```

This supports only a **partial Draft / Proposed clue** for:
- `function` introducer;
- identifier in declaration position;
- parenthesized parameter clause;
- parameter annotation using `: Type`;
- `returns Type` result clause;
- braced function body;
- `return value` statement shape.

The archive overview also mentions `public`, `let`, `var`, `implement`, `async function` and optional semicolons. These are not all part of P1-01. The archive's §27 grammar fragments are explicitly incomplete and Proposed.

### 2.2 Evidence not available

No complete, verified concrete production was recovered for any of the seven required areas:
1. ordinary function declaration header;
2. parameter list and parameter declarations;
3. result annotation;
4. body and statement grammar;
5. return statement/expression;
6. direct-call expression and argument list;
7. visibility and declaration ordering.

The direct-call syntax is especially unverified. The common form `callee(arg1, arg2)` is a candidate, not historical evidence.

### 2.3 Authority status

- Historical records CYR-DOC-0001/0002/0003/0025/0026/0072 remain Unverified.
- Path A is not presently retrievable from the connected Library/repository corpus; external recovery remains possible.
- Path B is an available owner-authorized route, not yet selected.
- This draft does not supersede any historical record.
- Canonical owner decisions remain in the Gate A Source Subset Owner Decision Proposal.

## 3. P1-01 semantic envelope

The proposed subset is intentionally narrow:

- one source file per compilation unit;
- top-level ordinary, non-generic functions only;
- explicit parameter and result type annotations;
- function bodies contain exactly one return statement;
- return operand is a parameter reference or a direct call;
- direct calls resolve to an eligible function in the same source unit;
- exact arity and exact source-type identity;
- no implicit conversions, overload resolution, function values or dynamic dispatch;
- no local declarations, literals, operators, branches, loops, exceptions, panic, defer, async, traits, generics or closures;
- no imports, modules, packages, FFI or external declarations;
- no Unit/Void/Never result until their source semantics are approved;
- the ICP-1 profile direction selects a single signed 64-bit source type, but the exact normative source Type identity/value/alias/transfer contract remains open under GA-05.

These are proposed P1-01 restrictions, not claims about the full Cyrastra language.

## 4. Candidate concrete grammar (EBNF)

### 4.1 Notation

- Quoted strings are candidate literal tokens.
- `?` means optional, `*` zero or more, `+` one or more.
- Braces in EBNF repetition are meta-notation; source braces are quoted.
- `OPEN(...)` marks a deliberately unresolved production.
- `TypeName` is a syntactic placeholder; it does not select any source type.
- The grammar is not implementable as a conformance grammar until all OPEN items are resolved and approved.

### 4.2 Compilation unit and declarations

```ebnf
CompilationUnit       = { FunctionDeclaration } ;

FunctionDeclaration   = "function",
                        Identifier,
                        ParameterClause,
                        ResultTypeClause,
                        FunctionBody ;

ParameterClause       = "(",
                        [ ParameterList ],
                        ")" ;

ParameterList         = Parameter,
                        { ",", Parameter } ;

Parameter             = Identifier,
                        ":",
                        TypeName ;

ResultTypeClause      = "returns",
                        TypeName ;

FunctionBody          = "{",
                        ReturnStatement,
                        "}" ;
```

**Evidence status:** The keyword and broad declaration shape are visible in archive examples, but the complete non-generic production, comma rules, empty-list behavior, tokenization and exact body grammar are not verified. The grammar above is a proposed adaptation for owner review.

**Open decisions:**
- GA-03: exact function category and whether any modifiers are admitted;
- GA-04: mandatory annotations and exact type-name grammar;
- GA-07: whole-file declaration collection vs declaration-before-use;
- GA-15: internal-only visibility/linkage and whether source modifiers are forbidden;
- GA-16: deterministic diagnostics for malformed declarations.

### 4.3 Return statement

```ebnf
ReturnStatement       = "return",
                        ReturnOperand,
                        OPEN(StatementTerminator) ;

ReturnOperand         = ParameterReference
                      | DirectCallExpression ;

ParameterReference    = Identifier ;
```

The archive example shows `return value`; §27.3 proposes a return form with an optional expression. P1-01 proposes requiring an operand, but this is not approved.

**Open decisions:**
- whether a semicolon is required, optional, or absent;
- whether newline/ASI-like behavior exists (no such behavior is assumed);
- whether comments or line breaks can occur between `return` and its operand;
- whether the return operand must be on the same line;
- whether a function may contain any syntax after its return statement before `}`;
- how return type mismatch and missing return are diagnosed.

### 4.4 Direct-call expression

```ebnf
DirectCallExpression  = OPEN(DirectCallee),
                        OPEN(ArgumentClause) ;

DirectCallee          = OPEN(CalleeNameForm) ;
ArgumentClause        = OPEN(ArgumentDelimitersAndSeparators) ;
Argument              = OPEN(ArgumentExpressionDomain) ;
```

Candidate A for owner review only:

```ebnf
CandidateDirectCall   = Identifier,
                        "(",
                        [ CandidateArgumentList ],
                        ")" ;

CandidateArgumentList = ParameterReference,
                        { ",", ParameterReference } ;
```

Candidate A uses a bare function identifier and limits arguments to parameter references. This is the narrowest proposal already discussed in the bounded source contract. It is not recovered or accepted syntax.

**Owner decisions required:**
- choose conventional parenthesized call, explicit `call` keyword, or another form;
- allow or reject zero arguments;
- allow or reject trailing commas;
- choose parameter-reference-only arguments or nested direct-call results;
- choose bare identifier only or qualified names;
- specify argument evaluation order if the expression domain can contain effects;
- define callee resolution and exact arity/type behavior;
- decide forward references and recursion independently.

### 4.5 Visibility and declaration ordering

The P1-01 semantic proposal keeps functions internal to one compilation unit. This draft therefore proposes no source visibility modifier in the positive subset:

```ebnf
P1FunctionDeclaration = "function",
                        Identifier,
                        ParameterClause,
                        ResultTypeClause,
                        FunctionBody ;
```

The archive mentions `public`, but does not establish a complete visibility/declaration-order grammar. The absence of a modifier in this candidate production is a P1-01 restriction proposal, not a claim that `public` is invalid in the full language.

**Owner decisions required:**
- confirm that all P1-01 functions are internal and modifiers are rejected;
- choose whole-file declaration collection or declaration-before-use;
- if forward calls are allowed, define the collection/resolution phase boundary;
- decide recursion separately; if excluded, require call-graph cycle detection;
- define duplicate function and duplicate parameter behavior.

## 5. Lexical contract — decision inventory

No lexical contract is currently accepted. The following table is the required minimum for a normative grammar.

| Area | Candidate / evidence | Required owner decision | Current status |
|---|---|---|---|
| Source encoding | UTF-8 is a candidate, not accepted | UTF-8 only? malformed sequence behavior? | Open |
| BOM | SourceFile preserves original bytes; no language policy | Accept, strip for lexing, or reject BOM; preserve byte offsets | Open |
| Newlines | LF indexing exists in infrastructure; CRLF works via LF; standalone CR is not indexed | LF, CRLF and CR acceptance and line accounting | Open |
| Coordinates | SourceSpan uses half-open byte ranges | Byte offsets as canonical coordinates; display-column mapping separately? | Open |
| Tabs | No tab-stop contract | Tab handling for diagnostics/display columns | Open |
| Identifiers | No complete lexical production | Start/continue characters, Unicode policy, normalization, case sensitivity | Open |
| Keywords | Candidate tokens include `function`, `returns`, `return` | Exact reserved-keyword set and contextual-keyword policy | Open |
| Type names | `Type` appears in examples | Identifier category, built-in names, namespace/case rules | Open |
| Whitespace | No complete trivia rules | Whitespace characters and token separation | Open |
| Comments | No complete lexical rules recovered | Line/block comments, nesting, termination and doc comments | Open |
| Integer/float literals | Excluded from P1-01 return operands | Full-language literal grammar remains deferred; reject in P1-01 | Proposed exclusion |
| String/char literals | Excluded | Reject in P1-01; full grammar deferred | Proposed exclusion |
| Punctuation | `(){}:,;` are candidate terminals | Exact token inventory and statement separator policy | Open |
| Operators | Excluded from P1-01 | Reject outside explicitly admitted constructs | Proposed exclusion |
| Tokenization | Maximal munch appears in Draft guidance | Approve token priority and keyword/identifier interaction | Open |
| Invalid characters | No accepted recovery policy | Lexical error code, span and recovery behavior | Open |
| EOF | No accepted policy | Unterminated construct and final-token behavior | Open |

### 5.1 Source-coordinate recommendation

Keep original source bytes unchanged and use byte offsets as canonical spans. If accepted, derive user-facing line/column positions through a separate mapping layer. Do not silently normalize newlines or strip BOM bytes in a way that changes source-span provenance. This is a recommended architecture, not an accepted language policy.

### 5.2 P1-01 lexical exclusion strategy

Until the complete language lexer is specified, the P1-01 grammar should explicitly reject unsupported token families rather than accidentally admitting them through a permissive catch-all:
- numeric/string/character literals;
- arithmetic, comparison, logical and assignment operators;
- member access, indexing and qualification;
- generic delimiters and generic arguments;
- attributes, macros, decorators and interpolation;
- comments only if their lexical policy is approved; otherwise comments remain a blocker, not silently ignored trivia.

## 6. Semantic contract tied to grammar

A parser accepting the candidate shape is not sufficient. The following semantic checks are required for a conforming P1-01 source unit.

### 6.1 Declaration collection and identity

Candidate model:
1. collect all eligible top-level function declarations;
2. reject duplicate function names if overloading remains excluded;
3. create a stable declaration identity for each function and parameter;
4. create one parameter scope per function;
5. resolve each parameter reference only within its owning function;
6. resolve each callee only in the compilation-unit function registry;
7. bind references to declaration identities before type checking/lowering.

Whether whole-file collection and forward calls are accepted remains GA-07 Open.

### 6.2 Type checking

- Each parameter has an explicit type annotation.
- Each function has an explicit result type annotation.
- Call argument count equals callee parameter count.
- Each argument type exactly matches the corresponding parameter type.
- Return operand type exactly matches the function result type.
- No implicit conversion, coercion or overload ranking.
- ICP-1 Option A direction is accepted, but GA-05 detailed source Type identity/value/alias/transfer contract remains blocking. Do not substitute LLVM i64 for the normative source-level type contract.

### 6.3 Calls, effects and termination

If recursion is excluded while forward references are allowed, the resolved direct-call graph must be checked for cycles (self, mutual and longer cycles). A single return statement does not prove that a callee returns normally. The owner must either approve a source effect profile that excludes divergence, panic, throw, unwind, cancellation and hidden cleanup/Drop obligations, or the receiving IR/CFG/verifier must represent those effects.

Argument-only Smart Passing does not establish result/return transfer semantics. SP-031 remains open; grammar approval cannot settle this ABI boundary.

### 6.4 Exclusions

P1-01 rejects, unless later explicitly added:
- generic declarations and generic calls;
- methods, trait members, closures, function values and indirect calls;
- overloads, imports, modules and external declarations;
- local variables and assignments;
- literals, operators, casts and compound expressions;
- control-flow constructs and multiple statements;
- async, await, spawn and suspension;
- exceptions, panic, defer and cleanup-bearing constructs;
- aggregate, pointer, reference and ownership-bearing types;
- Unit/Void/Never result types until their contract is approved.

## 7. Diagnostics and recovery contract

The current diagnostic proposals are not an accepted source authority. Before implementation, the owner must approve:
- stable diagnostic code namespace and versioning;
- severity taxonomy;
- primary span and secondary-label rules;
- source coordinate unit and line/column presentation;
- lexical, parse, resolution and type diagnostic categories;
- deterministic precedence when errors overlap;
- recovery synchronization points and whether partial ASTs are retained;
- behavior after malformed UTF-8, unterminated comments or malformed delimiters;
- CLI rendering and machine-readable output boundaries.

Candidate P1-01 diagnostic families (names only; codes not assigned):
- invalid character / malformed token;
- expected declaration keyword or identifier;
- malformed parameter list / missing type annotation;
- missing result annotation;
- malformed function body / missing return;
- invalid return operand;
- unresolved function / unresolved parameter;
- duplicate function / duplicate parameter;
- call arity mismatch / argument type mismatch;
- return type mismatch;
- recursive call cycle (if recursion is excluded);
- unsupported construct in P1-01.

No numeric diagnostic code is allocated here.

## 8. Required conformance matrix (source fixtures blocked)

The following fixture families are test-plan requirements only. They are not source fixtures and do not assert accepted concrete syntax.

| Area | Positive evidence required | Negative evidence required |
|---|---|---|
| Function declaration | One eligible declaration | Missing name, malformed parameters, unsupported modifier |
| Parameters | Zero/one/multiple cases per approved policy | Duplicate name, missing type, malformed separator |
| Result type | Explicit approved result type | Missing/malformed type |
| Body/return | Exactly one permitted return | Empty body, missing return, extra statement |
| Parameter reference | Reference resolves in own function | Unknown name or reference outside scope |
| Direct call | Approved call syntax and exact signature | Unknown callee, non-function callee, wrong arity/type |
| Declaration order | Approved forward-call behavior | Use-before-declaration if prohibited |
| Recursion | Approved acyclic/cyclic behavior | Self, mutual and longer cycle if prohibited |
| Lexing | Every approved token boundary | Invalid character, malformed encoding, unterminated trivia |
| Coordinates | Exact byte spans for all tokens/errors | CRLF/BOM/multibyte/tab edge cases |

Fixtures must be authored only after the owner approves concrete syntax and the lexical contract. Then run them through lexer, parser, resolver, type checker and diagnostic conformance layers.

## 9. Canonical decision traceability

| Draft clause | Gate A owner decision | Gate B dependency families | Closure requirement |
|---|---|---|---|
| Unit/declaration boundary | GA-01, GA-02 | IR/LOWER | One source unit and object-only boundary |
| Function header/modifiers | GA-03, GA-15 | TYPE, ABI, LOWER | Concrete declaration grammar and internal linkage |
| Parameters/types | GA-04, GA-05 | TYPE, ABI, SP | Source type identity and parameter mapping |
| Direct calls | GA-06, GA-07, GA-08, GA-14 | IR, CFG, TYPE, ABI, SP, LOWER | Call syntax, lookup, cycles, effects and transfer |
| Return/body | GA-09, GA-10, GA-13 | IR, CFG, TYPE, ABI, LOWER | Return semantics and normal/exceptional exit model |
| Locals/expressions | GA-11, GA-12 | IR, TYPE, PLACE, LOWER | Explicit exclusion or separately approved extension |
| Diagnostics | GA-16 | LOWER / verifier conformance | Codes, spans, recovery and precedence |
| Lexical/source coordinates | GA-16 plus cross-cutting source contract | Frontend diagnostics / source provenance | Encoding, newline, BOM, offsets, trivia and tokenization |

This is a traceability map, not a second decision register. The canonical Gate A register remains authoritative.

## 10. Approval checklist and sequence

No implementation begins until these steps are complete:

1. **Authority-path decision:** owner chooses Path A recovery or Path B new bounded authority.
2. **Scope decision:** owner approves the P1-01 exclusions and one-file/object-only boundary.
3. **Grammar decisions:** owner resolves all seven concrete production areas.
4. **Lexical decisions:** owner resolves the entire minimum lexical table.
5. **Type decision:** GA-05 source scalar inventory and source-to-ABI mapping are closed.
6. **Semantic decisions:** name resolution, declaration order, recursion, call arguments, return/effects and termination are closed.
7. **Diagnostics:** diagnostic authority and recovery contract are approved.
8. **Gate B closure:** minimal IR/CFG/type/ABI/verifier dependencies are reconciled, including result/return transfer.
9. **Normative promotion:** create a separately versioned normative specification with explicit owner approval and changelog.
10. **Conformance fixtures:** add positive/negative source fixtures and expected diagnostics.
11. **Implementation authorization:** only then authorize Lexer/Parser and the source-to-IR pipeline.

## 11. Open-decision summary

| Decision cluster | Status |
|---|---|
| Path A vs Path B | Unselected |
| Seven concrete grammar productions | No complete production approved |
| Lexical contract | Open |
| Source encoding / coordinate policy | Open |
| GA-05 detailed source type contract | Open / blocking |
| Call syntax and argument domain | Open |
| Forward references / recursion | Open |
| Effects / termination / cleanup | Open |
| Diagnostics authority | Unverified / open |
| Gate B minimal IR/CFG/type/ABI/verifier | Open |
| Lexer/Parser implementation | Not authorized |

## 12. Owner decision review aid

The [P1-01 Gate A Owner Decision Sheet](Cyrastra_P1_01_Gate_A_Owner_Decision_Sheet_2026-12-22.md) lists the unresolved owner choices, non-binding engineering recommendations and consequences for grammar, AST/frontend, diagnostics and Gate B. It is not a second decision register; record actual decisions only in the canonical [Gate A Source Subset Owner Decision Proposal](Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md).

No option is selected by this link or by the recommendations in the sheet. This grammar draft remains Draft / Proposed and non-normative; Path B remains unselected, ICP-1 Option A profile direction is accepted, GA-05 detailed contract remains blocking, and implementation remains unauthorized.

## 13. Changelog

- **2026-12-22:** Linked the consolidated owner decision sheet; no owner decision was recorded. Initial 0.1-draft approval package assembled from existing evidence and proposals. No source rule, token policy, type, diagnostic code, Path B selection or implementation authorization is accepted by this document.


## 12. ICP-1 reconciliation — 2026-12-22

This draft predates the ICP-1 owner decision. Any statement that the initial profile direction or Int64 candidate is wholly unselected is historical and superseded by the accepted Option A direction. Path B remains unselected as the AUTH-01 authority route; the accepted ICP-1 profile direction does not itself approve this grammar draft. Exact lexical rules and seven concrete grammar productions remain unapproved, GA-05 detailed contract remains Open, and Gate A remains Open. This document remains non-normative and does not authorize Lexer/Parser implementation.
