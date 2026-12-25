# Cyrastra P1-01 Bounded Source Language Specification

**Document ID:** CYR-SPEC-P1-01  
**Version:** 0.40.0  
**Status:** Owner-authorized bounded authority; ICP-1 GA-01…GA-16 semantic/profile decisions accepted within bounded scope, except explicitly open subcontracts and GA-05 D09/D11/D12 implementation and conformance obligations; D09 applicability/proof subjects and D11 identities/mapping and D12 ABI route are accepted; D09 proof issuance, D11 registry/mapping implementation, D12 ABI backend validation and GA-16 presentation subcontracts remain open  
**Authority path:** Path B — new versioned normative authority  
**Created:** 2026-12-24  
**Branch:** `develop`  
**Supersedes:** Nothing. This document does not reconstruct or replace the historical text of CYR-DOC-0001/0002/0003/0025/0026/0072.  
**Implementation gate:** Gate A Open; Gate B Open

## 1. Purpose and authority

The project owner has selected Path B: Cyrastra will establish a new, versioned bounded source-language authority for the first compiler slice, P1-01.

This document is the controlled home for that new authority. It is derived from the accessible consolidated archive, current repository proposals and audits, and explicit owner decisions. It must not be described as a recovered historical specification.

The Path B selection authorizes creation and development of this specification. It does **not** automatically approve every recommendation, syntax fragment, semantic assumption, or ABI proposal copied or summarized from earlier materials.

### 1.1 Normative status vocabulary

Every clause and decision in this document uses one of these states:

- **Accepted** — explicitly approved by the project owner or already covered by an explicit accepted project decision. It may be relied upon within its stated scope.
- **Proposed** — a concrete candidate awaiting owner approval. It is not a language rule and must not be implemented as one.
- **Open** — an unresolved choice or missing contract.
- **Excluded** — explicitly outside the P1-01 profile. Exclusion does not define the feature's full-language semantics.
- **Conditional** — applies only if a stated prerequisite is accepted.
- **Informative** — explanatory material that creates no normative requirement.

No status may be promoted by implementation convenience, repeated mention, a passing infrastructure test, or an assistant-generated recommendation.

### 1.2 Authority precedence

For P1-01, this versioned specification is the intended future source-language authority once the relevant clauses are individually approved and Gate A is closed. Until then, the existing owner-decision register and explicit Accepted records remain the status source for each decision.

The following evidence is informative unless a clause explicitly adopts it:
- the consolidated master archive;
- draft grammar fragments and examples;
- CYR-DOC-0084…0096 frontend/IR/ABI proposals;
- Gate A and Gate B audits;
- CI fixtures that do not compile Cyrastra source.

### 1.3 Historical records

CYR-DOC-0001, 0002, 0003, 0025, 0026 and 0072 remain **Unverified**. They are not marked Lost, Deleted, Replaced or Superseded. Their absence from currently accessible sources is not proof of permanent loss.

## 2. P1-01 objective and boundary

**Proposed objective:** compile a deliberately small subset of ordinary Cyrastra functions into Windows x86-64 COFF object files. P1-01 is a source-to-object milestone, not a complete executable compiler.

The following boundary is the recommended profile and remains Proposed until the corresponding GA decisions are approved:

| ID | Candidate boundary | Status |
|---|---|---|
| P1-SCOPE-01 | One source file per compilation unit | Accepted within ICP-1 by CYR-DEC-GA01-GA04-001 |
| P1-SCOPE-02 | Ordinary, non-generic functions only | Accepted within ICP-1 by CYR-DEC-GA01-GA04-001 |
| P1-SCOPE-03 | Explicit parameter and result type annotations | Accepted within ICP-1 by CYR-DEC-GA01-GA04-001 |
| P1-SCOPE-04 | Direct same-unit calls to statically resolved functions only | Accepted within ICP-1 by CYR-DEC-GA-CALL-RETURN-001 |
| P1-SCOPE-05 | Exact argument arity/type; ordered ParameterReference-only arguments | Accepted within ICP-1 by CYR-DEC-GA-CALL-RETURN-001 |
| P1-SCOPE-06 | Exactly one return as the only executable body operation; non-empty parameter list | Accepted within ICP-1 by CYR-DEC-GA-CALL-RETURN-001 |
| P1-SCOPE-07 | No local declarations, operators, literals, branching, loops, source exceptions or implicit conversions; empty source-effect set | Accepted within ICP-1 by CYR-DEC-GA-CALL-RETURN-001 and existing GA-05 decisions |
| P1-SCOPE-08 | No process entry point, runtime startup, executable linking or runtime-dependent facilities | Accepted within ICP-1 by CYR-DEC-GA01-GA04-001 |
| P1-SCOPE-09 | No imports, modules, packages, cross-file resolution, FFI, closures, methods, async, traits, generics or dynamic dispatch | Accepted within ICP-1 by CYR-DEC-GA01-GA04-001 and related GA decisions |

These are profile restrictions, not claims that the excluded features do not exist in the full Cyrastra design.

## 3. Source grammar authority

### 3.1 Grammar status

**Accepted within ICP-1:** the complete concrete parser grammar and fail-fast parse boundary by CYR-DEC-P1-01-GRAMMAR-001. The minimum lexical inventory and byte-level lexical policy are Accepted by CYR-DEC-P1-01-LEX-001. This is not the full Cyrastra grammar and does not authorize implementation; Gate A/B remain Open.

The available archive contains partial productions and implementation guidance, but does not contain a complete accepted grammar for ordinary function declarations, parameter lists, type annotations, blocks, direct calls and returns.

No conforming lexer/parser may be implemented from guessed punctuation or examples.

### 3.2 Required grammar productions

The accepted grammar specifies complete productions and token rules for:

1. ordinary function declaration;
2. parameter list and parameter declaration;
3. source type annotation;
4. function body and block delimiters;
5. direct-call expression and argument list;
6. return statement and return operand;
7. the accepted lexical terminals, identifiers, reserved keywords, whitespace/comment policy and token boundaries in §5.6.

The parser grammar must also specify declaration and body productions, separators, statement termination, block-tail behavior, and deterministic rejection of excluded forms. The accepted lexical contract does not approve any EBNF production.

### 3.3 Draft syntax

The archive example `function identity<T>(value: T) returns T { return value }` is illustrative only. It is generic and is not an approved P1-01 production. The keywords `function` and `returns` are archive-supported summary evidence, not by themselves a complete declaration grammar.

**Rule:** no example in this document is valid source syntax unless a future approved grammar clause labels it as a conformance fixture.

### 3.4 Accepted ICP-1 concrete grammar

CYR-DEC-P1-01-GRAMMAR-001 accepts the following grammar within ICP-1/P1-01 only. `EOF` is the implicit zero-width end-of-input event from §5.6, not a source-spelled token.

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

The grammar admits one or more ordinary free functions per source file. Parameter and argument lists are non-empty and do not allow trailing commas. A function body contains exactly one return and no semicolon. Calls use a bare same-unit function Identifier and are admitted only as the sole return operand. Call arguments are parameter references from the caller. All name lookup, exact-type, forward-call and cycle rules remain governed by GA-05…GA-14.

There is no source visibility modifier. All functions are internal to the source unit. Whitespace, identifier/keyword classification, punctuation, unsupported-token rejection and byte spans are defined by §5.6. Comments, literals, operators, generic syntax, attributes, locals, control flow and all unlisted token families are excluded.

The empty source file is syntactically invalid in ICP-1. The parser must consume EOF. The seven production areas are closed within ICP-1 only; this does not approve full-language grammar or close Gate A/B.

### 3.5 Accepted ICP-1 parser failure boundary

Parsing is fail-fast. The first unexpected token or missing required token emits one structured Error diagnostic and stops parsing. A present unexpected token uses its token byte span; a missing token at EOF uses `[N,N)`. No token insertion/deletion, synchronization, recovery, partial AST publication or downstream semantic pass occurs after a syntax error. Public diagnostic codes, wording/localization, rendering and independent-error precedence remain Open under GA-16.

## 4. Initial source type and transfer profile

### 4.1 Profile direction

**Accepted direction:** ICP-1 Option A — the first compiler profile is intentionally restricted to one canonical signed 64-bit source type, with immutable logical by-value parameter/result semantics and explicit exclusions.

This acceptance does not close the remaining detailed GA-05 obligations.

### 4.2 Accepted ICP-1 type core — D01, D02, D03, D04 and D10

The following bounded decisions are **Accepted** by CYR-DEC-GA05-TYPE-CORE-001 (2026-12-25), within ICP-1 only:

1. **D01 — Canonical spelling and identity:** Int64 is the sole exact, case-sensitive built-in source type spelling. It denotes one semantic source type identity within the exact compatible CYR-SPEC-P1-01 profile/authority generation. The spelling is a lookup token, not the identity itself. Cross-profile reuse requires an explicit compatibility relation.
2. **D02 — Domain:** Int64 is a signed fixed-width 64-bit integer with mathematical domain −2^63 through 2^63−1 inclusive, independent of host width, LLVM carrier, pointer width and target ABI. Arithmetic, numeric literal value production and conversions are outside P1-01; overflow/underflow and parsing behavior for later operations remain unspecified until those operations are admitted.
3. **D03 — Representation:** source semantics are representation-independent mathematical values. Physical representation, endianness, register/stack/spill location and LLVM spelling are not source-observable. P1-01 excludes bitwise, raw-memory, pointer-cast and representation-dependent operations. No two's-complement guarantee is made by this clause.
4. **D04 — Aliases:** the ICP-1 source alias set is empty. Only exact Int64 is accepted; Int, Long, case variants and unlisted spellings are rejected. This restriction does not prohibit aliases in later profiles or the full language.
5. **D10 — Equality/conversions:** compatibility is exact canonical source-type identity. No promotion, implicit conversion, cast, reinterpretation or overload conversion is admitted. Width, value domain, LLVM carrier, ABI class or layout equality never imply source-type equality. Any future conversion requires a separate source rule and explicit logical-IR operation.

D05 is Accepted within ICP-1 by CYR-DEC-GA05-D05-001 (§4.7). GA-06/07/08/09/13 are Accepted within ICP-1 by CYR-DEC-GA-CALL-RETURN-001 (§5.1). GA-10/11/12 are Accepted within ICP-1 by CYR-DEC-GA-EXPR-BOUNDARY-001 (§5.2). D09 applicability and proof-subject scope are accepted by CYR-DEC-P1-01-D09-PROOF-SCOPE-001; concrete proof schemas, validators and issuance remain open. D06–D08 remain accepted only within their bounded logical semantics in §4.5. D11 concrete Type ID schemas and the ICP-1 Int64 mapping entry are accepted by CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 (§4.8); D12 Windows x64 ABI profile and ABI-only route are accepted by CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 (§4.9). D09 proof schemas/validators/issuance, D11 registry/mapping implementation and D12 ABI/backend validation remain open. GA-05 therefore remains Open / blocking.

### 4.3 Remaining GA-05 contract and proof obligations

**Open / blocking:** D09 proof schemas, validators and proof issuance; D11 registry/mapping implementation and cross-layer conformance; D12 ABI classifier, LLVM lowering, COFF frame/unwind metadata and caller/callee conformance implementation; GA-16 public presentation subcontracts. The D12 profile and ABI-only route are accepted for ICP-1, but no ABI implementation or conformance is claimed. Call eligibility, argument domain/order, forward calls, recursion exclusion, return shape and source-effect/normal-return semantics are accepted within ICP-1 by CYR-DEC-GA-CALL-RETURN-001 (§5.1).

D06–D08 have bounded logical semantic dispositions in CYR-DEC-GA05-TRANSFER-001 (§4.5). Their concrete grammar is accepted within ICP-1 by CYR-DEC-P1-01-GRAMMAR-001 (§3.4). Call/return eligibility and the ICP-1 source-effect/normal-return profile are separately accepted in §5.1. The transfer rules alone do not prove purity, no-Drop, PlaceNonApplicability or CleanupNonApplicability.

### 4.4 Representation separation

The following identities must remain distinct:

- source spelling and source Type identity;
- AST node identity;
- declaration/Symbol identity;
- Cyrastra logical IR Type identity;
- LLVM carrier type;
- target-specific ABI classification.

LLVM `i64` is a backend representation candidate, not the definition of a Cyrastra source type. The accepted Windows x86-64 / Microsoft x64 ABI family does not itself approve the project's detailed function ABI profile.

### 4.5 Accepted logical transfer semantics — D06, D07 and D08

CYR-DEC-GA05-TRANSFER-001 accepts the following ICP-1 invariants:

**D06 — Parameter binding:** each parameter introduces an immutable logical binding to the accepted argument value. Source code cannot reassign/rebind it or obtain, compare, mutate, retain or export its address/storage identity. An admitted parameter reference denotes the logical value, not a source Place; its concrete grammar is defined by §3.4. ParameterId is declaration identity scoped to its function and compatible compilation snapshot, never a physical register/stack identity. Backend spills and materialization remain permitted when unobservable and semantics-preserving.

**D07 — Argument transfer:** the only source transfer mode for an admitted function argument is logical by-value. The callee receives a logical value, not a source borrow/reference/pointer/Place or caller-storage capability. Value forwarding to another eligible call remains value transfer. This does not require a physical byte copy; ABI registers, stack slots, indirect transport and materialization are allowed if they preserve semantics. This rule does not imply purity, no I/O, no divergence, exception/cancellation freedom or normal return.

**D08 — Result:** every admitted return produces a logical by-value result of the declared source result type, without a source-visible reference/borrow/Place/caller-storage/retained-reference capability. Result provenance identifies the exact admitted source expression and logical source type independently of physical return location. Observable reference/borrow aliasing is excluded; unobservable physical sharing, coalescing, rematerialization and storage reuse remain permitted. Ordinary call-result extraction and callee result placement belong to ABI lowering, not SP-031.

The following remain conditional/open: concrete SymbolId schema/allocation; public diagnostic codes, localization and independent-error precedence (GA-16); D09 proof schemas, validators and issuance; D12 ABI/Smart Passing route. D05 contexts and GA-14/15 source rules are accepted within ICP-1; the concrete grammar is in §3.4. The call/return/effect semantic profile is accepted in §5.1. No parser, type-checker, ownership, lowering or ABI implementation is authorized by these semantic dispositions.


### 4.6 Accepted ICP-1 Int64 type-level ownership/Drop property — partial D09

CYR-DEC-GA05-DROP-001 accepts the following property for the exact canonical built-in ICP-1 Int64 source type: its source-semantic payload is only the abstract signed 64-bit mathematical integer value; it contains no embedded reference, pointer, capability, ownership-bearing subobject or hidden source resource handle; it has no user-defined destructor/finalizer/Drop; and creating, passing, reading, forwarding or returning it under D06–D08 creates no per-value source ownership/Drop destruction obligation.

This is a property of the exact built-in source Type identity and compatible profile generation, not an inference from LLVM carrier, byte width or machine representation. It does not apply to wrappers, aggregates, handles or other types that happen to share a backend carrier.

**D09 proof issuance remains Open.** This type property does not itself prove PlaceNonApplicability or function-level OwnershipCleanupNonApplicability. The exact ICP-1 applicability inventory and proof subjects are accepted by CYR-DEC-P1-01-D09-PROOF-SCOPE-001 (§4.6.1). PlaceNonApplicability is produced by Frontend Profile Conformance Analysis under CYR-DEC-GATEB-PLACE-NA-001; OwnershipCleanupNonApplicability is independently produced by Source Ownership/Drop Cleanup Analysis under CYR-DEC-GATEB-CLEANUP-NA-001. Concrete schemas, validators and proof issuance remain open. Runtime exceptional cleanup remains outside the source ownership/Drop proof. No proof instance exists and no implementation is authorized.


## 4.6.1 Accepted ICP-1 D09 applicability and proof subjects — proof issuance remains open

CYR-DEC-P1-01-D09-PROOF-SCOPE-001 accepts the complete ICP-1 source construct inventory and exact applicability/coverage subjects for the two independent D09 proof families.

**PlaceNonApplicability:** the complete typed source unit is checked, including every function/signature, parameter binding, annotation, ParameterReference, same-unit call target, ordered argument transfer, DirectCallResult, return operand, source provenance and snapshot dependency. Under accepted D06, parameter references denote immutable logical values rather than source Places. The profile admits no locals/source storage, mutable/addressable bindings, pointers/references/capabilities, borrow/reborrow, mutation, projections, aggregates, partial initialization/moves, indirect/external calls or other Place-dependent operation. Each admitted role must receive an explicit applicability disposition. Declaration/binding identity and exact SourceTypeId remain mandatory; the proof cannot manufacture positive Place facts or infer from LLVM representation.

**OwnershipCleanupNonApplicability:** independently covers every parameter value at function entry, every ParameterReference occurrence, every ordered call argument/formal transfer, every DirectCallResult, every returned value, every same-unit transitive callee and every required source ownership exit. The accepted Int64 no-Drop/no-ownership-payload property is necessary but not sufficient; the producer must also establish that the complete D06–D08 value-transfer and operation inventory creates no source ownership/Drop obligation.

**Exit scope:** one normal source return path per function, with no branches, loops, early returns, fallthrough or other source exits. GA-13's complete compositional normal-return evidence is a separate required dependency for call-returning functions. Host/environment failures and runtime exceptional cleanup (panic, unwind, abort, cancellation, process/runtime resource cleanup) are not discharged by this proof.

The results are independent. PlaceNonApplicability does not prove absence of Drop cleanup, and OwnershipCleanupNonApplicability does not prove that Place facts are unnecessary. Both bind to the exact compatible CompilationSnapshotId, SourceUnitId, profile/semantic generation, typed subject, producer version and dependency closure. Unknown mutation impact invalidates them; Missing, Unknown, Unsupported, Invalid, Stale, Cancelled, InternalFailure, Conflicting and partial evidence fail closed.

The accepted scope does not define proof serialization/schema, pass IDs, cache keys, CFG encoding, validator APIs, VLU representation, lowering-preservation records or algorithms. Those remain Gate B contracts. No proof instance or implementation is claimed, and no implementation is authorized.

## 4.7 Accepted ICP-1 D05 type positions and value-expression inventory

CYR-DEC-GA05-D05-001 accepts D05 within ICP-1/P1-01 only.

**Legal annotation positions:** an explicit source type annotation is permitted only on an eligible ordinary function parameter and on that function's declared result. The only admitted type at either position is the exact canonical Int64 identity. Local declarations, expression ascriptions, casts, generic arguments/parameters, aggregate members, fields, patterns, pointer/reference forms and all other annotation positions are excluded from ICP-1.

**Value-expression node kinds:** the closed semantic inventory contains only (1) a resolved ParameterReference to an immutable parameter value binding and (2) a DirectCallResult, meaning the logical result of one statically resolved direct call. The inventory is not concrete grammar and does not by itself authorize a node in every syntactic context.

A DirectCallResult is not permission for nested calls in argument positions. CYR-DEC-GA-CALL-RETURN-001 assigns call argument forms/order and call eligibility to GA-06, declaration ordering to GA-07, cycle exclusion to GA-08, return shape to GA-09, and source effects/normal-return proof to GA-13. Literals, arithmetic/comparison/boolean/bitwise/unary operations, casts/conversions, local reads, assignment, aggregates, field/index operations, pointers/references/address operations, dereference, conditional/match/loop/block-tail expressions, closures, function values, indirect calls and nested call results as arguments are excluded from ICP-1.

These are P1-01 profile exclusions, not full-language design decisions. Concrete grammar is accepted within ICP-1 by CYR-DEC-P1-01-GRAMMAR-001. D05 acceptance does not close GA-05, Gate A or Gate B and does not authorize implementation.

## 4.8 Accepted ICP-1 D11 type identities and mapping entry

CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 accepts the following bounded identity schemas and the sole ICP-1 source-to-logical-IR mapping entry.

**SourceTypeId** is the typed tuple:

~~~text
SourceTypeId {
    authority_id: SourceTypeAuthorityId,
    profile_id: SourceProfileId,
    type_semantic_generation: UInt32,
    key: SourceTypeKey
}
~~~

For ICP-1 the exact tuple is (CYR-SPEC-P1-01, ICP-1, 1, BuiltinInt64). The key inventory is closed to BuiltinInt64. Identity equality requires equality of every field. The semantic generation changes only when source type identity/equality or source-visible type meaning changes; it is not the document revision or CompilationSnapshotId.

**LogicalIRTypeId** is the separate typed tuple:

~~~text
LogicalIRTypeId {
    authority_id: LogicalIRTypeAuthorityId,
    catalog_id: LogicalIRTypeCatalogId,
    type_contract_generation: UInt32,
    key: LogicalIRTypeKey
}
~~~

For ICP-1 the exact tuple is (CYR-DOC-0094, P1-01-LogicalTypeCatalog, 1, SignedInteger{bit_width=64}). Its backend-independent signed mathematical domain is −2^63 through 2^63−1. This does not select two's-complement representation, endianness, LLVM carrier, layout, overflow semantics for excluded operations or ABI classification.

The sole mapping is P1-01-SOURCE-INT64-TO-IR-SIGNED-I64, version 1. It maps the exact SourceTypeId above to the exact LogicalIRTypeId above, preserving source identity provenance, signed mathematical value domain and D06–D08 logical by-value signature/result meaning. It performs no conversion and has no target dependency.

The full typed tuples and tagged keys define identity; hash values, allocation order, addresses and unqualified integers do not. Duplicate key registration with a conflicting descriptor is rejected. SourceTypeId and LogicalIRTypeId are nominally distinct API types. Both are stable across compatible snapshots while their respective semantic generations remain compatible; mapping results and all consuming facts remain separately bound to the exact CompilationSnapshotId/SourceUnitId and dependency closure. Cross-generation reuse requires an explicit compatibility relation.

Serialized byte encoding, persistent numeric allocation, registry implementation, the full type catalog, LLVM representation, target layout and ABI/Smart Passing route remain Open. D11's bounded identity schemas and mapping entry are accepted, but implementation and cross-layer conformance evidence remain required; GA-05 and Gate A remain Open.

## 4.9 Accepted ICP-1 D12 Windows x64 ABI profile and ABI-only route

CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 accepts the bounded project ABI profile cyrastra.windows-x86_64.microsoft-x64.int64.v1 for ICP-1/P1-01.

The target descriptor is x86_64-pc-windows-msvc with COFF output and the Microsoft x64 calling convention. The profile admits fixed-prototype, non-variadic same-unit native functions whose logical parameters and result use only the exact ICP-1 signed-64 LogicalIRTypeId. It does not promise C/C++ source or FFI interoperability, executable linking, process entry, runtime startup, indirect/foreign/variadic calls, aggregates, floating-point/vector types or tail-call guarantees.

The LLVM backend carrier for the signed-64 logical type is LLVM i64. LLVM's integer carrier is signless; source and logical signedness/type identity remain in their owning metadata and are never inferred from LLVM i64. This is a backend representation choice, not a source-level two's-complement or raw-bit observability guarantee.

Physical classification is positional: Int64 parameters 1–4 use RCX, RDX, R8 and R9 respectively; parameters 5+ use the caller-provided stack argument area with 8-byte slot alignment. The caller reserves 32 bytes of shadow/home space for the four register positions. Stack alignment, outgoing frame sizing, register preservation and required COFF unwind metadata follow the Microsoft x64 ABI. The exact Int64 result is returned in RAX without a hidden result pointer.

**Selected route:** ABI-only for every ICP-1 direct-call argument and ordinary call result. No PPP is required or produced for this trivial scalar profile. The ABI classifier remains mandatory and compiler-validated. This is an explicit route, not an implicit fallback. The no-call route is rejected because same-unit direct calls are part of the accepted source profile. Smart Passing remains a separate shipped internal package for future profiles where a genuine physical strategy choice exists; this decision does not remove or globally disable it.

Ordinary call-result extraction and callee result placement remain ABI responsibilities. SP-031 remains Open for the general Smart Passing/non-call transfer scope. The decision does not define source exception, panic, cancellation or FFI unwinding semantics; platform frame/unwind metadata required for generated COFF functions remains an ABI backend obligation.

The ABI profile and route are design-accepted only. ABI classifier implementation, LLVM lowering, frame/unwind emission, caller/callee validation and executable source-to-COFF fixtures remain Open. GA-05 and Gate A/B remain Open.

## 5. Function, name and call semantics

### 5.1 Accepted ICP-1 call, return and effect profile

CYR-DEC-GA-CALL-RETURN-001 accepts GA-06, GA-07, GA-08, GA-09 and GA-13 within ICP-1/P1-01 only.

- **Calls:** only direct, statically resolved calls to functions in the same source compilation unit. Each call has exact arity and exact canonical Int64 type identity at every argument position. Arguments are resolved ParameterReferences from the caller; nested calls and all other expression forms are excluded from argument positions. Argument i maps to parameter i, and the ordered mapping is preserved.
- **Declaration order:** collect the complete function declaration inventory before resolving bodies/calls. Forward calls to later declarations in the same unit are admitted. External, foreign and cross-unit targets are not.
- **Recursion:** direct and indirect recursion are excluded. The complete resolved call graph must be acyclic; all cycles are rejected, including cycles not reachable from an entry point.
- **Returns:** every function returns exact canonical Int64 and contains exactly one return as its only executable body operation. Its sole operand is either a ParameterReference from that function or one admitted DirectCallResult. No fallthrough, implicit return, early return or additional statement is admitted. Every function has at least one parameter; empty parameter lists and, by exact arity, empty call argument lists are excluded from ICP-1.
- **Effects/normal return:** the admitted source operation set has an empty source-effect set. Parameter reads are pure; a call inherits the validated effect and normal-return summary of its exact callee. A parameter-returning leaf is the inductive base case. A call-returning function is proven normal-returning only with a complete, current callee summary and complete acyclic graph. Unknown, unsupported, stale, foreign or contradictory evidence fails closed. Host/environment failures such as process termination, hardware faults and resource exhaustion are outside this source-level guarantee.

The non-empty parameter rule resolves the candidate's zero-parameter terminal-producer contradiction without reopening D05 or admitting literals: every finite acyclic call graph has a leaf, and every leaf can return one of its parameters. The rule is a bounded ICP-1 limitation, not a permanent restriction on full Cyrastra.

This profile does not waive independent D09 PlaceNonApplicability and OwnershipCleanupNonApplicability proofs. Empty effects, Int64's no-Drop type property and call-graph acyclicity do not substitute for those proof families.

Concrete SymbolId allocation/serialization, public diagnostic codes/precedence, effect-summary schemas, CFG/IR schemas, VLU, ABI classification and Smart Passing remain separately owned and open; concrete grammar is accepted within ICP-1. GA-14, GA-15 and GA-16 retain their canonical statuses. Gate A and Gate B remain Open.

### 5.2 Accepted ICP-1 result, local and expression boundaries

CYR-DEC-GA-EXPR-BOUNDARY-001 accepts GA-10, GA-11 and GA-12 within ICP-1/P1-01 only.

- **GA-10 — Results:** every function has an explicit exact canonical Int64 result. Unit, Void, Never, inferred/omitted result types and every other result category are excluded.
- **GA-11 — Locals:** no source local declarations or source local storage are admitted. This includes immutable/mutable locals, initialization, reassignment, local reads, destructuring and source temporaries. Backend-only temporaries, spills and rematerialization remain permitted when unobservable and semantics-preserving.
- **GA-12 — Expressions:** ParameterReference is permitted only as a call argument or sole return operand. DirectCallResult is permitted only as the sole return operand. No other expression node kind is admitted: literals, operators, casts/conversions, local reads, aggregates, field/index operations, pointers/references/address operations, dereference, control-flow expressions, closures, function values, indirect calls and nested call results in argument positions are excluded.

These are ICP-1 profile boundaries only and do not constrain the full language. Concrete grammar is accepted within ICP-1. The decision does not waive independent D09 Place/Cleanup proofs or authorize implementation.

### 5.3 Accepted ICP-1 identity, lookup and visibility boundaries

CYR-DEC-GA14-GA15-GA16-001 accepts GA-14 and GA-15 within ICP-1/P1-01.

**GA-14 — Name resolution and declaration identity**
- Exactly two source declaration namespaces exist in ICP-1: one function namespace per source unit and one independent parameter namespace per function. Their lookup categories are distinct; a function and parameter may share spelling.
- Function names are unique within the source unit; parameter names are unique within their containing function. Duplicates are invalid and never receive an arbitrary winning binding.
- Function references resolve only in the same-unit function namespace. ParameterReference resolves only in the containing function's parameter namespace. No overloads, locals, nested scopes, implicit rewriting or cross-unit lookup exist in ICP-1.
- Whole-unit function declaration collection precedes body/reference resolution; same-unit forward calls are permitted.
- Name equality is exact and case-sensitive, without case folding, alias rewriting or Unicode normalization. The lexical contract still owns identifier repertoire, decoding and token boundaries.
- Successful declaration identity is opaque and scoped to the owning immutable CompilationSnapshotId and SourceUnitId. It remains stable only within that snapshot; edits/revisions create new identity context and invalidate dependent binding/call/type/effect facts unless a separate approved compatibility proof exists.
- Concrete SymbolId schema, allocation, serialization and interning remain Open.

**GA-15 — Visibility and linkage**
- All ICP-1 source functions are internal to the one source compilation unit. Same-unit calls are permitted subject to GA-14 and GA-06.
- Public/exported, external, imported and cross-unit declarations/references are excluded.
- Source visibility is distinct from LLVM linkage, COFF storage class, mangling and physical ABI. Exact backend mapping, symbol spelling/collision policy and dead-function emission remain Open.

### 5.4 Accepted minimum ICP-1 diagnostics contract

CYR-DEC-GA14-GA15-GA16-001 accepts the minimum GA-16 contract within ICP-1:
- Every source error is structured with a stable machine-readable category, producer phase, primary span, optional related spans, exact snapshot/unit provenance and valid related semantic identities only.
- Canonical internal spans are half-open UTF-8 byte ranges bound to the exact source snapshot. Line/column and editor coordinates are derived presentation values.
- Diagnostic ordering is deterministic for identical inputs and independent of hash iteration, scheduling, allocation addresses and localized message text. Minimum key: primary start/end, producer phase rank, stable category, then stable related declaration identity.
- Invalid/recovery declarations cannot become valid binding candidates. Downstream passes stop at barriers unless their contract explicitly supports invalid/recovery state.
- Any frontend source error or failed required semantic proof blocks P1-01 COFF object emission. Partial object output is excluded.
- P1-01 diagnostics use Error severity; standalone warning/note severities are excluded. Related-location labels are metadata.
- Internal compiler failures remain distinct from user source diagnostics.

The following GA-16 subcontracts remain Open: final public code allocation/compatibility, message catalogue/localization/renderer, invalid-encoding/BOM/newline/tab and external coordinate conversion, the ICP-1 no-recovery parser boundary (already fixed by the grammar decision) requires no recovery mechanism; cycle diagnostic grouping/primary-edge policy and independent-error precedence/cascade rules, and recovery/replacement of historical CYR-DOC-0008. Concrete grammar and lexical rules are accepted within ICP-1; the remaining GA-16 parser/diagnostic presentation subcontracts remain Open.

### 5.5 Accepted ICP-1 milestone, source-unit, function and annotation boundaries

CYR-DEC-GA01-GA04-001 accepts GA-01…GA-04 within ICP-1/P1-01.

- **GA-01 — Output:** P1-01 produces a Windows x86-64 MSVC/COFF object file only. It does not provide process entry, executable linking, startup/runtime initialization, runtime packaging or deployment. COFF emission is blocked by any frontend source error or failed required semantic proof.
- **GA-02 — Source unit:** one physical source file is exactly one source compilation unit per invocation. Multi-file units, imports, modules, packages, dependency graphs and cross-unit references are excluded.
- **GA-03 — Function category:** only ordinary free functions are admitted. Generics, methods/receivers, closures/captures, function values/indirect calls, overloads, async/coroutines, variadics, traits/operator overloads and nested functions are excluded from ICP-1.
- **GA-04 — Annotations and compatibility:** every parameter and every function result requires an explicit type annotation. Type compatibility is exact canonical source Type identity under GA-05. Inference, promotion, implicit conversion, casts, reinterpretation and conversion ranking are excluded. The only admitted source type remains exact canonical Int64.

These are ICP-1 scope restrictions only. They do not define full-language feature semantics, process startup, the runtime, package/module design or the future type system.

### 5.6 Accepted ICP-1 bounded lexical profile

CYR-DEC-P1-01-LEX-001 accepts the following lexical rules for ICP-1/P1-01 only:

- **Source bytes:** ASCII bytes only. Bytes `0x80–0xFF` are rejected, including non-ASCII UTF-8 sequences, malformed UTF-8 and BOM bytes. The original byte buffer is never normalized or rewritten. This is a first-profile restriction, not a full-language encoding decision.
- **BOM:** not admitted and never stripped. The first BOM byte is rejected as unsupported input.
- **Newlines:** LF and CRLF are accepted; CRLF is one logical line break. Standalone CR is rejected. No newline normalization occurs.
- **Coordinates:** canonical token/diagnostic spans are half-open byte ranges into the immutable original buffer, consistent with GA-16. Display columns and editor coordinates remain open.
- **Tabs:** horizontal tab is accepted as whitespace. Tab expansion and visual-column behavior remain open.
- **Identifiers:** `[A-Za-z_][A-Za-z0-9_]*`; exact byte equality, case-sensitive, no normalization or escaped identifiers.
- **Reserved words:** exactly `function`, `returns`, `return`, `Int64`. Scan the maximal identifier first, then classify exact full-token matches. Prefixes and case variants remain identifiers.
- **Whitespace:** ASCII space, horizontal tab, LF and CRLF only. Other controls, including NUL, VT, FF and standalone CR, are rejected.
- **Comments:** no comment forms are admitted. Comment introducers are rejected as unsupported lexical input; no comment is silently discarded.
- **Punctuation:** exactly `(`, `)`, `{`, `}`, `,`, `:`. No semicolon token exists in ICP-1.
- **Excluded token families:** numeric/string/character literals, operators, assignment, member/index punctuation, generic delimiters, attributes, visibility modifiers and all other unlisted tokens are rejected.
- **Invalid input:** on the first unsupported byte, emit one structured lexical error with a one-byte half-open span and stop lexing. Do not invoke the parser or recover lexically. No COFF object may be emitted.
- **EOF:** implicit, not source-spelled; at byte offset N it has span `[N,N)`. Flush the final token before EOF. Empty input reaches lexical EOF normally, but empty-unit parse validity remains Open.

Parser recovery, public diagnostic codes/localization, display coordinates/tab width, empty-unit validity and the full UTF-8/Unicode language policy remain Open. This lexical profile does not approve the seven parser productions or authorize Lexer/Parser implementation.

## 6. Diagnostics and rejection behavior

**Accepted:** source constructs outside the accepted lexical and parser subset are rejected. The minimum structured diagnostic contract, Error-only severity, deterministic ordering, half-open byte spans and fail-closed object gating are Accepted in §5.4. Lexical and parser phases are fail-fast and do not publish partial token/AST state after an error.

Public diagnostic code taxonomy, wording/localization, display coordinates, tab expansion, diagnostic rendering and independent-error precedence remain Open under GA-16. Semantic diagnostics for duplicate/unresolved names, arity/type mismatch and call-graph cycles follow their respective accepted GA contracts.

The compiler must not silently reinterpret unsupported syntax as another construct.

## 7. Gate A closure criteria

Gate A may close only when all of the following are satisfied:

1. the P1-01 grammar productions and lexer token rules are complete and individually approved;
2. GA-01…GA-16 decisions are recorded as Accepted, Rejected or explicitly Deferred with a bounded consequence;
3. GA-05 has a complete source-level type contract;
4. name resolution, declaration ordering, visibility, recursion and call semantics are explicit;
5. return, termination, effects and cleanup behavior are explicit for every admitted call;
6. diagnostics and unsupported-form rejection are deterministic enough for conformance fixtures;
7. positive and negative source fixtures can be authored without guessing;
8. the specification version and decision provenance are recorded in the document registry.

Gate A closure does not automatically close Gate B.

## 8. Gate B dependency

Before source-to-IR implementation is called conforming, Gate B must close the minimal contracts for:
- logical IR identity and well-formedness;
- source-to-IR type/signature mapping;
- call target and ordered argument representation;
- effects, termination and control-flow representation;
- verifier invariants and rejection behavior;
- target profile and physical call boundary for emitted COFF objects;
- Smart Passing integration or an explicit approved bounded disposition.

The dependency register remains the canonical checklist. No IR or ABI proposal is promoted merely by reference from this document.

## 9. Implementation prohibition and allowed parallel work

Until Gate A closes, do not implement a conforming Cyrastra lexer/parser, type checker or source-to-IR lowering based on assumed syntax or semantics. Until Gate B closes, do not claim a conforming source-to-object path.

Independent Stage 0 infrastructure, CI, toolchain reproducibility, LLVM/COFF mechanics and test-harness work may continue when kept separate from unapproved language contracts.

## 10. Decision log

| Date | Decision | Status | Effect |
|---|---|---|---|
| 2026-12-24 | Project owner selected Path B: establish a new versioned bounded P1-01 authority instead of treating inaccessible historical originals as recovered | Accepted | Authorizes this new specification track; does not approve GA-01…GA-16 or detailed GA-05 |
| 2026-12-24 | ICP-1 Option A profile direction | Accepted (prior owner decision) | One canonical signed 64-bit source type direction; detailed type contract remains Open |
| 2026-12-25 | ICP-1 GA-05 D01/D02/D03/D04/D10 | Accepted — CYR-DEC-GA05-TYPE-CORE-001 | Canonical Int64 spelling/identity, signed mathematical domain, representation opacity, empty ICP-1 alias set and exact-identity/no-conversion policy; D09 applicability/proof subjects, D11 concrete identity schemas/mapping entry and D12 physical ABI/ABI-only route are accepted; proof issuance and implementation remain open |
| 2026-12-25 | ICP-1 GA-05 D06/D07/D08 | Accepted — CYR-DEC-GA05-TRANSFER-001 | Immutable logical parameter binding, logical by-value argument transfer and logical by-value result/provenance; concrete grammar and bounded call/return eligibility are accepted separately |
| 2026-12-25 | ICP-1 GA-05 D09 Int64 type property | Accepted — CYR-DEC-GA05-DROP-001 | Exact built-in Int64 has no ownership-bearing payload, embedded reference or user Drop; function-level Place/Cleanup proof remains Open |
| 2026-12-25 | Gate B D09 producer authority | Accepted — CYR-DEC-GATEB-PLACE-NA-001 / CYR-DEC-GATEB-CLEANUP-NA-001 | Profile Conformance produces profile-scoped PlaceNonApplicability; Source Ownership/Drop Cleanup Analysis produces independent OwnershipCleanupNonApplicability; proof contracts remain Open |

| 2026-12-25 | ICP-1 GA-06/07/08/09/13 call, return and effect profile | Accepted — CYR-DEC-GA-CALL-RETURN-001 | Direct same-unit calls, ordered ParameterReference-only arguments, complete declaration collection/forward calls, all-cycle rejection, one-return bodies, non-empty parameter lists, empty source effects and fail-closed compositional normal-return evidence |
| 2026-12-25 | ICP-1 GA-10/11/12 result, local and expression boundaries | Accepted — CYR-DEC-GA-EXPR-BOUNDARY-001 | Explicit Int64-only results; no source local declarations/storage; ParameterReference only in call arguments or sole return; DirectCallResult only as sole return; all other expression families excluded |
| 2026-12-25 | ICP-1 GA-14/15 and minimum GA-16 identity/linkage/diagnostics profile | Accepted — CYR-DEC-GA14-GA15-GA16-001 | Snapshot-local function/parameter namespaces and exact binding; internal-only source visibility; structured deterministic snapshot-bound diagnostics, byte spans and fail-closed object gating. GA-16 code catalogue, localization, parser recovery and cycle grouping remain Open |
| 2026-12-25 | ICP-1 GA-01/02/03/04 milestone, source-unit, function and annotation boundary | Accepted — CYR-DEC-GA01-GA04-001 | One Windows x86-64 MSVC/COFF object output only; one physical source file per compilation unit; ordinary free functions only; explicit parameter/result annotations and exact canonical type identity; no executable/runtime, modules/imports, advanced callable forms, inference or conversions |

| 2026-12-25 | ICP-1 GA-05 D05 type positions and value-expression inventory | Accepted — CYR-DEC-GA05-D05-001 | Only parameter/result annotation positions and ParameterReference/DirectCallResult node kinds are admitted; call argument contexts and return placement are fixed by CYR-DEC-GA-CALL-RETURN-001 and concrete grammar is accepted |

## 11. Change control

- Patch version: editorial clarification only; no normative meaning changes.
- Minor version: adds or changes bounded-profile clauses without claiming historical recovery; requires explicit owner approval for every normative semantic change.
- Major version: incompatible P1-01 contract change or replacement of the bounded profile; requires explicit owner approval and migration notes.

Every normative change must update the decision log, document registry, roadmap and project history. The compiler progress metric changes only when a defined compiler milestone is actually completed and evidenced.

## 12. Initial conformance fixture plan

Before source syntax is approved, tests must remain abstract and syntax-neutral. After grammar approval, add positive and negative fixtures for:

- function declaration and parameter/result annotations;
- parameter reference returned directly;
- direct call and returned call result;
- exact arity/type match and mismatch;
- unresolved/duplicate declarations;
- unsupported generic/method/async/closure/trait constructs;
- invalid return shape;
- prohibited local/operator/literal/control-flow constructs;
- call-graph cycles if recursion is excluded;
- deterministic diagnostics and source spans.

No concrete Cyrastra fixture is authorized by version 0.1.0 alone.

## 13. Changelog

- **0.7.0 — 2026-12-25:** Records CYR-DEC-GA-CALL-RETURN-001 as Accepted within ICP-1 for GA-06/07/08/09/13: parameter-reference-only ordered arguments, whole-unit declaration collection/forward calls, complete call-graph acyclicity, one-return bodies, non-empty parameter lists, empty source effects and fail-closed compositional normal-return evidence. Concrete grammar, schemas and Gate A/B remain open; no implementation authorized.

- **0.8.0 — 2026-12-25:** Reconciles the accepted GA-06/07/08/09/13 profile across the earlier scope table, D06–D08 dependency notes and D05 context boundary. No new semantic choice beyond CYR-DEC-GA-CALL-RETURN-001; concrete grammar, D09 proofs, D11/D12 and Gate A/B remain open.
- **0.9.0 — 2026-12-25:** Records CYR-DEC-GA-EXPR-BOUNDARY-001 as Accepted within ICP-1 for GA-10/11/12 and reconciles the decision log for the accepted GA-06/07/08/09/13 call profile. Int64-only results, no source locals, and the exact ParameterReference/DirectCallResult context allowlist are normative within ICP-1. Concrete grammar and Gate A/B remain open.
- **0.8.1 — 2026-12-25:** Corrects residual stale wording in the D05/D06–D08 dependency clauses and grammar-audit follow-up after the call/return/effect decision. The non-empty-list semantic rule is Accepted; its concrete grammar remains Open.

- **0.6.0 — 2026-12-25:** Records CYR-DEC-GA05-D05-001 as Accepted within ICP-1: annotations only on ordinary function parameters/results and value-expression node kinds limited to ParameterReference/DirectCallResult. Call argument contexts, concrete grammar, return placement, effects and normal-return evidence remain separately owned and open. GA-05 and Gate A/B remain Open; no frontend/lowering implementation authorized.

- **0.4.0 — 2026-12-25:** Records CYR-DEC-GA05-DROP-001 as Accepted for the exact ICP-1 Int64 type-level absence of ownership-bearing payload, embedded references and user Drop. Function-level D09 proof scope/coverage/schema/validator, exceptional cleanup, effects and normal-return contracts remain Open. Place/Cleanup producer authorities are selected by CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001; no proof is yet issued and no analysis omission or implementation is authorized.
- **0.3.0 — 2026-12-25:** Records CYR-DEC-GA05-TRANSFER-001 as Accepted for bounded D06/D07/D08 logical binding/transfer/result semantics; separates semantic invariants from unresolved grammar, call/return eligibility and D09 proof. Corrects §4 subsection numbering. D05, D09, D11/D12, Gate A/B remain Open; no frontend/lowering implementation authorized.
- **0.2.0 — 2026-12-25:** Records CYR-DEC-GA05-TYPE-CORE-001 as Accepted for D01/D02/D03/D04/D10 within ICP-1; rewrites §4 to distinguish accepted type-core clauses from remaining D05/D09/D11/D12 blockers. Gate A/B remain Open; no frontend/lowering implementation authorized.
- **0.1.0 — 2026-12-24:** Initial new-authority document created under owner-selected Path B. Establishes authority provenance, status vocabulary, bounded scope candidate, grammar/type/call/diagnostic blockers and gate exit criteria. No proposed semantic clause is silently promoted to Accepted.


## 14. GA-05 and grammar audit follow-up — 2026-12-24

Added two review artifacts under the Path B authority: `Cyrastra_P1_01_GA05_Closure_Worksheet_v0.1.0.md` and `Cyrastra_P1_01_Grammar_Consistency_Audit_v0.1.0.md`. The worksheet reconciles accepted ICP-1 premises against the still-open detailed D01–D12 decisions. The grammar audit identified an internal inconsistency: optional empty parameter/argument lists were admitted syntactically although the return-expression domain and acyclic-call restriction provided no terminal value for a zero-parameter function. CYR-DEC-GA-CALL-RETURN-001 now resolves this semantic contradiction by requiring at least one parameter per function and exact non-empty call arity. The concrete grammar production implementing that restriction remains Open; namespace, lexical and diagnostic details also remain Open. Gate A/B remain Open.


## 15. D09 applicability and proof-subject decision — 2026-12-25

Accepted CYR-DEC-P1-01-D09-PROOF-SCOPE-001. The complete ICP-1 source construct inventory and independent PlaceNonApplicability/OwnershipCleanupNonApplicability proof subjects are now fixed, including one normal source exit per function and transitive same-unit call coverage. D09 evidence schemas, validators, proof issuance and implementation remain open Gate B contracts; GA-05 remains Open pending D11/D12. No implementation authorized.


## 16. D09 proof-scope status — 2026-12-25

CYR-DEC-P1-01-D09-PROOF-SCOPE-001 closes the ICP-1 applicability inventory and exact proof subjects only. Proof schemas, validators, issuance and implementation remain Open; GA-05 remains Open for D11/D12 and Gate A/B remain Open.


## 17. D11 concrete type identity and mapping entry — 2026-12-25

Accepted CYR-DEC-P1-01-D11-TYPE-IDENTITY-001. ICP-1 now has concrete, distinct SourceTypeId and LogicalIRTypeId tuple schemas and one explicit versioned mapping from the exact canonical Int64 source identity to a backend-independent signed-64 logical IR type. Identity generations are separate from CompilationSnapshotId; mapping results and consuming facts remain snapshot-bound. Collision, canonicalization, compatibility and fail-closed rules are defined. Serialized encoding, registry implementation, LLVM carrier and D12 ABI/Smart Passing route remain open. GA-05 and Gate A remain open; no implementation authorized.


| 2026-12-25 | ICP-1 GA-05 D11 concrete identity and mapping entry | Accepted — CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 | Exact SourceTypeId and LogicalIRTypeId tuple schemas, generation/snapshot separation, collision rules and the sole Int64-to-signed-64 logical IR mapping; serialization and implementation remain open |


## 18. D12 Windows x64 ABI profile and ABI-only route — 2026-12-25

Accepted CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001. ICP-1 now has a versioned Microsoft x64/COFF ABI profile, LLVM i64 backend carrier for the signed-64 logical type, positional RCX/RDX/R8/R9 and stack argument classification, 32-byte shadow space, 16-byte stack alignment, RAX scalar result and register/unwind obligations. The explicit ABI-only route is selected for ICP-1 direct calls; PPP is not required for this trivial scalar route, and no-call is rejected because direct calls are admitted. Smart Passing remains available for future nontrivial profiles; SP-031 remains open globally. ABI implementation and conformance remain open; no implementation authorized.


## 19. D09 evidence schema and validation proposal — 2026-12-25

The accepted D09 applicability and proof subjects remain defined by CYR-DEC-P1-01-D09-PROOF-SCOPE-001. The proposed Gate B evidence contract is recorded in [P1-01 D09 Proof Evidence Schema and Validation Contract v0.1.6](Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.6.md). It proposes distinct immutable evidence envelopes for PlaceNonApplicability and OwnershipCleanupNonApplicability, family-specific coverage manifests, fail-closed result states, snapshot/dependency binding, independent coverage validation and separate VLU acceptance.

This is a non-normative engineering proposal, not an accepted owner decision. It does not choose ID encodings, cache keys, serialization, pass APIs or VLU capability representation; those remain CYR-DOC-0085/0086/0088-owned. D09 proof issuance remains Open. No proof instance, compiler implementation or implementation authorization is claimed. GA-05 and Gate A/B remain Open.


## 20. D09 evidence state separation clarification — 2026-12-25

The referenced D09 evidence proposal was refined to v0.1.1. It now distinguishes immutable producer outcomes, independent validator verdicts and externally queried freshness. NotRun/Missing are lookup states; Stale is a validation state. Place and cleanup have separate validation contracts even if they share internal validation utilities. This remains a non-normative Gate B proposal; D09 proof issuance remains Open.


## 21. D09 source-unit proof scope and VLU granularity — 2026-12-25

The D09 evidence proposal v0.1.2 clarifies that Place and cleanup proofs remain complete source-unit scoped even if a future VLU uses function-level lowering units. A function VLU must retain its parent SourceUnitId/module-validation context and validate membership in the complete source-unit proof coverage; it cannot narrow or reissue the proof. VLU-01 remains open. This is a non-normative Gate B clarification; D09 proof issuance remains Open.


## 22. D09 and accepted function-VLU/module-context reconciliation — 2026-12-25

CYR-DEC-0088-VLU-001 v0.2.0 already accepts VLU-OD-01 (one VLU per source function) and VLU-OD-08 (separate immutable module-validation context). Any earlier statement that VLU-01 remains open is superseded by that accepted owner decision. D09 proofs remain scoped to the complete typed source unit; each function VLU must validate membership in the full unit-level proof coverage and separately consume the Accepted module context. The D09 proposal v0.1.3 also changes the unit identity field to an opaque reference resolved by CYR-DOC-0086, without creating a competing SourceUnitId.

This is a reconciliation of accepted architecture and a non-normative D09 proposal. It does not close SESSION-001, FRONT-001…025, VLU-03/04/05/09/10, LOWER-001/014 or proof issuance.


## 23. D09 canonical unit-identity wording correction — 2026-12-25

D09 evidence proposal v0.1.4 removes residual claims that CYR-DOC-0086 already defines SourceUnitId. The current 0086 v0.2 identity inventory names Compilation Unit ID and leaves exact identity mapping/encoding open under SESSION-001. D09 therefore requires an opaque reference resolved by the 0086-owned canonical unit-identity contract and creates no parallel ID. The function-VLU/module-context reconciliation from v0.1.3 is retained.


## 24. D09 snapshot and producer-result identity ownership — 2026-12-25

D09 evidence proposal v0.1.5 replaces assumed `CompilationSnapshotId`, `EvidenceId` and `issued_at_revision` fields with opaque references resolved by their actual owners: snapshot identity through CYR-DOC-0086; producer-result identity and publication generation through CYR-DOC-0085, bound to the 0086 session/snapshot context. The exact canonical field names, schemas and encodings remain Open under SESSION-001 and FRONT-005/018. No new identity domain is introduced.


## 25. D09 canonical identity wording final reconciliation — 2026-12-25

D09 evidence proposal v0.1.6 consistently uses opaque references to canonical snapshot and compilation-unit identities under CYR-DOC-0086, and producer-result/publication-generation identities under CYR-DOC-0085. It does not assume finalized field names such as CompilationSnapshotId, SourceUnitId or EvidenceId. SESSION-001 and FRONT-005/018 remain Open.


## 26. SESSION-001 / FRONT-005 / FRONT-018 identity-publication reconciliation — 2026-12-25

The cross-specification audit [SESSION-001, FRONT-005 and FRONT-018 Identity/Publication Reconciliation Audit](../Cyrastra_Gate_B_SESSION001_FRONT005_FRONT018_Identity_Publication_Reconciliation_Audit_2026-12-25.md) identifies four unresolved hosting boundaries: candidate source/compilation snapshot vocabulary versus the generic 0086 Snapshot ID; SESSION-001 versus SESSION-002 compilation-unit identity ownership; FRONT-005 producer-result identity versus FRONT-018 publication-generation identity; and FRONT-018 pass-local transactional mutation versus atomic result publication.

D09 v0.1.6 remains the current non-normative evidence schema and correctly uses opaque owner-resolved references. Its source-unit reference cannot become resolvable until SESSION-002 is settled; producer-result and publication-generation references depend on FRONT-005/018. No new identity field, ID encoding, cache key or transaction primitive is accepted. All referenced decisions and proof issuance remain Open.


## 27. Stage 0 source-handle versus durable identity boundary — 2026-12-25

The v0.1.1 identity/publication audit now includes a source-level inspection of `CompilationSession`, `FrontendInvocation`, `SourceManager` and `SourceId`. The current SourceManager identity is a process-local atomic allocation, and SourceId is a manager-qualified local file index. These are valid in-memory ownership handles only; they are not durable compiler/session/snapshot/unit/source-revision identities or persistent cache keys.

The existing implementation tests establish session-local source/diagnostic/AST/name-table isolation and reject foreign source handles/spans. They do not establish canonical snapshot binding, target context, dependency closure, producer-result publication or cross-session reuse. No replacement of the current internal SourceId is required; a future 0086-owned durable identity mapping must remain separate and explicit.


## 28. SESSION-001 conceptual identity semantics — 2026-12-25

Accepted CYR-DEC-SESSION-001-IDENTITY-001 establishes the conceptual separation of CompilerContextId, CompilationSessionId and SnapshotId in CYR-DOC-0086. CompilerContextId identifies a context instance, CompilationSessionId identifies a compilation request/lifecycle, and SnapshotId identifies an immutable admitted-input binding. None is interchangeable with process identity, cache identity, source revision, compilation-unit identity, target/configuration context or dependency graph revision.

This decision is a Gate B hosting contract and does not alter source-language semantics. Concrete identity formats/encoding, source revision/snapshot canonicalization, target context versioning and compilation-unit identity remain Open under SESSION-001/002/007/008. No implementation authorization is implied.


## 29. SESSION-002 ICP-1 compilation-unit identity — 2026-12-25

Accepted CYR-DEC-SESSION-002-UNIT-001 records the hosting identity boundary already implied by the accepted ICP-1 one-physical-source-file-per-invocation rule: exactly one physical source file forms exactly one compilation unit per invocation. The canonical hosting identity is 0086 CompilationUnitId, distinct from source file identity, source revision and snapshot identity. The identity is opaque and snapshot-scoped within ICP-1; concrete allocation/encoding and source revision policy remain Open.

The older `SourceUnitId` wording in P1-01 records is descriptive, not a second canonical ID. This is a Gate B hosting decision and does not change source-language syntax or semantics.


## 30. SESSION-007/008 source and target identity boundary — 2026-12-25

Accepted CYR-DEC-SESSION-007-SOURCE-SNAPSHOT-001 and CYR-DEC-SESSION-008-TARGET-CONTEXT-001 define hosting/build identity boundaries without changing ICP-1 source syntax or source-language semantics:

- SourceFileId identifies a logical source resource; SourceRevision binds exact admitted bytes; SourceSnapshotId binds source-semantic inputs and generated-source provenance.
- SESSION-001 SnapshotId is the complete compilation-input view; it binds the applicable source snapshot, target context, compilation unit, dependency graph and admitted build inputs. CompilationSnapshotId is not a second canonical identity.
- TargetContextId identifies the immutable versioned target/ABI/backend context. Target-only changes invalidate target-dependent ABI/physical results, not source-semantic facts whose complete dependency closure excludes target dimensions.
- Source paths are locators, not source identity or content revision. Generated source requires generator/version/input provenance.

These are Gate B hosting decisions only. Concrete ID encodings, hashing, serialization, persistence, source rename/move behavior, target descriptor canonicalization and cache reuse remain Open. No source-language behavior or implementation authorization changes.


## 31. SESSION-009 environment and external-tool input boundary — 2026-12-25

Accepted CYR-DEC-SESSION-009-ENV-INPUT-001 defines a Gate B hosting/build boundary without changing ICP-1 source syntax or source-language semantics:

- Environment and external-tool state is default-deny for reusable results.
- Every input capable of affecting a reusable result must be explicitly admitted and represented in that result's dependency closure.
- Undeclared environment/filesystem/clock/locale/process/external-tool influence makes the affected result non-reusable.
- Changes invalidate only dependent results and transitive dependents; unknown dependency impact is conservative.
- Secret values must not enter ordinary snapshot descriptors, diagnostics, logs or cache metadata. Secret-dependent results are non-reusable across sessions/processes absent a future secure protocol.
- External-tool outputs require exact tool/version, invocation/configuration, input and consumed-output provenance.

Concrete schemas, allowlist syntax, sandboxing, secure secret protocol and cache/reproducibility implementation remain Open. No source-language behavior changes.


## 32. D09 evidence schema reconciliation with source/target/environment identity — 2026-12-25

The non-normative [P1-01 D09 Proof Evidence Schema and Validation Contract v0.2.0](Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.8.md) reconciles the accepted D09 proof subjects with SESSION-007/008/009:

- D09 evidence binds both the complete canonical snapshot identity and the source-semantic snapshot identity, while keeping source revision and source provenance distinct.
- TargetContextId is separate; target-only changes do not invalidate D09 by default.
- Environment and external-tool inputs are default-deny and must be explicitly declared when consumed. Secret-dependent results are not reusable across sessions/processes absent an approved secure protocol.
- The accepted D09 decision's historical CompilationSnapshotId wording resolves to the opaque canonical snapshot reference owned by CYR-DOC-0086; it does not create an identity field or domain.

This cross-reference does not promote the schema proposal to normative authority, close SESSION-001/009, issue proofs, or authorize implementation. D09 applicability and proof subjects remain as accepted; proof schema, validation algorithms, and issuance remain Open.


## 33. D09 immutable proof reuse across target-only snapshot changes — 2026-12-25

D09 evidence schema proposal v0.1.9 clarifies the SESSION-008 boundary: each proof remains immutable and retains its issuing complete snapshot identity. A later consuming snapshot may reuse it only after CYR-DOC-0086 independently validates that the source-semantic snapshot and every declared D09 dependency remain compatible. TargetContextId is excluded by default; target-only changes may preserve D09 validity while target-dependent ABI/lowering results are invalidated. The proof is not rewritten or reissued. This is not a generic cross-snapshot reuse permission.

This is a non-normative schema reconciliation. CYR-DOC-0086 owns compatibility validation; proof issuance and implementation remain Open.


## 34. D09 issuing snapshot versus VLU consuming snapshot — 2026-12-25

D09 evidence schema proposal v0.2.0 clarifies that immutable proof records retain their original issuing snapshot identity. A VLU is bound to its current consuming snapshot and may consume those proofs only after CYR-DOC-0086 independently validates source-semantic snapshot and complete declared dependency compatibility. The Place and cleanup proofs must cover the same exact typed source unit and source-semantic snapshot; their complete-snapshot references may differ only under an explicitly validated compatibility transition. No proof is rewritten or reissued.

This is a non-normative schema reconciliation; it does not close SESSION-001, VLU implementation or D09 proof issuance.


## 35. D11 logical identity, IR entity handle and ABI integration — 2026-12-25

The non-normative D11/IR/ABI integration audit identifies an important unresolved bridge: D11's stable, snapshot-independent LogicalIRTypeId is not automatically interchangeable with CYR-DOC-0094's currently described compilation/module-scoped IR Type ID handle. TYPE-001/002 and the CYR-DOC-0089/0094 integration must define the exact entity/reference resolution, handle scope and table ownership before implementation.

The audit also reconciles CYR-DOC-0088 v0.2's stale statement assigning source-to-IR mapping to 0094. Proposed CYR-DOC-0088 v0.3 now assigns the mapping relation and preservation contract to 0088, while 0094 owns logical IR type entities/references and type semantics, consistent with CYR-DEC-TYPE-MAP-001 and 0094 §17.

D12 remains an accepted bounded ICP-1 Windows x64 ABI profile and ABI-only call route, not closure of the complete CYR-DOC-0095 ABI schema. No source-language semantics changed; Gate A/B remain Open.


## 36. Conformance fixture identifier uniqueness correction — 2026-12-25

A post-publication uniqueness check found that the two newly added D12 integration fixtures reused existing identifiers P1-ABI-020 and P1-ABI-021. The fixtures are now uniquely named P1-ABI-022 and P1-ABI-023 in Conformance Matrix v0.2.42. The matrix contains 341 unique scenario identifiers; all remain Blocked. No source semantic or ABI decision changed.


## 37. Final D12 fixture identifier collision correction — 2026-12-25

A second uniqueness pass showed that P1-ABI-022 and P1-ABI-023 were also already allocated to earlier D12 scenarios. The two new integration fixtures are therefore assigned P1-ABI-024 and P1-ABI-025 in Conformance Matrix v0.2.41. Existing P1-ABI-020…023 remain unchanged. The matrix now has 341 unique identifiers. All remain Blocked.


## 38. D12 integration fixture IDs — final unused allocation — 2026-12-25

The matrix audit showed P1-ABI-024 and P1-ABI-025 were already occupied by earlier D12 fixtures. The two new integration cases now use P1-ABI-026 and P1-ABI-027 in Conformance Matrix v0.2.42. All existing P1-ABI-020…025 remain unchanged. The matrix contains 341 unique identifiers, all Blocked.


## 39. D11 mapping and IR type-reference ownership reconciliation — 2026-12-25

The non-normative D11 integration audit v0.2.0 now includes CYR-DOC-0089 v0.3. The accepted type pipeline is explicitly layered: SourceTypeId → LogicalIRTypeId through the CYR-DOC-0088 mapping rule → context/module-scoped IR Type entity/reference under CYR-DOC-0089/0094 → target ABI classification under CYR-DOC-0095/D12.

The stable LogicalIRTypeId is not interchangeable with the context-scoped IR Type ID handle. TYPE-001/002 must define the exact relation, scope, table ownership, allocation and lifetime before implementation. No duplicate identity domain or serialized encoding is introduced. CYR-DOC-0088/0089 v0.3 remain Draft/Proposed.


## 40. Bounded ICP-1 IR Type entity resolution — 2026-12-25

Accepted CYR-DEC-P1-01-IR-TYPE-ENTITY-001 resolves the ICP-1 relationship between stable LogicalIRTypeId and a context/module-scoped TypeId handle. Each live IRModule owns its own type table keyed by full LogicalIRTypeId; the table contains one immutable signed-64 entity per logical identity. 0088 mapping yields LogicalIRTypeId; 0094 resolves it to a module-local TypeId; 0089 typed SSA values reference that TypeId. CYR-DOC-0094 v0.3 partially resolves TYPE-001/002 for ICP-1; CYR-DOC-0089 v0.4 records the consumer boundary. Handle encoding, allocation, serialization, reclamation and future type inventory remain Open.


## 41. Accepted ICP-1 GA-16 public codes and cycle grouping — 2026-12-25

CYR-DEC-GA16-DIAGNOSTIC-CODES-001 accepts the stable ICP-1 public diagnostic code registry, additive code compatibility policy, 1-based line and byte-column presentation, deterministic one-diagnostic-per-SCC cycle grouping and exact lexer/parser fail-fast alignment.

The accepted parser contract is fail-fast: one syntax diagnostic, no parser recovery, no partial AST publication and no downstream semantic pass after parser failure. The accepted lexer contract emits one diagnostic for the first unsupported byte and stops. Canonical byte spans remain authoritative. Tabs count as one source byte column; display expansion remains Open.

Remaining Open: localized message catalogue/parameters, renderer and source excerpts, display columns/tab expansion, external UTF-16/LSP conversion, independent-error precedence, duplicate-event suppression identity and historical CYR-DOC-0008 recovery/replacement. This is ICP-1 only; no full-language diagnostic taxonomy is implied.


## 42. GA-16 presentation-coordinate clarification — 2026-12-25

The accepted CYR-DEC-GA16-DIAGNOSTIC-CODES-001 presentation coordinates are 1-based logical line and 1-based source-byte column, derived from canonical half-open byte spans. LF and CRLF each advance one logical line; tabs count as one source byte column. EOF maps to the insertion position after the final source byte. These values do not claim terminal/editor display columns. Tab-stop expansion, display width, source excerpts/carets and external UTF-16/LSP conversion remain Open.
