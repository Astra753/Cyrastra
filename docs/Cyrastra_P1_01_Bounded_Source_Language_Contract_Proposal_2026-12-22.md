# P1-01 Bounded Source Language Contract — Draft Proposal

**Date:** 2026-12-22  
**Status:** Draft / Proposed — not owner-approved; not normative  
**Scope:** Gate A alternative path if historical source authorities cannot be recovered  
**Branch:** develop

## 1. Purpose and authority

This document proposes a deliberately small source-language contract for the first Cyrastra compiler slice (P1-01). It is an alternative to reconstructing the missing historical source authorities CYR-DOC-0002, 0003, 0025, 0026 and 0072.

It does not claim that the syntax below is already accepted Cyrastra syntax. The surviving archive provides vocabulary and partial proposals, but not complete productions for ordinary function declarations, parameters or calls. Accordingly, this proposal separates:
- semantic structure that can be reviewed independently of spelling;
- candidate vocabulary already mentioned by the archive;
- syntax decisions that require explicit owner approval;
- type decisions that remain blocked pending source-type and ABI evidence.

This document does not approve GA-01…GA-16. The canonical Gate A register remains the owner decision proposal. If this path is selected, approved clauses should be promoted into a versioned normative specification only after owner review.

## 2. Target milestone boundary

The proposed source contract targets only P1-01:
- one source file per compilation unit;
- successful compilation produces a Windows x86-64 COFF object;
- no process entry point, executable linking, runtime startup or executable artifact;
- no imports, packages or cross-file resolution;
- no FFI or external declarations.

The accepted target profile is Windows x86-64, LLVM triple `x86_64-pc-windows-msvc`, COFF and the Microsoft x64 ABI family. This does not select the source scalar type or its ABI classification.

## 3. Admitted semantic constructs

The candidate positive subset consists of:

1. An ordinary, non-generic function declaration.
2. A finite ordered parameter list; each parameter has an explicit source type annotation.
3. One explicit result type annotation.
4. A function body containing exactly one return statement and no other statement.
5. A return operand that is either:
   - a reference to one of the function's parameters; or
   - a direct call to another eligible function in the same compilation unit.
6. A direct call has a statically resolved target and an argument list whose arity and argument types exactly match the target signature.
7. No implicit conversions, overload resolution, function values or dynamic dispatch.

The positive subset deliberately excludes:
- local declarations and local storage;
- literals as return operands;
- arithmetic, comparison, boolean and unary operators;
- casts and implicit conversions;
- branches, loops, early returns, exceptions, panic and defer;
- methods, closures, generic functions, traits, async and variadics;
- unit/void/never results until their semantics are settled;
- ownership-bearing, reference, pointer, aggregate and dynamically represented types unless separately proven admissible.

These exclusions are proposed profile restrictions, not claims that the full language lacks those features.

## 4. Abstract grammar contract (syntax-neutral)

The following productions describe required syntactic categories without choosing their concrete spelling or punctuation. Angle-bracketed names are meta-symbols, not literal source tokens.

```text
CompilationUnit  ::= FunctionDeclaration+

FunctionDeclaration
                 ::= FunctionIntroducer
                     FunctionName
                     ParameterClause
                     ResultTypeClause
                     FunctionBody

ParameterClause  ::= ParameterSequence
ParameterSequence
                 ::= Parameter*
Parameter        ::= ParameterName ParameterTypeAnnotation

ResultTypeClause ::= ResultTypeAnnotation

FunctionBody     ::= BodyOpen ReturnStatement BodyClose

ReturnStatement  ::= ReturnKeyword ReturnOperand StatementTerminator?

ReturnOperand    ::= ParameterReference
                   | DirectCall

DirectCall       ::= FunctionReference ArgumentClause

ArgumentClause   ::= ArgumentSequence
ArgumentSequence ::= Argument*

FunctionReference
                 ::= FunctionName
ParameterReference
                 ::= ParameterName
```

This abstract grammar is intentionally incomplete at the token level. It specifies the categories that the concrete grammar must connect; it is not parseable source grammar and must not be used to implement a parser.

## 5. Candidate vocabulary from surviving archive evidence

The archive overview mentions:
- `function` as a function introducer;
- `returns Type` as result annotation vocabulary;
- braces as function-body delimiters;
- `public` as a visibility keyword;
- explicit `return` in the proposed grammar resolution.

These are candidate tokens only. Their exact positions, required/optional status, separators, parameter annotation syntax and interaction with visibility have not been established by a complete verified production.

The following concrete choices are therefore explicitly unresolved:

| Syntax element | Surviving clue | Decision still required |
|---|---|---|
| Function introducer | `function` appears in overview | Whether it is mandatory and its exact placement |
| Function name | Naming conventions mention snake_case | Identifier grammar and reserved-word restrictions |
| Parameter list | No complete production recovered | Delimiters, separators, empty-list form, parameter annotation placement |
| Parameter annotation | Type annotations are part of the language overview | Exact punctuation and annotation form |
| Result annotation | Overview mentions `returns Type` | Exact placement and whether keyword is mandatory |
| Body | Overview mentions braces | Exact statement termination and whitespace/comment behavior |
| Return | §27.3 proposes `return` with optional expression | Whether the bounded subset requires an operand and exact terminator policy |
| Direct call | No complete call production recovered | Callee spelling, argument delimiters and separators |
| Visibility | Overview mentions `public` | Default visibility and internal-only restriction spelling |

No source examples should be authored until these choices are approved. In particular, do not infer parameter or call syntax from conventional languages.

## 6. Name resolution and declaration policy

The proposal requires a declaration-collection phase before function-body resolution, but this is a new bounded semantic rule rather than a recovered historical rule.

Proposed policy for owner review:
- collect all eligible function declarations in the single source unit before resolving bodies;
- each function declaration receives a stable declaration identity;
- each parameter receives a stable identity scoped to its function;
- every parameter reference and direct-call callee resolves to exactly one declaration identity;
- duplicate function names are rejected in the bounded profile (overloading is excluded);
- unresolved and ambiguous references are diagnosed before lowering;
- whether forward calls are allowed and whether recursion is excluded must be explicitly decided.

**Open owner choices:** same-file forward calls; direct/mutual recursion; duplicate-name diagnostics; visibility syntax/default.

## 7. Type contract boundary

No concrete source type is selected by this proposal.

The positive subset requires at least one approved source type that:
- is legal as a parameter and result type;
- has a canonical source identity and spelling;
- has defined value semantics for parameter passing and return;
- has an approved Cyrastra IR representation;
- has a documented Windows x64 ABI classification and return convention.

A fixed-width integer is a possible candidate, but the archive's mention of `Int`/`Int64` is not sufficient to approve it. `Bool`, floating-point types, aliases and unit-like types are not admitted by implication.

Before GA-05 can close, the owner-approved type contract must settle:
1. exact spelling and canonical identity;
2. alias normalization or explicit absence of aliases in the first profile;
3. width and signedness, if numeric;
4. parameter and return legality;
5. literal policy (the proposed positive subset excludes literal operands);
6. source-to-IR mapping;
7. Windows x64 ABI classification;
8. unsupported-type and mismatch diagnostics.

## 8. Call and return semantics

Proposed bounded call semantics:
- calls are direct and statically resolved;
- argument count equals parameter count;
- each argument's type exactly equals the corresponding parameter type;
- no implicit conversion or overload ranking occurs;
- call result type is the declared result type of the resolved callee;
- call argument evaluation order must be explicitly specified before implementation, even if the first profile restricts arguments to parameter references;
- call effects, divergence and exceptional behavior must be excluded by contract or represented downstream; a one-block IR must not erase them.

Proposed bounded return semantics:
- exactly one return statement occurs in every admitted body;
- its operand is either a parameter reference or a direct-call result;
- operand type exactly equals the declared function result type;
- no fallthrough is possible in a valid admitted body.

These rules remain Proposed until owner approval and reconciliation with the source control-flow and effect contracts.

## 9. Frontend obligations

Once the source contract is approved, the first frontend must provide at least:
1. lexing with source spans;
2. parsing into declaration, statement, expression and type syntax nodes;
3. declaration collection and name/scope resolution;
4. explicit type validation and type checking;
5. minimal body/return validation;
6. stable resolved declaration identities;
7. a validated frontend representation suitable for Cyrastra IR lowering.

A semantic stage may be omitted only if the approved source subset proves its responsibilities unreachable. A straight-line body does not by itself prove that calls cannot diverge, throw, panic or require cleanup.

## 10. Conformance fixture policy

No concrete source fixture is included in this proposal because concrete syntax is not approved.

After syntax approval, fixtures must cover:
- one valid function with a parameter return;
- one valid direct call;
- exact arity mismatch;
- argument type mismatch;
- return type mismatch;
- unresolved function and parameter names;
- duplicate declaration;
- disallowed visibility, generic, local, operator and control-flow constructs;
- forward call and recursion according to the final owner decisions.

Each fixture must identify the expected rejection phase and diagnostic category. Exact wording and source-coordinate units remain a separate diagnostics decision.

## 11. Owner decisions required to turn this proposal into a normative contract

The owner must explicitly approve, edit or reject:
- the abstract semantic subset in §3;
- the concrete token and punctuation choices in §5;
- declaration ordering, forward-call and recursion rules in §6;
- the exact source type and ABI mapping in §7;
- call argument evaluation order and call-effect restrictions in §8;
- diagnostic/source-span and negative-test policy in §10.

Approval should be recorded against the canonical GA-01…GA-16 register. This document must not be treated as an implicit approval mechanism.

## 12. Relationship to other project contracts

- CYR-DOC-0084 v0.2 remains the proposed Typed AST/Frontend IR boundary; it does not supply missing source grammar.
- CYR-DOC-0088 v0.2 remains the proposed frontend/IR lowering boundary.
- CYR-DOC-0089 and the Gate B structural proposal remain IR-level contracts; they cannot define source syntax or source type identity.
- CYR-DOC-0094 remains an IR type/layout proposal and cannot retroactively define source-language types.
- CYR-DOC-0095 remains an ABI proposal; the accepted platform family does not settle every source type's physical classification.
- Existing LLVM IR → COFF fixtures remain backend/toolchain evidence only.

## 13. Status and non-claims

- Draft / Proposed; not normative and not owner-approved.
- No concrete source syntax is frozen.
- No source scalar type is selected.
- No parser or type checker implementation is authorized by this document alone.
- No compiler implementation status changes.
- Gate A remains Open; Gate B remains Open.

## 14. Changelog

- **2026-12-22:** Initial syntax-neutral bounded source contract proposal. Separates semantic subset from unresolved concrete syntax and source type decisions.


## 15. Concrete syntax evidence review — 2026-12-22

A targeted review of the surviving master archive found a concrete generic function declaration example in §24.2:

```text
function identity<T>(value: T) returns T { return value }
```

The same declaration shape appears in other generic examples in §24.2. This is direct evidence that the archive has proposed the following surface elements together: `function` introducer, identifier, parenthesized parameters, parameter annotation with `: Type`, result clause `returns Type`, braced body and `return` statement. It is still evidence from a **Draft / Proposed** section, not accepted normative grammar. The example is generic, while the P1-01 candidate excludes generics. Removing `<T>` is a reasonable bounded adaptation for owner review, not a historically verified non-generic production.

Candidate declaration form for review only:

```text
function function_name(parameter_name: ApprovedType) returns ApprovedType {
    return parameter_name
}
```

This is a candidate example, not approved syntax. In particular, whitespace/newline/semicolon rules, empty parameter lists, multiple parameters, visibility, comments, identifier constraints and exact body grammar remain governed by the missing full productions and owner decisions.

### 15.1 Evidence strength by production

| Production | Evidence now available | Status and remaining gap |
|---|---|---|
| Ordinary function declaration header | Generic declaration examples in archive §24.2; trait method examples in §20.2 and §22. | Partial, Draft / Proposed only. Non-generic top-level form and complete production not verified. |
| Parameter list and declarations | Examples use `name: Type` inside parentheses; multiple parameters appear in generic examples. | Partial. Separators, trailing comma, empty list, patterns/defaults and attributes not settled. |
| Result type annotation | Examples use `returns Type`. | Partial. Placement shown, but complete production and interaction with omitted result type not settled. |
| Function body and statements | Examples use braces and `return value`. | Partial. Statement termination and full body grammar unresolved. |
| Return statement/expression | §27.3 proposes `return` [Expression]; examples show `return value`. | Proposed fragment only; operand requirement and terminator remain open. |
| Direct-call expression and arguments | No suitable explicit ordinary direct-call example or complete call production found in the reviewed archive. | Unresolved. Do not treat `callee(arg)` as recovered evidence; it remains a candidate requiring approval. |
| Visibility and declaration ordering | `public` appears in the language overview. | Unresolved. Default visibility, top-level declaration ordering and forward references remain open. |

### 15.2 Direct-call syntax must remain an explicit owner choice

The archive's examples establish parenthesized parameter lists but do not establish the exact expression grammar for calls. The familiar candidate `callee(argument)` is plausible but cannot be promoted to recovered Cyrastra syntax from the available evidence. Before parser work, the owner must approve callee form, argument separators, empty argument list, trailing comma, evaluation order, and whether calls may refer forward or recursively.

### 15.3 Status

This evidence review narrows uncertainty but does not close any of the seven required productions. It does not change Gate A status, approve concrete syntax or authorize parser implementation.
