# CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001 — P1-01 Project/Package Graph Non-Applicability

**Decision ID:** CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001  
**Version:** 0.1.0  
**Date:** 2026-12-30  
**Status:** Accepted within ICP-1 only; general SESSION-006 remains Open  
**Authority:** Project-owner delegated technical decision authority  
**Scope:** CYR-DOC-0086 SESSION-006 and the accepted ICP-1/P1-01 profile only  
**Branch:** `develop`

## 1. Decision

For an ICP-1 compilation invocation, no project/package dependency graph is part of the source-compilation input model and no project/package graph revision is required.

This follows from the already accepted ICP-1 boundaries:

- exactly one physical source file is admitted per compilation invocation;
- that file forms exactly one CompilationUnitId;
- imports, modules, packages, cross-unit references and multi-file declaration collection are excluded;
- direct calls are restricted to functions within the same source unit.

Accordingly, CYR-DOC-0086's requirement to bind typed project/package dependency graph revisions applies only when such project/package graph inputs are actually admitted by a broader build or compilation profile. It does not impose a fictitious graph on ICP-1.

## 2. Graph-family separation

This decision does **not** eliminate or replace other dependency relations:

1. **Frontend semantic-fact dependency graph** remains owned by CYR-DOC-0085 and its semantic producers. VLU acceptance still requires complete transitive dependency closure.
2. **Call graph** remains a source-semantic relation governed by the accepted ICP-1 call/effect profile. Same-unit direct-call edges are not project/package dependency edges.
3. **Build task graph** remains under its build-orchestration authority and is not inferred from source calls or frontend fact dependencies.
4. **IR analysis dependency graph** remains under CYR-DOC-0092 and its IR analysis owners.
5. **Workspace membership and package/project dependency graphs** remain broader build/workspace concerns; this decision creates no node, edge, identity, resolution or cycle schema for them.

No generic `DependencyGraphRevision` may be used to represent more than one graph family.

## 3. Snapshot and identity consequences

- The ICP-1 SnapshotId binds the admitted source-semantic inputs and the other inputs explicitly required by the accepted snapshot/target/environment decisions.
- No project/package graph revision reference is required when no project/package graph input is admitted.
- CompilationUnitId remains the distinct, snapshot-scoped identity established by CYR-DEC-SESSION-002-UNIT-001.
- Frontend fact dependency closure remains mandatory and is not represented by inventing a project/package graph revision.
- A build system may later contribute an owner-defined project/package graph input if a broader profile or requested output actually consumes it. Such an input must be typed, versioned and declared by its owning contract.

This decision does not define an encoding for absence, an ID allocator, a hash, snapshot serialization or a cache key.

## 4. Explicitly Open

The following remain Open under general SESSION-006 and their respective owners:

- WorkspaceId, ProjectId and PackageId identity and membership semantics.
- Package/project dependency node and edge schemas, resolution and interface/version selection.
- Dependency graph revision representation and canonicalization.
- Package/project cycle legality, detection stage, diagnostics and failure policy.
- Mapping between workspace, project/package, source module, build task and artifact graphs.
- Multi-project isolation, shared dependency trust and cache namespace rules.
- CYR-DOC-0007 and CYR-DOC-0063 source verification or owner-authorized replacement editions.

No unverified specification is promoted to normative authority by this decision.

## 5. Conformance obligations

Future ICP-1 fixtures must establish that:

- one admitted source file creates one CompilationUnitId and does not create a project/package dependency graph;
- same-unit direct-call edges are never encoded or consumed as project/package dependency edges;
- frontend semantic-fact dependency closure is still required for VLU acceptance;
- a build-task graph revision cannot satisfy a frontend-fact dependency or call-graph requirement;
- a missing project/package graph reference is not treated as an error when the ICP-1 profile admits no such graph input;
- if a broader profile admits project/package inputs, those inputs require their own owner-defined typed graph identity and compatibility validation.

These fixtures do not establish that the graph or VLU implementation exists.

## 6. Consequences and non-claims

- SESSION-006 is **partially disposed for ICP-1 only** with respect to project/package graph non-applicability.
- General SESSION-006 remains Open.
- The decision does not approve multi-project compilation, packages, modules, imports, project/workspace schemas, build graph schemas, or cache reuse.
- It does not close FRONT-005/018, VLU hosting, D09 proof issuance/validation, D11/D12 implementation or any Gate A/B criterion.
- Gate A and Gate B remain Open; compiler implementation progress is unchanged.

## 7. Changelog

- **0.1.0 — 2026-12-30:** Accepts project/package dependency graph non-applicability for the single-file, no-import ICP-1 profile. Preserves frontend fact, call, build-task and IR-analysis graph separation; general SESSION-006 remains Open.
