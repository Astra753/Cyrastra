# Cyrastra IR Type System & Layout Semantics Specification v0.2

**Canonical ID:** CYR-DOC-0094  
**Legacy ID:** 94121  
**Version:** 0.3  
**Lifecycle:** Draft / Proposed  
**Source status:** Original v0.1 — Lost — Owner Declared. This v0.2 is a new edition, not a reconstruction.  
**Provenance:** Authored on 2026-12-19 from the surviving registry summary, Source Verification Matrix, and the IR/type/layout integration constraints preserved in master archive v1.2 and current repository records. The independent original specification text is unavailable.  
**Related specifications:** CYR-DOC-0004 Cyrastra IR; CYR-DOC-0025 Type Semantics; CYR-DOC-0027 Ownership & Lifetime; CYR-DOC-0050 Memory Model & Pointer Provenance; CYR-DOC-0073 Type Inference & Trait Resolution; CYR-DOC-0076 Type Layout & Data Representation; CYR-DOC-0083 Place Model & Borrow Checking IR Contract; CYR-DOC-0084 Typed AST & Frontend IR; CYR-DOC-0088 Frontend–IR Boundary & Lowering; CYR-DOC-0089 IR Core Instruction Set & Value Model; CYR-DOC-0090 IR Memory, Addressing & Pointer Semantics; CYR-DOC-0091 IR CFG & Dominance; CYR-DOC-0092 IR Optimization; CYR-DOC-0093 Alias Analysis; CYR-DOC-0095 IR Calling Convention & Function ABI; CYR-DOC-0096 Instruction Selection & Code Generation.

> **Status notice:** This document proposes the target-independent IR type and layout contract. It does not approve a complete source-language type system, concrete target ABI, object representation, or implementation. Open decisions remain non-normative until explicitly resolved.

## 1. Purpose

This specification defines how types are represented, identified, compared, composed, and verified inside Cyrastra IR, and how logical types relate to data layout.

Its central invariant is:

**Type identity, type semantics, data layout, and ABI classification are related but distinct domains.**

An IR type describes the value/storage contract required by IR operations. A layout describes a representation under a particular layout environment. ABI classification describes how a value crosses a call boundary. None may be inferred solely from another.

## 2. Scope and non-goals

### 2.1 In scope

- IR type entities and stable type identity.
- Primitive, aggregate, pointer-like, function, and opaque type categories.
- Type well-formedness and recursive-type handling.
- Type equality, compatibility, and canonicalization boundaries.
- Logical size, alignment, field layout, padding, and layout queries.
- Target-independent versus target-dependent layout facts.
- Layout validity and cache dependencies.
- Type/layout verifier obligations and conformance requirements.
- Boundaries with ownership, memory, CFG, ABI, and code generation.

### 2.2 Explicit non-goals

This document does not finalize:
- source-language type inference, trait solving, or generic constraint semantics;
- source-level class/object model, inheritance, or dynamic dispatch;
- ownership, borrowing, initialization, Move/Copy, or Drop semantics;
- pointer provenance, aliasing, access permissions, or memory ordering;
- calling convention, register assignment, stack slots, or FFI ABI;
- target machine instruction selection;
- a complete set of primitive widths or numeric overflow rules;
- serialization or binary encoding of type entities.

These remain owned by the related specifications listed above.

## 3. Terminology and identity domains

**Source Type** — a type-level construct in Cyrastra source semantics.

**IR Type** — a typed entity referenced by IR values, operands, globals, function signatures, and operations.

**LogicalIRTypeId** — the stable, backend-independent semantic/catalog identity of a logical IR type under its type-contract generation; defined for the bounded ICP-1 Int64 by CYR-DEC-P1-01-D11-TYPE-IDENTITY-001.

**Type ID (TypeId)** — an opaque handle for a concrete IR type entity within one live IRModule instance. It is not a SourceTypeId, LogicalIRTypeId, source symbol ID or SSA Value ID. The bounded ICP-1 relationship is defined by CYR-DEC-P1-01-IR-TYPE-ENTITY-001.

**Type Constructor** — a rule that forms a type from component types and parameters, such as pointer, array, tuple, or function.

**Layout** — a computed representation description for a type under a specified layout environment.

**Layout Environment** — the target-independent or target-specific inputs under which layout is computed, including target data model and representation attributes.

**ABI Classification** — a call-boundary classification of a value, owned by CYR-DOC-0095.

**Opaque Type** — a type whose internal representation is intentionally unavailable at a given IR stage.

**Unsized Type** — a type for which a fixed compile-time size is not defined by the applicable layout contract.

## 4. Core invariants

1. Every typed SSA value, block argument, typed operand, global entity, and function signature must reference a valid IR Type ID or an explicitly permitted untyped/opaque form.
2. Type IDs must not be confused with source symbol IDs, AST node IDs, Place IDs, Memory Object IDs, or SSA Value IDs.
3. Type identity alone does not establish layout equality, ABI equivalence, pointer provenance, non-aliasing, or ownership permissions.
4. Layout must be computed from an explicit layout environment; target-specific facts must not silently contaminate target-independent IR.
5. A verifier must reject malformed or internally inconsistent type graphs before code generation relies on them.
6. A transformation that changes a type or layout dependency must preserve or invalidate every dependent analysis and cached result.
7. No unspecified property may be assumed to have the most permissive or optimization-friendly value.

## 5. IR type model

### 5.1 Type entities

The IR type system should represent types as immutable or versioned entities referenced by Type ID. A type entity contains a kind and the parameters required by that kind.

For ICP-1, CYR-DEC-P1-01-IR-TYPE-ENTITY-001 accepts one module-local type table per live IRModule, keyed by full LogicalIRTypeId, with one immutable entity per logical identity. The entity descriptor must preserve the exact LogicalIRTypeId and agree with its canonical kind/parameters. TypeId remains an opaque module-local handle. Numeric representation, allocation, storage layout, serialization, reclamation and the general type inventory remain Open.

### 5.2 Type categories

The initial conceptual categories are:

- **Primitive/scalar:** integer, floating-point, boolean, character, and other scalar forms once defined.
- **Unit/empty:** a no-payload result or value category where permitted.
- **Aggregate:** tuple, record, array, vector, or other composite value forms.
- **Pointer-like:** pointer/reference/address-bearing IR types with address-space and provenance contracts delegated to CYR-DOC-0090.
- **Function:** callable type/signature with parameter and result types; ABI details delegated to CYR-DOC-0095.
- **Opaque/nominal:** identity-bearing types whose representation may be hidden at a given stage.
- **Unsized/dynamic:** types whose storage extent requires runtime metadata or an enclosing representation.

This list is a category model, not an approved exhaustive inventory.

### 5.3 Type parameters

A type constructor may carry parameters such as element Type ID, element count, address-space class, mutability/qualification, calling signature, or nominal identity. Each parameter must have a defined semantic owner.

Target-specific register classes, machine modes, and physical offsets are not valid substitutes for logical type parameters in target-independent IR.

## 6. Type identity, equality, and canonicalization

### 6.1 Identity versus equality

Two Type IDs may denote structurally equivalent types without being identical entities. Conversely, nominal types may remain distinct even when their fields or current layouts happen to match.

The language and IR must distinguish at least:
- entity identity;
- structural equivalence;
- nominal equivalence;
- representation/layout compatibility;
- ABI compatibility.

These relations are not interchangeable.

### 6.2 Equality rules

For ICP-1's sole signed-64 type, the module-local table canonicalizes by exact LogicalIRTypeId tuple and rejects conflicting descriptors. The TypeId handle is equal only within its owning IRModule. Equality and canonicalization for all other type categories remain Open and must specify whether they are nominal, structural, parameterized, or context-dependent. A compiler must not silently replace nominal identity with structural equality.

### 6.3 Canonicalization

Type interning or canonicalization may reduce duplicate representations only when the relevant equality contract proves equivalence. Canonicalization must preserve source-visible nominal identity, diagnostics, generic substitution boundaries, and ABI-relevant distinctions.

## 7. Recursive and opaque types

Recursive type graphs must be represented without requiring infinite expansion. The IR must distinguish legal recursion through indirection or other permitted constructors from illegal infinitely-sized by-value recursion.

Opaque types may be referenced without exposing their fields/layout. Operations requiring hidden representation must be rejected, deferred, or routed through an explicitly permitted abstraction boundary.

The legal recursion rules and opaque-type reveal points remain Open and must be reconciled with the source type and object model specifications.

## 8. Type well-formedness and verification

A type graph is well-formed only if:
- every referenced Type ID resolves;
- each constructor has the required number and kind of parameters;
- primitive parameters are within the defined domain;
- aggregate members reference valid types;
- function signatures contain valid parameter/result types;
- recursive cycles satisfy the applicable size/indirection rules;
- opaque/unsized types are used only in permitted positions;
- no forbidden target-specific representation leaks into target-independent types.

Verifier phase boundaries and error taxonomy are Open. The verifier must distinguish malformed IR from a valid but unsupported target lowering case.

## 9. Logical type versus physical representation

A logical IR type describes the value contract, not necessarily its final storage shape. A value may be:
- held only in SSA form;
- split into multiple machine values;
- stored in a memory object;
- represented indirectly;
- lowered to a target-specific aggregate or scalar sequence.

Such transformations are legal only when they preserve the logical type's observable semantics, required ownership/drop behavior, and call-boundary contract.

A layout decision must not be used to rewrite source-level type identity.

## 10. Layout environment

Layout queries must identify the environment under which they are evaluated. At minimum, the environment may include:
- target triple or equivalent target identity;
- pointer/address-space data model;
- target data-layout descriptor;
- representation attributes;
- relevant language ABI/layout version;
- feature/capability assumptions that affect representation.

The exact environment schema and stable identifier are Open. A layout result without its environment/version dependency is not safe for cross-target reuse.

## 11. Size, alignment, and layout properties

### 11.1 Size

A sized type has a defined size under a layout environment. The meaning of size must distinguish payload size, allocation size, and any ABI-expanded size where those differ.

An unsized type must not be assigned a fabricated fixed size. Dynamic extent must be represented by an explicit metadata or enclosing-layout contract.

### 11.2 Alignment

Alignment is a requirement or guarantee associated with a type/layout under an environment. A compiler may assume a stronger alignment only when the layout or validated evidence proves it.

### 11.3 Padding

Aggregate padding may be inserted to satisfy alignment and representation constraints. Padding bytes are not automatically source-visible fields and must not be assumed to have a stable value unless a separate initialization/representation contract says so.

### 11.4 Field layout

Field order, offsets, packing, bit-fields, zero-sized fields, and reordering rules are Open. The compiler must not reorder fields or expose offsets as stable ABI facts unless the governing representation contract permits it.

### 11.5 Arrays and repeated elements

Array layout must account for element layout, count, stride, and overflow constraints. Vector layout may have distinct target-dependent requirements and must not be conflated with array layout.

## 12. Aggregate and nominal layout

Aggregate layout must define how component layouts combine, including alignment, padding, and any representation attributes. Nominal identity must survive layout computation.

Struct, class, union, tuple, enum, and variant representation rules are not finalized here. Their source-level construction and invariants belong to their owning specifications; this document defines only the IR-level type/layout interface required to represent them.

## 13. Zero-sized and dynamically sized types

Zero-sized types may have logical identity without requiring distinct storage bytes. The rules for address identity, allocation elision, pointer equality, and ABI treatment remain Open and must be coordinated with memory and ABI specifications.

Dynamically sized types require an explicit representation strategy, such as metadata, a fat pointer-like form, or an enclosing object descriptor. No particular strategy is approved by this document.

## 14. Pointer-like and function types

Pointer-like type representation must preserve address-space and type relationships required by CYR-DOC-0090. Pointer type compatibility does not prove provenance, dereferenceability, alias disjointness, or safe access.

Function types describe the logical callable signature. Physical argument classification, hidden parameters, return lowering, varargs, and calling convention belong to CYR-DOC-0095.

## 15. Layout queries and caching

A layout query must identify:
- the Type ID and all transitive type dependencies;
- the layout environment and its version;
- representation attributes;
- the query kind (size, alignment, field offset, stride, or other defined property);
- whether the result is exact, conditional, unavailable, or invalid.

Cached layout results must be invalidated when any dependency changes, including target configuration, type definition, representation attributes, or layout algorithm/version. Cross-target cache reuse is forbidden unless environment identity proves compatibility.

## 16. Interaction with optimization and code generation

Optimization may use type and layout facts only when they are valid for the current IR and layout environment. It must not infer non-aliasing from distinct types, infer initialization from padding, or treat a layout-compatible type as semantically interchangeable.

Code generation consumes verified type/layout facts and performs target-specific legalization. It must not redefine logical IR type semantics.

## 17. Cross-specification authority map

| Concern | Normative owner |
|---|---|
| Source type meaning and compatibility | CYR-DOC-0025 |
| Type inference and trait resolution | CYR-DOC-0073 |
| Typed AST and frontend type annotations | CYR-DOC-0084 |
| Source-to-logical-IR type mapping | CYR-DOC-0088 |
| Logical IR type entities, TypeId handles and well-formedness | CYR-DOC-0089 and this specification |
| Place, ownership, borrow, Move/Drop facts | CYR-DOC-0083 |
| Pointer/address/provenance semantics | CYR-DOC-0090 |
| CFG and dominance | CYR-DOC-0091 |
| Alias and memory dependence | CYR-DOC-0093 |
| Optimization legality and invalidation | CYR-DOC-0092 |
| Function ABI and physical call lowering | CYR-DOC-0095 |
| Instruction selection and target legalization | CYR-DOC-0096 |
| Source-level aggregate/object representation | CYR-DOC-0076 and CYR-DOC-0077 |

If two specifications appear to define the same property, this authority map identifies the intended owner; conflicting normative text must be reconciled rather than resolved by implementation guesswork.

## 18. Conformance requirements

A conforming IR producer/verifier must test at least:

1. Valid primitive and aggregate Type ID references.
2. Rejection of missing or malformed type references.
3. Distinction between nominal identity and structural/layout equivalence.
4. Legal and illegal recursive type graphs.
5. Opaque and unsized type position restrictions.
6. Layout query determinism for identical type/environment/version inputs.
7. Different layout environments do not accidentally share incompatible cached results.
8. Aggregate size/alignment/field-offset consistency once those rules are defined.
9. Zero-sized and dynamically sized types are not assigned unsupported assumptions.
10. Pointer-like types preserve required address-space/type metadata.
11. Function types remain separate from ABI-lowered signatures.
12. IR transformations preserve type validity and invalidate stale layout facts.
13. Target-independent IR contains no unapproved machine-specific layout assumptions.
14. Codegen rejects unsupported layouts without changing logical type semantics.

These are required test categories; no passing implementation or test suite is claimed.

## 19. Cross-specification review

Reviewed against the available v0.2 drafts and repository records for CYR-DOC-0083, 0084, 0088, 0089, 0090, and 0091, plus the surviving summaries for CYR-DOC-0025, 0073, and 0076.

**Result:** no direct contradiction was identified in the available material. This is provisional consistency, not a complete compatibility proof: several source originals remain unverified or unavailable, and the ABI, alias-analysis, optimizer, and code-generation receiver specifications have not yet been authored as standalone contracts.

### Findings

- **CF-0094-01 — Type identity separation:** consistent with the distinct Node/Symbol/Type/Place/SSA identity domains in frontend and IR drafts.
- **CF-0094-02 — Layout authority:** consistent with CYR-DOC-0090's exclusion of aggregate offsets and target data layout.
- **CF-0094-03 — Pointer boundary:** consistent with CYR-DOC-0090; pointer type does not imply provenance or access authority.
- **CF-0094-04 — Ownership boundary:** consistent with CYR-DOC-0083/0088; layout does not redefine Move, Borrow, initialization, or Drop.
- **CF-0094-05 — ABI boundary:** requires CYR-DOC-0095 to define physical classification without changing logical type identity.
- **CF-0094-06 — Cache invalidation:** requires coordination with CYR-DOC-0092/0093 and target configuration/versioning.

### Gaps and dependencies

- **GAP-0094-01:** source type-to-IR type mapping must be reconciled with CYR-DOC-0025, 0073, and 0088.
- **GAP-0094-02:** concrete target layout environment and data-layout descriptor are undefined.
- **GAP-0094-03:** aggregate, enum/variant, class, union, packed, and field-reordering rules require the source representation owner.
- **GAP-0094-04:** zero-sized and dynamically sized type semantics require memory, object, and ABI decisions.
- **GAP-0094-05:** type equality/canonicalization rules must be explicit before interning and optimizer transformations.
- **GAP-0094-06:** layout cache dependency and invalidation contract must be integrated with optimizer and incremental compilation.
- **GAP-0094-07:** ABI classification must be defined by CYR-DOC-0095, not duplicated here.

## 20. Open decisions

The following decision statuses apply:

- **TYPE-001:** Partially resolved for ICP-1 by CYR-DEC-P1-01-IR-TYPE-ENTITY-001: stable LogicalIRTypeId is distinct from an opaque TypeId handle scoped to one live IRModule; one exact signed-64 entity descriptor is fixed. Numeric handle representation, allocation, IRModule identity, storage/serialization and all other type entities remain Open.
- **TYPE-002:** Partially resolved for ICP-1: each live IRModule owns its own type table and TypeId namespace. Context-global/hybrid ownership and future cross-module sharing remain Open.
- **TYPE-003:** Primitive type inventory and width model.
- **TYPE-004:** Boolean and character representation.
- **TYPE-005:** Integer signedness, overflow, and conversion semantics at the IR boundary.
- **TYPE-006:** Structural versus nominal equality for each category.
- **TYPE-007:** Type interning and canonicalization guarantees.
- **TYPE-008:** Recursive type legality and cycle validation.
- **TYPE-009:** Opaque type reveal and representation access rules.
- **TYPE-010:** Unsized type categories and permitted positions.
- **TYPE-011:** Aggregate kind inventory and field identity model.
- **TYPE-012:** Field ordering, packing, padding, and reordering guarantees.
- **TYPE-013:** Array/vector distinction, stride, and overflow rules.
- **TYPE-014:** Zero-sized type identity, address, and allocation behavior.
- **TYPE-015:** Dynamic-size metadata representation.
- **TYPE-016:** Layout environment schema and stable identity.
- **TYPE-017:** Target-independent layout facts versus target-specific facts.
- **TYPE-018:** Size/alignment terminology and allocation-size semantics.
- **TYPE-019:** Layout query API and error/result model.
- **TYPE-020:** Layout cache key, versioning, and invalidation.
- **TYPE-021:** Pointer-like type parameters and address-space typing.
- **TYPE-022:** Function type representation and relation to ABI signatures.
- **TYPE-023:** Enum/variant and niche representation.
- **TYPE-024:** Class/object handle versus object allocation representation.
- **TYPE-025:** Bit-field, union, and overlapping-field representation.
- **TYPE-026:** Endianness and scalar storage representation boundary.
- **TYPE-027:** Generic type substitution and monomorphized type identity.
- **TYPE-028:** Type metadata preservation across IR transformations.
- **TYPE-029:** Verifier phase split between target-independent and target-aware checks.
- **TYPE-030:** Conformance fixture format and cross-target test matrix.

## 21. Required follow-up

1. Reconcile ABI classification in the existing CYR-DOC-0095 v0.2 draft against this logical type/layout contract.
2. Reconcile target legalization/codegen consumption of layout facts with the existing CYR-DOC-0096 v0.2 draft.
3. Reconcile analysis preservation, alias facts, and cache invalidation with the existing CYR-DOC-0092/0093 v0.2 drafts.
4. Reconcile this draft with the full source-level Type Semantics and Type Layout specifications when their provenance review is complete.
5. Convert Open decisions into explicit owner-reviewed decisions before claiming normative stability.

## 22. Changelog and recovery record

- **v0.2 — 2026-12-19:** New edition authored from surviving registry and integration summaries. Original v0.1 remains Lost — Owner Declared. Adds explicit IR type identity, target-independent layout boundary, layout environment, verification, cache invalidation, cross-specification authority, conformance categories, and TYPE-001…TYPE-030. This is not a reconstruction of the lost original.


## 21. ICP-1 LogicalIRTypeId and module-local TypeId — 2026-12-25

The accepted bounded contract is:
- LogicalIRTypeId is the stable semantic/catalog identity, independent of a particular IRModule or compilation snapshot.
- TypeId is an opaque handle for one concrete IR type entity within one live IRModule.
- Each live IRModule owns one local type table keyed by full LogicalIRTypeId.
- The table contains at most one immutable entity per logical identity; a conflicting descriptor is rejected.
- For ICP-1, the sole entity is SignedInteger{bit_width=64}, carrying the exact D11 LogicalIRTypeId.
- A TypeId from another or destroyed IRModule is foreign/stale. Reconstructing a module resolves the stable logical identity into a new local handle.
- 0088 mapping outputs LogicalIRTypeId; 0094 resolves it to TypeId; 0089 typed SSA entities reference TypeId.

The decision does not define the handle's numeric/storage representation, allocator, table layout, serialization, persistence, reclamation, or future type inventory. TYPE-001/002 are partially resolved only for ICP-1.

- **0.3 — 2026-12-25:** Applies CYR-DEC-P1-01-IR-TYPE-ENTITY-001; partially resolves TYPE-001/002 for the exact ICP-1 signed-64 type while retaining general and implementation boundaries as Open.
