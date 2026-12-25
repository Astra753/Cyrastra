# Cyrastra P1-01 Grammar Candidate

**Document ID:** CYR-P1-01-GRAMMAR-CANDIDATE  
**Version:** 0.1.6  
**Status:** Superseded historical candidate; accepted ICP-1 grammar is CYR-P1-01-CONCRETE-GRAMMAR v0.1.0; this file is non-normative  
**Authority parent:** CYR-SPEC-P1-01 v0.12.0  
**Created:** 2026-12-24  
**Supersedes:** v0.1.0 (historical candidate retained)  
**Gate:** A Open

## 1. Purpose

This document turns the Path B decision into a concrete, deliberately narrow grammar candidate for review. It is a new design proposal, not recovered historical grammar. No lexer/parser implementation or positive source fixture is authorized until the owner approves the relevant grammar and semantic decisions and Gate A closes.

The candidate is intentionally restricted to the proposed P1-01 vertical slice: ordinary functions, one candidate scalar type, parameter references, direct calls and a single return.

## 2. Candidate grammar (EBNF)

The EBNF below records the former candidate and is retained for decision provenance. It is superseded by the accepted grammar in [CYR-P1-01 Concrete Grammar v0.1.0](Cyrastra_P1_01_Concrete_Grammar_v0.1.0.md), approved by CYR-DEC-P1-01-GRAMMAR-001.

```ebnf
SourceFile        = { FunctionDeclaration } ;

FunctionDeclaration
                  = "function" , Identifier , "(" , ParameterList , ")" ,
                    "returns" , Type , Block ;

ParameterList     = Parameter , { "," , Parameter } ;

Parameter         = Identifier , ":" , Type ;

Block             = "{" , ReturnStatement , "}" ;

ReturnStatement   = "return" , ReturnOperand ;

ReturnOperand     = ParameterReference | DirectCall ;

DirectCall        = Identifier , "(" , ArgumentList , ")" ;

ArgumentList      = Argument , { "," , Argument } ;

Argument          = ParameterReference ;

ParameterReference
                  = Identifier ;

Type              = "Int64" ;
```

This candidate has no semicolon terminator because the admitted block contains exactly one return statement and the closing brace terminates it. This is a P1-01 restriction, not a decision about statement termination in the full language.

## 3. Candidate lexical profile

The following lexical clauses are Accepted within ICP-1 by CYR-DEC-P1-01-LEX-001. Their scope is limited to ICP-1; full-language UTF-8/Unicode behavior and user-facing coordinate presentation remain Open.

| Item | Accepted ICP-1 lexical rule | Status |
|---|---|---|
| Identifier | ASCII byte pattern `[A-Za-z_][A-Za-z0-9_]*`; exact, case-sensitive equality | Accepted within ICP-1 |
| Keyword matching | Exact full-token match after maximal identifier scan; case-sensitive | Accepted within ICP-1 |
| Reserved words | Exactly `function`, `returns`, `return`, `Int64` | Accepted within ICP-1 |
| Whitespace | ASCII space, HT, LF and CRLF; standalone CR and other controls rejected | Accepted within ICP-1 |
| Comments | No comment forms; introducers rejected as unsupported input | Accepted within ICP-1 |
| Punctuation | Exactly `(`, `)`, `{`, `}`, `,`, `:`; no semicolon | Accepted within ICP-1 |
| Integer literals | Not admitted; unsupported input | Accepted within ICP-1 |
| Operators | Not admitted; unsupported input | Accepted within ICP-1 |
| String/character literals | Not admitted; unsupported input | Accepted within ICP-1 |

Additional accepted lexical details: source bytes are ASCII-only; bytes `0x80–0xFF`, including BOM, are rejected without normalization; LF and CRLF are accepted, standalone CR is rejected; canonical spans remain half-open byte ranges; first unsupported byte produces a one-byte lexical error and terminates lexing without parser invocation; EOF is implicit with `[N,N)`. Tab display width, display-coordinate conversion, parser recovery and empty-unit validity remain Open. The ASCII identifier restriction is a bounded-profile choice only. It does not define the full language's Unicode identifier policy.

## 4. Candidate semantic restrictions

The following bounded semantic decisions are now Accepted within ICP-1/P1-01 and are reflected here as constraints. The parser productions below were accepted in revised form by CYR-DEC-P1-01-GRAMMAR-001 and are now published in the separate concrete grammar authority. This candidate remains historical/non-normative.

1. GA-06 Accepted by CYR-DEC-GA-CALL-RETURN-001: only direct same-unit calls with exact arity/type; arguments are resolved ParameterReferences in positional order; nested calls in argument positions are rejected.
2. GA-07 Accepted: collect all function declarations in the source unit before body/call resolution; forward calls to later declarations in the same unit are permitted.
3. GA-08 Accepted: reject every cycle in the complete resolved same-unit call graph; recursion is excluded.
4. GA-09 Accepted: every function has exactly one return as its only executable body operation; its operand is a same-function ParameterReference or one admitted DirectCallResult; no fallthrough; every function has at least one parameter.
5. GA-10 Accepted by CYR-DEC-GA-EXPR-BOUNDARY-001: every function has an explicit exact canonical Int64 result; Unit/Void/Never/inferred/omitted results are excluded.
6. GA-11 Accepted: no source local declarations or source local storage. Backend-only temporaries/spills remain permitted when unobservable and semantics-preserving.
7. GA-12 Accepted: ParameterReference is permitted only as a call argument or sole return operand; DirectCallResult only as sole return operand; all other value-expression families are excluded.
8. GA-13 Accepted by CYR-DEC-GA-CALL-RETURN-001: empty source-effect set and compositional, snapshot-bound normal-return evidence; missing/unknown/stale/foreign/contradictory evidence fails closed.
9. D05 remains Accepted: only parameter/result annotations with exact canonical Int64; value node kinds remain ParameterReference and DirectCallResult.
10. GA-14/15 and the minimum GA-16 diagnostic contract are Accepted within ICP-1 by CYR-DEC-GA14-GA15-GA16-001. Concrete identifier tokenization/repertoire, SymbolId schema, backend linkage/mangling, public diagnostic code allocation, localization, grammar-dependent recovery and cycle grouping remain Open.
11. GA-01/02/03/04 are Accepted within ICP-1 by CYR-DEC-GA01-GA04-001: object-only Windows x86-64 MSVC/COFF milestone; one physical source file per compilation unit; ordinary free functions only; explicit parameter/result annotations and exact canonical type identity.

The non-empty parameter/argument requirement resolves the zero-parameter terminal-producer contradiction without admitting literals. It is an ICP-1 restriction only; zero-argument functions remain possible future-language work with a separately approved terminal producer or return model.

Acyclicity alone is not used as a normal-return proof. Every direct-call result requires a current accepted callee summary, and the complete call graph/effect evidence must be snapshot-bound and fail-closed. Independent D09 Place/Cleanup proofs remain mandatory.

## 5. Conditional rejection requirements

The following are candidate rejection families, **not yet normative compiler requirements**. They become conformance requirements only if the corresponding owner decisions are approved, exact clauses are published in a new CYR-SPEC-P1-01 version, and Gate A closes:

- malformed declarations, parameter lists, type annotations or blocks, under an approved grammar;
- duplicate function or parameter names, as required by accepted GA-14;
- unknown identifiers and unresolved call targets, as required by accepted GA-14;
- wrong call arity or non-identical argument/result types, under approved call/type contracts;
- non-parameter call arguments, only if the parameter-reference-only GA-06 option is approved;
- more than one statement or a missing return, only if the one-return GA-09/GA-13 profile is approved;
- unsupported type names, aliases, literals, operators and control-flow constructs, under the approved profile inventory;
- recursion or any cycle in the resolved call graph, as required by accepted GA-08;
- comments and lexical forms outside the candidate token inventory, only after the lexical contract is approved.

Minimum GA-16 behavior is accepted: structured snapshot-bound diagnostics, deterministic ordering, half-open UTF-8 byte spans, Error-only severity, invalid/recovery isolation and no COFF object after frontend errors or failed required proofs. Public diagnostic codes, localization, external coordinate conversion, grammar-dependent recovery synchronization/budgets, cycle grouping/primary-edge policy and independent-error precedence remain Open. No implementation may treat this candidate grammar as approved.

## 6. Deliberately unresolved

This candidate does not decide:
- the exact concrete grammar, tokenization, punctuation, statement syntax or recovery behavior;
- full-language semantics for executable startup/runtime, multi-file modules/imports, generics/methods/closures/async, or type inference/conversions excluded from ICP-1;
- whether an empty source file is valid (GR-AUD-007);
- concrete identifier tokenization/repertoire and source encoding/Unicode lexical policy;
- concrete SymbolId schema/allocation/serialization and cross-revision identity behavior beyond snapshot-local scope;
- backend LLVM/COFF linkage mapping, mangling and object symbol emission policy;
- final public diagnostic code allocation, localization, invalid-encoding/display-coordinate conversion, grammar-dependent recovery and cycle grouping/primary-edge precedence;
- complete D09 Place/Cleanup proof schemas, coverage, validators and issuance;
- concrete D11 source/IR Type ID schemas/mapping entries and D12 ABI/Smart Passing route;
- Gate B CFG/effect/IR/VLU schemas or implementation authorization.

The candidate's non-empty parameter and argument productions reflect the accepted semantic restriction, but the grammar itself remains Proposed. GA-01…GA-16 semantic/profile decisions are now accepted within ICP-1 as bounded by their decision records; this does not approve any concrete production or lexical rule. The accepted semantic decisions do not make this file normative or authorize Lexer/Parser implementation.

## 7. Decision mapping

| Candidate area | Canonical decision |
|---|---|
| Function and source-unit scope | GA-01…GA-04 |
| Int64 spelling/identity/value contract | GA-05 |
| Direct-call and argument grammar/domain | GA-06 |
| Whole-file declaration collection | GA-07 |
| Recursion/cycle rejection | GA-08 |
| Return form | GA-09 |
| Unit/void/never exclusion | GA-10 |
| Local declarations | GA-11 |
| Operators and literals | GA-12 |
| Straight-line body | GA-13 |
| Name resolution | GA-14 |
| Visibility/linkage | GA-15 |
| Diagnostics/recovery | GA-16 |

## 8. Review and approval protocol

The owner may approve, edit, reject or defer each candidate rule. The canonical GA register must record the decision and the approved specification version. After approval, the grammar must be incorporated into a new CYR-SPEC-P1-01 version, with a changelog and positive/negative fixture plan.

Until then:
- this document remains Proposed;
- the parent specification is CYR-SPEC-P1-01 v0.13.0; accepted parser productions are published in CYR-P1-01-CONCRETE-GRAMMAR v0.1.0;
- Gate A remains Open;
- no conforming lexer/parser is implemented;
- compiler progress remains 1/10 (10%).

## 9. Changelog

- **0.1.6 — 2026-12-25:** Supersedes this candidate after CYR-DEC-P1-01-GRAMMAR-001 accepted the complete ICP-1 parser grammar. Normative productions now reside in CYR-P1-01-CONCRETE-GRAMMAR v0.1.0 and CYR-SPEC-P1-01 v0.13.0. The earlier candidate is retained as provenance; no implementation authorization follows.
- **0.1.5 — 2026-12-25:** Reconciles the candidate with CYR-DEC-P1-01-LEX-001 and CYR-SPEC-P1-01 v0.12.0. Lexical token inventory and bounded byte policy are Accepted within ICP-1; the seven concrete parser productions, parser recovery, display coordinates and empty-unit validity remain Proposed/Open. No Lexer/Parser implementation authorized.
- **0.1.4 — 2026-12-25:** Reconciles the candidate with CYR-DEC-GA01-GA04-001 and CYR-SPEC-P1-01 v0.11.0. GA-01…GA-16 bounded semantic/profile decisions are accepted within ICP-1 under their separate records; concrete grammar/lexical productions and remaining Gate B contracts remain open. No parser implementation authorized.
- **0.1.3 — 2026-12-25:** Reconciles the candidate's semantic status with CYR-DEC-GA14-GA15-GA16-001 and CYR-SPEC-P1-01 v0.10.0. GA-14/15 and minimum GA-16 contracts are Accepted within ICP-1; lexical/identifier productions, concrete grammar, backend symbol mapping and GA-16 subcontracts remain Open/Proposed. No parser implementation authorized.
- **0.1.2 — 2026-12-25:** Reconciles the grammar candidate with accepted CYR-DEC-GA-CALL-RETURN-001 and CYR-DEC-GA-EXPR-BOUNDARY-001. Makes parameter and argument lists non-empty in the candidate EBNF; updates GA-06/07/08/09/10/11/12/13 and D05 semantic status. Concrete grammar/lexical rules remain Proposed; no parser implementation authorized.

- **0.1.1 — 2026-12-24:** Clarifies that semantic restrictions and rejection families are conditional proposals, explicitly aligns GA-06/07/08/09/13 with their open canonical status, and records the empty-list consistency issue. No owner decision or grammar clause approved.
- **0.1.0 — 2026-12-24:** Initial bounded EBNF and lexical/semantic candidate following owner selection of Path B. No clause approved.
