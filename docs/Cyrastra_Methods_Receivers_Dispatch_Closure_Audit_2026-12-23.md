# Cyrastra — Methods, Receivers & Dispatch Closure Audit — 2026-12-23

**Status:** Non-normative source-authority and cross-specification closure audit. No method syntax, receiver rule, overload policy, constructor rule or dispatch semantics are approved.
**Branch:** develop
**Audited baseline:** 0163f800e9fa0dd8d95c6590780537c0c64de2ac

## 1. Scope and evidence boundary

Reviewed:
- `docs/Cyrastra_Document_Registry.md`;
- `docs/Cyrastra_AUTH01_Master_Archive_Content_Traceability_Audit_2026-12-22.md`;
- `docs/Cyrastra_GA06_GA07_GA08_GA09_GA13_Source_Authority_Evidence_Audit_2026-12-22.md`;
- `docs/Cyrastra_TypeInference_Generics_Traits_Monomorphization_Integrated_Audit_2026-12-23.md`;
- `docs/Cyrastra_TraitImplementation_Coherence_Supertraits_Audit_2026-12-23.md`;
- `docs/Cyrastra_TraitObjects_DynamicDispatch_ObjectSafety_ABI_Audit_2026-12-23.md`;
- Gate A and Gate B closure/readiness documents.

The registry lists:
- CYR-DOC-0078 — Constructors & Initialization Semantics, Source Verification **Unverified**;
- CYR-DOC-0079 — Methods, Receivers & Method Dispatch, Source Verification **Unverified**;
- CYR-DOC-0080 — Trait Objects & Dynamic Dispatch, Source Verification **Unverified**;
- CYR-DOC-0073 — Type Inference & Trait Resolution, **Unverified**;
- CYR-DOC-0079/0080 and source grammar/type/ownership/ABI authorities have not been found as standalone originals in the inspected repository tree.

The consolidated archive audit provides only limited related evidence:
- §36 describes a semantic pipeline in which Trait / Overload Resolution produces resolved calls with deterministic resolution;
- §36.3–36.8 identify conversion/overload ranking and other cross-pass invariants as incompletely formalized;
- §38 acknowledges that semantic architecture is spread across separate documents, partially formalized, and not proof of implementation.
These are architecture summaries, not the complete 0079 clauses or accepted owner decisions.

**Critical limitation:** no standalone 0079 source body was available. This audit cannot claim line-by-line verification of CYR-DOC-0079. Method forms such as `self`, `&self`, `&mut self`, inherent methods, associated functions, constructors and overloads are treated below as closure topics, not confirmed Cyrastra syntax.

## 2. Confirmed evidence vs unresolved design

| Evidence | What it supports | What it does not support |
|---|---|---|
| Archive §36 | A Trait / Overload Resolution stage and deterministic resolved calls are part of the described architecture | Exact lookup order, receiver syntax, ranking rules, overload set or accepted source grammar |
| Archive §36.3–36.8 | Conversion/overload ranking and pass invariants remain incompletely formalized | Any specific implicit conversion or overload preference |
| CYR-DOC-0079 registry row | A canonical Methods/Receivers/Dispatch authority is expected | Its original clauses, current design status or owner approval |
| CYR-DOC-0078 registry row | Constructors/initialization have a separate authority boundary | Constructor syntax, initialization order, field rules or relation to methods |
| 0073 registry row | Type inference and trait resolution have a separate authority boundary | Method inference or trait-selection implementation |
| 0080 registry row | Trait-object dispatch has a separate authority boundary | Dynamic method-call representation or VTable ABI |

## 3. Findings

### METH-01 — Canonical method/receiver authority is unavailable

CYR-DOC-0079 remains Unverified and its standalone original was not found. The archive pipeline summary cannot replace its source rules.

**Closure needed:** recover/authenticate the original or obtain explicit owner authorization for a new versioned authority. It must define method declarations, receiver forms, lookup, resolution, call semantics and dispatch boundaries. Do not mark the original recovered.

### METH-02 — Method declaration grammar is not established

No verified source specifies whether methods are declared inside traits, impl blocks, classes, structs or separate extension blocks; nor whether methods can be free-standing or imported through modules.

**Closure needed:** source grammar must define declaration containers, method names, visibility, generic parameter placement, attributes, receiver syntax and association with a nominal type or trait. Do not infer grammar from examples in unrelated proposals.

### METH-03 — Inherent methods and trait methods need separate identity and lookup rules

The available summary says Trait / Overload Resolution exists, but it does not define whether inherent methods take precedence over trait methods, whether traits must be in scope, or how multiple applicable traits are considered.

**Closure needed:** define distinct declaration identities and candidate sources for inherent and trait methods. Specify scope/import requirements, precedence, shadowing, ambiguity and qualified-call syntax. NameTable string equality is not method resolution.

### METH-04 — Receiver forms and ownership semantics are unresolved

Common forms such as by-value receiver, shared borrow, mutable borrow, pinned receiver or raw pointer receiver are not confirmed Cyrastra syntax. The relationship between receiver spelling and semantic transfer is unspecified.

**Closure needed:** define receiver categories in source semantics, including whether each consumes, borrows, mutably borrows, pins or merely addresses the receiver. Map each form to Place/Borrow/ownership facts before ABI lowering. Never infer ownership from a physical pointer or indirect argument.

### METH-05 — Receiver adjustment and auto-borrow/deref policy are unspecified

No verified source determines whether method calls may implicitly borrow, reborrow, dereference, pin, copy or move a receiver; how many adjustments may be chained; or which adjustment wins.

**Closure needed:** specify an ordered, finite receiver-adjustment relation and its interaction with ownership, mutability, deref coercions, reference nesting and temporary lifetimes. If more than one candidate requires different adjustments, define deterministic ambiguity behavior. No implicit adjustment may bypass borrow checking.

### METH-06 — Method lookup and overload resolution are not the same operation

Lookup identifies declarations visible from a receiver/type and lexical context. Overload resolution chooses among viable candidates after argument/receiver constraints. The archive summary's single “Trait / Overload Resolution” stage does not define the internal boundary.

**Closure needed:** establish explicit stages and data contracts for candidate collection, access/visibility filtering, receiver adjustment, generic inference, argument applicability, conversion ranking, trait proof and final selection. Publish a resolved declaration identity; downstream passes must not repeat name-based lookup.

### METH-07 — Conversion ranking is an acknowledged open gap

The archive audit explicitly identifies conversion/overload ranking as incompletely formalized. There is no approved ordering for exact matches, reborrows, numeric conversions, user-defined conversions, trait conversions, deref coercions or variadic/default-argument adjustments.

**Closure needed:** owner-approved conversion categories and ranking/partial-order rules, including ambiguity when candidates are incomparable. Do not implement C++-like ranking, Rust-like coercions or a guessed “fewest conversions” rule.

### METH-08 — Generic method inference remains outside the accepted contract

0104 explicitly leaves generic methods and generic trait methods Open. The existing generic function proposal cannot be assumed to cover method-level type parameters, receiver-driven inference or method bounds.

**Closure needed:** define method generic parameter scope, inference sources (receiver, explicit type args, arguments, expected result and bounds), interaction with trait parameters and monomorphization identity. Do not silently reuse the generic free-function algorithm.

### METH-09 — Trait method candidate selection depends on coherence and supertrait closure

Method lookup through traits depends on a complete validated impl inventory, trait bounds, supertrait obligations, associated-type normalization and ambiguity policy. Those authorities remain Unverified/Proposed.

**Closure needed:** trait method candidates must reference stable TraitId/ImplId/MethodId and validated coherence facts. Define inherited methods, duplicate paths and default-method conflicts before method selection. Do not let method lookup synthesize missing impls or resolve coherence conflicts.

### METH-10 — Trait defaults, overrides and method identity need an explicit contract

The surviving §20 summary mentions default-method conflicts, but the full authority is unavailable. It does not specify whether a trait impl may override defaults, how overrides map to declarations, or whether methods from multiple supertraits can collide.

**Closure needed:** define method identity, default body inheritance, override rules, qualified disambiguation, ambiguity diagnostics and consistency with VTable slot identity. Source method identity must remain distinct from backend symbol and VTable slot number.

### METH-11 — Static/associated functions and instance methods must be distinguished

The available sources do not establish whether methods without a receiver exist, how they are called, or whether they participate in receiver-based lookup/overloading.

**Closure needed:** define associated functions vs receiver methods, namespace and qualification rules, generic inference, visibility and dispatch. A receiver-less function must not be assigned a synthetic receiver or VTable slot without an explicit rule.

### METH-12 — Constructors are a separate semantic authority

CYR-DOC-0078 owns Constructors & Initialization and is Unverified. Constructors must not be casually treated as ordinary methods: object creation, initialization completeness, field evaluation order, failure cleanup and Drop may have distinct semantics.

**Closure needed:** close 0078 and define how constructor declarations are named/selected, how overloads interact with method resolution, and how initialization/Drop obligations are verified. Method dispatch must not bypass definite initialization.

### METH-13 — Method overloading and operator overloading boundaries are not established

The archive mentions overload resolution generally, but no available evidence says whether method overloading is supported, whether free functions and methods share overload sets, or whether operators are desugared to methods.

**Closure needed:** decide the initial language subset. If overloading exists, define overload-set identity, parameter/receiver matching, return-type participation (if any), generic candidates and ambiguity. If operators use methods, define exact desugaring and avoid a second independent overload mechanism.

### METH-14 — Visibility and import scope affect candidate collection

Method candidates may depend on module/package visibility and trait imports. GA-14/15 name resolution and visibility/linkage remain open.

**Closure needed:** define which declarations enter lookup based on module, package, imports, re-exports, source visibility and linkage. Compiler/linker symbol visibility must remain distinct from source method accessibility.

### METH-15 — Async methods need receiver-lifetime and cancellation semantics

Async methods can capture receiver borrows across suspension and may require pinning, cancellation and cleanup. The available method and trait-object proposals do not establish async receiver legality.

**Closure needed:** define whether async methods are permitted for each receiver category, how the receiver is retained across suspension, pinning and Send/Sync constraints, cancellation cleanup, and async trait-object restrictions. Do not equate Task scheduling with OS thread creation.

### METH-16 — Unsafe methods and pointer receivers need explicit provenance boundaries

The registry includes an unresolved memory/pointer-provenance authority. No available method document defines unsafe receiver operations, raw-pointer method calls or aliasing requirements.

**Closure needed:** define unsafe call obligations, pointer validity/provenance, alignment, initialization and aliasing checks. A method call must not upgrade an unchecked pointer into a valid Place or reference.

### METH-17 — Dynamic dispatch must consume resolved method identity

The 0080 audit already establishes that VTable lookup must not rerun trait resolution or name-based method lookup. The missing 0079 contract must define how a source method maps to a trait method identity and then to runtime dispatch.

**Closure needed:** separate static method resolution from dynamic call lowering. A dynamic call should carry an already-resolved trait/method identity and validated object-safe receiver; VTable slot mapping belongs to the object/runtime ABI contract.

### METH-18 — ABI receiver lowering must preserve source receiver semantics

IR ABI 0095 v0.2 distinguishes logical signatures from physical carriers and states that indirect passing does not imply Borrow/Move/Copy. It does not establish source receiver semantics.

**Closure needed:** source 0079/0075 define receiver meaning; Place/ownership authorities define semantic facts; ABI classifies physical carriers. Hidden receiver parameters, indirect object handles, receiver adjustments and return values must preserve ownership, lifetime, aliasing and cleanup.

### METH-19 — Method calls must preserve argument evaluation and effect semantics

GA-06/08/09/13 call/return/effect contracts remain open. Method calls add receiver evaluation and possible receiver adjustment to the ordinary call sequence.

**Closure needed:** define evaluation order among receiver expression, receiver adjustments and arguments; exactly-once evaluation; sequencing with nested calls; panic/unwind/cancellation; effects and normal-return evidence. The method receiver must not be evaluated twice during overload probing or lowering.

### METH-20 — Error recovery must avoid cascading method-resolution artifacts

Unknown receiver type, missing method, inaccessible method, ambiguous candidates, failed trait proof and invalid receiver adjustment are distinct failures. Current Stage 0 diagnostics do not provide stable codes, producer provenance or recovery policy.

**Closure needed:** GA-16 must define stable diagnostics, deterministic ordering, ambiguity notes, candidate notes and error recovery. Invalid method resolution must not fabricate a callable identity or permit code generation as if selection succeeded.

### METH-21 — Incremental invalidation must include method candidate dependencies

Method selection can change when an impl is added/removed, a trait is imported, a supertrait changes, a receiver type changes, visibility changes or a generic constraint is edited.

**Closure needed:** record dependencies on receiver type, lexical scope/import set, candidate inventory, trait/impl snapshot, supertrait closure, conversion rules and source profile. Cache invalidation must re-run the affected resolution; stale candidate lists cannot be reused.

### METH-22 — Current Stage 0 has no method frontend or call resolver

Current Stage 0 provides source storage/session, diagnostics, NameTable and generic AST graph storage. It does not implement method syntax, typed receiver expressions, method candidate collection, overload ranking, trait method selection, receiver borrow analysis or method-call IR lowering.

**Disposition:** do not add placeholder MethodResolver, ReceiverAdjuster, OverloadResolver or method-call AST/IR APIs before source authorities and Gate A/B closure.

## 4. Responsibility boundaries

| Concern | Owner candidate | Boundary |
|---|---|---|
| Method/receiver source syntax and semantics | 0079 + grammar 0002/0072 | Declaration/call forms, receiver and dispatch rules |
| Constructors and initialization | 0078 | Construction, initialization and failure cleanup |
| Nominal type/member identity | 0077 + source type 0025 | Type/member identity and scope |
| Trait impl inventory/coherence | 0082 | Validity of impl universe |
| Supertrait/default method composition | 0081 | Inherited requirements and conflicts |
| Trait candidate selection/inference | 0073 | Bounds, candidate applicability and selected impl |
| Ownership/Place/borrow | 0027 + 0083 | Receiver semantic transfer and lifetime |
| Trait object/dynamic dispatch | 0080 | Object safety, runtime dispatch representation |
| Source ABI/layout | 0075/0076/0043 | Physical call and object representation |
| IR ABI/lowering | 0088/0095 and downstream IR authorities | Preserve approved source semantics |
| Diagnostics | 0008 / GA-16 | Stable errors and recovery |
| Incremental dependency tracking | 0059 candidate + domain owners | Invalidation, not semantic legality |

This map is provisional and does not change canonical ownership or approve any specification.

## 5. Dependency-aware closure order

1. Recover/authenticate 0079, or obtain explicit owner authorization for a new versioned edition.
2. Close source grammar and nominal type/member identity (0002/0072/0077/0025).
3. Close constructors and initialization (0078).
4. Close source ownership/Place/borrow receiver semantics (0027/0083).
5. Close trait impl inventory, coherence and supertrait/default method rules (0081/0082).
6. Close type inference, trait selection and generic method scope (0073/0104 after approval).
7. Define candidate collection, receiver adjustment, conversion ranking and ambiguity.
8. Define static/associated function vs instance method and overload subset.
9. Define async/unsafe method boundaries.
10. Define static vs dynamic dispatch and mapping to 0080 object/runtime contracts.
11. Close source receiver ABI and IR lowering preservation.
12. Close diagnostics, evidence freshness and incremental invalidation.
13. Amend typed AST/IR/pass-manager documents after decisions.
14. Add positive/negative conformance fixtures only after owner approval and Gate B acceptance.

## 6. Gate implications and guardrails

- AUTH-01 remains unresolved; this audit does not select Path A or Path B.
- Gate A GA-01…GA-16 remains open.
- Detailed GA-05 source Type/ABI contract remains open/blocking; ICP-1 Option A does not define method receiver ABI.
- Gate B remains open.
- CYR-DOC-0078/0079/0073 and source grammar/type/ownership/ABI authorities remain Unverified or Proposed as registered.
- The archive's deterministic Trait / Overload Resolution stage is not approval of any concrete overload/receiver rules.
- No `self` / `&self` / `&mut self` syntax, auto-borrow, overload ranking, constructor-as-method, or dispatch default is approved here.
- Do not infer Cyrastra semantics from Rust, C++, Swift, Java or another language.
- Do not add placeholder targets or positive source fixtures.
- Do not change `main`.

## 7. Changelog

- **2026-12-23:** Added METH-01…METH-22 based on registry status and surviving §36 pipeline/overload summaries. Explicitly records missing 0079 body and distinguishes evidence from proposed closure topics. No production code, owner decision, source rule or gate status changed.
