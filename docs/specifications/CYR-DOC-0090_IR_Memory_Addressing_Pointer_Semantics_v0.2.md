<!-- CYR-DOC-0090 | v0.2 | New edition; original v0.1 owner-declared lost -->

# Cyrastra IR Memory, Addressing & Pointer Semantics Specification v0.2

- **Canonical ID:** CYR-DOC-0090
- **Legacy ID:** 94117
- **Version:** 0.2
- **Lifecycle:** Draft / Proposed
- **Source status:** Original v0.1 — Lost — Owner Declared. This v0.2 is a new edition, not a recovered or reconstructed copy.
- **Provenance:** Authored on 2026-12-19 from the surviving registry summary, Source Verification Matrix, and integration constraints in master archive v1.2 §§36, 38 and 39 as represented in the current repository records. The independent original specification text is unavailable.
- **Related specifications:** CYR-DOC-0004 Cyrastra IR; CYR-DOC-0027 Ownership & Lifetime; CYR-DOC-0050 Memory Model & Pointer Provenance; CYR-DOC-0051 Unsafe Code & Safety Contracts; CYR-DOC-0076 Type Layout & Data Representation; CYR-DOC-0083 Place Model & Borrow Checking IR Contract; CYR-DOC-0088 Frontend–IR Boundary & Lowering Contract; CYR-DOC-0089 IR Core Instruction Set & Value Model; CYR-DOC-0091 IR CFG & Dominance; CYR-DOC-0092 IR Optimization; CYR-DOC-0093 Alias Analysis; CYR-DOC-0094 IR Type/Layout; CYR-DOC-0095 IR ABI; CYR-DOC-0096 Instruction Selection & Code Generation.
- **Last updated:** 2026-12-19

> **Status notice:** This document proposes an IR-level memory and pointer contract. It does not establish that the language memory model, unsafe rules, IR, verifier, or compiler are implemented. Rules marked Proposed/Open require review and owner approval before becoming normative.

## 1. Purpose

This specification defines the IR-level contract for memory objects, addresses, pointer-like values, address formation, memory accesses, and the provenance and access facts required to reason about them safely and correctly.

It establishes distinctions that later compiler stages must not collapse:

- an SSA value is a value in the IR dataflow model;
- a Place is a semantic storage designation;
- an Address is a representation-level designation of a location;
- a Memory Object is the storage entity whose identity and lifetime govern accesses;
- a Pointer is a typed or otherwise classified value that may designate, derive from, or refer to an address under a provenance contract.

These concepts may be related, but they are not interchangeable. In particular, different SSA IDs, pointer values, or computed addresses do not by themselves prove that accesses are disjoint.

## 2. Scope and non-goals

### 2.1 In scope

- Memory Object identity and lifetime references.
- The distinction between Place, Address, Pointer, SSA Value, and Memory Object.
- Address formation and derivation.
- Pointer provenance and derivation constraints.
- Load/store and other memory-effect semantics.
- Access permissions, mutability, alignment, and address-space metadata.
- Conservative alias-related requirements exposed to later analyses.
- Verifier obligations and transformation preservation requirements.

### 2.2 Explicit non-goals

This specification does not finalize:
- the complete source-language pointer/reference syntax or ownership rules;
- the full abstract machine memory model, data-race rules, or concurrency ordering;
- the complete unsafe-code contract or FFI pointer rules;
- the exact alias-analysis algorithm or its precision guarantees;
- the complete IR opcode inventory or serialization format;
- target-specific physical pointer representation, register classes, or machine addressing modes;
- aggregate layout, field offsets, padding, or ABI classification;
- the semantics of atomics, volatile accesses, memory-mapped I/O, or fences;
- a universal rule that all pointers are non-null, dereferenceable, or in-bounds.

Those matters remain with the designated language, layout, concurrency, ABI, alias-analysis, and backend specifications.

## 3. Terminology and identity domains

**SSA Value** — an IR dataflow value defined according to CYR-DOC-0089. It may contain an integer, aggregate, pointer-like representation, or other typed value.

**Place** — a semantic storage designation governed by CYR-DOC-0083. A Place does not imply that a machine address has been materialized.

**Memory Object** — an abstract storage entity with an identity and a validity/lifetime domain. Examples may include a local allocation, global object, heap allocation, static object, or externally supplied storage. The final object taxonomy is Open.

**Address** — a representation-level location designator used by memory operations. An Address is not necessarily a source-language pointer value and need not be exposed as one.

**Pointer** — a value interpreted under a pointer type/address-space and provenance contract. Its bits alone do not necessarily capture all semantic validity facts.

**Pointer Provenance** — the authority/evidence connecting a pointer or derived address to the storage object(s) and range(s) it is permitted to designate or access.

**Access** — a memory operation with a kind, width/extent, alignment requirement, permissions, and observable effects.

**Alias** — a relationship between memory accesses or locations indicating that they may designate overlapping storage.

**Address Space** — an IR-level classification for a pointer/address domain. Its meaning and mapping to targets are not finalized here.

**Access Evidence** — validated facts required to justify an access, such as provenance, bounds, alignment, initialization, mutability, or unsafe authorization.

## 4. Core identity model

### 4.1 Non-equivalence invariant

The following identities must remain distinct:

| Domain | Identifies | Does not establish by itself |
|---|---|---|
| SSA Value ID | One IR dataflow definition | Unique storage, non-aliasing, object lifetime |
| Place ID/path | A semantic storage designation | A concrete address or physical allocation |
| Memory Object ID | An abstract storage entity | A particular machine address |
| Address value | A computed location representation | Valid provenance, bounds, initialization, exclusivity |
| Pointer value | A pointer-like value under a type/address-space contract | That dereference is legal or that two pointers are disjoint |

An implementation may encode several of these concepts using the same machine bits or internal handle, but the semantic distinctions and required evidence must remain recoverable wherever later correctness depends on them.

### 4.2 Memory Object identity

A memory object must have an identity stable for the scope in which analyses rely on it. Identity must not be inferred solely from:
- the current numeric address;
- an SSA definition ID;
- a source variable name;
- a type ID;
- an allocation-site ID without an allocation-instance distinction.

Two dynamic allocations from the same allocation site are not automatically the same object. Conversely, two pointers derived through different expressions may designate the same object or overlapping ranges.

Object identity scope, lifetime tokens, object reuse, stack-slot reuse, and object relocation are Open and must be reconciled with runtime and provenance rules.

### 4.3 Object lifetime

An access is valid only while its target object is alive under the governing language/runtime contract. Ending a source variable's lexical scope, ending an allocation's lifetime, ending a borrow, and reusing a physical stack slot are distinct events.

A compiler transformation may reuse storage only if it preserves observable lifetime, destructor, pointer-provenance, and aliasing semantics. The exact lifetime model is owned jointly by CYR-DOC-0050, Ownership & Lifetime, and the runtime contract.

## 5. Place-to-memory mapping

A Place is a semantic designation; its mapping to memory may be:
- directly addressable;
- represented in SSA without an addressable allocation;
- materialized only when an operation requires an address;
- split or combined by legal representation transformations;
- represented indirectly through a handle or runtime-managed object.

Lowering may change the physical representation, but it must preserve all semantic facts required by subsequent accesses, ownership checks, diagnostics, and observable behavior.

The mapping from a Place root/projection to Memory Object identity and byte/range extent must be explicit or conservatively unknown wherever memory reasoning depends on it. Place overlap rules remain owned by CYR-DOC-0083; byte-range overlap and pointer-derived alias relations belong to this specification and CYR-DOC-0093.

## 6. Address formation and derivation

### 6.1 General requirements

Address formation computes or obtains an Address from a valid source designation. It must not silently manufacture access authority.

A valid address-formation operation must preserve or explicitly produce the facts needed to determine:
- source Place or Memory Object relation;
- derived offset/range, if known;
- address space;
- alignment guarantee, if any;
- provenance/derivation relationship;
- whether the result may escape or be stored;
- whether the result is permitted for safe or only unsafe use.

The exact IR operation names and operand schema are Open.

### 6.2 Derivation

A derived pointer/address must retain a traceable relationship to its source provenance, unless the governing memory model explicitly permits provenance to be discarded or reconstructed.

Pointer arithmetic, field projection, array indexing, slice indexing, casts, integer conversions, and address-space conversions may have different validity rules. They must not be treated as interchangeable derivations.

An offset calculation does not by itself prove that the resulting pointer is in-bounds or dereferenceable. Bounds and object-range evidence must be independently available where required.

### 6.3 Integer/pointer conversions

Conversions between pointers and integers are not assumed to preserve provenance, dereferenceability, or object identity. Whether and under what unsafe contract provenance can be retained, reconstructed, exposed, or lost is delegated to CYR-DOC-0050 and CYR-DOC-0051.

No optimization may infer that an integer-derived pointer is valid merely because its numeric value resembles a previously observed address.

## 7. Pointer provenance and access authority

### 7.1 Required conceptual facts

Where relevant, provenance evidence must be able to describe:
- originating Memory Object or a conservative set of possible objects;
- permitted byte/range extent, if known;
- derivation chain or equivalent validated relation;
- lifetime/validity scope;
- access permissions or restrictions;
- address-space constraints;
- whether the provenance is known, conditional, unknown, or invalidated.

This is a conceptual evidence model, not an approved serialized schema or API.

### 7.2 Unknown provenance

Unknown provenance must be treated conservatively. It does not prove that a pointer is invalid in every context, but it cannot justify optimizations that require stronger facts such as disjointness, in-bounds access, or non-escape.

An unsafe operation may rely on an explicit unsafe contract, but unsafe status does not authorize the optimizer to invent facts absent from that contract.

### 7.3 Provenance and ownership are separate

Ownership/borrow facts determine semantic permissions and lifetimes at the language level. Pointer provenance determines which storage an address/pointer may designate under the memory model. Neither domain replaces the other.

A pointer with valid provenance may still violate a borrow/exclusivity rule. A borrow-checked Place may still require address/provenance validation after lowering. The compiler must preserve both sets of constraints where applicable.

## 8. Memory access semantics

### 8.1 Access descriptor

Every memory access must have enough information, directly or through validated metadata, to establish:
- access kind (at minimum read/load or write/store);
- target Address or Place-derived location;
- access extent/width or a typed access shape;
- required alignment and any proven alignment;
- address space;
- provenance/access evidence;
- relevant effects and ordering constraints;
- initialization and mutability requirements where applicable.

The precise schema is Open. Missing metadata must not be interpreted as proof of the strongest possible guarantees.

### 8.2 Load/read

A load reads from the designated memory range. It is valid only when the target is live and accessible, the range is valid, required alignment and type/access rules hold, and the value is initialized according to the governing semantics.

A load may have effects beyond producing an SSA value. It must not be classified as pure solely because its result is an SSA Value.

### 8.3 Store/write

A store writes to the designated memory range. It is valid only when the target is live and writable, the range and alignment requirements hold, and ownership/borrow/mutability rules permit the write.

A store may change initialization state and Drop obligations. Those semantic effects must be represented or preserved according to CYR-DOC-0083 and CYR-DOC-0088.

### 8.4 Copying memory

Bulk copy, move, fill, aggregate load/store, and intrinsic memory operations may have distinct overlap, initialization, ownership, and observability rules. They must not be lowered to one another unless the transformation proves semantic equivalence.

The exact operation set and overlap constraints are Open and belong in the concrete opcode and runtime contracts.

### 8.5 Access extent

The accessed byte range or typed extent must be known or conservatively represented. A pointer's nominal type alone does not necessarily establish the full accessible range, especially for dynamic arrays, slices, flexible objects, unions, or FFI memory.

## 9. Mutability, permissions, and exclusivity

Memory access permissions must be consistent with:
- source-level mutability;
- active shared/mutable borrow constraints;
- unsafe access contracts;
- runtime-managed/interior-mutable object rules;
- FFI and external-memory rules.

A physical writable address does not imply semantic permission to write. A read-only pointer representation does not necessarily prove that no other alias can mutate the underlying object.

The exact permission lattice and its relation to atomics, interior mutability, and concurrency are Open. CYR-DOC-0083 owns safe borrow/exclusivity rules; CYR-DOC-0050/0051 own language memory and unsafe contracts; CYR-DOC-0093 owns alias-analysis results.

## 10. Alignment, extent, and address spaces

### 10.1 Alignment

An access must satisfy the alignment requirement imposed by its type/layout and operation contract, unless an explicitly defined unaligned operation is used.

The compiler may use a stronger alignment only when supported by valid evidence. It must not infer alignment merely from a pointer type or a common target convention.

### 10.2 Extent and bounds

In-bounds status must be justified by the applicable object/range and indexing rules. Address arithmetic that overflows, leaves the permitted object range, or crosses a provenance boundary must be handled according to the language memory model; exact behavior is Open.

### 10.3 Address spaces

Address spaces are semantic/target interface metadata, not decorative type labels. Conversions between address spaces require explicit legality rules and may change access capabilities or target constraints.

The initial set of address spaces, default address space, and target mapping are Open. Backend-specific address-space numbers must not leak into the target-independent core IR without an explicit abstraction contract.

## 11. Effects, ordering, atomics, and volatile

Ordinary loads/stores must expose memory effects to the IR effect model defined by CYR-DOC-0089 and the optimizer contract in CYR-DOC-0092.

This document does **not** define atomic ordering, volatile semantics, fences, synchronization scopes, or memory-mapped I/O behavior. These must not be guessed from LLVM defaults or host-language conventions. Dedicated language/runtime/concurrency and IR operation specifications must define them before corresponding operations are considered normative.

Until those contracts exist:
- no atomic or volatile opcode semantics are implied here;
- no reordering guarantee is inferred beyond the established effect contract;
- unknown memory effects must be handled conservatively;
- transformations must not erase or strengthen ordering semantics without an explicit proof and owning specification.

## 12. Aliasing and memory dependence boundary

### 12.1 Conservative invariant

Different SSA IDs, different pointer values, different source expressions, different field paths, or different computed addresses do not by themselves prove non-aliasing.

The analysis must be able to represent at least:
- MustAlias;
- NoAlias/Disjoint, when proven;
- MayAlias/MayOverlap;
- Unknown.

Whether Unknown is a separate lattice element or is folded into MayAlias is Open. Until resolved, both are conservative.

### 12.2 Evidence authority

This specification defines memory facts that need to be represented, but it does not define the alias-analysis algorithm. CYR-DOC-0093 is the authority for alias-analysis results and memory-dependence reasoning.

A NoAlias conclusion must be supported by valid evidence, such as distinct live Memory Objects, disjoint validated ranges within one object, or a language-level rule that guarantees separation. The evidence's dependencies and validity scope must be traceable.

### 12.3 Invalidation

If a transformation changes pointer derivation, object identity, access extent, escape behavior, address space, or relevant control-flow facts, dependent provenance and alias evidence must be recomputed or invalidated.

A stale NoAlias fact must never be retained merely because the SSA value ID remains unchanged.

## 13. Unsafe operations and external memory

Unsafe operations may permit operations that safe typing/ownership rules reject, but they remain subject to the explicit unsafe contract and the language memory model.

External pointers, FFI pointers, callbacks, memory-mapped regions, and runtime-provided buffers may have provenance and lifetime rules not derivable from local IR structure. Such facts must enter the IR through explicit validated contracts or conservative unknown states.

This specification does not define FFI ownership transfer, callback lifetime, foreign aliasing, or the full unsafe block contract. CYR-DOC-0051 and the FFI/ABI specifications own those rules.

## 14. Transformation and optimization preservation

Any IR transformation that touches memory-related operations or facts must preserve semantic equivalence and maintain analysis validity.

At minimum, a transformation must consider whether it changes:
- Memory Object identity or lifetime;
- address derivation/provenance;
- access range, width, or alignment;
- read/write permissions;
- initialization, Move, or Drop effects;
- alias and memory-dependence facts;
- escape/capture behavior;
- address space;
- ordering/effect information.

The transformation must either:
1. preserve the relevant evidence and prove it remains valid; or
2. invalidate the affected evidence so dependent analyses/verifiers recompute it.

This requirement applies to scalar replacement, stack-slot reuse, load/store forwarding, common-subexpression elimination, code motion, dead-store elimination, memory promotion, inlining, and backend legalization. The exact pass-by-pass rules belong to CYR-DOC-0092 and CYR-DOC-0093.

## 15. Verifier requirements

An IR memory verifier should reject or conservatively classify:
- malformed memory operations with missing required operands or access descriptors;
- impossible or inconsistent address-space/type combinations;
- uses of invalidated provenance evidence;
- accesses whose required bounds/alignment/permission evidence is absent where the operation requires it;
- claims of NoAlias unsupported by evidence;
- transformations that retain stale memory facts;
- safe accesses that conflict with ownership/borrow facts supplied by the semantic pipeline;
- loss or duplication of initialization/Drop effects associated with stores, moves, or destruction;
- unsupported atomic/volatile semantics presented as if they were defined.

The verifier's exact phases, diagnostic codes, and integration with the global IR verifier remain Open and must be coordinated with CYR-DOC-0088, 0089, 0091, 0092, 0093, and 0094.

## 16. Cross-specification authority map

| Concern | Normative owner | Boundary |
|---|---|---|
| Source Place, projection, borrow, Move, initialization, Drop | CYR-DOC-0083 and language Ownership/Lifetime | Supplies semantic access facts; does not define concrete pointer provenance |
| Frontend-to-IR preservation | CYR-DOC-0088 | Requires relevant facts to survive lowering |
| SSA values, instructions, effects, terminators | CYR-DOC-0089 | Defines core IR structure, not the full memory contract |
| Memory objects, addresses, pointer derivation, access semantics | **CYR-DOC-0090** | This specification |
| CFG, dominance, reachability | CYR-DOC-0091 | Supplies control-flow facts |
| Optimization and pass invalidation | CYR-DOC-0092 | Must preserve or invalidate memory evidence |
| Alias analysis and memory dependence | CYR-DOC-0093 | Sole owner of alias-analysis conclusions |
| IR types, layout, alignment guarantees | CYR-DOC-0094 and language Type Layout | Supplies layout facts; does not infer provenance |
| Function ABI and call lowering | CYR-DOC-0095 and language ABI | Defines ABI pointer/aggregate constraints |
| Machine lowering and target-specific legality | CYR-DOC-0096/backend | Maps abstract memory operations to target mechanisms |
| Language memory model and pointer provenance | CYR-DOC-0050 | Defines language-level validity and provenance rules |
| Unsafe operations | CYR-DOC-0051 | Defines unsafe authorization and obligations |

A downstream document may refine a boundary but must not silently redefine another document's normative responsibility. Conflicts require an explicit cross-specification decision.

## 17. Open decisions

The following decisions are intentionally unresolved. IDs are stable references for review.

| ID | Priority | Decision |
|---|---|---|
| MEM-001 | P0 | Define the complete Memory Object taxonomy and identity scope. |
| MEM-002 | P0 | Define object lifetime, end-of-lifetime, storage reuse, and object relocation semantics. |
| MEM-003 | P0 | Define pointer provenance representation and derivation-chain requirements. |
| MEM-004 | P0 | Define safe reference vs raw pointer access evidence and conversion rules. |
| MEM-005 | P0 | Define pointer arithmetic, bounds, one-past, overflow, and range semantics. |
| MEM-006 | P0 | Define the canonical IR representation of Address and Pointer values. |
| MEM-007 | P0 | Define load/store access descriptor and typed-vs-byte access semantics. |
| MEM-008 | P0 | Define alignment guarantees, unaligned access operations, and verifier rules. |
| MEM-009 | P0 | Define address-space taxonomy, defaults, and target mapping. |
| MEM-010 | P0 | Define the relationship between Place projections, Memory Objects, byte ranges, and aliases. |
| MEM-011 | P0 | Define provenance behavior for pointer/integer casts and reconstruction. |
| MEM-012 | P0 | Define escape, capture, storage, and interprocedural provenance propagation. |
| MEM-013 | P0 | Define external/FFI pointer provenance and lifetime contracts. |
| MEM-014 | P1 | Define union, overlay, packed, and overlapping field access semantics. |
| MEM-015 | P1 | Define bulk memory copy/move/fill operations and overlap constraints. |
| MEM-016 | P1 | Define atomic, volatile, fence, and synchronization semantics with the concurrency model. |
| MEM-017 | P1 | Define Memory SSA or other explicit memory-dependence representation, if required. |
| MEM-018 | P0 | Define evidence dependencies and invalidation protocol for provenance and alias facts. |
| MEM-019 | P0 | Define verifier phase ownership and failure/diagnostic behavior. |
| MEM-020 | P1 | Define runtime-managed, GC-managed, pinned, and movable object interactions. |
| MEM-021 | P1 | Define pointer equality, ordering, hashing, and observability constraints. |
| MEM-022 | P1 | Define address-space casts and target-specific capability restrictions. |
| MEM-023 | P1 | Define memory intrinsic semantics and lowering requirements. |
| MEM-024 | P1 | Define the conformance suite for safe, unsafe, aliasing, bounds, alignment, and lifetime cases. |

## 18. Cross-specification review — 2026-12-19

### 18.1 Reviewed material

- CYR-DOC-0083 v0.2 — Place Model & Borrow Checking IR Contract.
- CYR-DOC-0084 v0.2 — Typed AST & Frontend IR.
- CYR-DOC-0088 v0.2 — Frontend–IR Boundary & Lowering Contract.
- CYR-DOC-0089 v0.2 — IR Core Instruction Set & Value Model.
- Registry and Source Verification Matrix summaries for CYR-DOC-0050, 0051, 0076, and 0091–0096.
- Recovery-plan dependency and scope statements.

The independent full originals for CYR-DOC-0050 and several downstream IR contracts are not available in the reviewed repository evidence. The master archive integration material is summary-level, not a substitute for those complete contracts.

### 18.2 Findings

| Finding | Result | Notes |
|---|---|---|
| CF-0090-01 | Consistent at contract level | SSA Value, Place, Address, and Memory Object are kept distinct; aligns with 0083/0089. |
| CF-0090-02 | Consistent at contract level | Place/borrow authority remains with 0083; 0090 defines pointer/memory representation boundary. |
| CF-0090-03 | Consistent at contract level | Lowering must preserve semantic facts; aligns with 0088. |
| CF-0090-04 | Consistent at contract level | Alias conclusions require evidence; aligns with PLACE-021…025 and 0089's non-alias assumptions. |
| CF-0090-05 | Dependency unresolved | Exact type/layout/alignment rules require 0094 and CYR-DOC-0076. |
| CF-0090-06 | Dependency unresolved | CFG-sensitive provenance and invalidation require 0091–0093. |
| CF-0090-07 | Dependency unresolved | ABI/FFI pointer representation requires 0095 and language ABI/FFI sources. |

**Result:** no direct contradiction was found in the available materials. This is **provisional consistency**, not a complete compatibility proof, formal verification, or approval of the proposed semantics.

### 18.3 Gaps requiring follow-up

- GAP-0090-01: no complete authoritative provenance model is currently available in the reviewed source set.
- GAP-0090-02: no agreed Memory Object identity/lifetime model is available.
- GAP-0090-03: byte-range aliasing and Place projection overlap need a formal shared boundary.
- GAP-0090-04: atomic/volatile/concurrency semantics are not sufficiently sourced; left Open.
- GAP-0090-05: exact memory opcodes, effects, and verifier phases are not yet defined.
- GAP-0090-06: target-independent address spaces and target mapping remain unresolved.
- GAP-0090-07: Memory SSA and pass invalidation contracts remain unresolved.
- GAP-0090-08: GC-managed, pinned, and movable object interactions need runtime/ownership decisions.

## 19. Required follow-up and conformance

Before this document can be considered stable:
1. Review MEM-001…MEM-024 and assign explicit Accepted/Rejected/Deferred decisions.
2. Compare the new draft with the complete CYR-DOC-0050 and CYR-DOC-0051 sources if they become available; otherwise author or update those contracts under their own recovery process.
3. Reconcile Place-to-object/range mapping with CYR-DOC-0083, including PLACE-021…PLACE-025.
4. Reconcile the concrete memory-operation inventory and effect descriptors with the existing CYR-DOC-0089 v0.2 draft.
5. Reconcile CFG, alias, layout, ABI, and optimization dependencies with the existing CYR-DOC-0091…0096 v0.2 drafts.
6. Specify verifier checks and evidence invalidation behavior.
7. Create executable conformance tests for provenance, aliasing, bounds, alignment, mutability, object lifetime, safe/unsafe access, and transformation preservation.

No implementation or passing test suite is claimed by this document.

## 20. Changelog and recovery record

### v0.2 — 2026-12-19
- Created a new edition after the owner-declared loss of v0.1.
- Used surviving registry and integration summaries; did not reconstruct or claim recovery of the original.
- Established a proposed IR memory/pointer conceptual contract and authority boundaries.
- Added MEM-001…MEM-024 as Open decisions.
- Recorded provisional cross-specification review and explicit evidence limitations.
- Lifecycle remains Draft / Proposed; implementation and conformance are not established.
