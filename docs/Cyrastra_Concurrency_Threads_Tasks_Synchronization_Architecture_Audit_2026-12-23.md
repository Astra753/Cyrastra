# Cyrastra — Concurrency, Threads, Tasks & Synchronization Architecture Audit — 2026-12-23

**Status:** Non-normative cross-specification/readiness audit. No concurrency semantics, scheduler topology, atomic ordering, synchronization API, TaskGroup policy or cancellation guarantee is approved.
**Branch:** develop
**Audited baseline:** 60c2acd3e5ccc3e586537a7f95ab7c6e4f70e123

## 1. Scope and evidence limits

Reviewed:
- `docs/Cyrastra_Runtime_Concurrency_Async_GC_First_Executable_Audit_2026-12-20.md`, especially concurrency, async, GC, FFI and staged-runtime sections;
- `docs/specifications/CYR-DOC-0106_Async_IO_Event_Loop_v0.2.md`, especially subsystem boundaries, Task/Scheduler, threading, cancellation, ownership, Send/Sync, shutdown, conformance and AIO-001…032;
- `docs/Cyrastra_Ownership_Borrowing_Lifetime_Memory_Integration_Closure_Audit_2026-12-23.md`;
- `docs/Cyrastra_Runtime_GC_Allocator_Roots_Safepoints_Architecture_Audit_2026-12-23.md`;
- `docs/Cyrastra_Document_Registry.md`, progress and roadmap.

Registry provenance is material:
- CYR-DOC-0028 Concurrency & Memory Model is Partial / Missing.
- CYR-DOC-0030 FFI Concurrency & Thread Safety is Partial / Missing.
- CYR-DOC-0033 Integration Decision Record and 0034 Compatibility Matrix are Partial / Missing / Draft.
- CYR-DOC-0035 Send & Sync, 0036 Atomic Operations & Memory Ordering, 0037 Synchronization Primitives, 0038 Channels, 0039 Task Groups, 0040 Threading & Scheduler, 0041 Runtime Lifecycle and related authorities are Unverified.
- CYR-DOC-0106 Async I/O & Event Loop v0.2 is a new Draft / Proposed edition; its original v0.1 is Lost — Owner Declared and AIO-001…032 remain Open.
- Archive-derived summaries and project audits are traceability/design evidence, not authenticated normative source clauses.

No implementation evidence for a Cyrastra scheduler, Task runtime, atomics library, synchronization primitives, channels, thread attachment or Event Loop was found in the inspected Stage 0 tree. This audit does not claim a line-by-line review of missing originals.

## 2. Executive result

The architecture has one important separation already stated consistently: **Task is a logical unit of asynchronous work; Thread is an operating-system execution resource.** Scheduler chooses runnable Tasks; Executor executes selected work; ThreadPool supplies execution capacity for work that needs threads; Event Loop observes I/O/timer events. Implementations may co-locate these components, but their contracts must remain distinct.

The largest unresolved issue is not which scheduler algorithm to use. It is the absence of normative contracts for memory ordering, Send/Sync, Task ownership/migration, cancellation, synchronization, TaskGroup failure propagation and runtime shutdown. Selecting work stealing or a lock-free queue before those contracts would freeze implementation details ahead of language semantics.

A first sequential compiler executable can defer all concurrency runtime machinery only if its source profile excludes threads, Tasks/async, atomics, synchronization, channels, concurrent shared state, foreign-thread callbacks and APIs whose behavior requires those facilities.

## 3. Findings

### CONC-01 — Primary concurrency memory-model authority is incomplete
CYR-DOC-0028 is Partial / Missing; 0029 is Unverified. No complete authenticated normative source contract was available.
**Closure:** recover/authenticate the originals or obtain explicit owner approval for a new versioned authority. Do not treat archive summaries as approved memory-model clauses.

### CONC-02 — Task and Thread must remain distinct semantic entities
Task is a logical computation with a result/lifecycle; Thread is an OS execution resource. Task scheduling does not imply thread creation, and a Task may suspend or migrate independently of a worker.
**Closure:** specify Task identity/state and Thread identity/lifecycle separately, including which operations require a Thread and which merely schedule a Task.

### CONC-03 — Scheduler, Executor, ThreadPool and Event Loop boundaries are conceptual, not implementation choices
0106 correctly distinguishes I/O event observation, runnable selection, execution, and blocking-work capacity. Physical co-location must not merge semantic ownership.
**Closure:** define interfaces and responsibility for wakeup, queueing, execution, blocking offload and I/O registration before choosing concrete topology.

### CONC-04 — Send and Sync source contracts are missing
CYR-DOC-0035 is Unverified. Structural derivation, generic composition, unsafe/manual implementation, negative implementations, trait coherence, interior mutability and FFI rules are not closed.
**Closure:** define Send as a permitted cross-thread transfer property and Sync as a permitted shared-reference concurrency property only if that is the owner-approved meaning; specify exact structural rules and unsafe obligations. Do not infer the final definitions from familiar languages.

### CONC-05 — Send/Sync are not substitutes for ownership or synchronization
A type's cross-thread eligibility does not itself define who owns it, whether a mutable alias exists, or how concurrent operations are ordered.
**Closure:** keep ownership/borrow proofs, Send/Sync eligibility and synchronization/memory-order proofs as separate evidence domains.

### CONC-06 — Atomic memory-ordering semantics are absent
CYR-DOC-0036 is Unverified. Available sources do not establish atomic operation set, order names, default order, load/store/RMW constraints, compare-exchange failure order, fences, or mapping to target primitives.
**Closure:** approve an explicit memory model, including happens-before, synchronizes-with, modification order, data-race definition, atomic object identity, legal order combinations and target lowering constraints.

### CONC-07 — Atomic reference counting does not make the referent thread-safe
AtomicShared<T> was described as atomic reference-count coordination only. Atomic count updates do not automatically synchronize arbitrary mutable accesses to T or make T safe for concurrent mutation.
**Closure:** preserve this distinction in source documentation, standard library contracts and tests. Require independent Sync/interior-mutability/synchronization evidence for shared access.

### CONC-08 — Shared<T>, AtomicShared<T> and Managed<T> are separate memory models
Reference-counted shared ownership, atomic reference-count coordination and tracing reachability must not be conflated. Cycle behavior, weak references, destruction thread and cross-runtime domains remain open.
**Closure:** specify ownership/reclamation semantics and interactions before offering conversions or common pointer APIs.

### CONC-09 — Synchronization primitive semantics are not defined
CYR-DOC-0037 is Unverified. Mutex/RWLock/Semaphore/ConditionVariable contracts lack accepted rules for poisoning, reentrancy, fairness, ownership, recursive acquisition, priority inversion, cancellation while waiting and destruction with waiters.
**Closure:** define each primitive's state machine, acquire/release ordering, misuse behavior, wakeup rules, cancellation and shutdown interaction before API implementation.

### CONC-10 — Lock and wait behavior needs explicit runtime interaction
Blocking a worker can starve Tasks or Event Loop progress; waiting while holding a lock can deadlock structured shutdown or callback paths.
**Closure:** define which waits may block an OS Thread, which are Task-aware suspension points, lock-ordering/deadlock diagnostics policy and runtime-worker restrictions. Do not silently turn every blocking primitive into async.

### CONC-11 — Channel/message-passing contract is missing
CYR-DOC-0038 is Unverified. Element transfer vs shared ownership, sender/receiver close, buffered/unbuffered semantics, capacity, ordering, fairness, select/multiplexing, cancellation and wakeups remain undefined.
**Closure:** specify ownership transfer and Drop of queued values, close semantics, boundedness/backpressure, ordering guarantees and cancellation races before channel API design.

### CONC-12 — Scheduler policy and topology are unselected
CYR-DOC-0040 is Unverified. Worker count, queue model, global/local queues, work stealing, affinity, priorities, fairness, CPU-bound isolation and blocking compensation are open.
**Closure:** first define observable scheduling guarantees and resource limits; then benchmark candidate policies. Do not select work stealing as a semantic requirement.

### CONC-13 — Work stealing creates migration and root-lifetime obligations
If Tasks move between workers, worker-local state cannot be the sole owner of Task lifetime, cancellation state or Managed roots. TLS cannot be treated as Task-local storage.
**Closure:** define migration-safe Task frame identity, root ownership, worker attachment and synchronization at handoff. Ensure no live Task state is lost when deque ownership changes.

### CONC-14 — Task state machine is not authoritative
Task<T> appears in architecture summaries and 0106, but exact states, result publication, polling/wakeup contract, completion identity, panic state and destruction are not closed by the inspected sources.
**Closure:** define states and legal transitions, exactly-once completion, wakeup coalescing, stale wake rejection, result ownership and destruction.

### CONC-15 — Structured concurrency / TaskGroup authority is missing
CYR-DOC-0039 is Unverified. Parent-child lifetime, join requirements, failure propagation, sibling cancellation, detached tasks, nested groups and scope exit are unresolved.
**Closure:** specify TaskGroup state, child admission cutoff, join/drain semantics, error aggregation, cancellation propagation and cleanup ordering. A parent scope must not silently outlive its required child obligations.

### CONC-16 — Cancellation is a request, not proof of termination
0106 explicitly notes that Task cancellation and underlying I/O cancellation can have different lifecycles. A request can race with submission, progress, completion, resumption and shutdown.
**Closure:** define cooperative cancellation points, terminal states, completion-wins/cancellation-wins rules, exactly-once cleanup and behavior for non-cooperative/blocking operations.

### CONC-17 — Cancellation cleanup must preserve ownership and Drop obligations
Cancellation may occur while values are initialized, partially initialized, borrowed, pinned, queued or retained by an I/O backend.
**Closure:** integrate cancellation with Move/Drop, async frame state, Pin, root registration and FFI retention. Every supported terminal path must discharge each Drop obligation exactly once.

### CONC-18 — Panic/error propagation across Tasks and Threads is undefined
No accepted policy defines whether panic is caught at Task boundary, propagated to TaskGroup, escalated to process abort, or allowed across FFI/OS thread entry.
**Closure:** define panic isolation, result representation, supervisor behavior, unhandled failure policy, cleanup during propagation and prohibition/handling of unwinding across foreign ABI boundaries.

### CONC-19 — Runtime Thread Context and TLS lifecycle are not closed
Thread attach/detach, TLS roots, destructor ordering, external thread registration, runtime shutdown and collector enumeration are unresolved.
**Closure:** define worker and foreign-thread attachment protocols, TLS lifetime, detach preconditions and safe interaction with GC and Runtime Context destruction.

### CONC-20 — FFI concurrency boundary remains incomplete
CYR-DOC-0030 is Partial / Missing; 0032 is Unverified. Foreign callbacks, reentrancy, thread attachment, retained handles, pointer lifetime, error propagation and unregister/quiescence are open.
**Closure:** specify callback registration tokens, in-flight accounting, thread policy, retain/release, reentrancy, shutdown and module unload. Native callbacks must not access a destroyed runtime or Task.

### CONC-21 — Runtime Instance isolation is not defined
Multi-instance hosting and shared process-level workers raise questions about allocator/heap ownership, scheduler membership, TLS, callbacks, cross-instance references and shutdown isolation.
**Closure:** define instance ownership for Tasks, threads, handles, roots and resources. Cross-instance transfer must be prohibited or specified explicitly.

### CONC-22 — Async Event Loop is separate from Scheduler but its provider contract is Draft
CYR-DOC-0106 v0.2 is Draft / Proposed; its original v0.1 is Lost — Owner Declared. AIO-001…032 remain Open.
**Closure:** retain Event Loop as I/O/timer event provider and Scheduler as runnable-Task policy owner. Do not treat the v0.2 draft as accepted API or select a platform backend yet.

### CONC-23 — Readiness and completion backends have different semantics
0106 proposes a normalized abstraction over readiness- and completion-based providers but leaves partial progress, retries, operation descriptors and capability negotiation open.
**Closure:** preserve backend differences and define portable operation states, partial progress and provider capabilities. Do not promise that one readiness event means full operation completion.

### CONC-24 — I/O operation identity and stale-event rejection are unresolved
A late/duplicate event must not be applied to a newly allocated operation after handle reuse. AIO-004 explicitly remains open.
**Closure:** define stable operation identity/generation and terminal-state validation, including backend cancellation and resource reuse.

### CONC-25 — I/O cancellation is not equivalent to Task cancellation
The OS operation may continue referencing buffers/resources after the Task has requested cancellation or stopped being runnable.
**Closure:** define who owns the terminal I/O outcome and when buffers, callbacks, handles and Task frames may be released. Do not free resources at cancellation request time unless backend quiescence is proven.

### CONC-26 — Borrowing and Pin across suspension are unresolved
0106 requires retained buffers and Task state to remain valid for backend access; the ownership audit leaves borrow regions, Pin and async Drop open.
**Closure:** define which borrows may cross suspension, how self-referential frames are stabilized, how movement is prevented or references updated, and how cleanup works on every terminal path.

### CONC-27 — Blocking I/O and CPU-bound work require separate capacity policies
0106 warns that blocking I/O must not silently stall resources reserved for async progress. CPU-heavy work is not automatically equivalent to blocking I/O.
**Closure:** define distinct admission/resource budgets, offload policy, cancellation and overload behavior for blocking and CPU-bound work.

### CONC-28 — Fairness, backpressure and overload guarantees are open
Unbounded queues are not a backpressure policy. Scheduler and Event Loop may need budgets and admission control to avoid starvation and memory growth.
**Closure:** define boundedness, rejection/producer suspension, fairness classes, priority behavior and observable overload errors. Avoid claiming fairness unless tested.

### CONC-29 — Shutdown requires a global quiescence protocol
Shutdown must stop new work, resolve TaskGroups, drain/cancel operations, quiesce callbacks and external threads, release roots and only then destroy runtime services.
**Closure:** define phase transitions and ownership at each phase; prohibit service destruction while any Task, callback, I/O operation or foreign thread can still use it.

### CONC-30 — GC and concurrency share root and safepoint obligations
Task migration, worker stacks, suspended frames, TLS, callbacks and FFI handles can all contain Managed references. A thread-only root scan is insufficient for suspended Tasks.
**Closure:** connect Task-owned roots to exact safepoint metadata and define synchronization between collector and mutators. Do not infer GC safety from Send/Sync.

### CONC-31 — No Stage 0 concurrency implementation or conformance suite exists
The inspected Stage 0 tree does not contain Cyrastra Task/Scheduler/ThreadPool/atomic/synchronization/channel/Event Loop implementation. Existing C++ unit tests do not establish language-level concurrency semantics.
**Closure:** after authority approval, create deterministic scheduler tests, memory-model litmus tests, race tests, cancellation and shutdown stress tests, fake I/O backend tests and FFI callback quiescence tests.

### CONC-32 — First-executable scope must explicitly exclude unsupported concurrency
The first executable can be sequential, but feature absence must be enforced by the frontend and runtime profile.
**Closure:** publish a capability manifest for the initial source subset. Reject unsupported Thread, Task/async, atomics, synchronization, channels, concurrent shared access, callbacks and foreign-thread entry instead of accepting them with placeholder semantics.

## 4. Dependency and ownership map

| Area | Canonical owner candidate | Current evidence/status | Blocking dependencies |
|---|---|---|---|
| Concurrency memory model | 0028/0029 | 0028 Partial / Missing; 0029 Unverified | data-race and happens-before semantics |
| FFI thread safety | 0030/0032 | 0030 Partial / Missing; 0032 Unverified | attach, callbacks, retention, quiescence |
| Compatibility matrix | 0033/0034 | Partial / Missing / Draft | ownership, runtime, FFI, async cross-product |
| Send / Sync | 0035 | Unverified | structural and unsafe rules |
| Atomics / ordering | 0036 | Unverified | formal memory model and backend mapping |
| Synchronization | 0037 | Unverified | state machines, ordering, cancellation |
| Channels | 0038 | Unverified | ownership transfer, close, backpressure |
| Task Groups | 0039 | Unverified | Task lifecycle and failure/cancellation |
| Threading / Scheduler | 0040 | Unverified | Task model, Send/Sync, resource policy |
| Runtime lifecycle | 0041/0044 | Unverified | startup/shutdown and service ownership |
| Async I/O / Event Loop | 0106 v0.2 | Draft / Proposed; AIO open | Task, Scheduler, Pin, FFI, ABI |
| Managed roots / safepoints | project proposals | Proposed | GC semantics, machine root maps, Task frames |

The table is a dependency map, not a reassignment of canonical ownership.

## 5. Safe staged implementation boundary

| Stage | Allowed scope after approval | Must remain excluded until its own contract closes |
|---|---|---|
| R0/R1 sequential executable | one process, one main, sequential control flow, bounded runtime services | Thread, Task, async, atomics, synchronization, channels, concurrent shared state, foreign callbacks |
| R3 concurrency foundation | Thread/Task model, Send/Sync, atomics, synchronization, scheduler interface | async I/O backend and FFI callback retention unless separately approved |
| R4 async execution | Task frames, suspension, cancellation, Event Loop and I/O | unsupported backend/FFI features |
| R5 external integration | foreign threads, callbacks, multi-instance, native handles | any unapproved retention or cross-domain transfer |

R0/R1 is a proposed staging boundary, not an owner decision. It does not authorize implementation while AUTH-01, Gate A and Gate B remain open.

## 6. Gate implications

- AUTH-01 remains unresolved; no Path A/B selection is made.
- Gate A GA-01…GA-16 remains open.
- Detailed GA-05 source Type/ABI contract remains open/blocking.
- Gate B remains open.
- CYR-DOC-0028, 0030, 0035–0041 and runtime/FFI authorities remain Unverified or Partial / Missing.
- CYR-DOC-0106 v0.2 remains Draft / Proposed; AIO-001…032 remain Open.
- No scheduler algorithm, worker topology, memory order, Send/Sync rule, synchronization API, channel contract, TaskGroup policy or cancellation guarantee is approved.
- No production code, runtime target or placeholder concurrency API is added by this audit.
- Do not infer Cyrastra semantics from another language.
- Do not change main.

## 7. Changelog

- **2026-12-23:** Added CONC-01…CONC-32. Consolidated authority gaps and cross-layer dependencies across Task/Thread, Scheduler/Executor/ThreadPool/Event Loop, Send/Sync, atomics, synchronization, channels, TaskGroups, cancellation, panic, TLS, FFI, runtime instances, GC roots and shutdown. No source rule, owner decision, production code or gate status changed.
