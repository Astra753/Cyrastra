# Cyrastra Frontend–IR Boundary & Lowering Contract Specification

**Canonical ID:** CYR-DOC-0088  
**Legacy ID:** 94115  
**Version:** 0.4.0  
**Lifecycle:** Draft / Proposed  
**Source status:** Lost — Owner Declared (v0.1); v0.2 is a new edition based on surviving archive integration material  
**Normative status:** Proposed; no new language-semantic decision is Accepted by this document  
**Related specifications:** CYR-DOC-0004 Cyrastra IR; CYR-DOC-0025 Type Semantics; CYR-DOC-0026 Control Flow & Execution; CYR-DOC-0027 Ownership & Lifetime; CYR-DOC-0043 Runtime ABI; CYR-DOC-0050 Pointer Provenance / Memory Model; CYR-DOC-0074 Smart Passing; CYR-DOC-0075 Calling Convention & Function ABI; CYR-DOC-0076 Type Layout; CYR-DOC-0083 Place Model & Borrow Checking IR Contract v0.2; CYR-DOC-0084 Typed AST & Frontend IR v0.2; CYR-DOC-0089 IR Core Instruction Set & Value Model; CYR-DOC-0090 IR Memory, Addressing & Pointer Semantics; CYR-DOC-0091 IR CFG & Dominance; CYR-DOC-0094 IR Type System & Layout; CYR-DOC-0095 IR Calling Convention & Function ABI; CYR-DOC-0096 Instruction Selection & Machine Code Generation

> This is a new edition, not a reconstruction of v0.1. The original v0.1 was declared lost by the project owner. The surviving master archive contains a registry summary for entry 88 and a Core Semantics Integration Audit (§36) with stage contracts, cross-component invariants, gaps, and integration test groups. This document formalizes a proposed boundary from that evidence. It does not claim that the original wording has been recovered.

## 1. Purpose

This specification defines the contract for translating a semantically checked frontend representation into Cyrastra IR.

The boundary must preserve the language meaning established by frontend semantic analyses while producing an IR representation suitable for verification, optimization, and backend lowering.

The central rule is:

**Lowering may change representation; it must not change program semantics.**

This document defines:
- required inputs and their validity;
- semantic facts that must survive lowering;
- lowering obligations for values, types, control flow, ownership, Drop, calls, generics, traits, and async;
- source provenance and diagnostics requirements;
- verifier and conformance obligations;
- authority boundaries with the frontend, Cyrastra IR, Smart Passing, and backend.

It does not define the complete Cyrastra IR instruction set or the target ABI.

## 2. Scope and non-goals

### 2.1 In scope

- The frontend-to-IR handoff and its preconditions.
- Preservation of type, symbol, Place, ownership, initialization, borrow, Drop, CFG, and source-provenance facts.
- Lowering of expressions, statements, calls, control flow, generic/trait operations, and async-related constructs at the contract level.
- Interaction with Smart Passing and ABI lowering.
- Validation, rejection, diagnostics, and conformance requirements.

### 2.2 Explicit non-goals

This document does not:
- define concrete IR opcodes, SSA value syntax, block argument encoding, or terminator formats;
- define the complete memory model, pointer provenance model, alias analysis, or Memory SSA;
- redefine source-language type, ownership, borrowing, lifetime, or Drop semantics;
- define target-specific register allocation, instruction selection, or machine code;
- choose the exact phase in which every desugaring or monomorphization occurs;
- define a stable serialized IR format;
- claim that lowering, a verifier, or any compiler implementation currently exists.

## 3. Terminology

| Term | Meaning |
|---|---|
| Source representation | AST, Resolved AST, Typed AST, or Frontend IR as defined by CYR-DOC-0084. |
| Lowering | A semantics-preserving transformation from a higher-level representation into Cyrastra IR. |
| Lowering input | A validated source representation plus the semantic facts and configuration required for a lowering unit. |
| Lowering unit | The declared unit of translation, such as a function, initializer, module fragment, or other compilation entity. Exact granularity is Open. |
| Semantic fact | An authoritative result from type checking, control-flow analysis, ownership analysis, Place analysis, or another semantic subsystem. |
| Preservation | Carrying an equivalent fact into the target representation so that its meaning remains valid. |
| Recompute | Re-deriving a fact under the target representation using the owning analysis and valid inputs. |
| Invalidation | Explicitly marking a fact unavailable because a transformation changed one or more of its premises. |
| Source provenance | A traceable mapping from an IR operation/value/block to source syntax or a synthetic origin. |
| Ownership-checked input | A frontend representation for which required ownership, borrow, initialization, lifetime, and Drop checks have completed successfully. |
| Lowering rejection | Refusal to produce accepted IR because required preconditions or semantic guarantees are absent or inconsistent. |

## 4. Authority boundaries

Lowering is a translator, not a new semantic authority.

| Concern | Authoritative subsystem / specification | Lowering responsibility |
|---|---|---|
| Syntax and source structure | Lexer / Parser; CYR-DOC-0002 | Consume validated syntax representation and preserve provenance. |
| Name and symbol resolution | Name / Scope Resolution | Use resolved symbol references; do not perform a competing lookup. |
| Types and conversions | Type System / Type Checker | Preserve resolved types and selected conversion operations. |
| Trait and overload selection | Trait / Overload Resolution | Lower the selected operation; do not rerun selection with different rules. |
| Control flow and divergence | Control Flow Analysis; CYR-DOC-0026 | Preserve CFG meaning, evaluation order, exits, and reachability. |
| Place and projection identity | CYR-DOC-0083 | Preserve canonical Place identity or equivalent validated metadata. |
| Move, borrow, lifetime, initialization | Ownership / Borrow / Initialization Analysis; CYR-DOC-0083 | Preserve or faithfully encode the checked obligations and operation ordering. |
| Drop obligations | Ownership / Drop Analysis | Emit or preserve cleanup semantics exactly as required by the source contract. |
| Physical passing choice | Smart Passing package; CYR-DOC-0074 | Consume only validated plans; do not reinterpret semantic passing. |
| Type layout | Type Layout; CYR-DOC-0076 and CYR-DOC-0094 | Use layout only through its owning contract; do not invent layout. |
| Language ABI | CYR-DOC-0075 and runtime ABI contract | Preserve call-level ABI constraints and required metadata. |
| Cyrastra IR semantics | CYR-DOC-0004 and CYR-DOC-0089 onward | Produce IR satisfying the IR specification and verifier. |
| Target instruction legality | Backend / target description | Leave target-specific legalization to the designated backend layer. |

A consumer may validate a fact's presence and consistency. It may not silently replace the subsystem that owns the fact.

## 5. Lowering preconditions

A lowering unit is eligible for normal lowering only when all required conditions hold:

1. Parsing and recovery status is known. A malformed or recovery-only subtree is not treated as valid source.
2. Every name required by the lowering unit is resolved or explicitly represented as an error that prevents successful lowering.
3. Every expression/place/call required by the relevant semantic passes has a resolved type or an explicit error state; an unresolved type must not be hidden behind an ordinary placeholder type.
4. Required overload, trait, and conversion decisions are resolved and attached to the semantic representation.
5. Required CFG facts are available, including divergence, reachable exits, merge structure, and suspension points where applicable.
6. Ownership, borrowing, initialization, lifetime, and Drop validation has completed for the constructs whose correctness depends on those analyses.
7. Canonical Place references and required alias/provenance evidence are available where the lowering operation depends on them.
8. Any Smart Passing plan consumed by lowering has passed the compiler's semantic validation and is compatible with the current semantic facts and target/ABI configuration.
9. Source provenance is available for all user-observable operations or an explicit synthetic-origin record exists.
10. The selected Cyrastra IR version and target-independent lowering contract are known.

If a required precondition is absent, stale, or contradictory, the lowering unit must be rejected or the relevant upstream analysis must be rerun. Lowering must not guess a semantic answer.

The exact policy for partial output from a compilation containing independent errors is Open; invalid units must not be represented as successfully verified IR.

## 6. Semantic preservation invariants

### 6.1 Type preservation

- Every lowered value must have an IR type consistent with the source-level type and the applicable IR type mapping.
- Selected coercions and conversions must be represented explicitly or by an IR operation whose semantics are defined to include them.
- Lowering must not silently change signedness, numeric width, overflow behavior, nullability, aggregate meaning, or type identity.
- Layout-dependent representation decisions must be owned by the type-layout/ABI contracts.
- Error types and recovery markers must not be converted into ordinary valid runtime values.

The source-to-logical-IR mapping relation, rule identity/version, applicability, rejection behavior and per-fact preservation obligations belong to CYR-DOC-0088. CYR-DOC-0094 owns logical IR type entities, their references, well-formedness and IR type semantics. CYR-DEC-TYPE-MAP-001 fixes this authority split; CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 supplies the bounded ICP-1 identity tuples and Int64 mapping entry.

### 6.2 Symbol and binding preservation

- A resolved reference must continue to refer to the declaration selected by name resolution.
- Shadowed declarations must remain distinct.
- Generic substitutions and trait/associated-type resolutions must use the already selected semantic identities.
- Linkage names and ABI symbol naming are governed by the relevant ABI and linker contracts, not by arbitrary lowering choices.

### 6.3 Evaluation order and effects

Lowering must preserve the source-defined order of evaluation and all observable side effects.

It must not:
- reorder effectful operations without a proof that the reordering is semantically valid;
- duplicate an operation whose evaluation is observable;
- omit an operation whose effect is required;
- speculate a potentially observable operation onto a path where the source program would not execute it;
- turn a diverging operation into a normal-returning operation.

The exact effect model and memory ordering rules are owned by the language effect and IR memory contracts.

### 6.4 Control-flow preservation

- Every source control-flow path must have an equivalent target path or a documented semantics-preserving representation.
- Branch conditions, loop exits, break/continue destinations, returns, and exceptional/diverging exits must retain their meaning.
- A diverging expression must not gain a reachable normal successor.
- Unreachable paths must not be mistaken for ordinary fallthrough.
- Merge points must preserve the values and facts associated with their incoming paths.
- Suspension points must remain explicit enough for later async/state-machine processing and ownership validation.

Exact block, edge, dominance, and terminator rules belong to CYR-DOC-0091 and the core IR specification.

### 6.5 Place and memory identity preservation

- Lowering must not invent a competing Place model.
- Place-to-address or Place-to-IR-memory mapping must preserve the identity and projection distinctions required by CYR-DOC-0083.
- A source Place is not automatically equivalent to a raw pointer or an IR address.
- Class-handle identity, object identity, field projections, aliasing, and interior mutability must not be collapsed in ways that invalidate ownership or alias facts.
- Safe-reference and raw-pointer operations must retain their distinct provenance/evidence requirements.
- Memory operations must obey the memory and pointer semantics defined by CYR-DOC-0090.

### 6.6 Ownership and borrow preservation

Lowering must preserve the accepted source-level behavior of:
- Copy and Move;
- shared and mutable borrowing;
- reborrowing and borrow invalidation;
- initialization and partial initialization;
- lifetime constraints;
- exclusive mutable access;
- ownership transfer across calls and returns.

A physical representation change does not authorize a semantic change. In particular, lowering may not silently convert Borrow to Copy, Move to Borrow, or an exclusive reference into shared aliasing.

Where the IR no longer represents a source-level fact directly, the lowering contract must identify the equivalent representation or verifier evidence.

### 6.7 Drop and cleanup preservation

The archive records the invariant **Drop Exactly Once**: every successfully initialized owned value must have exactly one active cleanup obligation, transferred or discharged according to the source semantics.

Therefore:
- a Move transfers the relevant cleanup obligation and must not leave the moved-from Place with an active destruction of the moved value;
- a value that remains owned must not lose its required cleanup;
- conditional initialization and partial moves must preserve field-level cleanup state;
- normal exits, early returns, loop exits, and supported exceptional exits must preserve required cleanup behavior;
- panic and cancellation cleanup must follow their owning runtime/async contracts;
- lowering must not duplicate or omit observable Drop behavior.

The exact Drop glue representation and cleanup CFG form belong to the Drop, Runtime ABI, and IR contracts.

## 7. Lowering obligations by semantic construct

### 7.1 Expressions and statements

Each source expression must lower to a representation that preserves its value/result behavior, evaluation order, side effects, divergence, and source provenance.

Statement sequencing and block tail-expression behavior must follow the resolved grammar and control-flow contract. Open grammar decisions must not be settled implicitly by lowering.

### 7.2 Calls and returns

Call lowering must preserve:
- the selected callee and generic substitutions;
- argument evaluation order;
- receiver semantics;
- argument and return types;
- ownership/borrow transfer rules;
- required cleanup around the call;
- calling convention and ABI constraints;
- unwind/panic behavior where specified.

The physical arrangement of arguments and return values is governed by ABI and Smart Passing contracts, not by ad hoc frontend lowering.

### 7.3 Generics and monomorphization

Lowering must preserve the selected generic substitutions and associated-type resolutions.

If monomorphization occurs before or during lowering:
- each generated instance must retain a traceable relation to its generic source definition and substitution set;
- generated symbols must have deterministic identity under the applicable build contract;
- type, ownership, and source provenance facts must be specialized consistently;
- the phase boundary and cache identity must be defined by the generics and compilation-session specifications.

The exact monomorphization stage is Open unless fixed by the generic implementation contract.

### 7.4 Traits and dynamic dispatch

- Static trait/overload resolution must lower the already selected implementation.
- Dynamic dispatch must preserve the selected trait-object/vtable contract and object identity.
- Associated types and method receiver semantics must be consistent with type/trait resolution.
- Lowering must not turn a statically resolved call into dynamic dispatch or vice versa unless the language and ABI contracts explicitly permit an equivalent transformation.

### 7.5 Async and suspension

Lowering of async constructs must preserve:
- suspension and resumption behavior;
- the set of values live across each suspension point;
- borrow/lifetime constraints across suspension;
- pinning requirements where defined;
- Drop and cancellation cleanup obligations;
- task/result/error propagation semantics.

The archive explicitly identifies async state-machine lowering as a cross-component gap involving Pin, lifetime, Drop, and Runtime ABI. This document therefore requires preservation but does not invent the missing state-machine or cancellation rules.

### 7.6 Unsafe, pointers, and FFI

Unsafe and FFI lowering must retain the boundary between safe references and raw pointers, including provenance and required validation evidence.

ABI representation, external symbol rules, pointer address spaces, volatility, atomics, and foreign ownership are defined by their respective memory/ABI/FFI specifications. Lowering must not erase the boundary merely because two values share a physical representation.

## 8. Smart Passing integration

Smart Passing is an internal system package architecturally separate from the main compiler and shipped with it, as accepted by the project owner.

Its responsibility is physical strategy selection within the semantic constraints established by the compiler. The compiler remains authoritative for language semantics and validates the resulting Physical Passing Plan.

Lowering requirements:
1. Consume only a plan validated against the current semantic facts and configuration.
2. Preserve the distinction between Semantic Passing and Physical Passing.
3. Reject stale or incompatible plans; do not silently reuse a plan after relevant inputs change.
4. Apply only strategies legal under the selected IR, layout, ABI, and target constraints.
5. Preserve source ownership, aliasing, lifetime, and observable Drop behavior.
6. Leave target-specific instruction legalization to the backend stage where required.

This specification does not define the Smart Passing API, plan schema, package linkage model, or exact pipeline placement. Those remain governed by CYR-DOC-0074 and its open decisions.

## 9. Source provenance and diagnostics

The archive's CSI-INV-001 requires each AST/IR node participating in diagnostics to retain a SourceSpan or a valid provenance relation to its source node.

Lowering must preserve this requirement:
- generated IR operations map to one or more source origins;
- synthesized operations carry explicit synthetic provenance;
- multiple IR operations may map to one source construct;
- one IR operation may represent multiple source constructs where the transformation is semantics-preserving and provenance records all relevant origins;
- diagnostics must not report arbitrary generated locations when a meaningful source origin exists.

Source coordinate units and provenance encoding are owned by lexer/frontend contracts. Debug information encoding is owned by debug-info and backend specifications.

## 10. Fact preservation, recomputation, and invalidation

For every semantic fact consumed by lowering, the lowering implementation must identify one of three dispositions:

| Disposition | Meaning | Required condition |
|---|---|---|
| Preserve | Carry an equivalent fact into the target representation. | Its meaning and premises remain valid. |
| Recompute | Re-derive it using the subsystem that owns the fact. | Required inputs are available and the owning analysis runs under its defined contract. |
| Invalidate | Mark it unavailable and prevent consumers from using it. | A transformation changed or removed one or more premises. |

No fact may be silently dropped while a downstream consumer still relies on it.

This rule applies at minimum to:
- source provenance;
- resolved symbol and type references;
- CFG reachability and divergence;
- Place and alias evidence;
- ownership, borrow, and initialization facts;
- Drop obligations;
- Smart Passing plan validity;
- layout and ABI-dependent decisions.

The complete dependency graph and pass scheduling/preservation protocol belong to CYR-DOC-0085 and CYR-DOC-0092.

## 11. Lowering validation and rejection

A future lowering verifier must check at least:
1. Input representation is from a compatible frontend contract/version.
2. Required semantic facts are present and belong to the current compilation identity domain.
3. No required fact is marked invalidated or stale.
4. Every output value and operation satisfies the selected Cyrastra IR version.
5. CFG structure preserves source control-flow obligations.
6. Place/memory operations retain required identity and provenance evidence.
7. Ownership and Drop obligations are neither lost nor duplicated.
8. Calls satisfy selected callee, type, passing, and ABI constraints.
9. Async suspension metadata is complete for the supported lowering stage.
10. Source provenance is valid for diagnostic-relevant IR entities.
11. No LLVM-only or other backend-specific semantic assumption leaks into backend-independent Cyrastra IR.

On failure, the compiler must reject the affected lowering unit with an internal diagnostic or rerun an explicitly invalidated upstream analysis. It must not emit IR marked as successfully verified.

The diagnostic code namespace and user-facing diagnostic policy belong to CYR-DOC-0008.

## 12. Conformance requirements

A future implementation must provide at least the following tests:

| Test group | Required assertion |
|---|---|
| Typed AST → IR | Every valid typed source construct lowers to structurally valid IR with equivalent type meaning. |
| Source provenance | Every diagnostic-relevant IR entity has source or explicit synthetic provenance. |
| Evaluation order | Side-effecting expressions execute in the source-defined order and exactly as often as required. |
| Divergence | A diverging expression has no reachable normal successor. |
| CFG equivalence | Branches, loops, exits, and merge behavior preserve source control flow. |
| Place consistency | Lowered memory operations preserve canonical Place/projection and alias distinctions. |
| Move/Copy/Borrow | Lowering does not change semantic passing mode or ownership behavior. |
| Drop exactly once | Cleanup obligations are transferred, emitted, and discharged exactly according to ownership state. |
| Partial initialization | Field-level initialization and cleanup state survive lowering. |
| Calls and ABI | Selected callee, argument/return semantics, and ABI constraints are preserved. |
| Generics | Monomorphized instances retain correct substitutions, identity, and source provenance. |
| Traits | Static and dynamic dispatch preserve the selected semantic operation. |
| Async | Suspension, live values, borrows, pin requirements, and cancellation cleanup metadata are preserved for supported cases. |
| Smart Passing | A physical plan cannot change ownership, aliasing, lifetime, or observable Drop behavior. |
| Invalidation | Stale facts and plans are rejected or recomputed before use. |
| Backend independence | Target-specific or LLVM-only semantics do not leak into Cyrastra IR. |
| Differential semantics | Executing source-level reference semantics and lowered IR yields equivalent observable behavior for the supported test domain. |

These are requirements for a future conformance suite, not evidence that an implementation or tests currently exist.

## 13. Cross-specification review

### 13.1 Evidence reviewed

- Master archive §36: Core Semantics Integration Audit Phase 1, including frontend stage contract, CSI-INV-001…010, CSI-GAP-001…014, and integration test matrix.
- Master archive §38: project-wide audit notes identifying the need for a cross-stage proof between Typed AST, ownership IR, Cyrastra IR, and backend.
- CYR-DOC-0083 v0.2: Place, projection, ownership facts, NLL, Drop obligations, verifier, and provisional cross-spec review.
- CYR-DOC-0084 v0.2: Typed AST/Frontend IR authority, identity, provenance, error nodes, and semantic-fact handoff.
- Registry summaries for CYR-DOC-0004 and CYR-DOC-0089…0096.

### 13.2 Findings

| ID | Finding | Disposition |
|---|---|---|
| LOWER-CF-01 | Source identity and provenance | Consistent with CSI-INV-001 and CYR-DOC-0084; exact IR metadata schema Open. |
| LOWER-CF-02 | Type totality before ownership | Consistent with CSI-INV-002; concrete mapping relation owned by CYR-DOC-0088; logical IR type entity and well-formedness owned by CYR-DOC-0094. |
| LOWER-CF-03 | Evaluation order and side effects | Consistent with CSI-INV-003; effect and memory-order contracts remain to be formalized. |
| LOWER-CF-04 | Place consistency | Consistent with CSI-INV-004 and CYR-DOC-0083; exact address/provenance representation deferred to CYR-DOC-0090. |
| LOWER-CF-05 | Ownership preservation | Consistent with CSI-INV-005 and CYR-DOC-0083; IR verifier rules remain Open. |
| LOWER-CF-06 | Drop exactly once | Consistent with CSI-INV-006; cleanup CFG and Drop glue representation remain Open. |
| LOWER-CF-07 | Divergence and CFG | Consistent with CSI-INV-007; exact CFG/terminator model deferred to CYR-DOC-0091 and CYR-DOC-0089. |
| LOWER-CF-08 | Async suspension | Consistent with CSI-INV-008; Pin, cancellation, and runtime state-machine details remain unresolved. |
| LOWER-CF-09 | Trait/overload determinism | Consistent with CSI-INV-009; exact generic/trait lowering phase remains Open. |
| LOWER-CF-10 | Backend independence | Consistent with CSI-INV-010 and the backend-independent IR architecture. |

**Review result:** no direct contradiction was identified in the available material. This is provisional consistency, not a complete compatibility proof. The full originals of several dependent specifications are unavailable, and the receiving IR contracts are still being recovered.

### 13.3 Unresolved integration gaps

- Exact mapping of source values, Places, addresses, and IR values.
- Formal IR instruction and terminator semantics.
- Memory and pointer provenance representation.
- CFG and dominance invariants.
- Type/layout conversion and aggregate ABI rules.
- Drop glue, partial initialization, panic, and cancellation cleanup representation.
- Async state-machine and pinning contract.
- Smart Passing plan schema, validation interface, and invalidation rules.
- Generic monomorphization phase and incremental identity/cache rules.
- Formal proof or differential test methodology for semantics preservation.

## 14. Open decisions

| ID | Priority | Decision |
|---|---|---|
| LOWER-001 | P0 | Define the exact lowering input unit and whether lowering is function-, module-, or region-oriented. |
| LOWER-002 | P0 | Define the canonical source-to-IR type mapping and ErrorType rejection behavior. |
| LOWER-003 | P0 | Define how Place IDs and projections map to IR memory entities without conflating Places and addresses. |
| LOWER-004 | P0 | Define the IR representation of Move, Copy, Borrow, Reborrow, and ownership transfer. |
| LOWER-005 | P0 | Define the representation and verifier model for Drop obligations and cleanup paths. |
| LOWER-006 | P0 | Define CFG mapping for divergence, loop exits, merge values, and unreachable blocks. |
| LOWER-007 | P0 | Define the IR effect model needed to validate evaluation order and legal reordering. |
| LOWER-008 | P0 | Define the Smart Passing plan handoff, version compatibility, and stale-plan rejection contract. |
| LOWER-009 | P0 | Define ABI-sensitive call/return lowering and the boundary with CYR-DOC-0095. |
| LOWER-010 | P0 | Define async suspension metadata, state-machine lowering stage, pinning, and cancellation cleanup. |
| LOWER-011 | P1 | Define generic monomorphization placement and source-to-instance provenance. |
| LOWER-012 | P1 | Define static/dynamic trait dispatch lowering and associated-type substitution representation. |
| LOWER-013 | P1 | Define unsafe/raw-pointer/FFI provenance handoff to IR memory semantics. |
| LOWER-014 | P1 | Define the preservation/recompute/invalidation schema and dependency ownership across lowering passes. |
| LOWER-015 | P1 | Define diagnostic provenance for synthesized and combined IR operations. |
| LOWER-016 | P1 | Define the formal or differential conformance strategy for semantics-preserving lowering. |
| LOWER-017 | P1 | Define compatibility/versioning rules between Frontend IR, Cyrastra IR, and lowering implementation. |
| LOWER-018 | P2 | Define serialization and debug-dump requirements for lowering inputs, outputs, and provenance. |

## 15. Required follow-up

1. **CYR-DOC-0089 v0.2** now drafts the receiving IR value, instruction, block, terminator, and verifier contracts; reconcile operation/effect inventories and close shared decisions.
2. **CYR-DOC-0090 v0.2** now drafts memory, address, pointer-provenance, and alias-relevant semantics; reconcile it with the language memory/provenance sources.
3. **CYR-DOC-0091 v0.2** now drafts CFG, dominance, reachability, and control-flow invariants; reconcile exceptional, cleanup, and suspension edges.
4. **CYR-DOC-0094 v0.2** now drafts IR types and layout semantics; reconcile target-independent layout with source-level type/layout authorities.
5. **CYR-DOC-0095 v0.2** now drafts the IR-level calling convention and ABI boundary; define and validate a concrete target ABI profile.
6. **CYR-DOC-0096 v0.2** now drafts instruction selection and machine-code lowering constraints; complete target description, MIR, and executable backend tests.
7. **CYR-DOC-0085 v0.2** now drafts frontend pass dependencies; reconcile preservation/invalidation with CYR-DOC-0092.
8. **CYR-DOC-0087 v0.2** now drafts the conformance strategy; executable fixtures and independent oracles remain outstanding.
9. **CYR-DOC-0074 v0.2** now drafts Smart Passing semantics and validation obligations; the concrete plan schema and validator interface remain Open.

No downstream implementation should treat unresolved Open decisions as settled by this draft.

## 16. Changelog and recovery record

### v0.2 — 2026-12-19

- Created as a new edition after the owner-declared loss of v0.1.
- Authored from the surviving registry summary and master archive §§36 and 38.
- Formalized lowering preconditions, authority boundaries, semantic preservation invariants, construct-level obligations, Smart Passing integration, provenance, and fact invalidation.
- Recorded the archive's CSI-INV-001…010 and related integration gaps as explicit contract requirements or Open decisions.
- Added LOWER-001…LOWER-018.
- Cross-checked against CYR-DOC-0083 v0.2 and CYR-DOC-0084 v0.2; no direct contradiction identified in the available evidence.
- Lifecycle remains Draft / Proposed. No implementation or test completion is claimed.


## 17. Bounded P1-01 lowering-unit implementation proposal — 2026-12-22

See `Cyrastra_P1_01_Frontend_to_IR_Implementation_Contract_Proposal_2026-12-22.md`. It proposes a function-scoped, read-only Validated Lowering Unit view over Typed AST and authoritative analysis results, followed by a bounded logical IR adapter. It narrows LOWER-001 for owner review without selecting a serialized Frontend IR or concrete API.

The proposal separates frontend validation, VLU freshness/evidence checks, logical IR production, structural/type/semantic verification and target/ABI verification. It requires an approved source-Type-to-logical-IR-Type mapping and explicit call effect/termination facts. A normal-return terminator may be emitted only after the admitted source/call profile proves it correct. No concrete source syntax, Type mapping, effect lattice, opcode schema, or implementation is approved.


## 18. P1-01 VLU contract closure review — 2026-12-22

The [P1-01 VLU Contract Closure Review](../Cyrastra_P1_01_VLU_Contract_Closure_Review_2026-12-22.md) reconciles the Typed AST-backed VLU proposal with this specification and CYR-DOC-0084/0085/0086/0092. It distinguishes frontend artifacts, authoritative semantic facts, the VLU acceptance verdict and the read-only VLU capability. It identifies open decisions for lowering-unit granularity, module context, snapshot identity, dependency closure, lifetime, atomic acceptance, target independence and evidence-to-IR preservation.

This review is not an owner decision and does not close LOWER-001/002/014/015/016/017. CYR-DOC-0088 v0.2 remains Draft / Proposed; no VLU API or implementation is approved.


## 19. P1-01 semantic fact producer matrix — 2026-12-22

The [Frontend Semantic Fact Producer Matrix](../Cyrastra_P1_01_Frontend_Semantic_Fact_Producer_Matrix_2026-12-22.md) enumerates the upstream facts required by lowering and distinguishes their producer authority from the lowering consumer. Lowering may validate presence, scope, snapshot and compatibility, but must not resolve a name again, select an overload, infer a type or Place, grant a borrow, invent a Drop obligation, or treat Unknown as proof.

LOWER-001/002/003/004/005/006/007/014/017 remain open. The matrix does not define a concrete VLU schema or producer API and does not authorize implementation.


## 20. P1-01 frontend fact dependency and barrier proposal — 2026-12-22

The [Frontend Fact Dependency Graph and Stage Barriers Proposal](../Cyrastra_P1_01_Frontend_Fact_Dependency_Graph_and_Stage_Barriers_Proposal_2026-12-22.md) identifies the proposed B0–B7 prerequisite chain for VLU acceptance and lowering. It requires module-wide call context, typed facts, CFG/effects, Place/ownership facts or approved typed non-applicability proof, source-to-IR mapping, provenance and complete dependency freshness before lowering.

These barriers are proposed and do not close LOWER-001…018 or authorize a VLU API/implementation.


## 24. ICP-1 D09 proof handoff reconciliation — 2026-12-25

For the bounded ICP-1/P1-01 source profile, the D09 proof authority and applicability boundary are now accepted by CYR-DEC-GATEB-PLACE-NA-001, CYR-DEC-GATEB-CLEANUP-NA-001 and CYR-DEC-P1-01-D09-PROOF-SCOPE-001:

- PlaceNonApplicability is produced solely by Frontend Profile Conformance Analysis.
- OwnershipCleanupNonApplicability is independently produced solely by Source Ownership/Drop Cleanup Analysis.
- Both proofs are required as separate evidence families where the P1-01 lowering gate requires them. Neither substitutes for the other.
- The accepted D09 subject is the complete typed source unit. A narrower function lowering unit must retain its parent SourceUnitId/module-validation context and be shown to be covered by the unit-level proof; it cannot narrow or reissue the proof by inference.
- Cleanup proof depends on the exact Int64 no-Drop type property and complete D06–D08 value/transfer/call/exit inventory; GA-13 normal-return evidence remains a separate required dependency for call-returning functions.

CYR-P1-01-D09-EVIDENCE-SCHEMA v0.1.2 is a non-normative proposal for the evidence envelope, role coverage, explicit producer outcomes, independent proof-family validator verdicts, external freshness, dependency closure and VLU consumption. It is not a closed LOWER-001/014 or VLU contract. CYR-DOC-0085/0086/0088 must still reconcile producer lifecycle, canonical identities/dependencies, atomic VLU acceptance, handle lifetime and preservation records.

The D09 results are source-semantic facts and are target-independent. LLVM carriers, ABI classes, register/stack locations and machine temporaries cannot establish or recreate them. VLU must reject missing, stale, partial, mixed-snapshot or unvalidated evidence. No proof issuance, VLU implementation or lowering implementation is claimed; Gate A/B remain Open.


## 25. Accepted function-VLU and module-context reconciliation — 2026-12-25

The binding owner addendum CYR-DEC-0088-VLU-001 v0.2.0 has accepted VLU-OD-01 and VLU-OD-08: one read-only Typed-AST-backed VLU per source function, dependent on a separately validated immutable module-validation context. The context carries its own subject, canonical snapshot binding, complete dependency closure and verdict; it covers all module-scoped premises required by the admitted profile. Invalidation of that context invalidates dependent function VLU capabilities.

For ICP-1, D09 Place and Cleanup proofs remain complete typed source-unit scoped. Each function VLU validates that its exact function and consumed operations are covered by those unit-level proofs and separately consumes the Accepted module context. The proofs do not become function-local proofs and do not replace module context.

CYR-DOC-0086 owns canonical snapshot and compilation-unit identity. Until SESSION-001 resolves the unit identity mapping, consumers must use an opaque reference resolved by 0086; neither VLU nor D09 may mint a competing SourceUnitId. The D09 schema proposal v0.1.4 records this boundary.

This section reconciles already accepted VLU architecture; it does not close LOWER-001/014, SESSION-001, FRONT-001…025, D09 proof issuance or implementation.


## 26. D09 canonical unit identity reference — 2026-12-25

The historical D09 proposal v0.1.5 uses an opaque unit-identity reference. Current identity status is reconciled in §28: the conceptual CompilationUnitId is Accepted under SESSION-002, while concrete representation/allocation remain Open. Function VLU continues to use the accepted VLU-OD-01/08 architecture and the complete unit-level D09 proof coverage.


## 27. D09 snapshot/result/publication references — 2026-12-25

D09 v0.1.5 carries opaque references to canonical snapshot identity (0086), producer-result identity (0085) and immutable publication generation (0085/0086 context). These remain distinct from source revision and unit identity. The D09 schema does not establish CompilationSnapshotId or EvidenceId fields; SESSION-001 and FRONT-005/018 remain Open. VLU-OD-04/05/06/07/08 continue to govern canonical snapshot binding, complete closure, retained lifetime, atomic acceptance and module context.


## 22. D11 type identity and mapping authority reconciliation — 2026-12-25

The accepted CYR-DEC-TYPE-MAP-001 and CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 establish the following authority split:

- Source semantic authority defines SourceTypeId and source-visible meaning.
- CYR-DOC-0088 owns the explicit, versioned SourceTypeId → LogicalIRTypeId mapping relation, applicability, rejection behavior, snapshot/dependency binding and semantic-preservation obligations.
- CYR-DOC-0094 owns logical IR type entities, their IR references, well-formedness, equality/canonicalization and type semantics.
- CYR-DOC-0095 consumes verified logical IR types for target ABI classification.
- LLVM type identity remains a backend representation identity.

The LogicalIRTypeId accepted by D11 is a stable semantic/catalog identity, not an automatic definition of CYR-DOC-0094's context-scoped IR Type ID handle or its storage/table schema. The exact relation between a logical identity and a concrete IR type entity/reference remains part of TYPE-001/002 and the CYR-DOC-0089/0094 integration. Consumers must not substitute one for the other until that contract is approved.

For ICP-1, the D11 tuple and Int64 mapping entry are accepted; the complete IR Type entity schema, handle scope, type table ownership, serialized representation and implementation remain Open.

- **0.3 — 2026-12-25:** Reconciles the mapping-owner statements with CYR-DEC-TYPE-MAP-001 and D11; separates stable LogicalIRTypeId from the still-open context-scoped IR Type ID/entity-reference schema. No Gate B closure or implementation authorization.


## 28. Current D09 logical evidence schema and VLU integration — 2026-12-25

The current D09 authorities are:
- CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0: accepted complete typed source-unit proof subjects, Place role applicability and independent cleanup value/transfer/single-normal-exit coverage.
- CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001: accepted separate sole producers for PlaceNonApplicability and OwnershipCleanupNonApplicability.
- CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001 and CYR-P1-01-D09-EVIDENCE-SCHEMA v0.3.0: accepted normative logical evidence envelope, proof-family payloads, result/validator state model, dependency/freshness/invalidation rules, VLU consumption and lowering-preservation obligations.

The VLU owner decisions remain:
- one function VLU per source function;
- a separately validated immutable module-validation context;
- complete transitive dependency closure, pinned snapshot and retained immutable lifetime;
- atomic acceptance with no partially published capability;
- explicit Preserve/Recompute/Invalidate disposition for every consumed semantic fact;
- target-independent semantic payload and mapping.

D09 proofs remain complete source-unit scoped. A function VLU validates exact function/operation membership in both accepted proof coverages and consumes the separate module context. It cannot narrow, clone, repair, combine or reissue a proof. Place and cleanup results remain independent and non-substitutable. GA-13 normal-return evidence remains a separate required dependency for call-returning functions.

The D09 schema's current compilation_unit_identity_ref resolves to the accepted conceptual CompilationUnitId domain under SESSION-002. Concrete representation, allocation, serialization and persistence remain Open. SnapshotId, SourceSnapshotId, SourceRevision, TargetContextId, producer-result identity and publication generation remain distinct owner-controlled identity domains.

**Still Open:** concrete CYR-DOC-0085 FRONT-002/003/005/008/009 pass/fact/producer/dependency interfaces; CYR-DOC-0086 SESSION-001/006/007/009 identity/dependency/compatibility encodings; CYR-DOC-0088 VLU capability and handle representation, atomic dependency pinning/publication algorithm, handle lifetime/reclamation and lowering-preservation record encoding; independent validator algorithms, proof issuance, executable conformance and implementation.

The accepted logical D09 schema does not close LOWER-001/014 or authorize a VLU, frontend, lowering, PPP or backend implementation. Gate A and Gate B remain Open; compiler implementation progress remains 1/10 (10%).

- **0.4.0 — 2026-12-25:** Reconciles the lowering contract with accepted D09 proof scope, producer authorities, logical evidence schema and current CompilationUnitId/VLU decisions. Concrete 0085/0086/0088 hosting interfaces, algorithms, proof issuance and implementation remain Open.
