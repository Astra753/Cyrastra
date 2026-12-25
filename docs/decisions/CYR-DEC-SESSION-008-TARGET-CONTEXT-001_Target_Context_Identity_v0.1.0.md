# CYR-DEC-SESSION-008-TARGET-CONTEXT-001 — Target and Configuration Context Identity Semantics

**Decision ID:** CYR-DEC-SESSION-008-TARGET-CONTEXT-001  
**Version:** 0.1.0  
**Date:** 2026-12-25  
**Status:** Accepted — conceptual target-context semantics and dependency boundary; concrete schema remains Open  
**Authority:** Project-owner delegated technical decision authority  
**Scope:** CYR-DOC-0086 SESSION-008; target-dependent compilation inputs and their invalidation boundary  
**Branch:** `develop`

## 1. Decision

### 1.1 TargetContextId

TargetContextId identifies one immutable, versioned target/configuration context relevant to target-dependent compilation results. It is distinct from CompilerContextId, CompilationSessionId, SnapshotId, SourceSnapshotId, SourceTypeId, LogicalIRTypeId and ArtifactId.

A target context may bind, when relevant:
- target triple and target architecture/OS/environment;
- target feature set and CPU feature baseline;
- data layout;
- ABI family/profile and its exact version;
- backend target capabilities and lowering configuration;
- toolchain/backend component identities and versions that can affect target analysis or physical output;
- target-specific code-generation options and explicitly admitted configuration inputs.

TargetContextId is not merely the target triple. Two contexts with the same triple but different ABI profile, data layout, feature set, backend capability or relevant toolchain version are different target contexts.

### 1.2 Configuration separation

Configuration inputs must be classified by the semantic domain they affect:

- Source-semantic language/profile/feature settings belong to SourceSnapshotId.
- Target/ABI/data-layout/backend settings belong to TargetContextId.
- Project/dependency graph revisions remain their own identity domain.
- Environment and external tool outputs are admitted only when explicitly declared as dependencies.
- Diagnostic presentation-only settings do not alter semantic snapshot identity unless they change semantic acceptance.

The complete SnapshotId binds the applicable source snapshot, target context, dependency graph state and admitted build inputs. A target context is therefore a separately identifiable dimension, not an alternative universal snapshot.

### 1.3 Toolchain membership

A toolchain component belongs to TargetContextId only when its identity/version/capability can affect a target-dependent analysis or physical output under the selected build contract. A toolchain change must not automatically invalidate source-level facts that do not consume it.

Compiler frontend/pass implementation versions remain producer/schema dependencies, not automatically target-context members. They invalidate the producer results whose semantics/schema they change under the frontend fact lifecycle contract.

## 2. Target-only invalidation boundary

A target-only change must invalidate or revalidate, at minimum, every result that consumes the changed target dimension, including:
- ABI classification and physical call/result plans;
- target-dependent PPP validation/plans;
- target-specific lowering and backend validation;
- object code, linked artifacts and target artifact metadata.

A target-only change must not automatically invalidate, where the complete dependency closure excludes target dimensions:
- lexing and parsing;
- source name binding and declaration identity;
- SourceType identity and source value semantics;
- source CFG, call graph and source-level effect summaries;
- source Place/ownership/Cleanup facts;
- target-independent logical IR identity/types/CFG.

This preservation is conditional on complete declared dependencies and an explicit compatibility verdict. An unclassified or unknown dependency impact is conservatively invalidated.

### 2.1 VLU boundary

Target independence of a VLU semantic payload does not imply that its acceptance capability or validation result can be reused across target contexts. VLU acceptance binding and cross-target acceptance reuse remain owned by CYR-DOC-0088. This decision grants no cross-target VLU reuse.

## 3. Snapshot binding and immutability

- A compilation SnapshotId binds the applicable TargetContextId where target-dependent outputs are requested.
- A TargetContextId descriptor is immutable and versioned after admission.
- Any change to a target-context member that can affect target-dependent results requires a different TargetContextId.
- A session may produce source-semantic results and target-dependent results with different dependency closures; target dependence must be declared per result, not inferred from session membership alone.
- Equal TargetContextId does not prove a producer result current; producer/schema version, subject and full dependency closure still require validation.

## 4. Explicitly Open

- TargetContextId width, representation, allocation, collision policy, serialization and persistence.
- Canonical target descriptor schema and versioning/migration.
- Exact toolchain component inventory and version normalization.
- Target feature implication/canonicalization rules.
- Cross-target semantic fact reuse implementation and cache namespaces.
- VLU acceptance compatibility and cross-target reuse (CYR-DOC-0088).
- Exact backend/ABI classification schemas and conformance implementation.
- Environment admission and external-tool provenance (SESSION-009).
- Full target matrix beyond the currently accepted Windows x64 ABI profile.

## 5. Consequences

- SESSION-008 is partially disposed for TargetContextId meaning, immutable versioned descriptor semantics and target-only invalidation boundary.
- SESSION-007 owns SourceSnapshotId and source revision semantics; SESSION-001 SnapshotId binds the complete compilation input view.
- SESSION-027 may refine cross-target reuse but may not weaken the dependency-closure rule or infer reuse from ID equality.
- SESSION-028 owns the broader conformance coverage.
- No backend implementation, ABI change, cache design or VLU cross-target reuse is authorized.
- Gate A and Gate B remain Open; compiler implementation progress is unchanged.

## 6. Conformance obligations

Future tests must reject:
- treating target triple alone as complete TargetContextId;
- treating TargetContextId as SourceSnapshotId or SnapshotId;
- failing to invalidate ABI/physical outputs on a relevant target-context change;
- invalidating target-independent source facts solely because TargetContextId changed when their full dependency closure excludes it;
- preserving results with unknown target dependency impact;
- assuming VLU acceptance reuse from target-independent semantic payload;
- using target context equality as proof that a result's producer/schema/subject/dependencies remain current.

## 7. Changelog

- **0.1.0 — 2026-12-25:** Accepts TargetContextId conceptual semantics, target configuration classification and target-only invalidation boundary. Concrete schema/encoding and cross-target reuse implementation remain Open.
