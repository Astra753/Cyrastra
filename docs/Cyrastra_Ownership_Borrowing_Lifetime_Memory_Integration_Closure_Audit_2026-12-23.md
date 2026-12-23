# Cyrastra — Ownership, Borrowing, Lifetime & Memory Integration Closure Audit — 2026-12-23

**Status:** Non-normative source-authority and cross-specification closure audit. No ownership rule, borrow-checking policy, lifetime inference algorithm, GC algorithm, Pin guarantee, or unsafe operation is approved.
**Branch:** develop
**Audited baseline:** db073ae6e5399e3b5e293fbd2822744b1f12edf4

## 1. Scope and provenance

Reviewed:
- `docs/Cyrastra_Document_Registry.md` and Source Verification Matrix;
- `docs/Cyrastra_Ownership_Source_to_Draft_Traceability_Audit_2026-12-20.md`;
- `docs/Cyrastra_Primary_Ownership_Memory_Unsafe_Source_Recovery_Audit_2026-12-20.md`;
- `docs/Cyrastra_GC_Ownership_Pin_Provenance_Integration_Audit_2026-12-20.md`;
- `docs/Cyrastra_GC_Roots_Managed_Lifecycle_Audit_2026-12-20.md`;
- `docs/Cyrastra_Language_Memory_IR_Authority_Reconciliation_Audit_2026-12-20.md`;
- `docs/Cyrastra_Gate_B_Place_Ownership_NonApplicability_Proof_Audit_2026-12-22.md`;
- `docs/Cyrastra_SmartPassing_ABI_Place_IR_Cross_Spec_Audit_2026-12-23.md`;
- `docs/specifications/CYR-DOC-0074_Smart_Passing_Formal_Semantics_v0.2.md`;
- `docs/specifications/CYR-DOC-0083_Place_Model_Borrow_Checking_IR_Contract_v0.2.md`;
- `docs/specifications/CYR-DOC-0090_IR_Memory_Addressing_Pointer_Semantics_v0.2.md`;
- relevant runtime, async, Task, GC root and Gate A/B proposals.

Source provenance:
- CYR-DOC-0027 Ownership & Lifetime, 0050 Memory Model & Pointer Provenance, 0051 Unsafe Code & Safety Contracts, 0035 Send & Sync and related runtime/concurrency/FFI authorities remain Unverified or Partial/Missing in the registry.
- 0027 has detailed archive-derived material in master archive §§32, 34 and 36, but the standalone original v0.1 was not independently recovered. These sections are not proof that the original document has been recovered or approved.
- 0083 v0.2 is a new archive-derived edition; original v0.1 is Lost — Owner Declared. It is Draft/Proposed and explicitly leaves final Pin/self-referential, panic/unwind/abort, async cancellation and raw-pointer/FFI/interior-mutability contracts open.
- 0074 v0.2 is a new archive-derived edition; original v0.1 is Lost — Owner Declared. It is Draft/Proposed and is a physical strategy proposal, not semantic ownership authority.
- 0090 v0.2 is a new IR-level draft and cannot replace source-level 0050 or 0051.

This is not a line-by-line audit of missing source originals. It consolidates available evidence and closure dependencies without reconstructing missing normative clauses.

## 2. Confirmed model boundaries

The available drafts support the following distinctions as proposed architecture, not accepted final language policy:

1. **Ownership** answers who is responsible for a value and its destruction obligation.
2. **Borrowing** grants bounded access to a Place without transferring ownership.
3. **Place** is a semantic storage designation, not a machine pointer or necessarily a materialized address.
4. **Memory Object** identifies a semantic allocation/storage object; an address or pointer bit pattern is not its identity.
5. **Pointer provenance** establishes where a pointer came from and which accesses may be justified; it is separate from borrow permission.
6. **GC reachability** determines whether a managed object is reachable from roots; it does not replace source-level borrow or alias rules.
7. **Pinning** concerns address stability under a defined movement/relocation domain; it is not itself ownership, a borrow, or GC rooting.
8. **Drop** is deterministic destruction responsibility; GC reclamation is memory reclamation. They are not interchangeable lifecycle events.
9. **Semantic Passing** is source-level transfer/borrow/copy/move meaning; **Physical Passing** is a machine-level realization. Physical registers, stack slots or indirect carriers cannot determine source semantics.

## 3. Findings

### MEM-01 — Primary source ownership authority is not independently recovered

CYR-DOC-0027 remains Unverified. Archive §§32/34 contain substantive resolution proposals, but do not authenticate the standalone v0.1 source.

**Closure needed:** recover/authenticate 0027 or obtain explicit owner authorization for a new versioned source authority. Preserve the archive sections as traceability evidence and do not silently promote them to accepted clauses.

### MEM-02 — Memory/provenance and unsafe source authorities remain missing

CYR-DOC-0050 and 0051 remain Unverified; full authoritative texts were not found in the inspected source set. 0090 v0.2 is an IR representation contract, not source-level pointer or unsafe policy.

**Closure needed:** recover or explicitly replace each source authority. Define pointer validity, provenance, lifetime, access, aliasing, unsafe preconditions/postconditions, and the boundary between safe and unsafe operations before implementing raw-pointer semantics.

### MEM-03 — Move and Copy source semantics are incomplete

Archive-derived material supports ownership transfer and moved-from states conceptually, but exact Copy eligibility, implicit/explicit Move selection, partial Move, reinitialization and observable identity rules are not closed.

**Closure needed:** define Move/Copy traits or intrinsic categories, implicitness, overload interaction, reinitialization, self-move, assignment, field-sensitive behavior and exactly-once Drop obligation transfer. Do not equate Move with a byte copy or pointer transfer.

### MEM-04 — Ownership identity and Place identity are distinct

A value's ownership responsibility, its semantic storage Place and its runtime Memory Object are related but not identical. A value may move between Places while ownership responsibility transfers; a Place may refer to a field projection; a pointer may designate an address without proving ownership.

**Closure needed:** define stable identities and explicit mappings among binding/value, Place root/path, Memory Object, ownership token/Drop obligation and runtime allocation. Do not use machine address equality as a substitute for any of these identities.

### MEM-05 — Borrow regions and lifetime inference are not finalized

0083 v0.2 proposes CFG-based borrow regions and says physical passing does not extend a borrow. The exact liveness/fixed-point algorithm, region representation, variance/subtyping, lifetime parameters, elision and escape rules remain Open.

**Closure needed:** define region constraints and solving, source lifetime syntax, inference boundaries, returned/stored borrow relations, generic lifetime parameters, variance and diagnostics. Lexical block end must not be substituted for a proven CFG lifetime rule.

### MEM-06 — Shared and mutable borrow exclusivity needs a complete alias contract

0083 proposes coexistence of shared borrows and exclusive mutable borrowing subject to Place overlap. But dynamic indexing, dereference, class aliases, union/overlay, FFI and interior mutability remain conservative or unresolved.

**Closure needed:** define the alias relation and access rules for every admitted Place projection. Unknown/MayOverlap cannot be upgraded to Disjoint without valid evidence. Define interior-mutability escape hatches explicitly rather than weakening the general borrow rule.

### MEM-07 — Reborrow parent/child restrictions remain Proposed

0083 proposes that reborrows do not create ownership, cannot outlive the parent and preserve the parent restriction chain; mutable reborrows suspend incompatible parent use. The precise suspension/resumption and nested-chain rules remain open.

**Closure needed:** define parent borrow identity, child region, suspension conditions, reactivation, branch merges, call escape and error recovery. A reborrow cannot outlive the parent or widen its permissions.

### MEM-08 — Field-sensitive borrowing depends on approved aggregate layout

Distinct field names are not sufficient proof that storage is disjoint. 0083 requires layout evidence and treats unions/overlays conservatively; the source layout authority 0076 is Unverified and 0094 v0.2 leaves aggregate layout details open.

**Closure needed:** tie FieldId and projection paths to validated type/layout facts. Define disjointness for ordinary fields, packed fields, zero-sized fields, unions, inheritance/base subobjects and class aliases. Invalidate overlap proofs when layout or type identity changes.

### MEM-09 — Initialization and Move Path dataflow is only a draft contract

0083 proposes Initialized, Uninitialized and MaybeInitialized states and field-sensitive Move Paths. Parent/child propagation, path sensitivity, loop fixed points, joins, unreachable paths and aggregate eligibility remain Open.

**Closure needed:** define the complete initialization state machine and dataflow algorithm, including partial initialization, reinitialization and branch merges. Never treat MaybeInitialized as definitely initialized.

### MEM-10 — Partial Move eligibility is not decided

0083 identifies custom Drop, packed/overlapping layout, union-like fields and cross-field invariants as potential reasons to prohibit partial Move. The exact eligibility matrix is Open.

**Closure needed:** specify which types allow partial Move and how residual fields/Drop obligations are tracked. A moved field must not cause sibling values to be lost or the aggregate destructor to run on an invalid state.

### MEM-11 — Drop obligation and destruction order are not finalized

0083 proposes exactly one active Drop Obligation per initialized owned value, transferred on Move and recreated on reinitialization. Exact order, custom Drop interaction, field order, partial destruction and exceptional cleanup remain Open.

**Closure needed:** define obligation creation, transfer, splitting, discharge, destructor ordering, recursive aggregate destruction, custom Drop restrictions, and behavior for moved/uninitialized fields. Ensure exactly-once destruction on every supported exit path.

### MEM-12 — Panic, unwind, abort and cancellation cleanup are separate unresolved contracts

0083 delegates panic/unwind/abort/cancellation cleanup to ownership/runtime authorities. Gate B correctly distinguishes “no Drop obligation” from normal-return proof and from absence of runtime cleanup.

**Closure needed:** define supported exit classes, cleanup edge semantics, double-fault behavior, abort guarantees, cancellation points and cleanup failure behavior. A no-Drop proof must never be treated as a no-unwind or no-cleanup proof.

### MEM-13 — Pointer provenance is not ownership or borrow permission

0090 distinguishes SSA Value, Place, Address, Pointer and Memory Object. Pointer bits alone do not prove provenance, access validity, alignment, initialization or alias permission. A borrow-checked Place does not automatically prove a physical address exists or remains stable.

**Closure needed:** define provenance creation/derivation, exposure, reconstruction, invalidation, bounds, alignment, access permissions and integer-pointer conversion. Keep provenance checks separate from ownership/borrow checks and memory safety.

### MEM-14 — Unsafe contracts and safe/unsafe boundary are not specified

The source-level 0051 authority is unavailable. Raw pointer access, pointer arithmetic, lifetime extension, aliasing, uninitialized memory, FFI and unsafe trait obligations cannot be derived from IR verifier checks.

**Closure needed:** define unsafe blocks/functions/traits, caller and callee obligations, safety invariants, validity conditions and what the compiler can/cannot prove. Unsafe must not mean “skip all validation”; safe wrappers must discharge explicit obligations.

### MEM-15 — Shared<T> and AtomicShared<T> require distinct concurrency guarantees

The project’s intended model distinguishes shared ownership from atomic reference-count coordination. Atomic reference counting alone does not make the referent's mutable state thread-safe.

**Closure needed:** specify count overflow/underflow, weak references if any, cycle behavior, memory ordering, uniqueness/mutation access, Send/Sync constraints, destruction thread and interaction with FFI. Do not infer referent thread safety from an atomic control block.

### MEM-16 — Managed<T> reachability and deterministic Drop are different mechanisms

The GC audit distinguishes reachability/reclamation from deterministic resource destruction. Managed roots, finalization and deterministic resources remain unresolved. GC reclamation must not silently discharge a source-level Drop obligation.

**Closure needed:** decide whether Managed<T> has tracing reachability, deterministic close/Drop, finalization, or a combination; define ordering and failure semantics. Resource release must not depend on unspecified GC timing.

### MEM-17 — GC root categories and root lifecycle are not accepted

Safepoint/root-map and Managed Root Model documents are proposals. Stack/register roots, globals, handles, runtime roots, FFI-retained roots and pinned objects need a complete lifecycle and ownership model.

**Closure needed:** define root categories, registration/unregistration, thread/runtime instance ownership, safepoint visibility, root-map versioning, stack-frame transitions and foreign retention. A value is not a GC root merely because a machine register happens to contain its bits.

### MEM-18 — Moving GC, relocation and pointer stability remain undecided

The integration audit does not select moving or non-moving GC. Relocation must preserve object identity, root visibility and pointer provenance; raw pointers and pinned objects complicate movement.

**Closure needed:** choose and specify relocation policy per managed region/object category, handle indirection, forwarding/update protocol, safepoint synchronization and stale pointer invalidation. Do not promise stable addresses based only on heap allocation.

### MEM-19 — Pin semantics and self-referential construction are not defined

0083 explicitly excludes final Pin/self-referential semantics. The integration audit shows Pin scope, guarantee, projection/subobject pinning and interaction with GC relocation remain open.

**Closure needed:** define exactly what is pinned (value, Place, allocation, object, projection), when pinning begins, whether movement is forbidden or mediated, how destruction works, and how FFI/async/GC honor the guarantee. Pin must not be treated as a generic “no move” flag without a precise invariant.

### MEM-20 — Async suspension and Task migration affect borrow validity

A borrow crossing suspension is valid only if the owner remains valid and movement/pinning rules are satisfied. Task scheduling is distinct from OS thread creation; cancellation and Task migration may affect runtime roots and cleanup.

**Closure needed:** define suspension-visible ownership facts, async state-machine storage, pinning, Send/Sync, Task migration, cancellation cleanup and borrow lifetime across await/yield. Do not assume a Task is permanently bound to one thread unless the runtime contract says so.

### MEM-21 — Send and Sync source contracts are missing

CYR-DOC-0035 remains Unverified. Runtime concurrency and FFI compatibility matrices are Partial/Missing; synchronization primitives and scheduler contracts are also not source-verified.

**Closure needed:** define Send/Sync (or the approved equivalent) as source semantic properties, including derivation/negative impls, generic bounds, raw pointers, Managed/shared handles, interior mutability and FFI. Runtime thread safety cannot be inferred solely from type layout or atomic refcounting.

### MEM-22 — FFI retention and callbacks require ownership/root bridges

Foreign code may retain pointers or callbacks beyond the immediate call. A safe Place/borrow proof, a GC root, a pinned address and a foreign lifetime are separate facts.

**Closure needed:** define handle registration, retain/release, callback lifetime, root registration, pin/provenance bridge, allocator pairing, destructor ownership and unwind boundary. No foreign retention may outlive its validated owner/root contract.

### MEM-23 — Smart Passing must preserve semantic ownership facts

0074 v0.2 proposes Physical Passing Plan and an independent compiler validator. It must not infer ownership, borrow, provenance, Drop, no-unwind or normal-return facts from machine-level carriers.

**Closure needed:** make PPP consume validated source facts and return only a physical proposal; independent compiler validation must check the complete plan. ABI classification and backend legalization remain separate. Direct passing does not imply Copy; indirect passing does not imply Borrow.

### MEM-24 — ABI lowering and physical temporaries must preserve Place/Drop semantics

A value may be passed in registers, stack, indirect memory or a temporary, but this must not extend borrow regions, duplicate ownership, lose provenance or reorder destruction.

**Closure needed:** define semantic-to-physical mapping and evidence for temporary creation/elision, split/coerce, hidden carriers and result passing. Physical temporary lifetime must not be confused with source borrow lifetime or Drop responsibility.

### MEM-25 — Evidence freshness and incremental invalidation span multiple domains

Ownership/borrow facts depend on source snapshot, type identity, CFG, layout, call escape summaries, trait selection, pointer provenance, runtime profile and async suspension model. A stale proof can make later lowering unsound.

**Closure needed:** every fact must carry producer/version/subject/snapshot/dependencies and validity scope. Changes to source, type, CFG, layout, callees, trait impls, target/runtime profile or authority versions must invalidate dependent evidence. Unknown, rejected, stale or not-run evidence fails closed.

### MEM-26 — Current Stage 0 does not implement ownership or memory semantics

Stage 0 provides source storage/session, diagnostics, NameTable and generic AST graph storage. It does not implement the Cyrastra parser/type checker, Place builder, borrow checker, lifetime inference, Move/Drop dataflow, pointer provenance, unsafe checker, GC runtime, root maps, Pin, Task suspension integration or Smart Passing package.

**Disposition:** do not add placeholder BorrowChecker, LifetimeSolver, OwnershipAnalyzer, GC root-map generator, Pin verifier or unsafe checker before source authority and Gate A/B closure.

## 4. Responsibility boundaries

| Concern | Intended owner candidate | Boundary |
|---|---|---|
| Source ownership, Move/Copy, borrowing, lifetime, Drop | 0027 | Normative source semantics, subject to recovery/approval |
| Place/Move Paths/Borrow Facts/Drop metadata boundary | 0083 v0.2 | Draft representation contract; cannot replace 0027 |
| Pointer provenance and memory model | 0050 | Source memory and pointer semantics |
| Unsafe contracts | 0051 | Source unsafe obligations |
| Memory Object / Address / Pointer IR semantics | 0090 v0.2 | IR representation and validation boundary |
| Type layout and field disjointness | 0076 / 0094 | Source representation vs target-bound IR layout |
| GC roots and runtime lifecycle | 0041/0044/0056/0058 + root proposals | Runtime reclamation and root lifecycle |
| Send/Sync and threading | 0035/0037/0040 | Concurrency semantic and runtime guarantees |
| Task/async/cancellation | 0026/0106 and runtime authorities | Suspension, migration and cancellation |
| FFI ownership/retention | 0030/0032/0051 and Bridge | Foreign lifetime and callback boundary |
| Physical passing | 0074 v0.2 | Proposal only; preserve semantic facts |
| ABI/backend | 0075/0095/0096 | Physical call and machine realization |

This map is provisional. It does not change canonical ownership or approve any specification.

## 5. Dependency-aware closure order

1. Recover/authenticate 0027, 0050, 0051 and 0076, or obtain explicit owner authorization for new versioned source authorities.
2. Close source type identity, aggregate and field model (0025/0077/0076).
3. Close Move/Copy/ownership and Place root/path semantics.
4. Close borrow modes, reborrowing, region/lifetime inference and escape/call summaries.
5. Close initialization/partial Move/Drop obligations and all supported exit cleanup paths (0078/0027/0083).
6. Close pointer provenance, aliasing, memory objects and unsafe contracts.
7. Decide Managed<T> reachability, GC root lifecycle, reclamation/finalization and relocation.
8. Close Pin/self-referential types and their interaction with GC, layout and FFI.
9. Close Task/async suspension, cancellation, Send/Sync and thread migration.
10. Close FFI retention, callbacks, allocator and destruction boundaries.
11. Amend typed AST, CFG, IR memory, ABI and Smart Passing contracts to preserve approved facts.
12. Close evidence lifecycle, incremental invalidation and diagnostics.
13. Obtain Gate A/B acceptance before implementing ownership frontend/runtime.
14. Add positive/negative conformance fixtures only after owner approval.

## 6. Gate implications and guardrails

- AUTH-01 remains unresolved; this audit does not select Path A or Path B.
- Gate A GA-01…GA-16 remains open.
- Detailed GA-05 source Type/ABI contract remains open/blocking; ICP-1 Option A does not waive ownership or initialization proof.
- Gate B remains open.
- The P1-01 Place/ownership/initialization/Move/Borrow/Drop non-applicability proof is not established. In particular, scalar by-value Int64 does not by itself prove parameter call-entry initialization, absence of Drop, absence of unwind or absence of cleanup.
- 0083/0074/0090 v0.2 are Draft/Proposed new editions, not recovered source authorities or accepted implementation APIs.
- No borrow algorithm, lifetime syntax/elision, Copy policy, GC algorithm, root map, finalization policy, Pin guarantee, pointer provenance rule, unsafe operation or Send/Sync rule is approved here.
- Do not infer Cyrastra semantics from Rust, C++, Swift, Java or another language.
- Do not add placeholder targets or positive source fixtures.
- Do not change `main`.

## 7. Changelog

- **2026-12-23:** Added MEM-01…MEM-26 from registry/source-recovery evidence, archive traceability and 0074/0083/0090 draft boundaries. No production code, owner decision, source rule or gate status changed.
