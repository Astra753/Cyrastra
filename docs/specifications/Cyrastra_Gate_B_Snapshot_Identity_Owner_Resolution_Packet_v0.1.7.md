# Cyrastra Gate B — Snapshot Identity and Compatibility Owner Resolution Packet

**Document ID:** CYR-GATE-B-SNAPSHOT-IDENTITY-OWNER-PACKET  
**Version:** 0.1.7  
**Date:** 2026-12-25  
**Status:** Owner-resolution packet / Proposed — non-normative; no owner decisions approved  
**Canonical owner:** CYR-DOC-0086  
**Related owners:** CYR-DOC-0085, CYR-DOC-0088, CYR-DOC-0092, CYR-DOC-0095, CYR-DOC-0087  
**Branch:** `develop`

## 1. Purpose

This packet turns SESSION-001, SESSION-007, SESSION-008, SESSION-009, SESSION-010, SESSION-012, SESSION-013, SESSION-023, SESSION-027 and SESSION-028 into a bounded set of owner-reviewable choices for P1-01.

It does not amend CYR-DOC-0086, define a normative identity schema, select a hash algorithm, approve cross-process serialization, or authorize implementation. Recommendations are Proposed only.

## 2. Core problem

CYR-DOC-0086 §6 permits a session snapshot to include source, language/profile, compiler, configuration, target triple, ABI profile, toolchain and environment inputs. The same document distinguishes Snapshot ID from Configuration/Target Context ID. The Evidence Producer Authority Matrix requires target-only changes to invalidate ABI classification and target-dependent PPP validation without invalidating target-independent source type semantics.

Those statements are compatible only if the identity model distinguishes:
1. the source/semantic input state;
2. the target/build context;
3. the compilation operation that binds the two;
4. the dependency closure of each individual result.

A single undifferentiated snapshot fingerprint would over-invalidate source facts on target changes. A source-only fingerprint used for physical ABI results would under-invalidate and permit stale target-dependent outputs.

## 3. Proposed identity domains

| Domain | Meaning | Must not be confused with |
|---|---|---|
| CompilerContextId | Compatible compiler-wide service/configuration context | Session or source snapshot |
| CompilationSessionId | One logical compilation request/lifecycle | Immutable input content identity |
| SourceSnapshotId | Immutable source-semantic input state: source units, generated source, language/profile rules and semantic configuration | Target ABI/toolchain context |
| TargetContextId | Target triple/features, ABI profile, data layout and target/backend/toolchain inputs relevant to physical output | Source Type identity |
| CompilationSnapshotId | Immutable binding of a SourceSnapshotId, the relevant TargetContextId (if any), project/dependency graph state and admitted build inputs for one compilation view | A universal hash that every fact must depend on |
| SourceFileId / SourceRevision | Source-unit identity and exact content revision within the relevant source snapshot | Path or filename alone |
| DependencyGraphRevision | Exact declared project/module/interface dependency graph revision | Source file content revision |
| ProducerResultId | One immutable producer output for an exact subject, schema/version and dependency closure | Semantic identity of the fact's subject |
| ArtifactId | Output artifact identity/provenance, including target context when relevant | Source-level function/type identity |

**Recommendation SR-01:** adopt these as distinct identity domains and explicitly define typed references/mappings between them. Do not prescribe their bit layout or hash algorithm in this packet.

**Recommendation SR-02:** define SourceSnapshotId and TargetContextId as independently identifiable dimensions. CompilationSnapshotId binds them for a particular operation; it does not erase their independent compatibility semantics.

**Open choice:** whether CompilationSnapshotId is a composite structured identity, an opaque allocated identity with a separately stored binding record, or another representation. All can be conformant if the binding is immutable, collision-safe and verifiable.

## 4. Proposed dependency-scoped compatibility model

A producer result is reusable only when all of the following hold:

1. Its schema and producer/analysis version are supported by the consumer.
2. Its subject identity and scope are compatible with the current request.
3. Every direct dependency resolves to the exact declared revision/version consumed by the producer.
4. The complete transitive dependency closure is available and valid.
5. Every dependency dimension relevant to that result is compatible.
6. No invalidation event or unknown dependency impact applies.
7. The result is immutable and was completely published.

Snapshot ID equality is neither necessary nor sufficient for all reuse:
- Equality alone is insufficient if a producer omitted an actual dependency or its schema/version is unsupported.
- Different CompilationSnapshotIds may still permit reuse of a target-independent result if the owner-approved compatibility relation proves that the complete dependency closure is identical and the subject is stable.
- Cross-snapshot reuse must never be inferred by a cache, VLU or consumer from matching paths, names, source text fragments or coincidental hashes alone.

**Recommendation SR-03:** use a typed dependency manifest and explicit compatibility verdict. The session layer coordinates identity and compatibility; CYR-DOC-0085/0092 own domain dependency lifecycle; each semantic authority owns its facts.

## 5. Candidate dependency classes

The following classes are a candidate vocabulary, not a normative enum:

| Dependency class | Examples | Typical consumers |
|---|---|---|
| SourceContent | SourceFileId, source byte revision/content identity, generated source revision | Lex/parse, source maps, semantic facts |
| SourceProfile | Language version, accepted source profile, feature/conditional compilation rules | Parsing, typing, profile conformance |
| DeclarationAndInterface | Imported interface identity/version, declaration inventory, symbol/binding results | Name resolution, calls, types |
| SemanticRuleSet | Source type/operation/effect/ownership rule-set versions | Type, CFG/effect, Place/Cleanup |
| ProducerImplementation | Producer schema, compiler/pass/analysis version, relevant rule implementation version | Cached producer results |
| ProjectGraph | Project/dependency graph revision, selected dependency interfaces | Cross-unit binding and project results |
| TargetProfile | Target triple/features, ABI profile/version, data layout | ABI classification and physical lowering |
| BackendToolchain | Backend version, target lowering capabilities, linker/tool versions when relevant | Physical lowering, object/artifact production |
| EnvironmentInput | Explicitly admitted environment variables/files/external tool outputs | Only the producer/output that consumes them |
| IRRevision | Logical IR unit/function/revision, relevant analyses and transformations | Post-IR analysis, ABI/PPP validation |

Each result must declare only the dependency classes and exact dependency instances it actually consumes. The producer may not omit a dependency merely to improve cache reuse. A validator may reject an incomplete dependency declaration but may not invent semantic facts.

## 6. Target-independent versus target-dependent facts

**Recommendation SR-04:** define dependency-scoped target independence, not a blanket claim that an entire session is target-independent.

| Fact/result | Target dependency by default | Invalidation on target-only change |
|---|---|---|
| Source tokenization and parsing | No, unless language mode/configuration itself is target-conditioned | Preserve if source/profile dependencies match |
| Source name binding and declaration identity | No, unless target-conditioned source rules are explicitly admitted | Preserve if symbol/interface dependencies match |
| SourceType identity and source value semantics | No | Preserve |
| Source CFG, source call graph and source-level effect summaries | No, unless semantics explicitly depend on target | Preserve |
| Place/ownership/Drop source facts | No, unless source semantics explicitly depend on target | Preserve |
| Profile conformance and target-independent VLU semantic payload | No | Preserve only if their full dependency closure matches; revalidate boundary compatibility |
| Logical IR identity/types/CFG | No for the logical layer; target-specific lowering annotations are separate | Preserve logical facts; invalidate target-specific additions |
| ABI classification and physical call/result plan | Yes | Invalidate and recompute |
| Target-dependent PPP validation/plan | Yes where it consumes ABI/layout/backend evidence | Invalidate and revalidate |
| Object code and target artifact metadata | Yes | Rebuild |

A VLU may be target-independent in semantic payload yet still have an acceptance binding to a compilation context. Cross-target reuse of the VLU acceptance capability is a separate 0088 decision and must not be inferred from target independence of its payload.

## 7. Source identity, path and revision

**Recommendation SR-05:**
- A path/URI is a locator, not the semantic identity of source contents.
- SourceFileId identifies a source unit within its owning project/source model.
- SourceRevision identifies the exact content revision consumed by a producer.
- A content digest may be used as one component of revision identity, but the canonical algorithm, collision policy, encoding and persistence are owner decisions.
- Rename/move behavior must be explicit: source identity may persist across a locator change, while path-sensitive imports, diagnostics and generated inputs may create their own dependencies.
- Source coordinates/provenance must remain bound to the exact source revision; old spans cannot be relabelled as current.

## 8. Environment and toolchain dependencies

**Recommendation SR-06:**
- Only explicitly admitted environment inputs may participate in reproducible reusable results.
- An undeclared environment value, filesystem probe, clock value, locale, external tool result or process-global state that can affect semantics/output makes the affected result non-reusable unless captured as an explicit dependency.
- Environment changes invalidate only results that declare the corresponding dependency, plus downstream dependents.
- Toolchain/backend versions belong to physical output and target-specific analyses when relevant; they must not automatically invalidate target-independent source semantic facts.
- A compiler/pass implementation version change invalidates serialized producer results whose schema/semantics are no longer compatible; compatibility requires an explicit migration/revalidation contract, not version-string optimism.

## 9. Invalidation matrix

| Change | Must invalidate/revalidate | Must not automatically invalidate |
|---|---|---|
| Source bytes change in one unit | That unit's source-derived facts and transitive dependents; affected VLU and artifacts | Unrelated units whose complete dependency closure excludes the changed unit |
| Imported interface/declaration changes | Binding/type/call/effect/IR facts that consume it and transitive dependents | Independent units/facts |
| Language/source-profile change | All facts depending on the affected source profile/rules and downstream results | Facts proven independent under an explicit compatibility rule |
| Frontend producer schema/semantics change | Its incompatible serialized results and all dependent facts | Unrelated producers with independently valid dependencies |
| Target triple/features/ABI profile/data layout change | ABI classification, target-dependent PPP, physical lowering and target artifacts | Source typing, source CFG/effects, source Place/Cleanup and target-independent logical IR |
| Backend toolchain/capability change | Results/artifacts that consume the changed backend/toolchain identity | Source semantic facts |
| Declared environment input changes | Producer outputs that consume it and transitive dependents | Results that do not depend on it |
| Dependency graph revision changes | Results consuming affected edges/interfaces; graph-dependent module facts | Source-local facts whose closure excludes the graph |
| Unknown dependency impact | Conservatively invalidate/recompute the affected result scope | No optimistic preservation without proof |

The matrix is a recommended default. Exact dependency ownership and granularity remain with the canonical owner specifications.

## 10. Cache and cross-session reuse

**Recommendation SR-07:**
- A cache entry is a candidate, never proof.
- Reuse validation checks producer/schema version, subject, complete dependency closure, snapshot compatibility, namespace/isolation and integrity/completed publication.
- Cross-session reuse is permitted only when an explicit compatibility verdict proves every relevant dependency compatible.
- Cross-process or remote reuse adds serialization, trust and integrity requirements and remains out of P1-01 implementation scope.
- Unknown dependency impact, corrupt/incomplete records, unsupported schema, stale producer versions or incompatible authority inputs cause rejection/recomputation.
- Cache failure cannot change program semantics or result correctness.

**Open choice:** whether P1-01 uses no persistent cache, process-local cache only, or a more extensive cache. This packet recommends defining correctness independent of cache scope and deferring remote/distributed cache policy.

## 11. Owner-resolution table

| Decision | Candidate resolution | Canonical owner | Status |
|---|---|---|---|
| SESSION-001 | Adopt distinct typed identity domains in §3; representation remains an owner choice | 0086 | Proposed / Open |
| SESSION-007 | Separate source-semantic inputs from target context; define source/generated-input revision without prescribing hash | 0086 | Proposed / Open |
| SESSION-008 | Give TargetContextId its own versioned identity; bind it to CompilationSnapshotId | 0086 | Proposed / Open |
| SESSION-009 | Explicit allowlist/capture for environment and external-tool inputs; undeclared influence disables reuse | 0086 with build owner | Proposed / Open |
| SESSION-010 | Dependency-scoped invalidation; unknown impact is conservative; domain owners invalidate their facts | 0086 coordinates, 0085/0092 own lifecycle | Proposed / Open |
| SESSION-012 | Cache entry carries producer/schema version, subject, complete dependency manifest, compatibility and integrity state | 0086 | Proposed / Open |
| SESSION-013 | Cross-session reuse only after explicit complete-closure compatibility validation | 0086 | Proposed / Open |
| SESSION-023 | Serialized semantic facts require explicit producer/schema/compiler compatibility; no blind cross-version reuse | 0086 plus fact owner | Proposed / Open |
| SESSION-027 | Reuse across target contexts only for facts whose complete dependency closure excludes target dimensions; ABI results remain target-bound | 0086; 0085/0095 consumers | Proposed / Open |
| SESSION-028 | Add conformance for source-vs-target reuse, cross-session compatibility, env/toolchain changes and conservative invalidation | 0086 with 0087 | Proposed / Open |

No SESSION decision is approved by this packet. Recommendations do not alter the canonical decision register.

## 12. Conformance requirements

The fixture matrix should distinguish:
- same source semantics under different target contexts;
- different session/snapshot IDs with an explicitly identical complete fact dependency closure;
- source edit and transitive invalidation;
- toolchain/ABI change with source semantic preservation;
- declared versus undeclared environment inputs;
- producer/schema version incompatibility;
- missing dependency declaration and unknown dependency impact;
- path/locator change versus source content/revision change.

A fixture passes only when an executable producer and independent compatibility oracle exist. The existing matrix scenarios remain Blocked.

## 13. Implementation boundary

This packet authorizes no implementation. In particular it does not authorize:
- a canonical hash algorithm or serialization format;
- persistent/remote cache;
- cross-target VLU capability reuse;
- producer-result schema or API;
- frontend invalidation engine;
- semantic producer implementations;
- any source frontend, source-to-IR or ABI lowering.

## 14. Changelog

- **0.1.0 — 2026-12-25:** Initial owner-resolution packet for SESSION-001/007/008/009/010/012/013/023/027/028. Defines candidate identity domains, dependency-scoped compatibility, target-independent/target-dependent invalidation and cross-session cache requirements. All recommendations Proposed/Open.


## 14. Canonical identity vocabulary and SESSION-001/002 boundary — 2026-12-25

A cross-contract review clarifies the difference between the identity vocabulary in CYR-DOC-0086 v0.2 and candidate names introduced by this packet:

- CYR-DOC-0086 §5 currently lists a generic **Snapshot ID**, **Configuration/Target Context ID**, **Compilation Session ID**, **Compiler Context ID**, and **Compilation Unit ID** as distinct identity domains.
- The packet's `SourceSnapshotId`, `TargetContextId` and `CompilationSnapshotId` are candidate refinements, not already accepted canonical field names or schemas.
- `CompilationUnitId` granularity, allocation and mapping are owned by SESSION-002; SESSION-001 alone cannot close source-unit identity or make D09's `source_unit_identity_ref` resolvable.
- SESSION-001 owns the conceptual separation and exact identity formats for compiler context, session and snapshot. SESSION-007 owns snapshot input/content revision policy; SESSION-008 owns target/configuration context identity/versioning. These decisions must be reconciled, not collapsed into a single universal fingerprint.

Candidate layered model for owner review:

1. **Source-semantic input identity:** source files/revisions, generated source, language/profile rules and semantic configuration.
2. **Target/configuration context identity:** target triple/features, ABI profile, data layout and toolchain inputs that affect physical output.
3. **Compilation snapshot identity:** immutable binding of the applicable source-semantic inputs, target/configuration context where relevant, project/dependency graph revision and admitted external inputs for one compilation view.
4. **Compilation session identity:** one lifecycle/request; it is not content identity.
5. **Compiler context identity:** compatibility domain for compiler-wide services and immutable/versioned compiler configuration.

This layered model is a recommendation, not an accepted schema. The exact relation between the generic 0086 Snapshot ID and the candidate source/compilation snapshot identities remains Open. No bit layout, hash, allocator, canonical field spelling, persistence format or cache key is selected.

Snapshot equality alone does not establish producer-result reuse. Every fact must still declare and validate its complete dependency closure. Target-independent semantic facts may be reusable across target contexts only when the exact compatibility relation proves their dependency closure; target-dependent ABI/physical results remain target-bound. VLU acceptance capability reuse is a separate 0088 decision.

No SESSION decision is approved by this packet. SESSION-001, SESSION-002, SESSION-007, SESSION-008 and the related cache/publication decisions remain Proposed/Open.

- **0.1.1 — 2026-12-25:** Distinguishes canonical identity labels already listed in 0086 v0.2 from proposed SourceSnapshotId/CompilationSnapshotId refinements; clarifies SESSION-001 versus SESSION-002 ownership and the layered candidate model.


## 15. SESSION-001 partial disposition — 2026-12-25

[CYR-DEC-SESSION-001-IDENTITY-001](../decisions/CYR-DEC-SESSION-001-IDENTITY-001_Compiler_Context_Session_Snapshot_Identity_v0.1.0.md) accepts the conceptual meanings and non-interchangeability of CompilerContextId, CompilationSessionId and SnapshotId. This is not acceptance of candidate SourceSnapshotId/CompilationSnapshotId field names and does not select ID encoding, allocator, hashing, persistence or cross-process equality.

The packet's layered candidate model remains useful as an input/compatibility decomposition, but it is not itself a canonical ID schema. SESSION-002 still owns compilation-unit identity; SESSION-007 source/generated input revision and snapshot canonicalization; SESSION-008 target/configuration context identity/versioning. Cache and producer-result reuse still require full dependency-closure validation.

SESSION-001 is partially disposed; its concrete format/encoding subchoices remain Open. No other SESSION decision is closed by this addendum.

- **0.1.2 — 2026-12-25:** Records partial acceptance of SESSION-001 conceptual identity semantics; keeps all representation and dependent decisions Open.


## 16. SESSION-002 partial disposition — 2026-12-25

Accepted CYR-DEC-SESSION-002-UNIT-001 establishes one physical source file as exactly one compilation unit per ICP-1 invocation. The canonical identity domain is the 0086-owned CompilationUnitId, distinct from SourceFile identity, SourceRevision and SnapshotId. It is opaque and snapshot-scoped for ICP-1; cross-snapshot persistence is not promised.

The older `SourceUnitId` wording in P1-01 decisions is descriptive terminology for this CompilationUnitId concept, not a second canonical type. D09 `source_unit_identity_ref` must resolve to CompilationUnitId after the owner contract is implemented.

SESSION-002 remains partially Open for allocation/encoding/collision/persistence and future multi-file/module identity. SESSION-007 remains Open for SourceFileId/SourceRevision, content canonicalization, generated inputs and rename/move behavior. No implementation is authorized.

- **0.1.3 — 2026-12-25:** Records accepted ICP-1 unit granularity and CompilationUnitId semantics; leaves identity representation and source revision policy Open.


## 17. SESSION-007 and SESSION-008 partial dispositions — 2026-12-25

Two bounded owner decisions are now Accepted:

- [CYR-DEC-SESSION-007-SOURCE-SNAPSHOT-001](../decisions/CYR-DEC-SESSION-007-SOURCE-SNAPSHOT-001_Source_Revision_and_Snapshot_Semantics_v0.1.0.md): SourceFileId identifies a logical source resource; SourceRevision binds exact admitted bytes; SourceSnapshotId binds source-semantic inputs and generated-source provenance. SESSION-001 SnapshotId is the complete compilation-input view. CompilationSnapshotId is not a separate canonical identity domain.
- [CYR-DEC-SESSION-008-TARGET-CONTEXT-001](../decisions/CYR-DEC-SESSION-008-TARGET-CONTEXT-001_Target_Context_Identity_v0.1.0.md): TargetContextId is an immutable, versioned target/ABI/backend context. Target-only changes invalidate target-dependent ABI/physical outputs but do not automatically invalidate target-independent source facts whose complete dependency closure excludes target dimensions.

The packet's former three-layer candidate model is reconciled as follows:
1. SourceSnapshotId is an accepted conceptual source-semantic dimension.
2. TargetContextId is an accepted conceptual target dimension.
3. SnapshotId is the accepted SESSION-001 complete compilation-input view that binds the applicable dimensions.
4. CompilationSnapshotId is descriptive only and is not a second canonical ID.

These are conceptual identity semantics, not concrete schemas. Hashing, canonical serialization, ID allocation, collision policy, persistence, rename/move rules, target feature canonicalization, toolchain inventory and cross-context cache reuse remain Open. SESSION-006 dependency graph revision, SESSION-009 environment admission, SESSION-027 cross-target reuse refinements and CYR-DOC-0088 VLU acceptance remain their respective owners. No implementation is authorized.

- **0.1.4 — 2026-12-25:** Records SESSION-007/008 partial decisions and reconciles the candidate source/target/compilation snapshot layers with canonical SESSION-001 SnapshotId.


## 18. SESSION-009 partial disposition — 2026-12-25

Accepted CYR-DEC-SESSION-009-ENV-INPUT-001 establishes default-deny environment admission. Any environment value, filesystem observation, clock/locale/process state or external-tool result that can affect a reusable output must be explicitly admitted and declared in that output's dependency closure. Undeclared influence makes the affected result non-reusable. Changes invalidate only dependent results and transitive dependents; unknown impact is conservative.

Secret values are excluded from ordinary snapshot descriptors, diagnostics, logs and cache metadata. Results depending on secret values are non-reusable across sessions/processes unless a future secure dependency protocol is approved. External-tool results retain tool/version, invocation/configuration, input and exact output provenance. Toolchain/backend components relevant to target analysis remain SESSION-008 TargetContextId dependencies.

SESSION-009 is partial: concrete schemas, allowlist syntax, sandboxing, secure secret protocol, filesystem capture, cache and reproducibility implementation remain Open. SESSION-008/009 dependency ownership is separate. No implementation authorized.

- **0.1.5 — 2026-12-25:** Records SESSION-009 default-deny environment and external-tool input semantics.


## 19. SESSION-006 dependency-graph taxonomy — remains Open

The [SESSION-006 Dependency-Graph Taxonomy and Authority Audit](../Cyrastra_SESSION006_Dependency_Graph_Taxonomy_Audit_2026-12-25.md) identifies distinct workspace membership, package/project dependency, source module/import, build task, frontend fact, IR analysis, declaration/name-resolution and call graphs. Their node/edge semantics, revisions, cycle policies and validity authorities cannot be substituted.

At the time this §19 entry was authored, no SESSION-006 decision had been accepted. The current bounded disposition is reconciled in §20: project/package graph non-applicability is Accepted within ICP-1 only; general SESSION-006 remains Open. CYR-DOC-0007 and CYR-DOC-0063 remain Source Verification Unverified and their originals were not found as standalone files in the inspected tree. Project/package/workspace identities, dependency edges, interface selection, graph revision schema and cycle policies remain Open. CYR-DOC-0086 may bind typed owner-defined graph revision references but cannot invent their semantics.

- **0.1.6 — 2026-12-25:** Records SESSION-006 taxonomy audit and preserves all project/build graph semantics as Open.


## 20. Accepted ICP-1 project/package graph non-applicability — 2026-12-30

[CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001](../decisions/CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001_P1-01_Graph_NonApplicability_v0.1.0.md) now accepts that no project/package dependency graph input or graph revision is required for an ICP-1 invocation. The accepted profile admits exactly one physical source file and one CompilationUnitId and excludes imports, modules, packages and cross-unit references. Same-unit direct calls are source call-graph edges, not project/package dependency edges.

This bounded decision does not waive the complete transitive frontend semantic-fact dependency closure required by VLU-OD-05. It does not create a generic DependencyGraphRevision, package/project graph schema or cycle policy. Workspace membership, package/project dependency edges, interface/version selection, graph revisioning and multi-project isolation remain Open for broader profiles; CYR-DOC-0007 and CYR-DOC-0063 remain Unverified.

The packet remains Proposed and non-normative. Its recommendations do not supersede accepted owner decisions. Current 0086 authority is v0.8; the implementation and conformance obligations remain open. No Gate A/B closure or compiler implementation milestone is claimed.

- **0.1.7 — 2026-12-30:** Reconciles the packet with accepted ICP-1 SESSION-006 graph non-applicability and current CYR-DOC-0086 v0.8; general project/workspace graph semantics remain Open.
