# CYR-DEC-P1-01-GRAMMAR-001 — ICP-1 Concrete Grammar and Parse Boundary

**Date:** 2026-12-25  
**Version:** 0.1.0  
**Status:** Accepted within ICP-1/P1-01  
**Branch:** `develop`  
**Authority:** Delegated technical-decision authority. Reconciled against CYR-SPEC-P1-01 v0.12.0, CYR-DEC-P1-01-LEX-001, GA-01…GA-16 decisions, Grammar Candidate v0.1.5, the seven-production closure audit, Conformance Matrix v0.2.17 and Gate A sequencing matrix.

## 1. Decision summary

This decision accepts one complete, deliberately narrow concrete parser grammar for ICP-1. It closes the seven concrete production areas for this profile only. It does not define the full Cyrastra grammar, close Gate A or Gate B, resolve GA-05 D09/D11/D12, or authorize Lexer/Parser implementation.

The accepted lexical terminals and source-byte behavior are exclusively those in CYR-DEC-P1-01-LEX-001 and CYR-SPEC-P1-01 v0.12.0 §5.6.

## 2. Normative ICP-1 EBNF

The grammar below is normative for ICP-1. `EOF` is the implicit zero-width end-of-input event defined by the lexical contract; it has no source spelling.

```ebnf
SourceFile              = FunctionDeclaration , { FunctionDeclaration } , EOF ;

FunctionDeclaration     = "function" , Identifier , "(" , ParameterList , ")" ,
                          "returns" , Type , Block ;

ParameterList           = Parameter , { "," , Parameter } ;

Parameter               = Identifier , ":" , Type ;

Type                    = "Int64" ;

Block                   = "{" , ReturnStatement , "}" ;

ReturnStatement         = "return" , ReturnOperand ;

ReturnOperand           = ParameterReference | DirectCall ;

DirectCall              = Identifier , "(" , ArgumentList , ")" ;

ArgumentList            = Argument , { "," , Argument } ;

Argument                = ParameterReference ;

ParameterReference     = Identifier ;
```

## 3. Production decisions

1. **Compilation unit:** one or more function declarations followed by EOF. An empty source file is lexically valid input but syntactically invalid in ICP-1. This resolves GR-AUD-007.
2. **Function declaration:** exactly the `function` keyword, one Identifier, a non-empty parenthesized parameter list, the `returns` keyword, the exact `Int64` type token and one block. No visibility modifier, attribute, generic parameter, declaration terminator or other modifier is admitted.
3. **Parameter list:** one or more parameters separated by commas. Empty lists and trailing commas are invalid.
4. **Parameter:** one Identifier, colon and exact `Int64` type token. Patterns, defaults and parameter attributes are excluded.
5. **Result annotation:** exactly `returns Int64`; no omitted, inferred, aliased or other result type.
6. **Function body:** exactly one braced ReturnStatement. No local declaration, second statement, block-tail expression or semicolon is admitted.
7. **Return:** exactly `return` followed by one ReturnOperand. No terminator is present; the closing brace ends the sole return.
8. **Direct call:** exactly a bare Identifier followed by a non-empty parenthesized argument list. Qualified, member, generic, indirect and function-value calls are excluded.
9. **Arguments:** one or more ParameterReferences separated by commas. Empty lists, trailing commas, nested calls and all other expression forms are excluded.
10. **Parameter reference:** one Identifier resolved only in the containing function's parameter namespace. A bare identifier in return position is a parameter reference; an identifier followed by a call-opening parenthesis is a DirectCall.
11. **Visibility and ordering:** no source visibility token exists. All functions are internal to the one source unit. Whole-unit declaration collection occurs before reference resolution; forward calls are valid. GA-14 duplicate and namespace rules, GA-08 cycle rejection and GA-06 exact call constraints apply.
12. **Separators:** no semicolon, newline terminator or declaration separator is required. Whitespace is insignificant between tokens under the lexical contract. The closing brace terminates each function declaration.

## 4. Tokenization and grammar interaction

- Reserved words are classified only after maximal identifier scanning. Reserved words cannot be used as function or parameter identifiers.
- `Int64` is the exact type token, not an ordinary Identifier in type position.
- Identifier equality is exact and case-sensitive under GA-14.
- The grammar has no operators, precedence, associativity, literals, comments, attributes, visibility modifiers or generic delimiters.
- The common prefix of ParameterReference and DirectCall is resolved by the following token: a call-opening parenthesis selects DirectCall; otherwise the identifier is a ParameterReference. The grammar admits a call only in return position.
- The parser must consume EOF. Any token remaining after the last complete function declaration is a syntax error.

## 5. Parser failure and publication boundary

- Parsing is fail-fast. The first unexpected token or missing required token produces one structured Error diagnostic and terminates the parse phase.
- For an unexpected present token, the primary span is that token's half-open source byte span. For a required token missing at EOF, the primary span is the zero-width EOF span `[N,N)`.
- No parser recovery, token insertion/deletion, synchronization scan, partial AST publication or downstream semantic pass is performed after a syntax error.
- A syntax-error parse result cannot publish a valid AST/declaration inventory and cannot produce a COFF object.
- Public diagnostic code allocation, message text/localization, rendering, and cross-phase independent-error precedence remain Open under GA-16.

This is a deliberately bounded first-parser policy. It does not prescribe recovery behavior for later language profiles.

## 6. Conformance implications

The accepted grammar establishes parse-level positive/negative outcomes but does not make tests executable. Required blocked scenarios include:
- a one-function parameter-returning source file;
- a same-unit direct-call return, including a forward call to a later declaration;
- empty source rejection at EOF;
- empty parameter/argument lists and trailing commas rejected;
- missing required token at EOF with a zero-width span;
- unexpected trailing token rejected;
- no semicolon/comment/unsupported token admission;
- first syntax error terminates parsing and publishes no partial AST.

Semantic failures such as duplicate declarations, unresolved names, wrong call arity/type and call-graph cycles remain governed by their accepted GA decisions and do not alter the parser grammar.

## 7. Explicit non-decisions

This decision does not close:
- full-language syntax, Unicode identifiers, comments, literals, operators, control flow, declarations or type forms;
- display/editor coordinates, tab expansion or diagnostic rendering;
- public diagnostic codes/localization and independent-error precedence;
- GA-05 function-level Place/Cleanup proof issuance (D09), concrete SourceTypeId/LogicalIRTypeId mapping entries (D11), or ABI/Smart Passing route (D12);
- Gate B CFG/effect/IR/VLU/verifier/ABI/Smart Passing contracts;
- Gate A or Gate B as a whole.

No Lexer/Parser or source-to-object implementation is authorized by this decision. The existing implementation prohibition remains in force until the applicable gates close.

## 8. Status effect

All seven concrete ICP-1 parser production areas are Accepted by this decision. The empty-source question is resolved as invalid. The parser's minimum failure behavior is Accepted as fail-fast/no-recovery/no-partial-AST. Concrete grammar approval is distinct from implementation readiness. Gate A and Gate B remain Open; compiler implementation progress remains 1/10 (10%).
