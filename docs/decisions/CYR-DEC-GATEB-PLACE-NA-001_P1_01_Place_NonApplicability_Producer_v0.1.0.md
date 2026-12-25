# Cyrastra — P1-01 PlaceNonApplicability Producer Authority

**Decision ID:** CYR-DEC-GATEB-PLACE-NA-001  
**Date:** 2026-12-25  
**Authority:** Project technical decision under the owner's explicit delegation to accept verified, bounded engineering decisions  
**Scope:** Gate B evidence architecture; profile-scoped PlaceNonApplicability for P1-01/ICP-1  
**Status:** Producer-authority architecture Accepted; exact profile applicability inventory, evidence schema, validator contract and proof issuance remain Open  
**Branch:** develop

## 1. Decision

**Accepted:** the sole producer of a P1-01 profile-scoped `PlaceNonApplicability` result is the compiler-owned **Frontend Profile Conformance Analysis**, coordinated by CYR-DOC-0085.

The analysis must operate on a complete, resolved and typed subject set and apply an explicit, versioned applicability catalog derived from the approved P1-01 source semantics and the Place/ownership authority boundary. It proves only that the exact admitted subject/operation roles do not require Place-dependent semantics under that profile.

This is not a general declaration that Place does not exist in Cyrastra. It is not a replacement for Place/ownership analysis.

## 2. Why this producer is selected

The fact being established is profile membership plus the non-applicability of Place-dependent semantics for every admitted operation in that profile. It is not a positive Place identity, borrow, initialization, Move or Drop fact.

Profile Conformance is therefore the correct producer because it can prove that the *entire* typed subject belongs to a closed, approved operation/type envelope. It can reject any construct outside that envelope before lowering. This is the profile-level proof mechanism already identified in the Place/Ownership Non-Applicability Proof Audit §4.4.

CYR-DOC-0027 remains the source ownership/lifetime semantic authority. CYR-DOC-0083 remains the shared Place/borrow/ownership representation and IR-boundary contract. Those authorities define what would require Place facts; they are not displaced by the producer selection.

The Place/ownership analysis remains the sole producer of positive Place, initialization, Move, borrow/reborrow and ownership facts wherever those facts are applicable.

## 2.1 Distinction from frontend test conformance

The term **Frontend Profile Conformance Analysis** here means a production semantic analysis that checks whether the complete typed source subject belongs to the owner-approved P1-01 language profile and its operation/type applicability catalog. It is not the test/conformance harness owned by CYR-DOC-0087, and it is not CI validation. CYR-DOC-0087 may test the behavior of this producer, but it does not produce the semantic PlaceNonApplicability result.

## 3. Mandatory proof subject and completeness

A future result may be issued only for an exact, closed subject and must cover, at minimum:

1. the approved P1-01 profile identity and semantic-contract generation;
2. every source declaration and binding identity in the compilation subject;
3. every typed expression, operation, call, argument and result admitted by the profile;
4. exact SourceTypeId and signature identity for every relevant value;
5. the approved operation-to-Place-applicability catalog;
6. the complete resolved call/dependency set required by the approved profile;
7. the compatible source compilation snapshot and every transitive semantic dependency;
8. the producer implementation/schema version and its declared dependency closure.

The result is scoped to the enumerated subject and operation roles. It must not be represented as an unqualified function-wide or module-wide Boolean unless the proof explicitly enumerates and validates that complete scope.

Source declaration/binding identity and provenance remain required even where a Place is not applicable. A ParameterId, SymbolId or SourceTypeId is not a Place identity and must not be discarded or conflated with one.

## 4. Required producer behavior

The producer must:

- inspect the complete typed representation, not merely syntax-node presence or an allowlist of parser node kinds;
- reject error, recovery, unresolved, unsupported, ambiguous or partially typed subject members;
- require exact source type/profile identity; LLVM carrier, byte width and ABI class are not evidence;
- require an explicit applicability disposition for every admitted operation/type role;
- reject any operation whose Place requirement is unknown or whose semantics are not covered by the approved catalog;
- reject unsupported address, reference, borrow, mutation, projection, aggregate, pointer, unsafe, FFI, atomic, volatile or other storage-dependent constructs unless separately admitted with their own Place facts;
- prove completeness of the traversal and dependency set before issuing a positive non-applicability result;
- bind the result to the current compatible snapshot and invalidate it when any source, type, operation, call, profile, semantic authority, producer or dependency changes.

A source construct that requires Place facts must be rejected by the bounded profile or analyzed through the ordinary Place/ownership path under a separately approved profile. The profile producer must never manufacture positive Place facts.

## 5. Validation and consumption

The producer result is not self-authenticating. A separate compiler-owned validator at the VLU/lowering boundary must validate:

- declared producer identity and version;
- exact profile and subject coverage;
- source/type/binding/operation provenance;
- snapshot compatibility and transitive dependency closure;
- complete, current, non-conflicting evidence;
- absence of any unsupported or unknown member.

CYR-DOC-0085 coordinates frontend scheduling and invalidation but does not become the semantic producer. CYR-DOC-0086 owns snapshot/session identity and compatibility. CYR-DOC-0088/VLU consumes and validates the accepted result but does not create it. PPP, ABI lowering and backend components cannot produce or widen it.

Missing, Unknown, Unsupported, Invalid, Stale, Cancelled, InternalFailure, Conflicting or partial evidence is non-success and fails closed.

## 6. Boundaries and non-claims

This decision does not:

- close D05 or the complete P1-01 type/operation inventory;
- settle GA-06/07/08/09/13 call, declaration, recursion, evaluation, return or exit rules;
- prove that any current function or source file already satisfies the profile;
- define a proof schema, API, pass ID, cache key or implementation algorithm;
- close PLACE-001…PLACE-025 for the general Cyrastra language;
- prove absence of Drop/ownership cleanup, panic, unwind, cancellation, runtime cleanup, effects, divergence or non-normal return;
- authorize omitting source binding identity, type identity, provenance, CFG/effect facts or required positive Place/ownership analysis;
- authorize frontend, VLU, lowering, PPP or backend implementation.

The exact proof cannot be issued until Gate A closes the applicable grammar and semantic inventory and the relevant call/profile dependencies are complete.

## 7. Reopening criteria

Reopen if the approved P1-01 profile admits an operation whose semantics depend on a Place, storage identity, initialization, mutation, Move/Copy distinction, borrow, alias, projection or address. Any such expansion requires either a revised profile proof catalog or positive Place/ownership facts; it cannot inherit this decision automatically.

## 8. Changelog

- **0.1.0 — 2026-12-25:** Selects Frontend Profile Conformance Analysis as the sole producer authority for profile-scoped PlaceNonApplicability. Preserves CYR-DOC-0027/0083 semantic authority and positive Place/ownership analysis. Exact profile closure, evidence schema, validator and proof issuance remain Open; no implementation authorized.
