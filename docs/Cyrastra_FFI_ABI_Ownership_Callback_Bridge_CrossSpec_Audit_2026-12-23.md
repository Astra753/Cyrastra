# Cyrastra — FFI ABI, Ownership, Callback & Bridge Cross-Specification Audit — 2026-12-23

**Status:** Non-normative integrated audit. It records cross-specification dependencies and a proposed staging boundary; it does not approve an FFI profile, C ABI surface, C++ interoperability contract, bridge API, ownership-transfer rule, callback ABI or thread-attachment protocol.
**Branch:** develop
**Audited baseline:** e0fcc9d9df83f8507b7fe712048455c5003a75c6

## 1. Scope and provenance

Reviewed:
- `docs/Cyrastra_FFI_Platform_SDK_Integration_Audit_2026-12-20.md`;
- `docs/Cyrastra_Runtime_Concurrency_Async_GC_First_Executable_Audit_2026-12-20.md`;
- `docs/Cyrastra_Runtime_GC_Allocator_Roots_Safepoints_Architecture_Audit_2026-12-23.md`;
- `docs/Cyrastra_Concurrency_Threads_Tasks_Synchronization_Architecture_Audit_2026-12-23.md`;
- `docs/Cyrastra_Runtime_Lifecycle_Process_ABI_Bootstrap_Executable_Model_Audit_2026-12-23.md`;
- `docs/Cyrastra_Linker_ObjectModel_ArtifactMetadata_Architecture_Audit_2026-12-23.md`;
- `docs/Cyrastra_Gate_B_Integrated_TYPE_IR_ABI_SmartPassing_Evidence_Readiness_Audit_2026-12-23.md`;
- `docs/specifications/CYR-DOC-0083_Place_Model_Borrow_Checking_IR_Contract_v0.2.md`;
- `docs/specifications/CYR-DOC-0095_IR_Calling_Convention_Function_ABI_v0.2.md`;
- `docs/Cyrastra_Document_Registry.md`;
- Stage 0 symbol identity header and hand-authored LLVM IR Windows COFF ABI fixtures.

### Source/provenance constraints

The registry records:
- CYR-DOC-0013 Cross-Platform & ABI — Unverified.
- CYR-DOC-0015 FFI & Native Interoperability — Unverified.
- CYR-DOC-0019 Bridge & Foreign Language Compatibility — Unverified.
- CYR-DOC-0030 FFI Concurrency & Thread Safety — Partial / Missing.
- CYR-DOC-0032 Concurrency–FFI Integration — Unverified.
- CYR-DOC-0033 Concurrency–FFI Integration Decision Record — Partial / Missing; Proposed.
- CYR-DOC-0034 Ownership–Concurrency–Runtime–FFI Compatibility Matrix — Partial / Missing; Draft.
- CYR-DOC-0043 Runtime ABI & Internal Interface — Unverified.
- CYR-DOC-0075 Source ABI — Unverified.
- CYR-DOC-0095 v0.2 is a Draft/Proposed new edition; its historical v0.1 original is Lost — Owner Declared.

The 2026-12-20 FFI/platform audit is useful synthesis, not a normative replacement for those originals. CYR-DOC-0095 v0.2 specifies an IR ABI boundary, not the complete source FFI safety policy. CYR-DOC-0083 v0.2 specifies Place/Borrow/Drop facts but leaves runtime exceptional cleanup and async cancellation details to owning authorities. No implementation evidence for a Cyrastra FFI frontend, lowering, runtime bridge, callback manager or foreign-thread attachment was found in the reviewed Stage 0 tree.

## 2. Executive result

The architecture must distinguish:
1. Cyrastra source semantics and ownership;
2. Cyrastra internal function/runtime ABI;
3. a selected public foreign ABI profile;
4. platform ABI/object format/linker;
5. language-specific bridge adapters;
6. callback, thread and module lifecycle protocols.

A narrow C-compatible boundary is a plausible future first FFI profile, but it is not approved by this audit. C++ interoperability is not one universal ABI: name mangling, object layout, exceptions, RTTI, standard library ABI and compiler/runtime compatibility vary by toolchain and version. A Microsoft x64 calling convention alone does not provide a complete C++ ABI contract.

The first standalone Cyrastra executable need not expose public FFI at all. The compiler's own C++ Stage 0 implementation, Windows process startup and a compiler-owned Runtime implementation do not automatically require a user-visible source FFI feature. If the first language subset excludes foreign declarations and callbacks, public FFI can be staged after a correct R0/R1 executable.

## 3. ABI boundary decomposition

| Boundary | Governing contract | Current state |
|---|---|---|
| Source call semantics | Source type, ownership, effects, call/return rules | Gate A open |
| Cyrastra internal ABI | Runtime/source ABI and IR ABI mapping | Runtime/source authority unverified; Gate B open |
| Foreign function call | Explicit external ABI identity and FFI type mapping | FFI authority unverified |
| Platform ABI | Windows x64 / Microsoft x64 ABI family | First target family accepted; detailed source ABI open |
| Object/link boundary | AMD64 COFF, symbol/linker/relocation rules | Selected object fixtures only; linker unselected |
| Bridge representation | Per-language adapter and compatibility layer | Architecture scope only |
| Callback/thread boundary | Registration, attachment, roots, quiescence | Open |
| Dynamic module boundary | Loader, generation, unload, trust/isolation | Later; authorities unverified |

CYR-DOC-0095 v0.2 requires logical signatures and ABI-lowered signatures to remain distinct. It also requires a foreign call to identify the external ABI and validate supported type mappings, layout, parameter/result classification, calling-convention identity, variadic restrictions, ownership/lifetime transfer and callback/unwind behavior where applicable. These are IR-level boundary requirements; they do not supply the missing source-level FFI syntax or safety contract.

## 4. Findings

### FFI-X-01 — Source FFI authority is not recovered
CYR-DOC-0015 is Unverified. The current cross-document audit cannot determine source syntax, declaration rules, unsafe requirements, import/export model or exact FFI safety guarantees.
**Closure:** recover/authenticate the original or approve a new versioned source authority. Do not infer syntax from archive summaries or IR drafts.

### FFI-X-02 — Public FFI ABI and internal Runtime ABI are separate
CYR-DOC-0043 and 0013 remain Unverified. A source-visible foreign call ABI must not be conflated with internal Runtime helper ABI or the Windows process ABI.
**Closure:** specify independently identified ABI profiles and explicit boundary adapters. Version compatibility must be explicit.

### FFI-X-03 — Microsoft x64 target acceptance does not approve C or C++ interop
The accepted Windows x86-64 target and Microsoft x64 ABI family do not settle C data layout, source extern declarations, symbol decoration, C runtime dependencies or C++ object/exception ABI.
**Closure:** choose a bounded foreign profile and define every supported signature/type category for the exact target and toolchain. Treat C++ as a separately versioned toolchain-specific profile if ever supported.

### FFI-X-04 — C ABI is a candidate, not an accepted default
The prior FFI audit calls a C-compatible initial profile plausible, but no owner decision accepts it.
**Closure:** obtain explicit approval before source syntax, implementation targets or conformance fixtures assume a default C ABI.

### FFI-X-05 — Logical signature must remain distinct from foreign ABI-lowered signature
0095 v0.2 separates logical function signatures, call sites and ABI-lowered signatures; physical classification can introduce hidden parameters, indirect result storage or coercions.
**Closure:** retain identity/provenance from source declaration to logical signature to foreign ABI-lowered signature. Hidden parameters must never become source-visible parameters.

### FFI-X-06 — Source Type mapping is an upstream blocker
0095 classification depends on logical type, layout, target ABI, features, position and foreign/native boundary. Detailed source GA-05 and source-to-IR mapping remain open.
**Closure:** do not define FFI mappings by spelling or LLVM type alone. Close source type/layout and ABI authorities first.

### FFI-X-07 — Aggregate layout and passing are not established by scalar fixtures
Current Windows COFF smoke uses hand-authored scalar i64 LLVM IR fixtures. It does not establish Cyrastra aggregate layout, struct/union rules, field packing, alignment, by-value aggregate passing, return classification or bitfield policy.
**Closure:** define the admitted type set and layout contract, then build compiler-generated positive/negative ABI tests for each supported category.

### FFI-X-08 — Variadic calls are not approved
0095 v0.2 explicitly leaves default promotions, vararg representation and retrieval open and requires rejection when the contract cannot be proven.
**Closure:** exclude variadic foreign calls from the initial profile unless a complete per-target contract and runtime retrieval API are approved.

### FFI-X-09 — Ownership transfer must be explicit per boundary
A C pointer/value does not encode Cyrastra Owned, Borrowed, Shared, AtomicShared, Managed or Pointer semantics. The prior FFI audit requires allocator/deallocator ownership alignment.
**Closure:** define transfer modes per supported type/signature. State who allocates, who releases, which allocator domain owns the object and whether the foreign side may retain it. Unknown ownership must be rejected, not guessed.

### FFI-X-10 — Allocator identity is part of ownership compatibility
Memory allocated by one runtime/CRT/allocator cannot be assumed safely releasable by another. The Windows CRT may have distinct allocator domains across toolchains/configurations.
**Closure:** define opaque-handle, caller-buffer, paired allocate/free or explicit transfer APIs for each admitted case. Never expose a deallocator-free ownership transfer as if it were safe.

### FFI-X-11 — Borrowed pointer lifetime cannot be inferred from call duration
A foreign callee may store a pointer after return. A source borrow that is valid during the call does not automatically authorize retention.
**Closure:** require a non-retention contract for call-scoped borrows or an explicit retained-handle protocol with release and owner lifetime tracking. Add negative tests for escaping borrowed references.

### FFI-X-12 — Raw pointer provenance and aliasing require unsafe authority
0083 v0.2 treats raw pointer validity, Place identity, aliasing and borrow evidence as semantic concerns; FFI aliases are not automatically proven safe by the borrow checker.
**Closure:** specify unsafe preconditions for pointer validity, alignment, provenance, extent, mutability, aliasing and lifetime. Keep FFI boundary validation separate from compiler ownership proof.

### FFI-X-13 — Drop obligations must cross transfer boundaries exactly once
0083 v0.2 states that an initialized owned value has one active Drop obligation and Move transfers that obligation. The FFI audit does not define the complete foreign ownership transfer state machine.
**Closure:** map transfer/return/release to exactly-once destruction, including partial initialization and failed calls. Foreign code must not silently duplicate or discard Cyrastra Drop obligations.

### FFI-X-14 — Error and panic must not cross arbitrary foreign frames by assumption
0095 v0.2 leaves unwind ABI, personality and exception object representation Open. The source FFI authority and runtime error contract are Unverified.
**Closure:** choose explicit per-boundary behavior: status/result translation, opaque error handle, abort/terminate or a separately approved unwind ABI. Default must not permit an unverified language panic/exception to unwind through foreign frames.

### FFI-X-15 — C++ exceptions are not interchangeable with Cyrastra panic
Even if a future C++ bridge is supported, C++ exception runtime/personality and Cyrastra panic/Drop semantics need explicit interoperability.
**Closure:** initially prohibit C++ exceptions crossing the boundary. If later supported, specify compiler/runtime compatibility, unwind tables, object ownership, destructor execution and failure behavior.

### FFI-X-16 — Callback ABI is more than a function pointer
Callbacks need a calling convention, signature, user-data/context representation, lifetime, ownership and error policy. A closure environment cannot be exposed as an ordinary function pointer without a trampoline/context contract.
**Closure:** specify callback ABI shape and environment ownership. Use opaque registration/context handles where appropriate, but do not implement a public API before the contract is approved.

### FFI-X-17 — Callback registration needs in-flight accounting and quiescence
Unregistering a callback does not prove that no callback is currently executing or queued. Runtime shutdown and module unload can invalidate callback state.
**Closure:** define registration states, in-flight call accounting, unregister semantics, wait/quiesce operation, reentrancy and deadlock policy. A callback context may be destroyed only after quiescence is proven.

### FFI-X-18 — Reentrancy must be explicit
A foreign call can synchronously call back into Cyrastra while the original call is active. This affects locks, Runtime Context state, error propagation, stack depth and shutdown.
**Closure:** specify whether reentrancy is supported per API. Define lock and callback rules, same-thread behavior, nested runtime entry and failure handling.

### FFI-X-19 — Foreign threads must attach before entering managed Runtime code
CONC-19/20 and RTGC-23/24 leave foreign-thread attach/detach, TLS roots and callback roots unresolved. A foreign OS thread is not automatically a valid Cyrastra Runtime Thread.
**Closure:** define attach/detach protocol, Runtime Instance selection, thread context, TLS, root registration, permitted API calls and detach preconditions before allowing foreign-thread entry.

### FFI-X-20 — GC roots cannot be inferred from arbitrary native memory
RTGC-24 states that arbitrary native memory cannot safely be assumed to contain visible roots. Native callbacks and retained handles require explicit root visibility.
**Closure:** if Managed<T> crosses FFI, define stable external-root handles and retain/release lifetime. Otherwise exclude Managed<T> from the initial FFI surface and enforce the restriction.

### FFI-X-21 — Async/Task values must not cross FFI without a separate ABI
Task, Future, Pin, cancellation, scheduler ownership and Task root lifetime remain open. A native future/promise is not automatically a Cyrastra Task.
**Closure:** exclude async FFI from the initial profile. Later define explicit adapters, cancellation direction, completion ownership, executor affinity, thread migration and Drop behavior.

### FFI-X-22 — Callback cancellation and Task cancellation are different
Cancelling a Cyrastra Task does not prove a native callback or OS operation has stopped. Callback unregister/quiescence must account for already-running and queued work.
**Closure:** keep native operation cancellation, callback deregistration and Task cancellation as separate states with explicit synchronization and cleanup.

### FFI-X-23 — Native function pointers become invalid after module unload
The prior FFI audit identifies module generations and stale native function pointers. No loader implementation or module lifecycle authority is verified.
**Closure:** defer dynamic library/plugin callbacks until module generation and unload quiescence contracts exist. Reject stale handles rather than reusing addresses.

### FFI-X-24 — In-process native plugins are not sandboxed
The prior audit correctly distinguishes native in-process loading from WASM or out-of-process isolation. A plugin API is not a security boundary.
**Closure:** do not describe native plugins as isolated. Untrusted extension code requires a separate process or a defined sandbox/capability boundary and trust policy.

### FFI-X-25 — Bridge strategies are different products
Native Binding, Source Translation and Compatibility Runtime have different compilation, distribution, runtime and ownership requirements. They are not three names for one FFI mechanism.
**Closure:** stage each separately. Start with a narrow native ABI boundary only if approved; do not imply Python/Rust/Java/C#/JavaScript interoperability follows automatically.

### FFI-X-26 — Source Translation has its own semantic/versioning burden
Translating source code from another language requires rules for syntax, types, exceptions, memory model, standard library and runtime behavior; it is not equivalent to linking a native library.
**Closure:** treat each source translator as a separate language implementation with compatibility tests and explicit unsupported-feature diagnostics.

### FFI-X-27 — Compatibility Runtime creates dependency and licensing/provenance obligations
A compatibility runtime may bundle or depend on foreign runtime components, ABI versions and system libraries.
**Closure:** define distribution, dependency, version and security update ownership before promising compatibility-runtime support.

### FFI-X-28 — Symbol naming and visibility are not defined by the FFI audit
The linker audit records source mangling, public linkage, import/export and collision policy as open. FFI needs stable external names and exact visibility.
**Closure:** source declarations, compiler Symbol IDs and object linkage names must map through explicit stable rules. Do not export generic internal mangled symbols as a public ABI accidentally.

### FFI-X-29 — C headers and generated bindings need a canonical contract
A native library consumer needs stable declarations, calling convention annotations, type mappings, ownership documentation and versioning. No header/binding generator exists.
**Closure:** define canonical API metadata and generated-header policy only after the foreign ABI is approved. Generated headers must not become an independent semantic authority.

### FFI-X-30 — ABI version compatibility must be explicit
A matching architecture or symbol name does not prove compatible type layout, calling convention, runtime helper contract or ownership semantics.
**Closure:** define ABI profile/version identity and reject incompatible artifacts at link/load boundary. Distinguish source compatibility, binary ABI compatibility and Runtime ABI compatibility.

### FFI-X-31 — Platform SDK and system library availability are separate from language FFI support
Windows API bindings require SDK headers/import libraries and deployment baseline, but SDK availability does not create source bindings or safe ownership wrappers.
**Closure:** keep platform provider generation and user FFI declarations separate. Pin SDK/sysroot identity and test exact import libraries only when a specific API binding is admitted.

### FFI-X-32 — First executable can be built without public FFI
The R0/R1 plan allows a compiler-owned Runtime/startup implementation and a minimal source subset. No user-visible extern declarations, callbacks or plugin ABI are necessary to prove a first standalone EXE.
**Closure:** do not make the entire FFI design a blocker for the first executable. Explicitly exclude foreign declarations and callbacks from the first source capability manifest unless an owner decision requires them.

### FFI-X-33 — Minimal C FFI can be a later vertical slice, not a prerequisite for all bridges
A narrow scalar/pointer C-compatible boundary could be a useful later test of source ABI, linker, ownership and runtime contracts, but it must not be treated as an approved default or generalized to C++.
**Closure:** after R0/R1 and source ABI approval, obtain owner decision for a bounded C profile; begin with explicitly enumerated scalar signatures and opaque handles if supported by the source type system.

### FFI-X-34 — No FFI implementation or conformance suite exists
Stage 0 currently provides generic compiler infrastructure and LLVM hand-authored object smoke tests. It does not compile Cyrastra foreign declarations, generate bindings, invoke foreign functions or exercise callbacks.
**Closure:** create FFI conformance only after source syntax, ABI, ownership, error and runtime contracts are approved. Include positive and negative cross-compiler tests and run them on the exact target toolchain.

## 5. Proposed staging boundary (non-normative)

| Stage | Candidate scope | Explicit exclusions | Entry condition |
|---|---|---|---|
| F0 — No public FFI | First standalone EXE; compiler-owned startup/runtime | User extern syntax, callbacks, foreign threads, plugins | R0/R1 and source subset authority |
| F1 — Narrow native calls | One explicitly approved foreign ABI profile; only enumerated types/signatures | Variadics, callbacks, aggregates unless separately proven, async, exceptions | Source/IR ABI and FFI source authority |
| F2 — Ownership-aware handles | Opaque handles, explicit retain/release or transfer, allocator-domain policy | Implicit borrowed-pointer retention | F1 plus ownership/allocator contract |
| F3 — Callbacks | Explicit callback ABI, registration tokens, in-flight accounting, quiescence | Unrestricted closures/function pointers | Runtime/thread lifecycle and callback authority |
| F4 — Foreign threads | Attach/detach, TLS and roots | Entry into managed runtime while unattached | F3 plus concurrency/GC contracts |
| F5 — Language bridges | Separate C++, Rust, Python, Java, C#, JavaScript adapters | Claiming universal ABI compatibility | Per-language bridge authority and tests |
| F6 — Modules/plugins | Loader generations, unload, trust/isolation | Treating in-process native code as sandboxed | Loader/module/plugin authorities |

This table is a sequencing proposal only. It does not select a C ABI, API syntax, type set or implementation target.

## 6. Required conformance matrix

| Area | Positive evidence | Negative evidence |
|---|---|---|
| ABI identity | Correct exact profile and caller/callee agreement | Mismatched convention/version rejected |
| Scalar mapping | Width, signedness, extension and return match | Unsupported or ambiguous type rejected |
| Aggregates | Layout/alignment/pass/return verified per type | Unsupported layout/pass rejected |
| Ownership | Exactly-once transfer and deallocation | Double release, wrong allocator and escaped borrow rejected |
| Pointer safety | Validity/alignment/provenance/extent obligations documented | Invalid/unaligned/expired pointer preconditions diagnosed or remain unsafe contract |
| Error boundary | Defined status/handle translation | Panic/exception cannot silently unwind through unsupported foreign frames |
| Callback | Registration, invocation and unregister after quiescence | Use-after-unregister, stale token and wrong-thread entry rejected |
| Reentrancy | Documented nested-call behavior | Unsupported nested entry rejected or safely diagnosed |
| Foreign threads | Attach, call, detach, TLS/root lifecycle | Managed entry without attachment rejected |
| GC handles | External roots retained/released if Managed values admitted | Unregistered native root is not assumed visible |
| Async | Explicit adapter semantics if admitted | Unapproved Task/Future crossing rejected |
| Module lifecycle | Generation and unload quiescence if modules admitted | Stale function/module handle rejected |
| Bridge compatibility | Per-language/compiler/runtime matrix | Unsupported version/runtime combinations rejected |

## 7. Dependency-aware order

1. Close AUTH-01, Gate A and Gate B; detailed GA-05 source Type/ABI remains upstream.
2. Recover or approve source FFI, public ABI and Runtime ABI authorities (0015, 0013, 0043, 0075) with provenance preserved.
3. Define source-level foreign declarations, unsafe boundary and supported type set.
4. Define source type/layout mapping and foreign ABI classification for the exact target.
5. Define ownership transfer, allocator identity, error/panic policy and generated symbol/linkage mapping.
6. Implement and test a narrow direct-call path only if approved; do not add callbacks as a side effect.
7. Add opaque handles/retention only after ownership and allocator rules close.
8. Add callbacks only after registration/quiescence/reentrancy and runtime lifecycle close.
9. Add foreign-thread entry only after Thread Context, TLS and GC root lifecycle close.
10. Add each language bridge and dynamic module system as separate capability gates.

## 8. Gate implications and guardrails

- AUTH-01 remains unresolved; no Path A/B selection is made.
- Gate A GA-01…GA-16 remains open; detailed GA-05 remains blocking.
- Gate B remains open; 0095 v0.2 is Draft/Proposed, not an approved source ABI.
- CYR-DOC-0013/0015/0019/0030/0032/0043/0075 remain Unverified or Partial/Missing as recorded in the registry.
- Windows x86-64 / Microsoft x64 ABI family is the accepted first target family; it does not approve a C or C++ FFI profile.
- No source FFI syntax, C ABI, C++ ABI, pointer contract, callback ABI, thread attachment, error mapping or bridge API is approved here.
- No FFI implementation, bridge runtime, binding generator or callback manager is added by this audit.
- Full bridge support remains later than the first executable unless explicitly reprioritized by the owner.
- Do not change `main`.

## 9. Changelog

- **2026-12-23:** Added FFI-X-01…FFI-X-34. Integrated source/IR ABI, ownership/Drop, allocator, pointer, error/panic, callback, reentrancy, foreign-thread, GC-root, async, module, linker and bridge dependencies. Proposed a non-normative F0–F6 staging model. No production code, source rule, owner decision or gate status changed.
