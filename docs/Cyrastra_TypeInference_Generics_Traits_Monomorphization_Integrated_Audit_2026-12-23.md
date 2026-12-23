# Cyrastra — Type Inference, Generics, Traits & Monomorphization Integrated Closure Audit — 2026-12-23

**Status:** Non-normative source-grounded reconciliation of available archive-derived proposals and registry authority status. No language rule or implementation permission is approved.
**Branch:** develop
**Audited baseline:** 353d08125bf4cad4ca89505f586c5d495366a00b

## 1. Scope and evidence status

Reviewed:
- docs/Cyrastra_Document_Registry.md and docs/Cyrastra_Specification_Recovery_Plan.md;
- docs/Cyrastra_Type_Generics_Traits_Grammar_Reconciliation_Audit_2026-12-20.md;
- archive-derived CYR-DOC-0102 (master archive §16), CYR-DOC-0103 (§22), CYR-DOC-0104 (§24);
- relevant current Gate A / Gate B records and downstream v0.2 contracts for typed AST, frontend pipeline, IR types/layout, ABI and incremental/build cache boundaries.

Source evidence is mixed:
- CYR-DOC-0073 (Type Inference & Trait Resolution), 0077 (Struct/Class/Object), 0078 (Constructors), 0079 (Methods/Receivers/Dispatch), 0080 (Trait Objects/Dynamic Dispatch), 0081 (Trait Composition/Supertraits), 0082 (Trait Implementation/Coherence), and the underlying 0002/0003/0025/0072/0075/0076 authorities remain registry-listed **Unverified**. Their standalone originals were not found in the inspected tree.
- CYR-DOC-0102/0103/0104 contain the complete surviving archive sections, but are **Partial — archive text available**, **Draft / Proposed**. Their independent original WritingBlock/file provenance is not confirmed.
- The master archive overview is summary material, not a complete grammar, type theory, inference algorithm or accepted subset.
- The prior 2026-12-20 audit is useful reconciliation evidence but is itself non-normative.

This document distinguishes explicit text in available drafts from inferred integration gaps. It does not claim that missing original specifications have been reviewed clause-by-clause.

## 2. Source-derived proposal inventory

| Area | Available draft statements | Open authority dependency |
|---|---|---|
| Generic bounds (0102 §16) | Trait bounds, multiple bounds, associated-type equality, lifetime/type equality and future const/value constraints; Constraint Set; deterministic solver proposal | 0072 grammar, 0025 type equality, 0073 inference/resolution, 0082 coherence, 0027 lifetime |
| Associated types/GAT (0103 §22) | Trait associated types, optional defaults, parameterized GAT, qualified projections, normalize after implementation resolution, equality by proof | 0073, 0080–0082, 0025, 0027, 0075 |
| Generic functions (0104 §24) | Generic environment, body checking against declared bounds, argument inference, compile-time monomorphization, recursion/resource controls, specialization cache | 0072/0073/0082, 0075/0076, 0059 |
| Trait implementation/coherence | Prior archive §18 summarized orphan/overlap/blanket/specialization/negative-impl proposals | 0082 original Unverified |
| Trait composition/supertraits | Prior archive §20 summarized transitive requirements, inherited methods/default conflicts and associated items | 0081 original Unverified |
| Trait objects/dynamic dispatch | 0103 proposes fixing associated types for object representation and restrictive default for GAT object safety | 0080 original and 0075 ABI Unverified |
| Typed frontend/IR | 0084/0085 v0.2 proposals provide typed facts and pass lifecycle boundaries | They do not define source type or inference rules |
| IR layout/ABI | 0094/0095 v0.2 proposals govern IR type/layout and calling convention | They do not replace source type semantics/layout/ABI authority |

## 3. Findings

### TGM-01 — Where-clause placement differs between 0102 and 0104 examples

CYR-DOC-0102 §16.4 recommends a single placement after the generic/function parameter list and before the body, while also listing alternative positions as possible. CYR-DOC-0104 §24.2 gives examples such as function max<T>(...) returns T where T: Comparable, placing the clause after the return type. The two texts are both Draft / Proposed.

**Required closure:** one grammar owner (0072 candidate) must choose a single production and update examples in 0102/0103/0104 consistently. The parser must not accept multiple forms by convenience unless explicitly approved.

### TGM-02 — Constraint solving, trait selection and coherence lack a staged contract

0102 §16.5 describes normalization to a Constraint Set, substitution, Trait Resolution, associated-type/type-equality checks, cycle detection and diagnostics. 0103 §22.5/22.9 requires implementation resolution before projection normalization. The prior archive §18 describes coherence as a property of the implementation set and proposes checking it before monomorphization.

**Required closure:** define separate responsibilities and an explicit ordering for:
1. declaration/impl inventory and well-formedness;
2. coherence validation of the relevant implementation set;
3. candidate applicability under substituted bounds;
4. trait selection and proof production;
5. associated-type projection normalization;
6. type inference variable solving and ambiguity resolution;
7. generic body checking and specialization eligibility.

The exact algorithm may interleave some steps, but every dependency and termination rule must be explicit. A solver result must not silently stand in for global coherence.

### TGM-03 — Type equality and projection normalization have no verified source authority

0102 includes type equality constraints. 0103 says associated projections are equal only with a proof after normalization and matching names are insufficient. Neither defines the complete source type identity/equality relation. CYR-DOC-0025 remains Unverified; 0094 v0.2 owns IR type/layout, not source equality.

**Required closure:** source type authority must define nominal/structural identity, aliases, projections, opaque types, recursive types, inference variables, normalization equivalence and error/unknown states. IR type identity must be a downstream mapping, not a substitute.

### TGM-04 — GAT parameter support is inconsistent in scope and depends on unfinished lifetime semantics

0103 §22.4 permits type parameters in principle, proposes lifetime parameters only after lifetime formalization, and excludes const/value parameters from the required v1.0 minimum pending const generics. The example type Item<'a> where Self: 'a is illustrative, not approved grammar. 0027 source lifetime authority is Unverified and 0072 grammar is Unverified.

**Required closure:** decide the first supported GAT parameter categories and their binding/substitution rules. Do not parse or type-check lifetime GATs before lifetime syntax, outlives semantics, higher-ranked bounds and projection behavior are approved.

### TGM-05 — GAT normalization, equality and cycles need one proof/termination model

0103 §22.5–22.7 requires implementation resolution before normalization, proof-based equality, and cycle diagnostics. §22.6 warns about mutual projections and infinite recursion. 0102 adds cyclic constraints and resource limits but does not define whether projection cycles and general constraint cycles share a mechanism.

**Required closure:** define a normalization relation, proof provenance, canonical form, cycle classification, recursion/resource limits and deterministic diagnostics. Distinguish a recursive type definition that may be legal from a non-terminating projection/solver computation.

### TGM-06 — Coherence and implementation-set identity are prerequisites for sound projection and specialization

0103 relies on coherence to ensure a selected implementation gives a stable associated type. 0104 includes selected implementation bindings in specialization identity. The available text does not define how the implementation set is scoped (crate/package/workspace), how downstream additions affect coherence, or how impl identity/version enters incremental dependencies.

**Required closure:** 0082 must define orphan/overlap/blanket/negative/auto-trait/specialization policy and stable implementation identity. 0059/build cache may consume that identity but must not define coherence.

### TGM-07 — Generic body checking and inference sources are under-specified

0104 §24.4 permits inference from actual argument types, expected return type, call context and where constraints. §24.5 says the body is checked once in a generic environment against declared constraints. The draft does not define inference-variable kinds, variance, bidirectional checking, defaulting, overload interaction, higher-ranked constraints, or how expected result type contributes without circularity. 0073 is Unverified.

**Required closure:** 0073 must own inference judgments/algorithm, candidate selection, ambiguity and error recovery. Specify which call-site contexts contribute constraints, when inference is finalized, and ensure runtime values never alter static types. Define the generic-body environment separately from per-call inference.

### TGM-08 — Generic methods and trait methods are outside the resolved generic-function contract

0104 §24.12 explicitly leaves generic methods and generic trait methods Open. 0079 (method/receiver/dispatch), 0080 (trait objects) and 0081/0082 (traits) are Unverified. The current draft cannot be read as authorizing generic methods, generic vtable methods, or object-safe generic dispatch.

**Required closure:** decide generic methods and trait methods separately, including receiver inference, method-level parameters, trait-level parameters, vtable/object-safety restrictions, method lookup and monomorphization ownership.

### TGM-09 — “Specialization” is overloaded and risks confusion with language specialization

0104 uses “specialization” to mean a concrete monomorphized instance, while the coherence discussion in archive §18 uses specialization in the language-design sense of overlapping impl selection/refinement, which remains proposed/open.

**Required closure:** use distinct terms, e.g. “monomorphized instance/instantiation” for concrete generic code generation and “impl specialization” for a language feature that refines overlapping implementations. Explicitly decide whether impl specialization is excluded from the initial language subset.

### TGM-10 — Monomorphization identity and cache key are not yet sufficient as an implementable contract

0104 §24.7 lists generic declaration, concrete arguments, relevant const arguments, normalized associated types and selected implementation bindings. §24.10 requires invalidation when body/public bounds/parameters/associated bindings change. It does not fully specify stable declaration identity, compiler/source authority versions, target/ABI dimensions, dependency closure, implementation-set fingerprint, visibility/export roots, algorithm version, cache schema version or atomic publication.

**Required closure:** derive specialization identity from stable declaration and normalized semantic inputs, then separately derive target-specific codegen cache identity. Semantic specialization identity and physical object/build cache key must not be conflated. Build cache must include toolchain/target/ABI inputs; semantic cache must use domain-approved fact dependencies.

### TGM-11 — Monomorphization recursion and resource limits lack observable deterministic policy

0104 §24.6 requires reuse of a specialization already being generated and limits on depth/count, but leaves exact policy Proposed. Mutual recursion, growing type arguments (e.g. recursive nesting), cross-module recursion, error recovery and cancellation are not specified.

**Required closure:** define specialization states (discovered, queued, in progress, complete, failed), recursive-edge behavior, cycle detection vs expanding recursion, per-compilation and per-declaration budgets, deterministic limit diagnostics, cancellation cleanup and no partial artifact publication.

### TGM-12 — Code sharing must preserve address, ABI and diagnostic identity

0104 §24.8 permits merging identical/equivalent machine bodies only if type identity, ABI, diagnostics, debug information and function-address behavior remain intact. It does not define address observability, generic instance symbol identity, linker ICF interaction or debug/type metadata rules.

**Required closure:** treat code folding as a backend/linker optimization after semantic monomorphization. Define whether distinct instantiations have distinct observable function identities/addresses and ensure code sharing cannot change that contract. Do not merge semantic instance IDs merely because machine bodies match.

### TGM-13 — Generic export and reflection roots affect reachability

0104 §24.6 says unused generic functions need not emit code unless needed for export, reflection or other explicit mechanisms; §24.9 prohibits assuming a generic declaration maps directly to C ABI. Module/reflection authorities 0101 and ABI 0075 are Unverified.

**Required closure:** define exported generic API model, specialization set selection, reflection metadata and retention roots, stable external symbols, bridge/FFI behavior and versioning. Linker exports and reflection reachability must not silently broaden source visibility.

### TGM-14 — Trait objects, GAT and ABI boundary remain unclosed

0103 §22.8 proposes fixing associated types for trait objects and treats GAT-bearing traits as non-object-safe by default unless a safe VTable representation is proven. This depends on object safety, receiver rules, method set, metadata layout and calling convention; 0080/0079/0075 are Unverified.

**Required closure:** establish object safety and trait-object representation independently. A trait object must not retain an unresolved associated type projection unless an explicit runtime representation exists. Do not infer VTable layout from 0095 ABI proposal alone.

### TGM-15 — Generic parameter and where-clause syntax cannot be frozen independently of the general grammar

0102–0104 contain illustrative syntax for generic functions, impls, associated types, projections, lifetimes and function types. The earlier grammar audit already lists unresolved nested generic closing tokens, function types/tuples and tokenization. 0072 is Unverified.

**Required closure:** 0072/0002 authority must cover nested generic delimiters, qualified projections, generic impl headers, where clause placement, lifetime tokenization, function type syntax, trailing expressions and error recovery before positive parser fixtures are treated as normative.

### TGM-16 — Trait composition and inherited requirements are still an upstream gap

The archive §20 summary proposes transitive supertrait requirements, method/default conflict rules, associated item compatibility and no automatic synthesis of all supertrait implementations by default. 0081 is Unverified. These rules affect whether a bound is satisfied and which methods/associated types are available.

**Required closure:** 0081 must define supertrait closure, implementation obligations, method lookup/default conflicts, associated item inheritance and object upcasting, then 0073/0082 consume the resulting normalized trait requirements.

### TGM-17 — Current compiler infrastructure cannot yet host a safe implementation

Stage 0 contains generic AST graph storage and name interning, not typed generic declarations, type variables, constraint sets, trait implementation inventory, projection normalization, coherence, monomorphization or specialization cache. 0084/0085 v0.2 are Draft / Proposed and do not authorize a concrete source grammar/type rule.

**Disposition:** do not add placeholder TypeSolver, TraitResolver, GenericInstantiator or MonomorphizationCache targets/APIs before the source authorities and Gate A/B contracts close.

## 4. Dependency and ownership model

Provisional owner map, subject to source verification and owner decisions:

| Contract | Owner candidate | Required downstream consumers |
|---|---|---|
| Generic syntax / where / projection grammar | 0072 + lexer/parser authority 0002 | 0102–0104, frontend |
| Source type identity/equality | 0025 | 0073, 0102/0103, 0084 |
| Constraint solving and inference | 0073 | 0102/0103/0104, 0084/0085 |
| Impl inventory, overlap/coherence, orphan policy | 0082 | 0073, 0103/0104 |
| Supertraits and inherited members | 0081 | 0073/0082/0079/0080 |
| Associated types/GAT | 0103 (archive-derived) | 0073/0082/0080/0104 |
| Generic function semantics and monomorphized instances | 0104 (archive-derived) | 0073/0082/0075/0059 |
| Methods/receivers/dispatch | 0079 | 0073/0080/0104 |
| Trait object/object safety | 0080 | 0079/0081/0103/0075 |
| Source layout and ABI | 0076/0075 | 0104, IR/ABI lowering |
| Semantic facts and typed frontend representation | 0084/0085 v0.2 proposals | IR boundary |
| IR layout and ABI realization | 0094/0095 v0.2 proposals | backend/linker |
| Specialization cache/build fingerprints | 0059 candidate + domain owners | build orchestration |

## 5. Dependency-aware closure order

1. Recover/authenticate or obtain owner-authorized replacement for 0002, 0025, 0072, 0073, 0075, 0076, 0077–0082.
2. Close source type identity/equality and generic grammar ownership.
3. Close trait declaration/implementation inventory, supertrait closure, coherence and stable impl identity.
4. Close inference/constraint solving phase contract and proof/ambiguity/termination behavior.
5. Close associated type/GAT syntax, normalization and object-safety constraints.
6. Close generic body checking and call-site inference sources.
7. Decide the bounded initial language subset (e.g. whether GAT, trait objects, generic methods, const generics, negative impls and impl specialization are deferred). Any suggested subset requires explicit owner approval.
8. Close monomorphized instance identity, recursion and resource budgets.
9. Close generic export/FFI/reflection policy and source/physical ABI mapping.
10. Define semantic and target-specific cache identities, invalidation and deterministic artifact publication.
11. Amend 0084/0085 and downstream IR/ABI contracts to consume the approved facts.
12. Add conformance tests only after each corresponding owner decision is accepted.

## 6. Gate implications

- AUTH-01 remains unresolved; this audit does not select Path A or B.
- Gate A GA-01…GA-16 remains open; this audit does not close source grammar, type, trait or inference decisions.
- Detailed GA-05 source Type/ABI contract remains open/blocking; ICP-1 Option A remains the accepted direction only, not a completed source type/ABI specification.
- Gate B remains open; 0084/0085/0094/0095 proposals do not constitute an implementation-ready type/generic contract.
- No lexer/parser, type checker, trait resolver, GAT projection solver, monomorphizer or cache implementation is authorized by this audit.
- Compiler milestone progress remains 1/10 (10%).

## 7. Implementation guardrails

Until the relevant authorities are accepted:
- do not implement where parsing from the inconsistent examples;
- do not infer source type equality from IR type equality;
- do not conflate trait candidate selection, coherence and projection normalization;
- do not enable GAT lifetime/const parameters by implication;
- do not infer generic method/object safety from function generic examples;
- do not use “specialization” ambiguously;
- do not define cache keys from names or type spellings alone;
- do not let monomorphization choose ABI/layout or resolve source traits independently;
- do not implement generic code sharing before function identity/address semantics are defined;
- do not add speculative compiler targets or positive source fixtures.

## 8. Changelog

- **2026-12-23:** Added TGM-01…TGM-17 after re-reading the full available 0102–0104 archive-derived texts and the 2026-12-20 type/generics/traits reconciliation. No source rule, owner decision, production code or gate status changed.


## Follow-up Trait Implementation / Coherence audit — 2026-12-23

The follow-up [Trait Implementation, Coherence & Supertrait Closure Audit](Cyrastra_TraitImplementation_Coherence_Supertraits_Audit_2026-12-23.md) adds COH-01…COH-18. It explicitly limits conclusions to surviving archive summaries: proposed package-local orphan rule, conservative overlap rejection, no impl specialization for v1.0, unresolved blanket/negative/auto traits, and supertrait/default-method/associated-item/object-upcast topics. The complete §19/§20 bodies were not present in the inspected repository, so these are not treated as recovered or accepted normative clauses. The follow-up separates coherence validation, candidate applicability, trait selection, projection normalization and proof publication. All owner/source and Gate A/B statuses remain unchanged.


## Follow-up Trait Objects / Dynamic Dispatch audit — 2026-12-23

The follow-up [Trait Objects, Dynamic Dispatch, Object Safety & ABI Closure Audit](Cyrastra_TraitObjects_DynamicDispatch_ObjectSafety_ABI_Audit_2026-12-23.md) adds TO-01…TO-22. The only surviving object-specific text is the Draft / Proposed 0103 §22.8 recommendation to bind associated types needed for object-safe representation and conservatively reject GAT-bearing traits unless a selected form is VTable-safe. It does not establish a fat-pointer layout, VTable schema, source syntax, object lifetime, object-safety method rules, upcast representation or default dispatch policy. The follow-up separates source trait/ownership semantics from physical ABI and runtime representation. All owner/source and Gate A/B statuses remain unchanged.
