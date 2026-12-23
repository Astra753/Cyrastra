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

## 2. Existing documentation evidence

The current consolidated archive contains the following relevant material:

| Source | Existing evidence | Audit status |
|---|---|---|
| Section 5, Ownership, Lifetime and Smart Passing | Semantic Passing / Physical Passing split; registers, stack/indirect passing, temporary materialization, direct construction, copy/move elision; preservation of ownership, copy semantics, value and lifetime | Summary-level evidence |
| Section 32.10, Ownership & Lifetime Resolution — Phase 1 | Physical strategy must preserve ownership, aliasing, lifetime and Drop behavior; prohibits changing borrow into ownership transfer, extending references, removing observable Drop, or introducing observable copies | Documented in consolidated archive; original source still requires verification |
| Section 36.2, Core Semantics Integration Audit | Smart Passing receives checked semantic operations and produces a Physical Passing Plan; it must not change ownership, aliasing, lifetime or observable Drop; Cyrastra IR lowering consumes checked AST plus plans | Documented integration contract in archive |
| Registry entry CYR-DOC-0074 | Smart Passing Formal Semantics Specification v0.1; Semantic/Physical Passing, ABI strategies, ownership/lifetime preservation, escape analysis | Registry entry only; full original not located in the available repository/archive material |
| Registry entry CYR-DOC-0075 | Calling Convention & Function ABI Specification v0.1 | Source verification required |
| Registry entry CYR-DOC-0076 | Type Layout & Data Representation Specification v0.1 | Source verification required |

The consolidated archive is a working snapshot, not proof that the original WritingBlock texts are present or complete. The repository's code search did not surface standalone Smart Passing source files. The archive itself states that some original specification texts are unavailable as separate files.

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
| SP-AUD-01 | Blocker | Full original of CYR-DOC-0074 was not found in the accessible repository/archive material | Recover original or record it as unavailable; do not reconstruct it as verbatim source |
| SP-AUD-02 | Blocker | ABI and Type Layout originals are not source-verified | Verify CYR-DOC-0075 and CYR-DOC-0076 before fixing strategy selection rules |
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
| SP-01 — Recover and verify CYR-DOC-0074 | Original WritingBlock or source file | Full text, version, provenance and completeness recorded; otherwise marked unavailable without reconstruction |
| SP-02 — Verify ownership, ABI and layout sources | CYR-DOC-0027/0075/0076 | Full originals compared with archive summaries; contradictions and open decisions logged |
| SP-03 — Verify frontend and IR contracts | CYR-DOC-0083/0084/0085/0088/0090/0094/0095/0096 | Inputs, outputs and pipeline ordering are grounded in verified sources |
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
| Semantic Passing / Physical Passing distinction | Documented in archive summary |
| Semantic preservation constraints | Documented in Ownership and Frontend integration summaries |
| Internal package architecture and bundled delivery | **Accepted by project owner on 2026-12-19** |
| Exact package API and pipeline boundary | Open |
| Full source verification of CYR-DOC-0074/0075/0076 | Open |
| Strategy legality matrix | Open |
| Conformance suite | Open |
| Implementation | Not confirmed |

**Next action:** continue SP-01–SP-03 source verification while defining the accepted package architecture's concrete API, semantic inputs/outputs, pipeline placement, strategy legality matrix, compiler validation and conformance. The package boundary itself is already Accepted; no claim of implementation is made.

## 9. 2026-12-23 implementation boundary recheck

A fresh inspection of `CMakeLists.txt` confirms that the current implementation has one `cyrastra_support` static library containing foundational source, diagnostics, session, frontend-invocation and name-table components. There is no separate Smart Passing CMake target/package or package API in the current implementation.

This is an implementation gap relative to the Accepted architecture in Section 1. It is not evidence that the architecture was rejected or changed. Do not add a placeholder target merely to make the build graph look complete: first close the authoritative inputs (ownership/lifetime, type layout, ABI, typed frontend/IR boundary), define the package API and Physical Passing Plan, then implement a separately testable internal target bundled into the compiler distribution.

Stage 0 Windows CI run #124 (`51326837184`) passed, including CMake configure/build, unit tests, LLVM C++ link smoke and driver smoke. That verifies the current bootstrap toolchain, not Smart Passing behavior.
