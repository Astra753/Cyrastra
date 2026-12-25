# Cyrastra P1-01 Grammar Candidate — Consistency Audit

**Document ID:** CYR-P1-01-GRAMMAR-AUDIT  
**Version:** 0.1.0  
**Status:** Audit findings and proposed corrections; no grammar clause approved  
**Target:** `Cyrastra_P1_01_Grammar_Candidate_v0.1.0.md`  
**Authority:** CYR-SPEC-P1-01 v0.1.0  
**Created:** 2026-12-24  
**Gate:** A Open

## 1. Executive result

The current EBNF is a useful bounded candidate, but it is not internally closed enough to serve as an implementation grammar. The audit found one structural inconsistency with direct consequences for the positive subset, plus several unresolved semantic/lexical edges.

No parser implementation is authorized by this audit.

## 2. Findings

### GR-AUD-001 — Empty parameter lists conflict with the admitted return-expression domain

**Severity:** Blocking candidate inconsistency  
**Evidence:** The candidate grammar permits an empty `ParameterList`, while a function body must return either a parameter reference or a direct call. It also permits empty direct-call argument lists.

Under the candidate's own semantic rules:
- integer literals and other terminal value expressions are excluded;
- every function must return one parameter reference or direct-call result;
- recursion/call-graph cycles are proposed to be rejected;
- no other terminal value producer is admitted.

A zero-parameter function therefore has no parameter reference it can return. If it returns another zero-argument call, a finite acyclic call graph eventually reaches a zero-parameter function with no valid return operand. The grammar admits syntactic forms that cannot form a valid program under the proposed semantic profile.

**Proposed correction (not approved):**
- require at least one parameter in every function declaration;
- require at least one argument in every direct call;
- alternatively, add an explicitly approved terminal expression/value producer, which would expand GA-05/GA-06/GA-09/GA-12 and the IR slice.

The smallest correction consistent with the existing profile is non-empty parameter and argument lists.

### GR-AUD-002 — Function and parameter name resolution is context-sensitive but not specified

**Severity:** Blocking semantic detail  
**Evidence:** `Identifier` is used both for a direct-call target and for a parameter reference. The candidate requires unique function names and unique parameter names, but does not state whether function names and parameter names share a namespace or separate namespaces.

**Required decision:** specify lookup category by syntactic position and whether a parameter may shadow a function name. At minimum:
- direct-call callee lookup resolves only in the compilation-unit function namespace;
- return operand/argument lookup resolves only in the current function's parameter namespace;
- cross-namespace same-spelling policy must be explicit;
- a parameter reference must never be accepted as a call target merely because the token text matches.

Map to GA-14 and GA-06.

### GR-AUD-003 — Forward declarations and whole-file collection remain unresolved

**Severity:** Blocking semantic detail  
The candidate says declarations are collected before body binding, allowing forward calls, but its own §6 lists forward references as unresolved. The canonical register marks GA-07 Open.

**Required correction:** keep whole-file collection and forward calls Proposed only. Once the owner decides, make the candidate's semantic section and unresolved list agree.

### GR-AUD-004 — Acyclic call graph does not establish normal return or absence of effects

**Severity:** Blocking call/IR contract  
An acyclic call graph prevents recursive cycles but does not prove that a callee terminates normally, does not panic/unwind, or has no external effects. A direct-call result may therefore require call-effect and termination semantics independent of GA-05's no-Drop/no-ownership premise.

**Required correction:** GA-08 cycle policy and GA-09/GA-13 return policy must not claim normal return from acyclicity. Gate B must represent or explicitly exclude divergence and exceptional exits with an approved contract and verifier evidence.

### GR-AUD-005 — Lexical completeness is not yet defined

**Severity:** Blocking lexer conformance detail  
The candidate gives an identifier shape, keywords, whitespace and punctuation but does not fully specify:
- whether a leading BOM is accepted;
- newline normalization and treatment of CRLF;
- whether non-ASCII bytes/code points are rejected or may occur in whitespace;
- invalid UTF-8 handling;
- end-of-file behavior and token boundary rules;
- whether keywords are reserved in every identifier context;
- exact lexical diagnostic behavior.

These need not all be full-language decisions, but the P1-01 lexer must define deterministic behavior for them.

### GR-AUD-006 — Comment exclusion requires an unambiguous rejection rule

**Severity:** Blocking lexical detail  
“Comments not admitted” is insufficient if the lexer has no rule for comment introducers. The candidate must list recognized comment opener sequences as invalid tokens, or state that all characters not in the token inventory are rejected at the first offending source position. The chosen rule must not accidentally tokenize a comment prefix as another token sequence.

### GR-AUD-007 — Empty source files are syntactically accepted

**Severity:** Non-blocking profile choice  
`SourceFile = { FunctionDeclaration }` accepts an empty file. The owner must decide whether empty source units are valid, invalid with a diagnostic, or useful only as a syntax-level empty unit but invalid at semantic validation.

### GR-AUD-008 — Function result and argument constraints must agree

**Severity:** Blocking semantic detail  
The grammar permits any identifier as a parameter reference and any identifier as a call target. It does not encode arity/type equality, nor should EBNF alone be expected to. The semantic contract must define:
- exact arity;
- exact canonical source Type identity;
- all declarations collected before call validation if forward calls are accepted;
- return operand type equals the declared result type;
- argument evaluation order and call-effect ordering.

These are GA-05/06/07/09/14 and Gate B IR/call-contract dependencies.

## 3. Proposed corrected grammar fragment

This is a candidate correction only, not approved syntax:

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

This revision removes empty parameter and argument lists. It does not solve the namespace, forward-reference, effects, lexical-edge or diagnostic questions above. If the owner wants zero-parameter functions, a terminal value expression must be approved before those optional productions can be restored.

## 4. Required follow-up before Gate A closure

1. Record owner decisions for GA-05 and GA-06…GA-16 in the canonical register.
2. Resolve GR-AUD-001 and GR-AUD-002.
3. Align the grammar's semantic section with the canonical status of GA-07.
4. Define deterministic lexical behavior for malformed/unsupported input.
5. Specify exact call/return typing, evaluation order and effects.
6. Produce positive/negative fixtures only after grammar clauses are approved.
7. Update CYR-SPEC-P1-01 with a new version after owner approval.

## 5. Changelog

- **0.1.0 — 2026-12-24:** Initial consistency audit of the proposed P1-01 EBNF. Identifies an empty-parameter/acyclic-call inconsistency and unresolved name, declaration, effect and lexical rules. No clause approved.
## 6. Follow-up — candidate status reconciliation, 2026-12-24

The initial audit finding GR-AUD-003 identified a mismatch between the candidate's declarative whole-file collection/forward-call statement and its unresolved list. [Grammar Candidate v0.1.1](Cyrastra_P1_01_Grammar_Candidate_v0.1.1.md) now explicitly marks GA-07 as Open and the forward-call behavior as a proposal only. The same clarification covers GA-06/08/09/13 and makes rejection families conditional on owner approval.

This resolves the document-status ambiguity, not the underlying owner decisions. GR-AUD-001 (empty parameter/argument lists), GR-AUD-002 (namespace/lookup), GR-AUD-004 (effects/normal return), GR-AUD-005 (lexical completeness), GR-AUD-006 (comment rejection), and GR-AUD-007 (empty source file) remain open. No grammar clause is approved and no Lexer/Parser implementation is authorized.


## 7. Current semantic-decision reconciliation — 2026-12-25

The findings in §§2–6 are retained as historical audit evidence. The following owner-authorized semantic dispositions now resolve the corresponding candidate-level findings:

- **GR-AUD-001 (empty lists):** resolved semantically by CYR-DEC-GA-CALL-RETURN-001, which requires at least one parameter per function and exact non-empty argument lists. The grammar candidate v0.1.2 reflects non-empty productions, but the grammar itself remains Proposed and is not approved.
- **GR-AUD-003 (forward calls):** GA-07 is Accepted within ICP-1; complete same-unit declaration collection precedes body/call resolution, and forward calls are permitted.
- **GR-AUD-004 (effects/normal return):** GA-08/GA-13 are Accepted within ICP-1 under CYR-DEC-GA-CALL-RETURN-001. Acyclicity alone is insufficient; compositional, complete, current, snapshot-bound evidence is required and fails closed.
- **GR-AUD-008 (call/result constraints):** GA-06/GA-09 are Accepted within ICP-1 under the call/return decision; exact arity/type and return provenance are required.
- GA-10/11/12 are Accepted within ICP-1 under CYR-DEC-GA-EXPR-BOUNDARY-001: Int64-only results, no source local declarations/storage, and the closed ParameterReference/DirectCallResult context map.

GR-AUD-002 (GA-14 namespace/lookup), GR-AUD-005/006 (lexical completeness/comment rejection), and GR-AUD-007 (empty source unit) remain Open. Concrete grammar remains Proposed. No lexer/parser implementation is authorized; Gate A/B remain Open.
