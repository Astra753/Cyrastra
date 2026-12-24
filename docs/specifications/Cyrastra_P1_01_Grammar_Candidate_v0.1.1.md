# Cyrastra P1-01 Grammar Candidate

**Document ID:** CYR-P1-01-GRAMMAR-CANDIDATE  
**Version:** 0.1.1  
**Status:** Proposed — review candidate only; not normative; clarifies decision status and supersedes v0.1.0  
**Authority parent:** CYR-SPEC-P1-01 v0.1.0  
**Created:** 2026-12-24  
**Supersedes:** v0.1.0 (historical candidate retained)  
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

**Every item in this section is a proposal only.** The numbered list describes a coherent candidate profile, not currently binding compiler behavior. The canonical Gate A register remains authoritative; the current states below must not be inferred as Accepted merely because the candidate is written in declarative form.

1. Candidate: each function has a unique name within the source file (GA-14; owner disposition and exact lookup rules remain open).
2. Candidate: each parameter name is unique within its function (GA-14; owner disposition and exact lookup rules remain open).
3. Candidate: collect function declarations before body binding and permit forward calls (GA-07 is Open; this behavior is not approved).
4. Candidate: reject every cycle in the resolved direct-call graph, including direct and mutual recursion (GA-08 is Proposed; this behavior is not approved).
5. Candidate: permit only parameter references as direct-call arguments and reject nested calls as arguments (GA-06 is Proposed/Open; this behavior is not approved).
6. Candidate: a return operand is either a parameter reference or a direct-call result (GA-09 is Proposed; this behavior is not approved).
7. Candidate: each function has exactly one return and no other statements (GA-09/GA-13 are Proposed/Open; this behavior is not approved).
8. Candidate spelling: `Int64`; the detailed source Type identity, value domain, representation and alias contract remain Open under GA-05. The spelling in this EBNF is not approval.
9. Candidate: all functions are internal to the compilation unit, with no exported/public declarations (GA-15 remains subject to its canonical owner disposition).
10. Candidate exclusions: no local declarations, operators, literals, branches, loops, exceptions, closures, methods, generics, traits, async, FFI, imports or cross-file references (the exact scope remains governed by GA-01…GA-16).

Acyclicity alone does not establish normal return. Even if GA-08 is later accepted, the source/type/effect contract must separately prove or explicitly represent callee divergence, exceptional exits, cleanup and Drop obligations. A no-Drop premise is not a normal-return proof.

## 5. Conditional rejection requirements

The following are candidate rejection families, **not yet normative compiler requirements**. They become conformance requirements only if the corresponding owner decisions are approved, exact clauses are published in a new CYR-SPEC-P1-01 version, and Gate A closes:

- malformed declarations, parameter lists, type annotations or blocks, under an approved grammar;
- duplicate function or parameter names, under approved namespace and uniqueness rules;
- unknown identifiers and unresolved call targets, under approved name-resolution rules;
- wrong call arity or non-identical argument/result types, under approved call/type contracts;
- non-parameter call arguments, only if the parameter-reference-only GA-06 option is approved;
- more than one statement or a missing return, only if the one-return GA-09/GA-13 profile is approved;
- unsupported type names, aliases, literals, operators and control-flow constructs, under the approved profile inventory;
- recursion or any cycle in the resolved call graph, only if GA-08 cycle prohibition is approved;
- comments and lexical forms outside the candidate token inventory, under an approved lexical contract.

Diagnostic codes, source-coordinate units, recovery synchronization and error precedence remain Open under GA-16 and the diagnostics authority work. No implementation may treat this list as an authorization or as a substitute for the canonical decision register.

## 6. Deliberately unresolved

This candidate does not decide:
- whether the proposed ASCII identifier policy is acceptable;
- whether an empty parameter list is valid;
- whether zero-argument direct calls are valid;
- exact duplicate-name and lookup diagnostic precedence;
- whether forward references are permitted (GA-07 remains Open);
- whether recursion is excluded (GA-08 remains Proposed/Open);
- whether call arguments are parameter-reference-only (GA-06 remains Proposed/Open);
- whether the one-return body profile is accepted (GA-09/GA-13 remain Proposed/Open);
- the detailed Int64 source type contract (GA-05 remains Open / blocking);
- exact source spans, comments, Unicode, newline normalization or recovery rules;
- whether an empty source file is valid (GR-AUD-007).

**Known grammar/profile tension:** the EBNF in §2 currently permits empty parameter lists and zero-argument calls, while the proposed return-expression inventory has no terminal literal/constant producer. GR-AUD-001 records this inconsistency. The non-empty-list correction in the Grammar Consistency Audit is only a proposal; neither it nor the alternative of adding a terminal value producer is selected.

These are not implementation defaults. Their canonical status remains in GA-01…GA-16 and the parent specification. The presence of candidate productions or rejection examples does not change those statuses.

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

- **0.1.1 — 2026-12-24:** Clarifies that semantic restrictions and rejection families are conditional proposals, explicitly aligns GA-06/07/08/09/13 with their open canonical status, and records the empty-list consistency issue. No owner decision or grammar clause approved.
- **0.1.0 — 2026-12-24:** Initial bounded EBNF and lexical/semantic candidate following owner selection of Path B. No clause approved.
