# Cyrastra P1-01 — Compilation Snapshot Identity & Frontend Dependency Invalidation Audit

**Document ID:** CYR-P1-01-SNAPSHOT-FRONTEND-INVALIDATION-AUDIT  
**Version:** 0.1.2  
**Date:** 2026-12-25  
**Status:** Cross-specification engineering audit / Proposed — non-normative; no owner decisions recorded  
**Branch:** `develop`  
**Scope:** Reconcile canonical compilation snapshot identity, frontend fact dependency closure, invalidation ownership and VLU freshness across CYR-DOC-0085/0086/0088/0092 and the P1-01 evidence authority model.

## 1. Executive conclusion

The existing authority split is coherent but not yet operationally closed:

- **CYR-DOC-0086** owns canonical compiler-context, session, snapshot identity and compatibility.
- **CYR-DOC-0085** owns frontend stage orchestration and lifecycle/invalidation of frontend facts.
- Fact-specific semantic analyses remain the sole producers of their respective source facts.
- **CYR-DOC-0088** owns the frontend-to-IR boundary, VLU acceptance/consumption and lowering-preservation obligations.
- **CYR-DOC-0092** owns post-IR analysis lifecycle and invalidation; it does not replace frontend invalidation.
- Target ABI classification remains owned by **CYR-DOC-0095**.

The principal gap is not a missing global ID. It is the absence of one closed, testable contract connecting (1) immutable input/configuration identity, (2) artifact and semantic-subject identity, (3) producer-result identity and direct dependencies, and (4) downstream freshness decisions.

This audit proposes a set of distinctions, mutation classes and conservative rules for owner review. It does **not** choose a hash algorithm, serialization format, canonical ID encoding, cache key, dependency schema, revision protocol, or cross-target VLU reuse policy.

## 2. Identity domains must remain separate

| Domain | Identifies | Must not be treated as |
|---|---|---|
| CompilerContextId | Compatible compiler-wide services and immutable/versioned registries | A compilation or source snapshot |
| CompilationSessionId | One orchestration/lifecycle operation | Immutable source contents |
| CompilationSnapshotId | Canonical immutable input/configuration state under CYR-DOC-0086 | A source file, semantic fact or mutable session |
| Configuration/TargetContextId | Exact target/configuration/toolchain context | Source-language semantic identity |
| SourceUnitId | A source unit within its owning context/project | Content revision or filesystem path alone |
| SourceRevision / content identity | Exact source bytes or generated-input revision | Stable source-unit identity |
| Artifact/Node identity | A node/artifact in a representation and owning snapshot/revision | A semantic fact or proof of freshness |
| SymbolId / SourceTypeId / PlaceId / OperationId | Domain-specific semantic subjects | One another, or LLVM/ABI identities |
| EvidenceId / analysis-result identity | One immutable producer result for an exact subject and dependency set | A global fact independent of dependencies |
| TargetProfileId | Exact ABI/data-layout/backend classification input | Source semantic profile identity |

A path or URI is provenance/lookup information, not proof that contents are unchanged. The same path may name different bytes; identical bytes at two paths do not automatically make source-unit identity interchangeable. A stable AST/Node ID likewise does not prove that attached semantic facts remain valid after a dependency changes.

The exact encoding and ownership of these IDs remain with CYR-DOC-0084/0086 and relevant semantic specifications. No new competing CompilationSnapshotId scheme should be introduced by the evidence proposal.

## 3. Snapshot dimensions and compatibility

The snapshot contract should explicitly classify inputs by semantic domain rather than flatten every input into one undifferentiated invalidation rule.

| Input dimension | Candidate owner | Facts potentially affected |
|---|---|---|
| Source bytes / generated source revision | CYR-DOC-0086 identity; source loader/provenance producer | Lexing, parsing, AST, declarations, binding and all dependent source facts |
| Source-unit membership / project graph / module interface | CYR-DOC-0086 identity and project/build authority | Module inventory, visibility, binding, call graph and dependent facts |
| Language version / approved source profile / grammar / semantic rule-set version | Approved language authority; snapshot binds exact version | All facts whose interpretation depends on the changed rule set |
| Frontend producer/schema version | CYR-DOC-0085 lifecycle plus producer-specific contract | Results produced under incompatible producer semantics/schema |
| Compiler configuration / enabled language features | CYR-DOC-0086 snapshot/configuration binding | Only facts whose declared prerequisites include those settings; conservative invalidation if impact is unknown |
| Target triple / ABI profile / data layout / backend capabilities | CYR-DOC-0086 target context; CYR-DOC-0095 ABI authority | Target-dependent PPP validation, ABI classification and physical lowering |
| Diagnostic presentation-only settings | Diagnostic/rendering authority | Diagnostic rendering/provenance only, unless the setting changes semantic acceptance |
| Toolchain identity | CYR-DOC-0086 build context; backend/toolchain contracts | Backend/ABI/codegen outputs and any producer that explicitly depends on toolchain behavior |

**Required separation:** a target-only change must not invalidate source-level binding, SourceType, source CFG or ownership facts merely because the session as a whole receives a different target context. It must invalidate target-dependent results. Reuse across target contexts is permitted only where an explicit compatibility contract proves that the particular result is target-independent. The default for an unclassified dependency is conservative invalidation.

The existing 0086 draft allows target/toolchain data to participate in session snapshot/configuration identity while the VLU review requires target-independent semantic payload. This is not necessarily a contradiction, but the contracts must distinguish semantic snapshot identity, target-context identity and VLU acceptance compatibility. No cross-target VLU reuse policy is selected here.

## 4. Fact identity, dependency closure and freshness

A producer result should be understood as immutable and scoped to:

1. an exact producer authority and producer/schema version;
2. one semantic fact family and exact subject identity;
3. one canonical snapshot or explicitly permitted immutable authority input;
4. the direct dependency identities/revisions it consumed;
5. the outcome and provenance needed by its validator.

The transitive dependency closure is obtained by following those direct dependencies; consumers must not reconstruct it from source paths or assume it from pass order.

A result is current only if:
- its subject still resolves to the same domain identity in the requested snapshot;
- its producer/schema and semantic-rule versions remain compatible;
- every required direct and transitive dependency is available and admissible;
- every dependency is compatible with the requested snapshot/context under an explicit rule;
- no relevant mutation has invalidated it;
- any preservation/recomputation claim has been accepted by the authority assigned to that invariant.

A shared immutable authority input (for example an approved profile version) may be referenced across snapshots only by exact version. A mutable session, stale cache entry or matching source path is not such an authority input.

The exact record shape and statuses remain open. In particular, do not collapse NotRun, Unknown, Unsupported, Invalid/Rejected, Stale and InternalFailure. Absence of a producer result is not proof of non-applicability.

## 5. Candidate invalidation graph

The following is a dependency relation, not a mandatory total pass order:

```text
Snapshot inputs / approved profile / rule-set versions
  -> source acquisition, decoding, lexing, parsing, recovery state
  -> declarations and module inventory
  -> binding, SymbolId and selected callee/operation
  -> SourceTypeId, signatures and type-dependent selections
  -> source CFG, call graph, effects, divergence and normal-return facts
  -> Place / initialization / Move / borrow / Drop facts
  -> provenance and source-to-IR mapping
  -> VLU acceptance verdict (one exact lowering unit + transitive closure)
  -> logical IR facts and verifier results
  -> PPP validation (if an owner-approved route requires it)
  -> target ABI classification and physical lowering
```

This diagram intentionally does not decide the semantic ordering or resolve cycles among call/effect/CFG/ownership analyses. CYR-DOC-0085 must continue to own frontend dependency scheduling and cycle/convergence policy. CYR-DOC-0092 owns the later IR-analysis lifecycle.

## 6. Mutation-to-invalidation matrix

| Mutation / changed input | Minimum candidate invalidation | Potentially preservable only with explicit proof |
|---|---|---|
| Source bytes in one unit | That unit's decode/lex/parse/recovery and all transitively dependent declarations, bindings, types, CFG/effects, Place, provenance, VLU and downstream results | Facts in independent units only if module/interface dependencies prove independence |
| Source-unit add/remove/rename or module membership change | Module inventory, declaration collection, visibility/import resolution, call graph and all dependents | Unrelated units only if project/module dependency closure proves no edge |
| Declaration name/kind/signature/visibility change | Affected SymbolId/binding and all type/call/effect/CFG/Place/VLU dependents | Facts outside the reverse dependency closure |
| Binding/callee/selected operation change | Type facts depending on selected operation, call graph, effects, CFG/termination, Place where operation semantics matter, VLU and downstream | Independent source facts |
| Source type rules or canonical type identity change | Affected SourceType/signature facts and all dependent semantic/lowering facts | Facts whose declared rule dependencies are unchanged |
| Call edges, CFG edges, exits or control-flow semantics change | Source CFG/reachability, call graph summaries, effects/divergence/normal return, cleanup/ownership, VLU and downstream | Independent functions only if interprocedural summaries and dependency closure prove it |
| Place/ownership/borrow/initialization/Drop premises change | Relevant Place/ownership/cleanup facts, VLU and all consumers relying on them | Unrelated semantic families not depending on those facts |
| Source-coordinate/provenance mapping changes without semantic bytes changing | Provenance and diagnostics; VLU/lowering only if provenance is a required dependency | Semantic binding/type/CFG facts only if their contracts explicitly exclude provenance dependency |
| Frontend producer implementation or result schema changes | Results from incompatible producer/schema versions and all dependent facts | Reuse only under an explicit compatibility/migration proof |
| Language/profile/grammar/semantic rule version changes | Every fact whose interpretation depends on the changed authority version; default all source-derived facts if dependency impact is unknown | Explicitly independent facts only with declared dependency evidence |
| Target ABI profile/data layout/backend capability changes | Target-dependent PPP validation, ABI classification, physical argument/result lowering and target artifacts | Source binding/type/CFG/Place and target-independent logical IR facts where contracts prove independence |
| Diagnostic rendering-only setting changes | Diagnostic rendering/cache entries | Semantic facts and VLU acceptance if no semantic input changed |
| Unknown or undeclared mutation | Conservative invalidation of the affected analysis domain and all downstream consumers | Nothing may be reused optimistically |

This table is a review proposal. Exact mutation vocabulary and preservation-certificate requirements must be reconciled with FRONT-008/009, SESSION-010/027 and OPT-010/013. It does not create a new pass manager.

## 7. Ownership and handoff invariants

1. **0086 identifies and checks compatibility.** It does not compute binding, type, CFG, effects, Place or ownership facts.
2. **0085 coordinates frontend freshness.** It invalidates/recomputes frontend facts according to declared dependencies; it does not become the semantic producer.
3. **Fact producers own their results.** A scheduler or cache cannot manufacture or upgrade a semantic fact.
4. **0088 validates the lowering boundary.** A VLU must pin one exact accepted snapshot and a complete admissible dependency closure. The acceptance verdict is distinct from the semantic facts and from the read-only VLU capability.
5. **0092 owns post-IR lifecycle.** A frontend edit cannot be handled solely by the IR pass manager; post-IR invalidation begins from the new/changed IR revision after lowering.
6. **0095 owns target ABI classification.** A target-context change invalidates target-dependent classification without gratuitously invalidating target-independent source semantics.
7. **No mixed-snapshot closure.** A VLU or consumer must reject a dependency set that silently combines incompatible snapshots/revisions.
8. **Fail closed.** Missing, unknown, stale, unsupported, rejected or internally failed required evidence cannot be treated as valid or NotApplicable.
9. **Preservation is explicit.** A fact survives a mutation only where the relevant authority accepts a preservation proof; a stable ID, unchanged path or pass declaration alone is insufficient.
10. **Publication is atomic.** Consumers must not observe partially published producer results or a dependency closure assembled from different snapshot generations. The exact transaction/concurrency mechanism remains open.

## 8. Unresolved owner decisions — deliberately not selected

- SESSION-001/007: canonical identity fields, source-content identity and snapshot construction.
- SESSION-008/027: separation of semantic snapshot from target/configuration context and cross-target reuse.
- SESSION-010: dependency record schema, incremental granularity and invalidation algorithm.
- FRONT-008/009/018: frontend dependency graph, invalidation protocol and transactional mutation behavior.
- VLU-03/04/05/09 and LOWER decisions: transitive closure, atomic acceptance, lifetime and stale-handle behavior.
- OPT-010/013 and CYR-DOC-0092: post-IR preservation/invalidation protocol.
- Exact producer/schema version compatibility, status taxonomy, diagnostic provenance and atomic publication mechanism.
- Which immutable authority inputs may be shared across snapshots, and under what exact compatibility proof.

No hash algorithm, cache-key format, persistent storage model, API, C++ type, lock strategy or serialized schema is approved.

## 9. Conformance coverage proposal

The new P1-VER-011 fixture should exercise a source/configuration mutation, verify transitive frontend invalidation, reject a mixed-snapshot VLU dependency set, and verify that a target-only change preserves target-independent semantic facts while invalidating target-dependent ABI/PPP results. Its expected result remains conditional on SESSION/FRONT/VLU owner decisions.

The fixture is Blocked and is not an executable test. Existing P1-VER-009, P1-VER-010 and P1-ABI-009 remain separate: atomic VLU acceptance, post-IR invalidation and target ABI invalidation are not substitutes for frontend dependency propagation.

## 10. Status and non-claims

- CYR-DOC-0085/0086/0088/0092 v0.2 remain Draft / Proposed new editions; their v0.1 originals remain Lost — Owner Declared where registered.
- This audit does not recover historical originals or upgrade document authority.
- Gate A and Gate B remain Open; GA-05 remains Open / blocking.
- No SESSION, FRONT, VLU, LOWER or OPT owner decision is accepted by this document.
- No canonical hash, ID encoding, dependency schema, cache key, invalidation API, preservation certificate or concurrency mechanism is selected.
- No frontend pass manager, VLU, semantic producer, invalidation engine or executable conformance test is implemented.
- Compiler implementation progress remains **1/10 (10%)**.

## 11. Changelog

- **2026-12-25:** Reconciled the existing identity, session, frontend dependency, VLU and evidence-authority documents into a candidate snapshot/fact invalidation model. Added one blocked fixture proposal. No owner decision, gate state or implementation claim changed.


## 11. D09 source-unit identity and accepted VLU architecture reconciliation — 2026-12-25

A direct source-contract comparison exposed two concrete reconciliation items:

1. D09 schema v0.1.2 named `SourceUnitId`, but CYR-DOC-0086 v0.2's identity inventory names a Compilation Unit ID and leaves SESSION-001 (identity formats) Open. The audit must not treat SourceUnitId as already canonical. D09 v0.1.5 changes this to an opaque `source_unit_identity_ref` that must resolve through the 0086-owned canonical unit identity contract. No new identity encoding or alias is approved; the exact mapping remains Open.
2. Older VLU closure-review prose still says VLU-01 is open. CYR-DEC-0088-VLU-001 v0.2.0 has already accepted VLU-OD-01 (one function per VLU) and VLU-OD-08 (separate immutable module-validation context). The stale review status is corrected. The function VLU depends on the separately Accepted module context, exact canonical snapshot, complete dependency closure and D09 source-unit proofs.

The accepted module context is not a D09 proof and must not be folded into either Place or Cleanup evidence. Its subject, snapshot, dependency closure and verdict are independently validated. Invalidation of module context invalidates dependent function VLU capabilities, as VLU-OD-08 requires.

This reconciliation does not close SESSION-001…028 or FRONT-001…025, does not select an ID encoding or compilation-unit granularity, and does not authorize implementation. D09 proof issuance remains Open.


## 12. D09 identity reference wording correction — 2026-12-25

D09 schema v0.1.6 removes all residual assertions that SourceUnitId is already defined by CYR-DOC-0086. The schema requires an opaque reference to the canonical 0086 unit identity; SESSION-001 still owns the unresolved exact mapping/encoding. This preserves the authority boundary and does not create an alternate identity system.


## 13. Snapshot and producer-result identity field names remain owner-resolved — 2026-12-25

A further schema pass found that D09 v0.1.4 still assumed `CompilationSnapshotId`, `EvidenceId` and `issued_at_revision` as canonical field names. The current 0086 v0.2 draft uses the generic Snapshot ID label; the snapshot owner packet's CompilationSnapshotId is only Proposed. The frontend lifecycle packet proposes ProducerResultId, but it is also not approved. D09 v0.1.5 therefore uses:
- `snapshot_identity_ref` — opaque canonical reference owned by 0086;
- `producer_result_identity_ref` — opaque producer-result reference owned by 0085;
- `publication_generation_ref` — immutable publication generation owned by 0085 and bound to 0086 context.

These are typed references, not new ID domains. SESSION-001 and FRONT-005/018 remain Open.


## 8. SESSION-007/008 owner decisions and contradiction resolution — 2026-12-25

Accepted:
- CYR-DEC-SESSION-007-SOURCE-SNAPSHOT-001: SourceFileId, SourceRevision, SourceSnapshotId and complete SnapshotId are distinct. SourceRevision is exact admitted bytes; source paths are locators; generated source retains generator/version/input provenance. SourceSnapshotId is source-semantic; SESSION-001 SnapshotId is the complete compilation-input view. CompilationSnapshotId is not a separate canonical ID.
- CYR-DEC-SESSION-008-TARGET-CONTEXT-001: TargetContextId is an immutable versioned target/ABI/backend context; source-semantic configuration and target configuration are separate dimensions. Target-only changes invalidate target-dependent ABI/physical results but do not automatically invalidate source facts whose full dependency closure excludes target dimensions.

This resolves the former apparent 0086/VLU contradiction by distinguishing three things: source-semantic input identity (SourceSnapshotId), target context identity (TargetContextId), and complete compilation input binding (SnapshotId). A target-independent VLU payload may remain semantically independent, but its acceptance capability remains governed by CYR-DOC-0088; no cross-target acceptance reuse is authorized.

The invalidation table in §3 is now an accepted conceptual default under these owner decisions, subject to complete per-result dependency declarations and conservative handling of unknown dependencies. This does not make the audit a normative replacement for CYR-DOC-0085/0088/0095.

SESSION-007/008 remain partial: concrete ID schema/encoding, hashing, canonical serialization, toolchain inventory, source rename/move semantics, dependency graph identity and environment admission remain Open. No implementation or cache design is authorized.

- **0.1.1 — 2026-12-25:** Records SESSION-007/008 decisions and resolves the source-snapshot/target-context/complete-snapshot separation.


## 9. SESSION-009 environment and external-tool input boundary — 2026-12-25

Accepted CYR-DEC-SESSION-009-ENV-INPUT-001 establishes default-deny admission for environment and external-tool state. Every input capable of affecting a reusable result must be explicitly admitted and appear in that result's dependency closure. Undeclared influence makes the affected result non-reusable. Invalidation is dependency-scoped; unknown impact is conservative.

Sensitive values must not be stored in ordinary descriptors, diagnostics, logs or cache metadata. Secret-dependent results are non-reusable across sessions/processes absent a future secure protocol. External-tool results require exact tool/version, invocation/configuration, input and consumed-output provenance. Target/toolchain components remain under SESSION-008 where relevant.

This closes no sandbox or cache implementation question. Concrete dependency schema, allowlist, secure secret handling, external-tool trust and reproducibility remain Open.

- **0.1.2 — 2026-12-25:** Records SESSION-009 accepted conceptual admission and non-reuse boundary.
