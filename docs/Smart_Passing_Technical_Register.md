# Smart Passing — Consolidated Technical Register

**Date:** 2026-12-19  
**Repository source branch audited:** `develop`  
**Working branch:** `docs/smart-passing-internal-package-audit`  
**Status:** Audit register; proposed work decomposition, not a formal language or package specification.  
**Scope:** Consolidation of SP-XC-01…SP-XC-62 into a deduplicated dependency-aware work register.

## 1. Purpose and status rules

This register consolidates the task identifiers accumulated during the Smart Passing cross-layer audit. It preserves every legacy task ID while grouping overlapping work into canonical work packages.

It does not promote proposed architecture to accepted language semantics. The accepted decision remains: Smart Passing is an internal system package, separately developed and tested, shipped with the compiler, and subordinate to compiler-owned semantic validation.

Status vocabulary:

- **Documented** — supported by available archive or registry material.
- **Accepted** — explicitly approved project decision.
- **Proposed** — recommended design, not yet approved as a normative contract.
- **Open** — unresolved question or missing source evidence.
- **Implemented / Tested / Verified** — must not be assigned without repository or test evidence.

No implementation is confirmed by this register.

## 2. Source verification baseline

The following sources are relevant, but the full original documents are not available in the current repository snapshot or are marked incomplete in the Registry:

| Document | Subject | Current evidence |
|---|---|---|
| CYR-DOC-0027 | Ownership & Lifetime Semantics | Registry entry; source verification required |
| CYR-DOC-0074 | Smart Passing Formal Semantics | Original presumed lost; registry/archive summaries only |
| CYR-DOC-0075 | Calling Convention & Function ABI | Registry entry; source verification required |
| CYR-DOC-0076 | Type Layout & Data Representation | Registry entry; source verification required |
| CYR-DOC-0083 | Place Model & Borrow Checking IR Contract | Partial / Missing |
| CYR-DOC-0084 | Typed AST & Frontend IR | Partial / Missing |
| CYR-DOC-0085 | Frontend Pass Manager & Semantic Pipeline | Partial / Missing |
| CYR-DOC-0088 | Frontend–IR Boundary & Lowering Contract | Partial / Missing |
| CYR-DOC-0090 | IR Memory, Addressing & Pointer Semantics | Partial / Missing |
| CYR-DOC-0092 | IR Optimization Framework & Pass Manager | Partial / Missing |
| CYR-DOC-0093 | IR Alias Analysis & Memory Dependence | Partial / Missing |
| CYR-DOC-0094 | IR Type System & Layout Semantics | Partial / Missing |
| CYR-DOC-0095 | IR Calling Convention & Function ABI | Partial / Missing |
| CYR-DOC-0096 | IR Instruction Selection & Machine Code Generation | Partial / Missing |

Additional cross-cutting sources: CYR-DOC-0014, 0015, 0025, 0026, 0043, 0077, 0078, 0079.

The consolidated archive contains useful integration invariants, including Evaluation Order, Place Consistency, Ownership Preservation and Drop Exactly Once. These are archive-level evidence and must be reconciled against full originals before being treated as complete normative specifications.

## 3. Canonical work packages

### SP-TR-01 — Source and authority closure
**Priority:** P0  
**Legacy IDs:** SP-XC-03, SP-XC-04, SP-XC-25  
**Dependencies:** Source originals listed in Section 2.

Define the authoritative owner for each fact consumed by Smart Passing: type semantics, Place identity, ownership, borrowing, lifetime, initialization, Drop, layout, ABI, alias evidence and target capabilities.

**Definition of done:**
- Each fact has one authoritative producer.
- Consumers and permitted uses are documented.
- No component silently assumes authority owned by another component.
- Missing originals and unresolved semantics are explicitly recorded.

### SP-TR-02 — Place, projection and receiver facts
**Priority:** P0  
**Legacy IDs:** SP-XC-01, SP-XC-06  
**Dependencies:** SP-TR-01; CYR-DOC-0083, 0077, 0079.

Define Place identity, projections, receiver/object categories and the facts exposed to Smart Passing.

**Definition of done:**
- Place and Projection identity are stable across the relevant frontend boundary.
- Disjointness/overlap information is distinguished from language-level borrow permission.
- Receiver and object categories needed for passing are specified.
- Partial or unknown Place information has defined handling.

### SP-TR-03 — Initialization, partial move and Drop obligations
**Priority:** P0  
**Legacy IDs:** SP-XC-02, SP-XC-15, SP-XC-16, SP-XC-45, SP-XC-46  
**Dependencies:** SP-TR-01, SP-TR-02; CYR-DOC-0027, 0078.

Define initialization state, partial initialization, partial moves, cleanup obligations and Drop Glue interaction.

**Definition of done:**
- Initialization state is representable at the required granularity.
- A Move transfers exactly the applicable cleanup obligation.
- Partially initialized aggregates clean up only initialized components.
- User-defined Drop interaction with partial moves is unambiguous.
- Physical strategies cannot duplicate or lose Drop obligations.

### SP-TR-04 — Lifetime, reborrowing, Pin and escape facts
**Priority:** P0  
**Legacy IDs:** SP-XC-17, SP-XC-18  
**Dependencies:** SP-TR-01, SP-TR-02; CYR-DOC-0027, 0083, 0085.

Define which lifetime, reborrow, address-stability and escape facts are supplied to the package. Smart Passing must not become a second borrow checker.

**Definition of done:**
- Reborrow does not transfer ownership or extend the source lifetime.
- Pin/address-stability constraints are explicit.
- Escape information is distinguished from semantic lifetime proof.
- Unknown escape or pin facts cannot be treated as proof of safety.

### SP-TR-05 — Async state and runtime lifetime integration
**Priority:** P1  
**Legacy IDs:** SP-XC-09, SP-XC-19, SP-XC-52  
**Dependencies:** SP-TR-03, SP-TR-04; CYR-DOC-0026, 0043, 0075.

Define passing constraints for async state, suspension, cancellation, pinned storage and runtime ABI.

**Definition of done:**
- Values live across suspension have explicit storage/lifetime constraints.
- Cancellation cleanup preserves Drop obligations.
- Pinned state cannot be moved contrary to its contract.
- Runtime ABI boundaries are explicit.

### SP-TR-06 — Type layout and representation contract
**Priority:** P0  
**Legacy IDs:** SP-XC-03, SP-XC-20, SP-XC-27, SP-XC-50  
**Dependencies:** SP-TR-01; CYR-DOC-0076, 0094.

Define the layout facts Smart Passing may consume and the legality constraints derived from them.

**Definition of done:**
- Size, alignment, representation kind and target dependence are defined.
- Layout facts are versioned or otherwise tied to the relevant target/type configuration.
- Aggregate, packed, opaque and special representations have explicit treatment.
- Smart Passing cannot invent or mutate type layout.

### SP-TR-07 — ABI and FFI passing constraints
**Priority:** P0  
**Legacy IDs:** SP-XC-04, SP-XC-07, SP-XC-48, SP-XC-49  
**Dependencies:** SP-TR-06; CYR-DOC-0015, 0043, 0075, 0095.

Define the boundary between internal physical passing and externally observable ABI/FFI contracts.

**Definition of done:**
- Internal and external calling conventions are distinguished.
- Parameter and return-value classification is explicit.
- Ownership transfer, borrowed pointers, allocator compatibility and callbacks have explicit contracts.
- FFI operations cannot silently inherit internal Smart Passing assumptions.
- ABI requirements constrain strategy legality.

### SP-TR-08 — Alias, effect and memory evidence
**Priority:** P0  
**Legacy IDs:** SP-XC-05, SP-XC-13, SP-XC-21, SP-XC-22, SP-XC-34, SP-XC-55, SP-XC-56  
**Dependencies:** SP-TR-01, SP-TR-02; CYR-DOC-0090, 0093.

Define alias/effect evidence, certainty levels, memory-region relations and Memory SSA integration.

**Definition of done:**
- MustAlias, NoAlias, MayAlias and Unknown (or an equivalent formally justified model) are defined.
- Unknown is never promoted to NoAlias.
- Evidence is separated from assumptions.
- Provenance, address space and relevant memory-model constraints are represented.
- Analysis dependencies and invalidation conditions are explicit.
- Borrow checking and alias analysis remain separate authorities.

### SP-TR-09 — Semantic operation and Copy/Move preservation
**Priority:** P0  
**Legacy IDs:** SP-XC-11, SP-XC-14  
**Dependencies:** SP-TR-03, SP-TR-04.

Define how Copy, Move and Borrow semantics are represented in a passing operation and preserved by elision.

**Definition of done:**
- Copy preserves required semantic independence.
- Move transfers ownership and cleanup responsibility.
- Borrow does not transfer ownership.
- Copy/Move Elision preserves observable behavior, lifetime and Drop obligations.
- The physical representation cannot change the semantic operation.

### SP-TR-10 — Semantic Facts input contract
**Priority:** P0  
**Legacy IDs:** SP-XC-26  
**Dependencies:** SP-TR-01 through SP-TR-09.

Define the complete, typed input contract supplied by compiler-owned semantic analyses.

**Definition of done:**
- Every input field has a producer, meaning, validity scope and versioning rule.
- Required and optional facts are distinguished.
- Missing/unknown facts have explicit semantics.
- Smart Passing cannot write back or override compiler-owned semantic facts.

### SP-TR-11 — Representation, ABI and target input contract
**Priority:** P0  
**Legacy IDs:** SP-XC-27, SP-XC-35, SP-XC-40  
**Dependencies:** SP-TR-06, SP-TR-07.

Define how layout, ABI and Target Description facts reach the package.

**Definition of done:**
- Target capabilities have a single authoritative provider.
- ABI and layout facts are not duplicated inconsistently.
- Target-independent and target-dependent facts are distinguished.
- Inputs are tied to a target configuration identity.

### SP-TR-12 — Physical Passing Plan schema and validation
**Priority:** P0  
**Legacy IDs:** SP-XC-08, SP-XC-28, SP-XC-29, SP-XC-53, SP-XC-54  
**Dependencies:** SP-TR-10, SP-TR-11.

Define the plan representation, compiler validation boundary and IR handoff.

**Definition of done:**
- Plan identifies the semantic operation and selected physical strategy.
- Plan states required representation, ABI, lifetime, alias and target conditions.
- Compiler validation is authoritative.
- IR lowering consumes only validated plans.
- IR Verifier can check the properties expressible at IR level.
- IR does not depend on private package implementation structures.

### SP-TR-13 — Strategy legality, alternatives and backend legalization
**Priority:** P0  
**Legacy IDs:** SP-XC-10, SP-XC-24, SP-XC-31, SP-XC-59  
**Dependencies:** SP-TR-06, SP-TR-07, SP-TR-11, SP-TR-12.

Define legal strategies, alternative candidates and target legalization behavior.

**Definition of done:**
- Each strategy has semantic, layout, ABI and target preconditions.
- Alternatives independently satisfy the same semantic contract.
- Backend reports feasibility; it does not redefine semantics.
- Fallback cannot silently change Copy/Move/Borrow behavior.
- No legal strategy produces a structured failure.

### SP-TR-14 — Optimizer preservation and plan invalidation
**Priority:** P0  
**Legacy IDs:** SP-XC-23, SP-XC-32, SP-XC-33, SP-XC-57, SP-XC-58  
**Dependencies:** SP-TR-08, SP-TR-09, SP-TR-12.

Define how IR transformations preserve, invalidate or require recomputation of plan properties.

**Definition of done:**
- Plan dependencies are explicit.
- Transformations declare which properties they preserve or invalidate.
- Stale alias/effect/memory analyses cannot be reused.
- Invalidation triggers revalidation, replanning or a diagnostic.
- Semantics and ABI guarantees survive all legal transformations.

### SP-TR-15 — Failure, diagnostics and error interface
**Priority:** P0  
**Legacy IDs:** SP-XC-30, SP-XC-36, SP-XC-44  
**Dependencies:** SP-TR-12, SP-TR-13, SP-TR-14.

Define package errors, compiler diagnostics and recoverability.

**Definition of done:**
- Recoverable target infeasibility is distinguished from semantic rejection and internal consistency failure.
- Error codes and diagnostic ownership are defined.
- Fallback is attempted only when a valid alternative exists.
- Invalid plans cannot silently reach code generation.

### SP-TR-16 — Determinism, versioning and compatibility
**Priority:** P0  
**Legacy IDs:** SP-XC-37, SP-XC-38, SP-XC-39  
**Dependencies:** SP-TR-10 through SP-TR-15.

Define deterministic selection and compatibility between compiler, package, plan schema, IR and target configuration.

**Definition of done:**
- Equal inputs and equal versions/configuration produce equal plans.
- Version compatibility is checked explicitly.
- Selection policy changes are versioned.
- Parallel execution does not introduce nondeterministic plan selection.
- Cache keys include all relevant semantic, target and policy dependencies.

### SP-TR-17 — Conformance and test architecture
**Priority:** P1  
**Legacy IDs:** SP-XC-12, SP-XC-41, SP-XC-42  
**Dependencies:** SP-TR-03 through SP-TR-16.

Define unit, integration, semantic-equivalence, ABI and cross-target tests.

**Definition of done:**
- Tests cover Copy, Move, Borrow, lifetime, aliasing, initialization, Drop and FFI.
- Tests verify plan validation and invalidation.
- Cross-target tests cover ABI and legalization differences.
- Negative tests cover invalid plans and missing evidence.
- Tests distinguish correctness from performance heuristics.

### SP-TR-18 — Incremental build and plan cache
**Priority:** P1  
**Legacy IDs:** SP-XC-43, SP-XC-62  
**Dependencies:** SP-TR-14, SP-TR-16, SP-TR-17.

Define cache validity and incremental recomputation.

**Definition of done:**
- Cache keys include semantic facts, package/API version, target, ABI and selection policy.
- Changes to dependencies invalidate affected plans.
- Stale plans are rejected.
- Incremental and clean builds produce semantically equivalent results.

### SP-TR-19 — Package lifecycle and linkage
**Priority:** P1  
**Legacy IDs:** Existing audit SP-07; package architecture decision.

Define internal package build, linkage, distribution and lifecycle.

**Definition of done:**
- Package remains bundled with the compiler.
- End users do not manage it independently.
- Static/shared/internal-module choice is documented.
- Package tests can run independently.
- Compiler/package compatibility is enforced.

### SP-TR-20 — LLVM and backend semantic compatibility
**Priority:** P0  
**Legacy IDs:** SP-XC-60, SP-XC-61  
**Dependencies:** SP-TR-12 through SP-TR-16; CYR-DOC-0090, 0092, 0096.

Define target-independent IR guarantees and restrictions on LLVM/backend-specific optimization semantics.

**Definition of done:**
- Backend flags and intrinsics are used only when their preconditions are proven.
- Target-specific facts do not leak into target-independent IR without an explicit abstraction.
- LLVM/backend transformations preserve Cyrastra observable semantics.
- Backend-specific legalization is isolated from language-semantic authority.

## 4. Legacy task mapping

Every identifier from SP-XC-01 through SP-XC-62 is retained below. Multiple legacy tasks map to one canonical package where their scope overlaps.

| Legacy ID | Canonical package |
|---|---|
| SP-XC-01 | SP-TR-02 |
| SP-XC-02 | SP-TR-03 |
| SP-XC-03 | SP-TR-01, SP-TR-06 |
| SP-XC-04 | SP-TR-01, SP-TR-07 |
| SP-XC-05 | SP-TR-08 |
| SP-XC-06 | SP-TR-02 |
| SP-XC-07 | SP-TR-07 |
| SP-XC-08 | SP-TR-12 |
| SP-XC-09 | SP-TR-05 |
| SP-XC-10 | SP-TR-13 |
| SP-XC-11 | SP-TR-09, SP-TR-14 |
| SP-XC-12 | SP-TR-17 |
| SP-XC-13 | SP-TR-08 |
| SP-XC-14 | SP-TR-09 |
| SP-XC-15 | SP-TR-03 |
| SP-XC-16 | SP-TR-03 |
| SP-XC-17 | SP-TR-04 |
| SP-XC-18 | SP-TR-04 |
| SP-XC-19 | SP-TR-05 |
| SP-XC-20 | SP-TR-06, SP-TR-12 |
| SP-XC-21 | SP-TR-08 |
| SP-XC-22 | SP-TR-08 |
| SP-XC-23 | SP-TR-14 |
| SP-XC-24 | SP-TR-13 |
| SP-XC-25 | SP-TR-01 |
| SP-XC-26 | SP-TR-10 |
| SP-XC-27 | SP-TR-06, SP-TR-11 |
| SP-XC-28 | SP-TR-12 |
| SP-XC-29 | SP-TR-12 |
| SP-XC-30 | SP-TR-15 |
| SP-XC-31 | SP-TR-13 |
| SP-XC-32 | SP-TR-14 |
| SP-XC-33 | SP-TR-14 |
| SP-XC-34 | SP-TR-08 |
| SP-XC-35 | SP-TR-11 |
| SP-XC-36 | SP-TR-15 |
| SP-XC-37 | SP-TR-16 |
| SP-XC-38 | SP-TR-16 |
| SP-XC-39 | SP-TR-16 |
| SP-XC-40 | SP-TR-11 |
| SP-XC-41 | SP-TR-17 |
| SP-XC-42 | SP-TR-17 |
| SP-XC-43 | SP-TR-18 |
| SP-XC-44 | SP-TR-15 |
| SP-XC-45 | SP-TR-03 |
| SP-XC-46 | SP-TR-03 |
| SP-XC-47 | SP-TR-03, SP-TR-05 |
| SP-XC-48 | SP-TR-07 |
| SP-XC-49 | SP-TR-07 |
| SP-XC-50 | SP-TR-06 |
| SP-XC-51 | SP-TR-03, SP-TR-19 |
| SP-XC-52 | SP-TR-05 |
| SP-XC-53 | SP-TR-12 |
| SP-XC-54 | SP-TR-12 |
| SP-XC-55 | SP-TR-08 |
| SP-XC-56 | SP-TR-08 |
| SP-XC-57 | SP-TR-14 |
| SP-XC-58 | SP-TR-14 |
| SP-XC-59 | SP-TR-13 |
| SP-XC-60 | SP-TR-20 |
| SP-XC-61 | SP-TR-20 |
| SP-XC-62 | SP-TR-18 |

## 5. Dependency order

Recommended execution order:

1. **Source verification:** recover/verify originals and record missing sources. This is a gate, not a task that can be bypassed by writing the API.
2. **Semantic foundation:** SP-TR-01 → SP-TR-02 → SP-TR-03 → SP-TR-04.
3. **Physical constraints:** SP-TR-06 and SP-TR-07; SP-TR-08 in parallel where source evidence permits.
4. **Async extension:** SP-TR-05 after lifetime, Drop and Pin contracts are sufficiently defined.
5. **Package inputs:** SP-TR-10 and SP-TR-11.
6. **Plan contract:** SP-TR-12 → SP-TR-13 → SP-TR-15.
7. **IR/optimizer/backend:** SP-TR-14 and SP-TR-20, coordinated with SP-TR-08 and SP-TR-12.
8. **Engineering guarantees:** SP-TR-16 → SP-TR-17 → SP-TR-18.
9. **Package lifecycle:** SP-TR-19.

Some work can proceed in parallel, but no API should be frozen while its semantic inputs, ABI constraints or IR boundary remain unresolved.

## 6. P0/P1 release gates

### P0 — specification readiness
- Source evidence and missing originals are recorded.
- Authority Map is complete.
- Place, initialization, ownership, Drop and lifetime facts are defined.
- Layout and ABI constraints are defined.
- Alias evidence and memory contracts are defined.
- Semantic Facts and Representation Facts contracts are defined.
- Physical Passing Plan and compiler validation are defined.
- Strategy legality and fallback are defined.
- IR preservation/invalidation and backend compatibility are defined.
- Failure and diagnostic model is defined.
- Determinism and version compatibility are defined.

### P1 — implementation readiness
- Conformance suite and cross-target tests are specified.
- Incremental plan cache behavior is specified.
- Package lifecycle and linkage are decided.
- Independent package test/build workflow is specified.

Implementation is not authorized by completion of this register alone; it requires a separately reviewed API/specification and implementation plan.

## 7. Consolidation findings

- SP-XC-10, SP-XC-24 and SP-XC-59 describe the same backend legalization/fallback area and are consolidated under SP-TR-13.
- SP-XC-21, 22, 34, 55 and 56 overlap around memory representation, alias evidence and Memory SSA; they are consolidated under SP-TR-08, with representation-specific requirements retained in SP-TR-06.
- SP-XC-23, 32, 33, 57 and 58 overlap around plan preservation/invalidation and are consolidated under SP-TR-14.
- SP-XC-02, 15, 16, 45 and 46 overlap around initialization, partial move and Drop obligations; they are consolidated under SP-TR-03.
- SP-XC-27 and 35/40 are separated into representation facts and target-provider interface, but coordinated under SP-TR-06/SP-TR-11.
- SP-XC-12, 41 and 42 are one conformance/test architecture workstream.
- SP-XC-43 and 62 are one incremental cache validity workstream.
- SP-XC-60 and 61 are one backend semantic compatibility workstream.

No legacy identifier is deleted. Canonical IDs are organizational identifiers for the consolidated work register, not replacements for the historical SP-XC references.

## 8. Current status and next action

| Item | Status |
|---|---|
| Internal bundled package architecture | Accepted |
| Semantic/Physical Passing distinction | Documented in archive summary |
| Cross-layer audit | Partially complete; source originals missing |
| SP-XC-01…62 consolidation | Proposed in this register |
| Canonical SP-TR-01…20 work packages | Proposed |
| API v0.2 | Not drafted |
| Implementation | Not confirmed |

**Next action:** review this register, resolve any task-scope corrections, and complete source verification for the P0 dependency set. Do not treat the canonical task grouping as accepted until reviewed.
