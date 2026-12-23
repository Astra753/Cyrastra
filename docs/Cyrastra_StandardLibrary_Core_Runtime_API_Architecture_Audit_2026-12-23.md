# Cyrastra — Standard Library, Core Library & Runtime API Architecture Audit — 2026-12-23

**Status:** Non-normative architecture/readiness audit. No standard-library API, source type, module layout, error model, encoding policy, filesystem/process contract, allocator interface, serialization format or Runtime ABI is approved by this document.
**Branch:** develop
**Audited baseline:** 6a13e4e1b9690fecc4d6e5b0f5d3a6171d8c223d

## 1. Scope and provenance

Reviewed:
- `docs/Cyrastra_Document_Registry.md`, especially CYR-DOC-0006 and CYR-DOC-0042–0056;
- `docs/RoadmapCyrastra.md` and `docs/Cyrastra_Compiler_Progress.md`;
- `docs/Cyrastra_Runtime_Lifecycle_Process_ABI_Bootstrap_Executable_Model_Audit_2026-12-23.md`;
- `docs/Cyrastra_Runtime_GC_Allocator_Roots_Safepoints_Architecture_Audit_2026-12-23.md`;
- `docs/Cyrastra_Concurrency_Threads_Tasks_Synchronization_Architecture_Audit_2026-12-23.md`;
- `docs/Cyrastra_FFI_ABI_Ownership_Callback_Bridge_CrossSpec_Audit_2026-12-23.md`;
- `docs/Cyrastra_Workspace_ModuleSystem_RuntimeReflection_Boundary_Audit_2026-12-23.md`;
- `docs/specifications/CYR-DOC-0105_Self_Hosting_Compiler_Bootstrap_v0.2.md`;
- `docs/specifications/CYR-DOC-0106_Async_IO_Event_Loop_v0.2.md`;
- Stage 0 source/header/test tree and current CMake/CI layout.

### Authority and implementation limits

The registry marks the original CYR-DOC-0006 Standard Library, CYR-DOC-0042 Runtime API & Standard Library Integration, CYR-DOC-0045 Process & Environment API, CYR-DOC-0046 Filesystem & Path Semantics, CYR-DOC-0047 Memory-Mapped Files & Virtual Memory, CYR-DOC-0048 Memory Manager & Allocation Strategy, CYR-DOC-0049 Memory Safety & Runtime Verification, CYR-DOC-0050 Memory Model & Pointer Provenance, CYR-DOC-0053 Runtime Diagnostics & Crash Reporting, CYR-DOC-0054 Logging & Observability, CYR-DOC-0055 Configuration & Environment Management and CYR-DOC-0056 Application Lifecycle & Service Management as Unverified. Related source authorities for types, ownership, errors, ABI, concurrency and async are also Unverified, Partial/Missing or Draft/Proposed.

No `src/stdlib`, `include/cyrastra/stdlib`, Runtime implementation, public source API headers, filesystem/process library, serializer, or standard-library conformance suite exists in the inspected Stage 0 tree. The existing `support::Arena` is compiler-internal compilation-lifetime storage; it is not an application allocator or Standard Library memory API.

CYR-DOC-0105 and CYR-DOC-0106 are new Draft/Proposed v0.2 editions authored from surviving summaries and current contracts. They are not recovered originals or approved runtime/async API authorities.

## 2. Executive result

The roadmap records a broad Standard Library vision (system APIs, data formats, networking, files, process and memory), and JSON/CSV support is explicitly requested. However, the actual API surface, semantics, source syntax, module names, type mappings, error representation, ownership and compatibility policy remain unapproved.

The Standard Library must not become a workaround for unresolved language/runtime contracts. It should be layered so that pure, deterministic functionality can exist without OS/runtime services, while platform I/O and async APIs depend on explicit Runtime and platform capabilities.

The first standalone EXE should use only the smallest library/runtime surface required by the accepted source subset. It does not need a complete Standard Library, JSON/CSV, networking, async I/O, GC, FFI or plugin API.

## 3. Proposed architectural layers (non-normative)

| Layer | Responsibility | Dependency direction |
|---|---|---|
| L0 — Language/Core primitives | Built-in types, operators, literals, compiler-known operations | Language semantics; no OS dependency |
| L1 — Core Library | Pure functions, basic value utilities, Result-like composition if approved | L0; should not require Runtime startup |
| L2 — Memory/Ownership support | Explicit allocation domains, owned buffers, handles, deterministic resource wrappers | Ownership + Runtime allocator contracts |
| L3 — Platform/System API | Process, environment, filesystem, paths, clocks, OS handles | Runtime + platform provider + error/ownership contracts |
| L4 — Data/Format libraries | UTF/text codecs, JSON, CSV, XML, TOML, serialization | Core values + explicit I/O/encoding/error APIs |
| L5 — Async/Concurrency libraries | Tasks, async I/O, channels, synchronization, networking | Approved Runtime/Task/Thread/Event Loop/ownership contracts |
| L6 — Interop/Bridge | Native bindings and foreign runtime adapters | FFI, ABI, ownership, callbacks and module lifecycle |

This is a dependency proposal, not a package/module naming decision. Lower layers must not depend upward on async, filesystem, platform providers or foreign runtimes. Physical packaging may differ if dependency direction and capability requirements remain explicit.

## 4. Findings

### STD-01 — Standard Library authority is Unverified
CYR-DOC-0006 is Unverified. Roadmap breadth is not an API contract.
**Closure:** recover/authenticate the original or approve a new versioned specification with a traceable module/API inventory. Preserve the source-provenance distinction.

### STD-02 — Core language primitives and library functions are not separated
The roadmap groups core types and Standard Library capabilities but does not establish which operations are language intrinsics, compiler builtins, Runtime helpers or ordinary library functions.
**Closure:** classify each operation by semantic ownership and implementation layer. Avoid making compiler intrinsics public library API accidentally.

### STD-03 — Core type authority is an upstream dependency
Primitive types, numeric widths, overflow, conversions, Void/Never, tuples, aggregates and type identity remain unresolved for the general language; ICP-1 only accepts a narrow first compiler profile.
**Closure:** define APIs against approved type identities and conversions. Do not invent integer aliases, implicit conversions or generic constraints to make a library design convenient.

### STD-04 — Standard Library generics depend on generic/trait coherence
Collections, iterators, algorithms, formatting and serialization normally depend on generic functions, traits, associated types and monomorphization. Those source semantics are not fully approved or implemented.
**Closure:** keep initial library functions concrete where the approved subset permits; do not design generic API syntax/trait bounds as settled until CYR-DOC-0102–0104 and related source authorities close.

### STD-05 — Error representation is a cross-library blocker
The roadmap does not establish a canonical Result/Error model, error propagation syntax, error payload ownership, source error codes or panic interaction. CYR-DOC-0008 and runtime diagnostic/error authorities remain Unverified.
**Closure:** define one error model with explicit recoverable vs fatal/runtime failure distinctions, payload lifetime, conversion and propagation. Library APIs must not invent incompatible error containers independently.

### STD-06 — String representation and UTF-8 policy are not approved
Stage 0 stores source files as byte strings and NameTable preserves exact UTF-8 bytes; this is compiler infrastructure, not a user-facing String contract. No approved String encoding, validity invariant, indexing, slicing, normalization, grapheme or display-width policy exists.
**Closure:** specify byte storage vs valid UTF-8 guarantees, construction/validation, indexing units, slicing boundaries, mutation, ownership, capacity and conversion. Do not imply a byte offset is a character index.

### STD-07 — Text and binary data need distinct abstractions
File/network APIs, parsers and serializers must handle arbitrary bytes as well as text. Treating every byte buffer as a valid String creates invalid-encoding and lifetime ambiguity.
**Closure:** define separate byte-buffer and text/string contracts, conversion validation and error behavior before text codecs and file APIs.

### STD-08 — Unicode normalization and comparison semantics are open
Exact-byte NameTable equality does not establish user String equality, case folding, normalization or locale-sensitive comparison.
**Closure:** define equality and ordering separately for raw bytes, Unicode scalar sequences and any normalized/case-insensitive operations. Keep locale-sensitive behavior opt-in and versioned.

### STD-09 — Collections require ownership, invalidation and iterator contracts
Array/vector/map/set/list/queue/deque/hash table APIs depend on element move/copy/Drop, allocator, iterator invalidation, aliasing and exception/failure behavior.
**Closure:** specify each collection's storage/ownership and mutation guarantees. Define iterator invalidation and mutation-during-iteration rules before publishing stable APIs.

### STD-10 — Iterator and algorithm abstractions depend on traits and borrow semantics
Lazy iterators, mutable iterators, closures and algorithm adapters require trait/associated-type, closure, lifetime and borrow rules.
**Closure:** stage concrete collection operations first if necessary; defer a universal iterator/algorithm abstraction until those source contracts are approved.

### STD-11 — Memory allocation APIs must not reuse compiler Arena
Stage 0 Arena is monotonic, compilation-lifetime, reset-at-once and limited to trivially destructible C++ objects. It has no application object destruction, per-object deallocation, ownership transfer or user-facing thread-safety policy.
**Closure:** define a separate Runtime allocator interface only for admitted runtime needs, including allocator identity, alignment, failure, deallocation, thread affinity and cross-domain behavior.

### STD-12 — Allocation failure semantics are unresolved
The runtime audit records that allocation may panic, return an error, abort, invoke a handler or use another policy; none is approved.
**Closure:** choose consistent failure semantics for allocation, collection growth, String construction, formatting, deserialization and Runtime startup. Define behavior when reporting the failure also needs allocation.

### STD-13 — Drop and deterministic resource cleanup must remain distinct from GC
Files, sockets, locks, mappings and OS handles require deterministic release. Tracing GC, if later admitted, cannot be the sole mechanism for these resources.
**Closure:** define resource wrapper ownership and deterministic cleanup independently from memory reclamation/finalization. Specify cleanup on error, panic, cancellation and startup/shutdown paths.

### STD-14 — Filesystem API authority is Unverified
CYR-DOC-0046 is Unverified. No path grammar, canonicalization, separator, case sensitivity, symlink, root, permissions or atomic operation contract is approved.
**Closure:** define platform-neutral path semantics and platform adapter rules. Keep lexical path normalization distinct from filesystem canonicalization and security checks.

### STD-15 — Path encoding and Windows Unicode conversion are unresolved
The first target is Windows x86-64, where native path APIs use UTF-16. The runtime audit explicitly flags command-line/environment conversion; a portable String/path representation is not approved.
**Closure:** specify lossless/validated conversion, unpaired surrogate handling, embedded NUL, normalization and ownership. Do not expose platform UTF-16 details as universal String semantics.

### STD-16 — Filesystem error and race semantics are open
No API contract defines not-found vs permission vs sharing violation, partial reads/writes, atomic replace, symlink race, file identity, metadata consistency or concurrent modification.
**Closure:** define portable error categories while preserving platform details; document TOCTOU limitations and use handle-based operations where security requires them.

### STD-17 — File handles need explicit lifecycle and ownership
The library has no accepted model for open/closed state, duplication, inheritance, buffering, flush, close failure, asynchronous use or transfer between threads.
**Closure:** define resource ownership and close semantics, including whether close consumes the handle, behavior after close, flush errors and cleanup guarantees.

### STD-18 — Process API authority is Unverified
CYR-DOC-0045 is Unverified. No public Process/Environment API is implemented.
**Closure:** define process spawn/wait/terminate, stdin/stdout/stderr, exit status, inheritance, environment, working directory, handle ownership and child lifetime independently of compiler-driver behavior.

### STD-19 — argv/environment source representation is unresolved
The Windows startup audit flags UTF-16 to source-string conversion, embedded NUL, lifetime and mutability. C `argc/argv` is not automatically the Cyrastra API.
**Closure:** define immutable snapshots or owned values, encoding conversion, argument/environment ordering and duplicate-key behavior. Keep process startup ABI separate from user-visible Process API.

### STD-20 — Process execution and shell invocation must be distinct
A process API that accepts a command string can accidentally imply shell parsing, quoting and injection behavior. Direct executable invocation and shell command interpretation are different operations.
**Closure:** if both are offered, separate argument-vector execution from explicit shell execution. Define quoting, executable search, environment and security implications; prefer structured arguments for the core API.

### STD-21 — Environment mutation and configuration are separate concerns
CYR-DOC-0055 Configuration & Environment Management is Unverified. Process environment inheritance/mutation, application configuration files and runtime configuration are not the same domain.
**Closure:** distinguish OS environment snapshots, per-process environment changes, application config parsing and typed configuration validation.

### STD-22 — Clock and time semantics are not specified
Time APIs need distinct wall-clock, monotonic clock, duration and calendar/time-zone concepts. Async timer precision/monotonicity is also Open in CYR-DOC-0106.
**Closure:** define monotonicity, resolution, overflow, epoch, timezone database/version, daylight-saving ambiguity and timer deadline behavior before exposing time APIs.

### STD-23 — Math API depends on numeric semantics and target guarantees
No approved contract defines floating-point mode, rounding, NaN, infinities, signed zero, transcendental accuracy, SIMD or deterministic cross-platform results.
**Closure:** separate exact integer operations from floating-point math; define accuracy/exception guarantees and whether target-dependent results are allowed. Benchmark only after semantic equivalence is fixed.

### STD-24 — Formatting and logging are distinct APIs
Formatting requires String/UTF-8, numeric formatting, locale policy, allocation and error semantics. Logging adds sinks, concurrency, timestamps, filtering and shutdown.
**Closure:** keep pure formatting independent from logging transport/runtime. Define bounded/no-allocation options only if required by explicit workloads.

### STD-25 — JSON/CSV and other data formats require stable value and text models
Roadmap records JSON/CSV support as requested and lists XML/TOML/serialization as broader expansion. No JSON/CSV API, data model, parser limits, numeric representation, duplicate-key policy, schema model or error contract is implemented.
**Closure:** define the value/type mapping, UTF-8 policy, number precision, duplicate-key behavior, streaming vs in-memory API, limits and diagnostics. CSV requires explicit dialect/quoting/newline/encoding policy. Do not claim format support from a dependency alone.

### STD-26 — Serialization is not equivalent to reflection
A serializer may operate through explicit schema/traits/generated code without general runtime reflection. Runtime reflection and dynamic type metadata have separate cost and ABI implications.
**Closure:** decide serialization mechanism independently. Do not require dynamic reflection for JSON/CSV if static/generated mappings satisfy the use case.

### STD-27 — Networking must follow socket and async ownership contracts
Networking requires OS handle ownership, partial I/O, DNS, cancellation, backpressure, TLS/security and shutdown. Async networking additionally depends on Task/Event Loop semantics.
**Closure:** defer high-level networking until file/handle lifecycle, error, FFI/platform, concurrency and AIO contracts close. Keep synchronous and asynchronous API contracts distinct.

### STD-28 — Memory-mapped files and virtual memory are advanced unsafe/platform APIs
CYR-DOC-0047 is Unverified. Mapping APIs involve page alignment, protection, flush, file truncation races, pointer provenance, lifetime and OS-specific behavior.
**Closure:** keep mapping in a clearly unsafe/platform-specific layer with explicit mapping/handle lifetime and page-alignment rules. It is not a prerequisite for the first executable or core library.

### STD-29 — Synchronization APIs depend on a memory model
Mutex, RWLock, condition variable, atomics, channels and once primitives depend on memory ordering, poisoning/failure, fairness, ownership and cancellation. The concurrency authorities remain unverified/open.
**Closure:** do not expose public synchronization primitives before the memory model, Send/Sync and primitive state machines are accepted. AtomicShared reference counting does not make the referent thread-safe.

### STD-30 — Async library APIs depend on Task/Event Loop contracts
CYR-DOC-0106 v0.2 separates Event Loop from Scheduler, Executor and ThreadPool, but leaves exact cancellation, backend, timer, error and shutdown policies open.
**Closure:** do not expose async File/Socket/Timer APIs before Task lifecycle, cancellation, Pin/borrow/Drop, operation identity and backend conformance are closed.

### STD-31 — Runtime APIs should be minimal and capability-oriented
Runtime API integration authority CYR-DOC-0042 is Unverified. A global service locator or implicit always-on Runtime would make pure code depend on process startup and complicate testing/embedding.
**Closure:** define which APIs require Runtime Context/platform capabilities and which are pure. Make initialization, ownership, failure and shutdown explicit for runtime-bound services.

### STD-32 — Standard Library implementation language and bootstrap dependencies are open
CYR-DOC-0105 requires an explicit S1 compiler subset and its standard-library/runtime facilities. It does not select the standard library implementation language or claim bootstrap support.
**Closure:** inventory the minimal APIs needed to compile/test the first compiler and later S1. Avoid circular dependency where the compiler requires a library feature that only the compiler can build after implementing itself.

### STD-33 — Package/module ownership and dependency graph are not defined
The workspace/module audit and source loader audit show that module identity, import resolution and source-set snapshots remain open. No canonical Standard Library package/module namespace is approved.
**Closure:** define module ownership, public/private visibility, dependency/version identity and platform provider selection before stabilizing import paths or package names.

### STD-34 — Platform capability detection must not become host guessing
Windows is the accepted first target family, while Linux/macOS portability is a project goal. No full host/target capability matrix is implemented.
**Closure:** distinguish compile-time target capabilities from runtime host capabilities. Avoid hidden OS detection in pure library APIs; define explicit fallback/unsupported behavior.

### STD-35 — Diagnostics, error values and logging must not form a dependency cycle
Compiler diagnostics, Runtime diagnostics, recoverable library errors and logging have different lifetimes and responsibilities. A low-level allocator or String implementation cannot safely depend on a high-level logger that itself allocates Strings.
**Closure:** define a dependency DAG and emergency reporting path. Low-level Core/Runtime failures must not recursively require the full Standard Library.

### STD-36 — Testing must cover API semantics, not just platform wrappers
No Standard Library conformance suite or user-facing library implementation was found.
**Closure:** for each admitted API add deterministic unit tests, platform integration tests, error/cleanup tests, property/fuzz tests for parsers and cross-target tests. Test contracts independently from provider implementation.

### STD-37 — Versioning and compatibility are not defined
A standard API surface becomes a long-term source and binary compatibility promise. CYR-DOC-0017 and package/version authorities remain Unverified.
**Closure:** define API stability tiers, deprecation, semantic versioning, feature gates and target-specific availability before public release.

### STD-38 — The first executable does not require the full Standard Library
The R0/R1 runtime audit allows a narrow sequential executable without Scheduler, async I/O, Managed GC, plugins or multi-instance hosting. It still needs a defined process entry, main, error/exit behavior, and cleanup for admitted resources.
**Closure:** publish a minimal first-executable capability manifest. Implement only what the selected source subset demonstrably needs; keep broad Standard Library expansion after the first compile/link/run path.

## 5. Candidate minimal library scope for the first executable (non-normative)

The exact list depends on the still-open source subset and process/runtime owner decisions. A candidate separation is:

| Capability | First EXE status | Reason |
|---|---|---|
| Compiler-known primitive operations | Only those explicitly admitted by ICP-1 | Type/operator authority and backend mapping |
| Minimal entry/main and process exit mapping | Required | R0 process contract |
| Minimal Runtime Context or explicit no-context decision | Required decision; implementation only if needed | Startup/lifecycle |
| Deterministic cleanup for admitted owned resources | Required if any such resources exist | Ownership/Drop |
| Minimal allocation or bounded/no dynamic allocation | Conditional | Depends on admitted values and source semantics |
| Basic error-to-exit behavior | Required | Runtime failure contract |
| Console output | Optional; not assumed necessary until source acceptance requires it | Requires OS handle, encoding and error contract |
| String/collections | Not automatically required | Type/ownership/generic dependencies |
| Filesystem/process spawning | Deferred | Platform resource contracts |
| JSON/CSV/XML/TOML | Deferred | Stable String/value/error model |
| Networking/async I/O | Deferred | Task/Event Loop/platform contracts |
| GC, synchronization, FFI, reflection | Deferred | Separate semantic/runtime gates |

This table is a sequencing aid, not an owner decision. Do not implement or expose a capability solely because it appears here.

## 6. Dependency-aware implementation order

1. Close AUTH-01, Gate A and Gate B for the bounded compiler subset.
2. Approve source types, numeric semantics, ownership/Drop, errors and Runtime/process lifecycle.
3. Define a minimal first-executable capability manifest; explicitly state unsupported library features.
4. Implement and test only the required Core/Runtime functions with no upward dependencies.
5. Establish String/byte-buffer and allocator contracts before general text/data APIs.
6. Establish resource handle, path, process and error contracts before OS libraries.
7. Establish generic/trait/iterator contracts before generic Collections/Algorithms.
8. Add JSON/CSV after String, value mapping, streaming, parser limits and diagnostics close.
9. Add networking and async APIs only after Task, Thread, Event Loop, cancellation and ownership contracts close.
10. Add FFI/platform providers and compatibility adapters as separately versioned capabilities.
11. Publish API stability/versioning and per-platform conformance before declaring Standard Library support.

## 7. Gate implications and guardrails

- AUTH-01 remains unresolved; no Path A/B selection is made.
- Gate A GA-01…GA-16 remains open; detailed GA-05 remains blocking.
- Gate B remains open; no source frontend/IR implementation is authorized by this audit.
- CYR-DOC-0006, 0042, 0045–0056 and related source authorities remain Unverified as recorded in the registry.
- CYR-DOC-0105/0106 remain Draft/Proposed; they do not authorize a standard library or runtime implementation.
- No String representation, collection API, error type, allocator API, filesystem/process API, JSON/CSV contract, async API or module name is approved here.
- No production code, runtime library, standard-library target or package is added by this audit.
- Preserve user-facing output policy: primary executable in `build/`; private compiler intermediates/cache in `.cyrastra/`; CMake development build remains separate.
- Do not change `main`.

## 8. Changelog

- **2026-12-23:** Added STD-01…STD-38. Audited Standard Library authority and Stage 0 implementation boundary; integrated source type/generic/ownership/error, UTF-8/String, collections, allocator, filesystem/path, process/environment, time/math, formatting/logging, JSON/CSV, networking/async, Runtime, module and bootstrap dependencies. Proposed a layered dependency model and minimal first-executable capability scope. No production code, source rule, owner decision or gate status changed.
