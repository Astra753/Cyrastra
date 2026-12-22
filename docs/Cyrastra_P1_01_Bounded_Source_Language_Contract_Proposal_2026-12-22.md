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

## 11.1 Call-argument domain and normal-return proof reconciliation — 2026-12-22

The [P1-01 Call Graph, Effects and Termination Closure Audit](Cyrastra_P1_01_Call_Graph_Effects_and_Termination_Closure_Audit_2026-12-22.md) identified a material ambiguity in §§3, 4 and 8: the return operand may be a direct call, but the grammar/semantic contract does not unambiguously state whether arguments of that call may themselves be nested call results.

Two candidate interpretations remain:

- **Narrow candidate:** every argument is a parameter reference in the caller's parameter scope.
- **Broader candidate:** an argument may be a nested direct-call result or another expression category, which would require explicit evaluation-order, nested-call typing, provenance and effect rules.

The narrow candidate is recommended for owner review because it limits each admitted function body to at most one call operation. It is not accepted and must not be used as an implementation assumption.

The same audit establishes that a single return statement does not prove that the called function returns normally. If GA-07 whole-file forward calls and GA-08 recursion exclusion are selected together, the compiler must resolve the complete direct-call graph and reject every cycle. Even graph acyclicity is only a conditional bounded termination argument: the admitted operations, types and callees must also be proven free of exceptional exits, divergence, cleanup/Drop and hidden ownership effects, or those effects must be represented in Gate B IR/CFG and verified.

The argument/result boundary remains separate. Argument-only PPP does not establish call-result or function-return transfer while SP-031 is open. Logical call-result creation/type checking and ABI return extraction retain their own owners unless an explicit later decision extends PPP scope.

**Required owner closure:** update GA-06 with the selected argument domain and evaluation-order rule; decide GA-07/GA-08 together with the call-graph cycle policy; close GA-09/GA-13 with normal-return/effect/cleanup semantics; and align GA-16 cycle and call diagnostics. Until then, §§3, 4 and 8 remain proposed and non-normative.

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


## 16. Direct-call grammar and resolution reconciliation — 2026-12-22

### 16.1 Evidence result

The reviewed surviving master archive contains no suitable ordinary source example that demonstrates a direct function call expression, and no complete call-expression production. The generic-call syntax question in §27.5 concerns explicit generic arguments (including turbofish) and nested `>`; it does not establish ordinary call syntax. Trait closure call-trait discussion concerns invocation semantics, not source grammar. The frontend and lowering contracts require resolved callee identity and preservation of argument order, but deliberately do not define surface syntax.

Relevant constraints:
- CYR-DOC-0084 §8 requires each resolved name occurrence to map to a declaration identity; downstream passes must not repeat textual lookup. Its §9.1 permits a resolved callee reference in Typed AST metadata.
- CYR-DOC-0088 §§7.1–7.2 require lowering to preserve expression evaluation order, selected callee, argument/return types, ownership/borrow transfer, cleanup and ABI constraints.
- These are semantic/lowering constraints, not evidence for a particular token sequence.

### 16.2 Candidate surface forms — all unapproved

| Choice | Candidate | Advantages | Costs / unresolved points |
|---|---|---|---|
| A — conventional direct call | `callee(arg1, arg2)` | Compact; visually consistent with the evidenced parenthesized parameter clause; easy to distinguish from declaration by context. | Still no recovered call example. Requires comma, empty-list and trailing-comma rules. |
| B — explicit call keyword | `call callee(arg1, arg2)` | Makes call intent explicit and can simplify a deliberately small grammar. | No archive evidence for this keyword form; adds syntax and keyword reservation. |
| C — alternate delimiter/operator | e.g. `callee arg1, arg2` | Potentially less punctuation. | Weakly grounded, ambiguous with adjacent expressions and future operators; not recommended without a historical source. |

Option A is the recommended *candidate for owner review only*, based on consistency with the existing parameter-list shape. It is not recovered grammar and must not be used to claim syntax approval.

### 16.3 Bounded call-expression shape to decide

If Option A is selected, the owner still needs to decide the following independently:

1. **Callee form:** bare function identifier only, or qualified name as well? For the first profile, a single unqualified identifier is the narrowest candidate; module qualification should remain excluded unless module/name rules are approved.
2. **Arguments:** comma-separated expressions; whether empty argument lists and trailing commas are accepted.
3. **Argument expression domain:** parameter references only, or parameter references plus nested direct-call results. Parameter-reference-only arguments give the simplest first call profile and avoid nested call evaluation sequencing. Nested calls are a larger semantic slice and require an explicit left-to-right or other evaluation-order decision.
4. **Arity and types:** exact argument count and exact type identity against the resolved target's ordered parameter list; no implicit conversions or overload ranking in this profile.
5. **Resolution:** each callee resolves to exactly one eligible ordinary function declaration identity. A same-spelled local, value, method, trait member or generic function must not be silently treated as a direct function.
6. **Declaration order:** choose declaration-before-use only, or permit forward references. If forward references are allowed, declaration collection must precede body resolution. Recursion is a separate choice; forward references do not automatically imply recursive calls are accepted.
7. **Evaluation/effects:** specify argument evaluation order even if the first profile restricts arguments to parameter references. Define whether callees may diverge, panic, throw, unwind or require cleanup. A one-block IR profile cannot erase these behaviors; they must either be excluded by an approved semantic contract or represented downstream.

### 16.4 Narrow candidate grammar (not normative)

The following abstract productions describe only Option A and intentionally leave lexical details and separators unresolved:

```text
DirectCallExpression ::= DirectCallee ArgumentClause
DirectCallee         ::= FunctionIdentifier
ArgumentClause       ::= "(" [ ArgumentSequence ] ")"
ArgumentSequence     ::= Argument { "," Argument }
Argument             ::= ParameterReference
```

This narrow form excludes nested calls as arguments. If the owner selects nested calls, replace the final production with an explicitly recursive expression subset and settle evaluation order before implementation. The grammar above does not decide whitespace, comments, trailing commas, identifier spelling, qualification, or source-span rules.

### 16.5 Proposed default package for owner review

To keep P1-01 bounded while retaining useful direct calls, the recommended package is:
- Option A surface form, bare function identifier;
- comma-separated arguments, with empty list permitted only for a zero-parameter target; no trailing comma in the first profile;
- argument operands limited to parameter references;
- exact arity and exact type identity;
- declaration collection before body resolution, so forward references can be supported;
- recursion explicitly excluded in the first profile unless its control-flow/effect implications are separately approved;
- argument evaluation order specified as left-to-right (trivial for parameter-reference-only arguments, but still explicit);
- calls restricted to functions whose effects are proven compatible with normal return and no hidden cleanup/unwind behavior, or else those behaviors must be represented by the IR contract.

This package is a recommendation for review, not an accepted decision. In particular, the proposed recursion exclusion and effect restriction require confirmation against the language's intended semantics and must not be inferred from the one-block shape.

### 16.6 Required owner decisions and conformance consequences

Record the selected choices in the canonical GA register rather than creating a second decision register. Once approved, source conformance fixtures should include:
- a direct call with one argument;
- a zero-argument call if zero-parameter functions are admitted;
- multiple arguments and separator handling;
- unknown callee and callee resolving to a non-function declaration;
- arity mismatch and per-position type mismatch;
- forward call and recursive call according to the approved policy;
- nested-call argument accepted or rejected according to the chosen expression domain;
- unsupported qualified/member/generic/indirect call forms;
- argument evaluation/effect behavior consistent with the approved semantic contract.

No fixture source should be treated as valid Cyrastra syntax until the owner approves the concrete grammar. No parser implementation is authorized by this proposal.


## 17. Declaration collection and name-resolution reconciliation — 2026-12-22

### 17.1 Evidence and authority boundary

The surviving archive's Core Semantics Integration Audit §36.2 describes Name Resolution as AST + Module Graph → Resolved AST, with every name bound to a declaration or diagnosed. CYR-DOC-0084 §8 further proposes explicit declaration/Symbol ID references, distinct declaration identity, and preservation of distinct identities for shadowed declarations. It explicitly leaves visibility, imports, namespaces and module identity to their owning specifications.

The archive's Module System summary (§44.2–44.4) distinguishes module identity, namespaces, imports and public/internal/private visibility, but these are Draft / Proposed and outside GA-02's one-file/no-import slice. Neither source establishes whether ordinary functions are visible before textual declaration, whether recursion is legal, or the exact duplicate-name policy for this subset.

Gate A GA-07 already proposes whole-file declaration collection and calls independent of textual order, but marks the decision Open. GA-08 separately proposes deferring direct and mutual recursion. These are owner proposals, not recovered source rules.

### 17.2 Candidate declaration model

For the bounded one-file profile, the following model is recommended for owner review:

1. Treat the compilation unit as the only function-declaration scope. Imports, modules, namespaces, nested function declarations and cross-file lookup are excluded.
2. Perform a declaration-collection pass over the complete source unit before resolving function bodies.
3. Register each eligible ordinary function under its source name and assign a unique internal declaration identity.
4. Reject a second function declaration with the same name in this profile. Overloading and duplicate declarations are not candidate fallback behavior.
5. Give each function's parameters a function-local scope. Each parameter receives a distinct declaration identity; duplicate parameter names in one signature are rejected.
6. Resolve each parameter reference only against the enclosing function's parameter scope.
7. Resolve each direct-call callee only against the compilation-unit function registry. A parameter name or other non-function declaration must not be reinterpreted as a function.
8. Resolve all references to declaration identities before type checking and lowering. Later phases consume identities, not repeated textual lookup.
9. Keep all functions internal to the compilation unit, consistent with the proposed GA-15 restriction; public export/linkage is outside this profile.

This model intentionally avoids deciding the language's general namespace, shadowing, import or module rules.

### 17.3 Declaration-order alternatives

| Option | Rule | Benefits | Costs / implications |
|---|---|---|---|
| A — declaration before use | A function may call only a function declared earlier in the file. | Simple one-pass availability model; no forward-reference support. | Requires source-order-sensitive lookup and rejects otherwise straightforward later declarations. |
| B — whole-file collection | All eligible function declarations are registered before any body is resolved; calls may target later declarations. | Matches the existing GA-07 proposal; deterministic and straightforward with a declaration pass. | Requires duplicate checking before body resolution; call graph must be considered if recursion is excluded. |

**Recommendation:** Option B, consistent with GA-07, but only after explicit owner approval. This is a new bounded-profile policy, not established by historical source evidence.

### 17.4 Recursion is independent from forward references

Allowing forward references does not require allowing recursion. However, if GA-08 excludes recursion while GA-07 permits arbitrary forward calls, the compiler must reject call-graph cycles:
- direct self-call;
- mutual recursion across two functions;
- longer cycles across three or more functions.

A deterministic cycle check (for example, strongly connected components or DFS cycle detection) would therefore be required after direct-call resolution. The policy must define whether every cyclic component is rejected; for the proposed profile, reject every cycle. This is an additional analysis obligation, not a consequence supplied by the existing one-block IR proposal.

Alternative: declaration-before-use may reduce forward references but does **not** by itself eliminate recursion (a later-declared function can still call an earlier one, forming a cycle). Acyclicity must be checked if recursion is excluded under either ordering policy.

### 17.5 Duplicate declarations and parameter scopes

Recommended bounded rules, pending approval:
- duplicate top-level function name: reject; no overload set is formed;
- duplicate parameter name within one function: reject;
- parameter references: resolve only within the current function's parameter scope;
- no local declarations or nested scopes exist in this profile;
- no shadowing rule is needed beyond the explicit rejection above;
- source spelling is used for lookup, but the resolved representation stores declaration identity separately.

Case sensitivity, Unicode identifier normalization, reserved-name rules and whether function/type names occupy separate namespaces remain open and must not be invented here.

### 17.6 Candidate phase order

The following ordering is recommended for the bounded profile:

1. Parse the complete compilation unit into function declarations and bodies.
2. Collect function declarations and validate duplicate function names/signature shape.
3. Assign internal declaration identities to functions and parameters.
4. Resolve parameter references and direct-call callee references.
5. Validate call-graph acyclicity if recursion is excluded.
6. Type-check resolved calls and return operands against exact declared types.
7. Produce a validated frontend representation for later IR lowering.

This order is not a mandate to implement separate passes if an equivalent implementation preserves the same invariants. It also does not settle diagnostic precedence when multiple independent errors occur.

### 17.7 Owner decisions and conformance tests

GA-07 and GA-08 should be reviewed together, but remain separate decisions:
- declaration-before-use versus whole-file collection;
- direct and mutual recursion policy;
- duplicate function and parameter declaration policy;
- parameter-reference scope and callee lookup domain;
- identifier case/normalization and namespace policy;
- deterministic diagnostic precedence for duplicate, unresolved and cyclic references.

After approval, conformance fixtures should cover: later-declared target; unknown target; duplicate function; duplicate parameter; parameter reference in its own function; inaccessible parameter from another function; call to a non-function name; direct self-cycle; two-function cycle; longer cycle; and an acyclic forward-call chain. Fixtures must be authored only after concrete syntax is approved.

No source rule is accepted by this section. Gate A remains Open and parser implementation remains unauthorized.


## 18. Semantic fact minimum-set and exclusion-proof audit — 2026-12-22

The [P1-01 Semantic Fact Minimum Set and Exclusion Proof Audit](Cyrastra_P1_01_Semantic_Fact_Minimum_Set_and_Exclusion_Proof_Audit_2026-12-22.md) clarifies that the narrow source grammar does not by itself discharge Place/ownership/borrow/Drop or call-effect facts. Any profile-scoped non-applicability claim requires an owner-approved source rule and a typed compiler-owned proof tied to exact Type identity, operation, profile and snapshot. One syntactic return does not prove normal return of a direct callee. This audit is non-normative; GA-05 and call/effect decisions remain open.
