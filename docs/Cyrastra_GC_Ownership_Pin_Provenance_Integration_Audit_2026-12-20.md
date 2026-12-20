# Cyrastra — GC, Ownership, Pin & Pointer Provenance Integration Audit

**Date:** 2026-12-20  
**Status:** Proposed audit findings — not accepted design decisions  
**Scope:** Cross-document consistency and dependency audit  
**Branch:** docs/progress-checkpoint-2026-12-20

## 1. Executive result

The available v0.2 IR contracts establish useful authority boundaries, but they do not yet define a complete semantic contract for the interaction of:
- source-level ownership and borrow permissions;
- Place and borrow regions;
- Memory Object identity and lifetime;
- pointer provenance and raw-pointer validity;
- Managed references and GC reachability;
- Pin/address stability;
- object relocation;
- type layout and physical field/range representation;
- safepoint root visibility.

No direct contradiction was established in the inspected v0.2 documents. The primary result is a set of unresolved cross-document interfaces and missing contracts. Absence of a contract is not proof of an implementation defect.

The audit does not select moving/non-moving GC, a Pin representation, a pointer representation, or a borrow policy.

## 2. Source set and provenance

| Source | Inspected status/provenance | Relevant authority |
|---|---|---|
| CYR-DOC-0083 v0.2 | New edition; archive-derived; original v0.1 Lost — Owner Declared | Place, borrow regions, initialization/move state, Drop obligations |
| CYR-DOC-0090 v0.2 | New edition; archive/summary-derived; original unavailable | Memory Object, Address, Pointer, provenance and access evidence |
| CYR-DOC-0094 v0.2 | New edition; registry/integration-summary-derived; original v0.1 Lost — Owner Declared | IR type identity and target-contextual layout |
| CYR-DOC-0074 v0.2 | New edition; archive-derived; original v0.1 unavailable | Semantic vs Physical Passing; preservation constraints |
| Safepoint & Root Map Proposal | Newly authored Proposed document | Compiler/runtime safepoint and root visibility obligations |
| Managed Root Model Proposal | Newly authored Proposed document | Root categories and root lifecycle proposal |
| CyrastraHistory and Source Verification Matrix | Repository records | Historical provenance and source disposition |

The source-level specifications CYR-DOC-0027 (Ownership & Lifetime), 0050 (Memory Model & Pointer Provenance), 0051 (Unsafe Code & Safety Contracts), and 0076 (Type Layout & Data Representation) remain Unverified in the source matrix. Their full authoritative texts were not established in this audit. Historical archive summaries are not substitutes for those originals.

CYR-DOC-0083 explicitly excludes the final Pin/self-referential type contract. CYR-DOC-0090 leaves object relocation and the interaction of GC-managed, pinned and movable objects unresolved. Therefore Pin cannot be treated as an already-defined address-stability guarantee with a known scope or mechanism.

## 3. Existing authority boundaries

### 3.1 Ownership and Place

0083 defines Place as a semantic storage designation, not a raw pointer and not necessarily an already-materialized address. It carries projection, initialization, move, borrow and Drop facts. Borrow regions are CFG-based; physical register or memory passing does not extend a borrow region.

Ownership/borrow facts determine semantic permissions and lifetimes. They do not by themselves establish the physical address or pointer provenance of a referent.

### 3.2 Memory Object and provenance

0090 distinguishes SSA Value, Place, Address, Pointer and Memory Object. Memory Object identity is not a machine address. Pointer bits alone do not establish provenance or access authority. Ownership and provenance are separate: a provenance-valid pointer can still violate borrow/exclusivity rules, while a borrow-checked Place can still need address/provenance validation after lowering.

0090 explicitly leaves object identity scope, lifetime tokens, object reuse and relocation open.

### 3.3 Type and layout

0094 separates logical type identity, layout and ABI classification. Type identity does not establish layout equality, provenance, aliasing or ownership. Layout is contextual to a versioned layout environment. The document does not finalize struct/class/union/enum/variant representation rules and delegates pointer provenance to 0090.

Consequently, a field-sensitive borrow or byte-range proof cannot be completed from a Type ID alone. It needs validated layout and representation facts for the relevant environment.

### 3.4 Smart Passing

0074 requires Semantic Passing to be determined by language/compiler semantic analysis. Physical Passing cannot change ownership, Copy/Move/Borrow, lifetime, alias permissions, initialization or observable Drop behavior. It also requires pinning/address-stability obligations to be respected where those contracts apply.

0074 consumes the relevant facts; it is not the authority that defines Pin, provenance or object lifetime.

### 3.5 Safepoint/root metadata

The new safepoint proposal requires live roots to be visible at exact generated-code states, including after register allocation and spills. This requires a stable bridge from semantic reference identity to machine locations. Root visibility does not itself grant permission to dereference a pointer or extend a borrow.

## 4. Integration findings

### INT-GP-01 — Borrow validity is not address stability

**Finding:** 0083's borrow region defines when access is semantically permitted. 0090's pointer provenance defines which object/range a pointer may designate. Neither contract alone defines whether the referent's physical address can change while the borrow remains live.

**Risk:** A valid borrow could be incorrectly treated as a stable raw address, or a stable address could be mistaken for permission to access.

**Required resolution:** Define separately (a) borrow validity, (b) referent object lifetime, (c) address stability, and (d) pointer dereference authority.

**Priority:** P0.

### INT-GP-02 — Pin scope and guarantee are not specified

**Finding:** 0083 says the final Pin/self-referential contract is outside its scope and leaves suspension acceptance dependent on a movement/pinning contract. 0074 says physical plans must respect pinning/address-stability obligations. 0090 lists pinned/movable interactions as unresolved.

**Risk:** Different components may assume incompatible meanings for Pin: stable object address, stable subobject address, stable allocation identity, or a guarantee limited to a particular lifetime interval.

**Required resolution:** Define exactly what is pinned, who owns the pin, when it begins/ends, which operations are forbidden, and whether Pin implies any GC relocation restriction. Do not infer the answer from the name.

**Priority:** P0.

### INT-GP-03 — Managed handle vs referent address is unresolved

**Finding:** 0074 distinguishes moving/copying a managed handle from cloning/transferring its referent. 0090 separates Pointer from Memory Object and leaves relocation open. The root proposals require collector-visible references but do not define the language-level representation of Managed<T>.

**Risk:** A handle may be confused with a direct object pointer; copying a handle may be confused with duplicating ownership; relocation may update one representation but not another.

**Required resolution:** Specify semantic identity and copy/move behavior for Managed<T>, distinguish handle identity from referent identity/address, and define the permitted operations that produce a dereferenceable view.

**Priority:** P0.

### INT-GP-04 — Relocation must preserve provenance and root identity

**Finding:** 0090 requires traceable pointer derivation and invalidation/recomputation when object identity, provenance or address derivation changes. The safepoint proposal requires root maps to describe exact machine states and requires relocation consistency if movement is permitted.

**Risk:** A collector could update a root location while derived pointers, interior pointers, cached addresses, FFI-retained pointers or provenance evidence remain stale.

**Required resolution:** Define relocation as a coordinated semantic transition over object identity, root locations, derived references, provenance evidence, pin constraints and alias analyses. A root map alone is insufficient unless the representation contract explains how derived references are handled.

**Priority:** P0.

### INT-GP-05 — Borrow crossing suspension depends on Task and Pin semantics

**Finding:** 0083 accepts a borrow across suspension only when owner validity and movement/pinning requirements are satisfied; it does not finalize async state-machine layout, Task migration or Pin. Safepoint/root proposals require suspended Task roots to remain discoverable independent of worker-thread stack/register state.

**Risk:** A borrow may be valid before suspension but become invalid after frame relocation, Task migration, cancellation or destruction.

**Required resolution:** Define separately the lifetime of the referent, the lifetime of the borrow, the Task-frame storage contract, address stability, cancellation cleanup and root registration across suspension/resumption.

**Priority:** P0.

### INT-GP-06 — Drop and GC reclamation are different lifecycle events

**Finding:** 0083 assigns deterministic Drop obligations to initialized owned values. Existing Managed-root proposal material distinguishes GC reachability/reclamation from deterministic resource cleanup and does not promise deterministic Drop for GC-managed objects.

**Risk:** A resource-owning object could rely on GC reclamation to satisfy deterministic cleanup, or finalization could duplicate/contradict an Owned Drop obligation.

**Required resolution:** Define which values have deterministic Drop, which objects are merely GC-reclaimed, how explicit resource handles compose with Managed references, and how finalization/resurrection (if any) interact with ownership. Keep this independent of the chosen tracing algorithm.

**Priority:** P0.

### INT-GP-07 — Layout facts are prerequisites for subobject pinning and provenance ranges

**Finding:** 0094 leaves aggregate representation rules open and ties layout to an explicit environment/version. 0090 needs byte/range extents and provenance evidence. 0083 allows field-sensitive disjointness only when layout proves non-overlap and no overlay rule applies.

**Risk:** Field-level pinning, interior pointers, partial moves or byte-range provenance could rely on offsets/overlap assumptions not guaranteed by the active layout environment.

**Required resolution:** Define the minimum layout evidence needed for field projections, address derivation, object-relative ranges, union/overlay and packed representations. Invalidate dependent facts when the layout environment or representation changes.

**Priority:** P0.

### INT-GP-08 — FFI/raw-pointer retention needs an explicit pin/root bridge

**Finding:** 0090 does not define FFI ownership or callback lifetime. 0083 leaves raw pointer/FFI/interior-mutability rules open. 0074 prohibits inferring external pointer lifetime or ownership from physical passing. Root proposals require explicit external-root/handle contracts and callback quiescence.

**Risk:** Native code may retain an address after the managed object moves, is reclaimed, or its Runtime context is shutting down.

**Required resolution:** Define FFI pin/borrow/retain handles, registration ownership, unregister/quiescence, allocator compatibility and runtime shutdown interaction. Unknown native retention must not be treated as a local non-escape proof.

**Priority:** P0.

### INT-GP-09 — Evidence invalidation must span all semantic and physical layers

**Finding:** 0083, 0090, 0094, 0074 and 0092 each require evidence or analysis invalidation when dependencies change. Safepoint/root maps add machine-location dependencies after register allocation and frame construction.

**Risk:** An analysis can remain locally marked valid while another layer changes the underlying object lifetime, layout, provenance, root location or safepoint state.

**Required resolution:** Define a cross-layer dependency/evidence model with explicit producer, consumer, dependency versions, validity scope and invalidation triggers. Do not collapse Place overlap, pointer aliasing, root liveness and machine location into one generic fact.

**Priority:** P0.

## 5. Required semantic distinctions

The eventual contract must not conflate these pairs:

| Distinction | First concept | Second concept |
|---|---|---|
| Semantic location vs address | Place | Address/Pointer |
| Storage identity vs address | Memory Object | machine address |
| Permissions vs designation | Ownership/Borrow | Pointer provenance |
| Lifetime vs address stability | object/borrow lifetime | Pin/address stability |
| Handle vs referent | Managed handle identity | managed object identity/address |
| Reachability vs destruction | GC root/reachability | deterministic Drop obligation |
| Root visibility vs dereferenceability | collector can locate/update a root | program may legally access referent |
| Logical field vs byte range | type-level projection | layout-derived offset/extent |
| Semantic passing vs representation | Copy/Move/Borrow/ownership | register/stack/indirect passing |

## 6. Proposed task map

| ID | Priority | Task | Dependencies | Exit criterion |
|---|---|---|---|---|
| GP-01 | P0 | Define Managed<T> semantic identity and copy/move/clone behavior | 0027, 0050, 0083, runtime | Handle/referent distinction and legal operations are explicit |
| GP-02 | P0 | Define Pin and address-stability semantics | 0027, 0050, 0051, 0083, async | Pinned entity, scope, owner and forbidden transitions are explicit |
| GP-03 | P0 | Define Memory Object lifetime and relocation transition | 0050, 0090, GC/runtime | Identity, lifetime end, relocation and reuse are distinct |
| GP-04 | P0 | Define safe reference, raw pointer and derived-pointer rules across relocation | 0050, 0051, 0090, safepoint proposal | Every supported representation has validity and invalidation rules |
| GP-05 | P0 | Define borrow/Pin/Task suspension interaction | 0027, 0083, Task/Async | Accepted/rejected borrow cases across suspension, migration and cancellation are specified |
| GP-06 | P0 | Reconcile deterministic Drop with Managed reclamation/finalization | 0027, 0041/0043, 0083 | No double-drop, missing cleanup or implicit finalization assumption |
| GP-07 | P0 | Define FFI retained-reference and callback pin/root contract | 0030/0032/0033, 0051, 0083, 0090 | External retention and quiescent release are explicit |
| GP-08 | P0 | Define layout evidence for fields, interior pointers and overlays | 0076, 0094, 0090 | Range/offset facts are environment-bound and verifiable |
| GP-09 | P0 | Define cross-layer evidence invalidation matrix | 0083, 0090, 0092, 0094, 0096, safepoint proposal | Producer/consumer/dependency/invalidation is defined for each fact class |
| GP-10 | P1 | Define GC/runtime root treatment for pinned and externally registered objects | Runtime, root model, FFI | Root registration and teardown are consistent |
| GP-11 | P1 | Define conformance matrix for move/borrow/pin/relocate/FFI/cancel | 0087 and compiler/runtime testing | Positive and negative cases have observable oracles |

## 7. Recommended order

1. Recover and verify source-level authority for 0027, 0050, 0051 and 0076 before closing language-semantic decisions.
2. Resolve GP-01 and GP-02: Managed handle semantics and Pin semantics. These constrain all later memory and async choices.
3. Resolve GP-03 and GP-04: object lifetime, relocation, provenance and raw-pointer validity.
4. Resolve GP-05 and GP-06: suspension/cancellation and deterministic cleanup.
5. Resolve GP-07 and GP-08: FFI and layout evidence.
6. Resolve GP-09: cross-layer evidence invalidation.
7. Only then evaluate candidate GC strategies and runtime mechanisms.

This ordering is a recommendation, not an accepted project roadmap.

## 8. Explicit non-decisions

This audit does not decide:
- moving vs non-moving GC;
- whether Pin prevents all object movement or only selected forms of movement;
- whether Managed<T> is a direct pointer, handle, fat pointer, or another representation;
- whether raw pointers can ever survive a safepoint;
- whether finalizers or resurrection exist;
- whether references can be shared across Runtime Instances;
- exact object headers, barriers, root maps or handle tables.

## 9. Acceptance criteria for a future integration contract

A future normative integration contract must:
1. cite verified source-level ownership, memory, unsafe and layout authorities;
2. define Managed handle/referent identity and all permitted copy/move/clone operations;
3. define Pin's exact guarantee and lifetime;
4. define Memory Object identity, lifetime end, relocation and storage reuse;
5. define provenance of direct, interior, derived and raw pointers;
6. define borrow validity separately from address stability;
7. define Task suspension, migration, cancellation and cleanup behavior;
8. define deterministic Drop independently from GC reclamation;
9. define FFI retention and callback quiescence;
10. define layout-dependent range evidence and invalidation;
11. reconcile safepoint root maps with all supported reference representations;
12. include executable positive and negative conformance tests.

