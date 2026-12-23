# Cyrastra — Nominal Types, Aggregates & Layout Closure Audit — 2026-12-23

**Status:** Non-normative source-authority and cross-specification closure audit. No source aggregate kind, nominal equality rule, field layout, object model, or ABI representation is approved.
**Branch:** develop
**Audited baseline:** 8eab422659a80cf36471bb9871ee1427e3e013e2

## 1. Scope and evidence boundary

Reviewed:
- `docs/Cyrastra_Document_Registry.md`;
- `docs/Cyrastra_GA05_Source_Type_Identity_and_Value_Semantics_Closure_Audit_2026-12-22.md`;
- `docs/Cyrastra_Constructors_Initialization_Semantics_Closure_Audit_2026-12-23.md`;
- `docs/Cyrastra_Methods_Receivers_Dispatch_Closure_Audit_2026-12-23.md`;
- `docs/Cyrastra_SmartPassing_ABI_Place_IR_Cross_Spec_Audit_2026-12-23.md`;
- `docs/specifications/CYR-DOC-0083_Place_Model_Borrow_Checking_IR_Contract_v0.2.md`;
- `docs/specifications/CYR-DOC-0084_Typed_AST_Frontend_IR_v0.2.md`;
- `docs/specifications/CYR-DOC-0088_Frontend_IR_Boundary_Lowering_Contract_v0.2.md`;
- `docs/specifications/CYR-DOC-0090_IR_Memory_Addressing_Pointer_Semantics_v0.2.md`;
- `docs/specifications/CYR-DOC-0094_IR_Type_System_Layout_Semantics_v0.2.md`;
- `docs/specifications/CYR-DOC-0096_IR_Instruction_Selection_Machine_Code_Generation_v0.2.md`;
- Gate A / Gate B readiness and P1-01 source-profile documents.

Registry state:
- CYR-DOC-0025 Type Semantics — Source Verification Unverified.
- CYR-DOC-0076 Type Layout & Data Representation — Source Verification Unverified.
- CYR-DOC-0077 Struct, Class & Object Model — Source Verification Unverified.
- CYR-DOC-0078 Constructors & Initialization — Source Verification Unverified.
- CYR-DOC-0083–0096 v0.2 editions are new archive-derived drafts; their v0.1 originals are marked Lost — Owner Declared.

The 0094 v0.2 draft explicitly says source-level class/object model, inheritance/dynamic dispatch, ownership, initialization and Drop are outside its scope; aggregate representation belongs to 0076/0077. It leaves aggregate kinds, field ordering, offsets, packing, bit-fields, zero-sized fields, reordering, zero-sized identity, dynamic-size metadata, enum/niche, class/object handle and union/overlap semantics open. 0083 v0.2 proposes field/tuple/index/downcast Place projections and field-sensitive move/overlap reasoning, but explicitly defers final projection, layout, union and partial-move eligibility rules. 0090 v0.2 requires provenance and memory facts but does not define source aggregate layout.

**Critical limitation:** standalone originals for 0025/0076/0077 were not available in the inspected repository tree. This is not a line-by-line audit of those originals and does not reconstruct their missing clauses.

## 2. Confirmed evidence vs unresolved design

| Evidence | Supported conclusion | Not established |
|---|---|---|
| Registry 0025/0076/0077 | Source type, source layout and Struct/Class/Object model have separate canonical authorities; all are Unverified | Any concrete source type/aggregate/layout rule |
| GA-05 audit | Source Type identity, logical IR Type, LLVM carrier and ABI classification must remain distinct; ICP-1 Option A direction accepted but detailed GA-05 remains Open/blocking | General aggregate type identity, field semantics, representation or layout |
| 0083 v0.2 | Draft Place model includes Field, TupleIndex, ConstantIndex, DynamicIndex and Downcast projection candidates; field disjointness requires layout proof | Final source field model, projection grammar, union/overlap policy or partial-move eligibility |
| 0084 v0.2 | Typed AST/IR needs stable typed identities and explicit semantic boundaries | Complete source grammar or aggregate AST schema |
| 0088 v0.2 | Source-to-IR lowering must preserve approved source semantics | Source aggregate representation and construction rules |
| 0090 v0.2 | Pointer/address facts do not prove provenance, access validity, non-aliasing or initialization | Aggregate offsets, source field access or source object identity |
| 0094 v0.2 | IR Type identity, nominal/structural distinction, layout environment and target-dependent facts are separate | Source Struct/Class/Enum model, exact field layout, target layout schema or ABI |
| 0096 v0.2 | Backend must preserve verified IR layout, memory, ownership and Drop obligations | Source layout policy or source aggregate semantics |

## 3. Findings

### AGG-01 — Source type and aggregate authorities are unavailable

CYR-DOC-0025, 0076 and 0077 remain Unverified; their standalone originals were not found in the inspected tree. IR drafts cannot replace these source authorities.

**Closure needed:** recover/authenticate the originals or obtain explicit owner authorization for new versioned source authorities. Preserve the distinction between historical source documents and new editions.

### AGG-02 — Aggregate kind inventory is not approved

The 0094 draft lists tuple, record, array, vector and other composite forms as IR categories, and separately names struct, class, union, tuple, enum and variant representation as unfinished. This is not proof that all those constructs exist in Cyrastra source.

**Closure needed:** approve a source construct inventory and classify each as value aggregate, nominal object, sum type, sequence, opaque type or unsupported. Do not expose a source syntax just because the IR can represent a category.

### AGG-03 — Nominal identity and structural equivalence need per-category rules

0094 correctly warns that distinct Type IDs may be structurally equivalent and nominal types may remain distinct despite identical fields/layout. The source equality rules remain Open.

**Closure needed:** define which source types are nominal, structural, alias-equivalent or parameterized; how declarations acquire identity; and whether aliases preserve or create identity. Never canonicalize distinct nominal declarations merely because their fields match.

### AGG-04 — Type identity domains must not be conflated

The system needs separate identities for source type declarations, generic instantiations, fields, IR Type entities, Places/projections, layout results and ABI classifications.

**Closure needed:** define explicit mappings and ownership/lifetime for each identity domain. Source Type identity must survive lowering and remain available for diagnostics/provenance; IR Type ID and LLVM type spelling are not substitutes.

### AGG-05 — Struct, Class and Object semantics are not interchangeable

The missing 0077 authority prevents determining whether these are separate source constructs, aliases, or distinct roles. “Class” does not automatically imply reference semantics, heap allocation, inheritance, virtual dispatch or identity.

**Closure needed:** define value/reference category, identity, allocation, copying/moving, equality, mutability, destruction and dispatch for each approved kind. Do not import C++/Java/Rust assumptions.

### AGG-06 — Inheritance and subobject model are unverified

No available source establishes single/multiple inheritance, base subobjects, mixins, interfaces, composition-only design or virtual bases. Constructor and Drop ordering depend on this choice.

**Closure needed:** decide whether inheritance exists at all. If admitted, define base identity, layout, initialization/destruction order, method lookup, virtual dispatch and ambiguity. Otherwise explicitly exclude it from the initial source profile.

### AGG-07 — Field declaration and field identity rules are missing

The source authority must define field declaration syntax, field IDs, duplicate names, visibility, mutability, generic substitution, nested declarations and whether fields can be computed/properties.

**Closure needed:** assign stable FieldId values bound to a specific type declaration/version. Field name lookup must resolve once to identity; downstream Place projections must use FieldId, not repeat string lookup.

### AGG-08 — Field order and physical layout are open

0094 explicitly leaves field order, offsets, packing, bit-fields, zero-sized fields and reordering rules open. Source declaration order may or may not constrain representation; no guarantee is approved.

**Closure needed:** define source-visible ordering guarantees separately from physical field order. Decide whether representation is default/compiler-selected or user-controlled, and what stable ABI/FFI promises exist. No field offset may be exposed as stable without an approved representation contract.

### AGG-09 — Size, alignment, padding and allocation-size terminology need a shared contract

0094 distinguishes logical size, allocation size and ABI-expanded size, but the concrete layout environment/schema remains Open. Padding is not a source field and cannot be assumed initialized.

**Closure needed:** define size/stride/alignment semantics, overflow behavior, padding observability/initialization, minimum and maximum alignment, and distinction among object payload, storage extent and ABI carrier. Never infer initialization or valid data from padding bytes.

### AGG-10 — Layout environment and target dependence need stable identity

0094 requires layout queries to include target data layout, representation attributes, language ABI/layout version and feature assumptions, but exact environment schema and stable ID are Open.

**Closure needed:** define deterministic LayoutEnvironment identity and version. Every size/alignment/offset/stride result must be tied to the exact type definition and environment. Cross-target cache reuse is prohibited absent explicit compatibility evidence.

### AGG-11 — Tuple and record semantics are not closed

0083 proposes TupleIndex projections; 0094 names tuple and record IR aggregates. Neither determines source tuple syntax, tuple identity/equality, record update, destructuring or field access.

**Closure needed:** define tuple structural/nominal identity, arity, index validity, record field identity, destructuring and projection rules. Do not assume tuple and struct are interchangeable because both lower to aggregates.

### AGG-12 — Enum, variant and downcast semantics are unresolved

0083 proposes Downcast(variant_id) only when an active variant is proven. 0094 leaves enum/variant and niche representation open.

**Closure needed:** define variant declaration identity, discriminant semantics, exhaustiveness, invalid/unknown discriminants, payload initialization, pattern matching, downcast validity and representation. Niche optimization must preserve logical discriminant and observable semantics; it cannot define source enum behavior.

### AGG-13 — Union, overlay and overlapping-field access require a separate safety contract

0083 conservatively treats union-like overlays as potentially overlapping; 0090 leaves union/overlay/packed memory semantics open.

**Closure needed:** decide whether unions exist and whether safe or unsafe access is permitted. Define active-member state, initialization, aliasing, provenance, Drop restrictions, layout and FFI. Distinct field names do not prove disjoint storage for overlays.

### AGG-14 — Arrays, vectors, slices and dynamically sized aggregates must remain distinct

0094 distinguishes array layout (element, count, stride, overflow) from target-dependent vector layout and requires explicit metadata for dynamic extent. It does not define source categories.

**Closure needed:** define fixed arrays, vectors, slices, strings and dynamically sized values independently, including length ownership, bounds, stride, alignment, metadata, unsized-tail rules and ABI. Do not infer vector semantics from array syntax or vice versa.

### AGG-15 — Zero-sized types need identity, address and allocation rules

0094 explicitly leaves whether zero-sized types have distinct address identity, allocation elision, pointer equality and ABI treatment Open.

**Closure needed:** decide whether zero-sized values can be observed by address, whether distinct instances may share addresses, whether they require storage, and how Drop/identity/FFI work. A zero-byte layout does not imply absence of semantic identity or Drop behavior.

### AGG-16 — Opaque and abstract types need representation-access boundaries

0094 proposes opaque types but leaves reveal points and legal recursion Open. Source visibility and module abstraction must govern which operations can inspect representation.

**Closure needed:** define opaque declaration identity, permitted constructors/methods, representation reveal scope, layout query restrictions and FFI handles. Consumers must not inspect hidden fields or infer layout from a compatible visible type.

### AGG-17 — Recursive aggregates and infinite-size cycles need source rules

0094 requires distinguishing legal recursion through indirection from illegal infinitely-sized by-value recursion, but exact source rules are Open.

**Closure needed:** define direct and indirect recursion, reference/pointer indirection, dynamically sized members and cycle diagnostics. Layout computation must reject illegal by-value cycles without confusing legal pointer recursion with object ownership or lifetime safety.

### AGG-18 — Generic aggregate identity and monomorphization are unresolved

0102–0104 contain only partial archive-derived draft material. 0094 identifies generic substitution and monomorphized Type identity as an open item.

**Closure needed:** define generic type parameter identity, substitution, constraints, associated-type normalization, canonical instantiation identity, recursive instantiation limits and layout cache keys. Distinct source instantiations must not collapse unless the approved type equality contract permits it.

### AGG-19 — Field projection, Place overlap and aliasing require layout evidence

0083 says distinct fields may be disjoint only when type/layout rules prove it; whole aggregate overlaps projections; dynamic indices are conservatively MayOverlap; unions/unsafe pointer arithmetic/FFI/interior mutability require dedicated rules.

**Closure needed:** define the shared relation among FieldId, projection path, byte range, layout and memory object. Borrow checking and optimization must consume validated overlap evidence and invalidate it when type/layout changes.

### AGG-20 — Partial Move and Drop eligibility depend on aggregate invariants

0083 proposes field-sensitive partial moves but leaves the eligibility matrix Open, especially for custom Drop, packed/overlapping layout, unions and invariants spanning fields. 0078 initialization rules remain Unverified.

**Closure needed:** specify which aggregate categories permit field Move, how remaining fields are tracked, how parent initialization state changes, and how Drop obligations split/transfer. Never infer partial-Move safety from disjoint-looking field names alone.

### AGG-21 — Initialization and construction must consume the same field model

The 0078 audit identifies field completeness/order/defaults/partial construction as unresolved. Without stable field identity and approved aggregate kind, initialization dataflow cannot be implemented reliably.

**Closure needed:** constructor/field initialization rules must reference the same FieldId and aggregate schema used by type checking, Place projection, layout, Drop and ABI. A change to fields or defaults invalidates all dependent initialization/layout/cleanup evidence.

### AGG-22 — Smart Passing and ABI cannot redefine aggregate semantics

0074 Smart Passing and 0095 ABI are downstream physical mechanisms. 0094 states physical representation may differ from logical type only if observable semantics, ownership/Drop and call-boundary contract are preserved.

**Closure needed:** source authorities define type/field/ownership semantics; 0094 defines IR types/layout; 0095 classifies call carriers; Smart Passing proposes legal transfer plans; backend legalizes them. Indirect passing does not imply source borrowing; direct passing does not imply Copy. Aggregate splitting, coercion, temporary elision or register assignment must not alter field identity or Drop behavior.

### AGG-23 — Class/object allocation and handle representation are unresolved

0094 lists class/object handle versus object allocation representation as an open TYPE item. No source evidence establishes whether object values are inline, reference-counted, GC-managed, arena-backed or explicitly allocated.

**Closure needed:** define logical object identity separately from storage location, allocation ownership, aliasing, relocation, GC roots, Pin and FFI handles. Heap allocation does not automatically guarantee stable address or safe self-reference.

### AGG-24 — ABI, FFI and stable representation promises are separate from in-memory layout

A layout that works within one compilation is not automatically a stable external ABI. Source layout attributes, calling convention, object handles, field offsets, enum discriminants and foreign ownership need separate approval.

**Closure needed:** define which aggregate types can cross C/C++/other FFI boundaries, representation stability/versioning, alignment, packing, ownership transfer, destruction callback and unwind rules. Do not expose compiler-private layout as a public ABI accidentally.

### AGG-25 — Layout and type caches need dependency-complete invalidation

0094 requires invalidation when target config, type definition, representation attributes or layout algorithm/version changes. Generic substitutions, field identity, source authority versions and ABI profile are also dependencies.

**Closure needed:** layout cache keys must include canonical type-instantiation identity, layout environment, representation attributes, relevant authority versions and algorithm version. Field projection/overlap/ABI facts derived from layout must be invalidated transitively.

### AGG-26 — Current Stage 0 has no source aggregate or layout implementation

Stage 0 currently provides source storage/session, diagnostics, NameTable and generic AST graph storage. It has no source type registry, nominal type resolver, aggregate AST schema, field inventory, type checker, source layout engine, Place dataflow, enum analysis, ABI classifier or source-to-object lowering.

**Disposition:** do not add placeholder TypeRegistry, AggregateLayout, FieldResolver, EnumLowering or object-model APIs before source authorities and Gate A/B closure.

## 4. Responsibility boundaries

| Concern | Owner candidate | Boundary |
|---|---|---|
| Source type identity/equality and type formation | 0025 | Source semantic types, aliases, nominal/structural equality |
| Struct/Class/Object source model | 0077 | Aggregate/object categories, identity, members and inheritance policy |
| Source type layout/data representation | 0076 | Source representation guarantees, field order/layout attributes |
| Construction and initialization | 0078 | Definite initialization, defaults, partial construction, publication |
| Methods and receivers | 0079 | Member lookup and receiver semantics |
| Trait objects/dynamic dispatch | 0080 | Object safety and dynamic method dispatch |
| Type/trait inference | 0073 / 0102–0104 | Generic substitution and trait constraints |
| Place/borrow/Move/Drop | 0027 + 0083 | Semantic storage, projections, initialization and cleanup facts |
| Pointer/provenance/memory | 0050 + 0090 | Address derivation, access validity, aliasing and memory effects |
| Typed AST / source-to-IR | 0084 + 0088 | Preserve source identities and semantic facts |
| IR type/layout | 0094 | IR type identity and environment-bound layout |
| IR ABI | 0095 | Physical call-boundary classification |
| Smart Passing | 0074 | Propose physical transfer while preserving semantics |
| Backend | 0096 | Target legalization and machine implementation |
| Incremental dependency tracking | 0059 candidate + domain owners | Cache freshness and invalidation |

This map is provisional and does not change canonical ownership or approve any specification.

## 5. Dependency-aware closure order

1. Recover/authenticate 0025, 0076 and 0077 or obtain explicit owner authorization for new versioned authorities.
2. Approve source type identity/equality and aggregate kind inventory.
3. Define Struct/Class/Object and inheritance/reference/value model.
4. Define field identity, visibility, mutability and generic substitution.
5. Define constructors/initialization against the approved field model (0078).
6. Define source layout/representation and ABI stability (0076/0075).
7. Define enum/variant, union, tuple, array/vector/slice and opaque/dynamic-size semantics as applicable.
8. Define recursive type and zero-sized type semantics.
9. Define Place projections, overlap and partial Move/Drop eligibility (0027/0083).
10. Define pointer provenance and memory-object mapping (0050/0090).
11. Define generic aggregate identity and monomorphized layout dependencies.
12. Amend typed AST, IR type/layout, ABI, Smart Passing and backend contracts.
13. Close evidence freshness, layout cache invalidation and diagnostics.
14. Obtain Gate A/B acceptance before implementing frontend or layout engine.
15. Add positive/negative conformance fixtures only after owner approval.

## 6. Gate implications and guardrails

- AUTH-01 remains unresolved; this audit does not select Path A or Path B.
- Gate A GA-01…GA-16 remains open.
- Detailed GA-05 source Type/ABI contract remains open/blocking; ICP-1 Option A is a narrow initial-profile direction, not approval of general aggregate semantics.
- Gate B remains open.
- CYR-DOC-0025/0076/0077/0078 source authorities remain Unverified.
- 0083/0084/0088/0090/0094/0096 v0.2 documents are new Draft/Proposed editions, not recovered normative originals.
- No source syntax or existence is approved here for Struct, Class, Enum, Union, Tuple, Vector, Slice, inheritance, properties, packed fields, zero-sized types or dynamic-size types.
- No field ordering, padding, alignment, offset, representation attribute, niche encoding, allocation strategy or ABI stability promise is approved.
- Do not infer Cyrastra semantics from Rust, C++, Swift, Java or another language.
- Do not add placeholder targets or positive source fixtures.
- Do not change `main`.

## 7. Changelog

- **2026-12-23:** Added AGG-01…AGG-26 based on registry status and available GA-05, Place, typed-AST, lowering, memory, IR type/layout and backend drafts. Explicitly separates source authorities from new IR drafts and records missing 0025/0076/0077 originals. No production code, owner decision, source rule or gate status changed.
