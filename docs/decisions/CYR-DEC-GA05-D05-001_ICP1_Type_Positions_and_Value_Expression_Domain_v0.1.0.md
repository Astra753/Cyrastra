# CYR-DEC-GA05-D05-001 — ICP-1 Type Positions and Value-Expression Domain

**Date:** 2026-12-25  
**Version:** 0.1.0  
**Status:** Accepted within ICP-1 / P1-01 only  
**Branch:** `develop`  
**Authority:** Delegated technical-decision authority; cross-checked against CYR-SPEC-P1-01 v0.5.0, CYR-DEC-GA05-TYPE-CORE-001, CYR-DEC-GA05-TRANSFER-001, CYR-DEC-GA05-DROP-001, CYR-DEC-TYPE-MAP-001, the canonical Gate A register, GA-05 proof matrix v0.1.6, call/effects audit and Gate A closure simulation.

## 1. Decision

D05 is Accepted only for the bounded ICP-1/P1-01 profile with the following closed semantic inventories.

### 1.1 Legal source type-annotation positions

The only source positions that may carry a type annotation in ICP-1 are:

1. the declared type annotation of each parameter of an eligible ordinary function;
2. the declared result type annotation of that function.

At both positions, the only admitted source type is the exact canonical, case-sensitive built-in `Int64` identity already accepted by CYR-DEC-GA05-TYPE-CORE-001.

No type annotation is admitted for local declarations, expression ascriptions, casts, generic arguments/parameters, pointer/reference types, aggregate members, fields, patterns, closure parameters, or any other position. Such forms are outside ICP-1; this does not define their future full-language semantics.

### 1.2 Admitted value-expression node kinds

The closed ICP-1 value-expression inventory contains only:

- **ParameterReference** — a resolved reference to a parameter declared by the current function; it denotes the immutable logical value binding, not a Place, address or storage identity.
- **DirectCallResult** — the logical result value of one direct call whose target and signature are resolved under the separately controlled call contract.

The inventory is a semantic node-kind allowlist, not a concrete grammar. A DirectCallResult is not permission for nested calls in argument positions. The contexts in which either node kind may occur, call-target resolution, argument forms/order, forward declarations, recursion, effects, and return/fallthrough rules remain owned by GA-06/07/08/09/13 and must be closed there before implementation.

### 1.3 Explicit exclusions

The following are not admitted as ICP-1 value-producing expression kinds: integer or other literals; arithmetic, comparison, boolean, bitwise or unary operations; casts/conversions/reinterpretations; local-variable reads; assignments; aggregates/constructors; tuple/array/field/index operations; pointer/reference/address operations; dereference; conditional, match, loop or block-tail expressions; closures, function values, indirect calls, and nested call results used as call arguments.

These exclusions are profile boundaries only. They do not remove the corresponding capabilities from the long-term Cyrastra language.

## 2. Context and non-expansion

This decision closes only D05's type-position and value-node inventories. It does not approve:

- concrete tokenization, punctuation, EBNF or parser grammar;
- the syntax or semantics of ordinary direct-call expressions;
- the call argument expression domain or evaluation order (GA-06);
- forward calls or declaration collection (GA-07);
- recursion policy or cycle diagnostics (GA-08/GA-16);
- return placement, fallthrough or normal-return/effect guarantees (GA-09/GA-13);
- parameter-list non-emptiness or the empty-list resolution identified by the Gate A closure simulation;
- function visibility, linkage, or any ABI/Smart Passing route;
- PlaceNonApplicability or OwnershipCleanupNonApplicability proof issuance/schema/validation;
- any implementation authorization.

In particular, the fact that DirectCallResult is an admitted value node does not establish that its callee returns normally. Acyclicity, if later selected, is not a substitute for compiler-owned current normal-return/effect evidence.

## 3. Rationale

The two-node value domain is the smallest coherent semantic surface that exercises parameter binding, statically resolved calls, logical call results and return provenance while avoiding unresolved arithmetic, literal, conversion, local-storage, aggregate and address semantics. Limiting annotations to parameter and result positions aligns with the accepted ICP-1 function-signature model and avoids introducing independent local/expression typing rules.

The context boundary prevents this D05 decision from silently selecting the GA-06 nested-call alternative or the GA-09/GA-13 normal-return profile. It also preserves the identity split between source Type, logical IR Type, LLVM carrier and ABI class.

## 4. Required conformance obligations

The Conformance Fixture Matrix must include, at minimum:

- accept Int64 annotation at a parameter position;
- accept Int64 annotation at a function result position;
- reject a type annotation at every other source position;
- accept a resolved parameter-reference value node;
- accept a resolved direct-call-result node only when GA-06/GA-09 dependencies are approved;
- reject each excluded expression family;
- reject nested direct-call results in argument positions unless GA-06 separately approves them;
- reject unknown, stale, unresolved or mismatched type/node identity rather than applying a permissive fallback.

All scenarios remain Blocked until the relevant grammar, semantic decisions and implementation exist.

## 5. Status effect

D05 is Accepted within ICP-1/P1-01 only. GA-05 remains Open / blocking because D09 function-level proofs, concrete D11 type-ID/mapping entries, D12 physical ABI/Smart Passing route and the remaining cross-layer proof obligations are not closed. Gate A and Gate B remain Open. No source frontend or lowering implementation is authorized. Compiler implementation progress remains 1/10 (10%).

