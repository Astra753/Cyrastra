# Cyrastra SESSION-006 Dependency-Graph Taxonomy and Authority Audit — 2026-12-30

**Status:** Non-normative cross-specification audit; SESSION-006 remains Open generally and is partially disposed within ICP-1  
**Branch:** `develop`  
**Scope:** CYR-DOC-0086 §8.1 and graph identity/revision boundaries  
**Evidence limitation:** CYR-DOC-0007 (Package Manager & Build System Specification) and CYR-DOC-0063 (Workspace & Monorepo Management Specification) remain Source Verification Unverified; their standalone originals were not found in the inspected `develop` tree.

## 1. Finding

The term "dependency graph" is overloaded across Cyrastra specifications and audits. A single untyped graph model or revision token would conflate different node/edge semantics, cycle policies, ownership and validity evidence.

The available evidence supports a taxonomy of distinct graph families, but does not support a normative package/project graph schema or cycle policy. In particular, CYR-DOC-0007 and CYR-DOC-0063 cannot be treated as verified normative sources merely because the registry assigns them likely responsibilities.

## 2. Graph families that must remain distinct

| Graph family | Nodes / edges at a high level | Candidate/known authority | Current status |
|---|---|---|---|
| Workspace membership graph | Workspaces and member projects | CYR-DOC-0063 | Unverified; no schema or membership semantics accepted |
| Package/project dependency graph | Projects/packages and declared dependency/interface edges | CYR-DOC-0007; CYR-DOC-0063 | Unverified; no node identity, resolution or cycle semantics accepted |
| Source module/import graph | Source modules and language-level import/reference edges | Language/module authorities | ICP-1 excludes modules/imports; full-language model remains Open |
| Build task graph | Build tasks and declared input/output/order edges | CYR-DOC-0064 per recovery/registry mapping | Original source verification pending; no task schema accepted by this audit |
| Frontend semantic-fact dependency graph | Typed facts/results and producer-consumer dependency edges | CYR-DOC-0085 and semantic domain owners | Candidate lifecycle contracts; semantic owners retain fact validity |
| IR analysis dependency graph | IR subjects/analyses and transformation/analysis dependencies | CYR-DOC-0092 and IR domain owners | Separate post-IR lifecycle authority |
| Declaration/name-resolution graph | Declarations, references, scopes and resolution relations | Language semantic authorities | Not equivalent to package or build dependency graph |
| Call graph | Functions and direct-call edges under the selected source profile | Language semantic authorities | ICP-1 direct-call subset; cycle/effect policy remains separately governed |

This table is a taxonomy, not a normative graph schema. The "candidate/known authority" column does not upgrade unverified documents.

## 3. Required separation invariants

1. A graph revision is typed by its graph family and owner. No generic revision may stand in for another graph's completeness or freshness evidence.
2. A package/project dependency edge is not a frontend fact dependency edge, build task ordering edge, source import edge or call edge.
3. A graph's acyclicity does not prove another graph is acyclic. Cycle legality and detection stage are family-specific.
4. Build task completion does not prove semantic fact validity. Semantic fact validity is determined by the owning producer/consumer dependency contracts.
5. A frontend/IR fact graph may be used to schedule analysis, but the scheduler does not become an authority for semantic truth.
6. CYR-DOC-0086 may bind opaque, owner-defined graph revision references into SnapshotId; it must not invent package/module/build graph semantics.
7. A multi-project compilation cannot be normatively specified until project/package identity, membership and dependency-resolution owners are verified or explicitly replaced by owner-authorized new editions.

## 4. SESSION-006 disposition

SESSION-006 remains Open for the general multi-project model. The bounded ICP-1 project/package graph non-applicability decision is now Accepted; the following general-profile prerequisites are still not satisfied:
- authenticated CYR-DOC-0007 package/build specification or explicit owner authorization for a new edition;
- authenticated CYR-DOC-0063 workspace specification or explicit owner authorization for a new edition;
- canonical ProjectId/PackageId and workspace membership semantics;
- typed package/project dependency node and edge schema;
- dependency interface/version selection and graph revision semantics;
- cycle legality, detection stage, diagnostics and failure policy;
- mapping between project/package graph, source module graph, compilation units and build task graph.

The existing CYR-DOC-0086 §8.1 is therefore a high-level proposed coordination statement only. It must not be interpreted as approval of a universal dependency graph.

## 5. Safe next actions

1. Recover and authenticate CYR-DOC-0007 and CYR-DOC-0063 originals, or obtain owner authorization for replacement editions.
2. Reconcile package/project/workspace identity with existing source/build and artifact contracts.
3. Define typed graph-family owners and revision references.
4. Only then specify project dependency edges, interface selection, cycle policy and snapshot binding.
5. Keep frontend fact and IR analysis dependency graphs under their own lifecycle authorities.
6. Add executable conformance only after graph schemas and owner decisions exist.

## 6. Consequences

- This audit itself accepts no owner decision. CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001 separately accepts project/package graph non-applicability within ICP-1 only; general SESSION-006 remains Open.
- No ProjectId, PackageId, WorkspaceId or generic DependencyGraphRevision schema is created.
- No module/import/build graph API or implementation is authorized.
- Gate A and Gate B remain Open.
- Compiler implementation progress is unchanged.

## 7. Changelog

- **0.1.0 — 2026-12-25:** Audits graph-family conflation, records source-verification blockers and preserves SESSION-006 as Open.
- **0.1.1 — 2026-12-30:** Reconciles the audit with the accepted ICP-1-only project/package graph non-applicability decision; keeps general workspace/project/package graph semantics Open.


## 8. ICP-1 bounded graph non-applicability reconciliation — 2026-12-30

[CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001](decisions/CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001_P1-01_Graph_NonApplicability_v0.1.0.md) now accepts that an ICP-1 invocation does not admit a project/package dependency graph: it has exactly one physical source file and one CompilationUnitId, excludes imports/modules/packages/cross-unit references, and permits only same-unit direct calls. Consequently, a project/package graph revision is not required for this bounded profile.

This does not waive VLU's complete frontend semantic-fact dependency closure. Nor does it conflate the source call graph, frontend fact dependency graph, build task graph or IR analysis graph. The separate graph-family taxonomy in §§2–3 remains in force.

The accepted decision does not define a general project/package graph. CYR-DOC-0007 and CYR-DOC-0063 remain Unverified and absent as standalone verified sources. Workspace/project/package identities, edge schemas, resolution, interface selection, graph revisioning, cycle rules and multi-project isolation remain Open for broader profiles. No generic DependencyGraphRevision is created, and no compiler implementation or Gate A/B closure is claimed.
