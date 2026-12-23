# Cyrastra — Trait Implementation, Coherence & Supertrait Closure Audit — 2026-12-23

**Status:** Non-normative audit of surviving archive summaries, source-verification records and cross-specification dependencies. It does not approve any trait rule.
**Branch:** develop
**Audited baseline:** ef52eb70d7378a0c6d95d6db53ceeeb31885a04d

## 1. Scope and evidence boundary

Reviewed:
- `docs/Cyrastra_Document_Registry.md`;
- `docs/Cyrastra_Type_Generics_Traits_Grammar_Reconciliation_Audit_2026-12-20.md`;
- `docs/Cyrastra_TypeInference_Generics_Traits_Monomorphization_Integrated_Audit_2026-12-23.md`;
- `docs/Cyrastra_AUTH01_Master_Archive_Content_Traceability_Audit_2026-12-22.md`;
- the available archive registry/changelog and surviving summaries of master-archive §19 (Trait Implementation & Coherence Rules, archive v0.3) and §20 (Trait Composition & Supertrait Semantics, archive v0.4).

**Critical limitation:** the inspected repository does not contain the complete body of archive §§19–20. The prior audit preserves only summaries and selected conclusions. Consequently this document is a boundary/closure audit, not a clause-by-clause verification of the full historical proposals.

Authority status:
- CYR-DOC-0082 — Trait Implementation & Coherence Rules: Source Verification **Unverified**, Design status not established.
- CYR-DOC-0081 — Trait Composition & Supertrait Semantics: Source Verification **Unverified**, Design status not established.
- CYR-DOC-0073 — Type Inference & Trait Resolution: Unverified.
- CYR-DOC-0080 — Trait Objects & Dynamic Dispatch: Unverified.
- CYR-DOC-0072 grammar, CYR-DOC-0025 source type semantics, CYR-DOC-0027 ownership/lifetime and CYR-DOC-0075 source ABI: Unverified.
- Archive-derived CYR-DOC-0102/0103/0104 are Partial / Draft / Proposed and cannot approve coherence, trait or source type rules.

## 2. What the surviving archive summaries actually support

The available summary material supports only these limited statements about the proposals:
1. Archive §19 is titled Trait Implementation & Coherence Rules.
2. The summary describes an Orphan Rule based on package ownership of a trait or target type.
3. It describes conservative rejection of overlapping implementations.
4. It describes no implementation specialization for v1.0 as a proposal/recommendation, not an accepted rule.
5. Blanket implementation policy is marked Proposed.
6. Negative implementation and auto-trait behavior remain unresolved.
7. Archive §20 describes transitive supertrait requirements, method/default conflict rules, associated-item compatibility and object upcasting.
8. The summary says trait composition does not remove orphan/overlap checking and does not automatically synthesize implementations for every supertrait by default.
9. TIC-001/002 and other decision items remain Open in the prior audit.

These statements are archive-summary evidence, not proof of exact wording, exhaustive conditions, exceptions, examples or owner approval.

## 3. Findings

### COH-01 — Orphan rule ownership unit is ambiguous

The surviving summary says “package ownership of Trait or target type”, but the actual meaning of package ownership is not available. Cyrastra also has unresolved Workspace, Project and Package identity contracts. A source module, project, workspace and distributable package must not be treated as interchangeable.

**Closure needed:** define the orphan rule's ownership unit and canonical identity: package/crate, package version, workspace project, or another approved unit. Specify how re-exports, dependencies, package aliases, generated types, built-in types, and multiple source modules within a package affect locality. Define the exact local-trait/local-type test and the first-local-type rule if any. Do not implement an intuitive Rust-like rule by analogy.

### COH-02 — Orphan rule exceptions and fundamental types are unspecified

The summary does not establish whether wrappers, references, pointers, tuples, arrays, function types, compiler-provided primitives or other fundamental constructors affect locality. It also does not establish how aliases and transparent wrappers are treated.

**Closure needed:** source type identity authority must classify nominal, structural, alias and fundamental constructors; coherence must define locality over that classification. Alias spelling must not accidentally change orphan legality.

### COH-03 — Overlap detection needs a formal relation, not textual comparison

Two impl headers may overlap after type substitution even when their written type expressions differ. Where-clauses can make applicability conditional, and deciding whether constraints are satisfiable may be substantially harder than unifying head types.

**Closure needed:** define the overlap relation over normalized impl heads and constraints, including generic parameters, associated type projections, lifetimes, const parameters if supported, aliases and recursive types. Define whether the initial policy rejects every head-unifiable pair conservatively or attempts constraint satisfiability. Define deterministic rejection when the solver cannot prove disjointness. Never use textual spelling as the overlap test.

### COH-04 — Blanket impl policy is not established

The prior summary explicitly marks blanket policy Proposed. Blanket impls interact with downstream extension, orphan rules, overlap, auto traits, negative impls and future library evolution.

**Closure needed:** decide whether blanket impls are allowed in the initial language subset; define their permitted parameter forms, locality, bounds, overlap behavior and compatibility impact. A blanket impl must enter the same global coherence inventory as every other impl.

### COH-05 — Impl specialization must be distinguished from generic monomorphization

Archive §19's “specialization” concerns selecting a more specific trait implementation; CYR-DOC-0104 uses “specialization” for a concrete monomorphized generic function instance. These are different concepts.

**Closure needed:** use “impl specialization” for a language feature that refines overlapping trait impls and “monomorphized instance” for generated generic code. If impl specialization is excluded initially, say so explicitly in an owner-approved decision. If supported later, define a strict ordering/partial order, overlap permission, parent-child relationships, negative/default behavior, downstream extensibility and coherence checking.

### COH-06 — Negative impl semantics are unresolved

Negative impls can mean explicit non-implementation, an opt-out from an auto trait, a coherence reservation, or a negative proof available to constraints. The summary does not identify which interpretation was intended.

**Closure needed:** specify whether negative impls exist; whether they are permitted only for auto traits or all traits; whether they are stable API promises; how they interact with positive impls, blanket impls and specialization; whether a negative fact can satisfy a generic negative bound; and how downstream crates are prevented from contradicting it. Do not infer negation from absence of a positive impl.

### COH-07 — Auto traits need a separate derivation and opt-out model

The summary marks auto-trait behavior unresolved. Auto traits may be derived structurally from fields, but that requires a defined type graph, ownership/pointer semantics, recursion behavior and negative opt-out rules. They must not be treated as ordinary blanket impls without an explicit design.

**Closure needed:** decide whether auto traits are in scope; define structural derivation for each type constructor, recursive and mutually recursive types, generic parameters, opaque/foreign types, unsafe boundaries and negative impls. Define whether auto-trait results are stable semantic facts and how dependency changes invalidate them.

### COH-08 — Coherence scope and implementation inventory are undefined

A coherence check requires a complete and stable set of relevant implementations. The available material does not define whether the set is one source file, module, package, dependency closure, workspace, target, or a compilation snapshot.

**Closure needed:** define an implementation inventory with stable ImplId, owning package identity/version, trait identity, target type identity, generic parameters, bounds, associated items, polarity and source provenance. Define which dependencies participate and how a new or changed impl invalidates prior trait-selection results.

### COH-09 — Cross-package evolution and downstream compatibility are not resolved

A package can add a blanket or otherwise broad impl in a later version, potentially causing overlap in downstream code. Orphan rules constrain who may add impls, but do not alone define semver compatibility or the effect of upstream additions.

**Closure needed:** define who may implement foreign traits for foreign/local types, what API stability promise an exported trait/type makes, whether adding an impl is a breaking change, and how dependency version changes trigger coherence revalidation. Build cache and package manager consume this policy; they must not invent it.

### COH-10 — Supertrait obligations must be explicit and transitive

The archive summary describes transitive supertrait requirements. It does not provide the exact closure algorithm, cycle rules, duplicate elimination or associated-type binding behavior.

**Closure needed:** define whether declaring `trait C: A + B` creates required proof obligations for every transitive supertrait; how cycles are rejected; how duplicate paths are canonicalized; and how associated type constraints are accumulated. A bound on C must expose only the capabilities the approved supertrait model grants.

### COH-11 — Supertrait composition must not silently synthesize impl declarations

The surviving summary specifically says composition does not automatically synthesize implementations for every supertrait by default. This is a useful guardrail, but the complete semantics are unavailable.

**Closure needed:** define the exact relationship between an impl of a subtrait and satisfaction of its supertrait obligations. Distinguish an obligation proven by the same impl header/bounds from generating a separate source impl. Avoid duplicate impl inventory entries or artificial coherence conflicts.

### COH-12 — Default method inheritance and conflicts need deterministic resolution

The summary mentions method/default conflicts but does not establish whether a subtrait can override, inherit, disambiguate or exclude defaults from multiple supertraits.

**Closure needed:** define method candidate collection, receiver compatibility, name collisions, explicit override syntax, qualified disambiguation, ambiguity diagnostics, and whether a default body is inherited or copied. Trait method resolution must remain distinct from inherent-method lookup and runtime dynamic dispatch.

### COH-13 — Associated item compatibility must be integrated with GAT normalization

The summary mentions associated-item compatibility. CYR-DOC-0103 proposes associated types and GAT, but those proposals remain Draft / Proposed and require a unique coherent impl before projection normalization.

**Closure needed:** define required vs default associated types/constants, inherited associated items, duplicate/conflicting declarations, equality constraints across supertraits, GAT parameter compatibility, and projection normalization after a unique impl is selected. Coherence must not itself perform arbitrary projection normalization without the type/trait solver contract.

### COH-14 — Object upcasting depends on supertrait closure and ABI, not just trait proof

Archive §20 summary mentions object upcasting. Upcasting a trait object to a supertrait object requires a runtime representation mapping, metadata/vtable compatibility and an approved object-safety model.

**Closure needed:** define which upcasts are allowed, how multiple inheritance paths are handled, whether the conversion is zero-cost or adjusts metadata, and how vtable layout/identity is represented. CYR-DOC-0080 and source ABI 0075 must own the relevant object and ABI contracts; archive summary alone cannot authorize upcasting.

### COH-15 — Solver and coherence must have separate responsibilities

Generic constraints require candidate applicability and proof. Coherence validates the implementation set. Trait selection chooses a unique applicable impl. Associated type normalization consumes the selected impl. These are related but non-identical tasks.

**Closure needed:** specify a phase/data contract separating:
1. impl declaration collection and identity;
2. impl well-formedness and bound checking;
3. global or scoped coherence validation;
4. candidate discovery;
5. candidate applicability under substituted bounds;
6. unique selection or ambiguity/error;
7. associated type projection normalization;
8. downstream semantic fact publication.

The precise interleaving is open, but no phase may silently claim another phase's proof.

### COH-16 — Error and recovery behavior must be deterministic and fail closed

Duplicate, overlapping, orphaned, cyclic, ambiguous or ill-formed impls can invalidate downstream proofs. A partially collected impl inventory must not be consumed as if complete.

**Closure needed:** define diagnostic identity, source locations, stable ordering, error recovery, invalid/unknown impl states, whether the package/module is rejected as a unit, and atomic publication of a validated coherence result. Unknown, stale or incomplete inventory must not yield a successful trait proof.

### COH-17 — Incremental invalidation must track the entire relevant impl and supertrait dependency set

Trait selection and normalized associated types depend on more than the call site's source text. A changed impl, supertrait, associated type, blanket bound, package version or trait declaration can invalidate downstream facts.

**Closure needed:** define semantic dependency fingerprints based on stable trait/impl/type identities and the complete relevant implementation-set snapshot. Keep semantic proof identity separate from target-specific codegen/cache keys. A cache hit must not bypass coherence revalidation when the impl universe changes.

### COH-18 — Current Stage 0 has no implementation inventory or trait solver

The current compiler foundation has source storage, session/invocation ownership, NameTable, diagnostics and generic AST graph storage. It does not implement typed trait declarations, impl collection, coherence, trait selection, supertrait closure, associated type normalization or trait-object upcasting.

**Disposition:** do not add placeholder CoherenceChecker, ImplRegistry, TraitSolver, SupertraitGraph or VTable APIs before source authorities and Gate A/B contracts close.

## 4. Provisional ownership boundaries

| Concern | Owner candidate | Boundary |
|---|---|---|
| Source trait/type declarations and grammar | 0002/0072 + source type authority 0025 | Syntax and type identity; no global coherence policy by implication |
| Impl identity, orphan and overlap/coherence | 0082 | Owns impl inventory validation and coherence result |
| Supertraits and inherited members | 0081 | Owns transitive obligations, composition and default conflict policy |
| Constraint solving and trait selection | 0073 | Consumes validated impl inventory; produces selection/proof |
| Associated types/GAT | 0103 proposal + source type/trait authorities | Normalizes only after unique impl selection |
| Trait objects and dynamic dispatch | 0080 | Owns object safety, representation and upcast runtime contract |
| Source layout/ABI | 0075/0076 | Owns source ABI/layout, not source coherence |
| Monomorphized instance generation | 0104 proposal | Consumes selected impl identities; does not decide coherence |
| Incremental dependency/cache | 0059 candidate + domain authorities | Tracks fingerprints; does not define trait legality |

This map is provisional and does not reassign any canonical authority.

## 5. Decision matrix requiring owner disposition

| Decision area | Surviving archive signal | Still required |
|---|---|---|
| Orphan rule | Package owns trait or target type | Exact ownership identity, fundamental types, aliases, exceptions |
| Overlap | Conservative rejection proposal | Formal overlap relation and unknown-constraint policy |
| Blanket impls | Proposed | Initial subset and restrictions |
| Impl specialization | No specialization for v1.0 proposed | Explicit acceptance/exclusion and future ordering model |
| Negative impls | Unresolved | Scope, polarity, proof and downstream guarantees |
| Auto traits | Unresolved | Structural derivation and opt-out |
| Supertraits | Transitive requirements | Cycles, obligations, inherited members and associated items |
| Default methods | Conflicts are recognized | Override/disambiguation/ambiguity rules |
| Associated items | Compatibility is recognized | Required/default/inherited/GAT equality |
| Object upcasting | Mentioned in summary | Object safety, vtable and ABI representation |

## 6. Dependency-aware closure order

1. Recover/authenticate CYR-DOC-0082 and 0081, or obtain explicit owner authorization for new versioned editions.
2. Close source package/project/module identity and source type identity; do not assume package ownership is already well-defined.
3. Define trait and impl declarations, stable TraitId/ImplId and complete inventory scope.
4. Decide orphan/locality and overlap policy, including conservative handling of unresolved constraints.
5. Decide blanket, negative, auto-trait and impl-specialization scope for the initial language subset.
6. Define supertrait closure, obligations, cycles, inherited methods and associated item rules.
7. Define the boundary with 0073 constraint solving and trait selection.
8. Define associated type/GAT normalization and object safety against the accepted coherence model.
9. Define trait-object representation/upcasting and source ABI.
10. Define semantic dependency fingerprints and incremental invalidation.
11. Amend typed frontend/IR contracts only after domain rules are approved.
12. Add positive and negative conformance fixtures after owner acceptance.

## 7. Gate implications and implementation guardrails

- AUTH-01 remains unresolved; this audit does not select Path A or Path B.
- Gate A GA-01…GA-16 remains open.
- Detailed GA-05 source Type/ABI contract remains open/blocking; ICP-1 Option A remains a narrow accepted direction, not a completed trait/type contract.
- Gate B remains open.
- CYR-DOC-0081/0082 remain Unverified; no owner decision has been made.
- No orphan, overlap, blanket, negative impl, auto trait, impl specialization, supertrait, default method or object-upcast rule is approved here.
- Do not infer Cyrastra rules from Rust, C++, Swift or another language.
- Do not implement trait coherence or resolution, and do not add speculative APIs/targets or positive source fixtures.
- Do not change `main`.

## 8. Changelog

- **2026-12-23:** Added COH-01…COH-18 based on the surviving archive summary and existing cross-specification audits. Explicitly records that full §19/§20 text was not present in the inspected repository. No production code, owner decision, source rule or gate status changed.


## Follow-up Trait Objects / Dynamic Dispatch audit — 2026-12-23

The [Trait Objects, Dynamic Dispatch, Object Safety & ABI Closure Audit](Cyrastra_TraitObjects_DynamicDispatch_ObjectSafety_ABI_Audit_2026-12-23.md) adds TO-01…TO-22. It depends on the supertrait and impl coherence contracts but does not assume the missing 0080 source. In particular, object upcasting requires both a validated supertrait path and an approved runtime metadata/ABI mapping; trait selection alone is insufficient. No source rule or owner decision changed.
