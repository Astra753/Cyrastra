# Cyrastra Typed AST & Frontend Intermediate Representation Specification

**Canonical ID:** CYR-DOC-0084  
**Legacy ID:** 94111  
**Version:** 0.2  
**Lifecycle:** Draft / Proposed  
**Source status:** Lost — Owner Declared (v0.1); v0.2 is a new edition authored from surviving archive summaries and integration material  
**Normative status:** Proposed; no new language-semantic decision is Accepted by this document  
**Related specifications:** CYR-DOC-0002 Lexer & Parser; CYR-DOC-0003 Semantic Analysis; CYR-DOC-0025 Type Semantics; CYR-DOC-0026 Control Flow & Execution; CYR-DOC-0027 Ownership & Lifetime; CYR-DOC-0004 Cyrastra IR; CYR-DOC-0083 Place Model & Borrow Checking IR Contract v0.2; CYR-DOC-0085 Frontend Pass Manager; CYR-DOC-0087 Frontend Pipeline Conformance; CYR-DOC-0088 Frontend–IR Boundary

> This is a new edition, not a reconstruction of v0.1. The original v0.1 was declared lost by the project owner. The surviving master archive contains only a short scope summary for registry entry 84. The integration contracts below are derived from the archive's Core Semantics Integration Audit (§36), architecture audit (§38), and the registry summary. Every detail introduced here remains Draft / Proposed until reviewed and accepted.

## 1. Purpose

This specification defines the proposed data contracts for the frontend's syntax and semantic representations, collectively covering AST, Resolved AST, Typed AST, and a frontend-oriented intermediate representation (Frontend IR).

Its purpose is to make information ownership explicit between parsing, name resolution, type checking, control-flow analysis, ownership analysis, and later lowering. It does not define Cyrastra's complete grammar, type rules, ownership rules, or target ABI.

## 2. Scope and non-goals

### 2.1 In scope

- Representation stages and their authority boundaries.
- Node identity, symbol identity, type references, and source provenance.
- Typed expression and declaration metadata.
- Error and recovery representation.
- Desugaring provenance.
- Control-flow, Place, ownership, initialization, borrow, and Drop facts attached to or associated with frontend nodes.
- Frontend IR invariants and handoff requirements.

### 2.2 Explicit non-goals

This document does not:
- define the full grammar or parser recovery algorithm;
- define name lookup, overload ranking, trait coherence, type inference, or type layout semantics;
- redefine Place, Projection, move paths, borrow checking, NLL, reborrowing, or Drop obligations;
- define Cyrastra IR instructions, SSA semantics, memory model, or target lowering;
- select a concrete in-memory data structure, arena allocator, serialization format, or public compiler API;
- claim any compiler implementation exists.

## 3. Terminology

| Term | Meaning |
|---|---|
| AST | Syntax-oriented tree produced by parsing, preserving source structure rather than resolved semantic meaning. |
| Resolved AST | AST annotated with bindings from name occurrences to declarations/symbol identities, where resolution succeeded. |
| Typed AST | Resolved representation annotated with type-checking results and resolved semantic operations. |
| Frontend IR | A normalized, frontend-owned representation used to make semantic facts explicit and stable across later analyses/lowering. Its exact shape is Open. |
| Cyrastra IR | The separate backend-independent compiler IR governed by CYR-DOC-0004 and future IR specifications. |
| Node ID | Identity of one representation node within a defined compilation snapshot/arena. |
| Symbol ID | Identity of a declaration or semantic symbol within its owning module/session identity domain. |
| Type ID | Reference to a canonical or interned type entity in the active type context; canonicalization rules belong to the type-system contract. |
| Source provenance | A mapping from a generated or transformed node back to one or more original source ranges and transformation origins. |
| Semantic fact | A result owned by a semantic analysis, such as resolved binding, type, Place identity, borrow evidence, or initialization state. |

## 4. Representation pipeline and authority map

The following is a responsibility map, not a mandate that every stage be implemented as a separate tree or pass.

| Stage | Primary input | Output | Authority |
|---|---|---|---|
| Lexer | Source text | Tokens + source locations | Token boundaries and lexical diagnostics |
| Parser | Tokens | AST | Syntactic structure and parse diagnostics |
| Name / scope resolution | AST + module/scope context | Resolved AST | Binding and declaration identity |
| Type inference / checking | Resolved AST + constraints | Typed AST | Expression/declaration types and type errors |
| Trait / overload resolution | Typed constraints + implementation registry | Resolved operation/call references | Selected semantic candidates under their own rules |
| Control-flow analysis | Typed representation | CFG and flow facts | Reachability, control-flow and suspension facts |
| Ownership analysis | CFG + typed Places | Ownership-checked representation / facts | Move, borrow, initialization, lifetime and Drop facts |
| Frontend normalization | Validated semantic representation | Frontend IR | Normalized representation; must preserve upstream facts |
| Cyrastra IR lowering | Checked Frontend IR + validated lowering inputs | Cyrastra IR | Translation only; no authority to invent language semantics |

**Authority rule:** a representation may carry a fact, but carrying it does not make that representation the authority that defines the fact. The producing subsystem remains authoritative.

## 5. Node identity

### 5.1 Identity requirements

1. Every AST node that participates in diagnostics, semantic analysis, incremental invalidation, or source mapping must have a stable identity within its owning compilation snapshot.
2. Node IDs must not be interpreted as source offsets, declaration identities, or globally persistent identifiers.
3. Re-parsing or rebuilding a snapshot may produce new Node IDs unless a separate incremental identity contract explicitly guarantees reuse.
4. Transformations that create nodes must record provenance to their source node(s).
5. A node ID from one compilation session/snapshot must not be silently reused as if it belonged to another identity domain.

### 5.2 Identity across transformations

A transformation may:
- preserve the original node identity only when it preserves the same logical node under a defined identity policy;
- create a new node identity and link it to one or more origins;
- represent a many-to-one or one-to-many provenance relation.

It must not claim that a generated node is a literal source node if that would mislead diagnostics, debugging, or tooling.

The exact identity stability policy for incremental compilation is deferred to CYR-DOC-0085/0086 and the build-cache specification.

## 6. Source locations and provenance

### 6.1 Source spans

Source locations must refer to an identified source file/revision and a documented coordinate system. The precise coordinate unit (byte, Unicode scalar, UTF-16 code unit, or another representation) is Open and must be fixed by the lexer/diagnostics contract.

A source span should be represented conceptually as:
- source identity;
- start position;
- end position;
- optional origin/provenance reference.

The document does not prescribe a concrete struct layout.

### 6.2 Provenance invariants

- Parser-created nodes map to the source range that produced them.
- Resolved and typed nodes preserve the source mapping of their syntax origin.
- Desugared nodes preserve a provenance chain to the original syntax, including the transformation that introduced them.
- Synthesized nodes without a direct token range must carry an explicit synthetic-origin marker and an origin relation where available.
- Diagnostics must select a user-meaningful source location through provenance rather than reporting arbitrary generated-node coordinates.
- Lowering and monomorphization must preserve a traceable source mapping; this requirement is also recorded as an integration gap in the surviving archive.

## 7. AST contract

The AST is a syntax representation, not a semantic authority.

Proposed node categories include declarations, expressions, statements, patterns, type syntax, attributes, and module-level constructs. This list is descriptive and does not freeze the grammar.

AST invariants:
1. Syntactic parent/child structure must be unambiguous for successfully parsed constructs.
2. AST nodes preserve source provenance.
3. Parser recovery must not silently convert malformed syntax into a valid semantic construct.
4. Syntax nodes must not contain target-specific LLVM concepts.
5. The AST may retain explicit syntactic distinctions even when later semantic representations normalize them.

Exact node taxonomy and grammar remain owned by CYR-DOC-0002 and grammar decisions.

## 8. Resolved AST and symbol references

A Resolved AST associates each name occurrence with a declaration or a resolution failure.

Proposed requirements:
- Successful name resolution produces an explicit Symbol ID/reference, not a repeated textual lookup by spelling in downstream passes.
- Declaration identity is distinct from identifier spelling and source location.
- Shadowed declarations have distinct identities even if their names are equal.
- Unresolved or ambiguous references remain explicitly diagnosed; they must not be assigned a plausible but incorrect symbol.
- Cross-module references carry enough module/context identity to prevent accidental aliasing of same-named declarations.
- Visibility, import rules, namespace rules, and module identity are defined by their respective specifications, not here.

Symbol ID allocation, persistence across edits, and serialization are Open.

## 9. Typed AST contract

### 9.1 Type annotations

Before a node enters a pass that requires typed semantics, every semantically valid expression/place/call in that pass's input domain must have a resolved type reference or an explicitly represented error state.

The archive's integration invariant requires type totality before Ownership Analysis: an unresolved type error must not be disguised as an ordinary placeholder type.

A Typed AST node may carry:
- resolved Type ID/reference;
- value category or expression classification, if defined by the type/expression semantics;
- resolved callee/trait/overload candidate;
- coercion/conversion decision references;
- effect/control-flow annotations where their owning analysis defines them;
- source provenance.

This specification does not define the value-category taxonomy, coercion ranking, or canonical type identity algorithm.

### 9.2 No semantic invention

Typed AST metadata records decisions made by the type system and resolution subsystems. It must not independently reinterpret syntax or make a second, competing overload/type decision during lowering.

### 9.3 Error typing

An erroneous node must be distinguishable from a valid node of any user-visible type. An ErrorType or equivalent recovery marker is a proposed representation requirement, not a settled type-system rule. Error propagation must avoid cascades where possible without allowing invalid programs to pass semantic validation.

## 10. Place and ownership metadata

### 10.1 Single Place authority

The Place model is defined by CYR-DOC-0083. This specification does not introduce another Place/Projection representation or a second borrow checker.

Where a typed expression denotes a place, the frontend representation must carry a stable reference to the canonical Place identity (or a formally equivalent handle) produced under the Place Model contract.

A Place reference is not interchangeable with:
- an AST Node ID;
- a Symbol ID;
- a Type ID;
- a runtime address or pointer.

### 10.2 Ownership facts

Ownership analysis owns facts such as move state, initialization state, borrow validity, reborrow relations, and Drop obligations. Typed AST / Frontend IR may store references to those facts or an analysis-owned fact bundle, but must not claim to derive or redefine them.

The representation must preserve enough identity and provenance for diagnostics and for the ownership verifier to relate a fact to the source operation and canonical Place.

### 10.3 Alias and object identity

The unresolved distinctions identified by CYR-DOC-0083 remain applicable:
- a local Place containing a Class handle is distinct from the heap object Place;
- different field projections do not prove disjointness when roots may alias the same object;
- safe-reference and raw-pointer dereferences require different provenance/evidence;
- partial moves and custom Drop eligibility are governed by the Place/Drop contracts.

This document must not simplify or erase those distinctions.

## 11. Control-flow and evaluation metadata

Typed AST / Frontend IR may reference CFG blocks, edges, and control-flow facts produced by the control-flow subsystem.

Required integration invariants from the surviving archive:
- evaluation order and observable side effects are preserved;
- diverging expressions do not acquire a normal successor;
- suspension points and their live/borrow information are explicit before ownership validation of async state;
- unreachable paths remain distinguishable from ordinary fallthrough.

The exact CFG model, dominance rules, loop representation, and async state-machine lowering are owned by CYR-DOC-0026 and the relevant CFG/IR specifications.

## 12. Desugaring and normalization

Desugaring may convert surface syntax into a simpler internal form, but it must preserve:
- evaluation order;
- type and selected-operation decisions already made;
- source provenance;
- control-flow meaning;
- Place identity and ownership-relevant operations;
- initialization and Drop obligations;
- diagnostics' ability to point to meaningful source constructs.

Every transformation must declare which metadata it preserves, recomputes, or invalidates. A transformation must not silently discard a fact still required by a later pass.

The set and order of desugarings remain Open and belong to the frontend pipeline contract.

## 13. Frontend IR

Frontend IR is proposed as a normalized, frontend-owned representation that makes semantic information explicit before translation into Cyrastra IR.

It is distinct from Cyrastra IR:
- Frontend IR may retain source-oriented constructs, semantic handles, and analysis metadata useful to frontend validation.
- Cyrastra IR is the backend-independent compiler IR with its own value, instruction, memory, CFG, and verifier contracts.
- The exact boundary and lowering obligations are owned by CYR-DOC-0088 and CYR-DOC-0004 / CYR-DOC-0089 onward.
- Neither representation may embed LLVM-only semantics.

The project has not yet selected whether Frontend IR is a persistent data structure, a sequence of typed operations, a graph, or a staged view over Typed AST. This is an Open design decision.

## 14. Error and recovery nodes

Parser and semantic recovery representations must be explicit.

Proposed requirements:
1. A recovery node is marked as erroneous/recovered and cannot be mistaken for a successfully parsed construct.
2. A missing token, malformed subtree, unresolved name, and type error remain distinguishable where downstream behavior depends on the distinction.
3. Recovery nodes preserve the best available source span and diagnostic identity.
4. Later passes must either support the recovery marker explicitly or refuse to process the affected subtree; they must not assume it is valid.
5. Error recovery must not create ownership, initialization, or Drop facts that would make an invalid program appear valid.
6. Diagnostics should avoid uncontrolled cascades while preserving the primary failure.

The exact Error AST schema and parser synchronization/recovery algorithm remain Open.

## 15. Diagnostics contract

Diagnostics consume provenance and analysis-owned evidence; they do not become semantic authorities.

A diagnostic associated with a transformed node should be able to identify:
- primary user-facing source range;
- relevant secondary source ranges, if any;
- the responsible node/symbol/type/Place reference where applicable;
- the producing phase and diagnostic code;
- whether the node is synthetic or recovered.

Diagnostic code allocation, severity taxonomy, localization, and rendering are owned by CYR-DOC-0008.

## 16. Pass interaction and invalidation

Each pass that mutates or replaces representation nodes must state:
- which identities are preserved;
- which new identities are created;
- how source provenance is transferred;
- which semantic facts are preserved unchanged;
- which facts are recomputed;
- which analyses/facts are invalidated.

A consumer must not use stale semantic facts after a transformation that invalidated their dependencies. The complete dependency graph and preservation/invalidation protocol belong to CYR-DOC-0085.

Parallel and incremental pass execution are not specified here.

## 17. Conformance requirements

A future implementation must provide tests for at least:

| Test group | Required assertion |
|---|---|
| Parse → AST | Valid syntax produces structurally valid nodes; malformed syntax produces explicit recovery nodes and diagnostics. |
| AST source mapping | Every diagnostic-relevant node maps to a valid source identity and span or explicit synthetic provenance. |
| Name resolution | Every successfully resolved name points to the correct declaration identity; shadowing does not collapse symbols. |
| Typed AST totality | Every node consumed by ownership analysis has a resolved type or explicit error state. |
| Error isolation | Error/recovery nodes cannot be silently treated as valid typed expressions. |
| Desugaring provenance | Generated nodes retain a traceable origin chain. |
| Evaluation order | Normalization preserves evaluation order and observable side effects. |
| Place identity | Typed place expressions reference the canonical Place model rather than inventing independent Place identities. |
| Ownership handoff | Move/borrow/init/Drop facts remain associated with the correct Place and source operation. |
| CFG integration | Divergence, reachability, and suspension facts survive representation changes. |
| Frontend IR separation | Frontend IR and Cyrastra IR have explicit, testable boundary; no LLVM-only semantics leak upstream. |
| Invalidation | A pass that changes a fact's dependencies invalidates or recomputes the affected metadata. |

These are conformance requirements for a future implementation, not evidence that tests currently exist or pass.

## 18. Open decisions

| ID | Priority | Decision |
|---|---|---|
| TAST-001 | P0 | Define the exact AST node taxonomy and the boundary between syntax nodes and semantic nodes. |
| TAST-002 | P0 | Define source coordinate units, source-file revision identity, and span encoding. |
| TAST-003 | P0 | Define Node ID stability and allocation domains across snapshots and incremental edits. |
| TAST-004 | P0 | Define Symbol ID ownership, module qualification, and cross-session identity. |
| TAST-005 | P0 | Define canonical Type ID/interning rules with the type-system specification. |
| TAST-006 | P0 | Define value-category/expression-classification metadata and its normative owner. |
| TAST-007 | P0 | Define the concrete ErrorType/ErrorNode model and its interaction with diagnostics. |
| TAST-008 | P1 | Define parser recovery node schema and downstream pass acceptance policy. |
| TAST-009 | P1 | Define provenance representation for desugaring, macro-like expansion if any, and synthesized nodes. |
| TAST-010 | P0 | Define the Frontend IR data model and its lifecycle relative to Typed AST. |
| TAST-011 | P0 | Define the canonical Place handle carried by typed place expressions, aligned with CYR-DOC-0083. |
| TAST-012 | P0 | Define representation of ownership/init/borrow/Drop fact references without duplicating their authority. |
| TAST-013 | P0 | Define CFG block/edge references and suspension metadata in Frontend IR. |
| TAST-014 | P1 | Define transformation metadata preservation/recomputation/invalidation interface with CYR-DOC-0085. |
| TAST-015 | P1 | Define diagnostic provenance selection for generated and recovered nodes. |
| TAST-016 | P1 | Define serialization/debug snapshot format, if required by tooling or incremental compilation. |
| TAST-017 | P1 | Define whether Typed AST and Frontend IR are immutable snapshots, mutable arenas, or staged views. |
| TAST-018 | P1 | Define stable cross-reference rules among Node ID, Symbol ID, Type ID, Place ID, and CFG identity domains. |

## 19. Cross-specification review and known gaps

This edition has been checked against the surviving integration material and CYR-DOC-0083 v0.2 at the contract level.

**No direct contradiction was identified in the checked material.** This is provisional consistency, not a full compatibility proof: several dependent original documents are unavailable, and the complete frontend/IR contracts remain to be authored.

| Finding | Result |
|---|---|
| TAST-CF-01 — Frontend stage authority | Consistent with the archive's stage pipeline; exact pass scheduling remains Open. |
| TAST-CF-02 — Type totality before ownership | Consistent with the archive integration invariant; ErrorType representation remains Open. |
| TAST-CF-03 — Source provenance | Consistent with source identity invariant; coordinate system and transformed-node provenance schema remain Open. |
| TAST-CF-04 — Place authority | Consistent with CYR-DOC-0083; typed nodes must reference canonical Place identity, not define a parallel model. |
| TAST-CF-05 — Ownership/Drop facts | Consistent at authority level; exact fact handles and verifier interface remain Open. |
| TAST-CF-06 — Frontend IR vs Cyrastra IR | Consistent with backend-independent architecture; exact boundary is deferred to CYR-DOC-0088. |
| TAST-CF-07 — Error recovery | Archive identifies ErrorType/recovery-node gap; this edition records it as Open rather than claiming an existing rule. |
| TAST-CF-08 — CFG and async metadata | Consistent at integration level; exact CFG and suspension contracts remain Open. |

### Required follow-up

- CYR-DOC-0085 v0.2 now drafts pass dependencies and fact invalidation; reconcile interfaces and close FRONT decisions.
- CYR-DOC-0087 v0.2 now defines frontend conformance architecture; executable fixtures and oracle implementations remain to be built.
- CYR-DOC-0088 v0.2 now drafts the Typed AST/Frontend IR → Cyrastra IR boundary; reconcile it with the accepted semantic contracts.
- CYR-DOC-0089–0095 v0.2 drafts now cover the receiving IR value, memory, CFG, type/layout, alias, and ABI contracts; cross-document review and decision closure remain open.
- CYR-DOC-0083 must remain the single authority for Place and borrow-checking semantics.

## 20. Changelog and recovery record

### v0.2 — 2026-12-19

- Created as a new edition after the owner-declared loss of v0.1.
- Authored from the surviving master archive registry summary and integration audit material (§36 and §38).
- Defined proposed AST / Resolved AST / Typed AST / Frontend IR responsibility boundaries.
- Added node/symbol/type identity, source provenance, recovery-node, Place/ownership handoff, CFG, and invalidation requirements.
- Added TAST-001…TAST-018.
- Cross-checked at contract level with CYR-DOC-0083 v0.2; no direct contradiction identified in the available material.
- Lifecycle remains Draft / Proposed. No implementation or test completion is claimed.


## 21. Bounded P1-01 Typed AST / VLU implementation proposal — 2026-12-22

See `Cyrastra_P1_01_Frontend_to_IR_Implementation_Contract_Proposal_2026-12-22.md`. For the first bounded slice it proposes retaining Typed AST as the source-oriented semantic authority and exposing a read-only, compilation-snapshot-bound Validated Lowering Unit (VLU) view over one function and its dependencies. The VLU is a handoff contract, not necessarily a separately allocated or serialized Frontend IR. This is a conditional implementation strategy, not a resolution of TAST-010/TAST-017. A materialized Frontend IR remains available if later requirements justify it.

The VLU requires resolved declaration identities, total type results, source provenance, explicit call effects/termination, required Place/ownership facts or authoritative profile-scoped non-applicability evidence, and dependency freshness. Missing or stale facts reject lowering. No implementation or Gate A/Gate B decision is implied.


## 22. P1-01 VLU contract closure review — 2026-12-22

The [P1-01 VLU Contract Closure Review](../Cyrastra_P1_01_VLU_Contract_Closure_Review_2026-12-22.md) clarifies that a Typed AST-backed VLU is a conditional first-slice strategy, not a resolution of TAST-010/TAST-017 or a hidden materialized Frontend IR. It separates artifact identity from semantic-fact handles and the VLU acceptance verdict, and identifies the need for module-context dependencies, snapshot-bound lifetime and explicit evidence dispositions at lowering.

TAST-002/003/004/010/017/018 remain open. CYR-DOC-0084 v0.2 remains Draft / Proposed; no representation or identity API is approved.


## 23. P1-01 semantic fact producer matrix — 2026-12-22

The [Frontend Semantic Fact Producer Matrix](../Cyrastra_P1_01_Frontend_Semantic_Fact_Producer_Matrix_2026-12-22.md) separates semantic fact producers from their Typed AST/Frontend IR representation. A node annotation or handle is not proof that its underlying binding, type, Place, CFG, ownership or effect fact was correctly produced. Representation identity domains remain distinct; CYR-DOC-0084 does not become the semantic authority for those facts.

TAST-002/003/004/009/011/012/014/015/017/018 remain open. This addition does not select a Frontend IR shape, identity schema or fact handle API.
