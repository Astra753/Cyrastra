# Cyrastra — Trait Objects, Dynamic Dispatch, Object Safety & ABI Closure Audit — 2026-12-23

**Status:** Non-normative cross-specification audit. No source syntax, object-safety rule, runtime representation, ABI, or implementation permission is approved.
**Branch:** develop
**Audited baseline:** 91080ec13b9ec09f9e3a76b43a079eb298a85bc9

## 1. Scope and source limitations

Reviewed:
- `docs/Cyrastra_Document_Registry.md`;
- `docs/specifications/CYR-DOC-0103_Generic_Associated_Types.md` (archive-derived, Draft / Proposed);
- `docs/specifications/CYR-DOC-0095_IR_Calling_Convention_Function_ABI_v0.2.md` (Draft / Proposed IR-level contract);
- `docs/specifications/CYR-DOC-0084_Typed_AST_Frontend_IR_v0.2.md`;
- `docs/specifications/CYR-DOC-0088_Frontend_IR_Boundary_Lowering_Contract_v0.2.md`;
- prior type/generics/traits and coherence/supertrait audits;
- registry status for CYR-DOC-0080 (Trait Objects & Dynamic Dispatch), 0075 (source Calling Convention & Function ABI), 0076 (source Type Layout), 0027 (Ownership & Lifetime), 0043 (Runtime ABI), 0050 (Memory Model/Pointer Provenance), 0079 (Methods/Receivers/Dispatch), 0081/0082 (supertraits/coherence).

**Critical limitation:** standalone CYR-DOC-0080 and the original source authorities 0075/0076/0027/0043/0050/0079 were not present in the inspected repository tree and remain registry-listed **Unverified**. The archive-derived 0103 document contains only a small trait-object/GAT section. It is not a complete object model. This audit therefore identifies dependencies and missing contracts; it does not reconstruct the missing 0080 text or claim a clause-level review of it.

## 2. What the available text actually establishes

The available CYR-DOC-0103 §22.8 draft states:
- a trait object using a trait with associated types must fix all associated types needed for object-safe representation;
- an unresolved associated-type projection must not silently remain as a hidden runtime parameter without a separate model;
- GAT-bearing traits are proposed to be non-object-safe by default unless the used form is proven safely representable in the VTable ABI.

CYR-DOC-0103 lists GAT-007 (GAT/object-safety restrictions) as Proposed and requires formal object-safety and VTable ABI rules in its completion criteria. The document is itself Draft / Proposed.

The available IR-level CYR-DOC-0095 v0.2 establishes important separation rules:
- physical indirect passing does not imply source-level Borrow, Move, Copy or ownership transfer;
- an indirect callable requires a validated callable type/signature relationship;
- ABI lowering must preserve lifetime, initialization, Drop and exceptional cleanup obligations;
- exact aggregate and target classification remain open.

CYR-DOC-0084/0088 proposals say typed frontend/lowering consumes already-resolved semantic facts and must preserve selected trait-object/vtable contracts, object identity, receiver semantics, ownership and cleanup. They do not define source object safety or runtime representation.

No available source establishes a Cyrastra fat-pointer layout, vtable field order, metadata ABI, trait-object syntax, default dispatch mode, or object-upcast representation.

## 3. Findings

### TO-01 — The canonical trait-object source authority is unavailable

CYR-DOC-0080 is registry-listed Unverified. No standalone original was found in the inspected tree. The small GAT paragraph in 0103 is not a replacement for the object model.

**Closure needed:** recover/authenticate 0080 or obtain explicit owner authorization for a new versioned authority. It must own source trait-object formation, object safety, dynamic method set, representation, metadata, dispatch semantics, lifetime/ownership and upcasting boundaries. Do not mark the missing original as recovered.

### TO-02 — Trait-object syntax and type identity are not specified

The example `dynamic reference IteratorLike<Item = Int>` in 0103 is illustrative. Exact grammar, whether `dynamic` is a type constructor/modifier, allowed pointer/reference forms, qualification syntax, generic bounds and type identity are open.

**Closure needed:** grammar authority 0002/0072 and source type authority 0025 must define object type syntax and canonical type identity. Distinguish a trait object type from a reference to a trait object, owning box/handle, raw pointer and borrowed reference. Do not infer accepted syntax from the example.

### TO-03 — Object-safety rules lack a complete method-level contract

0103 only gives a default GAT restriction. It does not define the complete set of object-safety constraints for methods, generic method parameters, receiver types, Self use, return types, associated constants, static methods or opaque results.

**Closure needed:** define object safety per method and per trait, including:
- permitted receiver forms;
- whether `Self` may occur in parameters/results and under what constraints;
- generic methods and generic trait parameters;
- associated type projections and GAT instantiations;
- static/constructor methods;
- opaque/async return types;
- default methods and inherited supertrait methods;
- method availability after associated-type binding.
An object-safe trait must have a finite, ABI-representable callable method set under the approved rules.

### TO-04 — Associated type binding is required in principle but the binding grammar and proof are open

0103 says all associated types needed for object-safe representation must be fixed. It does not fully specify required/default associated types, equality syntax, inherited associated items, projection normalization or whether irrelevant associated types can remain existential.

**Closure needed:** require a unique coherent trait implementation and normalized associated-type bindings before constructing a trait object. Define exact binding completeness, defaults, inherited/supertrait constraints, equality proof and diagnostics. An unresolved projection must not be hidden in runtime metadata by accident.

### TO-05 — GAT object-safety restrictions are only a proposal

0103 proposes GAT-bearing traits to be non-object-safe by default unless the used form is safely representable in VTable ABI. GAT-007 remains Proposed; lifetime GAT and higher-ranked lifetime semantics remain open.

**Closure needed:** decide whether initial object safety excludes every GAT-bearing trait, or whether selected fully instantiated GAT forms may be object-safe. If the latter, define lifetime quantification, parameter binding, method-call specialization, vtable slot representation and proof obligations. Do not infer object safety merely because a concrete GAT projection can be normalized at one call site.

### TO-06 — VTable structure, identity and lifecycle are completely unspecified

No inspected authority defines the VTable schema: method slot order, drop entry, size/alignment, supertrait metadata, type identity, generic metadata, versioning, or whether tables are per concrete type, per trait-object type, per ABI or per module.

**Closure needed:** source/runtime ABI must define a stable abstract VTable contract and target ABI must define its physical lowering. Define identity, construction, caching, lifetime, visibility, symbol linkage, version compatibility and cross-module behavior. Keep semantic trait/method identity distinct from slot index and linker symbol.

### TO-07 — Fat-pointer representation must not be assumed

The terms fat pointer/data pointer plus metadata are common implementation strategies, but no current Cyrastra authority selects them. A trait object could use a pair, descriptor, handle, or another ABI representation.

**Closure needed:** source object representation authority must specify the abstract pair of data identity and dispatch metadata, if applicable; source layout/ABI and backend then choose physical carriers. Do not hardcode two machine words or a Rust-like layout into frontend types or IR before target ABI decisions.

### TO-08 — Physical indirection is not a source borrow or ownership rule

0095 v0.2 explicitly states that physical indirect passing does not imply source Borrow, Move, Copy or ownership transfer. A trait object may be physically indirect while semantically owning, borrowing, shared, or otherwise managed.

**Closure needed:** ownership/lifetime authority 0027 defines source ownership and lifetime of object handles; Place/Borrow and lowering contracts preserve those facts. ABI classification must not invent a borrow or change Drop obligations. Smart Passing may propose only physical plans after semantic facts are fixed.

### TO-09 — Trait-object lifetime and escape rules are not defined

No verified source specifies whether a trait object captures a borrow lifetime, owns its payload, can outlive the source reference, supports nested lifetime bounds, or how returned objects are constrained by input lifetimes.

**Closure needed:** define object lifetime bounds, lifetime elision if any, outlives relations, storage/escape rules, return-position behavior, variance/subtyping and interactions with async suspension. No borrowed trait object may be stored or returned beyond the proven lifetime. Exact rules belong to 0027 and 0080, not ABI.

### TO-10 — Drop and destruction behavior for erased concrete types is unresolved

An owning erased object may need to destroy its concrete payload without knowing the concrete type at the call site. The available text does not define drop glue, exactly-once destruction, allocator/deallocator pairing, panic/unwind behavior, or whether borrowed trait objects have a drop entry.

**Closure needed:** define ownership category and destruction contract for each object form. If runtime metadata carries destruction behavior, specify its ABI and compatibility. Preserve Drop Exactly Once, initialization state, allocator ownership and exceptional cleanup. Do not infer a universal drop slot without owner approval.

### TO-11 — Supertrait upcasting is mentioned but has no representation contract

Archive §20 summary mentions object upcasting, but full section text is unavailable. A trait-object upcast can require selecting a supertrait view and possibly adjusting metadata. Multiple inheritance paths, associated-type bindings and method-slot mappings are unresolved.

**Closure needed:** 0081 defines supertrait graph/identity and ambiguity; 0080 defines legal object upcasts; 0075/0043 define physical representation. Specify whether upcasts are implicit or explicit, which source coercions are legal, how repeated paths are canonicalized, how metadata is adjusted and whether upcast preserves object identity. Do not assume zero-cost or pointer-preserving conversion.

### TO-12 — Dynamic dispatch selection and method lookup are not distinguished

Trait selection proves which implementation satisfies a generic bound; dynamic dispatch selects a runtime method implementation through an object representation. The exact relationship between a concrete impl, trait method slot, default method and override is not specified.

**Closure needed:** define how a validated concrete impl populates the method set, how defaults and overrides are selected, how receiver adjustment works, and how the dynamic call target corresponds to a source method identity. Do not let VTable lookup rerun trait resolution or name-based method lookup at runtime.

### TO-13 — Static vs dynamic dispatch policy is unresolved

The available drafts do not establish whether trait-bound generic calls are statically dispatched by default, whether object creation is explicit, whether implicit erasure/coercion is allowed, or whether the compiler may devirtualize dynamic calls.

**Closure needed:** owner decision must specify source-level dispatch intent and conversion points. Any devirtualization must be a semantics-preserving optimization justified by proof (e.g. exact target or closed-world guarantee); it must not change observable behavior, code identity or ABI. Do not promise zero-cost abstraction for dynamic dispatch.

### TO-14 — Performance cost model and code-size tradeoffs need explicit language/runtime policy

Dynamic dispatch commonly introduces an indirect call and metadata access, while static monomorphization can increase code size and compile time. These are engineering tradeoffs, not grounds for silently changing source semantics.

**Closure needed:** define intended user control and performance guarantees, if any. Measure direct vs dynamic call overhead, metadata layout, cache locality, code size and devirtualization effectiveness on supported targets. Keep the language semantics independent of a particular optimization. No benchmark or implementation claim is made by this audit.

### TO-15 — Trait-object ABI is distinct from ordinary function ABI

A VTable method call may have hidden receiver/context parameters, erased concrete type, adjusted receiver, or metadata. CYR-DOC-0095 v0.2 covers general logical/physical call separation but does not define a trait-object ABI.

**Closure needed:** 0080/0075/0043 must define logical trait method signature, receiver semantics, VTable callable signature, hidden parameters, result/indirect return, calling convention, unwind contract and cross-module stability. 0095 IR ABI can implement the approved source contract but cannot invent it.

### TO-16 — Generic methods and trait-object dispatch interact but remain open

0104 explicitly leaves generic methods and generic trait methods Open. A finite VTable cannot directly contain an unbounded family of generic method instantiations without an explicit runtime/erasure strategy.

**Closure needed:** decide whether generic methods are forbidden on object-safe traits, allowed only with restricted monomorphized adapters, or supported through another approved representation. Define object safety and ABI per method. Do not assume one VTable slot can represent every generic instantiation.

### TO-17 — Auto traits and marker bounds affect object type identity and thread transfer

Whether a trait object can carry additional marker/auto-trait bounds (e.g. concurrency/sending properties) is not established. Auto-trait derivation and negative impls are also unresolved in 0082.

**Closure needed:** define composition of principal trait and marker/auto-trait bounds, canonical object type identity, structural proof for the erased concrete payload, and whether such bounds affect VTable identity or only static type checking. Thread transfer must rely on approved Send/Sync-like semantics; reference counting alone is not proof of thread safety.

### TO-18 — Async methods, cancellation and pinning are not covered by the object model

An async trait method can return an opaque state machine tied to a receiver borrow and may require pinning and cancellation cleanup. The available 0084/0088 proposals preserve async metadata/cleanup but do not define object-safe async method representation.

**Closure needed:** decide whether async methods are object-safe; if so define erased future representation, allocation policy, lifetime capture, pinning, cancellation, Drop and ABI. Keep this separate from Task scheduling and from ordinary synchronous VTable calls.

### TO-19 — FFI, callbacks and plugin boundaries need an explicit restriction

No verified source says trait objects are C ABI-compatible or may cross foreign/plugin boundaries. A compiler-internal VTable is not automatically a stable external ABI.

**Closure needed:** define whether trait objects may cross Cyrastra package boundaries, dynamic library boundaries, callbacks or FFI. If not, reject such use or require explicit Bridge wrappers. If yes, specify versioned VTable ABI, allocator/drop ownership, unwind policy, symbol visibility and lifetime contract. Do not expose implementation-private VTables as C ABI.

### TO-20 — Devirtualization and inlining must preserve observable identity and semantics

Even if the compiler proves a single implementation, converting an indirect call to a direct call is only valid if it preserves method target, receiver adjustment, exception/unwind behavior, Drop, aliasing and any observable function/object identity semantics.

**Closure needed:** define optimization legality after object semantics are approved. Preserve debug/profiling attribution and invalidation dependencies. Dynamic dispatch must not become an excuse for the optimizer to erase identity or cleanup obligations.

### TO-21 — Incremental compilation must invalidate VTable and dispatch facts on semantic changes

VTable layout and method target sets depend on trait method declarations, supertraits, impl selection, associated type bindings, object-safety rules, target ABI and visibility/export roots.

**Closure needed:** derive stable semantic VTable identity from trait/object type and validated impl/dependency snapshots; derive target-specific physical table/codegen cache identity separately. Changes to trait methods, supertraits, impls, associated types, ABI version or target must invalidate affected tables and callers. Unknown/stale facts fail closed.

### TO-22 — Current compiler infrastructure cannot implement trait objects

Stage 0 currently provides source storage/session, diagnostics, NameTable and generic AST graph storage. It does not implement source trait declarations, method/receiver resolution, trait selection, object-safety analysis, trait-object AST/type representation, VTable construction, dynamic call lowering or runtime support.

**Disposition:** do not add placeholder TraitObjectType, ObjectSafetyChecker, VTableBuilder, DynamicCallLowering or runtime targets/APIs before the source authorities and Gate A/B contracts close.

## 4. Responsibility boundaries

| Concern | Owner candidate | Must not be owned by |
|---|---|---|
| Trait object source syntax and object safety | 0080 + grammar 0002/0072 | IR ABI/backend |
| Trait and supertrait method set | 0081/0082/0079 | VTable slot numbering |
| Impl selection and associated type proof | 0073/0082 + 0103 after approval | Runtime VTable lookup |
| Object lifetime, ownership, borrow, Drop | 0027 + 0083 | Physical ABI classifier |
| Source trait-object type/layout | 0075/0076/0080 | LLVM data layout alone |
| Runtime metadata and lifecycle | 0080/0043 | Frontend convenience structs |
| Physical VTable/call ABI | 0075/0043, then IR 0095 | Source type checker |
| Dynamic call lowering and preservation | 0088/0089/0096 | Trait resolution |
| Physical argument/receiver strategy | ABI and validated Smart Passing | Semantic ownership inference |
| Incremental VTable/codegen cache | 0059 candidate + domain owners | Cache key inventing semantic legality |

This map is provisional; it does not change canonical ownership or approve any specification.

## 5. Required closure order

1. Recover/authenticate CYR-DOC-0080, 0075, 0076, 0027, 0043, 0050 and 0079, or obtain explicit owner approval for new versioned authorities.
2. Close trait/method/supertrait identity and coherence (0081/0082/0073).
3. Close source trait-object type syntax and canonical type identity.
4. Define method-level object-safety and associated-type/GAT binding.
5. Define object ownership/lifetime forms and Drop/escape rules.
6. Define abstract object representation and VTable identity/lifecycle.
7. Define supertrait upcasting and method-slot mapping.
8. Define source-level static/dynamic dispatch and conversion policy.
9. Define trait-object method ABI, runtime metadata, unwind and FFI boundaries.
10. Amend typed AST/IR/lowering contracts to consume the approved semantic facts.
11. Implement runtime and backend only after Gate A/B acceptance.
12. Add conformance tests for accepted/rejected object forms, dispatch, upcast, lifetime, Drop, ABI and incremental invalidation.

## 6. Gate implications and guardrails

- AUTH-01 remains unresolved; this audit does not select Path A or Path B.
- Gate A GA-01…GA-16 remains open.
- Detailed GA-05 source Type/ABI contract remains open/blocking; ICP-1 Option A does not approve trait-object representation.
- Gate B remains open; 0084/0088/0095 v0.2 drafts are not complete source object authorities.
- CYR-DOC-0080 and source ABI/lifetime authorities remain Unverified.
- No fat-pointer layout, VTable schema, object syntax, object-safety rule, upcast conversion, FFI ABI or default dispatch policy is approved here.
- Do not infer Cyrastra design from Rust/C++/Swift or any other language.
- Do not promise dynamic dispatch is zero-cost. Static/dynamic dispatch and devirtualization require explicit semantic and measurement evidence.
- Do not add placeholder compiler targets or positive source fixtures.
- Do not change `main`.

## 7. Changelog

- **2026-12-23:** Added TO-01…TO-22 after inspecting the surviving GAT/object-safety text and current IR ABI/frontend/lowering proposals. Explicitly records missing 0080/source authorities and separates source semantics from physical representation. No production code, owner decision, source rule or gate status changed.
