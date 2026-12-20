# Cyrastra — Toolchain, Linker, Artifacts & Release Pipeline Audit

**Date:** 2026-12-20  
**Status:** Cross-document audit and proposed contract boundaries; not normative approval.

## 1. Scope and evidence limits

This audit reconciles:
- Integrated Dependency Map & Roadmap Audit;
- Testing, Security & Release Engineering Audit;
- FFI, Platform & SDK Integration Audit;
- current Roadmap;
- Document Registry and Source Verification Matrix;
- archived Linker, Startup, Artifact Metadata, Runtime Loader and Module System material.

Source status matters. CYR-DOC-0059, 0060, 0065, 0066 and 0067 are Unverified; the matrix cites archive summaries and does not confirm independent complete originals. CYR-DOC-0097–0101 are also Unverified; the archive contains detailed draft sections, but separate original files are not confirmed. These materials support a structured audit, not a claim that final specifications have been accepted or implemented.

The repository documentation does not establish a working compiler, linker pipeline, build cache, CI/release pipeline, signed artifacts or reproducible-build evidence.

## 2. Existing architecture supported by the archive

The archive describes the following related areas:

- **Linker (archive §40 / CYR-DOC-0097):** object files, symbol resolution, relocations, static/dynamic linking and LTO.
- **Executable Startup (archive §41 / CYR-DOC-0098):** process entry, Runtime bootstrap, main, global/TLS initialization and shutdown.
- **Artifact Metadata (archive §42 / CYR-DOC-0099):** target, ABI, dependencies, Build ID and integrity metadata.
- **Runtime Loader (archive §43 / CYR-DOC-0100):** module discovery, validation, dependency resolution, initialization and safe unload.
- **Module System (archive §44 / CYR-DOC-0101):** namespaces, imports/exports, interfaces, RTTI/reflection.
- **Incremental Compilation & Build Cache (CYR-DOC-0059):** fingerprinting and invalidation are identified in the Roadmap; full original contract is not verified.
- **Build Reproducibility & Deterministic Compilation (CYR-DOC-0065):** reproducibility is a stated workstream; exact accepted requirements are not verified.
- **Compiler Toolchain Management / SDK Integration (CYR-DOC-0066/0067):** discovery, installation, version resolution and LLVM/linker/SDK management appear in archive summaries.

These are scope and architecture descriptions, not evidence of implementation.

## 3. Shared identity chain

The integrated dependency audit identifies this chain:

```text
Target Configuration
  -> Toolchain Identity
  -> Build Inputs / Fingerprint
  -> Build ID
  -> Artifact ID
  -> ABI / Dependency Metadata
  -> Module Identity / Generation
```

The FFI/platform audit adds the provider chain:

```text
Target Profile
  -> Toolchain Version
  -> SDK / Sysroot
  -> Headers & System Libraries
  -> ABI / Object Format
  -> Linker
  -> Artifact Metadata
  -> Runtime Provider
```

The chains should be treated as one connected contract. A target profile is not merely a CPU architecture string: the effective compilation environment also depends on target OS/environment, ABI, object format, SDK/sysroot and toolchain components. The exact schema and fields remain open.

### Required identity distinctions

| Identity | Meaning to define | Must not be conflated with |
|---|---|---|
| Target Profile ID | Selected target/ABI/platform configuration | Host machine identity |
| Toolchain Identity | Exact compiler, LLVM, linker and relevant SDK/sysroot versions/configuration | Friendly toolchain name |
| Build Input Fingerprint | Semantic inputs that determine build result | Timestamp-only freshness |
| Build ID | Identity of a compilation/build instance under a defined scheme | Artifact content identity unless explicitly defined that way |
| Artifact ID | Identity of emitted binary/package content or artifact record | Module name |
| Module Identity | Logical module identity and compatibility/version boundary | File path alone |
| Module Generation | Specific loaded/reloaded generation | Stable logical module identity |

The exact hashing, canonical serialization, namespace and collision policy are unresolved. Do not silently assume Build ID and Artifact ID are interchangeable.

## 4. Linker and object pipeline

The first target requires one tested object-to-executable path. At minimum the contract must cover:

1. Object format and target compatibility.
2. Symbol identity, visibility, mangling and duplicate-definition rules.
3. Relocation kinds, addends, ranges, overflow and target-specific constraints.
4. Static and dynamic linking boundary for the first supported profile.
5. Runtime/startup objects and required system libraries.
6. Debug information and sidecar association with the exact emitted artifact.
7. Validation and diagnostics for malformed or incompatible inputs.
8. Deterministic ordering and stable output requirements where reproducibility is claimed.

The current archive identifies LTO as part of linker scope, but it should not be required for the first executable. Likewise, dynamic linking can be deferred if the initial delivery is a statically linked executable with a clearly declared runtime/platform dependency contract.

LLVM is a backend, not the semantic authority. Object emission and linker acceptance must preserve the target/ABI decisions already made upstream.

## 5. Artifact metadata and compatibility validation

The archive names target, ABI, dependencies, Build ID and integrity metadata as artifact metadata. A future accepted contract must define:
- schema version and forward/backward compatibility;
- target and ABI identity;
- required runtime ABI/features;
- dependency identities and version constraints;
- module identity and generation rules where applicable;
- debug-symbol/build provenance association;
- integrity digest coverage and canonicalization;
- rejection behavior for malformed, incomplete or incompatible metadata.

Artifact metadata must be validated before loading or execution. A matching filename or module name is not proof of target/ABI compatibility.

The archive mentions possible SHA-256/SHA-512 hashes and digital signatures. These are mentions, not an accepted algorithm or trust policy. Integrity is not authorship; a digest alone does not establish publisher identity or trustworthy provenance.

## 6. Build graph and incremental cache

Incremental compilation depends on complete dependency tracking and sound invalidation. The Roadmap already calls for fingerprints, invalidation and cache correctness tests, but it does not yet bind these to the complete target/toolchain/artifact identity chain.

A cache key/invalidation contract must account for all semantically relevant inputs, including as applicable:
- source and generated-source content;
- compiler revision and compiler configuration;
- target profile and target features;
- LLVM/backend and linker identity;
- SDK/sysroot and relevant system libraries;
- dependency lock and resolved dependency content;
- language/IR/ABI schema versions;
- build mode and relevant optimization/debug options;
- imported module/interface identities.

A timestamp may help scheduling work but must not be the sole correctness basis. Cache hits must not cross incompatible targets, ABIs, toolchains or dependency states. Untrusted or shared cache entries require integrity and trust validation.

Required evidence:
- clean build vs incremental build equivalence under a defined oracle;
- change-one-input invalidation tests;
- unchanged-input cache-hit tests;
- target/toolchain/dependency mismatch rejection;
- corrupted and malformed cache-entry rejection;
- concurrent build/session isolation tests.

## 7. Runtime loader and module lifecycle

The archive describes module discovery, validation, dependency resolution, initialization and safe unload. The FFI integration audit separates responsibilities:
- Plugin Manager owns manifest/API policy.
- Runtime Loader owns binary lifecycle.

A coherent loader contract must validate artifact target/ABI/runtime requirements before mapping or executing a module, resolve dependencies deterministically, define initialization order/failure rollback and prevent unload while code or state remains live.

Unload cannot be reduced to unmapping a file. It must account for:
- live function pointers and references;
- active calls and quiescence;
- callbacks retained by foreign code;
- Tasks and outstanding async/blocking operations;
- GC roots and Managed objects;
- Drop/resource cleanup obligations;
- module generation and stale-handle rejection.

Hot reload is a separate, later capability. It requires generation identity, quiescence, state migration policy and compatibility rules. It must not be implied by ordinary dynamic loading.

## 8. Reproducible build and release provenance

The testing/release audit proposes the traceability chain:

```text
Source Revision
  -> Build Configuration
  -> Toolchain / SDK Identity
  -> Dependency Lock
  -> Build ID
  -> Artifact ID
  -> Target / ABI Metadata
  -> Test Evidence
  -> Release Manifest
```

Release checks should verify:
- source revision and declared inputs;
- exact compiler, linker, LLVM and SDK versions;
- target/ABI/runtime requirements;
- locked dependency identities;
- artifact metadata and debug-symbol association;
- test evidence for every claimed target/feature;
- package contents;
- integrity/signature verification under an approved policy;
- upgrade and rollback behavior.

Do not claim reproducible builds until repeated clean builds produce the defined equivalent outputs under a documented controlled environment. The equivalence definition itself must be explicit: byte-for-byte output or a narrower normalized equivalence must be selected and justified. Do not claim supply-chain security merely because a lockfile or hash exists.

Signing format, key lifecycle, trust root, revocation, provenance attestation and release authorization remain unselected.

## 9. Security boundaries

Threat surfaces identified by the testing/security audit include:
- source files and generated source;
- package manifests and lockfiles;
- dependency archives;
- object files and linker inputs;
- binary metadata and debug sidecars;
- plugin manifests and module paths;
- caches;
- build scripts and toolchain components.

Required validation includes path traversal and archive extraction controls, symbol/relocation/section bounds validation, cache-key isolation, untrusted cache-entry handling and artifact provenance/integrity checks.

Package installation, build scripts and toolchain components are code-execution surfaces. Their trust policy must be defined before those features are exposed. Native in-process plugins are not sandboxed by the plugin API itself.

## 10. First executable vs later toolchain capabilities

| Capability | First executable | Later / conditional |
|---|---|---|
| One target profile and exact toolchain identity | Required | Expand target matrix later |
| Object emission and linker path | Required | LTO and multi-linker support later |
| Minimal artifact target/ABI metadata | Required | Rich package/module metadata later |
| Runtime startup object and system dependency contract | Required | Dynamic runtime providers later |
| Basic build graph and correct clean build | Required | Incremental cache after correctness baseline |
| Incremental cache | Not required for first executable | Required for normal developer UX; correctness tests mandatory |
| Runtime module loader | Not required for a single static executable | Required for dynamic modules/plugins |
| Hot reload | Not required | Later, with generation/quiescence/state policy |
| Reproducible build | Design and evidence plan required | Claim only after repeated-build proof |
| Signing/trust root | Not required for local prototype | Required before trusted distribution policy is claimed |
| Cross-platform SDK matrix | Not required | One additional target at a time with conformance |
| Package registry and remote dependencies | Not required | Later; package execution trust policy first |

The existing user-facing build contract remains: CLI `cyrastra`, project configuration `cyrastra.toml`, one primary executable in `build/`, internal/intermediate files under `.cyrastra/`, incremental builds enabled by default once implemented, and a workflow comparable in simplicity to g++.

## 11. Consolidated task map

| ID | Priority | Task | Dependencies | Exit evidence |
|---|---|---|---|---|
| TOOL-01 | P0 | Define target/toolchain/SDK/sysroot identity contract | G5, target profile | Canonical identity schema and mismatch tests |
| TOOL-02 | P0 | Define artifact, ABI and runtime requirement metadata | ABI, Runtime ABI, target profile | Versioned metadata schema and validation tests |
| TOOL-03 | P0 | Define symbol identity, mangling and visibility | Language/ABI, module identity | Deterministic symbol and collision tests |
| TOOL-04 | P0 | Define relocation compatibility and linker validation | Object format, target ABI | Positive/negative relocation corpus |
| TOOL-05 | P0 | Deliver one-platform object-to-executable path | TOOL-01–04, minimal Runtime | End-to-end executable and link-failure tests |
| TOOL-06 | P0 | Define build graph fingerprints and cache invalidation | Compiler session, TOOL-01, dependencies | Clean/incremental equivalence and invalidation tests |
| TOOL-07 | P1 | Define reproducible build and deterministic output policy | TOOL-01–06 | Repeated clean-build evidence in controlled environment |
| TOOL-08 | P1 | Define release manifest and provenance chain | Artifact metadata, test evidence | Manifest validation and traceability checks |
| TOOL-09 | P1 | Define artifact integrity/signing/trust policy | Threat model and distribution model | Approved trust policy, key lifecycle and verification tests |
| TOOL-10 | P1 | Define loader validation and module lifecycle | TOOL-02–04, Runtime lifecycle | Validation/init/rollback/unload tests |
| TOOL-11 | P2 | Define hot reload generation/quiescence/migration | TOOL-10, Task/FFI/GC contracts | Stale-handle, quiescence and migration tests |
| TOOL-12 | P2 | Define package/dependency execution policy | Lockfile, threat model, toolchain identity | Dependency integrity and build-script trust tests |
| TOOL-13 | P2 | Expand SDK/platform matrix | TOOL-01, ABI conformance | Per-target compile/link/runtime conformance |
| TOOL-14 | P2 | Define debug sidecar and artifact identity contract | Backend/debug info, artifact schema | Exact artifact-to-symbol association tests |

Priority P0 here means required to deliver a trustworthy first target executable, not that every feature listed in the task is a user-facing feature. TOOL-10 is a later module-loading gate; it must not block a statically linked first executable.

## 12. Roadmap corrections recommended

1. Keep P1-03 as the one-target linker/artifact milestone, but explicitly include target/toolchain identity and runtime requirements.
2. Make P1-04 depend on a working one-target build path and preserve the CLI/output UX requirements.
3. Keep P1-05 incremental build after basic clean-build correctness; require complete input fingerprints and invalidation evidence.
4. Add a distinct reproducible-build/release-provenance milestone instead of implying reproducibility from cache correctness.
5. Move artifact parser/linker-input fuzzing and malformed-input validation into early conformance planning.
6. Keep Runtime Loader, dynamic modules and hot reload separate from the first executable path.
7. Define package/build-script execution trust before introducing remote dependency execution.
8. Treat signing and trust-root policy as a distribution gate, not a feature already decided by archive mentions of hashes/signatures.

## 13. Explicit non-decisions

This audit does not select:
- exact target profile, target triple or deployment baseline;
- canonical Build ID / Artifact ID algorithms or schemas;
- object format or relocation set;
- symbol mangling and collision policy;
- static vs dynamic runtime policy beyond a proposed bounded first path;
- cache fingerprint serialization and remote-cache trust model;
- reproducibility equivalence definition;
- artifact signature format, key lifecycle, trust roots or revocation;
- module identity/generation and hot-reload migration semantics;
- package registry or build-script execution policy;
- supported SDK/OS/architecture matrix.
