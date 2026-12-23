# Cyrastra — Runtime, GC, Allocator, Roots & Safepoints Architecture Audit — 2026-12-23

**Status:** Non-normative architecture/readiness audit. No runtime lifecycle, allocator API, GC algorithm, heap topology, root representation, safepoint mechanism or finalization policy is approved.
**Branch:** develop
**Audited baseline:** cde86ab168ced57e2b272f7f356b5f0355d38820

## 1. Scope and provenance

Reviewed:
- GC Roots & Managed Lifecycle Audit (2026-12-20);
- GC, Ownership, Pin & Pointer Provenance Integration Audit (2026-12-20);
- Managed Root Model Contract Proposal (2026-12-20);
- Safepoint & Root Map Contract Proposal (2026-12-20);
- Runtime, Concurrency, Async & GC First-Executable Readiness Audit (2026-12-20);
- Ownership, Borrowing, Lifetime & Memory Integration Closure Audit (2026-12-23);
- SmartPassing / ABI / Place / IR Cross-Spec Audit (2026-12-23);
- Source Coordinates and Arena Policy Review (2026-12-22);
- CYR-DOC-0090 and CYR-DOC-0093 v0.2;
- include/cyrastra/support/arena.hpp and tests/unit/arena_test.cpp;
- registry, progress, roadmap and history.

Runtime/GC/hosting/thread/async/FFI source authorities remain Unverified or Partial/Missing; complete standalone originals were not confirmed. 0083, 0090, 0093 and related IR v0.2 documents are new Draft/Proposed editions, not recovered source authorities. Managed Root Model and Safepoint/Root Map are project-authored proposals, not accepted specifications.

This is a review of available documents and selected Stage 0 implementation, not a line-by-line audit of missing original runtime specifications.

## 2. Executive result

The repository has a useful candidate architecture vocabulary for runtime lifecycle, Managed roots, safepoints and compiler/runtime cooperation, but it does not yet have an accepted runtime or collector contract.

**A first sequential executable can be designed without a tracing collector, provided the admitted source subset excludes Managed<T> and all operations that require GC-managed allocation.** It still needs a minimal process/runtime contract, an allocation policy for admitted values, deterministic cleanup for owned resources, and defined error/exit behavior.

**If Managed<T> is admitted, roots, safepoints, liveness metadata, collector synchronization, object identity, initialization/publication, relocation policy and shutdown become blocking requirements.**

No collector algorithm should be selected until these constraints and the source-level memory authorities are resolved.

## 3. What is actually implemented

### 3.1 Stage 0 compiler infrastructure

The reviewed C++ implementation contains a compilation-lifetime monotonic support::Arena, source/session/diagnostic infrastructure, NameTable and generic AST graph storage.

It does not contain a language runtime, general-purpose application allocator, managed heap, tracing collector, reference-counting runtime, root registry, safepoint protocol, stack-map generator/consumer, runtime context, Task scheduler or GC stress tests.

### 3.2 Arena contract

Arena wraps std::pmr::monotonic_buffer_resource, is non-copyable/non-movable, accepts only trivially destructible objects through create<T>, supports aligned raw byte allocations, and invalidates allocations on reset() or destruction. Tests cover constructor arguments, over-alignment, raw bytes, reset/reuse, invalid alignment and constructor exceptions.

This is compiler-internal compilation-lifetime storage, not Cyrastra's future application allocator and not a Managed heap. It has no per-object deallocation, tracing, root semantics, destructor traversal, thread-safety contract or application lifetime policy. The fact that it uses an arena does not imply the language will expose arena allocation.

### 3.3 Evidence boundary

Current Arena tests prove only the listed C++ support behavior. They do not prove allocator performance, memory safety of a future runtime, GC correctness, object relocation or application-level lifetime semantics.

## 4. Findings

### RTGC-01 — Runtime source authorities are not independently recovered
Runtime lifecycle, hosting, threading, async, GC and FFI authorities are Unverified or Partial/Missing. Archive summaries support design vocabulary but not a complete normative runtime contract.
**Closure:** recover/authenticate the relevant originals or obtain explicit owner authorization for new versioned authorities. Keep archive summaries and proposals visibly non-normative.

### RTGC-02 — First executable and full runtime are being conflated
The first-executable audit correctly separates R0/R1 from optional Managed GC, concurrency, async and external integration. A full GC architecture is not a prerequisite for a minimal scalar executable if the subset excludes GC-dependent features.
**Closure:** define a bounded first-subset capability manifest and ensure syntax/types/features cannot be exposed before their runtime dependencies exist.

### RTGC-03 — Minimal process lifecycle remains a prerequisite
A first executable still requires platform entry, startup, minimal Runtime Context policy, main, normal exit, startup failure cleanup, runtime failure policy and shutdown ordering.
**Closure:** specify a state machine with successful initialization tracking and reverse/dependency-ordered cleanup. Define failure during initialization and cleanup, exit status, and forced termination limitations.

### RTGC-04 — Runtime Context ownership and service graph are unresolved
Archive summaries mention Runtime Context, Memory Manager, Thread Context, Application Context, Scheduler and services, but ownership, construction order, optionality and teardown dependencies are not authoritative.
**Closure:** define mandatory R0/R1 services, owner of each service, whether multiple runtime contexts are allowed, and partial-startup rollback.

### RTGC-05 — Allocator domain and ownership contract is missing
The first executable audit requires a basic allocator only if admitted dynamic allocation needs one. No accepted source/runtime contract defines allocator identity, ownership, alignment, failure, deallocation, thread affinity or cross-domain transfer.
**Closure:** define allocation domains and allocator pairing before adding dynamic allocation. A pointer alone must not encode which allocator is responsible for freeing it.

### RTGC-06 — Compiler Arena is not a runtime allocator
The current Arena is monotonic, compilation-lifetime, reset-at-once and limited to trivially destructible objects. It must not be reused as a runtime allocator or treated as an implementation of Managed<T>.
**Closure:** preserve the subsystem boundary. Any future application allocator needs separately specified lifetime, object destruction, deallocation, thread safety and profiling contracts.

### RTGC-07 — Allocation failure semantics are undefined
No accepted contract establishes whether allocation failure throws/panics, returns a result, aborts, invokes a handler, or is recoverable. Re-entrancy and failure while allocating diagnostic/cleanup state are also open.
**Closure:** define failure propagation for startup, ordinary allocation, GC metadata allocation, finalization and cleanup. Avoid recursive failure loops; specify emergency behavior if required.

### RTGC-08 — Managed<T> scope in the first source subset is undecided
GC can be omitted only if Managed<T> and GC-dependent allocation are excluded. No owner-approved subset decision was found.
**Closure:** make an explicit owner decision for the initial source subset. Do not silently include Managed syntax while postponing its runtime contract.

### RTGC-09 — No collector algorithm or heap topology is selected
Available materials do not choose mark-sweep, copying, mark-compact, generational, incremental, concurrent, moving or non-moving GC. They also do not select heap segmentation, page/region structure or allocation strategy.
**Closure:** close semantic/runtime constraints first; then compare algorithms against workload, latency, throughput, pause, fragmentation, implementation complexity and target constraints.

### RTGC-10 — Root inventory and root ownership remain Proposed
Candidate categories include stack/local, registers, globals/statics, TLS, Task frames, runtime handles, FFI/external registrations, callbacks, immortal objects and compiler temporaries. Root Model proposes one logical owner for each registration and a valid lifetime.
**Closure:** assign root owner, root location, root value/handle kind, registration/transfer/release point and domain for every admitted category.

### RTGC-11 — Root reachability is not access permission
Managed Root Model separates strong-root reachability from borrow, ownership, synchronization and permission to access the referent.
**Closure:** retain independent proof domains. A root keeps an object alive under collector semantics; it does not make concurrent mutation safe, extend a source borrow or grant unsafe pointer access.

### RTGC-12 — SSA/register liveness is not connected to runtime root visibility
The safepoint proposal requires every live Managed reference at a safepoint to have a collector-visible representation. Mapping SSA values through machine registers/spills/frame slots to runtime metadata is unresolved.
**Closure:** define root-liveness producer, root kinds, safepoint identity and machine-state mapping. Root maps must describe actual live locations at the exact safepoint.

### RTGC-13 — Safepoint taxonomy and placement are open
No accepted contract identifies which calls, allocations, polls, runtime helpers, backedges, blocking operations or FFI transitions may trigger collection, nor whether safepoints are explicit IR operations, effects or implicit boundaries.
**Closure:** define safepoint/effect taxonomy and precise placement policy before root-liveness implementation. Calls and helper ABIs must declare collection behavior.

### RTGC-14 — Root metadata lifecycle across compiler transformations is incomplete
The proposal identifies invalidation risks from CFG mutation, optimization, instruction selection, register allocation, spills, frame layout, late machine passes and code movement/unloading. No accepted metadata schema or producer stage exists.
**Closure:** bind root metadata to code version, safepoint identity, target/runtime profile and exact machine state. Every transformation must preserve or regenerate metadata.

### RTGC-15 — Runtime lookup and malformed metadata behavior are undefined
The proposal leaves metadata lookup key, encoding, registration, code unload and version binding open. Absence of metadata cannot be treated as proof that no roots exist.
**Closure:** define runtime lookup and validation. Missing, malformed, stale or incompatible metadata must trigger a specified safe failure, not silent continuation.

### RTGC-16 — Precise vs conservative root scanning is not decided
Documents list stack/register visibility but do not decide precise, conservative or hybrid scanning, nor treatment of ambiguous integer values and interior pointers.
**Closure:** choose a scanning contract only after pointer representation, provenance, relocation and ABI constraints are known. State false-positive/false-negative guarantees and whether roots can be updated.

### RTGC-17 — Initialization/publication during allocation is unresolved
The GC audit asks whether safepoints may occur during construction, how uninitialized pointer fields are distinguished, when an object becomes visible to other threads/tasks, and who cleans up failed initialization.
**Closure:** connect initialization states, Move/Drop facts and object lifetime to collector scanning. Define safe allocation/initialization/publication and nested collection behavior.

### RTGC-18 — Unreachable does not mean immediately reclaimable
A tracing pass finding no strong root does not settle concurrent mutator synchronization, finalization, resurrection, weak references, ephemerons or reclamation ordering.
**Closure:** define the transition from unreachable candidate to reclaimable and required synchronization/quiescence.

### RTGC-19 — Finalization and deterministic Drop are separate
GC reclamation must not be the only mechanism for releasing files, sockets, locks, FFI resources or other deterministic resources. No finalizer ordering/thread/failure policy is accepted.
**Closure:** define deterministic resource APIs and Drop obligations independently from memory reclamation. If finalizers are supported, define ordering, thread, resurrection, exceptions and shutdown semantics.

### RTGC-20 — Moving GC, object identity and pointer update are unresolved
0090 separates Memory Object identity from Address and Pointer; relocation must preserve logical object identity and update every required root/derived reference. No movement policy or update mechanism is approved.
**Closure:** define handle/reference representation, interior-pointer treatment, derived pointer invalidation/recomputation, forwarding/update protocol and synchronization before permitting movement.

### RTGC-21 — Pin and raw-pointer retention constrain relocation
Pin, borrow validity, address stability, pointer provenance and FFI/native retention are distinct. The final Pin guarantee and its scope remain open.
**Closure:** define exactly what is pinned, how long, whether subobjects are covered, how collector relocation respects pinning, and how raw pointers are invalidated or bridged.

### RTGC-22 — Task roots must survive suspension and migration
A Task may outlive a worker stack and may migrate between workers. A root tied only to the current thread's stack is insufficient for suspended Tasks.
**Closure:** define Task-owned root storage, suspension/resumption handoff, migration synchronization, cancellation cleanup and root lifetime through async Drop.

### RTGC-23 — TLS and thread teardown ordering are unresolved
TLS roots require enumeration and teardown coordination with TLS destructors, cleanup, callbacks and root unregister. Thread exit cannot race with collector enumeration.
**Closure:** define attach/detach protocol, thread-local root ownership, collector visibility, destructor order and quiescence. External threads must not enter managed code without an approved attachment contract.

### RTGC-24 — FFI/native callback roots need explicit retention and quiescence
Arbitrary native memory cannot safely be assumed to contain visible roots. Callback unregister may race with in-flight callbacks and runtime/module shutdown.
**Closure:** define external-root handles, registration tokens, retain/release, in-flight accounting, unregister/quiescence, module unload and cross-allocator ownership.

### RTGC-25 — Runtime Instance and memory-domain isolation are unresolved
Archive-derived model mentions per-instance isolation, but object ownership, heap/collector domains, cross-instance references, cycles and shutdown with external references are unverified.
**Closure:** define whether Managed objects belong to exactly one runtime/memory domain and how cross-domain transfer works, if allowed.

### RTGC-26 — Concurrency changes collector requirements
Concurrent or parallel collection would require synchronization with mutators, barriers or equivalent invariants, atomic memory ordering, safepoint progress and thread registration. None is approved.
**Closure:** do not assume a concurrent collector. If later selected, specify mutator/collector synchronization, barriers, memory ordering, non-cooperative thread behavior, progress guarantees and race conformance.

### RTGC-27 — Reference counting and cycle handling are not specified
Project vocabulary includes Shared<T> and AtomicShared<T>, but that does not establish a general reference-counting runtime, weak-reference semantics, cycle collector or integration with Managed<T>.
**Closure:** keep Shared ownership and tracing Managed memory distinct until a source/runtime authority defines their interaction. Decide count overflow/underflow, atomic ordering, uniqueness, weak references, cycles and destructor thread.

### RTGC-28 — Memory pools, arenas and per-thread allocators are not language decisions
Stage 0 compiler Arena is an internal allocation strategy. No source contract establishes user-visible arena/pool APIs, thread-local heaps, size classes, slab/page allocator, pooling or allocator propagation.
**Closure:** benchmark candidate allocator strategies after the source/runtime contract and representative workloads exist. Keep allocator implementation replaceable behind a stable semantic interface.

### RTGC-29 — Shutdown and root drain order are only proposed
Candidate shutdown order stops new work, drains/cancels Tasks, quiesces callbacks, cleans resources, releases roots and Runtime Context. Exact order depends on accepted lifecycle/Task/FFI contracts.
**Closure:** define shutdown phases and permitted operations in each phase. Preserve roots needed by cleanup; do not destroy services while Tasks/callbacks can still use them.

### RTGC-30 — No GC/runtime conformance suite exists in Stage 0
Stage 0 tests cover C++ compiler infrastructure and Arena behavior, not managed allocation, root completeness, relocation, finalization, Task migration, FFI roots or shutdown races.
**Closure:** after owner approval, create positive and negative tests for root coverage, stale metadata, initialization, relocation, Pin, cancellation, thread exit, FFI unregister, domain isolation, allocation failure and cleanup.

### RTGC-31 — Runtime feature availability must be gated by implementation evidence
The language must not expose Managed<T>, async/Task, external callbacks, multi-instance hosting or unsafe raw-pointer operations merely because a type name or draft document exists.
**Closure:** tie frontend feature availability to approved source rules, runtime support, ABI and conformance status. Unsupported features must fail clearly rather than compile to placeholders.

### RTGC-32 — Performance claims cannot precede benchmarkable semantics
No allocator or collector can be selected responsibly without defined workloads and correctness constraints. Throughput alone is insufficient; pause/tail latency, memory overhead, fragmentation, allocation rate, root scanning cost and compile/runtime overhead may matter.
**Closure:** establish a benchmark plan after semantics are stable. Do not optimize by weakening ownership, provenance or root guarantees.

## 5. Root category and lifecycle checklist

| Category | Owner/lifecycle decision required |
|---|---|
| Stack/local roots | Frame ownership, safepoint liveness and frame teardown |
| Registers/SSA values | Machine-state map, spill/reload and exact safepoint identity |
| Globals/statics | Module registration, initialization and unload |
| TLS | Thread attachment, enumeration and teardown |
| Suspended Task frames | Task ownership, migration and cancellation |
| Runtime/internal handles | Handle table/domain, strong/weak semantics and release |
| FFI/external roots | Registration token, retain/release and quiescence |
| Native callbacks | In-flight callback lifetime and module/runtime shutdown |
| Compiler temporaries | Whether they survive safepoints and metadata representation |
| Immortal/static objects | Distinct lifetime and reclamation exclusion |

## 6. Dependency-aware implementation staging

| Stage | Scope | Entry conditions | Exit evidence |
|---|---|---|---|
| R0 — Process Contract | entry, main, startup/shutdown, exit/error | approved bounded source subset and target ABI | lifecycle state machine and failure-path tests |
| R1 — Sequential Runtime | minimal Runtime Context, allocator or bounded allocation, deterministic Drop, diagnostics | R0 | executable, allocation/cleanup/error tests |
| R2 — Managed Runtime (conditional) | Managed<T>, roots, safepoints, reclamation and relocation | approved source memory/GC semantics | root-map verifier, GC stress and negative tests |
| R3 — Concurrency Foundation | Thread/Task ownership, Send/Sync, atomics, scheduler interface | runtime lifecycle and memory contracts | race/order/cancellation/shutdown tests |
| R4 — Async Execution | async lowering, Task frames, suspension, Event Loop/I/O | R3 plus Pin/borrow/Drop decisions | suspension/cancellation/I/O conformance |
| R5 — External Integration | FFI threads, callbacks, multi-instance | stable ABI and lifecycle | attachment/quiescence/isolation/unload tests |

R2 can be omitted from an initial executable only if Managed<T> and GC-dependent allocation are excluded. R3/R4/R5 are similarly conditional on feature admission.

## 7. Responsibility boundaries

| Concern | Owner candidate | Boundary |
|---|---|---|
| Source ownership/Drop | 0027 | Source semantics; original remains Unverified |
| Source memory/provenance | 0050 | Source pointer/memory model; original remains Unverified |
| Unsafe contracts | 0051 | Source unsafe obligations; original remains Unverified |
| Runtime lifecycle | 0041/0056/0058 | Runtime/hosting ownership; source verification incomplete |
| Managed root lifecycle | Managed Root Model Proposal | Proposed cross-layer contract only |
| Safepoint/root maps | Safepoint Proposal + 0089/0091/0092/0096 | Proposed compiler/backend/runtime obligations |
| Memory Object/address/provenance IR | 0090 v0.2 | Draft IR-level contract |
| Alias/memory dependence | 0093 v0.2 | Draft analysis contract |
| Task/async | 0026/0039/0040/0106 and runtime authorities | Task state, suspension, migration and cancellation |
| FFI/callbacks | 0015/0030/0032/0043/0051 | Foreign retention, roots and quiescence |
| Stage 0 Arena | support::Arena | Compiler-internal compilation-lifetime storage only |

This map is provisional and does not change canonical ownership or approve any specification.

## 8. Gate implications and guardrails

- AUTH-01 remains unresolved; this audit does not select Path A or Path B.
- Gate A GA-01…GA-16 remains open.
- Detailed GA-05 source Type/ABI contract remains open/blocking.
- Gate B remains open.
- Ownership, memory/provenance, unsafe and runtime source authorities remain Unverified or Partial/Missing.
- Managed Root Model and Safepoint/Root Map remain Proposed.
- 0083/0090/0093 v0.2 remain Draft/Proposed IR editions, not recovered source authorities.
- No GC algorithm, heap topology, allocator API, safepoint mechanism, root-map schema, finalization policy, Pin guarantee or cross-domain transfer rule is approved here.
- Do not infer Cyrastra semantics from another language.
- Do not add placeholder runtime/GC targets or tests that imply an unapproved language contract.
- Do not change main.

## 9. Changelog

- **2026-12-23:** Added RTGC-01…RTGC-32. Distinguished implemented compiler Arena from future runtime allocators; separated R0/R1 first executable from conditional Managed GC; consolidated root, safepoint, lifecycle, relocation, Task/TLS/FFI and domain gaps. No production code, owner decision, source rule or gate status changed.
