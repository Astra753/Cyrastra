# Smart Passing — Consolidated Technical Register

**Date:** 2026-12-23  
**Repository source branch audited:** `develop`  
**Working branch:** `develop`  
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

The current repository contains new v0.2 editions for several Smart Passing dependencies. Their presence must be distinguished from historical source recovery and normative approval.

| Document | Subject | Current evidence / authority status |
|---|---|---|
| CYR-DOC-0027 v0.1 | Source Ownership & Lifetime Semantics | Unverified; source authority still blocking |
| CYR-DOC-0074 v0.1 | Smart Passing Formal Semantics | Lost — Owner Declared |
| CYR-DOC-0074 v0.2 | New Smart Passing formal edition | Draft / Proposed; conceptual PPP and validation boundary, not a recovered original or approved API |
| CYR-DOC-0075 v0.1 | Source Calling Convention & Function ABI | Unverified |
| CYR-DOC-0076 v0.1 | Source Type Layout & Data Representation | Unverified |
| CYR-DOC-0083–0096 v0.1 | Historical Place/frontend/IR contract editions | Lost — Owner Declared |
| CYR-DOC-0083/0084/0085/0088/0090/0094/0095/0096 v0.2 | New Place/frontend/lowering/memory/IR type/ABI/backend editions | Draft / Proposed; review material, not owner-approved normative contracts |
| CYR-DOC-0094 v0.2 | IR Type System & Layout | Draft / Proposed; does not replace source-level 0076 |
| CYR-DOC-0095 v0.2 | IR Calling Convention & Function ABI | Draft / Proposed; does not replace source-level 0075 |
| CYR-DOC-0092 v0.2 | IR Optimization Framework & Pass Manager | Draft / Proposed |
| CYR-DOC-0093 v0.2 | IR Alias Analysis & Memory Dependence | Draft / Proposed |

Additional cross-cutting sources: CYR-DOC-0014, 0015, 0025, 0026, 0043, 0050, 0051, 0077, 0078, 0079.

The consolidated archive contains useful integration invariants, including Evaluation Order, Place Consistency, Ownership Preservation and Drop Exactly Once. These remain historical summary evidence until reconciled with their source-level authorities. The Registry's provenance labels must be preserved: a new v0.2 edition is not a recovered v0.1 original.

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
| Semantic/Physical Passing distinction | Documented in archive; formalized as a proposal in 0074 v0.2 |
| CYR-DOC-0074 v0.1 | Lost — Owner Declared |
| CYR-DOC-0074 v0.2 | Draft / Proposed; conceptual PPP only |
| CYR-DOC-0027 / 0075 / 0076 source authorities | Unverified |
| CYR-DOC-0083–0096 v0.2 contract editions | Present; Draft / Proposed |
| Cross-layer audit | Reconciled at proposal level; owner/source closure incomplete |
| SP-XC-01…62 consolidation | Proposed in this register |
| Canonical SP-TR-01…20 work packages | Proposed |
| Stable package API / final PPP schema | Open |
| Implementation | Not confirmed |

**Next action:** reconcile the existing v0.2 editions with source authorities, close the compiler-owned fact producer and validator interfaces, then define the package API and strategy legality matrix. Do not create a placeholder target or treat this register as implementation authorization.

## 9. 2026-12-23 — v0.2 dependency and authority reconciliation

The repository inventory found the new Smart Passing edition `docs/specifications/CYR-DOC-0074_Smart_Passing_Formal_Semantics_v0.2.md` and new v0.2 editions for CYR-DOC-0083/0084/0085/0088/0090/0094/0095/0096. The Registry marks these as Draft / Proposed and their historical v0.1 predecessors as Lost — Owner Declared. CYR-DOC-0027, 0075 and 0076 remain Unverified source-level authorities.

The v0.2 contract proposal establishes this conceptual chain:

- semantic/type/ownership/Place analyses produce logical operation identity and semantic facts;
- CFG/effect/alias/provenance analyses provide scoped evidence and validity dependencies;
- layout and ABI owners constrain the physical representation;
- Smart Passing proposes a PPP with provenance and target context;
- the compiler-owned validator independently accepts, rejects or requests a validated fallback;
- lowering/backend consume only current validated plans.

The proposal explicitly leaves API/schema, evidence query protocol, exact pass placement, fallback policy, plan invalidation protocol, strategy ranking, package linkage and conformance details Open. Physical direct/indirect representation must not be reinterpreted as source Copy/Borrow/Move semantics. IR ABI/layout drafts do not replace source-level ABI/layout authorities.

No implementation, package target, stable API or test suite is established by these documents. This update corrects the source inventory and dependency register; it does not promote Draft / Proposed clauses, close gates or change compiler milestone progress.


## 10. 2026-12-23 — ICP-1 strategy legality and owner-boundary crosswalk

The detailed strategy matrix is maintained in [Smart Passing Architecture Audit §11](Smart_Passing_Architecture_Audit.md#11-2026-12-23--icp-1-smart-passing-strategy-legality-matrix). This register records the resulting work disposition without promoting it to an approved specification.

| Work package | Current ICP-1 disposition | Closure dependency |
|---|---|---|
| SP-TR-06 — Representation and target facts | ABI/layout are independent constraints; Smart Passing cannot assign registers/stack slots | Source Type → logical IR Type mapping; versioned ABI profile; layout environment; backend capability |
| SP-TR-11 — Target provider | Required independently of PPP | ABI classifier contract, target/profile identity and deterministic inputs |
| SP-TR-12 — PPP schema and validation | Candidate only: in-memory `DirectValueIdentity` proposal for direct-call arguments | SP-008/009/010/011/014 and compiler-owned validator |
| SP-TR-13 — Strategy legality/fallback | Only identity mapping is a bounded candidate; direct register/stack/indirect/split/coercion remain ABI/backend classification or future contracts | SP-013/020, ABI-025, backend capability and explicit fallback decision |
| SP-TR-14 — Plan preservation/invalidation | Fail closed; invalidate on any relevant source/IR/evidence/target/profile/backend change | SP-015, CYR-DOC-0092 and evidence lifecycle contract |
| SP-TR-16 — Conformance | Candidate positive/negative matrix exists in the minimal Int64 proposal; no tests implemented | Owner closure, reference oracle, exact ABI profile and verifier contract |
| SP-TR-19 — Package lifecycle | Internal bundled package boundary remains Accepted; concrete build/link boundary open | Stable API, ownership/lifetime/threading and CMake integration decision |

Critical non-equivalences retained:
- DirectValueIdentity is not a promise of physical register passing.
- Physical stack or indirect transport does not imply source Borrow.
- Physical direct transport does not imply source Copy.
- ABI classification is mandatory even if PPP is omitted.
- Argument-only PPP does not establish call-result or function-return correctness.
- Rejection of PPP does not authorize an ABI-only fallback.

The accepted ICP-1 Option A direction is not a completed GA-05 source type contract. The exact `Int64` spelling/domain, source-to-IR mapping, Place/ownership proof, call/effect envelope, PPP-vs-ABI-only route and SP-031 remain open. No implementation is authorized by this crosswalk.

## 2026-12-23 — GA-05 dependency audit cross-reference

The [GA-05 D01–D12 Consistency and Closure Audit](Cyrastra_GA05_D01_D12_Consistency_and_Closure_Audit_2026-12-23.md) adds a cross-contract dependency view. It does not change Smart Passing task status: source transfer/type facts remain upstream authorities; Place/ownership non-applicability requires compiler-owned evidence; call effects and normal-return evidence are independent; PPP remains untrusted until compiler validation; ABI classification is mandatory; SP-031 and PPP-vs-ABI-only remain Open. No Smart Passing implementation/API is authorized.


## 2026-12-23 — Cross-specification audit disposition

The audit `Cyrastra_SmartPassing_ABI_Place_IR_Cross_Spec_Audit_2026-12-23.md` adds no new Smart Passing decision. Keep SP-008/009/010/011/013/014, SP-020/ABI-025, SP-031 and the strategy legality/API/invalidation contracts Open as recorded. Preserve the separation between semantic facts, PPP proposal, compiler-owned validation, ABI classification and backend legalization. The accepted package boundary does not authorize an implementation target before the contract gates close.
