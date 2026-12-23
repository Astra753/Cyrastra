# Cyrastra — Linker, Object Model & Artifact Metadata Architecture Audit — 2026-12-23

**Status:** Non-normative architecture/readiness audit. No source mangling, linkage, object compatibility, relocation policy, linker, artifact metadata schema, signing policy or cache identity is approved by this document.
**Branch:** develop
**Audited baseline:** d54ef2466705bf16437c8df2f415dc59759ae68e

## 1. Scope and evidence limits

Reviewed:
- `docs/Cyrastra_Toolchain_Linker_Artifacts_Release_Pipeline_Audit_2026-12-20.md`;
- `docs/Proposed_Windows_x86_64_Toolchain_Profile.md`;
- `docs/Windows_x86_64_COFF_Conformance_Plan.md`;
- `docs/ADR_First_Compiler_Target_Windows_x86_64.md`;
- `docs/Cyrastra_BuildCache_Orchestration_Reproducibility_Toolchain_SDK_Audit_2026-12-23.md`;
- `docs/Cyrastra_Runtime_Lifecycle_Process_ABI_Bootstrap_Executable_Model_Audit_2026-12-23.md`;
- `docs/Cyrastra_Document_Registry.md`;
- `CMakeLists.txt`, `.github/workflows/windows-coff-smoke.yml`;
- `tests/toolchain/windows-coff/verify-coff.ps1` and the hand-authored LLVM IR fixtures `identity.ll`, `abi-calls.ll`, `abi-six-args.ll`, `external-symbol.ll`, `global-data.ll`;
- `include/cyrastra/symbols/symbol_id.hpp`.

Authority limitations:
- CYR-DOC-0097 Linker, Symbol Resolution & Binary Linking, 0099 Binary Format & Artifact Metadata, 0098 Executable Startup, 0100 Runtime Loader and 0101 Module System are Unverified in the registry; standalone authenticated originals were not found in the inspected tree.
- CYR-DOC-0059 Incremental Compilation & Build Cache, 0065 Reproducibility, 0066 Toolchain Management and 0067 SDK/Platform Integration are Unverified.
- Existing audits, archive summaries and draft proposals identify useful domains but do not constitute owner-approved normative rules.
- The accepted first target ADR selects Windows x86-64, `x86_64-pc-windows-msvc`, AMD64 COFF and the Microsoft x64 ABI family. It does not select the linker, exact SDK/MSVC versions, deployment baseline, source mangling or runtime ABI.
- The candidate LLVM 23.1.7 package has SHA-256 and provenance verification in CI. The MSVC 14.52 / 14.52.37029 and Windows SDK 10.0.26100.9457 entries remain proposed; exact linker choice remains open.

## 2. Executive result

The repository has meaningful **object-generation and object-inspection evidence** using hand-authored LLVM IR and LLVM 23.1.7. It does not yet have:
- Cyrastra source name resolution or source symbol identity production;
- a Cyrastra source-to-IR pipeline;
- a Cyrastra IR-to-object backend;
- a project/module-level object graph;
- a compiler-owned object compatibility validator;
- an executable linker invocation;
- startup/runtime objects or a generated Cyrastra executable;
- an artifact metadata writer/reader/validator;
- debug-sidecar association or a release manifest.

The existing test harness proves selected LLVM backend behavior for fixtures. It does not prove that the language compiler implements those semantics, nor that either candidate linker can link a Cyrastra program.

## 3. Verified object-level evidence

| Fixture / check | What CI verifies | What it does not establish |
|---|---|---|
| `identity.ll` | LLVM 23.1.7 emits AMD64 COFF; code section and external function symbol visible; disassembly inspected | Cyrastra source function ABI or executable entry |
| `abi-calls.ll` | Five scalar args, Microsoft x64 shadow space/alignment, stack arg, RAX result, REL32 call relocation | General source ABI classifier or all argument types |
| `abi-six-args.ll` | Two stack-passed scalar args and corresponding caller/callee stack offsets | Arbitrary signatures, aggregates, variadics or source ABI |
| `external-symbol.ll` | Undefined external COFF symbol, external storage class and REL32 call relocation | Source name mangling, visibility, import/export or final linker policy |
| `global-data.ll` | Writable `.data`, read-only `.rdata`, zero-initialized `.bss`, section flags/alignment, ADDR64 and REL32 relocations | Cyrastra global syntax, const/mutability rules, TLS or per-symbol layout |
| ARM64 negative fixture | ARM64 COFF is distinguishable and rejected by AMD64-specific assertions | General malformed-object validator |

The CI workflow downloads the official LLVM 23.1.7 Windows x64 development archive, verifies its SHA-256 and LLVM provenance bundle, extracts it and runs `llc`, `llvm-readobj` and `llvm-objdump`. It does not invoke `lld-link` or MSVC `link.exe`. The workflow runs on mutable `windows-2025` hosted images.

## 4. Findings

### LINK-01 — Linker authority is Unverified
CYR-DOC-0097 is Unverified and no independent normative original was located.
**Closure:** recover/authenticate the original or approve a new versioned authority. Do not treat archive summaries as approved rules for symbol resolution, relocation or linking.

### LINK-02 — Artifact metadata authority is Unverified
CYR-DOC-0099 is Unverified; the metadata schema, compatibility and rejection behavior are not established.
**Closure:** recover/approve the authority and define a versioned schema with canonical encoding, target/ABI/runtime requirements, dependency identities and integrity coverage.

### LINK-03 — Object smoke is not a linker test
The Windows COFF workflow uses `llc`, `llvm-readobj` and `llvm-objdump`; it does not invoke either candidate linker.
**Closure:** preserve P1-01 object-emission and P1-03 executable-link gates separately. Do not report linker support from object inspection.

### LINK-04 — LLVM IR fixtures are hand-authored, not compiler-generated
All COFF fixture inputs are manually written LLVM IR. No Cyrastra frontend, typed IR, lowering or verifier participates.
**Closure:** after Gate A/B and backend contracts close, replace/add compiler-produced fixtures and retain the hand-authored fixtures as lower-level toolchain regression tests.

### LINK-05 — Source symbol identity is not yet a complete linker identity
`include/cyrastra/symbols/symbol_id.hpp` defines `SymbolId` as a generic StrongId alias. This is a type-level placeholder for identity, not evidence of declaration resolution, module ownership, linkage, mangling or cross-compilation stability.
**Closure:** define declaration identity, module identity, symbol identity, IR function identity and external object symbol spelling as distinct linked identities with explicit mapping and lifetime.

### LINK-06 — Name mangling and collision policy are open
The fixtures use literal LLVM symbol names. They do not define Cyrastra's source-level mangling, overload encoding, generic instantiation names, reserved names, collision resistance or versioning.
**Closure:** define a deterministic mangling scheme only after source declaration, namespace, generic and ABI rules are approved. Include collision and adversarial-name tests.

### LINK-07 — Source visibility, compiler linkage and COFF storage class must remain distinct
GA-15 is still open. COFF external/internal symbol characteristics do not define Cyrastra source visibility or module access.
**Closure:** define source visibility, compiler linkage and object-file representation separately, with explicit lowering rules and negative tests.

### LINK-08 — Declaration resolution must precede object symbol emission
Object-level external symbol preservation does not prove source resolution. The frontend must first establish declaration identity, duplicate rules, visibility and imported-module ownership.
**Closure:** close GA-07/14/15 and the source authority before creating object symbols. Never use raw source spelling as the sole linker identity.

### LINK-09 — Relocation coverage is a narrow fixture subset
Current fixtures exercise AMD64 REL32 calls, ADDR64 global pointer initialization and code-to-data REL32. They do not cover the full relocation set potentially emitted by LLVM lowering, overflow, addend interpretation, section-relative relocations, unwind/exception metadata or linker relaxation.
**Closure:** derive the supported relocation corpus from actual backend output and approved target ABI. Add positive and negative tests for each emitted relocation kind, overflow and unsupported relocation.

### LINK-10 — Relocation semantics belong to object format and target ABI contracts
The source language must not directly specify COFF relocation numbers. Backend lowering selects relocations subject to object-format and target constraints.
**Closure:** define a compiler-owned compatibility boundary that validates target machine, object format, ABI profile and emitted relocation capabilities before linking.

### LINK-11 — COFF section fixtures do not establish complete data layout
The global-data fixture checks section characteristics and section-level alignment for selected scalar globals. It explicitly does not establish independent per-symbol alignment, aggregate layout, TLS, COMDAT, associative sections, section merging or constant-pool policy.
**Closure:** source Type/Layout and ABI authorities must define layout; backend tests must validate emitted per-symbol and section requirements for each admitted type.

### LINK-12 — Unwind and exception metadata are not covered by current fixtures
The target ABI/runtime may require Windows x64 unwind information for nontrivial functions, stack frames, exception handling or runtime helpers. Existing smoke fixtures do not prove this.
**Closure:** determine whether R0/R1 requires unwind metadata. If functions can create unwind-relevant frames or runtime failures unwind, add `.pdata`/`.xdata` and linker/runtime validation. If unwinding is excluded, define the restricted failure model and prove generated code follows it.

### LINK-13 — Import/export and DLL behavior remain untested
The undefined external function fixture proves only an undefined external symbol and relocation. It does not test import libraries, DLL imports, exports, delay-load, `.def` files or symbol decoration across DLL boundaries.
**Closure:** exclude dynamic module/DLL output from the first static executable unless required. Later define import/export ABI and test with both selected linker and Windows loader.

### LINK-14 — Static vs dynamic runtime linkage remains open
A static first-executable runtime is a candidate simplification, not an accepted decision. Static linking still may depend on Windows system DLLs and CRT policy.
**Closure:** choose a minimal delivery model with an explicit dependency manifest. Test the final PE import table and execution on the declared deployment baseline; do not claim a self-contained executable merely because Cyrastra runtime objects are linked statically.

### LINK-15 — Linker selection is still open
The toolchain proposal compares `lld-link` and MSVC `link.exe`; no actual Cyrastra object/runtime link comparison has occurred.
**Closure:** use identical compiler-produced COFF objects and startup/runtime fixtures. Compare symbol resolution, relocations, libraries, imports, unwind data, PDB/debug output, diagnostics and runtime execution. Choose only after required compatibility is proven.

### LINK-16 — Toolchain candidate versions are not fully accepted
LLVM 23.1.7 package digest/provenance are verified in CI. MSVC 14.52.37029 and Windows SDK 10.0.26100.9457 remain proposed, and the runner image is mutable.
**Closure:** owner approval, exact provisioning and runtime compatibility evidence are required before treating the full executable toolchain as pinned.

### LINK-17 — Target identity must include more than architecture
The target identity chain needs OS/environment, architecture, ABI, object format, deployment baseline, target features, SDK/sysroot and toolchain identity. Host architecture is not target identity.
**Closure:** define a canonical Target Profile ID and validate all object inputs against it before linking. Reject mixed-target inputs deterministically.

### LINK-18 — Build ID and Artifact ID must not be conflated
The architecture audit distinguishes a build instance from emitted artifact content/record. Hashing, canonical serialization and identity scope remain open.
**Closure:** define Build ID, Artifact ID and output digest independently; document whether artifact identity is content-addressed and how nondeterministic metadata is excluded or normalized.

### LINK-19 — Artifact metadata needs canonical serialization and strict validation
No accepted schema defines versioning, required fields, unknown-field handling, canonicalization, size limits, malformed-input behavior or forward compatibility.
**Closure:** specify a versioned canonical format, bounded parser, required/optional fields and fail-closed validation. Fuzz the parser and test malformed/truncated/oversized metadata.

### LINK-20 — Compatibility metadata must be checked before execution/loading
Filename, module name or successful PE parsing is not proof of target/ABI/runtime compatibility.
**Closure:** validate target, ABI, runtime ABI/features and dependencies before loader mapping or execution. For a first standalone EXE, embed or accompany minimal metadata sufficient for tooling/diagnostics; do not invent an in-process loader requirement.

### LINK-21 — Integrity is not authenticity or trust
A digest can detect byte changes relative to a trusted expected digest; it does not establish publisher identity. Signature algorithms, trust roots, key lifecycle and revocation are not approved.
**Closure:** keep integrity metadata separate from signing/trust policy. Signing belongs to a later distribution gate with an explicit threat model and key-management process.

### LINK-22 — Debug information and PDB association are unimplemented
No Cyrastra backend emits debug information and no selected linker/PDB workflow exists. Sidecar identity and source-path reproducibility are open.
**Closure:** decide whether PDB is required for the first executable. If enabled, bind PDB to the exact PE/Build ID and validate linker output; if deferred, state that debug-symbol sidecars are not yet supported.

### LINK-23 — COMDAT, weak symbols and duplicate-definition policy are unclosed
The current fixtures do not exercise COMDAT selection, weak externals, associative sections, link-once semantics, duplicate strong definitions or archive member extraction.
**Closure:** only add these mechanisms when generics/monomorphization, inline functions or multi-module builds require them. Define deterministic selection and duplicate diagnostics before emitting such sections.

### LINK-24 — Archive/library format and extraction behavior are untested
No `.lib` static archive creation or consumption is tested; no runtime archive is present.
**Closure:** if the first runtime is a static library, test archive creation, member indexing, extraction order, cyclic dependencies and unresolved symbol reporting. Otherwise link a minimal explicit object set and keep archive support later.

### LINK-25 — Link order and dependency graph are not specified
Multi-object link order, library search paths, duplicate providers, transitive dependencies and cycles remain open.
**Closure:** define a deterministic link input graph from approved module/build dependencies. Avoid relying on incidental filesystem enumeration or linker search-path accidents.

### LINK-26 — Linker diagnostics are not normalized
No project-level diagnostic wrapper exists for unresolved/duplicate symbols, incompatible machine types, unsupported relocations, missing libraries or invalid object metadata.
**Closure:** define stable Cyrastra diagnostic codes and source/build provenance around linker failures while retaining raw linker output as attached detail. GA-16 remains open; do not invent normative diagnostic codes now.

### LINK-27 — Artifact output publication needs a transaction boundary
The required UX is one primary executable in `build/`, private intermediates under `.cyrastra/`. The final artifact must not appear successful if linking or validation fails.
**Closure:** link to a temporary path under the build staging area, validate PE/metadata/dependencies, then atomically publish to `build/`. Keep cache publication independent. Clean stale partial outputs on failure.

### LINK-28 — Build cache identity must include the complete effective toolchain
CYR-DOC-0059 and 0065–0067 are Unverified. A cache key based only on source files or LLVM version would be incomplete.
**Closure:** include compiler revision/configuration, source/dependency content, target profile, ABI/IR schema, LLVM/backend, linker, SDK/sysroot, runtime ABI, relevant options and generated inputs. Timestamp is a scheduling hint, not correctness identity.

### LINK-29 — Cache correctness and reproducible builds are different properties
Incremental cache soundness means reuse does not change semantics; reproducibility means repeated controlled builds meet a defined output-equivalence standard. Neither proves the other.
**Closure:** test clean-vs-incremental equivalence and one-input invalidation separately from repeated clean-build equivalence. Define byte-for-byte vs normalized equivalence before claiming reproducibility.

### LINK-30 — Remote cache and build artifact trust are not specified
Shared cache entries can be corrupted or supplied by an untrusted party. Hash presence alone does not establish provenance.
**Closure:** defer remote cache until local cache correctness and threat model are closed. Define entry integrity, namespace isolation, trust policy and safe handling of executable build outputs.

### LINK-31 — LTO is not required for the first executable
The linker architecture includes LTO as a possible capability, but it introduces cross-module IR/plugin/version and optimization identity concerns.
**Closure:** explicitly defer LTO from P1-03 unless the owner makes it a requirement. A conventional object link is sufficient for the first executable acceptance gate.

### LINK-32 — Dynamic loader, modules and hot reload are separate later gates
CYR-DOC-0100/0101 remain Unverified. Runtime loader, module generations, active-call quiescence, callbacks, Tasks, roots and safe unload are not required for one static executable.
**Closure:** do not make module loader or hot reload a blocker for P1-03. Revisit only after module identity, FFI, Task, GC and shutdown contracts close.

### LINK-33 — No end-to-end link-and-run conformance suite exists
CI validates object emission only. It does not link, run, inspect imports, validate process exit or test runtime startup.
**Closure:** after startup/runtime contracts close, add a minimal program with one compiler-generated object, startup object, runtime helper and system dependencies; test success, unresolved symbol, wrong architecture, missing runtime, exit status and deployment baseline.

### LINK-34 — Artifact and link input parsing are security boundaries
Object files, archives, metadata, paths and linker command construction may be malformed or adversarial. Shell command injection and unsafe path resolution are additional driver risks.
**Closure:** avoid shell-string concatenation; use argument vectors, bounded parsing, canonical path policy, isolated staging directories and fuzzing for metadata/object wrappers. Treat linker input as untrusted until validated.

## 5. Required identity model

The following identities must remain distinct and connected by explicit mappings:

| Identity | Owns / describes | Must not be conflated with |
|---|---|---|
| Source Declaration ID | One declaration in a source snapshot/module | Mangled symbol spelling |
| Compiler Symbol ID | Resolved compiler-level symbol identity | COFF string name |
| IR Function/Global ID | One logical IR entity | Source spelling |
| Linkage Name | External/object-level symbol spelling | Source identifier |
| Target Profile ID | Target OS/architecture/ABI/object format/deployment features | Host machine |
| Toolchain Identity | Exact effective compiler/backend/linker/SDK inputs | Friendly toolchain label |
| Build Input Fingerprint | Complete semantic input set | Build ID or timestamp |
| Build ID | One build instance under a defined scheme | Artifact content digest |
| Artifact ID / Digest | Exact output content or artifact record under a defined scheme | Module identity |
| Runtime ABI Identity | Runtime helper/layout/calling contract | Microsoft process ABI alone |

Mappings must be versioned and snapshot-aware. No ID should be reconstructed from a display name after semantic resolution.

## 6. Dependency-aware execution plan

1. Close AUTH-01, Gate A and Gate B; do not implement source symbol production or source-to-object lowering before their blockers close.
2. Close detailed source Type/ABI, declaration identity, visibility/linkage and diagnostics authorities.
3. Approve a bounded one-target object model: target profile, object format, supported symbol/linkage forms and emitted relocation set.
4. Approve R0/R1 process entry, Runtime ABI, startup object and minimal runtime helper set.
5. Provision exact toolchain/linker/SDK candidates and run comparative linker tests.
6. Implement compiler-generated COFF objects and object compatibility validation.
7. Implement one deterministic link graph and link-and-run tests.
8. Add minimal artifact target/ABI/runtime metadata and validation.
9. Add atomic output publication to `build/`; keep private intermediates/cache in `.cyrastra/`.
10. Only after correctness, add local incremental cache; separately prove clean/incremental equivalence and reproducible clean-build equivalence.
11. Defer PDB, DLLs, dynamic loader, LTO, remote cache, signing and hot reload unless separately prioritized and specified.

## 7. Gate implications and guardrails

- AUTH-01 remains unresolved; no Path A/B selection is made.
- Gate A GA-01…GA-16 remains open; detailed GA-05 remains blocking.
- Gate B remains open; no Cyrastra IR lowering or verifier is authorized.
- Windows x86-64 / Microsoft x64 ABI family remains the accepted first target.
- LLVM 23.1.7 package digest/provenance verification is existing CI evidence; MSVC/SDK/linker/deployment remain proposed/open.
- P1-01 hand-authored LLVM IR COFF fixtures remain lower-level backend/toolchain evidence only.
- No source mangling, linker selection, artifact schema, signing/trust policy or cache key schema is approved here.
- No linker invocation, executable generation, runtime object, metadata writer or production code is added by this audit.
- Preserve output policy: primary executable in `build/`; private intermediates and cache in `.cyrastra/`; CMake development build remains separate.
- Do not change `main`.

## 8. Changelog

- **2026-12-23:** Added LINK-01…LINK-34. Audited actual LLVM COFF fixtures and their evidence boundary; consolidated source symbol identity, mangling/linkage, relocation, section/data, linker choice, metadata, cache, reproducibility, output publication and artifact trust gaps. No production code, source rule, owner decision or gate status changed.
