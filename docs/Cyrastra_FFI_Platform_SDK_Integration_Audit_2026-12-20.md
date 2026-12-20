# Cyrastra — FFI, Platform & SDK Integration Audit

**Date:** 2026-12-20  
**Status:** Audit working document; not a normative specification or an approved architecture decision.

## 1. Evidence and limits

Reviewed:
- `docs/Cyrastra_Final_Documents.md`: project summaries, ownership/concurrency integration material, and archive sections on startup, binary metadata and runtime loading.
- `docs/Cyrastra_Document_Registry.md`.
- `docs/Cyrastra_Source_Verification_Matrix.md`.
- Available related recovery/audit documents and the integrated dependency map.

The registry marks the original records below Unverified or Partial / Missing. The master archive contains summaries and some integration material, but that does not prove that independent full original specifications are available. No implementation or passing conformance evidence is established by these sources.

## 2. Source inventory

| Canonical ID | Original record | Registry / matrix status | Evidence limit |
|---|---|---|---|
| 0013 | Cross-Platform & ABI | Unverified | Registry/archive summary; independent full original not confirmed |
| 0015 | FFI & Native Interoperability | Unverified | Registry/archive summary; independent full original not confirmed |
| 0019 | Bridge & Foreign Language Compatibility | Unverified | Registry/archive summary; independent full original not confirmed |
| 0020 | Plugin System | Unverified | Registry/archive summary; independent full original not confirmed |
| 0030 | FFI Concurrency & Thread Safety | Partial / Missing | Full text not confirmed |
| 0032 | Concurrency–FFI Integration | Unverified | Registry/archive summary; independent full original not confirmed |
| 0033 | Concurrency–FFI Integration Decision Record | Partial / Missing | Proposed decision record; not accepted |
| 0034 | Ownership–Concurrency–Runtime–FFI Compatibility Matrix | Partial / Missing | Draft matrix; not a complete verified contract |
| 0043 | Runtime ABI & Internal Interface | Unverified | Registry/archive summary; independent full original not confirmed |
| 0058 | Application Hosting & Multi-Instance Runtime | Unverified | Registry/archive summary; independent full original not confirmed |
| 0066 | Compiler Toolchain Management | Unverified | Registry/archive summary; independent full original not confirmed |
| 0067 | SDK & Platform Toolchain Integration | Unverified | Registry/archive summary; independent full original not confirmed |
| 0068 | Platform Capabilities & Feature Detection | Unverified | Registry/archive summary; independent full original not confirmed |
| 0069 | Hardware Abstraction Layer | Unverified | Registry/archive summary; independent full original not confirmed |
| 0061 / 0062 | Dynamic Loading / Hot Reload | Unverified | Registry/archive summaries; detailed lifecycle content is present in archive sections 43 and related material, but independent originals remain unverified |

## 3. Source-supported baseline

The archive-level architecture states:
- Internal Cyrastra ABI and public FFI ABI are separate.
- ABI concerns include calling convention, layout, value representation, name mangling, Drop Glue, error/panic/async ABI and platform providers.
- Bridge approaches include Native Binding, Source Translation and Compatibility Runtime; named target ecosystems include C/C++, Python, Rust, Java, C#, and JavaScript.
- Plugin runtime classes include Native, Wasm and Out-of-Process; a native in-process plugin is not automatically isolated.
- Runtime concurrency separates Task and Thread; it lists ThreadPool, Work Stealing, Async/Blocking/Local Executors, cancellation, structured concurrency, Send/Sync, atomics and synchronization primitives.
- Platform targets listed are Windows, Linux, macOS, Android, iOS and WebAssembly; x86-64/ARM64 are listed, with RISC-V as a possible later target.
- Capability detection is described across CPU/SIMD/atomics/OS/graphics/audio/network/storage.
- HAL scope lists CPU, Memory, Timer, Atomic, Device, Graphics, Audio, Storage, Power and Platform.
- SDK/platform integration summary names SDK, sysroot, headers, system libraries, platform providers and cross-compilation.
- Toolchain management summary names discovery, installation, version resolution, LLVM/linker/SDK management.

These are documented scope statements and proposals, not evidence that target support, SDK integration, FFI bridges or plugin isolation have been implemented.

## 4. FFI boundary map

### 4.1 ABI layers

The audit must keep these layers distinct:
1. Source-language semantic types and ownership.
2. Cyrastra internal function/runtime ABI.
3. Public foreign ABI profile (initially a separately selected C-compatible profile is a plausible bounded target, not an accepted decision here).
4. Platform object format, linker and system calling conventions.
5. Bridge-specific representation and lifetime adapters.

A C ABI does not carry Cyrastra ownership semantics automatically. The archive explicitly requires bridge mapping for ownership/lifetime and an explicit transfer contract for Owned values with allocator/deallocator ownership alignment.

### 4.2 Required FFI contracts

The available ownership material supports these obligations:
- Owned transfer across FFI must explicitly define transfer and allocator/deallocator responsibility.
- Borrowed values must not outlive their guaranteed owner lifetime.
- A callback retaining a Cyrastra reference requires an explicit registration lifetime and safe unregister/quiescence contract.
- Raw pointer validity, alignment, provenance and lifetime belong to an unsafe contract.
- FFI aliases are not automatically proven safe by the borrow checker.
- Errors/panics must have an explicit boundary; they cannot be assumed to cross arbitrary foreign frames transparently.
- Async state, Pin, lifetime and Drop facts must reach the Runtime ABI where relevant.

### 4.3 External threads and callbacks

The archive summaries identify external threads, RuntimeContext, FFI ownership, callbacks, synchronization, scheduler and errors as part of the Concurrency–FFI integration. The missing/partial FFI concurrency record means the following remain unresolved:
- how a foreign thread attaches to a Runtime Instance;
- whether attachment is scoped, persistent or callback-driven;
- how thread-local state and GC roots are registered;
- which operations are legal while attached/detached;
- how callbacks retain handles and establish quiescence;
- how exceptions, panic and errors are translated at the boundary;
- what happens when callbacks race with cancellation, shutdown or module unload.

## 5. Plugin, loader and isolation

Archive sections 43.9–43.12 state:
- ModuleHandle contains module identity and generation.
- Native function pointers become invalid after unload.
- FFI validation covers calling convention, signature, ownership transfer, error boundary and lifetime.
- Plugin Manager owns manifest/API policy; Runtime Loader owns binary lifecycle.
- Hot reload requires generations, quiescence, migration contract and rollback; incompatible objects are not automatically migrated.
- WASM imports/exports and memory limits require explicit validation.
- An in-process native module is not a sandbox; untrusted code requires sandboxing or a separate process with IPC/capability boundaries.
- Registry updates, concurrent load, state transitions and unload require synchronization.

This establishes important documented requirements but not a selected sandbox design, permission model, signing/trust policy, WASM host ABI, process IPC protocol or unload algorithm.

## 6. Platform and SDK dependency chain

`Target Profile → Toolchain Version → SDK / Sysroot → Headers & System Libraries → ABI / Object Format → Linker → Artifact Metadata → Runtime Provider`

Capability detection is a separate runtime/build concern:
- compile-time target features and runtime-detected capabilities must not be conflated;
- optional capabilities need a defined fallback or explicit unsupported result;
- CPU/SIMD/atomic feature assumptions must match the selected target and deployment baseline;
- graphics/audio/network/storage capabilities need provider-specific availability and permission semantics;
- HAL abstractions must not promise identical hardware behavior across platforms without a capability contract.

The sources do not select a canonical target triple, minimum OS versions, SDK versions, deployment baselines, cross-compilation host matrix, capability fallback policy or HAL stability guarantees.

## 7. Cross-document dependency findings

| ID | Finding | Dependencies | Priority |
|---|---|---|---|
| FFI-AUD-01 | Public FFI ABI and internal Runtime ABI need a single explicit layering and version compatibility contract. | 0043, 0013, 0015, 0075, 0095 | P0 |
| FFI-AUD-02 | Owned/borrowed/Managed/Shared/Pointer transfer and allocator-domain ownership are not fully specified at foreign boundaries. | 0027, 0050, 0048, 0015 | P0 |
| FFI-AUD-03 | Callback retention, unregister and quiescence must be reconciled with Drop, cancellation, shutdown and unload. | 0032–0034, 0041, 0061, 0062 | P0 |
| FFI-AUD-04 | Foreign-thread Runtime attachment, TLS, roots and synchronization lack a complete verified contract. | 0030, 0032–0035, 0041, 0058 | P0 |
| FFI-AUD-05 | Error/panic translation and async boundary rules need an explicit per-ABI policy. | 0008, 0015, 0043, 0075, 0095 | P0 |
| FFI-AUD-06 | Generic, trait-object and dynamic-value export needs a constrained public ABI/bridge policy. | 0025, 0102–0104, 0075, 0019 | P1 |
| FFI-AUD-07 | Bridge model must distinguish native binding, source translation and compatibility runtime, including ownership and versioning. | 0019, 0015, 0063, 0065 | P1 |
| FFI-AUD-08 | Plugin trust, signing, permissions, sandbox and failure isolation are not selected. | 0020, 0061, 0062, 0012 | P0 for untrusted plugins; later for trusted-only MVP |
| FFI-AUD-09 | Artifact, target, ABI and module-generation validation must be shared by linker, loader and plugin manager. | 0060–0062, 0097–0101 | P0 |
| FFI-AUD-10 | Target profiles, SDK/sysroot identity and toolchain compatibility need reproducible metadata. | 0065–0067, 0060, 0097, 0099 | P0 |
| FFI-AUD-11 | Capability detection and HAL require compile-time/runtime distinction and fallback semantics. | 0068, 0069, 0013 | P1 |
| FFI-AUD-12 | WASM host imports, memory limits, startup and capability model differ from ordinary OS process assumptions. | 0061, 0067–0069, 0041, 0060 | P1 |
| FFI-AUD-13 | Cross-platform conformance must validate ABI, layout, symbols, relocations and runtime features per target. | 0009, 0016, 0013, 0060, 0067 | P0 |
| FFI-AUD-14 | Module unload must account for FFI handles, native function pointers, callbacks, Tasks, roots and outstanding operations. | 0061, 0062, 0041, 0032, MEM/CON audits | P0 |

Priorities are audit scheduling priorities, not accepted architecture decisions.

## 8. Required conformance areas

A future test plan should cover:
- C-compatible scalar, aggregate, pointer and callback signatures for each explicitly supported ABI profile;
- layout, alignment, calling convention, symbol visibility/mangling and relocation compatibility;
- Owned transfer and exactly-once cleanup across each supported allocator boundary;
- borrowed/retained callback lifetime and unregister/quiescence behavior;
- foreign-thread attach/detach, TLS and root registration;
- error/panic translation and forbidden cross-boundary propagation;
- async and cancellation behavior at explicitly supported FFI boundaries;
- module generation, stale handles, unload races and hot-reload rollback;
- artifact target/ABI/runtime-feature validation before execution;
- SDK/toolchain mismatch rejection and reproducible target metadata;
- capability fallback and unsupported-feature behavior on each target;
- WASM import/export, memory-limit and host-capability validation;
- negative tests for ABI mismatch, stale pointers/handles, missing dependencies and unsupported capabilities.

No such executable test suite is established by the reviewed sources.

## 9. Roadmap implications

1. FFI and Runtime ABI are not late optional integrations: a minimal executable needs a clear internal ABI, process startup contract and a bounded system boundary.
2. Full multi-language Bridge should remain after the initial ABI and runtime are stable. Do not treat C/C++/Python/Rust/Java/C#/JavaScript support as one milestone.
3. Native plugin loading and untrusted plugin execution are different capabilities. Native in-process loading must never be labelled sandboxed.
4. SDK management and cross-compilation depend on target profiles and reproducible toolchain identity, not merely on downloading an SDK.
5. Platform capability detection/HAL should follow an explicit initial target baseline; broad multi-platform support is expansion work.
6. WASM requires a distinct host/runtime profile; do not assume normal process startup or OS APIs.
7. For the first vertical slice, limit the target/platform/ABI matrix deliberately and record the boundary. Do not imply support for all listed targets.

## 10. Unresolved decisions

- Initial public FFI ABI profile and supported calling conventions.
- Stable/public ABI versioning and compatibility policy.
- Type/layout classification and aggregate passing for the initial target.
- Ownership transfer, allocator identity and cross-runtime deallocation.
- Callback registration, retained handles, quiescence and thread attachment.
- Panic/error translation and async FFI policy.
- Generic and trait-object export policy.
- Bridge packaging and compatibility-runtime design.
- Plugin trust/signature/permission and isolation model.
- Module unload and hot-reload migration algorithm.
- Canonical target profiles, minimum deployment versions and SDK/sysroot identity.
- Compile-time versus runtime capability model and fallback rules.
- HAL contract scope and stability.
- WASM host ABI, imports, memory, startup and capability policy.
- Cross-target conformance matrix and CI availability.

## 11. Conclusion

The source material establishes a broad architecture and several important safety constraints, especially explicit ownership transfer, callback lifetime, separation of internal and public ABI, and the fact that native in-process plugins are not isolated. It does not establish complete accepted contracts or implementation evidence for FFI, platform, SDK, HAL, plugins or cross-compilation. The next Roadmap revision should include a bounded initial target/ABI/runtime boundary and treat the remaining platform/bridge matrix as staged expansion.
