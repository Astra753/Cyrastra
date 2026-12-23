# Cyrastra — Runtime Lifecycle, Process ABI, Bootstrap & Executable Model Audit — 2026-12-23

**Status:** Non-normative architecture/readiness audit. No source-level `main` signature, process-entry ABI, startup object, Runtime ABI, panic/unwind policy, global initialization order or executable-linker choice is approved by this document.
**Branch:** develop
**Audited baseline:** 34841a70f08d3c89438d4afe4a65595a2f5edcd9

## 1. Scope and evidence limits

Reviewed:
- `docs/Cyrastra_Runtime_Concurrency_Async_GC_First_Executable_Audit_2026-12-20.md`, especially minimum first executable, runtime lifecycle and staged R0/R1 programme;
- `docs/Cyrastra_Toolchain_Linker_Artifacts_Release_Pipeline_Audit_2026-12-20.md`, especially linker/object pipeline, artifact metadata, loader, first executable boundary and process startup references;
- `docs/ADR_First_Compiler_Target_Windows_x86_64.md`;
- `docs/Proposed_Windows_x86_64_Toolchain_Profile.md`;
- `docs/Windows_x86_64_COFF_Conformance_Plan.md`;
- `docs/Cyrastra_BuildCache_Orchestration_Reproducibility_Toolchain_SDK_Audit_2026-12-23.md`;
- `docs/Cyrastra_Runtime_GC_Allocator_Roots_Safepoints_Architecture_Audit_2026-12-23.md`;
- `docs/Cyrastra_Concurrency_Threads_Tasks_Synchronization_Architecture_Audit_2026-12-23.md`;
- `src/driver/main.cpp`, Windows COFF LLVM IR fixtures/harness and Stage 0 workflow;
- `docs/Cyrastra_Document_Registry.md`.

**Source limitation:** CYR-DOC-0098 Executable Format, Runtime Bootstrap & Program Startup is Unverified in the registry and its independent original specification file was not found in the inspected tree. CYR-DOC-0097 Linker, Symbol Resolution & Binary Linking and CYR-DOC-0099 Artifact Metadata are also Unverified; 0100 Runtime Loader and 0101 Module System are Unverified. Existing archive summaries and audits provide useful scope descriptions but are not authenticated normative clauses. The first-runtime audit is a proposed staging/readiness document, not a replacement for these authorities.

The accepted target ADR selects Windows x86-64, `x86_64-pc-windows-msvc`, AMD64 COFF and Microsoft x64 ABI family for the first target. It explicitly does not decide the linker, SDK, deployment baseline, runtime, process entry point or distribution model. The candidate LLVM/MSVC/SDK toolchain remains Draft/Proposed.

## 2. Executive result

The repository has a defined first target family and verified object-level COFF smoke fixtures, but it does not yet have a Cyrastra source-to-object compiler, executable linker path, process startup object, Cyrastra Runtime ABI, generated-program entry point, runtime bootstrap or runnable Cyrastra executable.

The existing `src/driver/main.cpp` is the C++ Stage 0 compiler driver's host-process entry point. It implements `--help`, `--version` and invalid-argument handling. It is not the `main` function of a compiled Cyrastra program and does not establish Cyrastra's process ABI.

The hand-authored LLVM IR COFF fixtures demonstrate selected LLVM/COFF properties (AMD64 object identity, calls, argument lowering, symbols, sections and relocations). They do not demonstrate linking or running an executable, nor any Cyrastra source-level ABI or startup semantics.

A first executable is achievable as a narrow R0/R1 milestone without Scheduler, async I/O, Managed GC, plugins or multi-instance hosting, provided the approved source subset excludes those capabilities. R0/R1 still needs a precise process/Runtime ABI, startup and failure lifecycle, deterministic cleanup, one selected linker/runtime dependency set and executable acceptance tests.

## 3. Current evidence versus missing implementation

| Layer | Repository evidence | What it does not prove |
|---|---|---|
| First target family | Accepted Windows x86-64 / MSVC ABI family ADR | Fully pinned toolchain or deployment baseline |
| LLVM object generation | Hand-authored IR COFF fixtures and LLVM 23.1.7 CI | Cyrastra IR lowering or source compilation |
| COFF ABI fixtures | Calls, 5/6 arguments, stack arguments, external symbols, globals and relocations | Full source ABI classification or all ABI edge cases |
| Stage 0 C++ driver | Help/version/argument validation | Cyrastra application entry point |
| Runtime | Architecture/readiness proposals | Implemented runtime library or bootstrap |
| Linker | Candidate comparison plan | Selected linker or linked Cyrastra executable |
| Startup | Archive summaries and lifecycle proposal | CRT/startup object, global initialization or shutdown implementation |
| Artifact metadata | Identity-chain proposal | Accepted schema, writer, reader or validator |
| Build system | CMake Stage 0 infrastructure | User-facing Cyrastra project build and executable publication |

## 4. Findings

### EXE-01 — Executable/startup authority is not recovered
CYR-DOC-0098 is Unverified and no independent original specification was found. The archive summary identifies process entry, Runtime bootstrap, main, global/TLS initialization and shutdown but does not supply an authenticated normative contract.
**Closure:** recover/authenticate the original or obtain explicit owner approval for a new versioned authority. Preserve the current v0.2/new-edition provenance distinction.

### EXE-02 — Linker and artifact authorities are also unverified
CYR-DOC-0097 and 0099 are Unverified; 0100/0101 are unverified loader/module domains. The current toolchain proposal leaves linker selection open.
**Closure:** establish source/owner authority and versioned contracts for object compatibility, symbol resolution, relocations, link modes, artifact metadata and loader boundaries before treating the executable pipeline as specified.

### EXE-03 — Stage 0 driver main is not Cyrastra program main
The C++ `main(int,char**)` in `src/driver/main.cpp` belongs to the compiler executable. It only exposes help/version and argument errors. Its signature, CRT invocation and return value are C++ host behavior.
**Closure:** retain the distinction between compiler-driver entry, platform process entry, runtime bootstrap entry and Cyrastra source-level main. Do not copy the Stage 0 driver signature into source-language rules by analogy.

### EXE-04 — Platform entry and language main need separate contracts
On Windows the PE loader/OS startup path and selected CRT or custom entry path are not the same thing as a Cyrastra source function. The exact startup object and linker entry symbol are unselected.
**Closure:** specify the platform entry symbol/object, who initializes required CRT facilities, how the runtime bootstrap is called, how source main is invoked, and how its result maps to process exit.

### EXE-05 — Runtime ABI and Microsoft x64 process ABI are distinct
The accepted target ADR selects the Microsoft x64 ABI family for the target, but this does not define Cyrastra's internal Runtime ABI, source function ABI, C FFI ABI, startup ABI or runtime helper calling contracts.
**Closure:** define each boundary independently, including calling convention, parameter/result lowering, preserved registers, stack alignment/shadow space, unwind requirements, symbol/linkage policy and version compatibility. Do not infer source ABI from hand-authored LLVM fixtures alone.

### EXE-06 — Startup sequence is a dependency graph, not yet a normative fixed list
The lifecycle proposal sketches Platform Entry → Runtime Bootstrap → Runtime Context/services → Application Context → source main → shutdown. It explicitly labels this as a dependency outline, not an approved exact sequence.
**Closure:** define mandatory and optional services for R0/R1, initialization dependencies, successful-initialization tracking and reverse/dependency-ordered rollback. Keep Thread Context, Scheduler, Event Loop and GC out of R0/R1 unless the initial profile admits them.

### EXE-07 — Minimal Runtime Context may be optional for a truly minimal subset
The first-runtime audit allows an explicit decision that some Runtime Context is unnecessary. The exact first-subset services are not fixed.
**Closure:** list each R0/R1 service, its owner, lifetime, failure behavior and whether it is mandatory. Avoid creating a broad Runtime Context merely as an empty abstraction.

### EXE-08 — Global and static initialization semantics are absent
No accepted source contract defines constant/static initialization, dynamic initializers, initialization order across translation units/modules, dependency cycles, reentrancy, failure rollback or destruction order.
**Closure:** for the first executable, prefer a bounded policy that avoids unsupported dynamic initialization unless it is required. If admitted, define deterministic ordering and failure semantics before lowering/linking.

### EXE-09 — TLS is conditional and not part of the minimal sequential path by default
TLS requires thread lifecycle, initialization/destruction, foreign-thread attachment and GC-root coordination. Those contracts remain open.
**Closure:** exclude TLS from R0/R1 unless explicitly needed. If included, define per-thread initialization, destructor order, access before/after attachment and thread teardown.

### EXE-10 — Command-line and environment representation is unspecified
No accepted source/runtime contract defines argc/argv encoding, Unicode policy, environment enumeration, lifetime, mutability, malformed input handling or platform-specific normalization.
**Closure:** define a platform-neutral source-level representation and Windows adapter behavior, including UTF-16 to source-string conversion, embedded NUL constraints, ownership and lifetime. Do not assume C `char**` is the Cyrastra source API.

### EXE-11 — Process exit semantics and return type are unresolved
The source-level main return type, optional no-return main, default exit status, integer width/sign, conversion/range behavior and explicit process-exit API are not approved.
**Closure:** choose a minimal source contract and specify mapping to Windows process exit status, including normal return and startup/runtime failure. Keep source return semantics separate from OS ABI details.

### EXE-12 — Panic, error, abort and unwind policy is not closed
The runtime audits require a panic/error-to-process-exit policy, but no accepted contract defines panic strategy, unwind support, catch boundaries, stack unwinding ABI, destructor behavior or foreign-boundary restrictions.
**Closure:** choose the initial failure model explicitly. If R0/R1 does not support unwinding, define abort/termination semantics and ensure cleanup guarantees are not overstated. If unwinding is supported, specify unwind metadata, ABI compatibility and Drop behavior across every exit path.

### EXE-13 — Cleanup guarantees need path-specific proof
Normal return, explicit error, panic, startup failure, cleanup failure and forced OS termination are not equivalent. The lifecycle proposal says forced termination cannot promise language-level cleanup.
**Closure:** publish a failure-path matrix showing which initialized resources are cleaned, which Drop obligations execute, what happens when cleanup itself fails and which termination paths make no cleanup guarantee.

### EXE-14 — Shutdown order depends on admitted capabilities
For R0/R1, shutdown can be small. Tasks, callbacks, external I/O, threads, TLS and GC introduce additional quiescence dependencies later.
**Closure:** specify an R0/R1 shutdown state machine first; extend it only when each capability is admitted. Stop new work before releasing services; never destroy a service while an admitted user can still access it.

### EXE-15 — Runtime startup failure needs transactional rollback
A partially initialized runtime cannot run the full normal shutdown path. Cleanup must apply only to successfully initialized components in a defined dependency/reverse order.
**Closure:** define initialization state tracking, rollback order, idempotency, cleanup failure policy and emergency behavior when diagnostic/allocation facilities are unavailable.

### EXE-16 — Static vs dynamic runtime linkage is undecided
The linker audit permits deferring dynamic linking if the first delivery is statically linked with a clear runtime/platform dependency contract. The exact Runtime library packaging and CRT dependency are open.
**Closure:** choose a single minimal delivery model for the first executable, document imported system components and runtime library dependencies, and test the actual final binary. Do not promise static independence from Windows system DLLs.

### EXE-17 — Linker choice remains open
The Windows toolchain proposal compares `lld-link` and MSVC `link.exe` but has not selected either. The COFF fixtures only exercise LLVM object emission/inspection.
**Closure:** run identical compiler-produced objects through both candidates once a real startup/runtime fixture exists. Compare symbol resolution, relocations, libraries, imports, debug output, diagnostics and run behavior. Select based on evidence, not preference alone.

### EXE-18 — COFF object acceptance is not executable acceptance
The current COFF conformance plan separates P1-01 object emission from P1-03 executable linking. It explicitly says the link-and-run test belongs only after linker, SDK, Runtime and process-entry contracts are selected.
**Closure:** retain separate milestone gates. Do not mark the first executable complete on the basis of P1-01.

### EXE-19 — Windows SDK and deployment baseline remain separate
Candidate SDK 10.0.26100.9457 and MSVC 14.52.37029 are proposed, not accepted. The minimum Windows deployment baseline is separately open and cannot be inferred from SDK or CI runner.
**Closure:** approve exact SDK/toolset provisioning and independently decide supported OS baseline and required API imports.

### EXE-20 — Runtime helper symbols and startup object identity are unspecified
Compiler-generated calls to allocation, Drop, panic, diagnostics or initialization helpers need stable symbols and matching runtime implementations. No runtime object/library or symbol manifest exists.
**Closure:** define the smallest R0/R1 helper ABI and version identity, symbol visibility, link dependencies and missing-helper diagnostics. Only add helpers actually required by the approved subset.

### EXE-21 — Artifact metadata schema is not implemented
Archive summaries propose target, ABI, dependencies, Build ID and integrity metadata, but schema/versioning/canonicalization/rejection policy is unverified.
**Closure:** define minimal target/ABI/runtime requirements sufficient to reject incompatible artifacts; tie metadata to exact output bytes and toolchain/source identity. Keep signing and trust root as later explicit decisions.

### EXE-22 — Debug information and sidecar association are not closed
The linker audit identifies debug info and sidecar association as required concerns but no accepted policy is available for PDB, source paths, split debug data or reproducible path mapping.
**Closure:** decide whether debug info is required for the first executable; if so, test the chosen linker/debug format and bind sidecars to the exact artifact identity. Do not block a minimal prototype on an unneeded release-grade debug pipeline.

### EXE-23 — Output publication must be atomic and separate from cache commit
The build/cache audit notes that a task can succeed while the overall build is cancelled or superseded. A partially linked executable must not appear as a successful output.
**Closure:** link to a staging path, validate the artifact, then atomically publish to `build/`. Keep compiler-private state under `.cyrastra/`; do not scatter intermediate files in source directories. Cache publication is a separate transaction.

### EXE-24 — Reproducibility claims require controlled repeated executable builds
The current CI records tool versions and verifies LLVM archive SHA-256/attestation, but runner image/MSVC/SDK remain mutable or proposed. No Cyrastra executable is built.
**Closure:** after the first real executable path works, define byte-identical vs normalized equivalence, pin or record all effective inputs and compare repeated clean builds. Archive digest/provenance is not proof of compiler correctness or reproducible executable output.

### EXE-25 — Runtime loader and module lifecycle are later capabilities
Dynamic module discovery, load/unload, hot reload, generation identity, active-call quiescence, callbacks, Tasks, roots and Drop obligations are not required for one static executable.
**Closure:** keep loader/plugin/hot-reload work out of R0/R1. Add separate gates when dynamic modules are admitted.

### EXE-26 — First executable capability profile must be explicit and enforced
R0/R1 can defer GC, concurrency, async, FFI callbacks, plugins and multi-instance hosting only if the language front end rejects unsupported constructs and the runtime/linker do not silently accept unresolved helpers.
**Closure:** publish a source-feature capability manifest and negative tests. The manifest must match parser/type checker/lowering/runtime/linker support.

### EXE-27 — Bootstrap compiler stages are not process runtime stages
CYR-DOC-0105 describes Stage 0/1/2 compiler bootstrap. Runtime/process bootstrap is a separate contract owned by startup/runtime authorities. The same word “bootstrap” refers to different graphs.
**Closure:** preserve separate terminology and provenance: compiler bootstrap builds the compiler; process bootstrap starts a generated Cyrastra program.

### EXE-28 — No end-to-end executable conformance suite exists
Existing Stage 0 CI verifies the C++ compiler infrastructure; Windows COFF CI verifies selected hand-authored LLVM IR objects. Neither invokes a generated Cyrastra executable.
**Closure:** after the source-to-object pipeline exists, add end-to-end tests for hello/return value, args/env if supported, startup failure, normal exit, runtime error, cleanup order, malformed object rejection and linker negative cases. Preserve toolchain and artifact evidence.

## 5. R0/R1 minimal executable acceptance proposal

This is a non-normative test plan, not an owner-approved feature set.

| ID | Test | Required evidence |
|---|---|---|
| EXE-T01 | Build a minimal source program | Source → approved frontend/IR → AMD64 COFF object |
| EXE-T02 | Link the program | Selected linker resolves startup/runtime/system dependencies |
| EXE-T03 | Run and return normally | Process starts, invokes source main, exits with defined status |
| EXE-T04 | Argument handling (if admitted) | Unicode/encoding, count, order and lifetime are deterministic |
| EXE-T05 | Startup initialization failure | Only successfully initialized components are rolled back |
| EXE-T06 | Runtime error/panic | Defined failure boundary and process status; no unsupported unwind promise |
| EXE-T07 | Drop/cleanup (if admitted) | Exactly-once cleanup on every supported terminal path |
| EXE-T08 | Cleanup failure | Defined policy; no recursive/unbounded cleanup |
| EXE-T09 | Incompatible target/runtime artifact | Rejected before execution with attributable diagnostic |
| EXE-T10 | Repeated clean build | Declared reproducibility/equivalence level verified |
| EXE-T11 | Artifact publication | No partial/stale output published; final artifact appears in `build/` |
| EXE-T12 | Unsupported feature | Frontend rejects feature outside R0/R1 manifest |

## 6. Dependency-aware sequence

1. Close AUTH-01 and Gate A source authority decisions; detailed GA-05 and Gate B remain upstream blockers for frontend/IR.
2. Approve bounded first source capability profile, including explicit exclusion of Managed<T>, Task/Thread/async, FFI callbacks, dynamic modules and unsupported global initialization if chosen.
3. Recover or approve new versioned source/runtime/process/ABI authorities: 0098, runtime lifecycle, required ABI, linker and artifact metadata.
4. Define R0/R1 process entry, source main, Runtime helper ABI, startup/shutdown/failure state machines.
5. Pin target toolchain/linker/SDK/deployment inputs for the executable milestone.
6. Implement approved source-to-object lowering and object conformance.
7. Implement startup/runtime objects and final linker path.
8. Add end-to-end executable and failure-path tests.
9. Add atomic output publication and minimal target/ABI artifact metadata.
10. Only after a correct clean executable, add incremental reuse and reproducibility claims.

## 7. Gate implications and guardrails

- AUTH-01 remains unresolved; no Path A/B selection is made.
- Gate A GA-01…GA-16 remains open.
- Detailed GA-05 source Type/ABI contract remains open/blocking.
- Gate B remains open.
- Windows x86-64 / Microsoft x64 ABI family is accepted as the first target; exact linker, SDK, MSVC, deployment baseline and runtime remain open/proposed.
- CYR-DOC-0097/0098/0099/0100/0101 source authorities remain Unverified.
- No source `main` signature, startup entry, CRT choice, runtime helper ABI, panic/unwind policy, global initialization order, linker choice or artifact metadata schema is approved here.
- No executable pipeline, Runtime library, startup object or placeholder runtime target is implemented by this audit.
- Preserve user-facing output policy: primary executable in `build/`, private compiler/cache artifacts in `.cyrastra/`; CMake development build remains a separate internal tree.
- Do not infer Cyrastra semantics from C++, LLVM IR fixtures or another language.
- Do not change `main`.

## 8. Changelog

- **2026-12-23:** Added EXE-01…EXE-28. Distinguished Stage 0 C++ driver entry, platform process entry, Runtime bootstrap and source-level main; audited Windows x64 object evidence vs missing executable pipeline; consolidated R0/R1 ABI, lifecycle, startup failure, cleanup, linker, metadata and end-to-end acceptance gaps. No production code, source rule, owner decision or gate status changed.
