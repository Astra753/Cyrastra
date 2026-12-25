# CYR-DEC-GA-EXPR-BOUNDARY-001 — ICP-1 Result, Local and Expression Boundaries

**Date:** 2026-12-25  
**Version:** 0.1.0  
**Status:** Accepted within ICP-1 / P1-01 only  
**Branch:** `develop`  
**Authority:** Delegated technical-decision authority. Cross-checked against CYR-SPEC-P1-01 v0.8.1, CYR-DEC-GA05-D05-001, CYR-DEC-GA-CALL-RETURN-001, the canonical Gate A register, the grammar consistency audit and the P1-01 conformance matrix.

## 1. Decision

This decision closes GA-10, GA-11 and GA-12 within ICP-1/P1-01 only. It formalizes the result-category, local-storage and expression-context boundaries already required by the accepted D05 and call/return profile. It does not define concrete grammar, tokenization, punctuation, statement syntax, or future full-language semantics.

## 2. GA-10 — result categories

Every ICP-1 function must declare and return the exact canonical Int64 source Type identity.

Unit, Void, Never, inferred results, omitted result annotations, and any other result category are excluded from ICP-1. This is a profile boundary; it does not select the semantics of those categories for the full language or future profiles.

## 3. GA-11 — local declarations and storage

No local declaration or local storage construct is admitted in an ICP-1 function body. This excludes immutable/mutable local bindings, initialization, reassignment, local reads, destructuring, temporary source variables, and local storage lifetime semantics.

The only source binding available in an ICP-1 function is an immutable parameter binding under CYR-DEC-GA05-TRANSFER-001. Backend temporaries, spills, rematerialization and machine storage remain permitted when unobservable and semantics-preserving; they are not source local declarations.

## 4. GA-12 — closed expression inventory and context map

The complete ICP-1 value-expression node inventory is the D05 allowlist, with the following exact context restrictions:

| Node kind | Permitted context | Required meaning |
|---|---|---|
| ParameterReference | Direct-call argument; sole function return operand | Resolved immutable parameter value of the current function; no Place/address/storage identity |
| DirectCallResult | Sole function return operand only | Logical result of one admitted direct call with exact callee identity, ordered argument mapping, exact Int64 result type and current accepted normal-return evidence |

No other value-expression node kind is admitted. Explicit exclusions include integer/numeric/boolean/string/character literals; arithmetic, comparison, logical, bitwise, unary and assignment operators; casts, conversions and reinterpretations; local-variable reads; aggregate/tuple/array construction; field/index access; pointer/reference/address operations and dereference; conditional/match/loop/block-tail expressions; closures, function values, indirect calls and nested call results in argument positions.

The DirectCallResult node kind does not permit a direct call in any context other than the sole return operand. ParameterReference is the only permitted call-argument node kind. All positional argument mappings remain ordered and exact.

These are ICP-1 profile exclusions only. They do not remove richer expressions, literals, local variables, operators or result categories from the long-term Cyrastra language.

## 5. Consistency with accepted decisions

- CYR-DEC-GA05-D05-001 owns the type-annotation positions and base value-node inventory.
- CYR-DEC-GA-CALL-RETURN-001 owns call argument contexts, return placement, call graph and source-effect/normal-return profile.
- This decision closes result-category, local-storage and remaining expression-family boundaries without changing either accepted decision.
- The one-return body rule excludes additional local/statement operations; this decision makes the no-local/no-other-expression boundary explicit and independently traceable.

## 6. Non-decisions and remaining blockers

This decision does not close GA-01…GA-04, GA-14, GA-15 or GA-16; concrete grammar/EBNF; lexical policy; name lookup/namespace rules; visibility/linkage; diagnostic taxonomy/coordinates/recovery; D09 function-level Place/Cleanup proof schemas/coverage/validators; concrete D11 type-ID/mapping entries; D12 ABI/Smart Passing route; Gate B CFG/effect/IR/VLU schemas; or implementation authorization.

Gate A and Gate B remain Open. No lexer, parser, type checker, source frontend, VLU, lowering or source-to-object implementation is authorized.

## 7. Required conformance coverage

Retain or add blocked scenarios for:
- Int64-only explicit result annotations and rejection of Unit/Void/Never/omitted results;
- rejection of all source local declarations and local reads;
- acceptance of ParameterReference only in call arguments and sole return position;
- acceptance of DirectCallResult only as sole return operand;
- rejection of every other literal/operator/cast/aggregate/control-flow/address expression family;
- rejection of a call expression in any context other than the sole return operand;
- separation of source locals from backend-only temporaries/spills.

All scenarios remain Blocked until concrete grammar, dependent evidence contracts, implementation authorization and executable tests exist.

## 8. Status effect

GA-10, GA-11 and GA-12 are Accepted within ICP-1/P1-01 only under this decision. The concrete grammar remains Proposed/Open. Gate A and Gate B remain Open. Compiler implementation progress remains 1/10 (10%).
