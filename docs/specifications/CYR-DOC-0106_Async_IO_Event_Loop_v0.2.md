<!-- CYR-DOC-0106 | v0.2 | New edition; original v0.1 owner-declared lost -->

# Cyrastra Async I/O & Event Loop Specification v0.2

- **Canonical ID:** CYR-DOC-0106
- **Version:** 0.2
- **Lifecycle:** Draft / Proposed
- **Source status:** Original v0.1 — Lost — Owner Declared. This v0.2 is a new edition, not a recovered or reconstructed copy.
- **Provenance:** Authored 2026-12-19 from the surviving architecture summary in master archive v1.2 Part II, the registry/source-verification summaries, and available ownership, Place/Borrow, frontend lowering, CFG, ABI, runtime, scheduler, task-group, and startup integration contracts. The independent original v0.1 text is unavailable.
- **Related specifications:** CYR-DOC-0026 Control Flow & Execution Semantics; CYR-DOC-0027 Ownership & Lifetime; CYR-DOC-0028 Concurrency & Memory Model; CYR-DOC-0029 Concurrency & Memory Model Supplement; CYR-DOC-0030 FFI Concurrency & Thread Safety; CYR-DOC-0032 Concurrency–FFI Integration; CYR-DOC-0034 Ownership–Concurrency–Runtime–FFI Compatibility Matrix; CYR-DOC-0035 Send & Sync Semantics; CYR-DOC-0038 Channels & Message Passing; CYR-DOC-0039 Task Groups & Structured Concurrency; CYR-DOC-0040 Threading & Scheduler; CYR-DOC-0041 Runtime Architecture & Lifecycle; CYR-DOC-0042 Runtime API & Standard Library Integration; CYR-DOC-0043 Runtime ABI; CYR-DOC-0044 Runtime Bootstrap & Process Lifecycle; CYR-DOC-0067 SDK & Platform Toolchain Integration; CYR-DOC-0083 Place Model & Borrow Checking IR Contract; CYR-DOC-0087 Frontend Pipeline Conformance & Verification; CYR-DOC-0088 Frontend–IR Boundary & Lowering; CYR-DOC-0091 IR CFG & Dominance Analysis; CYR-DOC-0095 IR Calling Convention & Function ABI; CYR-DOC-0096 Instruction Selection & Machine Code Generation; CYR-DOC-0098 Executable Format, Runtime Bootstrap & Program Startup.
- **Last updated:** 2026-12-19

> **Status notice:** This document proposes a portable boundary between asynchronous I/O event delivery and execution of runnable Tasks. The Event Loop is distinct from the Scheduler, Executors, ThreadPool, and compiler/build task scheduler. No concrete readiness/completion backend, cancellation policy, thread-pool topology, platform implementation, or runtime implementation is approved or claimed.

## 1. Purpose

This specification defines the architectural boundary between asynchronous I/O event handling and execution of asynchronous tasks in Cyrastra.

The surviving project decision establishes four core principles:

1. Event Loop and Scheduler are separate subsystems.
2. Async I/O does not automatically create a new operating-system thread.
3. An async function is represented through `Task<T>`; Runtime/Scheduler manages task execution.
4. I/O readiness/completion and execution of runnable Tasks are separated by interfaces, allowing platform backends without leaking platform-specific behavior into language semantics.

The central invariant is:

**An I/O event makes work eligible to progress; it does not itself define Task scheduling policy, execute arbitrary user code, or change the language-level semantics of async operations.**

## 2. Scope and non-goals

### 2.1 In scope

- Event Loop responsibilities and interface boundary.
- Separation from Scheduler, Executor, ThreadPool, and build-task scheduling.
- Readiness-based and completion-based I/O abstraction.
- I/O operation lifecycle and event delivery.
- Integration with `Task<T>`, Runtime, Task Groups, and structured concurrency.
- Cancellation, completion, cleanup, and shutdown boundaries.
- Blocking I/O offload, fairness, backpressure, timers, and error delivery.
- Platform backend abstraction and conformance.
- Ownership, lifetime, Pinning, Send/Sync, FFI, and ABI integration obligations.

### 2.2 Non-goals

This document does not define source async/await grammar, the full Task state machine, Scheduler algorithm, Executor/thread-pool topology, exact cancellation semantics, Pin API, complete async state-machine lowering, OS-specific I/O APIs, concrete readiness/completion technology, or the full runtime shutdown policy.

These responsibilities remain with their designated language, ownership, runtime, scheduler, platform, and ABI specifications.

## 3. Terminology

- **Event Loop:** subsystem that observes or receives asynchronous I/O and timer events and dispatches normalized event notifications through a defined interface.
- **Scheduler:** subsystem that selects runnable Tasks and determines when they are eligible to execute.
- **Executor:** component that executes scheduled Task work on an execution resource.
- **ThreadPool:** bounded or otherwise policy-controlled set of operating-system threads used for work requiring blocking or dedicated thread execution.
- **I/O backend:** platform-specific implementation that registers, waits for, or receives I/O readiness/completion notifications.
- **I/O operation:** logical asynchronous operation associated with a resource, request, completion state, and cancellation/lifetime context.
- **Readiness:** notification that an operation may make progress without blocking when retried or advanced.
- **Completion:** notification that an initiated operation has reached a terminal or progress-reporting state and has an associated result.
- **Normalized event:** platform-independent representation of readiness, completion, timer, error, or resource-state notification.
- **Task<T>:** asynchronous computation whose result is governed by the language/runtime Task contract.
- **Backpressure:** mechanism that limits admission or production when downstream consumers cannot keep up.
- **Cancellation:** request to stop or prevent further work according to the owning Task/I/O operation contract; it is not assumed to be immediate.

## 4. Subsystem responsibility boundaries

| Subsystem | Primary responsibility | Must not take over |
|---|---|---|
| Language async/await semantics | Meaning of async functions, await, and suspension | OS event polling or thread scheduling |
| Task model | Logical asynchronous computation and result/lifecycle contract | Platform I/O mechanism |
| Event Loop | I/O readiness/completion and timer event observation/normalization | General runnable-Task scheduling policy |
| Scheduler | Selection and dispatch of runnable Tasks | Platform-specific I/O registration |
| Executor | Execution of scheduled Task work | Language-level cancellation/lifetime semantics |
| ThreadPool | Work requiring blocking or dedicated thread execution | One-thread-per-async-Task model |
| Runtime | Owns and coordinates runtime services and lifecycle | Duplicating subsystem-specific semantics |
| Compiler/build task scheduler | Compiler/build DAG work | Application runtime Event Loop/Scheduler |

An implementation may combine components physically, but their contracts and observable responsibilities must remain distinguishable. A shared thread or internal queue does not merge their semantic ownership.

## 5. Conceptual architecture

The following is a logical relationship, not a required thread topology:

1. A library/runtime operation submits or registers an I/O request through a portable I/O interface.
2. The selected backend interacts with the platform I/O mechanism.
3. Readiness/completion or timer events are normalized into platform-independent event records.
4. The Event Loop delivers those records to the runtime's I/O operation state/continuation interface.
5. The affected Task or continuation becomes eligible for progress.
6. The Scheduler decides when the Task is runnable and selects it according to its policy.
7. An Executor runs the scheduled work.
8. The operation reports its result/error and completes or continues according to its contract.

The Event Loop must not assume that every event requires immediate execution of the associated Task. The Scheduler may apply fairness, priorities, budgets, or other policy independently.

## 6. Readiness-based and completion-based backends

Two broad backend models must be supported at the abstraction level.

### 6.1 Readiness-based model

A backend reports that a resource is ready for an operation to make progress. The consumer may need to attempt or continue the operation and handle a result indicating that progress is still unavailable.

The portable contract must not assume that one readiness notification guarantees complete transfer of all requested data.

### 6.2 Completion-based model

A backend reports progress or completion for an operation that was previously submitted. The notification is associated with the submitted operation and its result state.

The portable contract must define how partial progress, terminal completion, cancellation races, and operation identity are represented.

### 6.3 Unified abstraction

The Event Loop may expose a normalized operation/event model over readiness-based and completion-based backends. The exact interface, state transitions, and capability negotiation are Open.

A portable API must not pretend that readiness and completion have identical low-level semantics. Backend-specific differences must be represented or safely abstracted without changing the user-visible language contract.

No specific OS facility or global backend strategy is selected by this document.

## 7. I/O operation lifecycle

An I/O operation needs a stable identity and a lifecycle contract sufficient to distinguish submission, pending/progress, notification, completion, failure, and cancellation.

The conceptual lifecycle is:

- **Created:** logical operation and ownership context exist.
- **Submitted/Registered:** backend accepted the request or readiness registration.
- **Pending:** operation awaits readiness, completion, or another progress condition.
- **Progress:** backend or caller reports partial progress where applicable.
- **Ready to Resume:** a continuation/Task may make progress.
- **Completed:** operation reached its defined terminal success state.
- **Failed:** operation reached a terminal error state.
- **Cancellation Requested:** cancellation was requested but terminal cancellation is not yet established.
- **Cancelled/Closed:** operation reached a terminal cancellation or closure state under its contract.

This is a conceptual state set, not an approved enum or complete transition graph. Exact transitions, retries, partial completion, duplicate notifications, and cancellation races remain Open.

The implementation contract must prevent stale notifications from being applied to a different operation after identity reuse. The operation identity/generation mechanism is Open.

## 8. Task and Scheduler integration

An async function is represented through `Task<T>` according to the surviving architecture summary. The Task contract belongs to the language/runtime/task specifications.

- Event delivery may make a Task or continuation eligible to run.
- The Scheduler owns runnable selection and scheduling policy.
- The Executor performs the selected work.
- The Event Loop must not execute arbitrary Task bodies as an implicit side effect of polling.
- A Task may be suspended while awaiting I/O, a timer, another Task, or another runtime event.
- A Task's completion result and error/cancellation state remain governed by the Task contract.
- An I/O event must not be interpreted as proof that the Task's entire logical operation has completed.

The exact queueing model, wakeup coalescing, duplicate wake behavior, task affinity, priority, and scheduling fairness remain Open and belong to Scheduler/Runtime specifications.

## 9. Threading and blocking I/O

Async I/O must not imply a new operating-system thread per Task or per operation.

The architecture may use:
- one or more Event Loop drivers;
- one or more Scheduler instances;
- one or more Executors;
- a ThreadPool for blocking operations or work requiring thread execution;
- local or affinity-bound execution contexts where explicitly supported.

The topology, thread counts, worker ownership, work stealing, affinity, and scaling policy remain Open.

Blocking I/O must not silently block an execution resource that the runtime contract reserves for progress of unrelated asynchronous operations. A blocking-offload interface may submit work to a ThreadPool or another designated execution facility. Its admission, capacity, cancellation, and result-delivery policies remain Open.

CPU-intensive work and blocking I/O are not automatically the same workload class. Their separation and resource budgets require an explicit scheduler/runtime decision.

## 10. Timers and non-I/O events

The Event Loop may participate in timer and other external-event delivery when the runtime contract assigns those responsibilities to it.

Timer expiration should make associated work eligible to progress; the Scheduler still controls when the corresponding Task executes.

The following remain Open:
- timer clock source and monotonicity guarantees;
- timer precision and coalescing;
- deadline propagation;
- timer cancellation races;
- integration with Scheduler sleep/idle behavior;
- whether signals or other OS events share the same backend interface.

## 11. Cancellation and operation races

Cancellation is a cross-component contract, not a simple instruction to discard a queue entry.

A cancellation request may race with:
- operation submission;
- readiness notification;
- partial progress;
- completion delivery;
- Task resumption;
- resource closure;
- Runtime shutdown.

The implementation must define which component owns the terminal outcome and how duplicate/late events are handled. Cancellation must not cause double completion, use-after-free, stale operation access, lost cleanup, or accidental reuse of a resource while an operation may still reference it.

The exact guarantees—best-effort cancellation, guaranteed cancellation before a point, completion-wins behavior, cancellation-wins behavior, or another policy—remain Open. This document does not select one.

Task cancellation and I/O operation cancellation may have different lifecycles. Cancelling a Task does not prove that the underlying OS operation has already stopped or released all resources.

## 12. Ownership, lifetime, Pinning, and cleanup

I/O operations may retain buffers, handles, callbacks, and Task state beyond the submitting function's immediate stack frame. Their lifetime must be explicit.

- A buffer or referenced value must remain valid for every backend access.
- Borrowing across suspension is accepted only when the ownership/lifetime and movement/pinning contracts prove validity.
- A backend must not retain a borrowed pointer beyond its permitted lifetime.
- A cancellation request does not by itself end the lifetime of memory still referenced by an in-flight operation.
- Completion/cancellation cleanup must release retained resources according to the owning Drop/Runtime contract.
- A callback or completion handler must not access a destroyed Task, buffer, or runtime context.
- Self-referential async state and address stability require an explicit Pin contract.
- Partial initialization and Drop obligations must remain valid on success, failure, cancellation, panic, and shutdown paths.

CYR-DOC-0027 and CYR-DOC-0083 own language-level ownership/borrow/Drop rules. This document only defines the async I/O obligations that must be supplied to those authorities.

## 13. Send/Sync, FFI, and resource safety

Cross-thread movement of Task state or I/O buffers requires the relevant Send/Sync and synchronization contracts. The Event Loop must not infer thread safety from the fact that an operation is asynchronous.

Foreign resources and callbacks require explicit FFI contracts for:
- ownership transfer and release;
- buffer and callback lifetime;
- thread attachment and callback execution context;
- cancellation and unregister/quiescence;
- error and unwind propagation;
- external aliasing and pointer provenance.

Native Cyrastra async I/O guarantees do not automatically apply to arbitrary foreign handles or callbacks. CYR-DOC-0030/0032/0034/0051 and the ABI/runtime specifications own these rules.

## 14. Fairness, backpressure, and overload

The architecture must allow explicit policies for:
- fairness among ready I/O operations;
- fairness between I/O-driven and non-I/O Tasks;
- bounded or unbounded queues;
- admission control and overload rejection;
- backpressure propagation to producers;
- per-resource or per-Task budgets;
- starvation prevention;
- wakeup/event batching and coalescing.

No fairness guarantee, queue bound, drop policy, or backpressure algorithm is selected by this draft. These choices must be explicit in the runtime/scheduler/API contracts and testable across backends.

An unbounded queue must not be treated as an implicit substitute for a backpressure policy.

## 15. Errors and partial progress

The portable contract must distinguish:
- operation completed successfully;
- operation made partial progress;
- operation is not currently ready;
- operation failed;
- operation was cancelled;
- resource was closed or invalidated;
- backend/runtime failure occurred.

The mapping to `Result<T,E>`, Task failure, cancellation state, or another public representation remains Open and must align with error-handling and runtime specifications.

Platform error codes may be preserved as diagnostic/source information, but platform-specific codes must not become the only portable semantic representation. The policy for retryable errors, interrupted operations, partial reads/writes, and error normalization remains Open.

## 16. Runtime startup and shutdown integration

The Event Loop is a Runtime service. Its initialization and shutdown must compose with CYR-DOC-0041/0044/0098.

Startup must establish the required runtime context and backend resources before operations can be submitted. Optional I/O services should not be initialized when not required, subject to the Runtime policy.

Shutdown must define:
- when new I/O submissions are rejected;
- whether in-flight operations are drained, cancelled, or handled by a configured policy;
- how Task Groups and dependent Tasks are resolved;
- how callbacks and foreign registrations are quiesced;
- when backend handles and buffers may be released;
- how failures during shutdown are reported;
- how the process exit path interacts with cleanup guarantees.

This document does not choose a universal drain-versus-cancel policy. Forced process termination by the operating system may not provide normal cleanup guarantees.

## 17. Platform backend abstraction

A backend provider must expose the capabilities and semantics needed by the portable Event Loop contract.

A backend description should identify:
- platform/OS and provider version;
- readiness, completion, or mixed model;
- supported resource types;
- partial-progress semantics;
- cancellation capabilities and limitations;
- timer integration;
- concurrency and thread-affinity constraints;
- error mapping;
- resource limits and relevant capability constraints.

The exact provider interface, capability schema, supported platform matrix, and fallback behavior remain Open. CYR-DOC-0067 owns SDK/platform integration; this document owns the portable async I/O boundary.

## 18. Observability and diagnostics

The runtime should expose structured observability for:
- operation submission and terminal result;
- pending duration and event delivery;
- Task wakeup and scheduling handoff;
- cancellation request and terminal outcome;
- backend errors and resource exhaustion;
- shutdown drain/cancel progress;
- backpressure and overload decisions.

Diagnostics should preserve operation/resource provenance without leaking sensitive buffer contents or exposing unstable backend handles as the only identifier.

Stable diagnostic IDs, trace correlation, metrics, and privacy policy remain Open and belong to Runtime Diagnostics and observability specifications.

## 19. Conformance requirements

A future conformance suite should cover:

1. Event Loop and Scheduler remain distinct at the contract level.
2. An I/O notification makes a Task eligible to progress but does not bypass Scheduler policy.
3. Async I/O does not require one OS thread per Task.
4. Readiness and completion backends satisfy the portable event/operation contract without erasing their semantic differences.
5. Partial reads/writes and progress notifications are handled correctly.
6. Duplicate, stale, and late events cannot corrupt a different operation.
7. Cancellation races with submission, readiness, completion, closure, and shutdown are handled according to the selected policy.
8. Buffers, callbacks, and Task state remain alive for every backend access.
9. Borrow, Pin, Send/Sync, and Drop obligations are preserved across suspension and completion.
10. Blocking I/O does not silently stall the designated async progress resources.
11. Fairness, queue limits, and backpressure satisfy the configured policy.
12. Error mapping preserves portable semantics and useful platform diagnostics.
13. Runtime startup/shutdown integrates with Event Loop lifecycle.
14. FFI callbacks and external handles obey explicit lifetime/thread-safety contracts.
15. Platform backends pass a common conformance matrix and report unsupported capabilities.
16. Deterministic fake backends test event ordering, cancellation, and failure cases without requiring a live OS resource.

CYR-DOC-0087 owns general conformance infrastructure. This document defines async I/O-specific test obligations.

## 20. Open decisions

All decisions remain Open:

- **AIO-001:** Exact Event Loop public/internal API and provider interface.
- **AIO-002:** Readiness-based, completion-based, or mixed portable abstraction.
- **AIO-003:** Normalized event and operation descriptor schema.
- **AIO-004:** Operation identity, generation, and stale-event rejection mechanism.
- **AIO-005:** Partial progress and retry semantics.
- **AIO-006:** Event Loop instance ownership and number of drivers.
- **AIO-007:** Relationship between Event Loop and Scheduler queues/wakeup interface.
- **AIO-008:** Executor model and worker topology.
- **AIO-009:** Blocking I/O offload policy and ThreadPool integration.
- **AIO-010:** CPU-bound task isolation from I/O progress.
- **AIO-011:** Cancellation guarantees and race resolution policy.
- **AIO-012:** Terminal outcome ownership for completion/cancellation races.
- **AIO-013:** Task cancellation versus underlying I/O cancellation semantics.
- **AIO-014:** Buffer ownership, borrowing, pinning, and retained-memory contract.
- **AIO-015:** Async state-machine representation and suspension/resumption metadata.
- **AIO-016:** Drop/cleanup behavior for success, failure, cancellation, panic, and shutdown.
- **AIO-017:** TaskGroup cancellation and supervision integration.
- **AIO-018:** Fairness guarantees and scheduling budgets.
- **AIO-019:** Queue bounds, admission control, and backpressure semantics.
- **AIO-020:** Timer source, precision, coalescing, and deadline policy.
- **AIO-021:** Error normalization and public Result/Task failure mapping.
- **AIO-022:** Runtime startup and shutdown drain/cancel policy.
- **AIO-023:** FFI callbacks, foreign handles, and thread attachment.
- **AIO-024:** Send/Sync and resource thread-affinity rules.
- **AIO-025:** Supported platform/backend matrix and capability negotiation.
- **AIO-026:** Backend fallback behavior when capabilities are unavailable.
- **AIO-027:** Diagnostics, tracing, metrics, and privacy requirements.
- **AIO-028:** Test harness, fake backend, and deterministic event injection model.
- **AIO-029:** Runtime resource limits and overload behavior.
- **AIO-030:** Signal and non-I/O event integration.
- **AIO-031:** Async ABI and interoperability requirements for exported/foreign async functions.
- **AIO-032:** Versioning and compatibility of Event Loop provider interfaces.

## 21. Cross-specification review — 2026-12-19

### 21.1 Evidence reviewed

- Master archive v1.2 Part II: surviving Async I/O & Event Loop summary.
- CYR-DOC-0083 v0.2 — Place Model & Borrow Checking IR Contract.
- CYR-DOC-0085 v0.2 — Frontend Pass Manager & Semantic Pipeline.
- CYR-DOC-0086 v0.2 — Compiler Context & Compilation Session.
- CYR-DOC-0088 v0.2 — Frontend–IR Boundary & Lowering Contract.
- CYR-DOC-0091 v0.2 — IR CFG & Dominance Analysis.
- CYR-DOC-0095 v0.2 — IR Calling Convention & Function ABI.
- CYR-DOC-0096 v0.2 — IR Instruction Selection & Machine Code Generation.
- Available registry/source-verification summaries for CYR-DOC-0026/0027/0028/0029/0030/0032/0034/0035/0038/0039/0040/0041/0042/0043/0044/0067/0098.

### 21.2 Findings

- **CF-0106-01 — Event Loop/Scheduler separation:** consistent with the surviving archive summary and the distinct scheduler/runtime responsibilities recorded for CYR-DOC-0040/0041.
- **CF-0106-02 — Task model:** consistent with the archive summary's Task<T> model; exact Task lifecycle remains owned by runtime/task specifications.
- **CF-0106-03 — Ownership and suspension:** consistent with CYR-DOC-0083; borrow, Pin, Drop, and cancellation details remain unresolved by that contract.
- **CF-0106-04 — Lowering/CFG:** consistent with CYR-DOC-0088/0091; suspension and cancellation representation are preserved as open receiver requirements, not invented here.
- **CF-0106-05 — ABI/backend:** consistent with CYR-DOC-0095/0096; async ABI and platform-specific I/O mechanisms remain separate concerns.
- **CF-0106-06 — Platform abstraction:** consistent with the surviving summary; CYR-DOC-0067 remains the platform-provider authority.

**Result:** no direct contradiction was identified in available material. This is provisional consistency only, not a full compatibility proof.

### 21.3 Gaps and dependencies

- **GAP-0106-01:** CYR-DOC-0039/0040/0041/0042 are Unverified; Task, Scheduler, Executor, Runtime, and shutdown ownership must be reconciled against full sources.
- **GAP-0106-02:** CYR-DOC-0028/0029/0030/0032/0034/0035/0038 are Partial / Missing or Unverified; memory ordering, FFI, Send/Sync, channels, and external-thread contracts remain incomplete.
- **GAP-0106-03:** CYR-DOC-0026/0027 and Pin/async ownership decisions remain unresolved in source summaries.
- **GAP-0106-04:** CYR-DOC-0083/0088/0091/0095/0096 are new Draft / Proposed editions and explicitly leave suspension, cancellation, async ABI, and backend details Open.
- **GAP-0106-05:** CYR-DOC-0044/0098 own startup/shutdown; complete runtime lifecycle and process-exit reconciliation remains necessary.
- **GAP-0106-06:** No Event Loop API, backend, Scheduler/Executor implementation, or platform conformance suite is established.

## 22. Readiness criteria

Ready for owner review when Event Loop/Scheduler/Executor/ThreadPool responsibilities, I/O operation lifecycle, readiness/completion abstraction, cancellation/cleanup policy, buffer lifetime and Pin rules, blocking I/O integration, fairness/backpressure, shutdown behavior, and platform matrix are reconciled with their source specifications.

Async I/O may be called implemented only after a runtime implementation, supported backend providers, cancellation/cleanup integration, and reproducible platform conformance results exist. A specification or mock backend alone is insufficient.

## 23. Changelog and recovery record

### v0.2 — 2026-12-19

- Created a new edition because original v0.1 is Lost — Owner Declared.
- Formalized Event Loop/Scheduler/Executor/ThreadPool boundaries, readiness/completion abstraction, operation lifecycle, Task integration, cancellation/cleanup boundaries, platform abstraction, fairness/backpressure, and conformance obligations.
- Added AIO-001…AIO-032 as Open decisions.
- Added provisional cross-specification review and source-verification gaps.
- No Event Loop, I/O backend, Scheduler, or runtime implementation is claimed.
