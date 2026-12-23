# Cyrastra — CYR-DOC-0007 / CYR-DOC-0086 Project-Build & Compiler-Context Cross-Specification Audit — 2026-12-23

**Status:** Non-normative source-availability and authority-boundary audit. No specification is approved by this document.
**Branch:** `develop`
**Audited baseline:** `6458735f5571e2181b51cc9eabd0eeacd529b16e`

## 1. Scope and evidence limits

Reviewed the complete available CYR-DOC-0086 v0.2 text, the canonical document registry, the specification recovery plan, the project/build boundary audit, and the repository tree on `develop`.

Critical source limitation:
- The registry identifies CYR-DOC-0007 as **Package Manager & Build System Specification v0.1**, Legacy ID 59274, Source Verification **Unverified**, Design status **Not established**.
- No standalone CYR-DOC-0007 specification file is present in the inspected repository tree. The registry row and references in other documents are not the original specification.
- The Recovery Plan names CYR-DOC-0007 as the package/build authority but does not provide its complete clauses or an authenticated original.
- Therefore this pass cannot perform a clause-by-clause CYR-DOC-0007 compatibility review, verify its exact authority scope, or assert that it has accepted design decisions.
- CYR-DOC-0086 v0.2 is available, but its source status is **Lost — Owner Declared (v0.1)** and its v0.2 lifecycle is **Draft / Proposed**. It is explicitly a new edition, not a reconstruction. Its 28 SESSION decisions remain Open.

This audit distinguishes registry-level role assignment from verified normative authority.

## 2. Documents and related owners

| Document / authority | Available evidence | What can be concluded |
|---|---|---|
| CYR-DOC-0007 v0.1 | Registry row, Recovery Plan references; no standalone file in current tree | Title and intended package/build role are known; clauses and design decisions are not verified |
| CYR-DOC-0086 v0.2 | Full Draft / Proposed text | Proposed context/session/snapshot architecture can be audited internally |
| CYR-DOC-0059 | Registry title: Incremental Compilation & Build Cache | Likely related owner; its full source has not been reconciled in this pass |
| CYR-DOC-0064 / 0065 | Recovery Plan dependency mapping | Build orchestration/task graph and reproducibility/fingerprint ownership are assigned there in surviving recovery notes |
| CYR-DOC-0066 / 0067 | Recovery Plan dependency mapping | Toolchain and SDK/platform integration are separate authorities |
| CYR-DOC-0018 / 0097–0099 | Registry titles and 0086 authority map | Deployment/build outputs, linker, executable and artifact metadata are separate boundaries |
| Source-language module/import authorities | Registry includes CYR-DOC-0101 Module System & Runtime Reflection; language grammar/semantic sources remain incompletely verified | Exact compile-time module/import authority is not established by this pass |

## 3. CYR-DOC-0086 internal consistency and boundary findings

### XSP-01 — Project is described as both a build and semantic boundary

Section 3 defines Project as a “build and semantic boundary” containing units, configuration and dependency relationships. Section 7.1 then assigns project configuration and declared dependency relationships to the package/build system, while source-language module/import semantics are explicitly out of scope.

This wording can be read as making Project the semantic namespace or resolution boundary, although the document does not define whether that is intended.

**Required clarification:** distinguish:
1. project/build identity and package dependency scope;
2. language module/namespace identity and visibility;
3. compilation-unit identity and its membership in project/snapshot.

Do not infer that a package project automatically creates one source namespace or one language module.

### XSP-02 — Dependency graph terminology is overloaded

Sections 3, 6, 8 and 11 refer to project/dependency graphs and dependency records, while frontend/IR authorities also use semantic fact dependency graphs and call/declaration graphs. The document says package resolution/build graph semantics are out of scope, but it does not define a compact typed taxonomy of graph kinds.

**Required clarification:** use distinct typed concepts for at least:
- package/project dependency graph;
- source module/import graph;
- declaration/call graph;
- semantic fact/pass dependency graph;
- artifact/build task graph.

Each graph has its own nodes, edges, revision, cycle rules and owning authority. A graph revision must not be used as a substitute for another graph's completeness evidence.

### XSP-03 — Build cache and semantic analysis reuse boundaries need explicit ownership

Sections 11–12 of 0086 describe incremental compilation, dependency records, cache validity and invalidation. The Recovery Plan separately assigns general build task graphs, fingerprints, cache and reproducibility policy to CYR-DOC-0064/0065, and the registry has CYR-DOC-0059 for Incremental Compilation & Build Cache.

0086 correctly states that it does not replace CYR-DOC-0085/0092 fact invalidation, but the boundary with general build/cache authorities is not fully specified.

**Required clarification:** separate:
- build-system scheduling and task-result reuse;
- compiler session/snapshot compatibility;
- frontend semantic fact reuse (0085 and semantic owners);
- IR analysis reuse (0092 and IR owners);
- artifact cache identity/integrity and publication.

A cache service may coordinate these domains, but it must not become the authority that invents their dependencies or validity rules.

### XSP-04 — Target/toolchain identity is included in snapshots but ownership is distributed

Section 6 allows target triple, target features, ABI profile and toolchain identity in snapshots. Sections 4 and 18 also mention target/toolchain descriptors, while CYR-DOC-0066/0067 own toolchain and SDK/platform integration and CYR-DOC-0013 plus IR ABI contracts own ABI details.

**Required clarification:** 0086 should bind opaque, versioned target/toolchain identities and validate compatibility; it should not define target discovery, SDK selection, ABI classification or toolchain installation policy.

### XSP-05 — Artifact lifecycle coordination is distinct from build output policy

Sections 9 and 16 describe staging, publication, provenance and atomic/recoverable commit boundaries. Section 18 delegates output destination and deployment to CYR-DOC-0007 / CYR-DOC-0018 and linker contracts.

The separation is conceptually sound, but exact ownership between session result publication, build task completion, linker output naming and final user-visible artifact layout remains open.

**Required clarification:** session owns the eligibility and provenance of its result; build system owns requested destinations and task graph; linker/artifact authorities own binary structure and linking; publication coordination prevents partial or stale outputs. Keep the user's desired `build/` final-output and `.cyrastra/` private-state layout as a requirement, not a resolved spec clause.

### XSP-06 — Snapshot contents need typed ownership and a stable inclusion rule

Section 6 lists source content, generated sources, manifests, compiler/language versions, features, target/toolchain, environment and imported interfaces as possible snapshot inputs. This is a useful complete-input principle, but “may include” does not yet define mandatory versus conditional inputs, provenance, content identity, or how excluded inputs are proven irrelevant.

**Required clarification:** each snapshot component must be contributed by its owning authority with an identity/version/provenance contract. Unknown potentially relevant inputs make the result non-reusable. Do not define one universal hash over unspecified environment state.

### XSP-07 — Compilation-unit granularity remains intentionally unresolved

Sections 3 and 7.2 leave file/module/package partition/other unit granularity to language and build contracts. This is appropriate, but project build targets, source modules and compiler units still lack an explicit mapping contract.

**Required clarification:** define the mapping only after package/build and source module authorities are verified. Do not equate file, module, package, target and compilation session.

### XSP-08 — Project/workspace isolation and shared dependency reuse need separate trust boundaries

Sections 7–8 allow workspaces containing multiple projects and read-only dependency artifacts to be shared when identity/version/target/provenance are validated. The exact mapping between package dependency identity, source interface identity, cache namespace and security trust is still open.

**Required clarification:** distinguish declared package dependency, resolved package artifact, imported module/interface, and reusable compiler artifact. Shared read-only bytes do not imply shared mutable semantic state or a shared namespace.

### XSP-09 — SESSION decisions are broad but not ordered by authority dependency

SESSION-001…028 are all Open. Some are foundational (snapshot and context identity, project/unit identity, dependency graph revision), while others depend on them (cache reuse, cross-process reuse, cancellation, publication, diagnostics, conformance).

**Required clarification:** group and order decisions by dependency; do not close downstream cache/parallel/publication decisions before identity, ownership, snapshot and failure-state contracts.

## 4. Provisional responsibility matrix

This is a proposed reconciliation map, not an accepted authority change.

| Concern | Primary authority candidate | 0086 responsibility |
|---|---|---|
| Project manifest, package identity, package resolution, build graph | CYR-DOC-0007, pending source verification; CYR-DOC-0064/0065 for orchestration/reproducibility | Consume validated project/build inputs |
| Source module/import and visibility semantics | Source-language authority, not yet fully verified | Record unit/project/snapshot associations; no semantic rule invention |
| Compiler context/session/snapshot identity and isolation | CYR-DOC-0086 v0.2 draft | Own proposed identity/lifecycle coordination |
| Frontend semantic facts and invalidation | CYR-DOC-0085 plus semantic domain owners | Carry snapshot identity and compatibility |
| IR analyses and invalidation | CYR-DOC-0092 plus IR domain owners | Carry session/snapshot context |
| General build task graph and reproducibility | CYR-DOC-0064/0065 per Recovery Plan | Consume graph revision and declared inputs |
| Toolchain/SDK discovery and versioning | CYR-DOC-0066/0067 | Bind opaque versioned toolchain identity |
| ABI and binary/linking | CYR-DOC-0013, CYR-DOC-0075, CYR-DOC-0095–0099 as applicable | Bind compatibility; no ABI or binary policy invention |
| Diagnostics identity/rendering | CYR-DOC-0008 | Attribute diagnostics to session/snapshot/unit/producer |
| Artifact destination and deployment | CYR-DOC-0007 / CYR-DOC-0018 and linker/artifact owners | Stage and publish session results under validated ownership |

## 5. Required follow-up sequence

1. Locate and authenticate the complete CYR-DOC-0007 v0.1 source, or explicitly authorize a new v0.2 edition if the owner determines the original is unavailable.
2. Review CYR-DOC-0059, 0064, 0065, 0066 and 0067 together for cache/build/task/toolchain boundaries.
3. Identify the authoritative compile-time module/import/visibility specification; do not assume runtime module loading (CYR-DOC-0101) automatically defines compile-time imports.
4. Clarify XSP-01…XSP-09 in CYR-DOC-0086 v0.2 with targeted amendments, preserving its Draft / Proposed status until owner approval.
5. Order SESSION decisions: foundational identities and snapshot; project/unit mapping and graph taxonomy; diagnostics and result lifecycle; then cache, parallelism, cancellation and publication.
6. Reconcile artifact destination policy with CYR-DOC-0018 and linker/artifact authorities.
7. Only after owner review, create conformance cases for multi-project isolation, graph separation, snapshot invalidation, stale diagnostics and atomic artifact publication.

## 6. Corrections to previous audit wording

The prior Project Context / Module / Build Boundary Audit treated CYR-DOC-0007 as the designated package/build owner, which is supported by registry title and 0086's authority map. It did not establish that the full CYR-DOC-0007 source was available or verified. This audit makes that limitation explicit: the registry currently says Unverified, and no standalone file is present in the inspected repository tree. The prior responsibility map is therefore provisional, not a clause-verified authority assignment.

## 7. Status

- CYR-DOC-0007 full original: not present as a standalone file in inspected repository tree; Source Verification remains Unverified.
- CYR-DOC-0086 v0.2: available Draft / Proposed; v0.1 Lost — Owner Declared; SESSION-001…028 Open.
- Direct contradiction between the available 0086 text and another verified 0007 clause: **not assessable**, because 0007 clauses were unavailable.
- Internal 0086 wording/ownership seams: XSP-01…XSP-09.
- Project/build, module/import, compiler session, cache, toolchain and artifact responsibilities: partially mapped, not owner-approved.
- No production code, project API, manifest, cache schema or source-language rule authorized.
- AUTH-01 and Gate A/B remain Open.
- Compiler milestone progress remains 1/10 (10%).

## 8. Changelog

- **2026-12-23:** Completed available-text audit of CYR-DOC-0086 v0.2 and source-availability check for CYR-DOC-0007. Corrected the evidentiary status of the earlier provisional owner map. No owner decision or implementation status changed.
