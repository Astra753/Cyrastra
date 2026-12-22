<!-- CYR-DOC-0083 | v0.2 | New edition; original v0.1 owner-declared lost -->

# Cyrastra Place Model & Borrow Checking IR Contract Specification v0.2

- **Canonical ID:** CYR-DOC-0083
- **Version:** 0.2
- **Lifecycle:** Draft / Proposed
- **Source status:** Original v0.1 — Lost — Owner Declared. This v0.2 is a new edition, not a recovered or reconstructed copy of the original text.
- **Provenance:** New specification authored on 2026-12-19 from surviving summaries and the consolidated master archive v1.2, especially Ownership & Lifetime Resolution Phase 1 (§32), Ownership & Lifetime Resolution Phase 2 (§34), Core Semantics Integration Audit (§36), and the registry summary for CYR-DOC-0083. Existing proposals are preserved where useful but are not silently promoted to Accepted.
- **Related specifications:** CYR-DOC-0027 Ownership & Lifetime; CYR-DOC-0026 Control Flow & Execution Semantics; CYR-DOC-0050 Memory Model & Pointer Provenance; CYR-DOC-0075 Calling Convention & Function ABI; CYR-DOC-0076 Type Layout & Data Representation; CYR-DOC-0004 Cyrastra IR; CYR-DOC-0090 IR Memory/Pointer Semantics; CYR-DOC-0091 IR CFG; CYR-DOC-0092 IR Optimization; CYR-DOC-0093 Alias Analysis; CYR-DOC-0094 IR Type/Layout; CYR-DOC-0095 IR ABI.
- **Last updated:** 2026-12-19

> **Status notice:** This document establishes a working contract and a set of proposed invariants. It does not declare the Borrow Checker, IR, verifier, or compiler implemented. Items marked Proposed/Open require explicit review and owner approval before becoming normative language rules.

## 1. Purpose

This specification defines a shared semantic model for identifying storage locations, describing sublocations, tracking initialization and move state, representing borrow facts, and transferring the relevant guarantees from Ownership Analysis into Cyrastra IR.

Its primary goal is consistency: Type Checking, Control Flow Analysis, Ownership/Borrow Checking, Drop analysis, Smart Passing, and IR verification must refer to compatible notions of a place and its projections.

This document is not a complete replacement for the language-level Ownership & Lifetime specification, the memory/pointer provenance specification, or the Cyrastra IR instruction specification. It defines their shared boundary.

## 2. Scope and non-goals

### 2.1 In scope

- Place identity and roots.
- Projection paths and place overlap.
- Access kinds and mutability checks.
- Initialization, partial initialization, and move tracking.
- Borrow facts, regions, and reborrowing relationships.
- CFG integration and dataflow obligations.
- Drop obligations and cleanup facts.
- Semantic facts that must survive lowering into IR.
- Verifier requirements and conformance-test categories.

### 2.2 Explicit non-goals

This specification does not finalize:
- the complete source grammar for references, fields, indexing, patterns, or assignments;
- the full NLL/fixed-point algorithm or its complexity bounds;
- the complete alias/provenance model for raw pointers, unions, FFI, or interior mutability;
- the final Pin/self-referential type contract;
- panic strategy, async cancellation, or runtime cleanup policy;
- exact Cyrastra IR opcodes, serialization format, or ABI representation;
- Smart Passing strategy selection.

These topics remain governed by their respective specifications and open decisions.

## 3. Terminology

**Place** — a semantic designation of a storage location that can be read, written, borrowed, moved from, initialized, or destroyed. A Place is not itself a raw pointer and does not imply that an address has been materialized.

**Place Root** — the base storage identity from which a Place is derived, such as a local binding, parameter, temporary, static item, or a dereferenceable reference/pointer value.

**Projection** — a typed step from a root or another projected place to a sublocation, such as a field or tuple element.

**Place Path** — a root plus an ordered sequence of projections.

**Move Path** — a Place Path tracked for initialization and move state. The exact granularity and parent/child normalization rules are Proposed.

**Borrow** — a temporary access capability derived from a Place without transferring ownership.

**Borrow Region** — the set of CFG program points over which a borrow is required to remain valid and enforce its access restrictions.

**Drop Obligation** — the responsibility to destroy an initialized owned value exactly once, unless responsibility is transferred by Move or consumed by a defined destruction operation.

**Overlap** — a relation describing whether two Place Paths can designate intersecting storage.

## 4. Place identity and representation

### 4.1 Abstract model

A Place is identified by:
1. a stable root identity within the current compilation unit/function context;
2. an ordered projection sequence;
3. the resolved type and access properties of the resulting location;
4. the semantic provenance needed to validate the access.

A conceptual representation is:

```text
Place {
    root_id
    projections[]
    resolved_type
    mutability
    provenance
}
```

This is a conceptual model, not an approved public API or serialized schema.

Place identity must not be inferred solely from a machine address. Distinct semantic places may be lowered to the same address only where the language memory/aliasing contract permits it; conversely, an address calculation does not by itself prove semantic identity or disjointness.

### 4.2 Place roots

Candidate root categories:
- local variable or parameter;
- compiler-created temporary;
- static/global storage;
- captured closure storage;
- dereference of a reference or pointer;
- a field/element reached through another Place.

The root identity must remain stable for the duration of the relevant analysis and lowering pipeline. Its scope and cross-function representation are Open.

### 4.3 Projection kinds

The following projection kinds are proposed as the initial model:

| Projection | Meaning | Initial analysis rule |
|---|---|---|
| Field(field_id) | Struct/class field selection | Distinct fields may be disjoint when layout and type rules prove it |
| TupleIndex(index) | Tuple element selection | Distinct fixed indices may be disjoint |
| ConstantIndex(index) | Element at a statically known index | Disjointness may be proven for supported fixed-size aggregates |
| DynamicIndex(index_value) | Element selected by a runtime value | Conservatively MayOverlap unless a stronger proof exists |
| Dereference(reference_kind) | Place reached through a reference/pointer | Requires provenance and alias evidence; raw pointer cases are not assumed safe |
| Downcast(variant_id) | Payload of a selected enum/variant case | Availability depends on a proven active variant |
| Opaque/Unresolved | Projection not yet safely classified | Must not be treated as disjoint |

The final supported projection set depends on the type system, enum model, array/slice model, class model, and pointer provenance rules.

### 4.4 Place well-formedness

A projection is well-formed only if:
- the base Place has a resolved type;
- the projection is valid for that type;
- the resulting type is known or represented by an explicit error state;
- required bounds, mutability, and provenance constraints are satisfied.

An unresolved or invalid projection must produce a diagnostic; it must not be silently converted into an unrelated Place.

## 5. Place overlap and alias relations

### 5.1 Required relation

The analysis must be able to distinguish at least:
- **MustAlias** — both paths designate the same semantic storage;
- **Disjoint** — the paths are proven not to overlap;
- **MayOverlap** — overlap is possible or cannot be ruled out;
- **Unknown** — required evidence is unavailable or invalid.

The exact lattice and whether Unknown is separate from MayOverlap remain Open. Until resolved, both must be treated conservatively for safety checks.

### 5.2 Initial conservative rules

- Identical root and identical projections denote the same Place.
- Distinct fields of the same aggregate may be Disjoint only when the type/layout contract proves non-overlap and no union/overlay rule applies.
- Distinct tuple indices are Disjoint when the tuple representation guarantees distinct fields.
- Different constant indices of a supported fixed-size array are Disjoint.
- Dynamic indices are MayOverlap unless index-range analysis proves disjointness.
- A whole aggregate overlaps its projections.
- An unknown dereference or raw-pointer projection is not assumed disjoint from another pointer-derived Place.
- Union-like overlays, unsafe pointer arithmetic, FFI aliases, and interior mutability require dedicated rules; the default is conservative overlap.

No optimization or borrow-checking pass may upgrade MayOverlap/Unknown to Disjoint without explicit, valid evidence.

### 5.3 Evidence and invalidation

Any nontrivial Disjoint or MustAlias conclusion must identify its evidence source and validity scope. Evidence may depend on type layout, constant values, bounds checks, control-flow facts, or alias analysis. If a dependency changes, the conclusion must be invalidated or recomputed.

The concrete evidence schema belongs to the Alias Analysis and IR Memory specifications; this document requires traceability but does not define that schema.

## 6. Access kinds

The semantic pipeline must distinguish at least these operations:

| Access kind | Required semantic check |
|---|---|
| Read | Place is initialized and readable; no conflicting active exclusive borrow |
| Write | Place is writable; access does not violate active borrow restrictions |
| Move | Source is initialized and movable; ownership and Drop obligation are transferred |
| SharedBorrow | Place is initialized and shared access is permitted |
| MutableBorrow | Place is initialized, writable, and exclusively borrowable for the relevant region |
| Reborrow | Parent borrow permits the derived access; parent restrictions are preserved |
| Initialize | Target is not already initialized in a way that would leak or double-drop a value |
| Drop | A live Drop obligation exists for the value/field being destroyed |
| AddressOf | Address/provenance and escape restrictions are satisfied |
| RawAccess | An explicit unsafe contract governs validity, aliasing, alignment, and lifetime |

A physical load/store or address calculation is not sufficient evidence that the corresponding semantic access was legal.

## 7. Initialization and Move Paths

### 7.1 State model

Initialization is tracked at a granularity sufficient to distinguish partially initialized aggregates and field-level moves.

A proposed per-Move-Path state set is:
- **Initialized** — a valid value is present;
- **Uninitialized** — no valid value is present;
- **MaybeInitialized** — incoming CFG paths disagree or the analysis cannot prove a single state.

Aggregate state may be derived from its tracked children, but the exact parent/child propagation rules remain Open. A partially initialized aggregate must be represented explicitly; it must not be collapsed to Initialized.

### 7.2 Move

A successful Move:
1. requires the source Place to be initialized and movable;
2. transfers the value's ownership to the destination or consumer;
3. marks the moved source path Uninitialized;
4. transfers the associated Drop Obligation;
5. updates affected parent aggregate states;
6. prevents subsequent reads, moves, or drops from the moved source until valid reinitialization.

Move does not mean a physical byte copy or pointer transfer. Its machine representation is selected later and must preserve the semantic result.

### 7.3 Partial move

Moving a field may leave sibling fields initialized if the aggregate's type and Drop contract permit field-sensitive handling. Access to the whole aggregate or methods requiring a complete self must be rejected while required fields are uninitialized.

For aggregates with custom Drop behavior, packed/overlapping layout, union-like fields, or invariants spanning multiple fields, partial move may need to be prohibited. The precise eligibility matrix is Open.

### 7.4 Reinitialization

A moved or uninitialized path may become Initialized only after a valid initialization operation. On every reachable path, a read or Drop must be preceded by a valid initialization that dominates the operation or is otherwise proven by the dataflow analysis.

A merge of Initialized and Uninitialized incoming states yields MaybeInitialized unless a stronger path-sensitive proof is retained.

## 8. Borrow facts and regions

### 8.1 Minimum borrow fact

The ownership analysis must preserve enough information to identify:
- borrow identity;
- borrowed Place;
- access mode (shared or mutable);
- creation point;
- region/use points;
- source lifetime/owner constraints;
- parent borrow for reborrows, if any;
- escape/capture constraints where relevant;
- evidence and diagnostics for rejected conflicts.

A conceptual record is:

```text
BorrowFact {
    borrow_id
    place_path
    access_mode
    origin_point
    region
    parent_borrow_id?
    escape_constraints
}
```

This is illustrative, not a finalized API.

### 8.2 Shared and mutable access

Multiple shared borrows may coexist where their regions and Place overlap rules permit. A mutable borrow requires exclusive access to the borrowed Place for its active region, subject to the final field-sensitive and interior-mutability rules.

A borrow does not transfer ownership and cannot outlive its owner/source borrow. Physical representation, including whether a reference is passed in a register or memory, does not extend its region.

### 8.3 NLL

Borrow regions are defined over CFG program points, not merely lexical source blocks. The analysis must account for all reachable uses, control-flow merges, loops, calls, aggregate storage, closure captures, and suspension points.

The exact liveness and fixed-point algorithm is Open. A borrow may end after its final required use only when no reachable path, call contract, stored value, or asynchronous state retains a use.

### 8.4 Reborrowing

A reborrow derives a temporary borrow from an existing borrow:
- it does not create independent ownership;
- it cannot outlive the parent borrow;
- a mutable reborrow suspends incompatible use through the parent for the relevant region;
- the derived access mode must be permitted by the parent;
- nested reborrows must preserve the complete parent-child restriction chain.

The detailed lifetime inference and reborrow rules remain subject to Ownership & Lifetime and Trait/Function signature contracts.

### 8.5 Async and suspension

Every suspension point must be visible to the ownership analysis. A borrow crossing suspension is accepted only if the owner remains valid and the relevant movement/pinning contract is satisfied. This document does not finalize Pinning, Task migration, cancellation, or async state-machine layout.

## 9. Drop obligations

### 9.1 Invariant

Every successfully initialized owned value has exactly one active Drop Obligation, unless its type has no Drop behavior or the obligation is consumed/transferred by a defined operation.

### 9.2 Transfer and partial destruction

- Move transfers the obligation to the destination.
- A moved-from Place has no obligation for the moved value.
- Partial move splits or updates aggregate cleanup responsibility so that only still-initialized fields are destroyed.
- Explicit destruction consumes the corresponding obligation.
- Reinitialization creates a new obligation for the newly initialized value.
- A cleanup path must not execute an obligation more than once or omit a required obligation.

The exact destruction order, panic-unwind behavior, abort behavior, and cancellation cleanup are defined by Runtime/Ownership specifications and remain Open here.

### 9.3 CFG cleanup facts

Normal return, early return, loop exits, propagated errors, panic-unwind paths, and async cancellation paths must carry sufficient cleanup facts for the applicable runtime contract. The IR must not lose the initialized-field state needed to generate correct cleanup.

## 10. CFG and dataflow contract

The CFG consumed by Ownership Analysis must expose or encode:
- reads, writes, moves, borrows, reborrows, initialization and Drop operations;
- control-flow edges and merge points;
- loop back-edges;
- diverging/unreachable paths;
- function exits and cleanup edges;
- async suspension points and resume/cancel continuations where represented.

The analysis must be conservative across all reachable paths. At merge points, it must not claim a Place is initialized, movable, uniquely borrowed, or disjoint unless the claim is valid for every represented incoming path or is retained as a sound path-sensitive fact.

The precise CFG node/opcode schema is owned by CYR-DOC-0091 and the core IR specification.

## 11. Ownership-checked IR boundary

### 11.1 Required guarantees

Before lowering to backend-facing IR, the compiler must have established or explicitly diagnosed:
- every safe read is from an initialized Place;
- every Move is legal and updates initialization state;
- every borrow/reborrow satisfies access and lifetime constraints;
- conflicting accesses are rejected or justified by an explicit unsafe contract;
- Drop obligations are neither duplicated nor silently lost;
- partial initialization is represented sufficiently for correct cleanup;
- source provenance remains traceable for diagnostics;
- async suspension facts required by the current semantic contract are preserved.

### 11.2 What IR must preserve

IR must preserve the semantic consequences needed by later passes, including:
- value and storage identity where semantically observable or needed for correctness;
- Move/Copy and initialization effects;
- alias/borrow constraints required by memory semantics;
- Drop/cleanup obligations;
- control-flow and suspension relationships;
- source provenance for diagnostics and debugging.

The IR need not preserve every frontend data structure or every temporary analysis artifact. It must preserve an equivalent, verifiable representation of every fact on which later correctness depends.

### 11.3 Verifier

An IR verifier must reject malformed or inconsistent ownership metadata, including:
- use of a value/place that is not initialized on all required paths;
- duplicated or missing Drop obligations;
- invalid Move state transitions;
- borrow regions that exceed owner/parent regions;
- incompatible overlapping accesses not justified by the semantic contract;
- stale analysis evidence after a dependent transformation;
- loss of required cleanup or suspension facts.

The verifier's exact pass placement, diagnostics format, and interaction with optimizer invalidation are assigned to CYR-DOC-0088, CYR-DOC-0089, CYR-DOC-0092 and CYR-DOC-0093.

## 12. Diagnostics

The legacy registry summary reserves the diagnostic family CYR5101–CYR5112 for this specification. Exact code-to-condition mapping is not present in the surviving source and must not be invented. The new edition must define the mapping after diagnostic ownership is reconciled with CYR-DOC-0008.

Minimum diagnostic conditions:
- read/move/drop from an uninitialized or moved Place;
- use of a partially initialized aggregate where whole-value access is required;
- conflicting shared/mutable borrow;
- invalid or escaping reborrow;
- borrow that may outlive its owner;
- unsupported or potentially overlapping dynamic-index borrow;
- invalid partial-move/Drop state;
- missing, duplicated, or inconsistent cleanup obligation;
- borrow crossing suspension without sufficient lifetime/pinning proof;
- invalid raw-pointer access outside its unsafe contract.

Diagnostics should identify the access site and, where available, the conflicting borrow/move/initialization origin and relevant CFG path.

## 13. Cross-specification authority

| Concern | Primary authority | This specification's role |
|---|---|---|
| Source-level ownership, Move/Copy, lifetime rules | CYR-DOC-0027 | Defines the shared Place/borrow representation contract |
| Control-flow semantics | CYR-DOC-0026 | Requires CFG facts needed for dataflow |
| Pointer validity and provenance | CYR-DOC-0050 | Consumes the approved provenance/alias rules |
| Type and field validity | CYR-DOC-0025, CYR-DOC-0076 | Requires resolved types/layout before projection reasoning |
| Core IR instructions | CYR-DOC-0004, CYR-DOC-0089 | Defines what semantic effects IR must preserve |
| CFG and dominance | CYR-DOC-0091 | Owns CFG representation and structural invariants |
| Memory/alias analysis | CYR-DOC-0090, CYR-DOC-0093 | Owns target-independent memory and alias evidence details |
| IR layout and ABI | CYR-DOC-0094, CYR-DOC-0095 | Owns IR-level layout/calling convention constraints |
| Optimization and invalidation | CYR-DOC-0092 | Owns analysis preservation/invalidation across transforms |
| Physical passing strategy | CYR-DOC-0074 | May not alter the semantic facts defined here |

No downstream specification may redefine source-level ownership semantics. If two documents conflict, the conflict must be recorded and resolved through an explicit decision; it must not be hidden by choosing whichever representation is more convenient for code generation.

## 14. Open decisions

| ID | Question | Status |
|---|---|---|
| PLACE-001 | Canonical Place root categories and identity scope | Open |
| PLACE-002 | Final projection set and downcast semantics | Proposed |
| PLACE-003 | Alias relation lattice and Unknown vs MayOverlap | Open |
| PLACE-004 | Field-sensitive disjointness and layout restrictions | Proposed |
| PLACE-005 | Dynamic index/slice overlap proofs | Open |
| PLACE-006 | Move Path granularity and parent/child state propagation | Open |
| PLACE-007 | MaybeInitialized representation and path sensitivity | Proposed |
| PLACE-008 | Partial move eligibility for custom Drop, Class and union-like types | Open |
| PLACE-009 | BorrowFact schema and region representation | Proposed |
| PLACE-010 | NLL fixed-point/liveness algorithm and complexity limits | Open |
| PLACE-011 | Reborrow parent suspension and nested reborrow rules | Proposed |
| PLACE-012 | Call escape summaries and interprocedural borrow facts | Open |
| PLACE-013 | Drop obligation representation and cleanup edge contract | Open |
| PLACE-014 | Panic/unwind/abort/cancellation cleanup interaction | Open |
| PLACE-015 | Async suspension and Pin integration | Open |
| PLACE-016 | Raw pointer, FFI, interior mutability and unsafe alias model | Open |
| PLACE-017 | Ownership metadata representation in Cyrastra IR | Open |
| PLACE-018 | IR verifier placement and transformation invalidation | Open |
| PLACE-019 | Diagnostic mapping for CYR5101–CYR5112 | Open |
| PLACE-020 | Incremental compilation cache validity for Place/Borrow facts | Open |
| PLACE-021 | Distinguish a Class handle Place from the allocation/object Places reached through aliases | Open |
| PLACE-022 | Define when field-sensitive disjointness remains valid across Class aliases and interior-mutability boundaries | Open |
| PLACE-023 | Define the ownership/alias evidence required for dereference projections through safe references vs raw pointers | Open |
| PLACE-024 | Define how Drop obligations are represented for partially moved aggregates with custom Drop or invariant-bearing fields | Open |
| PLACE-025 | Define the exact semantic facts and proof dependencies that must survive each IR transformation | Open |

## 15. Conformance requirements

A conformance suite must include positive and negative cases for:

1. Local, parameter, temporary, field, tuple and supported index Places.
2. Same-place, whole-aggregate/field, distinct-field and dynamic-index overlap.
3. Shared borrow coexistence and conflicting mutable borrow.
4. Reborrow chains, parent suspension, and region termination at last use.
5. Branch merges where initialization/move state differs.
6. Move followed by use, valid reinitialization, and repeated use in loops.
7. Partial move from aggregates with and without custom Drop.
8. Exactly-once Drop across normal return, early exit, and error propagation.
9. Borrow escape through return, closure capture, aggregate storage, and calls.
10. Borrow crossing async suspension with valid/invalid lifetime and pinning conditions.
11. Unsafe/raw-pointer boundaries where safe aliasing proof is unavailable.
12. IR verifier rejection of missing, duplicated, or stale ownership facts.
13. Optimizer transformations that preserve facts and transformations that must invalidate them.
14. Deterministic diagnostics with source provenance.

Each test must state whether it validates a source-language rule, analysis result, IR invariant, or verifier behavior. A passing test does not by itself promote a Proposed rule to Accepted.

## 16. Acceptance gates

This specification may be considered ready for owner review only when:
- every Open decision has an explicit resolution or a documented deferral;
- Place/Projection rules are reconciled with Type, Ownership, Control Flow and Pointer Provenance;
- partial initialization and Drop obligations have one consistent data model;
- CFG and IR ownership metadata contracts are agreed with the IR specifications;
- verifier rules and conformance tests are defined;
- all proposals are clearly distinguished from accepted language decisions.

Implementation status remains **Not established** until source code and executable tests provide evidence.

## 17. Changelog and provenance

- **v0.1:** Original standalone specification declared lost by the project owner on 2026-12-19. Its exact text is not available and is not reconstructed here.
- **v0.2:** New edition authored from surviving master-archive summaries and related ownership/IR integration sections. It consolidates the shared Place, Projection, Move Path, Borrow Fact, Drop Obligation and IR boundary contracts while preserving unresolved decisions as Open/Proposed.


## 18. Cross-specification review — 2026-12-19

This section records a review against the surviving consolidated archive text. It is an evidence-limited consistency review, not a claim that the full original specifications have been recovered or that implementation has been verified.

### 18.1 Evidence reviewed

| Source | Available evidence | Review result |
|---|---|---|
| CYR-DOC-0027 Ownership & Lifetime | Master archive §32, Phase 1 | Consistent at the level of Move/Copy, borrowing exclusivity, lifetime non-extension, field-sensitive borrowing proposal, partial move and Drop obligations |
| Ownership & Lifetime Phase 2 | Master archive §34 | Consistent with CFG Place Paths, conservative dynamic-index overlap, NLL, reborrowing, loop analysis, Pinning and cleanup as proposed concepts |
| CYR-DOC-0026 Control Flow & Execution | Master archive §36 integration table and CFG references | Compatible: Control Flow supplies CFG/merge/loop/suspension facts; exact CFG node/edge schema remains owned elsewhere |
| CYR-DOC-0004 Cyrastra IR | Master archive §36 and integration invariants | Compatible at boundary level: IR must preserve type, control flow, ownership effects and source mapping; exact instruction/metadata representation remains unresolved |
| CYR-DOC-0050 Pointer Provenance / Memory Model | Summary-level references only in available archive material | Not fully verifiable; raw pointer, provenance and unsafe alias details remain explicitly delegated |
| CYR-DOC-0076 Type Layout | Summary-level references and ownership/layout interactions | Not fully verifiable; field disjointness must remain conditional on approved layout guarantees |
| CYR-DOC-0090–0095 | Recovery-plan records and cross-reference summaries | New dependency contracts are not yet authored; no claim of full compatibility is made |

### 18.2 Consistency findings

- **CF-0083-01 — Ownership authority:** Consistent. The existing ownership material states that ownership checking precedes IR lowering and that backend/Smart Passing cannot redefine ownership semantics.
- **CF-0083-02 — Move and initialization:** Consistent. Move transfers ownership and Drop responsibility; moved-from storage is unavailable until valid reinitialization. Partial-move eligibility remains open.
- **CF-0083-03 — Borrowing and NLL:** Consistent at the conceptual level. Shared/mutable exclusivity, non-extended owner lifetime, CFG-based NLL and reborrow restrictions align. Exact algorithms remain open.
- **CF-0083-04 — CFG integration:** Consistent. The integration audit explicitly requires Control Flow to provide CFG, merge, exit and suspension facts to Ownership Analysis.
- **CF-0083-05 — Drop obligations:** Consistent as an invariant. Exactly-once cleanup and transfer on Move align with the existing ownership integration invariant; concrete partial-field cleanup and exceptional-path semantics remain open.
- **CF-0083-06 — IR preservation:** Consistent at the contract level. The integration audit requires preservation of types, control flow, ownership and source mapping. Exact metadata and verifier rules remain open.

### 18.3 Gaps requiring explicit decisions

- **GAP-0083-01 — Class handle vs object Place:** Existing ownership notes distinguish Class reference identity from Struct value semantics. This specification must distinguish the local Place containing a Class handle from dereferenced object storage and aliases to that allocation. See PLACE-021.
- **GAP-0083-02 — Field-sensitive borrowing through aliases:** Distinct field identifiers alone are insufficient when two roots may reach the same Class allocation or interior-mutability boundary. Disjointness requires valid object-identity and layout evidence. See PLACE-022.
- **GAP-0083-03 — Dereference provenance:** Safe-reference dereferences and raw-pointer dereferences must not share an assumed proof model. See PLACE-023.
- **GAP-0083-04 — Partial Move and custom Drop:** Existing source material leaves partial move and Drop order partly Proposed/Open. The eligibility matrix and cleanup representation must be resolved before treating the rule as normative. See PLACE-024.
- **GAP-0083-05 — IR transformation preservation:** The IR must retain equivalent proofs/facts or invalidate dependent analyses when a transformation changes their premises. See PLACE-025 and CYR-DOC-0092.

### 18.4 Review disposition

No direct contradiction was established between the v0.2 draft and the surviving archive evidence reviewed above. This is a **provisional consistency result**, not proof of full specification compatibility: the complete originals for several dependent documents are unavailable, and the relevant IR, pointer-provenance and layout contracts are not yet independently formalized.

The v0.2 document remains Draft / Proposed. PLACE-001…PLACE-025 remain open unless separately resolved and accepted by the project owner.


## 20. P1-01 semantic fact producer matrix — 2026-12-22

The [Frontend Semantic Fact Producer Matrix](../Cyrastra_P1_01_Frontend_Semantic_Fact_Producer_Matrix_2026-12-22.md) maps canonical Place, initialization/Move, borrow/reborrow and Drop facts to their semantic authorities and producer responsibilities. It clarifies that this specification defines the shared Place/borrow/ownership-to-IR contract, while source-level ownership/lifetime rules remain under CYR-DOC-0027 and the applicable language authorities. It does not claim that a Place/ownership analysis pass exists.

PLACE-001…019 remain Open/Proposed as listed in §14. In particular Place identity, MovePath granularity, BorrowFact/region schema, NLL, Drop/cleanup representation and verifier placement remain unresolved. No Place API or implementation is approved by this cross-link.
