# Smart Passing — Architecture Audit and Task Map

**Date:** 2026-12-19  
**Repository source branch audited:** `develop`  
**Status:** Architecture decision accepted; specification and implementation work remain open.  
**Scope:** Smart Passing as an internal Cyrastra system package. This document records an audit and work plan; it is not the formal Smart Passing specification.

## 1. Accepted architecture decision

Smart Passing is an **internal Cyrastra system package** with a separate codebase and a defined API to the compiler.

- It is developed and tested as a separate unit.
- It is shipped together with the Cyrastra compiler.
- End users do not install, update, or manage it separately.
- The compiler remains the source of truth for language semantics.
- The package is responsible for selecting or proposing physical passing strategies within the semantic constraints supplied by the compiler.
- The compiler validates the resulting plan before lowering/code generation.

The accepted decision concerns the package architecture and delivery model. It does not mean that the package API, algorithms, or implementation are complete.

## 2. Current documentation evidence and source status

The repository now contains new v0.2 editions for Smart Passing and several IR/frontend contracts. These editions are useful engineering evidence, but the Registry explicitly marks them **Draft / Proposed** and identifies their v0.1 predecessors as lost. They are not recovered originals and do not close owner approval.

| Source | Current repository evidence | Authority status |
|---|---|---|
| Master archive v1.2, §§5, 32.10, 36.2 | Semantic/Physical Passing split and preservation constraints | Summary-level historical evidence; not a substitute for source authorities |
| CYR-DOC-0074 v0.1 | Original Smart Passing specification | Lost — Owner Declared |
| CYR-DOC-0074 v0.2 | New formal Smart Passing edition; conceptual PPP, evidence requirements, validator boundary, invalidation and conformance obligations | Draft / Proposed; useful contract proposal, not approved normative authority |
| CYR-DOC-0027 v0.1 | Source Ownership & Lifetime Semantics | Unverified; source-level authority remains a blocker |
| CYR-DOC-0075 v0.1 | Source Calling Convention & Function ABI | Unverified; no replacement source-level ABI authority verified |
| CYR-DOC-0076 v0.1 | Source Type Layout & Data Representation | Unverified; no replacement source-level layout authority verified |
| CYR-DOC-0083–0096 v0.2 | New Place, frontend, lowering, memory, IR type/ABI and backend contract editions | Draft / Proposed; not owner-approved normative rules |
| CYR-DOC-0094/0095 v0.2 | IR-level type/layout and calling-convention boundaries | Draft / Proposed; do not replace source-level CYR-DOC-0076/0075 |

The v0.2 Smart Passing edition makes an important distinction: it proposes the package's conceptual input/evidence/output boundary, but explicitly does not approve a serialized PPP schema, stable package API, concrete strategy ranking, or exact pipeline placement. Its validator remains compiler-owned.

## 3. Architectural boundary

The following responsibility split is the working target derived from the accepted package decision and existing semantic invariants.

### Compiler-owned responsibilities

- Establish and validate type information, ownership, borrowing, lifetime, aliasing and observable Drop obligations.
- Supply the package with the semantic facts and target/ABI constraints it is permitted to use.
- Validate the returned physical passing plan against the language-level contract.
- Own diagnostics and reject invalid or incompatible plans.
- Lower the validated plan into Cyrastra IR and the selected backend.

### Smart Passing Package responsibilities

- Analyze legal physical implementation choices for an already-checked semantic operation.
- Select or recommend a physical passing strategy within supplied constraints.
- Produce an explicit, inspectable physical passing plan.
- Avoid redefining language semantics or independently authorizing ownership/lifetime changes.

### Explicit non-goal

The package must not silently convert a borrow into an ownership transfer, change Copy/Move semantics, extend a lifetime, alter aliasing guarantees, change Drop observability, or weaken FFI/ABI contracts.

The exact division between package analysis and compiler validation remains to be formalized in the package API.

## 4. Dependency map

Primary documents:

- `CYR-DOC-0027` — Ownership & Lifetime Semantics.
- `CYR-DOC-0074` — Smart Passing Formal Semantics.
- `CYR-DOC-0075` — Calling Convention & Function ABI.
- `CYR-DOC-0076` — Type Layout & Data Representation.

Frontend and IR dependencies:

- `CYR-DOC-0083` — Place Model & Borrow Checking IR Contract.
- `CYR-DOC-0084` — Typed AST & Frontend IR.
- `CYR-DOC-0085` — Frontend Pass Manager & Semantic Pipeline.
- `CYR-DOC-0088` — Frontend–IR Boundary & Lowering Contract.
- `CYR-DOC-0090` — IR Memory, Addressing & Pointer Semantics.
- `CYR-DOC-0094` — IR Type System & Layout Semantics.
- `CYR-DOC-0095` — IR Calling Convention & Function ABI.
- `CYR-DOC-0096` — IR Instruction Selection & Machine Code Generation.

Additional cross-cutting dependencies:

- `CYR-DOC-0014` — Compiler Optimization.
- `CYR-DOC-0015` — FFI & Native Interoperability.
- `CYR-DOC-0025` — Type Semantics.
- `CYR-DOC-0026` — Control Flow & Execution Semantics.
- `CYR-DOC-0077` — Struct, Class & Object Model.
- `CYR-DOC-0078` — Constructors & Initialization Semantics.
- `CYR-DOC-0079` — Methods, Receivers & Method Dispatch.
- `CYR-DOC-0092` — IR Optimization Framework & Pass Manager.
- `CYR-DOC-0093` — IR Alias Analysis & Memory Dependence.

These are dependency candidates based on registry descriptions and archive summaries. Their full originals must be checked before treating every listed interaction as normative.

## 5. Audit findings

| Finding | Severity | Observation | Required action |
|---|---|---|---|
| SP-AUD-01 | Blocker | CYR-DOC-0074 v0.1 is explicitly Lost — Owner Declared; v0.2 exists as a new Draft / Proposed edition | Preserve the loss/provenance record; review and close v0.2 through owner approval rather than treating it as recovered original |
| SP-AUD-02 | Blocker | CYR-DOC-0075 and CYR-DOC-0076 remain Unverified source-level authorities; IR-level 0094/0095 v0.2 are Draft / Proposed | Verify source-level ABI/layout authorities and reconcile them with the proposed IR-level editions before fixing strategy legality |
| SP-AUD-03 | High | Concrete package API is not documented | Define inputs, outputs, ownership of validation, error model and version contract; package boundary/delivery model is Accepted |
| SP-AUD-04 | High | Exact compiler pipeline placement is only summarized | Reconcile frontend pass ordering, ownership analysis, ABI classification and IR lowering |
| SP-AUD-05 | High | Physical strategy legality is not fully formalized | Define strategy constraints by type category, semantic mode, target and ABI |
| SP-AUD-06 | High | FFI and externally observable ABI behavior require cross-spec verification | Define where Smart Passing stops and FFI ABI rules take over |
| SP-AUD-07 | Medium | Package linkage/distribution mechanics are not decided | Decide static linkage, shared internal module, or another in-process arrangement; no external user installation |
| SP-AUD-08 | Medium | Conformance suite and plan determinism are not specified | Define semantic-equivalence, ABI, regression and target-matrix tests |

## 6. Prioritized task map

### P0 — source and contract closure

| Task | Dependencies | Definition of done |
|---|---|---|
| SP-01 — Close CYR-DOC-0074 authority | Lost v0.1 record; new v0.2 edition | Preserve v0.1 as Lost; review v0.2 clauses, dependencies and owner decisions; record approval or required revisions without claiming historical recovery |
| SP-02 — Verify ownership, ABI and layout sources | CYR-DOC-0027/0075/0076 | Full originals compared with archive summaries; contradictions and open decisions logged |
| SP-03 — Reconcile proposed frontend and IR contracts | CYR-DOC-0083/0084/0085/0088/0090/0094/0095/0096 v0.2 | Reconcile their Draft / Proposed inputs, outputs and pipeline boundaries against source-level authorities; obtain owner closure before implementation |
| SP-04 — Define package responsibility boundary | SP-01–SP-03 | Compiler-owned semantics, package analysis and compiler validation are separated without duplicate authority |
| SP-05 — Define package API contract | SP-04 | Typed inputs, physical-plan outputs, diagnostics/errors, target constraints and compatibility guarantees are specified |
| SP-06 — Define strategy legality matrix | SP-02/03 | Each strategy is constrained by semantic passing mode, type/layout category, ABI and target |
| SP-07 — Define FFI and ABI boundary | SP-02/03 | Native calls, exports, aggregate passing, return values and platform ABI behavior are unambiguous |
| SP-08 — Define internal package lifecycle | SP-04/05 | Build integration, version coupling, distribution and linkage are decided; package is bundled with compiler |
| SP-09 — Define conformance suite | SP-05–SP-08 | Tests cover semantic preservation, ownership, aliasing, lifetime, Drop, Copy/Move, ABI, FFI and target differences |

### P1 — implementation readiness

- Implement the package behind the accepted API.
- Integrate it into the compiler pipeline without transferring semantic authority.
- Add deterministic plan serialization/debug views where useful.
- Add compiler-side validation and diagnostics for invalid plans.
- Add regression and performance tests; compare compile-time cost and generated-code behavior.

Implementation must not begin before P0 contract closure.

## 7. Open decisions — not silently assumed

- Whether the package is linked statically into the compiler or loaded as an internal shared module.
- Whether it returns one selected strategy or a ranked set of legal candidates.
- Whether target-specific policy lives inside the package or is supplied by the compiler/target layer.
- How profile-guided or optimization-level-dependent choices interact with deterministic builds.
- Which decisions are mandatory guarantees and which are optimization heuristics.
- How escape analysis interacts with semantic borrow/lifetime checking without becoming a second semantic authority.
- How package/API compatibility is tied to compiler and IR versions.

## 8. Current status

| Item | Status |
|---|---|
| Semantic Passing / Physical Passing distinction | Documented in archive and formalized as a proposal in 0074 v0.2 |
| Semantic preservation constraints | Documented in Ownership and Frontend integration summaries |
| Internal package architecture and bundled delivery | **Accepted by project owner on 2026-12-19** |
| Exact package API and pipeline boundary | Open |
| CYR-DOC-0074 v0.1 / v0.2 | v0.1 Lost — Owner Declared; v0.2 Draft / Proposed |
| Strategy legality matrix | Open |
| Conformance suite | Open |
| Implementation | Not confirmed |

**Next action:** review and reconcile the existing v0.2 contract editions, verify the still-Unverified source authorities CYR-DOC-0027/0075/0076, then close the API/PPP and validation decisions. The package boundary itself is already Accepted; no claim of implementation is made.

## 9. 2026-12-23 implementation boundary recheck

A fresh inspection of `CMakeLists.txt` confirms that the current implementation has one `cyrastra_support` static library containing foundational source, diagnostics, session, frontend-invocation and name-table components. There is no separate Smart Passing CMake target/package or package API in the current implementation.

This is an implementation gap relative to the Accepted architecture in Section 1. It is not evidence that the architecture was rejected or changed. Do not add a placeholder target merely to make the build graph look complete: first close the authoritative inputs (ownership/lifetime, type layout, ABI, typed frontend/IR boundary), define the package API and Physical Passing Plan, then implement a separately testable internal target bundled into the compiler distribution.

Stage 0 Windows CI run #124 (`51326837184`) passed, including CMake configure/build, unit tests, LLVM C++ link smoke and driver smoke. That verifies the current bootstrap toolchain, not Smart Passing behavior.


## 10. 2026-12-23 — v0.2 source-contract reconciliation

A repository-level recheck corrected the previous audit's source inventory. The following new editions are present under `docs/specifications/`:

- `CYR-DOC-0074_Smart_Passing_Formal_Semantics_v0.2.md`
- `CYR-DOC-0083_Place_Model_Borrow_Checking_IR_Contract_v0.2.md`
- `CYR-DOC-0084_Typed_AST_Frontend_IR_v0.2.md`
- `CYR-DOC-0085_Frontend_Pass_Manager_Semantic_Pipeline_v0.2.md`
- `CYR-DOC-0088_Frontend_IR_Boundary_Lowering_Contract_v0.2.md`
- `CYR-DOC-0090_IR_Memory_Addressing_Pointer_Semantics_v0.2.md`
- `CYR-DOC-0094_IR_Type_System_Layout_Semantics_v0.2.md`
- `CYR-DOC-0095_IR_Calling_Convention_Function_ABI_v0.2.md`

The Registry identifies the historical v0.1 originals for 0074 and 0083–0096 as Lost — Owner Declared, and the new editions as Draft / Proposed. The source-level authorities CYR-DOC-0027, 0075 and 0076 remain Unverified. In particular, IR-level 0094/0095 do not replace source-level Type Layout / Calling Convention authorities.

### Reconciled responsibility chain

1. Source type/ownership/Place analyses establish logical type, Semantic Passing mode, ownership, borrow, initialization, lifetime and Drop facts.
2. CFG/effect/alias/provenance analyses provide scoped evidence with explicit validity and invalidation dependencies.
3. Layout and ABI authorities provide target-contextual representation and call-boundary legality; logical signature and physical ABI signature remain distinct.
4. Smart Passing proposes a Physical Passing Plan (PPP) and records semantic-operation identity, strategy, carriers, temporaries, evidence provenance, target/ABI/layout context and dependency revision.
5. The compiler-owned validator independently checks semantic invariants, evidence freshness, ABI/layout legality, backend support, cleanup and snapshot compatibility.
6. Lowering/backend consume only a validated, current plan; they must reject or recompute stale/incompatible plans.

### Confirmed gaps and constraints

- 0074 v0.2 defines a conceptual PPP only; it explicitly does not define the final schema, serialization, package API or exact pass placement.
- Smart Passing is a proposer, not an authority for ownership, provenance, NoAlias, lifetime, ABI or backend legality.
- ABI classification is an independent constraint; indirect physical passing does not imply source Borrow, and direct physical passing does not imply source Copy.
- 0083 v0.2 provides a proposed Place/ownership-to-IR contract, but source ownership authority CYR-DOC-0027 remains Unverified.
- 0094/0095 v0.2 define proposed IR type/layout and ABI boundaries; source-level CYR-DOC-0076/0075 remain Unverified.
- The package API, evidence query protocol, validator interface, strategy legality matrix, fallback policy, invalidation protocol, linkage choice and conformance matrix remain Open.
- No Smart Passing CMake target, package implementation, stable API or behavior tests were found in the implementation audit. Do not add a placeholder target before contracts are closed.

This audit corrects document discovery and dependency mapping only. It does not approve the Draft / Proposed editions, close Gate A/B, authorize frontend implementation, or change compiler progress from 1/10 (10%).
