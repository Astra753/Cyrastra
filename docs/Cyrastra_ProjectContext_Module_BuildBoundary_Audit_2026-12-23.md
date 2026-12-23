# Cyrastra — Project Context, Module & Build Boundary Audit — 2026-12-23

**Status:** Non-normative architecture audit. This document does not approve a project manifest, module/import semantics, package resolution, build CLI, cache format, or compiler API.
**Branch:** `develop`
**Audited baseline:** `ecc6116b509cd8b658b5195783cd443079dd046c`

## 1. Scope and sources

Reviewed the current Stage 0 repository tree and build architecture, the session/invocation boundary audit, and the proposed CYR-DOC-0086 v0.2 compiler-context/session specification. Cross-checked the separation from package/build responsibilities referenced by CYR-DOC-0007 and source-language module/import responsibilities.

Important authority limitation: CYR-DOC-0086 v0.2 is Draft / Proposed and explicitly a new edition because its v0.1 original was owner-declared lost. It is an architectural proposal, not an accepted implementation contract. CYR-DOC-0007 and source-language module/import authorities must own their respective details; this audit does not replace them.

## 2. Current repository reality

- Stage 0 `CompilationSession` owns in-memory sources, diagnostics and frontend invocation objects.
- `FrontendInvocation` owns invocation-local generic AST/name storage and borrows the session's live SourceManager.
- There is no project loader, manifest parser, canonical project root, module graph, import resolver, dependency resolver, build graph, project configuration or user-facing `cyrastra build` command.
- There is no accepted snapshot identity/revision protocol, dependency fingerprint schema, incremental cache or atomic artifact publication.
- `.cyrastra/dev-build/` is the CMake development build tree, not the future project cache.
- The intended user artifact arrangement remains: final executable under `build/`; compiler-private intermediates and reusable state under `.cyrastra/`; avoid temporary files scattered through source directories. The end-to-end user build path is not implemented.

## 3. Architectural boundary model

The following is a responsibility map for future design work, not an approved concrete API:

| Layer | Responsibility | Must not absorb |
|---|---|---|
| Project/build description (CYR-DOC-0007 owner) | Project root, manifest/configuration, declared targets, package/dependency selection, build graph and requested outputs | Source-language name resolution or AST semantics |
| Source loading service | Resolve declared source inputs, read bytes, preserve provenance, handle filesystem errors and canonical physical-file identity | Module visibility or symbol binding rules |
| Source snapshot | Freeze the exact source/configuration input set for one compilation attempt and provide compatibility identity | Mutable project discovery or implicit filesystem reads during passes |
| Module/declaration model (language authority) | Define module identity, imports, visibility, declaration inventory and cross-unit resolution | Package version selection or filesystem cache policy |
| Compiler context | Immutable/versioned compiler services, target descriptions, pass registries and safe shared resources | Mutable per-build semantic facts |
| Compilation session | Bind one snapshot, project/unit graph, target/configuration and output request; own mutable work and publication lifecycle | Long-lived project discovery, global cache policy or source-language rules |
| Frontend invocation/pass execution | Run a bounded frontend attempt against explicitly bound inputs and evidence | Untracked live reads from the project or session source pool |
| Artifact/cache service | Stage final outputs and validate reusable entries against complete dependencies | Authority to infer semantic equivalence from path or timestamps alone |

A single executable may host these layers without requiring a separate process or service for each. The separation is logical ownership, not a requirement for many runtime components or output files.

## 4. Findings

### PCB-01 — Project configuration and compilation session are currently conflated only by absence, not by an existing API defect

The Stage 0 session is small and does not yet own project discovery or build configuration. This is a useful boundary to preserve. Adding project-root search, manifest parsing, package resolution and build scheduling directly to `CompilationSession` would turn a session storage aggregate into a project manager.

**Disposition:** Keep project/build orchestration above the current session. Extend the session only after a project/build contract can provide already-resolved, immutable input bindings.

### PCB-02 — Source loading, source identity and module identity are different domains

A canonical physical file path can identify a loaded file under a filesystem policy, but it does not determine the language module name, visibility, import alias, or compilation-unit identity. Conversely, two module declarations or source overlays may refer to different semantic units while sharing a physical path under some future tooling mode.

**Disposition:** Define filesystem canonicalization and duplicate-file policy in the source-loading/project layer; define module identity and import semantics in language authorities. Do not reuse `SourceId`, path strings, `NameId` or project display names as substitutes for `ModuleId` or `CompilationUnitId`.

### PCB-03 — SourceManager must not become the project graph

SourceManager currently stores immutable in-memory byte strings under manager-qualified IDs. It does not own disk paths, file loading, project membership, import edges or dependency versions. Its append-only behavior and late-source visibility are not a snapshot protocol.

**Disposition:** Retain SourceManager as source storage. A future loader/snapshot layer should provide the exact source set and provenance to a compilation attempt, with no pass silently discovering more files during execution.

### PCB-04 — Compilation-unit granularity is unresolved and blocks premature per-file compilation design

CYR-DOC-0086 explicitly leaves the unit granularity (file, module, package partition or other) Open. Current Stage 0 invocation is not evidence that one file equals one compilation unit. This choice affects declaration collection, forward references, module cycles, diagnostics, dependency records and incremental invalidation.

**Disposition:** Resolve module/import authority and build/package contracts before defining per-file invocation APIs or compiling files independently.

### PCB-05 — Project dependency graph and source module graph must remain distinct

A package/project dependency edge describes build/package consumption; a source import edge describes language-level visibility or use. They may correlate but are not interchangeable. A package can expose multiple modules, and a module may use another module within the same project without a package dependency edge.

**Disposition:** Maintain separate graph concepts and explicit mapping/interface contracts. Do not use the project dependency DAG as the language call graph or module visibility graph.

### PCB-06 — Snapshot must bind both source and non-source inputs

A source-content hash alone is insufficient for reusable compilation results. Relevant inputs can include project configuration, compiler/language version, feature flags, target/ABI/toolchain, generated sources, imported interfaces and dependency graph revision. Conversely, indiscriminately hashing the whole environment creates non-reproducible cache keys.

**Disposition:** Follow the complete-input principle in CYR-DOC-0086, but defer the exact fingerprint schema and hash algorithm to the owning build/context authorities. Untracked inputs must make a result non-reusable rather than silently accepted.

### PCB-07 — Project discovery and build orchestration must be separate from semantic compilation

A CLI can locate a project, parse configuration, resolve declared dependencies and construct a build graph before asking the compiler to process a snapshot. The compiler session should receive resolved inputs, not recursively search directories or decide package versions while frontend passes are running.

**Disposition:** Place discovery/resolution in the driver/build layer; pass a validated immutable build plan into compilation. Exact command names and manifest schema remain Open.

### PCB-08 — Incremental cache must follow clean-build correctness and dependency ownership

Current APIs do not expose source revisions, immutable snapshots, module interfaces, pass dependency fingerprints or stale-fact invalidation. A cache added now would either be unsound or encode guessed dependencies. The existing `.cyrastra/dev-build/` CMake tree must not be repurposed as this cache.

**Disposition:** First establish deterministic clean builds and explicit dependency records. Add cache only after each reusable result has a complete producer/version/input/target/dependency identity and conservative invalidation rules.

### PCB-09 — Artifact namespace should be user-facing and minimal, while compiler-private state remains private

The user's desired UX is a small number of final artifacts, similar to ordinary native toolchains, with compiler intermediates hidden in a private directory. This is compatible with a logical project/build graph; it does not require each logical layer to produce a separate user-visible file.

**Disposition:** Preserve `build/` for final outputs and `.cyrastra/` for private build state. Keep `.cyrastra/dev-build/` identified as CMake-only until the user build contract replaces or explicitly coexists with it. Define multi-target/debug/static/shared output details later.

### PCB-10 — Draft specification already contains the right broad concerns but is not yet a closed contract

CYR-DOC-0086 v0.2 covers context/session identity, snapshots, project/unit boundaries, dependency graphs, isolation, cache validity, parallelism, cancellation, diagnostics and artifact publication. It deliberately leaves package resolution, module/import semantics, exact unit granularity, manifest/CLI, cache schema, identity encoding and artifact layout to other authorities.

**Disposition:** Do not create a duplicate universal project architecture document or copy the broad proposal into Stage 0 code. Close cross-document ownership and unresolved interfaces through CYR-DOC-0007, CYR-DOC-0086, source-language module authorities and the existing frontend/evidence specifications.

## 5. Dependency-aware design order

1. Recover/close the relevant source-language authority, including module/import/declaration semantics.
2. Close project/package/build ownership in CYR-DOC-0007: manifest, project root, package identity, dependency selection and build graph.
3. Close source-loading identity: canonical path, duplicate physical file, encoding, generated inputs and provenance.
4. Close CYR-DOC-0086 snapshot and context/session identity, source-set membership, target/configuration binding and lifecycle.
5. Define compilation-unit granularity and explicit mapping between project targets, source modules and compiler units.
6. Close declaration/SymbolId ownership and cross-unit resolution (GA-07/GA-14 etc.) before implementing imports.
7. Close diagnostic attribution and stale-result handling (GA-16 / CYR-DOC-0008).
8. Implement a clean, non-incremental source-to-object build first.
9. Define final artifact staging/publication and the minimal user-facing CLI.
10. Add incremental reuse only after dependency completeness and invalidation can be demonstrated by tests.

## 6. Implementation guardrails

Until the above contracts are closed:
- do not add ProjectContext, ModuleGraph, FileLoader, BuildGraph, SnapshotId or cache APIs as speculative placeholders;
- do not treat a path as a module or unit identity;
- do not treat SourceManager's append-only set as a compilation snapshot;
- do not make FrontendInvocation recursively load or discover files;
- do not infer module visibility from package dependency edges;
- do not introduce incremental cache keys based only on timestamps or paths;
- do not scatter generated files through source directories;
- do not change `main`.

Safe preparatory work remains limited to audits, documentation reconciliation, and Stage 0 infrastructure fixes with independently testable behavior that do not imply source-language semantics.

## 7. Status

- Current Stage 0 project/build orchestration: not implemented.
- Project manifest/package resolution: not implemented in the inspected compiler tree.
- Source loader/canonical path policy: not implemented.
- Module/import graph: not implemented.
- Immutable source/configuration snapshot: not implemented.
- Compilation-unit granularity: Open.
- Incremental cache: not implemented and not yet contract-ready.
- Final artifact policy: user requirement recorded; end-to-end behavior not proven.
- CYR-DOC-0086 v0.2: Draft / Proposed, not normative.
- AUTH-01 and Gate A/B remain Open.
- Compiler milestone progress remains 1/10 (10%).

## 8. Changelog

- **2026-12-23:** Added PCB-01…PCB-10 after cross-checking Stage 0 implementation, CYR-DOC-0086 v0.2 and build/pipeline boundaries. No production code, owner decision, source-language rule or gate status changed.
\n\n## Evidence qualification update — 2026-12-23\n\nThe [CYR-DOC-0007 / CYR-DOC-0086 Project-Build & Compiler-Context Cross-Specification Audit](Cyrastra_CYR0007_CYR0086_ProjectBuild_Context_CrossSpec_Audit_2026-12-23.md) subsequently checked the current repository tree and found no standalone CYR-DOC-0007 v0.1 file; the registry marks its source Unverified. Accordingly, references above to CYR-DOC-0007 as the project/build owner are provisional role assignments based on its registry title and 0086's authority map, not clause-verified conclusions. The available 0086 v0.2 remains Draft / Proposed.\n