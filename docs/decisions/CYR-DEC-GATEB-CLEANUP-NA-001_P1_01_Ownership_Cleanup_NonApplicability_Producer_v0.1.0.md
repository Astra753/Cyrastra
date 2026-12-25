# Cyrastra — P1-01 OwnershipCleanupNonApplicability Producer Authority

**Decision ID:** CYR-DEC-GATEB-CLEANUP-NA-001  
**Date:** 2026-12-25  
**Authority:** Project technical decision under the owner's explicit delegation to accept verified, bounded engineering decisions  
**Scope:** Gate B evidence architecture; source ownership/Drop cleanup non-applicability for P1-01/ICP-1  
**Status:** Producer-authority architecture Accepted; exact proof subject, exit coverage, evidence schema, validator contract and proof issuance remain Open  
**Branch:** develop

## 1. Decision

**Accepted:** the sole producer of a P1-01 `OwnershipCleanupNonApplicability` result is a compiler-owned **Source Ownership/Drop Cleanup Analysis**, implemented as a distinct analysis result within the source ownership/Drop analysis domain governed by CYR-DOC-0027 and the shared contract in CYR-DOC-0083. CYR-DOC-0085 coordinates its execution and invalidation.

This is a dedicated proof family and producer result. It is not the PlaceNonApplicability producer and must not be implemented as a Boolean inferred by Profile Conformance, VLU, Smart Passing, ABI lowering or the backend.

## 2. Why this producer is selected

CYR-DOC-0083 §9 defines the Drop-obligation invariant: every initialized owned value has exactly one active obligation unless its type has no Drop behavior or the obligation is transferred/consumed by a defined operation. Its §10 requires ownership analysis to account for operations, control-flow paths and exits. CYR-DOC-0027 remains the source ownership/lifetime semantic authority.

A no-cleanup result is therefore a negative result of the same semantic analysis domain that owns positive Drop obligations. A separate analysis result allows the compiler to prove that the complete subject has no source ownership/Drop obligations without creating a second semantic authority or conflating the result with Place applicability.

The accepted Int64 type property in CYR-DEC-GA05-DROP-001 is a necessary input for the current ICP-1 candidate, but it is not sufficient by itself. The analysis must still prove that every value, operation and admitted call in the subject is covered by the closed profile and cannot introduce an ownership/Drop obligation.

## 3. Producer inputs and completeness obligations

A future proof may be issued only after all of the following are available and current:

1. complete typed source/profile conformance for every declaration, expression, call and result in the proof subject;
2. exact SourceTypeId and profile-generation provenance for every value and signature;
3. the complete admitted type and operation inventory, including explicit treatment of operations that create, transfer, consume or expose ownership obligations;
4. complete call-target and transitive callee coverage for every admitted call; unknown, indirect, external or out-of-profile callees prevent proof unless separately specified by an approved contract;
5. the source ownership/Drop semantics and the applicable Place/ownership facts or independently approved proof needed by the admitted constructs;
6. the complete source control-flow and exit subject required by the approved language/runtime ownership contract;
7. snapshot-bound dependency closure, producer/schema version, and declared invalidation dependencies;
8. independent consumer validation of provenance, completeness, freshness and authority.

The analysis must inspect the full subject, not just declared parameter/result types. A value's type-level no-Drop property does not prove that an operation, call, aggregate, hidden payload, or future profile extension cannot create an obligation.

For the exact ICP-1 built-in Int64, CYR-DEC-GA05-DROP-001 supplies the accepted type-level property: no embedded reference/ownership-bearing payload, no user Drop and no per-value source ownership destruction obligation. The analysis may consume that property only for the exact canonical SourceTypeId and compatible profile generation. It must not generalize from LLVM `i64`, machine width or ABI class.

## 4. Result semantics and fail-closed behavior

The result certifies only that the complete admitted subject has no source ownership/Drop cleanup obligation under the approved source ownership contract.

If the analysis finds an obligation, it must produce the ordinary positive Drop/cleanup facts required by the ownership contract or reject the bounded non-applicability route. It must not issue both a positive obligation and a contradictory non-applicability result for overlapping subjects.

Missing or incomplete inputs, unresolved types/calls, unsupported operations, incomplete CFG/exit coverage, conflicting facts, or stale dependencies prevent a positive proof. Non-success states remain distinguishable; Unknown, Unsupported, Invalid, Stale, Cancelled, InternalFailure, Conflicting or partial evidence never becomes success.

The result is scoped to its exact subject, profile, snapshot, source semantic authority and producer version. Changes to values, types, operations, calls, control flow, exits, profile rules, ownership semantics or producer dependencies invalidate it unless an explicit validated preservation rule applies.

## 5. Place and runtime boundaries

This proof is independent of PlaceNonApplicability:

- PlaceNonApplicability is produced by Frontend Profile Conformance Analysis under CYR-DEC-GATEB-PLACE-NA-001.
- Positive Place, initialization, Move, borrow/reborrow and ownership facts remain with the source Place/ownership analyses.
- OwnershipCleanupNonApplicability is produced by Source Ownership/Drop Cleanup Analysis under this decision.
- A Place proof cannot discharge cleanup obligations, and a cleanup proof cannot establish that Place facts are unnecessary.

The result covers **source ownership/Drop cleanup only**. It does not certify:

- absence of panic, throw, unwind, abort, cancellation or divergence;
- absence of runtime stack cleanup, runtime resource management or process cleanup;
- purity, no I/O, no side effects or normal return;
- that exceptional continuations may be omitted from CFG or IR.

Where the approved source ownership contract requires cleanup on a represented exit, the analysis must account for that exit. Runtime exceptional cleanup and normal-return/effect contracts remain separately owned.

## 6. Authority and lifecycle boundaries

- CYR-DOC-0027 owns source ownership/lifetime/Drop semantics.
- CYR-DOC-0083 owns the shared Place/ownership/Drop representation and IR-boundary contract.
- CYR-DOC-0085 coordinates frontend scheduling, dependencies and invalidation; it does not create the semantic result.
- CYR-DOC-0086 owns compilation snapshot/session identity and compatibility.
- CYR-DOC-0088/VLU validates required evidence and lowering handoff; it does not produce cleanup facts.
- CYR-DOC-0092 owns post-IR analysis lifecycle only; it does not retroactively produce source cleanup facts.
- PPP, ABI lowering and backend cannot create or widen this source proof.

No new global evidence manager, competing pass manager or duplicate source ownership authority is introduced.

## 7. Implementation boundary

This decision selects producer authority only. It does not define the result schema, pass ID, API, dataflow algorithm, CFG encoding, exit taxonomy, cache key or verifier implementation. It does not authorize omitting the general ownership engine for constructs outside the exact proven subset.

GA-05 remains Open/blocking; Gate A and Gate B remain Open. The proof cannot be issued until the source type/operation/call/exit inventory and the required semantic contracts are closed.

## 8. Reopening criteria

Reopen if a future profile admits ownership-bearing values, user Drop, operations that create/transfer/consume ownership obligations, or new exit/cleanup semantics not covered by the producer contract. Such an expansion requires updated positive Drop semantics and proof coverage, not an extension of the existing empty-result claim by inference.

## 9. Changelog

- **0.1.0 — 2026-12-25:** Selects Source Ownership/Drop Cleanup Analysis as the sole producer authority for OwnershipCleanupNonApplicability. Keeps it independent from PlaceNonApplicability and runtime exceptional cleanup. Exact proof scope, exit contract, schema, validator and proof issuance remain Open; no implementation authorized.
