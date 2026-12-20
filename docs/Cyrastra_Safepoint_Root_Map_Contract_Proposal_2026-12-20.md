# Cyrastra — Safepoint & Root Map Contract Proposal

**Date:** 2026-12-20  
**Status:** Proposed / Open — not accepted  
**Type:** Cross-layer compiler/runtime contract proposal  
**Depends on:** Managed Root Model Proposal; CYR-DOC-0083, 0088, 0089, 0090, 0091, 0092, 0094, 0095, 0096  
**Scope limitation:** Defines obligations and interfaces, not a GC algorithm, stop-the-world policy, concrete stack-map encoding, or register allocator.

## 1. Purpose

Define the minimum semantic contract required for a collector to observe live Managed references while compiled code executes, including references held in SSA values, machine registers, stack slots, globals, TLS, and suspended Task frames.

The contract must remain valid across lowering, optimization, instruction selection, register allocation, spill insertion, frame construction, and runtime execution.

This is a proposal derived from currently available specification drafts. It is not evidence that the compiler or runtime implements these mechanisms.

## 2. Source and authority status

| Source | Evidence used | Limitation |
|---|---|---|
| 0089 IR Core Instruction Set & Value Model v0.2 | IR values/instructions and semantic separation | Draft; exact root-specific metadata contract absent |
| 0091 IR CFG & Dominance v0.2 | CFG mutation and analysis invalidation | Provenance says original source unavailable; v0.2 reconstructed from archive evidence |
| 0092 IR Optimization Framework v0.2 | Analysis dependencies, preservation and invalidation | Draft; no GC root analysis is defined |
| 0096 Instruction Selection & Machine Code Generation v0.2 | MIR, virtual/physical registers, clobbers, spills, frame objects, machine verification | Draft; allocator algorithm and MIR schema remain Open |
| 0083 Place Model & Borrow Checking v0.2 | Place, initialization, borrow, Drop and CFG facts | Draft; does not define GC safepoints |
| 0090 IR Memory, Addressing & Pointer Semantics v0.2 | Memory Object, pointer provenance, lifetime | Draft; no stack-map contract |
| Managed Root Model Proposal | Root categories and root ownership proposal | Proposed; not accepted |

The exact 0095 standalone path was not available at the checked repository ref during this pass. ABI references below are dependency requirements, not claims about a freshly inspected 0095 text.

## 3. Terminology

- **Safepoint**: a program execution state at which runtime/collector is permitted to perform the collection-related observation or coordination defined by the selected runtime policy.
- **Safepoint-capable operation**: an operation that may enter or trigger a safepoint according to its declared effect contract.
- **Safepoint state**: the exact machine execution state associated with a safepoint, including the applicable frame and register state.
- **Root map**: metadata describing which locations in a particular safepoint state contain live roots and how those locations are interpreted.
- **Root-map identity**: a stable identifier linking a safepoint state to its corresponding root-map record.
- **Root-map version**: a version tied to the code/metadata artifact and target/runtime contract that produced it.
- **Relocation record**: optional metadata required if a selected collector can move objects and update references. Its format and necessity remain Open.

A root map is not a source-level variable list. It describes the locations and reference kinds valid at a particular generated-code state.

## 4. Core invariants

**SM-INV-01 — Exact state correspondence.** A root map must describe the actual machine state at its associated safepoint, not an earlier IR approximation.

**SM-INV-02 — Complete live-root coverage.** Every live strong Managed reference that the selected collector requires to be visible at a safepoint must be represented by the agreed root mechanism.

**SM-INV-03 — No false semantic roots.** Metadata must not cause invalid, uninitialized, dead, or non-Managed values to be interpreted as valid Managed references.

**SM-INV-04 — Transformation preservation.** Every transformation must preserve safepoint semantics and either preserve, update, or invalidate dependent root metadata before it can be consumed.

**SM-INV-05 — Register and stack coherence.** Register allocation, spills, reloads, copies, rematerialization and frame layout must preserve the identity and visibility of live roots.

**SM-INV-06 — Call-effect correctness.** A call may be treated as non-safepointing only when its effect contract proves that it cannot trigger collection or otherwise require root observation.

**SM-INV-07 — ABI agreement.** Runtime helper calls and generated safepoint state must obey the selected function ABI, including clobbers, preserved registers, stack alignment and unwind rules.

**SM-INV-08 — Task independence.** Suspended Task roots must remain discoverable independently of whichever worker thread last executed the Task.

**SM-INV-09 — Metadata/code pairing.** Runtime must not consume root metadata that does not match the executing code version, target configuration and runtime contract.

**SM-INV-10 — Relocation consistency.** If object movement is permitted, every reference location that must be updated must be discoverable and writable under the selected relocation protocol. If movement is not permitted, the relevant address-stability guarantee must be explicit.

## 5. Safepoint classification

No final classification is selected. The compiler/runtime contract must classify at least the following:

| Operation class | Safepoint question | Required evidence |
|---|---|---|
| Allocation | Can allocation trigger collection? | Allocator/runtime effect contract |
| Runtime helper call | Can helper collect or block at a collection boundary? | Declared call effects |
| Foreign/FFI call | Can native code call back, allocate, or retain references? | FFI transition contract |
| Explicit collection request | Is this a defined operation? | Language/runtime semantics |
| Loop backedge/poll | Is polling inserted or required for progress? | Runtime coordination policy |
| Scheduler transition | Can task yield/migrate trigger collection? | Task/runtime contract |
| Blocking operation | Can thread enter a state relevant to collector coordination? | Thread/runtime protocol |
| Async suspension/resumption | Which frame state owns roots while suspended? | Async frame contract |
| Panic/unwind/cleanup | Can cleanup allocate or trigger collection? | Unwind and cleanup semantics |
| Thread attach/detach | When are TLS/native roots published or removed? | Runtime thread lifecycle |

A conservative implementation may initially classify more operations as safepoint-capable, but this proposal does not prescribe that strategy. Classification must be explicit and versioned.

## 6. IR-level obligations

### 6.1 Safepoint effects

IR must carry enough information to determine whether an operation:
- may initiate collection;
- may call code that can initiate collection;
- may enter a runtime/FFI transition;
- may suspend or transfer execution;
- requires a root state to be materialized or made observable.

Whether these are instruction flags, call effects, explicit operations, function attributes, or a combination is Open.

Unknown effects must not silently be treated as NoSafepoint.

### 6.2 Root liveness

Root liveness is distinct from ordinary SSA liveness and source lexical scope. It must account for:
- live Managed references at each safepoint;
- references stored in addressable Places;
- values live across calls;
- exceptional and cleanup paths where supported;
- Task suspension and resumption;
- values in compiler-generated temporaries;
- roots held by runtime-managed frames.

A value's type alone does not prove that it is a live root at a specific point. Conversely, a reference may remain live after its source variable's last apparent use if a valid cleanup, closure, Task frame or runtime registration retains it.

### 6.3 CFG and analysis validity

Root liveness depends on CFG, instruction operands, effects, type/reference classification, memory representation and ownership/lifetime facts.

Any transformation that changes a dependency must:
1. invalidate the affected root-liveness result; or
2. update it with a defined incremental procedure and prove validity.

The 0091 rule that CFG transformations update/invalidate dependent analyses and the 0092 rule against implicit preservation apply to any future root analysis. The root analysis itself, its dependency set and its verifier remain to be specified.

## 7. Lowering and optimizer obligations

Lowering must preserve:
- which values are Managed references;
- root eligibility and lifetime facts;
- safepoint-capable effects;
- exceptional/cleanup and suspension obligations;
- object identity/provenance needed by the root mechanism.

Optimizer passes must not:
- move a safepoint-capable operation across a definition, last use, root publication or release in a way that changes root visibility;
- remove a root update required by the runtime contract;
- claim root-liveness preservation after changing a dependency without proof;
- merge or rematerialize references in a way that loses identity/provenance;
- introduce a safepoint-capable helper call without declaring the effect;
- turn an unknown call into a no-safepoint call without an authoritative effect guarantee.

The pass manager must track root-related analyses as first-class dependent analyses once their schema is accepted. Until then, this document does not invent a registration API for 0092.

## 8. Backend and machine-state obligations

The 0096 backend pipeline includes legalization, machine-level CFG/constraint resolution, register allocation and spill insertion, frame construction, late machine transformations and metadata emission. The root contract must span all of them.

### 8.1 Before register allocation

Backend input must identify:
- safepoint-capable machine/IR operations;
- root-relevant virtual values;
- root kinds and any required reference interpretation;
- values live at each safepoint;
- relevant call clobbers and ABI constraints.

The exact MIR schema is Open.

### 8.2 Register allocation and spills

For each safepoint state, the allocator/backend must ensure every required live root has a collector-visible representation.

This may involve register locations, stack slots, or another approved mechanism. This proposal does not choose among them.

Spill/reload must preserve:
- value identity and width;
- reference kind;
- liveness at each safepoint;
- required provenance/relocation behavior;
- correct frame-object lifetime and alignment.

A value being spilled somewhere in the function is not sufficient. The root map must describe the location that actually contains the live value at the exact safepoint.

### 8.3 Frame layout and late transformations

Frame-object reuse is legal only if the existing 0096 lifetime and observability constraints remain satisfied and no root map refers to the reused slot as a live root at that state.

Late machine passes must preserve or regenerate root-map data. If a pass changes instruction positions, register assignments, frame slots, call boundaries or safepoint identity, stale metadata must be invalidated.

### 8.4 Calls and ABI

Safepoint records must agree with call lowering and ABI state:
- caller/callee-saved registers;
- call-clobber sets;
- stack alignment and outgoing argument areas;
- hidden arguments and indirect result storage;
- unwind/exception conventions;
- runtime helper ABI.

A collector must not assume a register survives a call merely because it held a root before the call.

## 9. Runtime consumption

At a safepoint, runtime must be able to associate the executing code location/state with the correct root-map record, validate that the metadata belongs to the executing code/runtime contract, and enumerate the required roots.

The exact lookup key, table layout, registration mechanism, code unloading interaction and metadata storage are Open.

If metadata is absent, malformed, stale or version-incompatible, runtime must not interpret that absence as proof that no roots exist. The failure behavior must be defined before implementation; silent unsafe continuation is not an acceptable contract.

## 10. Task, TLS, FFI and shutdown

### 10.1 Suspended Tasks

A suspended Task must retain its roots in a stable Task-owned representation or another explicitly defined runtime-owned structure. Roots cannot be assumed to remain in the previous worker's stack/register state after suspension.

Task migration requires a handoff that does not expose a false root-free interval.

### 10.2 TLS and thread lifecycle

TLS roots must be included in the root inventory and remain valid until thread teardown has safely completed root removal. Runtime must define ordering between TLS destructors, cleanup code, callbacks and root unregister.

### 10.3 FFI transitions

Native code cannot be assumed to expose arbitrary embedded Cyrastra references to the collector. Any retained reference requires an explicit external-root or handle contract. Callback unregister requires quiescence before the relevant root is released.

### 10.4 Panic, cancellation and shutdown

Unwind and cancellation paths must preserve roots for values needed by cleanup. Runtime shutdown must prevent new root registrations after the relevant phase, drain or cancel work according to the accepted lifecycle policy, quiesce callbacks and only then release roots and runtime context.

The exact ordering must be reconciled with the owning Runtime and lifecycle specifications; this proposal does not supersede them.

## 11. Verification obligations

Future compiler/runtime verification should include at least:
1. Every safepoint-capable operation has an explicit effect classification.
2. Every safepoint has exactly one valid metadata association for its generated code state.
3. Every live strong Managed reference required by the collector is represented.
4. No dead/uninitialized/non-Managed value is interpreted as a root.
5. Register allocation and spill insertion preserve root coverage.
6. Call clobbers and ABI transitions are reflected in location metadata.
7. Frame-slot reuse cannot invalidate a live root map.
8. CFG mutation invalidates or updates root-liveness analyses.
9. Late machine transformations preserve or regenerate metadata.
10. Suspended and migrated Tasks retain roots.
11. TLS and FFI unregister respect teardown/quiescence.
12. Code/metadata version mismatch is rejected or handled by an explicitly safe failure path.
13. Relocation, if supported, updates every required root location.
14. Panic/cancellation/shutdown preserve roots through required cleanup.

These are proposed conformance obligations, not existing tests.

## 12. Open decisions

| ID | Decision | Dependencies |
|---|---|---|
| SM-001 | Exact safepoint-capable operation/effect taxonomy | Runtime, IR effects, FFI |
| SM-002 | Explicit safepoint IR op vs call effect vs implicit boundary | 0089, 0092 |
| SM-003 | Root-liveness analysis inputs, outputs and validity scope | 0083, 0089, 0091, 0092, 0094 |
| SM-004 | Root-map producer stage: pre-RA, post-RA, or multi-stage | 0096 |
| SM-005 | Root-map representation and encoding | Backend/runtime ABI |
| SM-006 | Mapping of live virtual roots to physical registers/stack slots | 0096 |
| SM-007 | Call-clobber and runtime helper interaction | 0095, 0096 |
| SM-008 | Metadata lookup key and code-version binding | Linker/artifact/runtime |
| SM-009 | Task-frame and suspended-task root representation | Task/Scheduler/Async |
| SM-010 | TLS/native-thread participation and teardown | Runtime/FFI |
| SM-011 | Root metadata behavior during unwind/cancellation/shutdown | Ownership/Runtime lifecycle |
| SM-012 | Relocation records and root rewriting requirements | Pin/provenance/GC policy |
| SM-013 | Safepoint progress and non-cooperative thread handling | Runtime concurrency |
| SM-014 | Verifier rules and negative conformance suite | Compiler/runtime testing |

## 13. Acceptance criteria

This proposal cannot be accepted until:
- SM-001…SM-014 have explicit owners and resolved decisions;
- Root Model RM-001…RM-014 is reconciled with this contract;
- 0091/0092 analysis dependencies and preservation rules are extended consistently;
- 0096 defines the machine-level metadata handoff through allocation, spills and frame layout;
- ABI and runtime helper contracts are verified against their authoritative source documents;
- Task/TLS/FFI/shutdown behavior is reconciled with accepted runtime specifications;
- relocation policy is consistent with Pin and pointer provenance;
- compiler and runtime conformance tests cover positive and negative cases.

## 14. Explicit non-decisions

This proposal does not select:
- stop-the-world, concurrent or incremental collection;
- cooperative polling or asynchronous suspension mechanism;
- exact safepoint placement;
- stack-map encoding or metadata section format;
- register allocator algorithm;
- precise or conservative scanning;
- moving or non-moving GC;
- object header or handle-table layout;
- cross-instance heap topology.
