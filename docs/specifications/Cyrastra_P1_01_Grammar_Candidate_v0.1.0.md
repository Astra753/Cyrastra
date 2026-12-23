# Cyrastra P1-01 Grammar Candidate

**Document ID:** CYR-P1-01-GRAMMAR-CANDIDATE  
**Version:** 0.1.0  
**Status:** Proposed — review candidate only; not normative  
**Authority parent:** CYR-SPEC-P1-01 v0.1.0  
**Created:** 2026-12-24  
**Gate:** A Open

## 1. Purpose

This document turns the Path B decision into a concrete, deliberately narrow grammar candidate for review. It is a new design proposal, not recovered historical grammar. No lexer/parser implementation or positive source fixture is authorized until the owner approves the relevant grammar and semantic decisions and Gate A closes.

The candidate is intentionally restricted to the proposed P1-01 vertical slice: ordinary functions, one candidate scalar type, parameter references, direct calls and a single return.

## 2. Candidate grammar (EBNF)

The following productions are Proposed:

```ebnf
SourceFile        = { FunctionDeclaration } ;

FunctionDeclaration
                  = "function" , Identifier , "(" , [ ParameterList ] , ")" ,
                    "returns" , Type , Block ;

ParameterList     = Parameter , { "," , Parameter } ;

Parameter         = Identifier , ":" , Type ;

Block             = "{" , ReturnStatement , "}" ;

ReturnStatement   = "return" , ReturnOperand ;

ReturnOperand     = ParameterReference | DirectCall ;

DirectCall        = Identifier , "(" , [ ArgumentList ] , ")" ;

ArgumentList      = Argument , { "," , Argument } ;

Argument          = ParameterReference ;

ParameterReference
                  = Identifier ;

Type              = "Int64" ;
```

This candidate has no semicolon terminator because the admitted block contains exactly one return statement and the closing brace terminates it. This is a P1-01 restriction, not a decision about statement termination in the full language.

## 3. Candidate lexical profile

All clauses in this section are Proposed:

| Item | Candidate rule |
|---|---|
| Identifier | ASCII letter or underscore, followed by ASCII letters, digits or underscores |
| Keyword matching | Exact, case-sensitive spelling |
| Reserved words | `function`, `returns`, `return`, `Int64` |
| Whitespace | Space, horizontal tab, CR and LF separate tokens and are otherwise insignificant |
| Comments | Not admitted in P1-01; comment introducers are rejected |
| Punctuation | `(`, `)`, `{`, `}`, `,`, `:` |
| Integer literals | Not admitted |
| Operators | Not admitted |
| String/character literals | Not admitted |

The ASCII identifier restriction is a bounded-profile choice only. It does not define the full language's Unicode identifier policy.

## 4. Candidate semantic restrictions

These are Proposed and cross-reference the canonical GA decision register:

1. Each function has a unique name within the source file (GA-14).
2. Each parameter name is unique within its function (GA-14).
3. Function declarations are collected before body binding, allowing forward calls (GA-07).
4. The resolved direct-call graph must be acyclic; direct and mutual recursion are rejected (GA-08).
5. Only parameter references may appear as direct-call arguments; nested calls as arguments are rejected (GA-06).
6. A return operand is either a parameter reference or a direct-call result (GA-09).
7. Each function has exactly one return and no other statements (GA-09/GA-13).
8. The only candidate type is `Int64`; exact canonical type identity is required (GA-05).
9. All functions are internal to the compilation unit; no exported/public declarations (GA-15).
10. No local declarations, operators, literals, branches, loops, exceptions, closures, methods, generics, traits, async, FFI, imports or cross-file references are admitted.

Acyclicity alone does not establish normal return. Before these call forms can be accepted, the source/type/effect contract must prove or explicitly represent callee divergence, exceptional exits, cleanup and Drop obligations.

## 5. Deterministic rejection requirements

A conforming implementation, once authorized, must reject rather than reinterpret:

- malformed declarations, parameter lists, type annotations or blocks;
- duplicate function or parameter names;
- unknown identifiers and unresolved call targets;
- wrong call arity or non-identical argument/result types;
- non-parameter call arguments;
- more than one statement or a missing return;
- unsupported type names, aliases, literals, operators and control-flow constructs;
- recursion or any cycle in the resolved call graph;
- comments and lexical forms outside the candidate token inventory.

Diagnostic codes, source-coordinate units, recovery synchronization and error precedence remain Open under GA-16 and the diagnostics authority work.

## 6. Deliberately unresolved

This candidate does not decide:
- whether the proposed ASCII identifier policy is acceptable;
- whether an empty parameter list is valid;
- whether zero-argument direct calls are valid;
- exact duplicate-name and lookup diagnostic precedence;
- whether forward references are permitted;
- whether recursion is excluded;
- whether call arguments are parameter-reference-only;
- whether one-return bodies are sufficient after callee effects are accounted for;
- the detailed Int64 source type contract;
- exact source spans, comments, Unicode, newline normalization or recovery rules.

These are not implementation defaults. Their canonical status remains in GA-01…GA-16 and the parent specification.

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
- the parent specification remains at v0.1.0;
- Gate A remains Open;
- no conforming lexer/parser is implemented;
- compiler progress remains 1/10 (10%).

## 9. Changelog

- **0.1.0 — 2026-12-24:** Initial bounded EBNF and lexical/semantic candidate following owner selection of Path B. No clause approved.
