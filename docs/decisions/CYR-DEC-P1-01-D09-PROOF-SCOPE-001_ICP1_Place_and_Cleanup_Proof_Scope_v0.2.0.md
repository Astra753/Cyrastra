# Cyrastra — ICP-1 D09 Place and Ownership-Cleanup Proof Scope

**Decision ID:** CYR-DEC-P1-01-D09-PROOF-SCOPE-001  
**Date:** 2026-12-25  
**Authority:** Project technical decision under the owner's explicit delegation to accept verified, bounded engineering decisions  
**Scope:** GA-05 D09; ICP-1/P1-01 only  
**Status:** Accepted applicability and proof-subject contract; concrete evidence schemas, validator algorithms, proof issuance and implementation remain Open  
**Branch:** develop

## 1. Decision

Accepted: the ICP-1 source construct inventory and exact proof subjects below are the complete applicability boundary for the two independent D09 proof families:

1. `PlaceNonApplicability`, produced solely by Frontend Profile Conformance Analysis under CYR-DEC-GATEB-PLACE-NA-001.
2. `OwnershipCleanupNonApplicability`, produced solely by Source Ownership/Drop Cleanup Analysis under CYR-DEC-GATEB-CLEANUP-NA-001.

The decisions are profile-scoped. They do not declare Place or ownership/Drop machinery unnecessary in Cyrastra generally, and they do not authorize omitting either proof family from the P1-01 lowering gate.

## 2. Normative source envelope

The closed source envelope is the accepted CYR-SPEC-P1-01 v0.40.0 and CYR-P1-01-CONCRETE-GRAMMAR v0.1.0, including:

- one or more ordinary free-function declarations in one source unit;
- one or more immutable, explicitly Int64-typed parameters per function;
- one explicit Int64 result annotation per function;
- exactly one executable return statement per function;
- a return operand that is either a same-function parameter reference or one statically resolved direct-call result;
- direct calls only to same-unit functions, with exact non-empty positional arguments that are parameter references of the caller;
- whole-unit declaration collection, forward calls, and a complete acyclic call graph;
- empty source-effect set and compositional source normal-return evidence under GA-13.

The accepted lexical and concrete grammar contracts reject all other source forms. The semantic inventory also excludes locals/source storage, mutable bindings, address/reference/pointer/capability forms, borrowing/reborrowing, mutation, projections, aggregates, partial initialization/moves, user-defined Drop, literals, operators, control flow, closures, function values, indirect/external/cross-unit calls, async/suspension, unsafe and FFI.

A syntax allowlist alone is never sufficient: each proof producer must inspect the complete resolved and typed subject and fail closed on unsupported, unresolved, ambiguous, invalid, recovery, partial or stale members.

## 3. PlaceNonApplicability subject and applicability catalog

The exact proof subject is the complete typed source unit for one immutable compatible compilation snapshot, including every function declaration, parameter declaration/binding, annotation, resolved reference, call edge, argument position, logical call result, return operand and source provenance item.

The applicability disposition for every admitted role is:

| Source role | Place disposition | Required retained identity/fact |
|---|---|---|
| Function declaration/signature | No source Place operation | Function declaration identity, signature and snapshot provenance |
| Parameter declaration/binding | No source Place; D06 defines an immutable logical value binding | ParameterId/Symbol identity and exact SourceTypeId |
| ParameterReference | Value read, not a Place/address operation | Resolved parameter identity, source span and exact source type |
| Direct-call target | Call resolution, not a source storage operation | Exact same-unit callee identity and signature |
| Call argument | Logical by-value transfer under D07 | Ordered argument-to-formal mapping and source/type provenance |
| DirectCallResult | Logical result value under D08 | Exact call identity, result SourceTypeId and provenance |
| ReturnStatement/return operand | Logical by-value result transfer | Exact operand/result type and source provenance |
| Function exit | No source Place operation is introduced by exit | Function and normal-return evidence identity |

The producer must explicitly classify every typed operation and value role. The profile proof may not erase declaration/binding identity, replace it with an SSA identifier, infer applicability from LLVM type/carrier, or claim positive Place/initialization/Move/borrow facts. If any admitted or future operation requires a Place, this proof route is rejected for that subject; the operation must be excluded or handled by positive Place/ownership analysis.

## 4. OwnershipCleanupNonApplicability subject and coverage

The independent cleanup proof subject is the same complete source unit and snapshot, but its obligations are different. It must enumerate and cover:

1. every parameter value at function entry;
2. every ParameterReference value occurrence;
3. every argument transfer at each direct-call boundary, with exact callee, formal position and type;
4. every DirectCallResult value;
5. every returned value and its transfer to the caller;
6. every function's source execution path and required source ownership exits;
7. every transitive callee dependency used by a call-returning function.

For every covered value/operation role, the producer must establish that the exact canonical ICP-1 Int64 SourceTypeId has the accepted no-reference/no-capability/no-ownership-payload/no-user-Drop property from CYR-DEC-GA05-DROP-001, and that D06–D08 transfer semantics plus the closed operation/call inventory introduce no source ownership/Drop obligation. The type-level property is necessary but never sufficient by itself.

### 4.1 Required exit coverage

The accepted ICP-1 source execution profile has one executable return statement per function, no branch/loop/early-return/fallthrough construct, and an acyclic same-unit call graph. GA-13 requires complete compositional normal-return evidence for every admitted call. Accordingly, the source ownership-cleanup proof must cover the single normal source function-exit path and every value transfer leading to it.

This is not a claim that the process cannot fail. Hardware faults, process termination, resource exhaustion and other host/environment failures are outside the source-level normal-return guarantee. Panic, throw, unwind, abort, cancellation, runtime stack/resource cleanup and exceptional runtime exits are not discharged by this proof and must remain represented by their independently owned effect/runtime/IR contracts wherever applicable.

If future source semantics introduce another source exit, exceptional continuation, cleanup-bearing operation or ownership-bearing value, the proof must be revised or rejected; it cannot silently inherit this coverage.

## 5. Independence and non-substitution

The two results are independent and both are required where their consumers require them:

- PlaceNonApplicability establishes only that the exact admitted typed roles do not require source Place-dependent semantics.
- OwnershipCleanupNonApplicability establishes only that the exact admitted source values/operations/exits create no source ownership/Drop cleanup obligation.
- A Place result cannot discharge a Drop/cleanup obligation.
- A cleanup result cannot establish that Place, initialization, Move or borrow facts are unnecessary.
- GA-13 effect/normal-return evidence cannot substitute for either D09 result.
- Int64's type-level no-Drop property cannot substitute for function-level cleanup coverage.
- LLVM carrier, ABI class, register/stack placement, spills and backend temporaries are not source Place or source cleanup evidence.

## 6. Snapshot, completeness and invalidation

Both results must bind to the exact compatible canonical complete SnapshotId, CompilationUnitId, P1-01 profile/semantic-contract generation, source/type/binding/call/operation provenance, producer identity/version and declared dependency closure.

Any change to source bytes, lexical/grammar/profile authority, declarations, bindings, SourceTypeId, signatures, operations, call targets/arguments, call graph, source execution/exit semantics, ownership rules, producer schema or transitive dependency invalidates the affected result unless an independently approved and validated preservation rule applies. Unknown mutation impact means invalidation.

The evidence must distinguish Missing, Unknown, Unsupported, Invalid, Stale, Cancelled, InternalFailure, Conflicting and partial states. None is success. A consumer validates provenance, complete coverage, authority and freshness; it cannot manufacture or widen either result.

## 7. Explicitly open implementation contracts

This decision does not define:
- serialized/in-memory proof schemas, IDs, field layouts, pass IDs or cache keys;
- CFG encoding, exit-node representation or analysis algorithms;
- validator APIs, diagnostic taxonomy or VLU capability representation;
- lowering/IR preservation records or proof transport representation;
- any C++ implementation, test harness implementation or proof instance.

Those remain Gate B contracts. Gate A remains Open because D09 proof issuance/validation and remaining GA-16 presentation/precedence subcontracts are incomplete; D11/D12 bounded design decisions and the accepted GA-16 code/coordinate/SCC subcontracts do not close their implementation/conformance obligations. No frontend, Place/ownership, cleanup, VLU, lowering, PPP or backend implementation is authorized by this decision.

## 8. Reopening criteria

Reopen this decision if ICP-1 admits any mutable/addressable parameter, local storage, reference/borrow/pointer/capability, aggregate/projection, ownership-bearing type, user Drop, ownership-creating/transferring operation, external/indirect call, additional source exit, exceptional source control flow, async/suspension or other operation not explicitly covered above.

## 9. Changelog

- **0.1.0 — 2026-12-25:** Accepts the complete ICP-1 D09 applicability inventory and independent Place/cleanup proof subjects, including source normal-exit coverage. Evidence schemas, validators, proof issuance and implementation remain Open; no implementation authorized.


## 10. Current source and identity authority reconciliation — 2026-12-25

The admitted source envelope is now referenced through CYR-SPEC-P1-01 v0.40.0. The bounded lexical and concrete grammar authorities remain CYR-DEC-P1-01-LEX-001 and CYR-DEC-P1-01-GRAMMAR-001. Their later GA-16 diagnostic additions do not expand the source construct inventory accepted by this D09 decision.

Identity terminology is reconciled with CYR-DOC-0086:
- CompilationUnitId is the accepted ICP-1 compilation-unit identity concept under SESSION-002; no parallel SourceUnitId domain is introduced.
- SnapshotId is the canonical complete compilation-input snapshot identity; the source-semantic snapshot and source revision remain separate identity domains under SESSION-007.
- D09 producer-result identity and publication generation remain owned by CYR-DOC-0085.
- Immutable proof issuing-snapshot references and VLU consuming-snapshot compatibility are validated under CYR-DOC-0086; proof records are not rebound or reissued.

The original §7 remains controlling: evidence schemas, validator algorithms, CFG encoding, exit-node representation, proof issuance and implementation remain Open. D11/D12 bounded design decisions and GA-16 code/coordinate/SCC decisions are no longer listed as unaccepted prerequisites, but their implementation/conformance and remaining GA-16 presentation subcontracts remain open. Gate A and Gate B remain Open.

- **0.2.0 — 2026-12-25:** Reconciles the accepted D09 proof scope with the current source authority v0.40.0, canonical CompilationUnitId/SnapshotId ownership and current Gate A status. No schema, validator or proof issuance is accepted; no implementation authorized.
