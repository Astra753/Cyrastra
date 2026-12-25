# Cyrastra — ICP-1 Int64 Ownership Payload and Drop Property

**Decision ID:** CYR-DEC-GA05-DROP-001  
**Version:** 0.2.0  
**Date:** 2026-12-25  
**Authority:** Project technical decision under the owner's explicit delegation to accept verified, bounded engineering decisions  
**Scope:** Exact canonical built-in ICP-1 Int64 type only  
**Status:** Int64 type property Accepted; EA-10/EA-11 producer authorities selected by CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001; function-level proof scope/coverage/schema/validator and cleanup/exit contracts remain Open; GA-05 remains Open/blocking  
**Branch:** develop

## 1. Review basis

Reviewed CYR-SPEC-P1-01 v0.5.0, CYR-DEC-GA05-TYPE-CORE-001, CYR-DEC-GA05-TRANSFER-001, CYR-DEC-GATEB-PLACE-NA-001, CYR-DEC-GATEB-CLEANUP-NA-001, the GA-05 D06–D09 boundary audit, the Gate B Place/Ownership NonApplicability Proof Audit (especially its ICP-1 applicability review), the Gate B evidence producer authority matrix and the Gate B Place/ownership dependency contracts.

The decision is deliberately limited to the exact built-in mathematical integer type already defined by D01–D03. It does not infer semantic properties from an LLVM carrier, byte width or backend layout.

## 2. Accepted type-level property

**Accepted:** the exact canonical built-in ICP-1 Int64 type:

1. contains only its abstract signed 64-bit mathematical integer value as source-semantic payload;
2. contains no embedded reference, pointer, capability, ownership-bearing subobject or hidden source-level resource handle;
3. has no user-defined destructor, finalizer or Drop operation;
4. creates no per-value source ownership/Drop destruction obligation when a value is created, passed, read, forwarded or returned under the accepted D06–D08 logical value semantics.

This is a property of the exact canonical built-in source type identity under the compatible CYR-SPEC-P1-01 profile generation. It does not apply to user-defined wrappers, aggregates, tagged values, references, handles or any other type, even if a future backend happens to represent one using the same LLVM carrier or machine width.

The property follows from the accepted source type being a primitive mathematical integer, not from its current LLVM representation. The backend may use any representation satisfying the accepted source value semantics.

## 3. What this decision does not establish

This is **not** a proof that Place/ownership analysis is globally inapplicable to every P1-01 construct or function.

It does not:
- decide whether a parameter binding has a semantic Place root for any future admitted operation;
- use the selected Frontend Profile Conformance Analysis producer for profile-scoped PlaceNonApplicability under CYR-DEC-GATEB-PLACE-NA-001;
- establish that the complete source type/operation inventory is closed;
- establish that every admitted callee belongs to the same closed profile;
- establish absence of borrow/escape until all call forms and argument rules are closed;
- prove function-level source ownership cleanup non-applicability;
- prove absence of runtime stack cleanup, panic, throw, unwind, abort, cancellation or exceptional continuation;
- prove purity, effect freedom, divergence freedom or normal return;
- authorize omission of CFG/effect/exit facts.

## 4. Remaining D09 proof contract

Before a function-level OwnershipCleanupNonApplicability result can be accepted, the compiler must have:

1. a closed and versioned P1-01 type and operation inventory (D05 and related GA decisions);
2. complete typed source/profile conformance for every declaration, expression, call and result in the compilation subject;
3. exact SourceTypeId/profile-generation provenance for every value and signature;
4. a closed eligible call set, with external/indirect/unknown callees rejected or separately specified;
5. complete dependency coverage over all operations that could introduce, transfer or consume an ownership/Drop obligation;
6. an explicit source ownership-cleanup proof scope covering all relevant function exits, independent of PlaceNonApplicability;
7. compiler-owned, fail-closed, snapshot-bound evidence with producer identity, schema version, subject set, dependency closure and invalidation;
8. independent consumer validation; missing, Unknown, Unsupported, Stale, Invalid, Conflicting or partial evidence never becomes success.

The producer authority is selected as Source Ownership/Drop Cleanup Analysis under CYR-DEC-GATEB-CLEANUP-NA-001. The proof's exact subject/exit coverage, API/schema and independent validator remain Open. The proof must not certify exceptional/runtime cleanup absence or normal return.

## 5. Place and cleanup proof families remain separate

- **PlaceNonApplicability** concerns whether Place, initialization, Move/Copy and borrow facts are required by the admitted source constructs. Its profile-scoped producer is Frontend Profile Conformance Analysis under CYR-DEC-GATEB-PLACE-NA-001; exact proof inventory and issuance remain Open.
- **Int64NoDropTypeProperty** is the accepted type-level property in this decision.
- **OwnershipCleanupNonApplicability** concerns whether any admitted function operation/exit can create or consume source ownership/Drop cleanup obligations. Its producer is Source Ownership/Drop Cleanup Analysis under CYR-DEC-GATEB-CLEANUP-NA-001; exact proof coverage and issuance remain Open. It is not inferred from the type property alone.
- **RuntimeExceptionalCleanup / NormalReturn / CallEffects** are separate control-flow/effect/runtime contracts and are not discharged by this decision.

A validator must not widen the accepted Int64 type property into any of the other proof families.

## 6. Implementation boundary

The normative P1-01 authority may state the accepted Int64 no-ownership-payload/no-user-Drop type property. No Place analysis may yet be omitted solely on this basis. No function-level cleanup proof, proof producer, API, pass ID or verifier is authorized. GA-05, Gate A and Gate B remain Open.

## 7. Reopening criteria

Reopen if the exact built-in Int64 source type gains an embedded reference/resource payload, user-defined Drop/finalization, a source-observable destruction event, or any profile feature makes its lifetime/resource behavior observable. A backend carrier change alone is not grounds for reopening.

## 8. Changelog

- **0.2.0 — 2026-12-25:** Reconciles the D09 type-property decision with CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001. Producer authorities are selected; exact proof coverage, schemas, validators and issuance remain Open. Runtime exceptional cleanup, effects and normal-return contracts remain separate. No analysis omission or implementation authorized.
- **0.1.0 — 2026-12-25:** Accepts the exact built-in ICP-1 Int64 type-level absence of ownership-bearing payload and user Drop. Keeps PlaceNonApplicability and function-level ownership-cleanup proof routes, exceptional cleanup, effects and normal-return contracts open. No analysis omission or implementation authorized.
