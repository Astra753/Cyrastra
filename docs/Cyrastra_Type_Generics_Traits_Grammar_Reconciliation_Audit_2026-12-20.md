# Cyrastra — Type System, Generics, Traits & Grammar Reconciliation Audit

**Date:** 2026-12-20  
**Status:** Source-grounded audit; proposed boundaries only, not normative approval.

## 1. Sources inspected and evidence limits

Inspected:
- `docs/Cyrastra_Final_Documents.md`: overview sections 3–6 and archive-derived draft sections 16, 18, 20, 22 and 24.
- Registry and Source Verification Matrix entries for 0002, 0003, 0025, 0072, 0073, 0080, 0081, 0082 and 0102–0104.
- Standalone archive-derived editions 0102, 0103 and 0104.
- Prior Language/Memory/IR Authority Reconciliation Audit.

Source status:
- 0002 Lexer & Parser, 0003 Semantic Analysis, 0025 Type Semantics, 0072 Language Grammar Completion, 0073 Type Inference & Trait Resolution, 0080 Trait Objects & Dynamic Dispatch, 0081 Trait Composition & Supertrait Semantics, and 0082 Trait Implementation & Coherence Rules are marked Unverified in the source matrix.
- 0102–0104 preserve complete available archive sections 16, 22 and 24 respectively, but their status is Partial — archive text available and Draft / Proposed. Standalone extraction does not make them accepted or prove independent original provenance.
- The master archive itself warns that its overview sections are summaries and that the later sections are proposals. This audit therefore distinguishes archive statements from normative decisions.

## 2. Existing language baseline from archive overview

The archive overview describes:
- numeric types Int8/16/32/64/128, UInt8/16/32/64/128, Float16/32/64 and aliases including Int, UInt, Float, Byte, Short and Long;
- Bool, Char, String, StringView, collection types, struct, class, data-carrying enum, Option, Result and dynamic;
- String as owning UTF-8 and StringView as a non-owning lifetime-bearing view;
- function, let, var, references, implement, public and async function forms;
- overload resolution by parameter types and count, not return type;
- unresolved grammar details including multiword tokens, trailing block expressions, for, nested generic closing tokens, await/spawn expression grammar, match patterns, break-with-value, function types/tuples, aliases and Err/Error naming;
- type-system questions including numeric overflow/conversions, dynamic, SIMD layout and some representation questions.

These are a high-level baseline only. They do not supply a complete EBNF, full typing judgments, inference algorithm or accepted language subset.

## 3. Authority and responsibility matrix

| Concern | Intended owner / source candidate | Archive-derived supporting detail | Current downstream boundary |
|---|---|---|---|
| Lexing and parsing | 0002 | Overview syntax and unresolved token/grammar items | 0072 intended grammar completion; 0084/0085 frontend representation |
| Grammar completion | 0072 | Generic syntax in §§16/18/22/24; await/spawn and pattern questions | 0084 AST; 0088 lowering must not decide syntax |
| Semantic validation | 0003 | Overview compiler pipeline and semantic checks | 0084/0085 semantic pipeline |
| Type identity and source type rules | 0025 | Overview §3; generic projection/equality detail in §22 | 0084 typed facts; 0094 IR type/layout only |
| Type inference and trait resolution | 0073 | §16.7, §22.9 and §24.4 | 0084/0085; inference results consumed downstream |
| Trait objects and dynamic dispatch | 0080 | §22.8 object-safety discussion; overview dynamic type | Runtime representation and ABI need separate contract |
| Trait composition and supertraits | 0081 | Archive §20 | Generic constraints and coherence consume resolved requirements |
| Trait implementation and coherence | 0082 | Archive §18 | Must resolve before monomorphization; not runtime dispatch |
| Generic constraints / where | 0102 archive-derived | §16 | Consumes trait/type rules; syntax must be owned by 0072 |
| Associated types / GAT | 0103 archive-derived | §22 | Projection normalization depends on 0073/0082 and 0025 |
| Generic functions / monomorphization | 0104 archive-derived | §24 | Depends on 0073, 0082, 0102/0103, ABI 0075 and build cache 0059 |
| Source layout | 0076 | Archive overview has type categories but incomplete layout | 0094 IR layout contract must consume approved source rules |

No item above is being declared accepted. “Intended owner” means responsibility suggested by document title, archive cross-references and current decomposition.

## 4. Cross-document findings

### TYPE-GEN-01 — Type identity vs. associated type equality

Archive §22 says projection equality requires proof after normalization; same names are insufficient. §16 includes type equality constraints but does not define the complete equality relation. 0025 is the intended owner of source type identity/equality, while 0073 must define how inference and projection normalization use it.

**Gap:** No single verified rule defines nominal vs structural equality, aliases, recursive types, opaque types, projection equality or canonicalization.

### TYPE-GEN-02 — Constraint solving vs. trait selection vs. coherence

§16 describes a Constraint Set, bounds composition, deterministic solving and ambiguity diagnostics. §18 says coherence is a property of the implementation set and is checked before monomorphization. §22 requires Trait Resolution before projection normalization.

**Gap:** Responsibility is not sufficiently partitioned among:
- constraint well-formedness and contradiction detection;
- candidate implementation discovery;
- applicability proof under where clauses;
- overlap/coherence checking;
- selection of a unique implementation;
- associated type projection normalization;
- inference variable solving and ambiguity reporting.

A generic constraint solver must not silently become the coherence authority, and coherence must not be conflated with runtime dynamic dispatch.

### TYPE-GEN-03 — Grammar is downstream of semantic decisions, but also constrains them

The archive explicitly says generic `implement` EBNF must be unified with Language Grammar Completion. GAT lifetime parameters remain dependent on Ownership/Lifetime. §16 proposes one where-clause position but leaves it Proposed. §22 leaves GAT grammar Open.

**Gap:** No complete grammar can be frozen until generic parameter scope, where placement, associated type bindings, qualified projections, generic impl syntax, lifetime syntax and nested generic tokenization are reconciled.

### TYPE-GEN-04 — Orphan and overlap rules remain proposals

§18 proposes an Orphan Rule based on package ownership of Trait or target type, conservative overlap rejection, and no specialization for v1.0. However TIC-001/002 and other decisions remain Open; blanket policy is Proposed; negative impl and auto-trait behavior remain unresolved.

**Gap:** The apparent v1.0 recommendation is not an accepted rule. The compiler must not implement it as normative without owner approval.

### TYPE-GEN-05 — Trait composition and supertraits

Archive §20 describes transitive supertrait requirements, method/default conflicts, associated item compatibility and object upcasting, while stating that composition does not remove orphan/overlap checking and does not automatically synthesize implementations for every supertrait by default.

**Gap:** Need reconcile §20 with §18 on inherited requirements, implementation obligations, method resolution, default conflicts, associated type conflicts and object safety. 0081 remains Unverified.

### TYPE-GEN-06 — Trait objects and GAT object safety

§22 proposes that associated types required by a Trait Object be fixed, and that Traits with GAT are non-object-safe by default unless a safe VTable representation is proven.

**Gap:** This is a proposed restriction, not a finalized object model. Must reconcile 0080, 0081, 0082, 0095 and runtime VTable representation.

### TYPE-GEN-07 — Monomorphization and implementation identity

§24 proposes compile-time monomorphization, specialization identity based on declaration, concrete arguments, normalized associated types and relevant implementation bindings, and deterministic cache invalidation. It also proposes code sharing only where type identity, ABI, diagnostics, debug information and function-address behavior remain intact.

**Gap:** GFM-005/006/007 and related ABI/build decisions remain Open or Proposed. The exact specialization identity, cross-package implementation fingerprint and generic export policy are not finalized.

### TYPE-GEN-08 — Generic body checking

§24 proposes checking a generic body once against declared constraints, so a concrete specialization cannot make an otherwise invalid generic body valid.

**Gap:** This requires a precise typing environment and solver proof model. The current archive does not fully define higher-ranked bounds, inference order, deferred constraints or error recovery.

## 5. Dependency graph

```text
Lexer / Parser (0002)
        |
Grammar + syntax ownership (0072)
        |
AST / semantic pipeline (0084 / 0085)
        |
Source Type Semantics (0025) <----> Type Inference / Trait Resolution (0073)
        |                                  |
        |                           Trait implementation / coherence (0082)
        |                                  |
        +---- Generic constraints (0102) --+
        |                                  |
        +---- Trait composition (0081) ----+
        |                                  |
        +---- Associated types / GAT (0103)
        |                                  |
        +---- Trait objects / dispatch (0080)
        |
Ownership / lifetime (0027) ---- GAT lifetime bounds / references
        |
Generic function checking and monomorphization (0104)
        |
IR types / layout (0094) -> ABI (0095) -> codegen (0096)
        |
Incremental build / specialization cache (0059)
```

This graph is a dependency model, not an assertion that all edges are already specified or implemented. In particular, type inference and coherence form a mutual interface: applicability depends on constraints, while projection normalization depends on selecting a coherent implementation. The exact staged algorithm is open.

## 6. Minimum-language implications

A first language subset should explicitly decide, rather than accidentally inherit:
1. Whether generic functions are included; if so, which subset of type parameters and inference is supported.
2. Whether generic trait implementations are included and which coherence rule is enforced.
3. Whether associated types are included; if so, whether GAT is deferred.
4. Whether trait objects/dynamic dispatch are included in the first executable.
5. Whether specialization, negative impls, const generics and auto traits are excluded from the initial subset.
6. Which where-clause placement and generic argument syntax are accepted.
7. Whether generic code is monomorphized and which recursion/resource limits apply.

A conservative candidate for discussion is: generic type/function parameters with explicit bounds, one canonical where-clause position, deterministic inference with ambiguity errors, no specialization, no negative impls, and GAT deferred. This is a **recommendation for an owner decision**, not a recovered or accepted Cyrastra design. Even this subset still depends on an approved grammar, type equality, trait resolution and coherence contract.

## 7. P0 reconciliation tasks

| ID | Priority | Task | Exit evidence |
|---|---|---|---|
| LANG-GEN-01 | P0 | Establish Type Semantics authority and type equality | Owner-reviewed 0025 contract and conformance cases |
| LANG-GEN-02 | P0 | Define solver / trait-resolution / coherence phase boundaries | Deterministic phase contract, ambiguity and overlap tests |
| LANG-GEN-03 | P0 | Reconcile generic and trait grammar | One grammar covering generic declarations, impls, bounds, projections and where clauses |
| LANG-GEN-04 | P0 | Decide first-version coherence policy | Explicit Orphan/overlap/blanket/specialization/negative-impl decisions |
| LANG-GEN-05 | P0 | Define associated type projection normalization | Equality, cycle, ambiguity, bounds and object-safety tests |
| LANG-GEN-06 | P0 | Define generic body checking and inference | Typing environment, inference sources, ambiguity and resource-limit contract |
| LANG-GEN-07 | P1 | Define monomorphization identity and cache invalidation | Stable fingerprint, implementation binding and incremental tests |
| LANG-GEN-08 | P1 | Define generic ABI/FFI export policy | Concrete ABI policy and negative export tests |
| LANG-GEN-09 | P1 | Reconcile supertraits, default methods and object upcasting | Method/associated item conflict and VTable conformance corpus |

## 8. Roadmap implications

- G0 must keep 0002/0003/0025/0072/0073/0080–0082 source verification separate from acceptance of 0102–0104 proposals.
- G1 cannot claim a stable grammar before LANG-GEN-01…06 have explicit bounded decisions.
- G3 frontend needs stable semantic facts for type identity, constraint results, selected implementations and normalized projections.
- G4 optimization/codegen must consume monomorphization and implementation fingerprints; it cannot re-resolve source semantics independently.
- G5 ABI must consume stable concrete specialization identity and approved type/layout facts.
- Build/cache work must include generic body, public bounds, associated type bindings and implementation-set changes in dependency invalidation.
- Trait Objects and full GAT should be separately gated from the smallest generic-function subset.

## 9. Explicit non-decisions

This audit does not approve:
- a complete source type equality relation;
- a final inference algorithm or solver ordering;
- final Orphan Rule details;
- blanket implementation or specialization policy;
- negative impl or auto-trait semantics;
- GAT lifetime/const support;
- trait object upcasting or complete GAT object safety;
- generic export ABI;
- final monomorphization and code-sharing strategy.

These require source verification, explicit owner decisions and conformance evidence.


## Follow-up integrated closure audit — 2026-12-23

The subsequent full-text review of archive-derived CYR-DOC-0102/0103/0104 is recorded in [Type Inference, Generics, Traits & Monomorphization Integrated Closure Audit](Cyrastra_TypeInference_Generics_Traits_Monomorphization_Integrated_Audit_2026-12-23.md). It adds TGM-01…TGM-17 and identifies a concrete where-clause placement discrepancy: 0102 recommends placement after generic/function parameters, while 0104 examples place it after the return type. This is a draft-level discrepancy, not an accepted language conflict. The follow-up also sharpens separation of trait coherence, candidate selection, projection normalization and inference, and clarifies that 0104's “specialization” for monomorphized instances must not be confused with impl specialization as a language feature. All relevant owner/source and Gate A/B statuses remain unchanged.
