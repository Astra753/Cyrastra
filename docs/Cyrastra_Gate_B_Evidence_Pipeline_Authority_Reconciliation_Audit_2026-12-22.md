# Cyrastra Gate B — Evidence Pipeline Authority Reconciliation Audit — 2026-12-22

**Date:** 2026-12-22  
**Status:** Cross-specification audit / Proposed — no owner decision recorded  
**Branch:** develop  
**Scope:** Reconcile the candidate evidence lifecycle proposal with CYR-DOC-0083, 0085, 0086, 0088 and 0092 authority boundaries. This audit does not promote any proposal to normative status.

## 1. Executive conclusion

The Evidence Lifecycle and Invalidation Contract Proposal is broadly compatible with the available v0.2 frontend/session/IR pass-manager proposals, but it currently describes a single cross-compiler evidence lifecycle at a level that could blur three different owners:

1. **CYR-DOC-0086** owns compiler context, compilation-session and snapshot identity/lifetime.
2. **CYR-DOC-0085** owns frontend pass orchestration, semantic-stage ordering, frontend fact production/preservation/invalidation and the lowering handoff.
3. **CYR-DOC-0092** owns the general IR optimization/pass-manager analysis lifecycle, preservation/invalidation and verifier integration after logical IR exists.

The semantic authority for Place/ownership facts remains with CYR-DOC-0083 and the relevant source/type contracts. CYR-DOC-0088 owns the frontend-to-IR semantic lowering boundary. Neither pass manager may become an alternative source of language semantics.

**Required correction:** treat evidence as domain-owned semantic facts and analysis results, not as one undifferentiated global ledger. A session-scoped coordinator may bind snapshots and validate cross-domain handles, but it must not take over the semantic authority or internal lifecycle of each domain.

## 2. Source authority and recovery boundary

The current repository evidence establishes:

- CYR-DOC-0085 v0.1 is owner-declared lost; v0.2 is a new edition from surviving registry summary and current frontend/IR integration contracts.
- CYR-DOC-0086 v0.1 is owner-declared lost; v0.2 is a new edition from surviving registry summary and current frontend/IR integration contracts.
- CYR-DOC-0092 v0.1 is owner-declared lost; v0.2 is a new edition from surviving registry summary and current IR integration contracts.
- The v0.2 documents remain Draft / Proposed. Their decision IDs remain Open; cross-spec reviews are provisional.

Therefore, the v0.2 documents provide useful current architectural proposals but are not recovered originals and do not close historical authority questions. This audit does not reconstruct their lost v0.1 text.

## 3. Authority map

| Domain | Owning document | Authority responsibility | Must not be reassigned to |
|---|---|---|---|
| Source Place/ownership/borrow/init/Move/Drop semantics | CYR-DOC-0083 plus approved source/type contracts | Define semantic facts and when Place/ownership obligations apply | Evidence ledger, VLU, PPP or IR pass manager |
| Typed frontend facts and representation | CYR-DOC-0084 / CYR-DOC-0085 | Produce and preserve resolved/type/effect/ownership frontend facts according to owning semantic specifications | IR optimizer or PPP package |
| Frontend stage orchestration | CYR-DOC-0085 | Frontend pass graph, stage ordering, representation transitions, semantic fact preservation/invalidation and lowering handoff | CYR-DOC-0092 as a substitute frontend manager |
| Compilation snapshot/session identity | CYR-DOC-0086 | Snapshot identity, session ownership, source/configuration binding, session isolation and cache compatibility | VLU or an individual pass |
| Frontend-to-IR semantic lowering | CYR-DOC-0088 | Preserve and map approved frontend facts into logical IR without inventing semantics | IR optimizer, ABI classifier or PPP |
| IR analysis/pass lifecycle | CYR-DOC-0092 | IR analysis descriptors/dependencies, validity, invalidation, preservation, transformation legality and verification integration | Source-language semantic authority |
| Logical IR structural/type/CFG semantics | CYR-DOC-0089/0091/0094 | IR identity, structural/SSA/CFG/type contracts | Source type authority or ABI classifier |
| Smart Passing | CYR-DOC-0074 | Propose/validate the approved semantic-to-carrier plan within its contract | Producer of source type/Place/effect facts |
| Physical ABI | CYR-DOC-0095 | Target-specific physical parameter/result classification | Source language or PPP |

The exact CYR-DOC-0084/0088 source authority status and the applicable decision IDs must still be reconciled before implementation.

## 4. Cross-specification findings

### 4.1 Session/snapshot identity — CYR-DOC-0086

CYR-DOC-0086 v0.2 defines a snapshot as an immutable identity for relevant source contents and configuration inputs. It also distinguishes Snapshot ID, Source File ID, Dependency Graph Revision and cache identity, and states that incompatible sessions must not share semantic state.

**Consequence:** the lifecycle proposal must not invent a competing CompilationSnapshotId scheme. Its candidate EvidenceRecord should reference the snapshot identity owned by CYR-DOC-0086. The evidence record may add analysis-specific dependency fingerprints, but those do not replace the session snapshot.

The exact identity allocation, persistence, cross-process encoding and cache-key schema remain Open in CYR-DOC-0086.

### 4.2 Frontend fact lifecycle — CYR-DOC-0085

CYR-DOC-0085 v0.2 defines frontend stages, pass descriptors, dependency ordering, representation transitions, semantic fact production, metadata preservation/invalidation, verification barriers and lowering handoff. It explicitly assigns shared pass concepts to CYR-DOC-0092 while retaining frontend-specific semantic ordering and fact ownership.

**Consequence:** evidence created before logical IR exists belongs to the frontend pipeline and its authoritative semantic producer. The frontend pass manager coordinates frontend invalidation and recomputation. A global evidence ledger must not bypass or duplicate that authority.

The frontend-to-IR boundary should hand off validated, snapshot-compatible fact handles/provenance under CYR-DOC-0088. The exact VLU structure and evidence encoding remain Open.

### 4.3 IR pass and analysis lifecycle — CYR-DOC-0092

CYR-DOC-0092 v0.2 already proposes:
- stable analysis IDs and implementation/schema versions;
- supported scopes and prerequisite analyses;
- explicit semantic/IR dependencies;
- result identity and query interface;
- invalidation triggers and preservation conditions;
- scope/revision-aware validity records;
- conservative invalidation when preservation cannot be proved;
- pass-manager/verifier validation of preservation claims;
- explicit preservation categories: fully preserved, preserved after incremental update, invalidated, unavailable/unknown.

**Consequence:** the lifecycle proposal should not define a second competing IR analysis manager or a new preservation taxonomy. Its EvidenceId/handle proposal can be an input/reference mechanism only if reconciled with CYR-DOC-0092 analysis identity and validity records.

CYR-DOC-0092 does not define the exact preservation-certificate format. The lifecycle proposal's certificate is therefore a candidate mechanism, not an existing contract. It must be mapped to OPT-010/013 and the pass manager's validation authority before adoption.

### 4.4 Place/ownership semantic authority — CYR-DOC-0083

CYR-DOC-0092 explicitly requires ownership/borrow/initialization/Move/Drop facts to remain under CYR-DOC-0083 authority and forbids a pass from preserving those facts merely because a change appears local.

**Consequence:** the IR pass manager can invalidate or validate preservation of an existing ownership analysis result, but cannot create a source-level claim that Place is inapplicable. The profile-level proof route needs an explicitly approved producer and must remain distinct from the IR analysis cache.

### 4.5 Frontend-to-IR handoff — CYR-DOC-0088

CYR-DOC-0085 and CYR-DOC-0092 both identify CYR-DOC-0088 as the semantic boundary. The frontend may produce facts; lowering maps/preserves them; the IR optimizer must not invent provenance, lifetime or ownership evidence.

**Consequence:** a VLU-to-IR handoff needs explicit evidence provenance and version compatibility. It must not be a way to turn frontend Unknown into IR ProvenNotApplicable.

## 5. Corrected layered lifecycle

The candidate architecture should be expressed as domain-owned lifecycles joined by session identity:

1. CYR-DOC-0086 owns session and immutable source/configuration snapshot identity.
2. CYR-DOC-0085 frontend pass manager orders frontend stages and coordinates frontend fact invalidation.
3. CYR-DOC-0083 and the relevant semantic owners produce Place/ownership/type/effect facts, or a separately approved profile-conformance proof producer establishes exact non-applicability.
4. CYR-DOC-0088 validates and carries current typed facts and provenance across the frontend-to-IR boundary without semantic invention.
5. CYR-DOC-0089/0091/0094 own logical IR, CFG and type/structural verification domains.
6. CYR-DOC-0092 IR analysis/pass manager owns IR analysis validity, preservation, invalidation and verifier integration.
7. Smart Passing may propose a plan; the compiler-owned validator checks it against authoritative facts.
8. CYR-DOC-0095 owns target-specific ABI classification and lowering.

This does not require separate runtime services or processes. It requires separate authority, result types and invalidation ownership even if implementation later fuses passes.

## 6. Evidence class correction

The lifecycle proposal should distinguish at least three categories:

| Category | Examples | Lifecycle owner |
|---|---|---|
| Normative authority input | Approved source profile, semantic rules, ABI profile | Owning specification/registry and versioning authority |
| Semantic fact / analysis result | Resolved symbol, source Type, Place, effect, non-applicability proof | Named frontend or IR semantic producer under its owning spec |
| Validation verdict | VLU accepted, IR phase verified, PPP accepted, ABI classification accepted | Compiler-owned validator for that boundary |

These categories are not interchangeable. In particular:
- a normative profile is not a per-compilation proof;
- an analysis result is not an owner decision;
- a validator verdict is not a semantic producer result;
- an IR analysis cache entry is not source authority;
- a PPP plan is not a validation verdict.

A single generic EvidenceRecord outcome may be too weak if it blurs these classes. The exact record model should either use distinct typed result families or enforce category-specific schemas and legal transitions.

## 7. Invalidation boundary and ownership

| Changed input | Primary invalidation coordinator | Downstream consequence |
|---|---|---|
| Source bytes / frontend configuration / approved source profile | CYR-DOC-0086 session/snapshot coordinator | New snapshot; frontend results and dependent IR artifacts become non-current |
| Frontend AST, binding, type, effect or Place facts | CYR-DOC-0085 frontend pass manager and owning semantic analysis | VLU invalidated; source-to-IR lowering must rerun |
| Frontend semantic fact mapping or provenance | CYR-DOC-0088 handoff contract | Lowered IR evidence/provenance invalidated or revalidated |
| Logical IR mutation / CFG / type / ownership metadata | CYR-DOC-0092 IR pass manager, with owning IR analyses | Dependent IR analyses, semantic verification and PPP evidence invalidated |
| Target ABI profile / layout / backend capability | CYR-DOC-0086 snapshot/config binding and CYR-DOC-0095 ABI domain | Target-dependent PPP/ABI classification invalidated |
| PPP proposal/schema or evidence dependency | Compiler-owned PPP validator under CYR-DOC-0074 | Proposal/acceptance invalidated; no ABI use until revalidated |

The session layer coordinates snapshot compatibility; it does not replace the domain-specific invalidation rules.

## 8. Required corrections to the lifecycle proposal

Before that proposal can be considered a candidate implementation contract:

1. Replace any implication of one global evidence authority with domain-owned fact producers and typed cross-domain handles.
2. Bind CompilationSnapshotId to CYR-DOC-0086 rather than defining a new identity scheme.
3. Assign frontend fact production and invalidation to CYR-DOC-0085 and semantic owners; assign post-IR analysis lifecycle to CYR-DOC-0092.
4. Define VLU as a CYR-DOC-0088 handoff object, not as an independent semantic authority.
5. Map preservation categories to CYR-DOC-0092 OPT-010/013; do not create a competing category set.
6. Treat a preservation certificate as an unresolved candidate format requiring independent pass-manager/verifier validation.
7. Keep profile-level Place non-applicability proof separate from IR analysis results and keep its producer Open.
8. Keep PPP validation and ABI classification as separate validation domains.

These corrections are recommendations for the next revision, not accepted owner decisions.

## 9. Open decision dependencies

- AUTH-01 and GA-05: source authority and exact type/value/Place semantics.
- CYR-DOC-0083: normative Place/ownership facts and proof obligations.
- CYR-DOC-0085 FRONT-008/009/018/019: frontend fact invalidation, session dependencies, transactional mutation and cache identity.
- CYR-DOC-0086 SESSION-001…028: snapshot identity, lifecycle, dependency graph and cache validity.
- CYR-DOC-0088: VLU/lowering fact handoff and preservation.
- CYR-DOC-0092 OPT-001…030, especially OPT-010/011/013/015/021/026/027/029: analysis validity, incremental update, transformation proof, parallel mutation, call graph invalidation, Smart Passing hooks, transactional failure and caches.
- SP-031 and PPP-vs-ABI-only remain independent owner decisions.

## 10. Status and non-claims

- CYR-DOC-0085/0086/0092 v0.2 are Draft / Proposed new editions, not recovered v0.1 originals.
- Their cross-specification reviews are provisional; decision IDs remain Open.
- The evidence lifecycle proposal is not an approved global ledger, API or pass-manager contract.
- No source profile or GA-05 decision is approved.
- No Place/ownership non-applicability proof producer exists.
- No VLU, frontend pass manager, IR pass manager, evidence ledger or preservation-certificate verifier is implemented by this audit.
- Gate A and Gate B remain Open.
- SP-031 remains Open.
- Compiler implementation progress remains 1/10 (10%).

## 11. Changelog

- **2026-12-22:** Reconciled the evidence lifecycle proposal with CYR-DOC-0083/0085/0086/0088/0092. Identified separate session, frontend, semantic and IR pass-manager authorities; corrected the architecture toward domain-owned evidence lifecycles. No owner decision or implementation status changed.


## 12. Proof-contract decomposition reconciliation — 2026-12-23

Gate B audit §22's six candidate proof families are compatible with the authority split established here only when treated as domain-owned facts/results:

- SnapshotCompatibility is a CYR-DOC-0086 session/snapshot validation, not a semantic producer.
- CallGraphCompleteness/Acyclicity and CallEffectSummary/NormalReturnProof are frontend/source facts coordinated by CYR-DOC-0085 and produced under approved source semantic authorities.
- CleanupNonApplicabilityProof requires an owner-approved producer under source type/ownership/Drop/runtime authorities; it is not a generic evidence-ledger decision.
- CYR-DOC-0087 supplies conformance oracles, CYR-DOC-0088 validates the lowering handoff, and CYR-DOC-0092 owns post-IR analysis validity/invalidation.
- CYR-DOC-0091's IR CFG model must not be mistaken for the source CFG producer needed before lowering.

ExceptionalExitClassification is part of the source call-effect/normal-return result contract; the eventual IR edge/terminator encoding is a separate IR/runtime decision. PlaceNonApplicability does not imply CleanupNonApplicability.

No common serialized EvidenceRecord, new snapshot identity, API, pass ID or implementation is approved. All relevant owner decisions remain Open.
