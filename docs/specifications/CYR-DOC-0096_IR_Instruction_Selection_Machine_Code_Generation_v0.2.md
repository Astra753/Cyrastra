# Cyrastra IR Instruction Selection & Machine Code Generation Specification v0.2

**Canonical ID:** CYR-DOC-0096  
**Legacy ID:** 94123  
**Version:** 0.2  
**Lifecycle:** Draft / Proposed  
**Source status:** Original v0.1 — Lost — Owner Declared. This v0.2 is a new edition, not a reconstruction.  
**Provenance:** Authored 2026-12-19 from the surviving registry summary, Source Verification Matrix, and compiler/IR/backend integration constraints preserved in master archive v1.2 and current repository records. The independent original specification text is unavailable.  
**Related specifications:** CYR-DOC-0004 Cyrastra IR; CYR-DOC-0013 Cross-Platform & ABI; CYR-DOC-0014 Compiler Optimization; CYR-DOC-0027 Ownership & Lifetime; CYR-DOC-0043 Runtime ABI; CYR-DOC-0050 Pointer Provenance / Memory Model; CYR-DOC-0067 SDK/Platform Toolchain; CYR-DOC-0074 Smart Passing; CYR-DOC-0075 Calling Convention & Function ABI; CYR-DOC-0076 Type Layout; CYR-DOC-0083 Place Model & Borrow Checking IR Contract; CYR-DOC-0088 Frontend–IR Boundary & Lowering; CYR-DOC-0089 IR Core Instruction Set & Value Model; CYR-DOC-0090 IR Memory, Addressing & Pointer Semantics; CYR-DOC-0091 IR CFG & Dominance; CYR-DOC-0092 IR Optimization; CYR-DOC-0093 Alias Analysis; CYR-DOC-0094 IR Type System & Layout; CYR-DOC-0095 IR Calling Convention & Function ABI.

> **Status notice:** This document proposes the contract between backend-independent Cyrastra IR and target-specific machine code generation. It does not select a concrete machine instruction set, register allocator, object format, linker, or supported target. LLVM is the currently selected first backend, but Cyrastra IR and its semantic contract remain backend-independent.

## 1. Purpose

This specification defines how verified Cyrastra IR is converted into target-specific machine-level operations and ultimately machine code. It establishes boundaries between target-independent lowering decisions, target-specific instruction selection, legalization, register allocation, frame construction, and emission.

The backend must preserve Cyrastra IR semantics. A target instruction sequence is valid only when it implements the source/IR contract under the selected target configuration and ABI.

## 2. Scope and non-goals

### 2.1 In scope

- Backend input requirements and target configuration identity.
- Selection pipeline and intermediate machine representation boundary.
- Instruction selection and pattern legality.
- Target legalization and expansion.
- Register classes, constraints, and allocation boundary.
- Machine-level control flow and branch lowering.
- Memory operations, addressing modes, and pointer provenance preservation.
- Call/return lowering under the ABI contract.
- Machine frame and stack requirements.
- Machine-level effects, barriers, atomics, and volatile operations.
- Debug/source provenance and diagnostic mapping.
- Machine verifier and code-emission validation.
- Object-emission boundary, reproducibility, and cache invalidation dependencies.

### 2.2 Explicit non-goals

This document does not define:
- the complete source language or Cyrastra IR opcode inventory;
- optimization pass algorithms or legality rules owned by CYR-DOC-0092;
- alias-analysis algorithms owned by CYR-DOC-0093;
- source ownership, borrowing, lifetime, or Drop semantics;
- concrete target instruction encodings or a finalized target support matrix;
- a complete register allocator algorithm;
- object-file format, linker, symbol resolution, executable startup, or dynamic loading;
- LLVM-specific implementation details as normative language semantics.

## 3. Terminology

**Target Configuration** — versioned description of target architecture, ABI, data layout, features, and backend capabilities.

**Instruction Selection** — mapping of IR operations or operation groups to legal target machine operations.

**Legalization** — transformation of an otherwise valid target-independent or selected operation into a form supported by the target.

**Machine IR (MIR)** — a backend-level representation containing target-aware operations, virtual registers, machine control flow, and explicit constraints. Its exact schema remains Open.

**Machine Operation** — an operation in the selected machine representation.

**Register Class** — a target-defined set of registers capable of holding a particular class of machine values.

**Register Constraint** — requirements on operand/result register placement, ties, clobbers, or fixed registers.

**Frame Object** — a stack-frame allocation with defined size, alignment, lifetime, and access requirements.

**Emission** — serialization of finalized machine operations and metadata into an object or other backend output.

## 4. Core invariants

1. Cyrastra IR semantics are authoritative; target instructions are implementation choices.
2. Target-independent IR must not encode physical register numbers, stack offsets, or target-only opcodes unless a separately approved IR extension explicitly permits them.
3. Every selected machine operation must be legal for the exact target configuration.
4. Legalization must preserve values, effects, control flow, memory ordering, traps, unwind behavior, and observable semantics.
5. Code generation must not infer alias freedom from distinct SSA IDs or absent metadata.
6. Ownership, borrowing, initialization, and Drop obligations must survive every backend transformation.
7. Calls and returns must obey the ABI identity established by CYR-DOC-0095 and applicable target ABI descriptions.
8. Unsupported operations must be expanded through a semantics-preserving legal sequence or rejected with a diagnostic.
9. Target features and ABI assumptions must be explicit inputs to selection and cache identity.
10. Backend output is not considered valid until machine-level verification succeeds.

## 5. Backend input contract

The backend input must be a verified IR module together with:
- target triple or equivalent target identity;
- target ABI/calling-convention identity;
- target data-layout identity/version;
- enabled and disabled target features;
- code-generation policy/options that affect semantics or output;
- runtime and platform interface requirements;
- debug/provenance configuration;
- compiler and backend compatibility versions.

The backend must reject an incomplete or internally inconsistent target configuration. It must not silently substitute the host target or a default ABI when the compilation request identifies another target.

The exact serialized Target Configuration schema is Open and should be owned by the target-description/toolchain specification.

## 6. Backend pipeline boundaries

The conceptual pipeline is:

1. IR structural and semantic verification.
2. Backend capability and target-configuration validation.
3. Target-independent preparation that does not alter IR semantics.
4. Instruction selection into a machine-level representation.
5. Target legalization and expansion.
6. Machine-level control-flow and operand constraint resolution.
7. Register allocation and spill insertion.
8. Frame layout and prologue/epilogue construction.
9. Late machine transformations subject to machine verifier checks.
10. Assembly/object emission and metadata emission.
11. Final output validation.

This sequence defines responsibility boundaries, not a mandatory pass count or implementation architecture. Some stages may be interleaved when their contracts remain explicit.

## 7. Instruction selection

Instruction selection maps each IR operation or legal operation group to one or more machine operations.

A selection rule must specify:
- the IR operation and type/effect preconditions it accepts;
- required target features and ABI assumptions;
- selected machine operations;
- operand/result mapping;
- register-class and constraint requirements;
- memory and control-flow effects;
- whether additional legalization is required;
- semantic evidence or verifier conditions required for selection.

Selection must not rely on undocumented target behavior. Pattern priority or cost may influence which legal sequence is chosen, but cost must never make an illegal sequence eligible.

## 8. Selection legality and coverage

For every IR operation reachable at backend entry, the target backend must provide one of:
- a direct legal selection;
- a semantics-preserving expansion;
- a defined runtime/library lowering;
- an explicit unsupported-target diagnostic.

The backend must not silently drop an operation, replace it with a weaker operation, or assume undefined behavior to make selection easier.

Coverage must be measurable per target configuration. A backend must report unsupported operation/type/feature combinations during compilation rather than failing unpredictably during emission.

## 9. Target legalization

Legalization transforms operations that cannot be represented directly by the target into legal machine-level sequences.

Legalization may address:
- unsupported integer or floating-point widths;
- unsupported aggregate or vector operations;
- addressing-mode limitations;
- immediate-operand restrictions;
- register-class constraints;
- atomic operation availability;
- instruction-specific alignment or addressing restrictions;
- target-specific call/return restrictions.

A legalization rule must state its preconditions, output guarantees, introduced temporaries, effects, and proof obligations. Repeated legalization must terminate or be guarded by a defined progress measure.

## 10. Machine-level representation

The backend may use a Machine IR or equivalent internal representation. If used, it should make explicit:
- machine basic blocks and terminators;
- virtual registers and register classes;
- machine operations and operand constraints;
- physical-register uses and clobbers when introduced;
- memory operands and access properties;
- call and return boundaries;
- frame objects and stack references;
- target features required by operations;
- source/debug provenance.

The exact MIR schema, serialization, and stability policy remain Open. MIR is an implementation boundary, not a new source-language semantic authority.

## 11. Register classes and constraints

Target descriptions must define register classes and constraints required by selected operations. Constraints may include:
- allowed register classes;
- fixed physical registers;
- tied input/output operands;
- early-clobber or overlap restrictions;
- implicit uses and definitions;
- call-clobber sets;
- register pairs or grouped registers;
- reserved registers and target-specific exclusions.

Instruction selection must describe constraints accurately. Register allocation may satisfy them through allocation, copies, spills, or legal rewrites, but must not violate instruction semantics or ABI-preserved state.

The register allocation algorithm is not selected by this specification.

## 12. Register allocation and spills

Register allocation maps virtual registers to physical registers while respecting liveness, register classes, fixed constraints, call clobbers, and target reservations.

When pressure exceeds available registers, spill/reload transformations must:
- preserve the value's identity and width;
- use correctly sized and aligned frame storage;
- preserve memory and ordering semantics;
- avoid violating pointer provenance or access rules;
- preserve debug/source mappings where available;
- maintain call and exception behavior.

The allocator must not treat a spill slot as an arbitrary alias-free object without the required memory facts. Exact allocation algorithms and heuristics remain Open.

## 13. Memory operations and addressing

Machine memory operations must implement the IR memory contract defined by CYR-DOC-0090. Addressing-mode selection may fold address calculations only when provenance, bounds/extent, alignment, access permissions, and observable behavior remain valid.

The backend must preserve:
- load/store width and signedness semantics;
- alignment guarantees and required handling of misalignment;
- volatile and atomic ordering requirements;
- address-space distinctions;
- memory access permissions and mutability constraints;
- alias and dependence constraints required by the IR;
- target-specific memory barriers where mandated.

A target instruction that is wider or narrower than the logical access may be used only when the transformation is proven safe for the memory model and does not introduce observable neighboring accesses.

## 14. Control flow and machine branches

IR basic blocks and terminators must be lowered into machine control flow while preserving successor relationships and edge semantics.

The backend must account for:
- conditional and unconditional branches;
- switch/jump-table lowering where legal;
- fallthrough layout decisions;
- critical-edge handling when required by later machine passes;
- exceptional/unwind edges;
- cleanup and Drop paths;
- suspension/resumption edges if represented in the input contract;
- indirect branches and jump tables where permitted.

Block layout and branch relaxation are physical choices; they must not alter CFG semantics. Machine verification must check branch targets and terminator consistency after transformations.

## 15. Calls, returns, and ABI lowering

Call and return lowering must consume the logical call contract and ABI classification established by CYR-DOC-0095 together with the selected target ABI profile.

The backend must honor:
- argument and result classification;
- register/stack locations and required conversions;
- hidden parameters;
- caller/callee-saved registers;
- stack alignment and outgoing argument areas;
- call-clobber sets;
- variadic rules where supported;
- unwind and exception conventions;
- tail-call eligibility and restrictions.

The backend may not independently redefine a function's ABI. If the selected target cannot implement the required ABI contract, compilation must fail with a specific diagnostic.

## 16. Stack frames and frame objects

Frame construction must account for:
- spill slots;
- local machine temporaries introduced by lowering;
- outgoing call arguments;
- saved registers;
- indirect result/argument storage where required;
- alignment and stack probing requirements;
- unwind and exception metadata;
- platform-specific reserved frame areas.

Each frame object must have a defined size, alignment, purpose, and lifetime. Frame layout must not overlap simultaneously live objects unless the backend proves non-overlap in lifetime and all relevant observability constraints permit reuse.

Exact frame-pointer policy, red-zone use, stack probing, and frame layout algorithms are target-specific and remain Open.

## 17. Atomics, volatile, fences, and barriers

The backend must preserve the ordering and observability defined by the IR memory model. It may use native target instructions, legal instruction sequences, runtime helpers, or reject unsupported combinations.

It must not weaken atomic ordering, remove volatile accesses, reorder observable operations, or replace a required fence with a weaker sequence. The exact mapping from Cyrastra memory-order semantics to each target is owned by the memory model and target description, not invented by instruction selection.

## 18. Runtime helpers and intrinsic lowering

Some IR operations may lower to compiler runtime helpers or target intrinsics. Every such lowering must identify:
- helper/intrinsic identity and version;
- required runtime ABI;
- input/output contract;
- effects, allocation, and failure behavior;
- target availability;
- fallback or unsupported behavior.

Runtime helper calls must use CYR-DOC-0043 or the applicable runtime ABI contract, not assume the user-function ABI by default. Target intrinsics must not leak into backend-independent IR as mandatory semantics.

## 19. Machine optimization and transformation legality

Machine-level transformations may include instruction combining, peephole rewriting, branch simplification, scheduling, copy elimination, and register-aware rewriting.

Each transformation must preserve:
- value and control-flow semantics;
- memory effects and ordering;
- call/return ABI constraints;
- register and clobber constraints;
- unwind and cleanup behavior;
- provenance and debug information to the extent required;
- any still-valid analysis or plan metadata.

A transformation must update or invalidate affected machine analyses. Machine optimization does not replace the IR optimization contract in CYR-DOC-0092.

## 20. Source provenance, debug data, and diagnostics

Lowering should preserve source locations and provenance from IR operations to machine operations and emitted instructions where supported.

Diagnostics should identify:
- target and ABI context;
- unsupported IR operation/type/feature;
- failed legalization or register constraint;
- invalid call/return classification;
- unsupported atomic or memory behavior;
- verifier failures and the relevant source/IR origin.

Debug information must not be used as semantic input. Stripping or transforming debug metadata must not change program behavior.

## 21. Object emission boundary

This specification ends at validated backend output and the interface to object emission. Object format, symbol tables, relocations, linker behavior, executable layout, and runtime startup are owned by their dedicated specifications.

The emitter must receive a finalized, verified machine representation and target configuration. It must reject unresolved machine pseudo-operations or invalid relocation/metadata requests rather than emitting malformed output.

Whether the first backend emits assembly, object files directly, or delegates emission to LLVM is an implementation choice, not a Cyrastra IR semantic rule.

## 22. Determinism, reproducibility, and caching

For identical verified IR, target configuration, compiler/backend versions, and code-generation options, the backend should produce reproducible output where the selected reproducibility mode requires it.

Caches must include all inputs that can affect selection or output, including:
- target and ABI identity;
- target features;
- data-layout version;
- backend and compiler versions;
- optimization/codegen options;
- runtime ABI and helper-library versions;
- relevant IR and metadata fingerprints.

A cache entry must be invalidated when any dependency changes. Nondeterministic identifiers, timestamps, or host-dependent defaults must not silently affect reproducible builds.

## 23. Verifier and conformance requirements

A conforming backend validation pipeline must test at least:

1. Backend input is structurally and semantically verified IR.
2. Target configuration is complete and internally consistent.
3. Every input operation has a legal selection, expansion, helper lowering, or diagnostic.
4. Selected operations require only supported target features.
5. Legalization preserves operand/result types and effects.
6. Register classes, fixed registers, ties, and clobbers are satisfied.
7. Spills preserve value width, alignment, memory semantics, and liveness.
8. Machine CFG edges and terminators are well formed.
9. Calls and returns satisfy CYR-DOC-0095 and target ABI requirements.
10. Stack frames satisfy alignment, lifetime, and reserved-area constraints.
11. Memory operations preserve provenance, access width, alignment, and ordering.
12. Atomic/volatile/fence operations preserve required semantics.
13. Runtime helper calls use the correct runtime ABI.
14. Unwind and cleanup paths remain valid.
15. Machine transformations update or invalidate dependent analyses.
16. Emission receives no unresolved pseudo-operations or illegal operands.
17. Cache keys include every target/backend dependency.
18. Unsupported target cases produce actionable diagnostics.

These are required conformance categories. No executable backend verifier, target matrix, or passing test suite is claimed by this document.

## 24. Cross-specification authority map

| Concern | Normative owner |
|---|---|
| Cyrastra IR values, operations, and effects | CYR-DOC-0089 and core IR specification |
| Memory, pointer, provenance, and access semantics | CYR-DOC-0090 |
| CFG, terminators, dominance, and edge semantics | CYR-DOC-0091 plus source control-flow/runtime contracts |
| IR type identity and logical type rules | CYR-DOC-0094 |
| Type layout and representation | CYR-DOC-0076 and CYR-DOC-0094 |
| Logical call contract and ABI classification boundary | CYR-DOC-0095 |
| Target ABI profiles and machine constraints | Target Description / platform ABI specifications |
| Ownership, borrow, Move, initialization, Drop | CYR-DOC-0083 and source Ownership/Lifetime specifications |
| Alias and memory dependence facts | CYR-DOC-0093 |
| IR optimization legality and pass management | CYR-DOC-0092 |
| Smart Passing strategy and plan | Smart Passing package specification; compiler validation remains authoritative |
| Runtime helper ABI | CYR-DOC-0043 |
| Machine selection, legalization, allocation, emission boundary | This specification and target backend contracts |
| Object format, linker, executable startup | Dedicated binary/linker/runtime specifications |

## 25. Cross-specification review

Reviewed against available drafts and summaries for CYR-DOC-0083, 0089, 0090, 0091, 0094, and 0095, plus the recovery plan and target/toolchain registry records.

**Result:** no direct contradiction was identified in the available material. This is provisional consistency only, not a proof of target correctness or full cross-specification compatibility. Full CYR-DOC-0092/0093 contracts, complete target ABI descriptions, and original source-level backend/toolchain specifications remain unavailable or incomplete.

### Findings

- **CF-0096-01 — IR authority:** consistent with backend-independent Cyrastra IR; target instructions remain implementation details.
- **CF-0096-02 — Memory semantics:** selection and addressing transformations defer to CYR-DOC-0090.
- **CF-0096-03 — CFG semantics:** machine branch lowering preserves the CFG contract of CYR-DOC-0091.
- **CF-0096-04 — Type/layout inputs:** target selection consumes type/layout facts from CYR-DOC-0094 and CYR-DOC-0076.
- **CF-0096-05 — ABI boundary:** calls and returns consume CYR-DOC-0095 rather than inventing ABI rules.
- **CF-0096-06 — Ownership/Drop:** machine lowering must preserve facts from CYR-DOC-0083 and related source contracts.
- **CF-0096-07 — Optimization separation:** machine transformations complement, but do not replace, CYR-DOC-0092/0093.
- **CF-0096-08 — LLVM backend:** LLVM is the selected first backend, but its implementation details must not become mandatory Cyrastra IR semantics.

### Gaps and dependencies

- **GAP-0096-01:** exact Cyrastra IR opcode inventory and effect model must be finalized before complete instruction-selection coverage can be claimed.
- **GAP-0096-02:** target-description schema, feature model, and supported target matrix are not finalized.
- **GAP-0096-03:** full ABI profiles and CYR-DOC-0095 receiver decisions are outstanding.
- **GAP-0096-04:** alias/memory dependence and optimization preservation depend on CYR-DOC-0092/0093.
- **GAP-0096-05:** exact atomic, volatile, fence, and memory-order mappings require a finalized memory model and per-target evidence.
- **GAP-0096-06:** unwind, panic, cancellation, and cleanup lowering remain unresolved.
- **GAP-0096-07:** MIR schema, register allocator interface, and machine verifier are not specified.
- **GAP-0096-08:** object emission, relocation, and linker integration require dedicated downstream contracts.
- **GAP-0096-09:** LLVM lowering boundary and semantic compatibility tests are not yet formalized.
- **GAP-0096-10:** Smart Passing Physical Passing Plan legalization and invalidation integration require the package API and optimizer contracts.

## 26. Open decisions

All decisions below remain Open:

- **CODEGEN-001:** backend input module and target-configuration schema.
- **CODEGEN-002:** exact boundary between target-independent preparation and target-specific selection.
- **CODEGEN-003:** Machine IR existence, schema, and stability policy.
- **CODEGEN-004:** initial target architectures and operating-system environments.
- **CODEGEN-005:** target feature model and feature implication rules.
- **CODEGEN-006:** instruction-selection rule format and coverage accounting.
- **CODEGEN-007:** legalization stages, progress measure, and termination guarantees.
- **CODEGEN-008:** register-class and constraint description schema.
- **CODEGEN-009:** register allocation algorithm and allocator/backend interface.
- **CODEGEN-010:** spill-slot lifetime and frame-object reuse rules.
- **CODEGEN-011:** machine CFG representation and branch relaxation.
- **CODEGEN-012:** atomic, volatile, and fence lowering for each supported target.
- **CODEGEN-013:** unaligned and widened memory access legality.
- **CODEGEN-014:** stack-frame, red-zone, probing, and frame-pointer policy.
- **CODEGEN-015:** call lowering and hidden-parameter mapping per target ABI.
- **CODEGEN-016:** tail-call and sibling-call implementation constraints.
- **CODEGEN-017:** unwind, panic, cancellation, and cleanup machine representation.
- **CODEGEN-018:** runtime helper catalogue and versioned target availability.
- **CODEGEN-019:** target intrinsic policy and fallback requirements.
- **CODEGEN-020:** machine optimization pass ordering and analysis invalidation.
- **CODEGEN-021:** source/debug provenance requirements and emission format.
- **CODEGEN-022:** object emission API and LLVM integration boundary.
- **CODEGEN-023:** relocation and symbol metadata handoff to linker.
- **CODEGEN-024:** reproducible-build mode and deterministic output guarantees.
- **CODEGEN-025:** code-generation cache keys and invalidation protocol.
- **CODEGEN-026:** backend verifier architecture and diagnostic taxonomy.
- **CODEGEN-027:** target conformance suite structure and minimum coverage.
- **CODEGEN-028:** unsupported operation fallback and diagnostic policy.
- **CODEGEN-029:** Smart Passing plan legalization and validation interface.
- **CODEGEN-030:** target-independent IR restrictions and backend-specific extension mechanism.
- **CODEGEN-031:** vector, SIMD, and scalable-vector lowering policy.
- **CODEGEN-032:** floating-point environment, strictness, and target instruction legality.
- **CODEGEN-033:** instruction scheduling and machine-level concurrency/ordering constraints.
- **CODEGEN-034:** backend version compatibility and IR feature negotiation.

## 27. Required follow-up

1. Review and reconcile the existing Wave B drafts CYR-DOC-0092 and 0093 before claiming optimization/alias-sensitive codegen legality is fully specified.
2. Reconcile CYR-DOC-0095 with full source ABI specifications and create target ABI profiles.
3. Finalize the IR operation/effect inventory and verifier requirements in CYR-DOC-0089/0090/0091/0094.
4. Define the Target Description schema and initial target support matrix.
5. Specify LLVM lowering and compatibility tests without making LLVM-specific constructs normative IR.
6. Define MIR, machine verifier, register allocation interface, and code-emission contract.
7. Create executable per-target conformance tests for calls, memory, atomics, unwind, and instruction legalization.

## 28. Changelog and recovery record

- **v0.2 — 2026-12-19:** New edition authored from surviving registry and integration summaries. Original v0.1 remains Lost — Owner Declared. Defines backend input, selection/legalization, machine representation boundary, register constraints/allocation, memory and CFG lowering, ABI integration, frame construction, runtime helpers, machine transformations, emission boundary, reproducibility, verifier obligations, and CODEGEN-001…CODEGEN-034. This is not a reconstruction of the lost original.
