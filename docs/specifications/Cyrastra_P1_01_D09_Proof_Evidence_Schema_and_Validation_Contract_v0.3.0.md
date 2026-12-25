# Cyrastra P1-01 — D09 Proof Evidence Schema and Validation Contract

**Document ID:** CYR-P1-01-D09-EVIDENCE-SCHEMA  
**Version:** 0.3.0  
**Date:** 2026-12-25  
**Status:** Owner-authorized logical evidence schema and validation contract — normative within ICP-1; concrete hosting interfaces and implementation remain Open  
**Scope:** ICP-1/P1-01 D09 only  
**Branch:** develop

## 1. Purpose and authority boundary

This specification defines the bounded typed evidence envelope and independent validation obligations for the two D09 proof families already accepted in:

- CYR-DEC-P1-01-D09-PROOF-SCOPE-001 — exact ICP-1 subject/applicability boundary;
- CYR-DEC-GATEB-PLACE-NA-001 — sole PlaceNonApplicability producer;
- CYR-DEC-GATEB-CLEANUP-NA-001 — sole OwnershipCleanupNonApplicability producer;
- CYR-DEC-GA05-DROP-001 — exact canonical Int64 no-ownership-payload/no-user-Drop type property;
- CYR-SPEC-P1-01 v0.40.0 — bounded source and semantic profile.

It does not replace these authorities. It does not create a new identity, snapshot, dependency, pass-manager, or VLU system. It proposes typed payloads that must be hosted by the owning contracts:

- CYR-DOC-0085 owns frontend producer lifecycle, pass identity/version, dependency declarations and invalidation coordination;
- CYR-DOC-0086 owns compiler-context, compilation-session, canonical snapshot and compilation-unit identity, source revisions, dependency records and compatibility; exact canonical field names, unit mapping and representation remain Open under SESSION-001;
- CYR-DOC-0088 owns VLU acceptance/consumption, lowering readiness and preservation obligations;
- CYR-DOC-0027/0083 own source ownership/Place/Drop semantics;
- CYR-DOC-0092 owns post-IR analysis lifecycle only.

All identity references below are typed references to those authorities' identity domains. This specification deliberately does not prescribe their serialized encoding, allocation, hashing, cache keys, storage, locking or API spelling.

## 2. Invariants

1. PlaceNonApplicability and OwnershipCleanupNonApplicability are distinct immutable results with distinct producers, schemas, validators and dependency sets.
2. Both are issued for one complete typed source unit in one canonical snapshot context and one opaque unit-identity reference resolved by CYR-DOC-0086. The immutable proof retains its issuing snapshot reference. Consumption in a later complete snapshot is permitted only when CYR-DOC-0086 independently validates source-snapshot identity and the complete declared D09 dependency closure as compatible; target-only changes may be excluded under SESSION-008.
3. A proof is positive only when its status is Established, its complete coverage is independently validated, and every required dependency is current and admissible.
4. Absence of a record, a Boolean flag, a scalar LLVM carrier, ABI class, register/stack location, backend temporary or pass ordering is never proof.
5. The producer may not self-certify coverage or VLU acceptance. The VLU/lowering-boundary validator independently checks producer authority, exact subject, coverage, dependencies and freshness.
6. A Place proof cannot discharge cleanup obligations; a cleanup proof cannot establish Place non-applicability.
7. GA-13 effect/normal-return evidence remains a separate dependency where required. D09 does not establish purity, termination, normal return, or absence of runtime exceptional cleanup.
8. Any unknown mutation impact invalidates the affected result. Unknown, missing, partial, unsupported, stale, rejected or failed evidence never becomes success.
9. Target ABI identity is not a D09 semantic dependency by default. A target-only change does not by itself invalidate either D09 result. This follows SESSION-008: TargetContextId is separate from source-semantic identity. Any actual target dependency must be explicitly declared and justified; it cannot be inferred from the complete compilation snapshot reference.
10. No proof result is emitted for an incomplete, recovering, unresolved, invalid or mixed-snapshot source unit.

## 3. Shared evidence envelope

Each proof result has a common immutable envelope. The following is a logical field schema, not a wire-format declaration.

| Field | Type/domain | Requirement |
|---|---|---|
| schema_id / schema_version | Exact proof-family schema identity/version | Required; versioned independently for Place and cleanup |
| producer_result_identity_ref | Opaque typed reference to the immutable producer-result identity under the CYR-DOC-0085 fact lifecycle, bound to the CYR-DOC-0086 session/snapshot context | Required; this proposal creates no EvidenceId domain or encoding |
| proof_family | Closed enum: PlaceNonApplicability or OwnershipCleanupNonApplicability | Required; cannot be changed by consumer |
| producer_outcome | Immutable producer outcome enum in §4.1 | Required |
| producer_authority_id / producer_version | Exact producer authority and implementation/schema version | Required; must match the selected producer decision |
| producer_invocation_ref | Typed frontend invocation/pass-result reference | Required; owned by CYR-DOC-0085 |
| snapshot_identity_ref | Opaque typed reference to the canonical snapshot identity owned by CYR-DOC-0086 | Required; this proposal does not prescribe the canonical field name, representation or encoding |
| compilation_unit_identity_ref | Opaque reference resolved through the CYR-DOC-0086 canonical CompilationUnitId identity contract | Required; must resolve through the 0086 identity contract; this proposal creates no SourceUnitId or competing identity domain |
| source_revision_ref | Exact source revision/content identity | Required; never a path-only reference |
| source_snapshot_identity_ref | Opaque typed reference to the source-semantic snapshot identity owned by CYR-DOC-0086 under SESSION-007 | Required; must bind the complete source-semantic input closure and generated-source provenance; no new identity domain is created |
| source_profile_ref | Exact CYR-SPEC-P1-01 profile/authority version | Required |
| grammar_ref | Exact accepted lexical and concrete grammar authority versions | Required |
| semantic_authority_refs | Exact D06–D09 and relevant type/ownership authority versions | Required; no version ranges or floating aliases |
| proof_scope_ref | Exact CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0 | Required |
| subject_manifest | Immutable typed manifest of all covered subject roles | Required; family-specific shape in §§5–6 |
| direct_dependency_refs | Typed references to every direct prerequisite/result consumed | Required; no inferred dependencies |
| admitted_environment_dependency_refs | Typed references to explicitly admitted environment inputs that actually affect the proof result | Required collection; empty when none are consumed; SESSION-009 default-deny applies |
| external_tool_dependency_refs | Typed references to external-tool inputs/results that actually affect the proof result | Required collection; empty when none are consumed; exact provenance required under SESSION-009 |
| dependency_closure_ref | Session-owned validated transitive dependency-closure identity | Required; never reconstructed from source paths |
| provenance_manifest_ref | Complete source provenance coverage for the subject | Required |
| publication_generation_ref | Opaque immutable producer-publication generation reference owned by CYR-DOC-0085 and bound to the 0086 session/snapshot context | Required; distinguishes producer publication generation from source revision and snapshot identity |
| validity_query_ref | Optional session/frontend-owned validity query reference | Optional; current validity is resolved externally and never mutates the immutable proof record |
| diagnostics_ref | Optional diagnostics reference for non-Established outcomes | Optional; diagnostic schema owned elsewhere |

The subject manifest must enumerate typed semantic subject identities and source roles, not just a count, digest, function name or source span. Stable semantic identities and provenance remain separate fields.

## 4. Result-state model

The proof record is immutable. Producer outcome, validator verdict and current freshness are separate state domains; a validator never edits a producer result to make it current.

### 4.1 Producer outcome

| State | Meaning | May satisfy VLU? |
|---|---|---|
| Unknown | Producer cannot establish the proposition from available facts | No |
| Unsupported | Subject contains a construct outside the approved profile/contract | No |
| Invalid | Evidence or subject violates a schema/semantic invariant | No |
| Cancelled | Producer invocation was cancelled before complete publication | No |
| InternalFailure | Producer failed internally | No |
| Conflicting | Mutually incompatible authoritative facts/results exist | No |
| Partial | Only a strict subset of the required subject was analyzed | No |
| Rejected | The candidate non-applicability route is not valid for this subject; ordinary required analysis or profile rejection applies | No |
| Established | The exact proof proposition is established for the complete declared subject | **Only after independent validation** |

NotRun and Missing are lookup/request states, not proof records. They describe the absence of a producer result or a required dependency. Stale is a freshness/validation state, not a producer outcome. Rejected is not a source diagnostic code; user-facing diagnostic taxonomy remains GA-16/CYR-DOC-0008-owned.

### 4.2 Independent validator verdict

| State | Meaning | May satisfy VLU? |
|---|---|---|
| NotValidated | No current independent validation verdict exists | No |
| Accepted | The immutable Established producer result passed all current checks | Yes, subject to the atomic VLU verdict |
| Missing | A required result/dependency cannot be resolved | No |
| Unknown | Validator cannot determine compatibility/completeness | No |
| Stale | Snapshot, schema, producer or dependency no longer matches | No |
| Invalid | Schema, provenance, coverage or semantic invariant failed | No |
| Conflicting | Authoritative inputs or proof results conflict | No |
| Rejected | The candidate proof cannot satisfy the required predicate | No |
| Cancelled | Validation was cancelled | No |
| InternalFailure | Validator failed internally | No |

Only an Accepted validation verdict over an immutable producer outcome of Established may be consumed. The VLU lowering-readiness verdict remains a third, separate result. A producer must never publish an incomplete result as Established or publish a partially constructed record.

## 5. PlaceNonApplicability payload

**Sole producer:** Frontend Profile Conformance Analysis under CYR-DEC-GATEB-PLACE-NA-001, coordinated by CYR-DOC-0085.

The payload extends the common envelope with:

| Field | Type/domain | Requirement |
|---|---|---|
| applicability_catalog_ref | Exact versioned catalog identity | Required; enumerates every allowed source-role/type-role disposition |
| typed_unit_ref | Exact complete resolved/typed source-unit artifact | Required |
| declaration_coverage | Function and parameter declaration role entries | Required |
| operation_coverage | ParameterReference, DirectCall, ordered argument/formal transfer, DirectCallResult and return role entries | Required |
| binding_identity_refs | Exact Function/Symbol/Parameter identity references | Required; no Place identity is fabricated |
| source_type_refs | Exact SourceTypeId references for every relevant declaration/value role | Required |
| call_graph_ref | Complete resolved same-unit call graph identity | Required |
| provenance_coverage_ref | Source span/provenance for every covered role | Required |
| excluded_construct_check_ref | Complete result showing no excluded Place-dependent construct entered the typed subject | Required |

Each coverage entry must contain:
- exact typed subject-role identity;
- role kind from the closed ICP-1 inventory;
- exact source declaration/binding/type identity where applicable;
- source provenance reference;
- applicability-catalog rule identity/version;
- disposition NoSourcePlaceRequired;
- validation state and dependency references.

The only positive disposition in this profile is NoSourcePlaceRequired for roles explicitly listed in CYR-DEC-P1-01-D09-PROOF-SCOPE-001. This is not a positive Place, initialization, Move, borrow, alias or NoAlias fact. The producer must reject any unknown role, unknown applicability, or excluded construct. It must not infer applicability from SSA form, LLVM i64, absence of pointer instructions, machine register assignment or ABI class.

The coverage must include the complete typed source unit: every function/signature, parameter binding/annotation, ParameterReference, direct-call target/edge, ordered argument/formal mapping, DirectCallResult, return operand and provenance dependency. All transitive same-unit call targets must be resolved and included in the unit-level dependency closure.

## 6. OwnershipCleanupNonApplicability payload

**Sole producer:** Source Ownership/Drop Cleanup Analysis under CYR-DEC-GATEB-CLEANUP-NA-001, as a distinct source ownership/Drop analysis result. It is not produced by Profile Conformance, VLU, lowering, Smart Passing or ABI.

The payload extends the common envelope with:

| Field | Type/domain | Requirement |
|---|---|---|
| ownership_rule_set_ref | Exact source ownership/Drop authority version | Required |
| canonical_int64_type_ref | Exact canonical SourceTypeId and compatible profile generation | Required |
| no_drop_type_property_ref | Exact accepted CYR-DEC-GA05-DROP-001 property version | Required |
| transfer_semantics_refs | Exact accepted D06/D07/D08 semantic authorities | Required |
| typed_unit_ref | Exact complete resolved/typed source-unit artifact | Required |
| value_coverage | Parameter-entry, reference occurrence, argument, call-result and returned-value entries | Required |
| call_transfer_coverage | Every ordered call argument/formal transfer and exact callee/signature | Required |
| callee_closure_ref | Complete transitive same-unit callee closure | Required |
| source_exit_coverage | Every required source ownership exit for every covered function | Required |
| normal_return_dependency_ref | GA-13 compositional normal-return evidence for each call-returning function | Required where the accepted contract requires it |
| ownership_operation_check_ref | Complete analysis result for all admitted value/operation roles | Required |

Each value/transfer coverage entry must identify:
- exact typed value/operation role;
- exact SourceTypeId and, where applicable, LogicalIRTypeId mapping reference without using it as ownership evidence;
- source binding/value/call/result identity;
- source provenance;
- exact transfer role (entry, read, argument-to-formal, call-result, return-to-caller);
- the ownership rule and no-Drop type-property references applied;
- the result NoSourceOwnershipDropObligation;
- dependencies and validation state.

Each source exit entry must identify the exact function and exit identity, the source exit kind, the covered path/normal-return dependency, and the conclusion that this exit introduces no source ownership/Drop cleanup obligation. Under ICP-1, the accepted inventory contains one normal return path per function. If a second/exceptional/unknown source exit appears, the proof is Rejected or Unsupported; it is not silently omitted.

The proof must cover all transitive same-unit callees and their value transfers. A call graph being acyclic or complete is not, by itself, a cleanup proof. The accepted Int64 type property is necessary but not sufficient: the analysis must inspect every admitted operation and transfer.

This proof covers source ownership/Drop cleanup only. It does not prove absence of panic, throw, unwind, abort, cancellation, host/environment failure, runtime stack/resource cleanup, process cleanup, allocator activity, divergence or effects. Those remain independently owned by call/effect/termination/runtime/IR contracts.

## 7. Dependency and invalidation rules

### 7.1 Required direct dependency classes

PlaceNonApplicability requires:
- exact complete snapshot, source-semantic snapshot, source-unit and source-revision identities;
- accepted source profile, lexical and concrete grammar authorities;
- complete syntax/recovery-free and resolved/typed source-unit artifacts;
- declaration/binding/type/call graph/provenance results;
- accepted D06 parameter-value semantics and D09 proof-scope decision;
- exact applicability catalog and producer/schema version.

OwnershipCleanupNonApplicability requires:
- all compatible complete-snapshot/source-semantic-snapshot/source-unit/revision/profile/grammar/typed-unit dependencies above;
- exact canonical Int64 SourceTypeId and accepted no-Drop/no-ownership-payload property;
- accepted D06–D08 transfer semantics;
- complete ordered call/formal mapping and transitive same-unit callee closure;
- source ownership/Drop authority and cleanup producer/schema version;
- GA-13 compositional normal-return evidence for call-returning functions;
- the complete source-exit coverage for each function.

Cleanup may consume a validated profile-conformance result as a prerequisite for complete profile membership, but that result does not establish or substitute for cleanup. The two D09 results remain independently produced, independently validated and independently invalidated.

### 7.2 Invalidation

At minimum, invalidate the affected proof and all dependent consumers when any of these changes:
- source bytes, source revision, unit membership or source provenance;
- lexical, grammar, profile or semantic authority version;
- function/parameter declarations, bindings, SourceTypeId, signatures or typed roles;
- ParameterReference occurrences, call targets, argument order/mapping or call graph;
- return operands, source exit inventory, CFG/effect/normal-return facts;
- Place/ownership/Drop rules or applicability catalog;
- producer implementation semantics, schema version or declared dependency closure;
- any direct or transitive dependency, including an admitted environment or external-tool dependency, or an unknown mutation whose impact cannot be proven irrelevant. An undeclared environment/filesystem/clock/locale/process/external-tool influence makes the affected proof non-reusable. Secret-dependent proofs are not reusable across sessions/processes absent an approved secure dependency protocol.

Target triple, ABI profile, data layout and LLVM carrier are not D09 semantic dependencies. A target-only change must not invalidate these source-level proofs by default; it invalidates target-dependent ABI/lowering results under CYR-DOC-0095. If a future producer declares an actual target dependency, that dependency must be explicit and justified.

A stable path, function name, AST node ID or unchanged source span does not prove freshness. Cross-snapshot reuse is never inferred from matching source paths, names or partial hashes. It is permitted only through an explicit validated compatibility/preservation contract owned by CYR-DOC-0085/0086/0088. Under SESSION-008, a target-only change may preserve D09 validity when the source-semantic snapshot and every declared D09 dependency remain compatible; the immutable proof's original snapshot reference is retained and the validator confirms compatibility with the consuming complete snapshot. This does not reissue or mutate the proof. Any changed source-semantic or admitted environment/tool dependency invalidates it unless a separately approved preservation rule applies.

## 8. Independent validator and VLU acceptance

The producer does not validate itself. A compiler-owned validator must expose distinct Place-proof and cleanup-proof validation contracts. Shared validation utilities are permitted, but neither family may certify or widen the other. VLU consumes their separate verdicts under CYR-DOC-0088. Each validator must independently check:

1. exact schema ID/version and proof-family identity;
2. exact authorized producer authority and producer version;
3. issuing snapshot, consuming snapshot compatibility, source-semantic snapshot, canonical 0086 unit-identity reference and source revision compatibility;
4. source profile, grammar and semantic authority versions;
5. complete typed subject identity and exact expected role inventory;
6. exact one-to-one coverage: no omitted, duplicated, unknown or out-of-scope role;
7. exact binding/type/call/formal/provenance identity for each entry;
8. all required direct and transitive dependencies and their closure;
9. producer result state equals Established;
10. no stale/unknown/partial/conflicting dependency or invalidation marker;
11. proof-family independence and no substitution between Place and cleanup;
12. required GA-13 normal-return evidence for cleanup dependencies;
13. no target ABI/LLVM-carrier inference in either proof.

The expected role inventory must be independently derived from the accepted complete typed source unit and approved profile catalog; a producer-supplied count or digest alone cannot establish completeness.

VLU must require two separate accepted proof handles for a lowering unit whose source profile requires both D09 families. It must retain each proof's immutable issuing snapshot reference and require CYR-DOC-0086 to validate each against the VLU's current consuming snapshot. The two proof handles must resolve to the same exact typed source-unit subject and source-semantic snapshot, and their complete declared dependency closures must be compatible with the consuming snapshot. Their issuing complete-snapshot references need not be byte-identical when a SESSION-008-approved target-only compatibility transition is validated. The VLU itself is bound to the current consuming snapshot and canonical unit-identity reference. The proof subject remains the complete typed source unit even though VLU-OD-01 has accepted one function per VLU. Each function VLU must retain the canonical 0086 snapshot and source-unit identity references, reference the separately Accepted immutable module-validation context required by VLU-OD-08, and validate that the exact function and all consumed operations belong to the complete source-unit proof coverage. It must not narrow, clone or reissue a unit-level proof as a function-local proof. The module context must cover all profile-required module premises (including declaration inventory, duplicate/namespace checks, name binding and call-graph/effect constraints) and has its own subject, snapshot, dependency closure and verdict; it is not subsumed by either D09 proof. This follows accepted VLU-OD-01: one VLU per source function, dependent on a separately validated immutable module-validation context. VLU-OD-08 defines the module-context role. The old VLU-01-open statement in the closure review is stale and is corrected by the reconciliation record. VLU's acceptance verdict is a third, separate result: it is not either D09 proof and does not become a semantic producer.

On any failure, VLU rejects lowering readiness or requests an explicitly invalidated upstream analysis to rerun. It cannot fill missing coverage, convert Unknown to Established, combine partial proofs, or substitute one proof family for the other. The accepted handles are read-only and bound to the exact validated result/version.

## 9. Lowering and representation preservation boundary

The D09 results are source-semantic facts. They must be consumed before lowering and remain traceable through the source-to-logical-IR mapping/provenance contract. This proposal does not require copying the entire proof payload into LLVM metadata or target objects.

A lowering adapter may consume only VLU-accepted proof handles. It must preserve the relevant source/type/provenance relationship or provide an independently validated preservation record under CYR-DOC-0088. If a transform changes or obscures a premise needed by a downstream consumer, the fact must be invalidated/re-established; LLVM i64, a register, stack spill or machine temporary cannot reconstruct it.

## 10. Versioning and compatibility

- Place and cleanup use distinct schema IDs and independent schema versions.
- Producer implementation version and evidence schema version are distinct fields.
- Any schema change that alters required fields, role interpretation, status semantics or validation obligations requires a schema-version change.
- An additive optional field may be compatible only if the owning schema authority explicitly says so; consumers must reject unknown required semantics.
- A producer version change is compatible only under an explicit compatibility declaration and validator acceptance; otherwise results are recomputed.
- The exact identity encodings, stable ID allocation, hashing, cache key and persistent serialization remain owned by CYR-DOC-0085/0086 and are not specified here.

## 11. Required conformance families

The following cases are design obligations, not executable tests:
- exact complete Place subject coverage accepted;
- omitted, duplicated, extra or unknown Place role rejected;
- parameter declaration identity retained while no Place identity is fabricated;
- unsupported Place-dependent construct rejects Place proof;
- exact Int64 type property consumed by cleanup proof but never treated as sufficient by itself;
- complete parameter/argument/call-result/return cleanup coverage accepted;
- missing transitive callee or ordered formal mapping rejected;
- missing GA-13 normal-return dependency rejected for a call-returning function;
- second/unknown/exceptional source exit rejects the ICP-1 cleanup proof;
- Place proof cannot satisfy cleanup requirement and vice versa;
- stale producer/schema/profile/snapshot/dependency rejected;
- partial/Unknown/Unsupported/InternalFailure/Conflicting never becomes Established;
- target-only change preserves D09 proof validity only after 0086 validates source/dependency compatibility, while invalidating target ABI results;
- VLU rejects mixed-snapshot or incomplete D09 evidence;
- lowering cannot reconstruct proof from LLVM carrier or ABI metadata.

## 12. Explicitly open boundaries

This specification does not close:
- CYR-DOC-0085 pass descriptor/registration, typed artifact, frontend fact handle, dependency and invalidation schemas;
- CYR-DOC-0086 identity encoding, source revision/hash, source snapshot composition, dependency graph record and snapshot compatibility schemas;
- SESSION-009 concrete admitted-environment/external-tool dependency schemas, allowlist syntax, sandboxing and secure secret protocol;
- CYR-DOC-0088 VLU capability, atomic acceptance, lowering-preservation record and handle lifetime;
- CYR-DOC-0027/0083 complete general Place/ownership/Drop semantics or PLACE-001…025;
- GA-16 localized message catalogue/parameters, renderer/source excerpts, display columns/tab expansion and external UTF-16/LSP conversion;
- implementation algorithms, compiler APIs, C++ types, cache storage, serialization, concurrency/locking, test harnesses or executable proof issuance.

This document is an accepted logical evidence schema and validation contract for ICP-1 under CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001. It is normative for logical fields, proof-family payloads, result states, completeness, invalidation and VLU consumption. It does not define wire encoding, concrete identity representations, APIs, algorithms or implementation; proof issuance and executable validators remain Open. D09 applicability and proof subjects are Accepted by CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0, and producer authority is Accepted by CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001. The evidence schema, 0085/0086/0088 hosting interfaces, independent validators and executable proof issuance remain Open. Gate A and Gate B remain Open. Compiler implementation progress remains 1/10 (10%).

## 13. Changelog

- **0.1.0 — 2026-12-25:** Defines a proposed shared immutable evidence envelope, distinct Place/cleanup payloads, result states, completeness, invalidation, independent validation and VLU consumption. Preserves CYR-DOC-0085/0086/0088 authority boundaries; no IDs, cache keys, API, implementation or proof instances are approved.
- **0.1.1 — 2026-12-25:** Separates immutable producer outcome from independent validator verdict and externally queried freshness; clarifies that NotRun/Missing are lookup states and Stale is a validation state. Requires distinct validation contracts for Place and cleanup while permitting shared validation utilities.
- **0.1.2 — 2026-12-25:** Clarifies that both proof subjects remain complete source-unit scoped even if VLU later selects function-level lowering units; a function VLU must validate membership in the source-unit proof coverage and cannot narrow/reissue the proof.
- **0.1.3 — 2026-12-25:** Reconciles the accepted VLU-OD-01/08 decisions: one function per VLU plus a separately validated immutable module context. Corrects the stale VLU-01-open statement and makes canonical 0086 unit identity an opaque owner-resolved reference rather than inventing SourceUnitId.
- **0.1.4 — 2026-12-25:** Removes residual wording that incorrectly claimed CYR-DOC-0086 already defines SourceUnitId. The schema now consistently requires an opaque reference to the canonical 0086 compilation-unit/source-unit identity mapping, whose exact representation remains Open under SESSION-001.
- **0.1.5 — 2026-12-25:** Removes residual assumptions that the proposed names CompilationSnapshotId, EvidenceId and issued_at_revision are already canonical 0085/0086 fields. Uses opaque snapshot, producer-result and publication-generation references owned by 0086/0085 respectively.
- **0.1.6 — 2026-12-25:** Removes remaining active-text claims that 0086 has finalized CompilationSnapshotId and that the source-unit identity mapping is already defined. All snapshot/unit references now defer canonical field names and mapping to the still-open 0086 SESSION-001 contract.


## 18. VLU function/module-context reconciliation — 2026-12-25

The binding VLU owner decision addendum CYR-DEC-0088-VLU-001 v0.2.0 accepts:
- VLU-OD-01: one VLU per source function, dependent on a separately validated immutable module-validation context;
- VLU-OD-08: explicit immutable module-validation context with its own subject, snapshot, dependency closure and verdict;
- VLU-OD-04/05/06/07: canonical 0086 snapshot binding, complete transitive dependencies, retained immutable lifetime and atomic acceptance.

Accordingly, any older statement that VLU-01 remains open is stale. This D09 proposal does not reopen or redefine the accepted choice. D09 proofs remain complete typed source-unit scoped; a function VLU consumes them without narrowing/reissuing them, verifies exact function/operation membership, and separately consumes the accepted module context. Both D09 proof families remain independent of that module context and of the VLU acceptance verdict.

The former `source_unit_id` field is replaced by `source_unit_identity_ref`: an opaque typed reference that must resolve through CYR-DOC-0086's canonical compilation-unit/source-unit identity contract. This schema does not create a SourceUnitId, alias an identity without owner approval, or select identity encoding. SESSION-001 and the 0086 CompilationUnitId representation/allocation remain Open. No proof issuance or implementation is authorized.


## 19. Canonical unit identity ownership wording correction — 2026-12-25

Historical wording only: the canonical identity concept is now accepted as CompilationUnitId under SESSION-002. Concrete representation/allocation remain Open. The current schema field is compilation_unit_identity_ref, an opaque typed reference to that owner-defined domain; no parallel SourceUnitId is created.



## 20. Snapshot, producer-result and publication-generation identity ownership — 2026-12-25

The current CYR-DOC-0086 v0.2 identity inventory names a Snapshot ID, not a finalized `CompilationSnapshotId` field or encoding. The proposed snapshot identity packet discusses `CompilationSnapshotId` as a candidate, but SESSION-001 remains Open. This schema therefore uses `snapshot_identity_ref`, an opaque reference to the canonical 0086 identity.

Likewise, the frontend fact lifecycle packet proposes a distinct ProducerResultId but does not approve an `EvidenceId` domain. D09 uses `producer_result_identity_ref`, resolved through the 0085 producer-result lifecycle and bound to 0086 context. Producer publication generation is separate from source revision and snapshot identity; `publication_generation_ref` resolves through 0085 atomic publication and 0086 session context.

No new ID domain, canonical spelling, encoding, allocator, hash or cache key is created. SESSION-001 and FRONT-005/018 remain Open.


## 21. Final canonical identity wording reconciliation — 2026-12-25

The normative schema fields are opaque references:
- `snapshot_identity_ref` resolves to the canonical snapshot identity under CYR-DOC-0086;
- `compilation_unit_identity_ref` resolves through the 0086 canonical CompilationUnitId identity contract;
- `producer_result_identity_ref` resolves through the 0085 frontend fact lifecycle;
- `publication_generation_ref` resolves through 0085 atomic producer publication, bound to 0086 session/snapshot context.

No canonical field spelling, ID type, alias, encoding, allocator, hash or cache key is fixed by this proposal. SESSION-001 and FRONT-005/018 remain Open.


## 22. SESSION-007/008/009 source-snapshot, target-context and admitted-input reconciliation — 2026-12-25

This edition reconciles the D09 proposal with the accepted bounded decisions:
- CYR-DEC-SESSION-007-SOURCE-SNAPSHOT-001: source file/revision and source-semantic snapshot are distinct from the complete compilation snapshot. D09 now binds both `source_snapshot_identity_ref` and the complete canonical `snapshot_identity_ref`; exact identity representation remains owned by CYR-DOC-0086.
- CYR-DEC-SESSION-008-TARGET-CONTEXT-001: target context is a separate identity. D09 has no target dependency by default. A target-only change must not invalidate a D09 proof unless an explicit, justified target dependency is present in its dependency closure.
- CYR-DEC-SESSION-009-ENV-INPUT-001: environment and external-tool state is default-deny. The evidence envelope now includes explicit admitted environment and external-tool dependency references. Both collections are empty when the producer consumes no such inputs. Any influencing undeclared input makes the affected result non-reusable. Secret-dependent proof results are not reusable across sessions/processes absent a future approved secure protocol.

The D09 proof-scope decision's earlier phrase `CompilationSnapshotId` is interpreted as the canonical complete SnapshotId identity reference owned by CYR-DOC-0086, not as approval of a new field name or identity domain. The accepted exact CompilationUnitId-scoped proof subjects and independent proof families are unchanged.

The historical v0.1.7 source-baseline note is superseded by §25; the current source authority is CYR-SPEC-P1-01 v0.40.0. No schema serialization, ID encoding, environment capture, sandbox, cache policy, proof issuance or implementation is approved. SESSION-001 and SESSION-009 concrete schemas remain Open; Gate A/B remain Open.

- **0.1.7 — 2026-12-25:** Reconciles D09 with SESSION-007/008/009, adds source-snapshot and admitted-input references, updates the source authority baseline, and clarifies target-only invalidation.
- **0.1.8 — 2026-12-25:** Corrects newline rendering in the logical field tables; no semantic change.


## 23. Target-only snapshot compatibility and immutable D09 proof reuse — 2026-12-25

SESSION-008 establishes that target-only changes do not blanket-invalidate source facts whose complete dependency closure excludes target dimensions. This requires a precise distinction:

- A D09 proof is immutable and retains the complete snapshot identity under which it was originally issued.
- A later consuming compilation snapshot may reuse that proof only after CYR-DOC-0086 independently validates compatibility of the source-semantic snapshot and every declared D09 dependency.
- TargetContextId is excluded from D09 dependencies by default. A target-only change may therefore preserve D09 validity, while target-dependent ABI/lowering facts are invalidated.
- The proof record is not rewritten, reissued or rebound to the new snapshot. The validator returns a separate compatibility/freshness verdict for consumption in the new context.
- Any changed source revision, source-semantic input, admitted environment/tool dependency, profile/grammar/semantic authority, producer/schema or typed subject invalidates D09 unless an independently approved preservation rule applies.

This resolves the apparent conflict between immutable issuing-snapshot binding and SESSION-008 target-only invalidation. It does not create a generic cross-snapshot reuse rule: only 0086-validated dependency-complete compatibility is permitted.

- **0.1.9 — 2026-12-25:** Defines the exact target-only compatible reuse path for immutable D09 evidence without mutating or reissuing the proof.


## 24. VLU consuming-snapshot binding clarification — 2026-12-25

The VLU consumption rule is refined to avoid requiring D09 proof issuing snapshots to be byte-identical to the current VLU snapshot. Each proof remains immutable and retains its own issuing snapshot reference. CYR-DOC-0086 validates each proof's source-semantic snapshot and complete declared dependency closure against the current VLU consuming snapshot. Both proofs must cover the same exact typed source unit and source-semantic snapshot. Their complete-snapshot references may differ only where a validated compatibility transition (including target-only SESSION-008 change) permits it. The VLU is bound to the current consuming snapshot; proof records are not rewritten or reissued.

- **0.2.0 — 2026-12-25:** Clarifies separate immutable issuing snapshots versus the current VLU consuming snapshot and requires independent 0086 compatibility validation.


## 25. Current source-authority, producer and identity reconciliation — 2026-12-25

This edition supersedes stale source-baseline and status references inherited from v0.1.x:

- Current bounded source authority is CYR-SPEC-P1-01 v0.40.0. The admitted lexical profile and concrete grammar are separately accepted by CYR-DEC-P1-01-LEX-001 and CYR-DEC-P1-01-GRAMMAR-001; this schema consumes those authorities and does not redefine the source construct inventory.
- Exact Place and cleanup proof subjects, ICP-1 role coverage and single-normal-source-exit coverage are Accepted by CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0.
- PlaceNonApplicability producer authority is Accepted under CYR-DEC-GATEB-PLACE-NA-001; OwnershipCleanupNonApplicability producer authority is Accepted under CYR-DEC-GATEB-CLEANUP-NA-001. They remain independent proof families.
- The canonical unit identity reference resolves to CYR-DOC-0086's accepted ICP-1 CompilationUnitId concept (SESSION-002), not a newly invented SourceUnitId domain. The complete snapshot, source-semantic snapshot, source revision, target context, dependency graph, producer-result identity and publication generation remain distinct owner-controlled domains.
- Producer-result identity, publication generation and frontend fact lifecycle are CYR-DOC-0085-owned; canonical session/snapshot/unit compatibility is CYR-DOC-0086-owned; VLU consumption, atomic acceptance and lowering preservation are CYR-DOC-0088-owned.
- Accepted VLU-OD-01/08 require one function VLU plus a separately validated immutable module-validation context. D09 proofs remain complete source-unit scoped and cannot be narrowed/reissued by a function VLU.

GA-16 public ICP-1 code strings/additive compatibility and one-per-SCC cycle grouping are now Accepted by CYR-DEC-GA16-DIAGNOSTIC-CODES-001. This does not close localized message catalogues, renderer/source excerpts, display columns, external UTF-16/LSP conversion or independent-error precedence; those are not D09 schema authorities.

The schema's opaque reference fields remain logical typed references, not wire-format fields. No concrete ID encoding, allocator, hash, cache key, serialized record, C++ API, pass descriptor, dependency-record layout, VLU capability, publication algorithm or validator implementation is approved here. The exact 0085 FRONT-002/003/005/008/009, 0086 SESSION-001/006/007/009 and 0088 VLU/preservation interfaces remain upstream blockers.

- **0.2.1 — 2026-12-25:** Updates source authority to v0.40.0, reconciles D09 proof-scope/producer/GA-16 decisions and canonical CompilationUnitId ownership, and corrects stale GA-16 status wording. The evidence schema remains Proposed; no proof issuance or implementation authorized.


## 26. Historical source-baseline and unit-identity wording correction — 2026-12-25

The v0.1.7 note's CYR-SPEC-P1-01 v0.29.0 baseline is historical and superseded; v0.40.0 is current. The canonical unit identity concept is CompilationUnitId under accepted SESSION-002. Earlier source_unit_identity_ref wording is historical proposal terminology and resolves to that canonical domain; the current logical schema field is compilation_unit_identity_ref. Concrete representation, allocation, serialization and persistence remain Open. No new identity domain is introduced.

- **0.2.2 — 2026-12-25:** Corrects residual historical baseline and identity wording, and fixes the malformed line break in the Open-boundaries list. No semantic schema decision or implementation authorization.
- **0.2.3 — 2026-12-25:** Aligns the current field cross-reference with compilation_unit_identity_ref, the opaque reference to the accepted conceptual CompilationUnitId domain. No new identity domain, serialization or implementation is approved.


## 27. Owner-accepted logical schema status — 2026-12-25

CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001 accepts this v0.3.0 edition as the normative logical evidence schema and validation contract for ICP-1. The accepted surface is limited to logical field semantics, separate Place/Cleanup payloads, typed subject coverage, immutable producer outcomes, independent validator verdicts, dependency/freshness rules, VLU consumption and source-to-IR preservation traceability.

The acceptance does not select concrete ID encodings, field serialization, hashes, cache keys, C++ types, APIs, pass descriptors, dependency-record layouts, publication algorithms, CFG encodings or validator algorithms. CYR-DOC-0085/0086/0088 remain the owners of those hosting interfaces. Proof producers, independent validators, proof instances and executable conformance are not implemented or authorized by this schema decision.

- **0.3.0 — 2026-12-25:** Promotes the logical D09 evidence envelope and validation obligations to an owner-accepted normative ICP-1 contract. Concrete hosting schemas, algorithms, implementation and proof issuance remain Open.
