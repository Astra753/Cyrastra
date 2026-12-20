# Cyrastra — Integrated Dependency Map & Roadmap Audit

**Date:** 2026-12-20  
**Branch:** `docs/progress-checkpoint-2026-12-20`  
**Status:** Audit working document; not a normative specification and not an owner-approved architecture decision.

## 1. Purpose and evidence limits

This document consolidates the dependency relationships observed during the project-wide audit. It distinguishes documented proposals from accepted decisions and implementation evidence. The reviewed repository snapshot contains documentation and draft specifications; it does not establish a compiler implementation, runtime implementation, executable conformance suite, or passing CI evidence.

The dependency map is based on the available registry, Source Verification Matrix, master-archive summaries, Project-Wide Audit, Specification Recovery Plan, Roadmap, and the available editions of CYR-DOC-0074 and CYR-DOC-0083–0106. For records marked Unverified, Partial / Missing, or Lost — Owner Declared, this is not a substitute for reading the complete original source.

## 2. Dependency graph

```text
SOURCE AUTHORITY / REGISTRY / DECISION GOVERNANCE
                     |
                     v
LANGUAGE CORE
  Grammar + parser
       |
  AST / semantic analysis
       |
  Type semantics + inference + traits / generics / coherence
       |
  Ownership + lifetime + Place + initialization + Drop
       |
       +-------------------------+
       |                         |
       v                         v
MEMORY / UNSAFE / GC        CONTROL FLOW / ASYNC SEMANTICS
  Object identity              CFG / suspension
  Pointer provenance           cancellation / cleanup
  Pin / roots / relocation     Task / Thread boundaries
       |                         |
       +------------+------------+
                    |
                    v
FRONTEND PIPELINE
  Typed AST / semantic facts / diagnostics
                    |
                    v
LOWERING CONTRACT
  Preserve semantic facts, evaluation order, ownership, effects
                    |
                    v
CYRASTRA IR
  Values / instructions / memory / CFG / verifier
                    |
          +---------+----------+
          |                    |
          v                    v
  Alias + memory analysis   Type / layout environment
          |                    |
          +---------+----------+
                    |
                    v
          OPTIMIZER / PASS MANAGER
      legality + preservation + invalidation
                    |
                    v
             SMART PASSING
       semantic authority vs physical plan
                    |
                    v
           ABI / TARGET LOWERING
       calling convention / FFI boundary
                    |
                    v
             LLVM BACKEND
                    |
                    v
          OBJECT / LINKER / ARTIFACT
                    |
                    v
       STARTUP / RUNTIME / MODULE LOADER
                    |
          +---------+----------+
          |                    |
          v                    v
     STANDARD LIBRARY      APPLICATION APIs
          |                    |
          +---------+----------+
                    |
                    v
       TESTING / DEBUGGING / IDE / PROFILING
       SECURITY / OBSERVABILITY / ECOSYSTEM

CROSS-CUTTING:
- Build graph, target identity, artifact identity and cache validity
- Runtime ABI, memory ownership, GC roots and process lifecycle
- FFI, external threads, callbacks and plugin trust/isolation
- Diagnostics and source provenance across every representation
- Conformance tests and evidence at every boundary
```

This is a dependency overview, not a fully ordered implementation schedule. Some branches can proceed in parallel once their shared contracts are stable.

## 3. Critical dependency chains

### 3.1 Language semantics to executable

1. Grammar and parser authority must be reconciled with generics, traits, inference, control flow and ownership-aware syntax.
2. Type semantics and ownership rules must be sufficiently closed for a defined minimal language subset.
3. Place, memory-object identity, pointer provenance, unsafe obligations, GC roots, Pin and Drop/cancellation interactions must have explicit contracts for the selected subset.
4. Typed frontend facts must have a defined identity, validity scope and invalidation protocol.
5. Lowering must preserve evaluation order, type meaning, ownership, effects, control flow and source provenance.
6. IR must have a closed minimum instruction/effect model and executable verifier invariants.
7. CFG cleanup/unwind/suspension semantics and analysis invalidation must be defined before transformations can be trusted.
8. Type layout, Smart Passing, calling convention and target ABI must agree.
9. LLVM lowering must preserve Cyrastra semantics and have target conformance evidence.
10. Object emission, linker, artifact metadata and process startup must form one tested path.

### 3.2 Runtime and concurrency

Runtime foundation depends on the ownership and memory contracts, not merely on the existence of an async specification. The critical shared contracts are:
- Runtime ABI ↔ IR/function ABI;
- GC roots ↔ Thread/Task/TLS/FFI;
- Send/Sync ↔ ownership and shared-memory semantics;
- atomics and memory ordering ↔ alias/memory model;
- cancellation ↔ Drop, Pin, cleanup and outstanding I/O;
- shutdown ↔ callbacks, services, tasks and memory lifetime;
- Runtime Instance isolation ↔ allocator/GC domains and module unloading.

Event Loop is distinct from Scheduler, Executor and ThreadPool. Its backend and cancellation policy remain open in the available draft.

### 3.3 Toolchain and artifacts

Build, linker, loader and package management share a required identity chain:

`Target Configuration → Toolchain Identity → Build Inputs/Fingerprint → Build ID → Artifact ID → ABI/Dependency Metadata → Module Identity/Generation`

The cache must invalidate when any semantically relevant input changes. Module unload must account for live references, callbacks, tasks, runtime roots and cleanup obligations. Reproducible-build requirements and exact Stage 0 toolchain remain unresolved.

### 3.4 Developer tooling and quality

Diagnostics and source provenance must survive parsing, semantic analysis, lowering, optimization, monomorphization and backend emission. Debugger correctness depends on matching debug metadata to the exact artifact Build ID. IDE/LSP should reuse compiler session and semantic contracts rather than invent a parallel type/diagnostic model. Testing must validate both local stages and end-to-end semantic preservation.

## 4. Readiness gates

| Gate | Required evidence | Blocks |
|---|---|---|
| G0 — Source authority | Source disposition, provenance, authority/supersession map | Normative acceptance |
| G1 — Language subset | Grammar, types, inference, ownership, control flow decisions for a bounded subset | Frontend implementation |
| G2 — Memory safety subset | Place, provenance, unsafe, Drop, root/Pin obligations needed by subset | Safe lowering and runtime |
| G3 — Frontend/IR | Typed facts, lowering contract, IR schema and verifier | Optimizer/backend |
| G4 — Transformations | CFG, alias, effect and analysis validity/invalidation rules | Optimization |
| G5 — ABI/target | Layout, Smart Passing, calling convention and target profile | LLVM/object output |
| G6 — Runtime executable | Runtime ABI, startup/shutdown, allocator, diagnostics, minimal process model | Reliable executable |
| G7 — Toolchain | Artifact identity, linker, build graph, cache invalidation | Repeatable builds |
| G8 — Conformance | Positive/negative/regression tests, target and ABI tests, reproducible CI evidence | Acceptance and release |
| G9 — Bootstrap | Stage 0 decision, reproducibility, trust/comparison and promotion gates | Self-hosting |

A gate can be narrowed to the explicitly supported vertical-slice subset. It must not be treated as closing the full language or subsystem.

## 5. Consolidated audit workstreams

| Workstream | Main concerns | Priority |
|---|---|---|
| SRC — Source authority and recovery | 101 original records, missing originals, provenance, stale snapshots | P0 |
| LANG — Language authority | Grammar, inference, traits/coherence, numeric semantics | P0 |
| MEM — Ownership and memory | Place, provenance, unsafe, GC roots, Pin, Drop, allocator domains | P0 |
| CON — Runtime/concurrency | Send/Sync, atomics, Task/Thread, cancellation, lifecycle, FFI threads | P0 |
| COMP — Compiler/IR/backend | Frontend facts, lowering, IR verifier, CFG, optimizer, ABI, LLVM | P0 |
| TOOL — Toolchain/artifacts | Target/toolchain identity, cache, linker, loader, module lifecycle | P0/P1 |
| QUAL — Quality and security | Conformance, diagnostics, sanitizer strategy, debug metadata, trust boundaries | P0/P1 |
| STD — Standard Library/platform | Resource ownership, Result/Error, async APIs, platform capabilities | P1 |
| ECO — Ecosystem | IDE, GUI, plugins, package registry, bridge, profiling | P1/P2 |
| BOOT — Self-hosting | Stage 0/1/2, bootstrap trust, reproducibility | P1 after G0–G8 |

Priorities above are audit scheduling priorities, not accepted architecture decisions.

## 6. Roadmap defects to correct

1. The existing P0 list compresses frontend, IR, optimizer, ABI and backend into two broad tasks. Split these into explicit gates and preserve their dependency order.
2. Runtime is too late and too narrow in the existing P1 list. Runtime ABI, memory ownership, process lifecycle, roots and startup/shutdown contracts are upstream requirements for a reliable executable.
3. Linker/artifact metadata and build cache cannot be planned independently of target/toolchain identity, ABI, module identity and invalidation.
4. Testing is currently positioned after the compiler vertical slice. Conformance design must precede implementation; executable tests are required at each gate.
5. Security cannot be treated as a late ecosystem feature: unsafe, FFI, native plugins, artifacts and dependency resolution require trust boundaries from the beginning.
6. Self-hosting and Async I/O drafts exist, but their existence does not make either implementation-ready.
7. The Roadmap's status table and task map need an explicit distinction between source verified, design proposed/accepted, implemented, tested and independently verified.

## 7. Recommended sequencing for the next Roadmap revision

1. **Governance and source authority:** complete source disposition and authority/supersession mapping; keep inaccessible originals explicitly classified.
2. **Language and memory semantics:** close the bounded language subset, ownership, Place, pointer provenance, unsafe and cleanup rules required by that subset.
3. **Frontend and IR:** define typed facts, lowering, IR, CFG and verifier contracts.
4. **Analysis and optimization:** close alias/effect evidence, pass legality, preservation and invalidation.
5. **Target and ABI:** align layout, Smart Passing, calling convention, FFI and LLVM lowering for one initial target.
6. **Minimal runtime and executable path:** runtime ABI, process startup/shutdown, memory/diagnostics and minimal allocator.
7. **Build and linker:** artifact identity, one-platform linking, CLI/manifest and correct incremental cache.
8. **Conformance and quality:** stage-specific tests, end-to-end regression, ABI and memory/concurrency validation, CI evidence.
9. **Expansion:** broader Runtime/async I/O, standard library, platform support, FFI bridges, IDE/debugger, plugins and GUI.
10. **Self-hosting:** only after the compiler, runtime, ABI and reproducible toolchain gates are met.

The exact ordering of source verification and bounded implementation work may be parallelized, but no unverified archive summary may silently become a normative rule. Implementation of a narrow subset may proceed only after its own source/decision authority and semantic contracts are explicit.

## 8. Explicitly unresolved items

- Full source verification of the original 101 records and unavailable historical snapshots.
- Canonical authority and supersession for overlapping legacy/new documents.
- Grammar, type, trait/coherence and ownership decisions still marked Open.
- Memory object identity, pointer derivation/provenance, integer-pointer conversion and unsafe obligations.
- GC root maps, relocation, reclamation/finalization and Runtime Instance memory isolation.
- CFG exceptional/cleanup/suspension edges and Drop dataflow.
- Complete IR opcode/effect model and verifier.
- Alias evidence schema and optimizer analysis invalidation.
- Target layout and ABI classification, Smart Passing plan schema and target profiles.
- Runtime ABI, scheduler/cancellation/shutdown and external-thread FFI contracts.
- Linker relocation, artifact metadata, module identity and loader unload rules.
- Stage 0 toolchain, reproducibility and bootstrap trust policy.
- Executable conformance corpus, CI and implementation evidence.

## 9. Completion status

This map consolidates findings from the current audit. It does not close the project-wide audit, approve proposed designs, or claim implementation. The next required action is to reconcile this map with the Roadmap and the current registry/matrix, then update the Roadmap with explicit gates and status evidence.
