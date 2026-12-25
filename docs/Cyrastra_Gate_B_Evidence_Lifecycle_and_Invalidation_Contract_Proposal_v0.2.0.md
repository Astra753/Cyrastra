# Cyrastra Gate B — Evidence Lifecycle and Invalidation Contract Proposal — 2026-12-22

**Date:** 2026-12-22  
**Version:** 0.2-draft  
**Status:** Draft / Proposed — no owner decision recorded  
**Branch:** `develop`  
**Scope:** A concrete review proposal for evidence identity, lifecycle, dependency tracking, VLU handoff, IR preservation and pass invalidation. This is not an approved API or implementation specification.

## 1. Purpose and boundary

The [Compiler-Owned Evidence Pipeline Audit](Cyrastra_Gate_B_Compiler_Owned_Evidence_Pipeline_Audit_2026-12-22.md) identified unresolved lifecycle details. This proposal turns those findings into a reviewable candidate contract.

It intentionally does not choose source-language semantics, close GA-05, approve a VLU structure, or authorize implementation. It assumes that a future owner-approved profile and relevant Gate B contracts will define which facts must exist. This document only proposes how such facts could be identified, carried, checked and invalidated.

**Primary design rule:** evidence is immutable, scoped to exact subjects and snapshots, and accepted only through compiler-owned validation. No consumer may upgrade an unknown or stale fact into a positive semantic claim.

## 2. Identity domains

The implementation must not collapse these identities:

| Identity | Owns / identifies | Does not identify |
|---|---|---|
| CompilationSnapshotId | One immutable source + approved profile + semantic dependency snapshot | A mutable compilation session in general |
| SourceUnitId / SourceSpan | Source unit and byte provenance | A symbol, type or Place |
| SymbolId | Resolved declaration/binding/callee identity | A storage Place or SSA value |
| SourceTypeId | Canonical source-language type identity | LLVM type or IR type |
| LogicalIRTypeId | Cyrastra IR type identity | Source type identity by spelling |
| PlaceId | Semantic storage location when source semantics require one | SSA value or machine address |
| ValueId | Logical SSA definition identity | Source binding or Place |
| OperationId | Exact semantic/IR operation subject | A textual source location alone |
| ProfileId + version | Approved bounded source/semantic profile | Per-compilation conformance proof |
| EvidenceId | One immutable analysis/proof result | A global truth independent of its dependencies |
| TargetProfileId | Exact ABI/target classification profile | Source-language approval |

IDs should be opaque, owner-qualified where context-local allocation is used, and validated against their owning context. Reusing an integer across domains must not make IDs interchangeable.

## 3. Candidate evidence record

Conceptual shape only; not a frozen C++ type or serialized schema:

```text
EvidenceRecord {
  evidence_id
  schema_version
  evidence_kind
  producer_id
  producer_version
  compilation_snapshot_id
  approved_profile_id
  approved_profile_version
  subject_kind
  subject_id
  operation_kind
  outcome
  dependency_refs[]
  provenance_refs[]
  payload_ref
  diagnostic_refs[]
}
```

Candidate outcomes:

- `ProvenApplicable`: an approved analysis established that the stated semantic obligation applies and produced required facts.
- `ProvenNotApplicable`: an approved analysis established non-applicability within the exact declared scope.
- `Unknown`: the analysis cannot establish either outcome.
- `Rejected`: the subject violates the approved profile/contract.
- `Stale`: one or more dependencies no longer match the current snapshot.
- `InternalFailure`: producer or validator failed and cannot certify a result.

`NotRun` should be represented by absence of a completed record in the current snapshot or a separate execution-state record; it must never be treated as `ProvenNotApplicable`.

The payload is kind-specific and validated by the owning producer/validator. Consumers should receive typed handles (e.g. `EvidenceHandle<PlaceApplicability>`) rather than untyped booleans. A handle must resolve to one record and its dependency closure in the same snapshot.

## 4. Producer authority

Candidate producer ownership:

| Evidence kind | Sole semantic producer candidate | Validator / consumer |
|---|---|---|
| ApprovedProfile | Owner-approved registry / profile loader | Profile loader validates signature/version/provenance |
| SourceConformance | Profile-conformance analysis over decoded source and validated AST | VLU validator |
| BindingResolution | Name resolver | Typed frontend and VLU validator |
| TypeAndSignature | Type checker / signature validator | VLU builder and IR type verifier |
| CFGAndEffects | CFG/effect analysis | VLU validator and IR semantic verifier |
| PlaceOwnership | Place/ownership analysis | Semantic-preservation verifier and PPP validator |
| PlaceNonApplicability | Profile-conformance analysis only if explicitly approved as authority for this proof | VLU validator and semantic-preservation verifier |
| Provenance | Frontend source mapping producer | VLU and IR provenance verifiers |
| PPPValidation | Compiler-owned PPP validator | ABI lowering |
| ABIClassification | Compiler-owned target ABI classifier | ABI lowering/backend verifier |

A producer may be fused with another pass in implementation, but there must be one declared authority per evidence kind. Other phases may validate scope, structure and freshness; they must not impersonate the semantic producer.

**Open question:** whether PlaceNonApplicability should be produced by a dedicated profile-conformance pass or by the Place/ownership analysis itself. The choice depends on recovered/approved CYR-DOC-0083 and CYR-DOC-0088 authority and the owner-approved source profile.

## 5. Dependency model

Each evidence record should name the direct dependencies it consumed. The dependency graph is a directed acyclic graph over immutable records and snapshot inputs.

Example candidate chain:

```text
ApprovedProfile
   + SourceSnapshot
   + Decode/ASTValidity
        -> SourceConformance
        -> BindingResolution
             + TypeRules/TypeRegistry
             -> TypeAndSignature
                  + CallGraph/EffectRules
                  -> CFGAndEffects
                  + PlaceRules/OwnershipRules
                  -> PlaceOwnership OR PlaceNonApplicability
                       + all required facts
                       -> VLUValidation
                            -> LogicalIR semantic evidence
                                 + PPP proposal
                                 -> PPPValidation
                                      + TargetProfile/Layout/BackendCaps
                                      -> ABIClassification
```

This diagram is illustrative. Exact producer order and dependency edges must be approved alongside the source/IR contracts.

Every dependency reference must resolve to:
- a known evidence kind or immutable input identity;
- the same CompilationSnapshotId, unless the contract explicitly permits a cross-snapshot immutable authority input;
- an exact version/revision;
- a record whose outcome is admissible for the consuming precondition.

Profile registry and target profile may be immutable authority inputs shared by multiple snapshots, but their exact versions must be included in the dependent record fingerprint.

## 6. Snapshot and evidence lifecycle

Candidate lifecycle:

1. **Create snapshot:** freeze source bytes, source-unit identities, approved profile identity/version, compiler rule-set versions and relevant configuration.
2. **Run producers:** each producer reads immutable inputs and emits new immutable evidence records.
3. **Validate producer result:** validate schema, producer authority, subject scope, dependency closure and provenance.
4. **Assemble VLU:** collect only admissible evidence handles for one snapshot and one approved profile.
5. **Validate VLU:** reject missing, duplicate-conflicting, stale, cross-snapshot or error-recovery dependencies.
6. **Lower to logical IR:** preserve required evidence/provenance references or an approved compact proof reference.
7. **Verify IR:** verify structural/type/semantic phases independently.
8. **Run optional PPP:** package proposes a plan tied to the same snapshot and exact call/operands.
9. **Validate PPP:** compiler validator resolves evidence handles and independently accepts/rejects the proposal.
10. **Classify ABI:** compiler-owned classifier consumes logical signatures and exact target profile, not package claims.
11. **Transform:** any mutation creates a new revision/snapshot or an explicit preservation proof for every affected dependency.

Evidence records are never edited in place. A new analysis result creates a new EvidenceId. Old records remain historical but cannot be consumed by a current snapshot unless the contract explicitly permits and validates that immutable dependency.

## 7. Mutation classes and invalidation

A pass must declare its mutation effects. Candidate categories:

| Mutation class | Examples | Default invalidation |
|---|---|---|
| Source/profile | source bytes, profile version, lexical/grammar interpretation | All source-derived evidence |
| Binding | declaration, scope, visibility, symbol identity, call target | Resolution and all dependent type/effect/Place/VLU/PPP/ABI evidence |
| Type/signature | type identity/rules, parameter/result signature, conversion facts | Type/signature and all dependent evidence |
| Control-flow/effect | calls, edges, terminators, effects, divergence/exception assumptions | CFG/effect, VLU, IR semantic evidence, PPP and dependent ABI call classification |
| Place/ownership | addressability, aliasing, borrow, escape, initialization, Move/Copy, Drop/cleanup | Place/ownership proof and all dependent VLU/IR/PPP/ABI evidence |
| IR structural | definitions, uses, operation order, block/terminator structure | Structural/SSA and all semantic evidence attached to changed entities |
| Target | target triple, ABI profile, data layout, backend capabilities | Target-dependent PPP validation and ABI classification |
| Diagnostic-only | message formatting with no semantic input change | No semantic evidence invalidation; diagnostic provenance may be regenerated |

Default is invalidate. A pass may preserve a record only by producing a preservation certificate that names:
- the original EvidenceId and dependency closure;
- the exact transformation identity/version;
- the changed entities and mutation classes;
- the invariant(s) proven preserved;
- the new snapshot/revision;
- the verifier that checked the preservation certificate.

A pass cannot self-certify preservation of an invariant outside its declared authority. If the certificate is missing, malformed or incomplete, downstream consumers treat the evidence as stale.

## 8. VLU handoff contract

The VLU is proposed as an immutable, read-only lowering boundary. Candidate contents:

- CompilationSnapshotId and approved ProfileId/version;
- resolved function/parameter/callee SymbolIds;
- canonical SourceTypeIds and validated logical signatures;
- source spans and provenance handles;
- typed AST or equivalent read-only node references;
- explicit recovery/error-state summary;
- typed evidence handles for type, effects, Place/ownership or non-applicability;
- dependency/version manifest.

VLU acceptance conditions:

1. Every required producer has completed with an admissible outcome.
2. All handles resolve and match the exact subject and operation.
3. All evidence belongs to the same source/profile snapshot or an explicitly allowed immutable authority version.
4. No error-recovery or invalid AST state reaches lowering.
5. No required fact is represented only by an untraceable boolean.
6. Source Type, logical IR Type, Place and Value identity domains remain distinct.
7. Every dependent rule/schema version is recorded.
8. Unknown, stale, rejected or internal-failure evidence prevents acceptance.

A VLU should be consumed through const/read-only interfaces. If the underlying compilation snapshot is mutated, the old VLU remains an immutable historical artifact but is no longer current and cannot be lowered as if valid.

## 9. Logical IR preservation and verifier handoff

The IR producer may map VLU facts into IR entities, but must not invent facts. For every semantic fact that downstream passes need, one of these must be selected by the IR contract:

- preserve a typed EvidenceId/reference to the immutable evidence record;
- preserve a typed compact fact plus a verifiable provenance/dependency link;
- preserve a semantic IR representation (e.g. Place/ownership relation) and its source provenance.

A raw boolean such as `no_place=true` or `ownership_trivial=true` without producer, subject, scope and dependency linkage is invalid.

Verifier phases should remain distinct:

- Structural/SSA verifier: entity shape, identity ownership, definition/use and control-flow structure.
- Type/signature verifier: logical types, call signatures, return compatibility.
- Semantic-preservation verifier: required provenance, Place/ownership evidence, effect facts and invalidation integrity.
- Target/ABI verifier: target profile and physical classification consistency.

Passing one phase must not mark the entire IR unit verified. A unit-level verification state should record each required phase and the snapshot/IR revision it covered.

## 10. PPP and ABI acceptance

PPP proposal acceptance is separate from semantic evidence production.

A candidate PPP validator should require:
- exact current call OperationId and resolved callee SymbolId;
- exact ordered operand identities and logical parameter positions;
- matching source/logical type identities;
- admissible evidence handles for semantic passing mode and Place/ownership applicability;
- current CompilationSnapshotId and dependency closure;
- exact PPP schema/version and target context where applicable;
- no unmodeled call effect or result/return obligation.

The validator returns a compiler-owned result tied to the proposal and snapshot. Candidate statuses: Pending, Accepted, Rejected, Stale, InternalFailure. The package cannot write Accepted.

ABI classification is independently compiler-owned. It must consume approved logical signatures and exact target profile/layout context. PPP does not choose registers/stack slots and does not replace ABI classification. SP-031 separately decides whether PPP includes result/return or ABI lowering owns that path.

## 11. Diagnostics and error ownership

A downstream failure should retain the upstream causal status:
- missing producer result → NotRun/Unknown, owned by missing phase;
- source violates approved profile → Rejected, owned by profile-conformance analysis;
- dependency mismatch → Stale, owned by evidence/VLU validator;
- malformed evidence payload → InternalFailure or rejected producer output, according to the diagnostic contract;
- PPP proposal mismatch → PPP validator rejection;
- target ABI unsupported → ABI classifier rejection.

Do not convert every failure into a generic “type mismatch”. Do not emit duplicate diagnostics at every consumer. The owning phase emits the primary diagnostic; downstream phases may attach notes or suppress cascades using stable diagnostic provenance. Exact diagnostic IDs/severity remain subject to the diagnostics authority decision.

## 12. Conformance matrix required after approval

| Test family | Positive case | Negative case |
|---|---|---|
| Identity domains | Handle resolves to exact type/operation/snapshot | Cross-domain or foreign-context identity accepted |
| Producer authority | Only declared producer can issue a given evidence kind | Package or downstream verifier self-issues semantic proof |
| Outcome state | ProvenNotApplicable is explicit and scoped | NotRun/Unknown treated as non-applicable |
| Dependency closure | All dependency handles resolve to exact versions | Missing/cyclic/cross-snapshot dependency accepted |
| Profile scope | Approved profile version matches subject | Stale or unapproved profile accepted |
| VLU immutability | Accepted VLU is read-only and snapshot-bound | Mutation occurs without new revision/invalidation |
| Evidence preservation | IR retains evidence/provenance linkage | Raw boolean replaces evidence handle |
| Pass invalidation | Mutation invalidates every dependent record | Stale evidence remains accepted after a relevant mutation |
| Preservation certificate | Complete certificate is validated by an independent verifier | Pass self-certifies unrelated invariant |
| Phase result | Structural pass does not imply semantic/ABI pass | Partial verification marks unit fully verified |
| PPP acceptance | Compiler validates proposal against current evidence | Package-supplied valid flag is trusted |
| ABI independence | ABI classifier independently classifies signature/profile | PPP plan substitutes for ABI classification |
| Diagnostic ownership | Primary error emitted by owning phase | Cascaded duplicate or misleading downstream error |

These are fixture families, not existing tests.

## 13. Owner decisions and unresolved choices

1. Approve/reject the immutable snapshot + evidence ledger architecture.
2. Close the exact profile applicability catalog and proof scope for PlaceNonApplicability; its sole producer is now selected as Frontend Profile Conformance Analysis by CYR-DEC-GATEB-PLACE-NA-001.
3. Select the canonical identity and status schema, including context ownership and versioning.
4. Select dependency graph and mutation declaration model.
5. Select preservation-certificate policy and independent verifier owner.
6. Approve VLU as immutable handoff and determine its lifetime/API.
7. Approve IR evidence encoding and verifier phase result model.
8. Select PPP-required / ABI-only / no-call route and close SP-031 separately.
9. Reconcile all above with recovered/approved CYR-DOC-0083/0084/0088/0092 authority.

No option is selected by this proposal.

## 14. Recommended review order

1. AUTH-01 and GA-05: establish source authority and exact type/value semantics.
2. Confirm CYR-DOC-0083/0084/0088/0092 authority and applicable decision IDs.
3. Approve producer ownership and evidence outcome categories.
4. Approve snapshot identity, evidence identity and dependency model.
5. Approve VLU immutability and handoff conditions.
6. Approve IR preservation and phase-verification results.
7. Approve mutation declarations and preservation certificates.
8. Approve PPP/ABI consumption and invalidation.
9. Add conformance tests, then implement only the approved stages.

## 15. Status and non-claims

- This proposal is Draft / Proposed and non-normative.
- No source authority path or GA-05 decision is closed.
- No evidence API, VLU structure, dependency graph implementation, pass-manager invalidation or preservation-certificate verifier is implemented.
- No Place/ownership non-applicability is proven.
- No PPP validator or ABI result-lowering implementation is claimed.
- Gate A and Gate B remain Open.
- SP-031 remains Open.
- Compiler implementation progress remains 1/10 (10%).

## 16. Changelog

- **0.2-draft — 2026-12-25:** Reconciles PlaceNonApplicability and OwnershipCleanupNonApplicability producer selection with CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001. Exact proof/lifecycle schemas and implementation remain open.
- **2026-12-22:** Initial 0.1-draft lifecycle proposal. Converts the pipeline audit into candidate evidence identity, outcome, producer, dependency, VLU, IR-preservation, mutation/invalidation and conformance contracts. No owner decision recorded.


## 17. Cross-specification authority reconciliation — 2026-12-22

The [Evidence Pipeline Authority Reconciliation Audit](Cyrastra_Gate_B_Evidence_Pipeline_Authority_Reconciliation_Audit_2026-12-22.md) clarifies that this proposal must not be interpreted as a single global semantic evidence authority or a replacement pass manager. CYR-DOC-0086 owns compilation snapshot/session identity; CYR-DOC-0085 owns frontend stage/fact lifecycle; CYR-DOC-0083 and other semantic specifications own the facts themselves; CYR-DOC-0088 owns the frontend-to-IR handoff; CYR-DOC-0092 owns the post-IR analysis/pass-manager lifecycle. The session layer coordinates compatibility but does not replace domain invalidation.

The audit also distinguishes normative authority inputs, semantic fact/analysis results and validation verdicts. The generic EvidenceRecord model in this proposal is therefore only conceptual; category-specific result schemas may be required. The proposed preservation certificate is not an existing CYR-DOC-0092 contract and must be reconciled with OPT-010/013 before adoption. No API, schema or authority choice is approved by this addition.


## 18. VLU closure refinement — 2026-12-22

The [P1-01 VLU Contract Closure Review](Cyrastra_P1_01_VLU_Contract_Closure_Review_2026-12-22.md) separates four layers that must not be collapsed into one evidence record: frontend artifacts, producer-owned semantic facts, the VLU acceptance verdict and the read-only lowering capability. It also requires canonical snapshot identity from CYR-DOC-0086, transitive dependency closure, module-context validation, safe lifetime and atomic acceptance. This proposal remains a conceptual lifecycle model; no schema or VLU API is approved.

## 19. Place and ownership-cleanup producer decision reconciliation — 2026-12-25

The producer-selection items in §13 are now resolved by CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001.

- PlaceNonApplicability: Frontend Profile Conformance Analysis is the sole profile-scoped producer. It validates complete typed membership in the approved profile and explicit operation/type applicability catalog. It does not produce positive Place facts.
- OwnershipCleanupNonApplicability: Source Ownership/Drop Cleanup Analysis is the sole producer of the independent source ownership/Drop cleanup result. It does not produce or substitute PlaceNonApplicability.
- CYR-DOC-0085 coordinates frontend lifecycle/invalidation; CYR-DOC-0086 owns snapshot identity/compatibility; CYR-DOC-0088/VLU validates and consumes the results; CYR-DOC-0092 owns only post-IR analysis lifecycle.

The decisions do not freeze an EvidenceRecord schema, state enum, cache key, API or pass ID. Complete profile/operation/call/exit coverage, exact dependency closure, atomic publication, independent validation and proof issuance remain open under their owning contracts. Runtime exceptional cleanup, effects, divergence and normal return remain separate. No implementation is authorized.

