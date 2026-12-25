# Cyrastra P1-01 Concrete Grammar — ICP-1

**Document ID:** CYR-P1-01-CONCRETE-GRAMMAR  
**Version:** 0.1.0  
**Status:** Accepted within ICP-1/P1-01; not the full Cyrastra grammar  
**Authority:** CYR-SPEC-P1-01 v0.13.0 §§3.4–3.5; CYR-DEC-P1-01-GRAMMAR-001; lexical terminals from CYR-DEC-P1-01-LEX-001  
**Gate state:** Gate A Open; Gate B Open  
**Implementation state:** Lexer/Parser not authorized; compiler progress 1/10 (10%)

## 1. Scope

This document republishes the accepted concrete grammar for the first bounded source profile, ICP-1. It is normative only for that profile. It does not reconstruct historical Cyrastra grammar and does not define the full language.

## 2. EBNF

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

`EOF` is implicit and has no source spelling. At source byte length N it has the zero-width span `[N,N)`.

## 3. Admitted forms and exclusions

- A source file contains one or more ordinary free function declarations.
- Every function has a unique same-unit name, one or more uniquely named parameters, exact `Int64` parameter/result annotations and exactly one return statement.
- The body is exactly `{` ReturnStatement `}`. No semicolon or other statement follows the return.
- The return operand is either a same-function parameter reference or one direct call.
- A direct call uses a bare same-unit function identifier and a non-empty argument list of caller parameter references. Argument order is positional.
- Parameter and argument lists use commas, have no trailing comma and cannot be empty.
- No visibility modifier, attribute, generic parameter, method/receiver, closure, local, literal, operator, assignment, control-flow construct, nested call argument, indirect call, string, comment or unlisted token is admitted.
- The empty source file is invalid. No top-level declaration separator is required; the closing brace ends a function declaration.
- Whitespace may occur between tokens according to the accepted lexical profile. Whitespace is not permitted inside an identifier or reserved word.

## 4. Lexical authority

The exact token inventory, ASCII-only source-byte policy, identifiers, reserved words, whitespace, LF/CRLF handling, comment exclusion, punctuation, unsupported-input behavior and canonical byte spans are defined by CYR-SPEC-P1-01 v0.12.0 §5.6 and CYR-DEC-P1-01-LEX-001. This document does not duplicate or extend those rules.

## 5. Name and call semantics

- Function names resolve only in the source-unit function namespace.
- Parameter references resolve only in the containing function's parameter namespace.
- Equality is exact and case-sensitive. Duplicate names are rejected.
- Whole-unit declaration collection precedes call resolution; forward same-unit calls are admitted.
- Every call has exact arity and exact canonical Int64 type identity.
- All direct and indirect call-graph cycles are rejected.
- All functions are internal to the source unit.
- The complete call/return/effect/normal-return contract is defined by CYR-SPEC-P1-01 §5.1 and CYR-DEC-GA-CALL-RETURN-001.

## 6. Parser failure behavior

Parsing is fail-fast. The first unexpected token or missing required token produces one structured Error diagnostic and stops parsing. Unexpected-token spans cover that token; missing-token-at-EOF spans are zero-width `[N,N)`. No insertion/deletion recovery, synchronization, partial AST publication or downstream semantic pass occurs after syntax failure. Public diagnostic codes, localization, rendering and independent-error precedence remain Open under GA-16.

## 7. Conformance and implementation boundary

The accepted grammar establishes source-level parse outcomes but does not make the fixture matrix executable. The Lexer/Parser implementation prohibition remains in force until Gate A closes. Gate A remains Open due remaining GA-05 proof/type-mapping obligations and GA-16 presentation details; Gate B remains Open due CFG/effect/IR/VLU/verifier/ABI/Smart Passing obligations.

No implementation progress is claimed by this document.
