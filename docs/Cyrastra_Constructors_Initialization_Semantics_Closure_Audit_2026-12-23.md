# Cyrastra — Constructors & Initialization Semantics Closure Audit — 2026-12-23

**Status:** Non-normative source-authority and cross-specification closure audit. No constructor syntax, initialization rule, field order, failure behavior, or Drop policy is approved.
**Branch:** develop
**Audited baseline:** a416572c89f132066ca945c1a7e8755b5c230048

## 1. Scope and evidence boundary

Reviewed:
- `docs/Cyrastra_Document_Registry.md`;
- `docs/Cyrastra_Methods_Receivers_Dispatch_Closure_Audit_2026-12-23.md`;
- `docs/Cyrastra_Ownership_Source_to_Draft_Traceability_Audit_2026-12-20.md`;
- `docs/Cyrastra_Primary_Ownership_Memory_Unsafe_Source_Recovery_Audit_2026-12-20.md`;
- `docs/Cyrastra_GC_Ownership_Pin_Provenance_Integration_Audit_2026-12-20.md`;
- `docs/Cyrastra_Gate_B_Place_Ownership_NonApplicability_Proof_Audit_2026-12-22.md`;
- `docs/Cyrastra_SmartPassing_ABI_Place_IR_Cross_Spec_Audit_2026-12-23.md`;
- Gate A / Gate B readiness and P1-01 source profile documents.

The registry lists CYR-DOC-0078 — “Cyrastra Constructors & Initialization Semantics Specification v0.1” — Source Verification **Unverified**, with no established design or implementation status. The standalone original was not found in the inspected repository tree. No authenticated clause text for 0078 was available.

Related archive-derived ownership summaries identify topics including exact Move/reinitialization, partial initialization, partial Move from aggregates, Drop responsibility/order, panic/unwind/abort cleanup, async/Pin and self-referential initialization. These are traceability topics, not a complete constructor specification. The 0083 v0.2 Place/Borrow draft is a newer archive-derived draft; it records Place, initialization/move state and Drop obligations but explicitly does not close final Pin/self-referential semantics. CYR-DOC-0094 v0.2 leaves aggregate representation/layout rules open. The Gate B non-applicability audit says the narrow P1-01 profile does not yet prove initialization/ownership/Drop non-applicability.

**Critical limitation:** this is not a line-by-line audit of the missing 0078 original. It records cross-document dependencies and unresolved contracts only. It must not be used to reconstruct or silently approve historical clauses.

## 2. Evidence that is actually available

| Evidence | Supported conclusion | Not established |
|---|---|---|
| Registry row 0078 | Constructor/initialization semantics have a distinct canonical authority; source verification is Unverified | Constructor grammar, field order, default values, initialization rules or failure behavior |
| Ownership traceability audit | Historical ownership material discussed Move/reinitialization, partial initialization, partial Move/Drop order, Pin and exceptional cleanup | Exact source-level rules, full coverage or owner approval |
| Primary ownership recovery audit | Exact Move, Drop order, panic/unwind and self-referential initialization remain source-recovery questions | A chosen policy for any of these questions |
| 0083 v0.2 | Draft Place model tracks initialization/move/borrow/Drop facts; Place is semantic storage designation, not simply a pointer | Complete source constructor semantics or final Pin/self-referential contract |
| 0094 v0.2 | IR type/layout authority is environment-bound; aggregate representation remains open | Source field order/layout or constructor evaluation order |
| Gate B Place audit | P1-01 may omit general Place machinery only after narrow owner-approved exclusions and mechanically checkable evidence | Proof that parameters, locals, fields, initialization, Move/Copy or Drop are currently non-applicable |
| Smart Passing audits | Physical Passing must preserve initialization, ownership, Move/Copy, lifetime and observable Drop semantics | Any constructor or initialization rule |

## 3. Findings

### INIT-01 — Canonical constructor/initialization authority is unavailable

CYR-DOC-0078 remains Unverified and its standalone original was not found. The related ownership summaries cannot substitute for its normative clauses.

**Closure needed:** recover/authenticate 0078 or obtain explicit owner authorization for a new versioned source authority. Do not mark the historical original recovered. The new authority must own constructor forms, initialization completeness, evaluation order, failure behavior and interaction with ownership/Drop.

### INIT-02 — Construction syntax and declaration model are unspecified

No verified source establishes whether construction uses named constructors, associated functions, struct literals, factory functions, allocation expressions, or a combination. It is also unknown whether fields may be initialized externally or only through declared constructors.

**Closure needed:** define grammar, declaration ownership, visibility, overload set, named/positional arguments, field initializer syntax and whether direct aggregate construction is permitted. Constructor selection must use the approved method/overload resolution contract (0079), not a guessed special case.

### INIT-03 — Construction and ordinary method dispatch must remain distinct

The Methods/Receivers audit identifies constructors as a separate authority boundary. A constructor establishes a new value and initialization state; an ordinary method operates on an already-valid receiver. The exact distinction is not yet formalized.

**Closure needed:** define constructor identity and invocation lifecycle separately from instance methods. State when an object identity/Place comes into existence, when a receiver becomes usable, and whether constructor bodies may call instance methods on partially initialized self. No method call may observe an object before its required invariants are established.

### INIT-04 — Field initialization completeness is not specified

No verified source says whether every field must be initialized, whether defaults are implicit, whether fields may be omitted, or how inherited/nested fields participate.

**Closure needed:** define definite initialization for every admitted aggregate/type form. Specify required fields, default providers, field visibility, nested aggregates, variant-specific fields and whether zero/default initialization is ever implicit. The compiler must reject reads of fields not proven initialized.

### INIT-05 — Field evaluation order and side-effect sequencing are open

No source defines the evaluation order of constructor arguments, explicit field initializers, default expressions, base/subobject initialization or nested constructors. The order can be observable if expressions call functions or fail.

**Closure needed:** define deterministic evaluation order, exactly-once evaluation, sequencing with nested calls, and whether field declaration order has any semantic role. Constructor overload probing must not evaluate expressions. Lowering must preserve the approved order.

### INIT-06 — Default initialization and default values are not defined

The word “default” may refer to a type-level default value, a field initializer, a default constructor, zero-initialization, or an omitted field rule. These concepts must not be conflated.

**Closure needed:** decide whether any Default-like trait/protocol exists, who may implement it, whether default construction can fail or have effects, and how defaults interact with generics, visibility and coherence. Define whether uninitialized storage is ever a valid source state. Do not infer zero initialization from target memory behavior.

### INIT-07 — Initialization state needs a formal state machine

The Place draft describes initialization state as semantic data, but no approved 0078 contract defines its transitions.

**Closure needed:** define states and legal transitions for uninitialized storage, partially initialized aggregates, fully initialized values, moved-from places, reinitialization and destruction. State whether transitions are tracked per whole Place or per field/projection and how branch/control-flow merges are verified.

### INIT-08 — Partial initialization and partial construction are unresolved

It is unknown whether a constructor may initialize fields incrementally, return early, delegate to another constructor, or fail after some fields are initialized.

**Closure needed:** specify which partially initialized states can exist, whether they can escape, and how every initialized subobject is cleaned up on all exits. A partially initialized object must not be exposed as a fully valid receiver or value.

### INIT-09 — Move, Copy and reinitialization semantics must be coordinated

The ownership recovery material identifies exact Move/reinitialization and partial Move as unresolved. Construction often creates values that are subsequently moved into fields, returned or stored.

**Closure needed:** define whether initialization consumes constructor arguments, when Copy vs Move applies, whether a moved-from field/place can be reinitialized, and whether assignment replaces an existing value before or after evaluating the new value. The semantic rules must be independent of register/stack/indirect ABI choices.

### INIT-10 — Partial Move and aggregate projection depend on layout and Place contracts

Partial Move can leave an aggregate with some initialized fields and other moved fields. The legality of field projections, overlapping storage and disjointness depends on Place identity and validated layout.

**Closure needed:** define which aggregate forms permit partial Move, whether Drop-bearing aggregates can be partially moved, how remaining fields are tracked, and how overlapping/union/packed fields are handled. Require environment-bound layout evidence where byte-range or disjointness facts are needed. Do not infer field disjointness from field names or AST structure alone.

### INIT-11 — Drop obligations and destruction order are not closed

Historical summaries explicitly identify Drop responsibility/order and partial destruction as unresolved. No verified 0078 text establishes field destruction order, whether user-defined destructors run before/after fields, or exactly-once semantics.

**Closure needed:** define Drop obligation creation, transfer and discharge; whole-object vs per-field destruction; field order; user Drop interaction; moved/uninitialized field skipping; and exactly-once behavior. Preserve one active obligation for each owned value/subobject that requires destruction. Do not infer Drop order from C++ or Rust.

### INIT-12 — Constructor failure cleanup and exceptional exits are unspecified

No verified source defines behavior when a constructor, field initializer or nested constructor panics/throws/unwinds/aborts/cancels. Gate B explicitly distinguishes no-Drop ownership proof from normal-return and runtime cleanup proof.

**Closure needed:** define supported exit classes and cleanup obligations for each partially initialized state. Specify whether cleanup runs during unwind, what happens on abort, double panic or cancellation, and whether cleanup itself may fail. A no-Drop property does not prove no panic/unwind or no runtime cleanup.

### INIT-13 — Constructor return and publication boundary need a contract

No source establishes when a newly constructed object becomes observable, whether constructors return Self/by-value/handle, whether the object may escape during construction, or how return ABI is classified.

**Closure needed:** define the point of successful construction/publication, logical result type and identity, allowed escape paths, and relationship to source/IR function result and ABI return. The object must not be published before all required initialization invariants and cleanup ownership are established.

### INIT-14 — Self-referential construction depends on Pin and provenance authorities

The primary ownership recovery audit lists safe initialization of self-referential types as unresolved. 0083 explicitly leaves final Pin/self-referential contract outside its scope; 0090 and runtime/GC integration material leave movement/relocation and provenance interactions open.

**Closure needed:** define whether self-referential types are supported, what entity is pinned, when pinning begins, whether construction can establish internal references before pinning, and how relocation/GC/FFI interacts. Do not infer a stable address from heap allocation or from the name Pin. Until closed, exclude unsupported self-referential forms from any approved source subset.

### INIT-15 — Inheritance/base-subobject initialization is not established

No verified source confirms whether Cyrastra has class inheritance, base subobjects, mixins or only composition/traits. Constructor order and virtual dispatch during construction depend on that choice.

**Closure needed:** first close the nominal type model and inheritance policy. If base subobjects exist, define initialization order, required base constructors, override dispatch during construction/destruction and failure cleanup. If absent, explicitly exclude these concepts rather than implementing a speculative model.

### INIT-16 — Generic constructors and type inference remain unresolved

No available source defines constructor type parameters, inference from expected type/arguments, generic field defaults or trait constraints during construction.

**Closure needed:** align constructor generic parameters with the approved generic function/trait inference rules (0102–0104 after owner approval), define explicit type-argument syntax and inference inputs, and ensure candidate probing is side-effect-free. Constructor identity must include the resolved generic instantiation without conflating it with ABI identity.

### INIT-17 — Visibility, privacy and module boundaries affect construction

No source specifies whether private fields can be initialized only within the declaring module/type, whether external struct literals are permitted, or how constructors are exported.

**Closure needed:** align 0078 with GA-14/15 and the source module/package visibility contract. Distinguish source-level construction permission from linker symbol visibility. External construction must not bypass invariants of a type that requires controlled initialization.

### INIT-18 — Async, cancellation and Task interaction are open

Construction may occur in async functions or create values that borrow across suspension. The available sources do not define cancellation while a value is partially initialized or during async field initialization.

**Closure needed:** decide whether async constructors/field initializers are supported. If supported, define suspension states, partially initialized value storage, cancellation cleanup, borrow validity, Pin and Task migration. Otherwise explicitly exclude async construction in the relevant profile.

### INIT-19 — FFI and foreign construction boundaries are unspecified

No verified authority establishes whether foreign code may allocate or initialize Cyrastra values, call constructors directly, retain partially initialized storage, or provide foreign Drop functions.

**Closure needed:** define Bridge/FFI construction handles, initialization validation, allocator pairing, ownership transfer, destruction callback and unwind boundary. Never treat a foreign pointer as a fully initialized Cyrastra Place without an approved validation/registration contract.

### INIT-20 — Layout and ABI must consume, not invent, initialization semantics

0094/0095 v0.2 are IR-level Draft/Proposed documents. Layout determines physical field offsets and ABI classification, but cannot decide source initialization order or Drop semantics.

**Closure needed:** source authorities define logical fields, initialization and ownership; layout derives physical representation under a versioned target environment; IR lowering preserves field identity and state; ABI lowering preserves result/argument transfer and cleanup. Layout changes invalidate dependent field-range, projection and codegen evidence.

### INIT-21 — Smart Passing must preserve constructor and initialization obligations

Smart Passing separates Semantic Passing from Physical Passing. It cannot infer that an aggregate is fully initialized, that a moved value no longer needs cleanup, or that a hidden temporary may be elided if doing so changes observable Drop/identity semantics.

**Closure needed:** PPP inputs must include validated initialization, ownership, Place, Move/Copy and Drop facts where applicable. Plan validation must reject strategies that duplicate, omit, reorder or prematurely discharge initialization/destruction obligations. Physical temporary elision requires semantic equivalence, not merely matching machine types.

### INIT-22 — Incremental compilation must invalidate initialization and Drop proofs

Initialization state depends on constructor body, field list/order, default expressions, called constructors, ownership/Drop implementation, control flow, type layout and target context.

**Closure needed:** attach producer/version/snapshot/dependency identity to initialization and cleanup facts. Changes to constructor/field/default/Drop/trait/layout/exception semantics must invalidate affected proofs and generated code. Unknown or stale evidence must fail closed.

### INIT-23 — Current Stage 0 cannot implement constructors or definite initialization

Stage 0 currently provides source storage/session, diagnostics, NameTable and generic AST graph storage. It has no source grammar, nominal aggregate schema, constructor resolver, typed field model, Place/initialization dataflow, Move/Drop analysis, cleanup CFG or constructor lowering.

**Disposition:** do not add placeholder ConstructorResolver, InitializationChecker, DropElaborator, FieldInitializer or constructor AST/IR APIs before source authorities and Gate A/B closure.

## 4. Responsibility boundaries

| Concern | Owner candidate | Boundary |
|---|---|---|
| Constructor syntax, initialization and failure semantics | 0078 + grammar 0002/0072 | Source-level construction rules |
| Constructor lookup/overload resolution | 0079 + 0073 | Candidate selection, not initialization state |
| Nominal type and field identity | 0077 + source type 0025 | Type/field identity and visibility |
| Move/Copy/Place/borrow/initialization/Drop | 0027 + 0083 | Semantic state and obligations |
| Aggregate source layout | 0076 | Source representation contract |
| IR type/layout | 0094 | Target/environment-bound physical layout |
| CFG and cleanup edges | 0091/0092 + runtime authorities | Control-flow and exceptional cleanup representation |
| Smart Passing | 0074 | Propose physical plans while preserving semantic facts |
| Source/runtime ABI | 0075/0043 | Construction result and destruction boundary |
| IR ABI/lowering | 0088/0089/0095 | Preserve approved source contracts |
| Pin/provenance/GC/FFI | 0027/0050/0051/0043 and related owners | Address stability, relocation and foreign retention |
| Incremental invalidation | 0059 candidate + domain owners | Evidence freshness, not semantic legality |

This ownership map is provisional. It does not change canonical ownership or approve any specification.

## 5. Dependency-aware closure order

1. Recover/authenticate CYR-DOC-0078 or obtain explicit owner authorization for a new versioned source authority.
2. Close grammar and nominal type/field identity (0002/0072/0077/0025).
3. Close constructor declaration and lookup relation with 0079/0073.
4. Close source ownership/Place/Move/Copy/initialization/Drop authority (0027/0083).
5. Close source aggregate layout and field identity (0076), then IR layout relation (0088/0094).
6. Define full initialization state machine and definite-initialization dataflow.
7. Define field/default evaluation order and constructor publication boundary.
8. Define partial initialization, partial Move and reinitialization.
9. Define Drop obligation and destruction order, including exceptional cleanup.
10. Resolve Pin/self-referential/GC relocation constraints before admitting such types.
11. Define async/cancellation and FFI construction boundaries.
12. Amend CFG, typed AST, IR, ABI and Smart Passing contracts to preserve accepted facts.
13. Close evidence freshness/invalidation and GA-16 diagnostics.
14. Obtain Gate A/B acceptance before implementing frontend or runtime.
15. Add positive/negative conformance fixtures only after owner approval.

## 6. Gate implications and guardrails

- AUTH-01 remains unresolved; this audit does not select Path A or Path B.
- Gate A GA-01…GA-16 remains open.
- Detailed GA-05 source Type/ABI contract remains open/blocking; ICP-1 Option A does not approve constructor or aggregate semantics.
- Gate B remains open.
- CYR-DOC-0078 and related source grammar/type/ownership/layout/runtime authorities remain Unverified or Proposed as registered.
- 0083 v0.2 is a draft Place contract, not a replacement for missing 0078 or original 0027.
- 0094/0095 v0.2 are IR-level drafts; they cannot establish source initialization or constructor rules.
- The P1-01 no-Place/no-Drop option is not proven. Parameter call-entry initialization remains unresolved; it does not justify generalizing away initialization machinery.
- No default initialization, field order, partial construction, constructor syntax, self-reference, Pin, Drop order, unwind policy or constructor ABI is approved here.
- Do not infer Cyrastra semantics from Rust, C++, Swift, Java or another language.
- Do not add placeholder targets or positive source fixtures.
- Do not change `main`.

## 7. Changelog

- **2026-12-23:** Added INIT-01…INIT-23 based on registry status and available ownership/Place/Smart Passing/ABI traceability. Explicitly records missing 0078 source and separates archive topic summaries from approved rules. No production code, owner decision, source rule or gate status changed.
