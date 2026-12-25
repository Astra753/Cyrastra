# Cyrastra — ICP-1 D09 Logical Evidence Schema and Validation Contract Decision

**Decision ID:** CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001  
**Version:** 0.1.0  
**Date:** 2026-12-25  
**Authority:** Project technical decision under the owner's explicit delegation to accept verified, bounded engineering decisions  
**Scope:** GA-05 D09; ICP-1/P1-01 only  
**Status:** Accepted logical evidence schema and validation obligations; concrete hosting interfaces, algorithms, proof issuance and implementation remain Open  
**Branch:** develop

## 1. Decision

Accept CYR-P1-01-D09-EVIDENCE-SCHEMA v0.3.0 as the normative logical evidence schema and validation contract for the two independent ICP-1 D09 proof families:

1. PlaceNonApplicability, produced only by Frontend Profile Conformance Analysis under CYR-DEC-GATEB-PLACE-NA-001.
2. OwnershipCleanupNonApplicability, produced only by Source Ownership/Drop Cleanup Analysis under CYR-DEC-GATEB-CLEANUP-NA-001.

The accepted logical contract includes:
- one shared immutable evidence envelope with owner-resolved typed references;
- separate proof-family payloads and coverage manifests;
- distinct producer outcome, independent validator verdict and externally resolved freshness;
- exact source-unit/profile/snapshot/provenance/dependency scope;
- complete Place-role and cleanup value/transfer/exit coverage;
- fail-closed completeness, state and invalidation semantics;
- independent proof-family validators and non-substitution;
- VLU consumption, module-context membership and atomic acceptance obligations;
- target-independent D09 semantics and validated target-only compatibility;
- per-fact source-to-IR preservation traceability;
- independent schema and producer-version compatibility rules.

This decision accepts logical field meaning and validation obligations only. It does not accept a wire format or authorize implementation.

## 2. Prerequisite authorities

This decision depends on and does not reopen:
- CYR-SPEC-P1-01 v0.40.0 and the accepted lexical/concrete grammar profile;
- CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0 for complete typed source-unit subjects and exact role/exit coverage;
- CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001 for distinct sole producer authorities;
- CYR-DEC-GA05-DROP-001 for the exact canonical Int64 no-ownership-payload/no-user-Drop type property;
- accepted D06/D07/D08 transfer semantics and GA-13 compositional normal-return semantics;
- accepted SESSION-001/002/007/008/009 conceptual identity, compilation-unit, source-snapshot, target-context and admitted-input boundaries;
- accepted VLU-OD-01/04/05/06/07/08/09/10 in CYR-DEC-0088-VLU-001 v0.2.0.

## 3. Shared logical evidence envelope

Each proof result has an immutable logical envelope containing:
- proof-family schema ID/version;
- typed producer-result identity reference and publication-generation reference owned by CYR-DOC-0085;
- proof family and immutable producer outcome;
- exact producer authority and producer/schema version;
- typed producer invocation/pass-result reference;
- canonical complete SnapshotId, CompilationUnitId, source revision and source-semantic snapshot references owned by CYR-DOC-0086;
- exact source profile, lexical/concrete grammar and semantic-authority versions;
- exact D09 proof-scope decision version;
- immutable typed subject manifest;
- explicit direct dependencies, admitted environment dependencies and external-tool dependencies;
- validated transitive dependency-closure reference;
- complete provenance manifest;
- optional external validity-query and non-success diagnostics references.

These are logical typed references. This decision creates no new identity domain, canonical ID spelling, encoding, allocator, hash, cache key or persistence format. The current unit field is compilation_unit_identity_ref, resolving to the accepted conceptual CompilationUnitId domain.

## 4. Proof-family payloads

### 4.1 PlaceNonApplicability

The payload must independently enumerate:
- every function declaration/signature;
- every parameter declaration/binding/annotation;
- every ParameterReference;
- every direct-call target and call edge;
- every ordered argument/formal transfer;
- every DirectCallResult;
- every return operand/statement;
- every source provenance role and transitive same-unit call dependency.

Each role carries exact semantic identity, source provenance, applicable source type/binding identity, catalog rule/version, explicit NoSourcePlaceRequired disposition and dependencies. No positive Place, initialization, Move, borrow, alias or NoAlias fact may be manufactured. Unknown roles or Place-dependent constructs reject this route.

### 4.2 OwnershipCleanupNonApplicability

The independent payload must enumerate:
- every parameter value at function entry;
- every ParameterReference value occurrence;
- every ordered argument/formal transfer at every call;
- every DirectCallResult;
- every returned value and transfer to the caller;
- every transitive same-unit callee;
- every required source ownership exit for each function.

Each value/transfer role carries exact SourceTypeId, value/binding/call/result identity, provenance, transfer role, applicable ownership rule and accepted no-Drop type-property reference, NoSourceOwnershipDropObligation conclusion, and dependencies.

The exit manifest covers the single normal source function-exit path admitted by ICP-1 and GA-13. An additional, exceptional, unknown or unsupported source exit rejects the non-applicability route. Runtime exceptional cleanup, effects, divergence and host/environment failures are not discharged by this proof.

### 4.3 Independence

The two proof families have distinct producers, payloads, validators, dependencies and invalidation. Neither substitutes for the other. GA-13 normal-return evidence and the Int64 type-level no-Drop property are necessary inputs where specified, not substitutes for complete cleanup analysis.

## 5. State and validation contract

Producer outcome is immutable and distinguishes Unknown, Unsupported, Invalid, Cancelled, InternalFailure, Conflicting, Partial, Rejected and Established. NotRun/Missing are lookup states, not proof records.

Independent validation has a separate verdict: NotValidated, Accepted, Missing, Unknown, Stale, Invalid, Conflicting, Rejected, Cancelled or InternalFailure. Freshness/compatibility is resolved against the current owner-controlled snapshot/dependency state and does not mutate the proof.

Only producer outcome Established plus an independent Accepted verdict can satisfy a required proof input. VLU acceptance is a third, separate boundary verdict. Unknown, Missing, Partial, Unsupported, Invalid, Stale, Cancelled, InternalFailure or Conflicting never becomes success.

The independent validator must verify exact schema/family, producer authority/version, invocation/publication references, canonical unit/source/snapshot binding, source/profile/grammar/semantic authority versions, complete subject and role coverage, provenance, dependency closure, allowed environment/tool dependencies, Established producer outcome and current compatible validity.

## 6. Snapshot, invalidation and VLU consumption

- Each proof retains its immutable issuing complete-snapshot reference.
- Both D09 proofs cover the same exact typed CompilationUnitId/source-semantic snapshot.
- A function VLU validates exact function/operation membership in complete source-unit proof coverage; it cannot narrow, clone or reissue a proof.
- Each function VLU also consumes a separately Accepted immutable module-validation context with its own subject, snapshot, dependency closure and verdict.
- CYR-DOC-0086 independently validates proof compatibility against the VLU's current consuming snapshot. A target-only transition may preserve D09 only where the complete source-semantic snapshot and all declared D09 dependencies are compatible. Proof records are not rewritten.
- TargetContextId, target ABI profile, LLVM carrier and physical register/stack assignments are not D09 dependencies by default.
- Source/profile/grammar/type/binding/operation/call/exit/ownership-rule/producer/schema/dependency changes invalidate affected proof results unless an independently approved and validated preservation rule applies. Unknown mutation impact invalidates conservatively.
- Environment and external-tool dependencies are default-deny and must be explicitly admitted and represented. Secret-dependent proofs are not reusable across sessions/processes absent an approved secure protocol.
- VLU rejects missing, stale, mixed-snapshot, incomplete, conflicting or invalid proof inputs atomically; it cannot repair, widen or combine partial proofs.

## 7. Lowering preservation and compatibility

D09 proof results are source-semantic facts consumed before lowering. CYR-DOC-0088 must provide an explicit per-fact disposition: Preserve, Recompute through an approved receiving analysis, or Invalidate only when no downstream consumer relies on the fact. No silent loss is permitted. LLVM i64, ABI class, register/stack location or backend temporary cannot reconstruct D09 evidence.

Place and cleanup have separate schema IDs and independent schema versions. Producer implementation version and evidence schema version remain distinct. Required-field, role, state or validation-semantic changes require a schema-version change. Additive optional fields require explicit owner-authorized compatibility; unknown required semantics are rejected. Producer-version changes require explicit compatibility and independent validator acceptance or recomputation.

## 8. Explicitly open and excluded

This decision does not define or approve:
- concrete encodings, widths, allocators, serialization, canonical hashing or persistent storage for any owner identity;
- CYR-DOC-0085 pass descriptor/registration, typed artifact, fact-handle, dependency-record or invalidation API;
- CYR-DOC-0086 concrete identity/dependency record encodings, hashing, compatibility implementation, environment capture or cache;
- CYR-DOC-0088 concrete VLU capability/handle, atomic publication algorithm, lifetime/reclamation mechanism or lowering-preservation record encoding;
- CFG/exit-node representation or source analysis algorithms;
- C++ types, compiler APIs, cache keys, locks, concurrency implementation or test harness code;
- proof producer implementation, independent validator implementation, proof issuance or proof instances;
- full-language Place/ownership/Drop semantics or PLACE-001…025;
- runtime exceptional cleanup, effects, termination or general Smart Passing policy.

Those contracts remain owned by CYR-DOC-0085/0086/0088 and source ownership authorities. They must be closed without creating competing identity or lifecycle systems.

## 9. Status

- D09 applicability and proof subjects: Accepted by CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0.
- Place/Cleanup producer authorities: Accepted by their dedicated producer decisions.
- Logical D09 evidence schema and validation obligations: Accepted by this decision and CYR-P1-01-D09-EVIDENCE-SCHEMA v0.3.0.
- Concrete hosting interfaces, validator algorithms, proof issuance and implementation: Open.
- Gate A and Gate B: Open.
- Compiler implementation progress: 1/10 (10%).

## 10. Changelog

- **0.1.0 — 2026-12-25:** Accepts the bounded logical D09 evidence envelope, distinct proof-family payloads, state/validation model, completeness/invalidation rules, VLU consumption and lowering-preservation obligations. Concrete hosting schemas, algorithms, implementation and proof issuance remain Open.
