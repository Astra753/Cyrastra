# Cyrastra — Runtime, Concurrency, Async & GC First-Executable Readiness Audit

**Date:** 2026-12-20  
**Status:** Cross-document audit and proposed staging model; not normative approval.

## 1. Scope and evidence limits

This audit consolidates the Integrated Dependency Map, GC Roots & Managed Lifecycle Audit, Managed Root Model Proposal, Safepoint/Root Map Proposal, GC–Ownership–Pin–Provenance Integration Audit, FFI/Platform/SDK Audit, Testing/Security/Release Audit, and current Roadmap.

Runtime/concurrency source records remain partly Unverified or Partial/Missing; standalone complete original specifications for the full runtime area were not confirmed. Archive summaries support a broad architecture vocabulary and lifecycle direction, but not a complete normative runtime contract. The root and safepoint documents are proposals, not accepted specifications. No runtime, collector, scheduler or async subsystem implementation is evidenced by these documents.

## 2. First executable: minimum runtime contract

A first executable does not require the entire proposed runtime architecture. It requires a bounded, testable process contract:

1. One selected target and process ABI profile.
2. A defined entry/startup sequence from platform entry point to Cyrastra `main`.
3. A minimal Runtime Context (or an explicit decision that some runtime context is unnecessary for the selected subset).
4. A minimal allocation strategy for the values actually supported by the subset.
5. Deterministic cleanup for owned resources and values with Drop obligations.
6. A defined panic/error-to-process-exit policy, including failure during startup and cleanup.
7. A shutdown sequence that prevents new work, completes required cleanup and produces a defined exit status.
8. Diagnostics sufficient to identify compilation/runtime failure and preserve source/build identity.
9. One tested linkable artifact and reproducible target-scoped build metadata.

This contract can be implemented without Task scheduling, async I/O, a general tracing collector, FFI callbacks, plugin loading or multi-instance hosting if the first language subset deliberately excludes features that require them.

## 3. Feature dependency classification

| Capability | Required for first executable? | Conditions / staging |
|---|---|---|
| Process entry and `main` contract | Yes | One platform/target profile |
| Minimal Runtime Context | Yes, if runtime services are used | Keep the context minimal; define ownership and shutdown |
| Basic allocator | Yes for dynamic allocation; otherwise bounded alternative | Select only what the subset needs; allocator identity/domain must be explicit |
| Deterministic Drop / cleanup | Yes where source subset has owned resources or Drop | Must be tested on normal return and error/panic paths supported by subset |
| Diagnostics / panic / exit policy | Yes | Minimal structured diagnostics and defined process exit behavior |
| Task and Thread separation | Semantic distinction needed before exposing either | Does not require a scheduler implementation if concurrency is excluded |
| ThreadPool / Work Stealing / Executors | No | Later concurrency milestone |
| Async function / Task state machine | No, unless async is in the first subset | If included, Task frame, suspension, cancellation and Drop become first-slice blockers |
| Event Loop / Async I/O | No | Separate from Scheduler/Executor; choose backend only when async I/O is in scope |
| Tracing GC / Managed<T> | No, if Managed<T> and GC-managed allocation are excluded | If Managed<T> is exposed, roots, safepoints, object lifecycle and reclamation become blocking |
| Safepoints and root maps | Conditional | Required for collector operation while generated code runs; exact machine-state maps required |
| Runtime Instance isolation | No for a single process context | Required before multi-instance hosting or cross-instance managed references |
| External-thread FFI attachment | No | Required before foreign threads can call into runtime-managed code |
| Callback retention / quiescence | No | Required before callbacks retain Cyrastra state or race with shutdown/unload |
| Native/WASM plugin loader | No | Ecosystem milestone; untrusted native code requires a real isolation boundary |
| Finalizers / resurrection | No | Defer until explicit semantics and tests exist; never use GC reclamation as deterministic resource cleanup |

## 4. Runtime lifecycle contract

The available archive summary suggests the following lifecycle direction:

```text
Platform Entry
  -> Runtime Bootstrap
  -> Runtime Context / required services
  -> Thread Context (if threads are enabled)
  -> Application Context
  -> Cyrastra main
  -> Stop accepting new work
  -> Drain or cancel outstanding work (if present)
  -> Callback/resource cleanup (if present)
  -> Global cleanup
  -> Stop runtime services
  -> Release Runtime Context
  -> Process exit status
```

This is a dependency outline, not an approved exact sequence. The first executable must define the subset-specific sequence and failure behavior. In particular:
- startup failure must clean up only successfully initialized components, in a defined reverse/dependency order;
- panic/error during cleanup must not recursively trigger unbounded cleanup;
- forced OS termination cannot promise language-level cleanup;
- shutdown cannot release a Runtime Context while tasks, callbacks or external operations still legally use it;
- no new task/work submission is accepted after shutdown begins.

## 5. Concurrency boundary

Before implementing concurrency, the language/runtime contract must settle:
- Task != Thread;
- Send/Sync meaning and structural/unsafe implementation rules;
- atomic memory ordering and synchronization semantics;
- Task ownership and migration across workers;
- cancellation state transitions and cleanup obligations;
- scheduler/executor/thread-pool responsibility split;
- Runtime Instance ownership and isolation;
- shutdown interaction with outstanding tasks and blocking operations.

A minimal sequential executable may defer scheduler, work stealing, channels, synchronization primitives and task migration. It must not expose syntax or types whose semantics silently assume those services.

## 6. Async and Event Loop boundary

The archive separates async Task execution from Thread execution and describes Event Loop as distinct from Scheduler, Executor and ThreadPool. CYR-DOC-0106 is Draft / Proposed and its 32 AIO decisions remain open.

If async is excluded from the first subset, defer:
- async function lowering and Task frame layout;
- suspension/resumption and task migration;
- cancellation and async Drop;
- Event Loop backend selection;
- readiness/completion model and I/O operation lifetime;
- cancellation-safe I/O and shutdown draining.

If async is included, these are not optional later details. They become G1/G2/G3/G6 requirements before implementation: borrow across suspension, Pin/address stability, Task roots, cancellation cleanup, runtime ABI and event loop ownership must be defined and tested.

## 7. GC and Managed<T> boundary

Available material supports a broad tracing/reachability direction for Managed<T>, but does not define the complete collector or root protocol. It does not select mark-sweep, copying, mark-compact, generational, incremental, concurrent, moving or non-moving GC.

A first executable can defer GC only by excluding Managed<T> and any operation requiring GC-managed allocation. If Managed<T> is included, the minimum required contract expands to:
- Managed handle identity vs referent identity/address;
- root ownership and registration/release;
- stack/register/temporary roots at exact safepoints;
- TLS and suspended Task roots if those features exist;
- FFI/external roots if those boundaries exist;
- relocation and provenance invalidation if movement is permitted;
- Pin and address-stability semantics;
- deterministic Drop vs GC reclamation/finalization;
- runtime-domain ownership and shutdown behavior.

The root proposals provide candidate invariants, not accepted implementation choices. Root visibility is not borrow validity; reachability is not deterministic destruction; Pin is not ownership or synchronization.

## 8. FFI and external integration

The first executable can avoid external-thread attachment and callback retention by exposing no such FFI surface. If a minimal C ABI is required for startup or interoperability, scope it narrowly:
- define calling convention and value representation;
- define error/panic boundary;
- define ownership transfer and allocator/deallocator responsibility;
- prohibit undocumented retention of borrowed pointers;
- define which side owns initialization and shutdown.

Foreign threads, callbacks, retained handles, quiescence, TLS/root registration and module unload remain separate readiness gates. Native in-process plugins are not sandboxed merely because they use a plugin API.

## 9. Recommended staged runtime programme

| Stage | Scope | Entry condition | Exit evidence |
|---|---|---|---|
| R0 — Process Contract | entry, main, Runtime ABI boundary, startup/shutdown, exit/error | G0/G1/G5 decisions for a small subset | lifecycle state machine, failure-path tests |
| R1 — Sequential Runtime | minimal context, allocator or bounded allocation, deterministic Drop, diagnostics | R0 | executable tests, allocation/cleanup/error tests |
| R2 — Managed Runtime (conditional) | Managed<T>, roots, safepoints, reclamation, relocation policy | approved memory/GC semantics | root-map verifier, GC stress and negative tests |
| R3 — Concurrency Foundation | Thread, Task ownership, Send/Sync, atomics, scheduler interface | runtime lifecycle and memory contracts | race, ordering, cancellation, shutdown tests |
| R4 — Async Execution | async lowering, Task frames, suspension, Event Loop and I/O | R3 plus Pin/borrow/Drop decisions | suspension/cancellation/I/O conformance |
| R5 — External Integration | FFI threads, callbacks, multi-instance, plugins | stable ABI and lifecycle | attachment/quiescence/isolation/unload tests |

Stages are capability gates, not a mandatory implementation of every feature. R2 can be omitted from an initial build if Managed<T> is excluded; R3/R4 can be deferred if concurrency/async are excluded.

## 10. Consolidated task map

| ID | Priority | Task | Exit evidence |
|---|---|---|---|
| RT-01 | P0 | Define first process/runtime lifecycle contract | startup, normal exit, failure and shutdown state machine |
| RT-02 | P0 | Define deterministic cleanup and allocator ownership for first subset | Drop/cleanup and allocator tests |
| RT-03 | P0 | Define minimal diagnostics and panic/error boundary | runtime failure and exit-code tests |
| RT-04 | Conditional P0 | Decide whether Managed<T>/GC is in first subset | explicit subset decision; if included, root/safepoint contract |
| RT-05 | Conditional P0 | Define Task/Thread/async subset boundary | syntax/type availability matches implemented runtime capability |
| RT-06 | P1 | Complete Send/Sync, atomics and synchronization contracts | compile-time and concurrency conformance |
| RT-07 | P1 | Separate Scheduler, Executor, ThreadPool and Event Loop ownership | component interface and lifecycle tests |
| RT-08 | P1 | Define cancellation, Task migration and shutdown semantics | race/cancellation/cleanup tests |
| RT-09 | P1 | Define external-thread FFI attachment and callback quiescence | attach/detach/root/callback tests |
| RT-10 | P1 | Define Runtime Instance and allocator/GC domain isolation | isolation and cross-domain negative tests |
| RT-11 | P2 | Select GC strategy after roots/relocation/Pin are closed | collector design review and stress evidence |
| RT-12 | P2 | Define finalization/resurrection policy | explicit semantics and failure-path tests |

## 11. Roadmap corrections recommended

1. Keep P1-02 as the actual first Runtime milestone, but explicitly limit it to R0/R1 and one target.
2. Make P1-08 a Concurrency Foundation milestone after R1, not a prerequisite for the first executable.
3. Make P1-09 Async I/O conditional on async entering the selected language subset; it depends on R3 plus borrow/Pin/cancellation decisions.
4. Add an explicit conditional Managed/GC milestone rather than implying all GC infrastructure is required for every first executable.
5. Move conformance design and failure-path test definitions ahead of runtime implementation; do not defer testing until release.
6. Treat external threads, callbacks, Runtime Instance isolation and plugin unload as separate integration gates.
7. Preserve the existing distinction between Runtime ABI, process ABI, public FFI ABI and target platform ABI.

## 12. Explicit non-decisions

This audit does not choose:
- whether Managed<T> is in the first language subset;
- a GC algorithm or heap topology;
- exact safepoint mechanism or root-map encoding;
- Task scheduler or Event Loop backend;
- cancellation semantics;
- Send/Sync or atomic memory-order rules;
- external-thread attachment protocol;
- callback retention/quiescence protocol;
- multi-instance sharing or isolation implementation;
- finalization/resurrection behavior.

Those require explicit owner decisions and conformance evidence.
