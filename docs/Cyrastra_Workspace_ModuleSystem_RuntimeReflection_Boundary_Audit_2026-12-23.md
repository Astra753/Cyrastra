# Cyrastra — Workspace, Module System & Runtime Reflection Boundary Audit — 2026-12-23

**Status:** Non-normative source-availability and architecture-boundary audit. No workspace, package, module, import, reflection or loader rule is approved here.
**Branch:** `develop`
**Audited baseline:** `53dd70c231b7bd016e16c782d3a055ff09ad8b0c`

## 1. Scope and source availability

Reviewed the canonical document registry, specification recovery plan, current project/build/context audits, the available CYR-DOC-0086 v0.2 proposal, and the repository tree on `develop`.

Critical limitation:
- CYR-DOC-0063 — Workspace & Monorepo Management Specification v0.1 — is registry-listed as Source Verification **Unverified**, Design status **Not established**. No standalone specification file was found in the inspected repository tree.
- CYR-DOC-0101 — Module System & Runtime Reflection Specification v0.1 — is likewise **Unverified**, with Design status **Not established**. No standalone specification file was found.
- Related CYR-DOC-0060/0061/0062 and CYR-DOC-0097–0100 are also registry-listed as Unverified. Their titles identify adjacent concerns, but their clauses are unavailable.
- CYR-DOC-0086 v0.2 is available as Draft / Proposed, but its v0.1 original is Lost — Owner Declared. It explicitly delegates source-language module/import semantics and workspace/package policy to other authorities.

Therefore this is not a clause-level compatibility review of 0063 or 0101. It cannot establish their original intent, accepted syntax, module visibility, package boundaries, reflection behavior or runtime loader contract. Registry titles and surviving summaries are evidence of intended document scope only.

## 2. Relevant authority inventory

| Document | Registry title / role | Evidence status in this audit |
|---|---|---|
| CYR-DOC-0007 | Package Manager & Build System | Unverified; standalone original not found |
| CYR-DOC-0057 | Architecture Master Specification | Unverified |
| CYR-DOC-0060 | Linker & Binary Artifact Model | Unverified |
| CYR-DOC-0061 | Dynamic Library Loading & Module Runtime | Unverified |
| CYR-DOC-0062 | Hot Reload & Live Code Update | Unverified |
| CYR-DOC-0063 | Workspace & Monorepo Management | Unverified; standalone original not found |
| CYR-DOC-0086 v0.2 | Compiler Context, Compilation Session & Multi-Project Compilation | Draft / Proposed; 28 SESSION decisions Open |
| CYR-DOC-0097 | Linker, Symbol Resolution & Binary Linking | Unverified |
| CYR-DOC-0098 | Executable Format, Runtime Bootstrap & Program Startup | Unverified |
| CYR-DOC-0099 | Binary Format & Artifact Metadata | Unverified |
| CYR-DOC-0100 | Runtime Loader & Dynamic Module Loading | Unverified |
| CYR-DOC-0101 | Module System & Runtime Reflection | Unverified; standalone original not found |

The inventory does not imply these documents are redundant. Their intended scopes overlap at interfaces and require explicit owner boundaries.

## 3. Required identity taxonomy

The following identities must remain distinct unless a future owner-approved contract explicitly defines a mapping:

| Identity | Meaning | Likely owner |
|---|---|---|
| WorkspaceId | A developer/build workspace containing one or more projects | CYR-DOC-0063 candidate |
| ProjectId | A project/build configuration and declared target/dependency scope | CYR-DOC-0007 / 0063 candidates |
| PackageId + version | A resolved distributable dependency identity | Package manager authority |
| ModuleId | A source-language semantic module identity | Source-language module authority, possibly CYR-DOC-0101 after scope clarification |
| CompilationUnitId | One compiler-defined unit of frontend/semantic processing | Language + compiler context authorities |
| SourceId / physical file identity | A registered byte source or physical source provenance | Source loading / SourceManager boundary |
| TargetId | A compilation target and target configuration identity | Target/platform authority |
| ArtifactId | A produced object, library, executable or interface artifact | Build/link/artifact authorities |
| RuntimeModuleHandle | A loaded runtime module instance/handle | CYR-DOC-0061/0100 candidates |

No string path, package name, source file name, `NameId`, `SourceId` or artifact filename should silently stand in for one of these identities.

## 4. Findings

### WMR-01 — Workspace, project and package boundaries are not established by available source

The registry gives CYR-DOC-0063 the workspace/monorepo role and CYR-DOC-0007 the package/build role, but both originals are unverified. CYR-DOC-0086 v0.2 discusses multi-project workspaces while explicitly delegating workspace/package semantics.

**Required closure:** define workspace membership, project discovery, project roots, package identity/version, dependency resolution, target membership and cross-project references in their actual owning specifications. A workspace is not automatically a package, project, module or compilation unit.

### WMR-02 — Source module semantics and runtime module loading are different layers

The registry titles distinguish:
- CYR-DOC-0101: Module System & Runtime Reflection;
- CYR-DOC-0061: Dynamic Library Loading & Module Runtime;
- CYR-DOC-0100: Runtime Loader & Dynamic Module Loading;
- CYR-DOC-0060 / 0097–0099: linking and binary artifacts.

Because the original clauses are unavailable, it is not established whether 0101 defines compile-time source modules, runtime reflection, both, or how these are split. The title alone must not be used to make source import rules normative.

**Required closure:** explicitly divide source module identity/import/export/visibility from runtime module image identity/loading/initialization/unloading, and define the interface mapping between compiled module artifacts and runtime-loaded modules. Reflection metadata must not become the authority for source name resolution unless explicitly designed and approved.

### WMR-03 — Compile-time import graph and runtime load graph must not be conflated

A source import may be resolved statically and linked into a binary without any runtime dynamic load. A runtime loader may load a shared library whose internal source modules are not individually visible to the source compiler. Reflection may inspect exported runtime metadata without creating source-level import visibility.

**Required closure:** define separate graph types:
1. Workspace membership graph.
2. Project/package dependency graph.
3. Source module/import graph.
4. Declaration/name-resolution graph.
5. Compiler semantic-fact dependency graph.
6. Build task graph.
7. Linker symbol/reference graph.
8. Runtime module dependency/load graph.

Each graph has distinct nodes, edge semantics, cycle rules, ownership, revision and validity evidence. No graph's acyclicity or completeness proves another graph's properties.

### WMR-04 — Module identity and compilation-unit granularity remain open

The project/context audit already found that CYR-DOC-0086 leaves unit granularity unresolved (file, module, package partition or other). A source module can span multiple files, and a file may contain declarations associated with different namespaces only if future language rules permit it. The compiler cannot assume either relationship.

**Required closure:** decide source module declaration model and file association first; then define compilation units and mapping to project targets/snapshots. Forward references, partial modules, module cycles and cross-unit declaration collection must be decided by language authorities.

### WMR-05 — Visibility, linkage and runtime exports are separate contracts

Source visibility (private/public/restricted/importable), compiler linkage (internal/external/weak or equivalent), object-file symbol visibility, dynamic-library exports and reflection discoverability are not synonyms.

**Required closure:** define a staged mapping from source declaration visibility to compiler linkage, object/linker symbol policy, runtime export metadata and reflection descriptors. Each stage must preserve the source contract without allowing a later layer to widen source visibility.

### WMR-06 — Package dependency resolution does not define source imports

A package may contain multiple source modules; multiple packages may expose modules; a workspace project may import another project module without a separately published package. Version selection, package features and artifact provenance are package/build policy, while import paths and name resolution are language semantics.

**Required closure:** define a validated mapping from resolved package artifacts to the source module/interface inventory they provide. Package manager must not perform source name resolution; frontend must not choose package versions or search arbitrary directories.

### WMR-07 — Runtime reflection needs a closed metadata and safety boundary

The title of CYR-DOC-0101 mentions runtime reflection, but no available clauses establish which declarations/types/functions are reflectable, whether metadata is retained or stripped, how generic/monomorphized types are represented, whether private members are exposed, or how reflection interacts with dynamic loading and ABI stability.

**Required closure:** treat reflection as a separate runtime metadata contract: metadata schema/version, stable identity, visibility filtering, generic/type representation, lifetime/ownership of reflected handles, error behavior, stripping/retention, ABI compatibility and security/privacy boundaries. Do not infer reflection support from debug info or symbol names.

### WMR-08 — Hot reload is not a substitute for module loading or source module semantics

CYR-DOC-0062's title indicates live code update, while 0061/0100 indicate runtime loading. Hot reload adds state migration, code-version replacement, active-frame/task safety, ABI compatibility and rollback concerns. It cannot be treated as ordinary library loading.

**Required closure:** keep load/unload, source module compilation, reflection and hot reload as distinct contracts, with explicit version/ABI and lifecycle interfaces. Do not design hot reload into the initial source module implementation by implication.

### WMR-09 — Cycles require domain-specific rules

Potential cycles occur in workspace project dependencies, package dependencies, source imports, declaration references, build task graphs, linker symbol references and runtime module loads. Some may be prohibited, some may be legal with interfaces/forward declarations, and some may be resolved lazily.

**Required closure:** each graph owner must define whether cycles are forbidden, permitted, or conditionally permitted; the detection stage; diagnostics; deterministic behavior; and whether a cycle blocks compilation, linking or runtime loading. A global “no cycles” rule is invalid without authority.

### WMR-10 — Isolation and shared artifacts need separate mutable-state and trust contracts

CYR-DOC-0086 v0.2 proposes workspace/project isolation and sharing immutable dependency artifacts when identity/version/target/provenance match. This does not establish that compiler semantic state, module namespaces, reflection registries or runtime loader state may be shared.

**Required closure:** distinguish immutable artifact sharing from mutable compiler/session state, source namespace identity, process-global runtime module registry and workspace-local configuration. Define trust/provenance before remote or cross-workspace artifact reuse.

### WMR-11 — Runtime startup, linking, loading and reflection have unresolved interface ownership

The registry's 0060/0061/0097/0098/0099/0100/0101 titles form a chain from linkable inputs to runtime modules and metadata. Their source texts are unverified, so no complete handoff contract can be asserted.

**Required closure:** define exact ownership for:
- object and library production;
- symbol resolution and linking;
- executable format and startup metadata;
- runtime bootstrap and loader initialization;
- dynamic module load/unload;
- reflection metadata registration and lookup;
- hot reload/version replacement.

Avoid duplicating symbol resolution or module identity across these documents.

### WMR-12 — Current compiler implementation has no module/workspace execution path

Stage 0 currently provides in-memory SourceManager, CompilationSession, FrontendInvocation, NameTable and generic AST graph storage. It does not implement filesystem/project discovery, module declarations/imports, package resolution, module graph construction, cross-unit symbol resolution, runtime reflection or dynamic module loading.

**Disposition:** this is expected under the current Gate A/B blockers. Do not add placeholder ModuleGraph/Workspace/ReflectionRegistry/Loader APIs before their owners and contracts are resolved.

## 5. Provisional ownership matrix

This is a review aid, not an accepted reassignment of authority.

| Concern | Owner candidate | Must not own |
|---|---|---|
| Workspace membership and monorepo layout | CYR-DOC-0063 | Source-language imports or runtime loading |
| Project/package/build targets and package resolution | CYR-DOC-0007 | Source name resolution |
| Compiler snapshot/session and multi-project isolation | CYR-DOC-0086 | Package version selection or module semantics |
| Source module/import/export/visibility | Source-language authority; CYR-DOC-0101 only if confirmed by owner | Runtime loader mechanics |
| Object/linker symbol resolution | CYR-DOC-0060 / 0097 | Source module visibility |
| Executable metadata and process startup | CYR-DOC-0098 / CYR-DOC-0044 | Compiler bootstrap |
| Runtime module load/unload | CYR-DOC-0061 / 0100 | Compile-time import resolution |
| Runtime reflection metadata and query semantics | CYR-DOC-0101, pending source verification and scope split | Package resolution or linker symbol authority |
| Hot reload/version replacement | CYR-DOC-0062 | Ordinary static import or basic load semantics |
| Build and compiler graph orchestration | CYR-DOC-0064 / 0085 / 0092 by graph domain | One another's graph validity |

## 6. Dependency-aware closure order

1. Recover/authenticate CYR-DOC-0063 and CYR-DOC-0101, or obtain explicit owner authorization for new versioned editions.
2. Recover/authenticate adjacent 0060/0061/0062 and 0097–0100 sufficiently to define the runtime/linker interface.
3. Establish the compile-time source module/import authority and distinguish it from runtime reflection.
4. Close workspace/project/package identity and membership (0063 + 0007).
5. Close source module identity, imports, visibility, exports, cycles and cross-unit declaration rules.
6. Define mapping: workspace → projects → targets/packages → source modules → compilation units → snapshots.
7. Define mapping: source declarations → compiler linkage → object symbols → linked artifacts → runtime exports/reflection metadata.
8. Define runtime loader and reflection lifecycle independently of compile-time frontend.
9. Define hot reload only after module identity, ABI compatibility, loader lifecycle and state/task safety are closed.
10. Add conformance tests for isolation, import resolution, cycles, visibility non-widening, runtime load/reflection and version compatibility only after owner approval.

## 7. Implementation guardrails

Until those authorities are recovered or replaced by owner-approved editions:
- do not infer compile-time import syntax or visibility from CYR-DOC-0101's title;
- do not treat package dependencies as module imports;
- do not equate workspace, project, package, module, file, target or compilation unit;
- do not merge source import and runtime load graphs;
- do not infer runtime reflection from debug symbols or linker exports;
- do not implement dynamic loading/hot reload as part of the initial static compiler path;
- do not create speculative workspace/module/loader/reflection APIs;
- do not change AUTH-01, Gate A/B or source-language rules by audit alone;
- do not change `main`.

## 8. Status

- CYR-DOC-0063 v0.1: Unverified; standalone original not found in inspected tree.
- CYR-DOC-0101 v0.1: Unverified; standalone original not found in inspected tree.
- Adjacent 0060/0061/0062/0097–0100: registry-listed Unverified; clauses not reviewed.
- CYR-DOC-0086 v0.2: Draft / Proposed; SESSION-001…028 Open.
- Compile-time module/import authority: not established by available verified source.
- Runtime reflection and loader contracts: not established by available verified source.
- Workspace/module implementation: not present in Stage 0.
- AUTH-01 and Gate A/B remain Open.
- Compiler milestone progress remains 1/10 (10%).

## 9. Changelog

- **2026-12-23:** Added WMR-01…WMR-12 after checking source availability, registry scope and current compiler boundaries. No production code, owner decision, source-language rule or gate status changed.
