# Cyrastra Gate B — P1-01 Decision-ID Scope and Readiness Audit

**Date:** 2026-12-22  
**Branch:** `develop`  
**Status:** Audit / Proposed — no owner decision or specification status changed  
**Scope:** P1-01 one-unit, ordinary function, parameter, direct-call and return candidate; source-to-Windows-x64-COFF object boundary.

## 1. Executive result

The repository contains standalone v0.2 draft specifications for the core IR, CFG, type/layout, function ABI, Place/borrow, Smart Passing, typed frontend and lowering boundary:

- CYR-DOC-0089 v0.2 — `docs/specifications/CYR-DOC-0089_IR_Core_Instruction_Set_Value_Model_v0.2.md`
- CYR-DOC-0091 v0.2 — `docs/specifications/CYR-DOC-0091_IR_CFG_Dominance_Analysis_v0.2.md`
- CYR-DOC-0094 v0.2 — `docs/specifications/CYR-DOC-0094_IR_Type_System_Layout_Semantics_v0.2.md`
- CYR-DOC-0095 v0.2 — `docs/specifications/CYR-DOC-0095_IR_Calling_Convention_Function_ABI_v0.2.md`
- CYR-DOC-0083 v0.2 — `docs/specifications/CYR-DOC-0083_Place_Model_Borrow_Checking_IR_Contract_v0.2.md`
- CYR-DOC-0074 v0.2 — `docs/specifications/CYR-DOC-0074_Smart_Passing_Formal_Semantics_v0.2.md`
- CYR-DOC-0084 v0.2 — `docs/specifications/CYR-DOC-0084_Typed_AST_Frontend_IR_v0.2.md`
- CYR-DOC-0088 v0.2 — `docs/specifications/CYR-DOC-0088_Frontend_IR_Boundary_Lowering_Contract_v0.2.md`

**Correction to earlier wording:** these v0.2 documents are present in the repository. They are new/recovered editions authored from surviving registry and integration material, not proof that the original v0.1 documents were recovered. Their own changelogs preserve the original-loss distinction. The v0.2 documents remain Draft / Proposed and their Open decision IDs are not approved merely because the files exist.

The current Gate B dependency register is directionally useful, but it compresses some ranges too aggressively. A global specification priority (P0/P1) is not identical to P1-01 slice relevance. Conversely, a full-feature algorithm can be deferred while the bounded slice still needs an explicit semantic exclusion or invariant.

**Result:** do not implement a general CFG/dominance engine, aggregate layout system, full Place/Borrow checker, or complete Smart Passing package for P1-01. Do resolve the smaller contracts that make the chosen subset sound: SSA identity/order, function/call/return shape, exact admitted type mapping, effects/divergence, provenance, applicable Place/ownership proof, and target ABI classification.

## 2. Scope rule used by this audit

Each ID is classified by its role in the candidate P1-01 slice:

- **Hard** — must be decided before the corresponding P1-01 component can be implemented or Gate B can close.
- **Conditional** — hard only if Gate A admits semantics that require it; otherwise a positive proof of non-applicability and deterministic rejection of excluded constructs is required.
- **Defer** — no positive-slice construct instantiates the feature; preserve the general specification for later milestones.
- **Owner choice** — architecture/pipeline choice cannot be inferred by implementation convenience.

These labels do not change the P0/P1 priority recorded in the source specifications.

## 3. Core IR — IR-001…IR-018

| ID | P1-01 disposition | Reason / required bounded evidence |
|---|---|---|
| IR-001 | **Hard** | Freeze one module → function → one entry block containment and identity scope. |
| IR-002 | **Hard** | Freeze parameter and call-result SSA definition identity, uniqueness, use ordering and type association. |
| IR-003 | **Defer** | No inter-block edges or block arguments in the one-block positive profile. Do not remove the general feature. |
| IR-004 | **Hard** | One final return terminator is required; explicitly classify whether non-returning/exceptional exits are excluded or represented. |
| IR-005 | **Hard** | Define only the operation shapes instantiated: direct call and return, plus parameter definitions. |
| IR-006 | **Hard** | Define call effects and unknown-effect behavior. No purity or reordering assumption may be invented. |
| IR-007 | **Conditional** | Either preserve SSA ↔ Place/address/memory identity facts or prove they are unobservable/unneeded for every admitted construct. |
| IR-008 | **Conditional** | Either preserve Copy/Move/Borrow/Drop facts and verifier obligations or prove the admitted type/value subset cannot require them. “Scalar” alone is not proof. |
| IR-009 | **Hard** | Define structural/type/semantic/ABI verifier phase ownership and failure states. |
| IR-010 | **Defer** | Nested regions are not instantiated. |
| IR-011 | **Defer** | Literals/constants are excluded from the candidate positive subset. |
| IR-012 | **Hard for diagnostics/conformance** | Preserve source provenance for functions, parameters, calls, results and returns. Exact metadata encoding can remain minimal/in-memory. |
| IR-013 | **Hard** | Direct call must reference resolved function identity and ordered logical arguments/results. Indirect-call support is deferred. |
| IR-014 | **Defer** | Runtime operation families are not in the positive subset. Call effects/divergence are still covered by IR-006/004 and cannot be ignored. |
| IR-015 | **Defer** | Textual IR, parser/printer and stable serialization are not required for the in-memory first slice. |
| IR-016 | **Defer** | Multi-result and aggregate extraction/insertion are excluded. |
| IR-017 | **Conditional, semantic boundary hard** | Full exceptional CFG representation can be deferred only if Gate A explicitly excludes reachable panic/unwind/exceptional behavior or defines a non-returning/abort boundary. Calls cannot silently acquire ordinary-return semantics. |
| IR-018 | **Defer for private in-memory P1-01** | External producer/verifier/backend compatibility is not a first-slice requirement. Versioning becomes hard before persisted interchange or independently versioned components. |

## 4. CFG — CFG-001…CFG-022

| ID | P1-01 disposition | Reason / required bounded evidence |
|---|---|---|
| CFG-001 | **Hard, narrowed** | Define the CFG unit as the single function/region and the one-block profile. |
| CFG-002 | **Hard, narrowed** | Define entry block identity and lifetime; edge identity can wait because no edges are instantiated. |
| CFG-003 | **Defer** | No branch/switch/loop/exception/cleanup edges in the positive profile. |
| CFG-004 | **Conditional** | Reachability policy for exceptional/cleanup/suspension edges is needed only if such exits are admitted; otherwise define their exclusion. |
| CFG-005 | **Defer** | A one-block function has no unreachable component. Malformed block structure is handled by the structural verifier. |
| CFG-006 | **Defer algorithm; retain invariant** | No dominator-tree algorithm is needed for same-block ordered definitions/uses. Same-block definition-before-use remains mandatory. |
| CFG-007 | **Defer** | Post-dominance exit modeling is not instantiated by a one-block straight-line profile unless non-returning/exceptional paths are admitted. |
| CFG-008 | **Defer** | No control-dependent branches. |
| CFG-009 | **Defer** | No loops or irreducible CFG. |
| CFG-010 | **Defer** | No block arguments or inter-block edges. |
| CFG-011 | **Conditional** | Cleanup/unwind edges and Drop integration are required if admitted types/calls can create cleanup obligations; otherwise explicit non-applicability proof. |
| CFG-012 | **Defer** | Async suspension/resumption is excluded. |
| CFG-013 | **Defer for immutable first IR; hard before CFG-mutating passes** | No incremental dominance cache is needed if the initial IR is immutable after construction and no CFG analyses are cached. Establish an invalidation contract before mutation/optimization is introduced. |
| CFG-014 | **Defer** | Dominance frontiers are unused. |
| CFG-015 | **Defer** | Incremental dominance updates are unused. |
| CFG-016 | **Defer** | No control-dependence consumers. |
| CFG-017 | **Hard** | Verifier phase ownership and malformed-vs-unreachable classification must be defined even without a general graph algorithm. |
| CFG-018 | **Defer** | No synthetic blocks/edges in the positive profile. |
| CFG-019 | **Hard, narrowed** | State that dominance is intraprocedural and that call-graph relationships do not create CFG edges. Full interprocedural analysis is deferred. |
| CFG-020 | **Defer** | Graph export/serialization is not required for an in-memory one-block IR. |
| CFG-021 | **Hard semantic boundary** | Decide treatment of non-returning calls and exceptional termination. Either exclude such calls/behaviors from P1-01 or model their exits consistently. |
| CFG-022 | **Defer** | No profile-guided edge weights. |

## 5. Types and layout — TYPE-001…TYPE-030

| ID | P1-01 disposition | Reason / required bounded evidence |
|---|---|---|
| TYPE-001 | **Hard** | Type entity identity and scope are required for typed parameters, call operands and results. |
| TYPE-002 | **Hard, narrowed** | Choose context/module-local ownership sufficient for one compilation unit; no global interning requirement. |
| TYPE-003 | **Hard, Gate A-blocked** | Exact source primitive inventory belongs to GA-05. No type can be selected from LLVM convenience. |
| TYPE-004 | **Conditional/defer** | Only if Boolean or character types are admitted; otherwise reject them. |
| TYPE-005 | **Hard, narrowed** | Preserve exact width/signedness and value representation. Arithmetic overflow/conversion rules can wait only if such operations remain excluded. |
| TYPE-006 | **Hard** | Define equality/compatibility for admitted types. |
| TYPE-007 | **Hard, narrowed** | Define canonicalization/equality behavior within the selected type context; global interning is unnecessary. |
| TYPE-008…015 | **Defer** | Recursive/opaque/unsized/aggregate/array/ZST/dynamic-size features are excluded. |
| TYPE-016 | **Hard for ABI profile identity** | Define the minimum target/layout environment identity used by classification. |
| TYPE-017 | **Hard** | Separate target-independent logical type facts from target-specific physical representation. |
| TYPE-018 | **Conditional** | Define size/alignment terminology only to the extent needed by the selected scalar ABI profile. |
| TYPE-019 | **Hard for physical call emission** | Define the minimal layout/classification query result or explicitly specify that the bounded ABI classifier owns the required scalar facts. |
| TYPE-020 | **Defer** | No persistent layout cache in the first slice. |
| TYPE-021 | **Defer** | Pointer/address-space types excluded. |
| TYPE-022 | **Hard** | Logical function signatures and direct-call compatibility require function-type/signature relation. |
| TYPE-023…027 | **Defer** | Variants, objects, unions/bitfields, endian-sensitive aggregates and generics are excluded. Scalar representation preservation still needs an LLVM mapping proof. |
| TYPE-028 | **Hard** | Preserve type identity and source provenance through lowering/verifier. |
| TYPE-029 | **Hard at Gate B closure** | Separate target-independent type verification from target-aware ABI/layout checks. |
| TYPE-030 | **Hard at Gate B closure** | Define reproducible positive/negative fixtures for the selected type/target subset. |

## 6. ABI — ABI-001…ABI-034

| ID | P1-01 disposition | Reason / required bounded evidence |
|---|---|---|
| ABI-001 | **Hard** | Logical function signature schema. |
| ABI-002 | **Hard** | Signature identity and scope for resolved direct calls. |
| ABI-003 | **Hard** | Select exact native calling-convention identity for the accepted Windows x64 target family. |
| ABI-004 | **Hard** | Define the minimal target ABI profile schema. |
| ABI-005 | **Hard** | Version and compatibility identity for that profile. |
| ABI-006 | **Hard** | Direct callee identity and ordered logical arguments/results. |
| ABI-007 | **Hard** | Parameter classification for the admitted type(s). |
| ABI-008 | **Hard** | Return classification for the admitted type(s), even if PPP does not optimize result transfer. |
| ABI-009 | **Defer** | Aggregate splitting/coercion excluded. |
| ABI-010 | **Hard, narrowed** | Define integer extension/truncation behavior for the exact admitted scalar and reject unsupported conversions. |
| ABI-011…013 | **Defer** | Floating/vector, hidden aggregate parameters and indirect result storage excluded unless required by the chosen scalar profile. |
| ABI-014 | **Hard for stack-argument-capable profile** | Caller/callee stack responsibilities must be specified if parameter count is not bounded below register capacity. |
| ABI-015 | **Hard** | Register assignment and preserved/clobbered set for the selected profile. |
| ABI-016 | **Hard** | Stack alignment and outgoing argument area rules for the selected profile. |
| ABI-017…022 | **Defer/conditional** | Variadic, FFI, callback, tail-call, unwind and panic/cancellation support excluded; exception behavior still requires a Gate A boundary. |
| ABI-023 | **Conditional** | Define only attributes actually emitted by the selected LLVM/backend mapping; no unsupported attributes. |
| ABI-024 | **Hard** | Place physical ABI lowering after logical IR validation and before target-specific emission. |
| ABI-025 | **Owner choice** | Required only if PPP is selected; otherwise document and validate the ABI-only path. |
| ABI-026…029 | **Defer** | Physical temporary cleanup, ZST/DST, cross-module ABI and persistent cache are outside the first slice. |
| ABI-030 | **Hard at closure** | Stable diagnostic ownership/taxonomy for ABI validation failures. |
| ABI-031 | **Hard, narrowed** | Record target-feature dependencies of the selected profile and reject incompatible configurations. |
| ABI-032 | **Defer** | No stable public/native ABI guarantee is promised by P1-01. |
| ABI-033 | **Defer/conditional** | Symbol identity/mangling must be deterministic enough for object emission; cross-module public ABI policy is later. |
| ABI-034 | **Hard at closure** | Positive/negative ABI fixture format and target matrix for the selected Windows x64 profile. |

## 7. Place/ownership — PLACE-001…PLACE-025

The full Place/Borrow model is not a P1-01 prerequisite if the owner-approved source subset proves that its admitted values and operations cannot expose Place identity, references, aliasing, Move/Borrow, partial initialization or Drop. That proof must be explicit and typed; it cannot be inferred from “one scalar”, “SSA”, or “one block”.

| IDs | P1-01 disposition |
|---|---|
| PLACE-001 | **Conditional hard** — parameter/local Place root identity if semantic Places exist. |
| PLACE-002 | **Defer** — projections/downcasts excluded. |
| PLACE-003 | **Conditional hard** — alias relation if references, address identity or memory access are admitted. |
| PLACE-004/005 | **Defer** — field-sensitive and dynamic-index overlap excluded. |
| PLACE-006/007 | **Conditional hard** — move-path and initialization facts if ownership-bearing values or locals are admitted. |
| PLACE-008 | **Defer** — partial move/custom Drop excluded only with proof. |
| PLACE-009/010 | **Conditional hard** — borrow facts/regions/NLL if borrow-bearing constructs are admitted; otherwise explicit rejection and non-applicability proof. |
| PLACE-011/012 | **Conditional** — reborrow and call escape summaries only if references/borrows are admitted. |
| PLACE-013/014 | **Conditional hard** — Drop and cleanup obligations if any admitted type or call can create them. |
| PLACE-015/016 | **Defer** — async/Pin and unsafe/raw-pointer/FFI excluded. |
| PLACE-017/018 | **Conditional hard** — ownership metadata and verifier/invalidation obligations if any Place/ownership fact applies. |
| PLACE-019/020 | **Defer** — full Place diagnostic taxonomy/cache not required if the subset proves non-applicability. |
| PLACE-021…024 | **Defer** — Class/object aliasing, dereference provenance and partial aggregate Drop are excluded. |
| PLACE-025 | **Conditional hard** — fact preservation/invalidation is required for every semantic fact actually carried into IR. |

## 8. Smart Passing — SP-001…SP-032

Smart Passing is an architectural choice, not an automatic dependency of every direct call. ABI classification remains mandatory for physical call emission whichever path is chosen.

| IDs | P1-01 disposition |
|---|---|
| SP-001 | **Owner choice** — exact semantic passing mode must be known if PPP is used. |
| SP-002…004 | **Defer/conditional** — Copy observability and user-defined Copy semantics are excluded only if the approved type inventory excludes such types. |
| SP-005/006 | **Conditional hard** — value/address identity and observable-equivalence model are required for an identity-plan proof. |
| SP-007 | **Defer** — full strategy vocabulary not needed for one approved identity strategy. |
| SP-008/009 | **Owner choice** — PPP schema/API only if PPP is selected; no persisted schema needed for an in-memory first slice. |
| SP-010 | **Owner choice** — pipeline placement and per-call/per-value policy. |
| SP-011 | **Conditional** — evidence handles/protocol only if PPP is selected. |
| SP-012 | **Defer** — full escape analysis not needed if the approved identity-plan preconditions can be proved by simpler compiler-owned facts; otherwise required evidence must be specified. |
| SP-013/014 | **Hard if PPP selected** — unknown evidence must fail closed; compiler validator must be authoritative. |
| SP-015 | **Defer for immutable P1-01; hard before mutating passes** — invalidation contract needed once relevant facts can change. |
| SP-016…019 | **Defer** — partial moves, temporary lifetime, storage reuse, ZST/DST and aggregates excluded. |
| SP-020 | **Hard** — ABI classification ownership and target profile are required even if PPP is omitted. |
| SP-021 | **Conditional** — LLVM capability mapping only if a PPP strategy depends on backend capabilities. |
| SP-022…025 | **Defer** — FFI, async, unwind and atomics excluded; source/call termination boundaries still required elsewhere. |
| SP-026/027 | **Hard at closure if PPP selected** — diagnostics and conformance evidence for the selected plan path. |
| SP-028 | **Hard if PPP selected** — deterministic plan selection. |
| SP-029 | **Defer** — no performance heuristic is needed for a fixed identity path. |
| SP-030 | **Defer for non-persisted P1-01; hard before persisted plan reuse.** |
| SP-031 | **Owner choice** — current candidate limits PPP to argument transfer; result/return transfer is not silently included. |
| SP-032 | **Hard at approval** — explicit approval criteria and source-spec updates must be recorded. |

## 9. Frontend-to-IR lowering — LOWER-001…LOWER-018

| ID | P1-01 disposition | Reason |
|---|---|---|
| LOWER-001 | **Hard** | Select function-scoped lowering unit and its ownership/lifetime. |
| LOWER-002 | **Hard, Gate A-blocked** | Exact source-to-IR type mapping and rejection of unresolved/error types. |
| LOWER-003 | **Conditional hard** | Place/address mapping only if semantic Places are applicable. |
| LOWER-004 | **Conditional hard** | Move/Copy/Borrow representation only if those operations are admitted. |
| LOWER-005 | **Conditional hard** | Drop/cleanup representation only if obligations can arise. |
| LOWER-006 | **Hard, narrowed** | One-block return mapping; no loop/merge/unreachable-block implementation. |
| LOWER-007 | **Hard** | Preserve evaluation order and call effects. |
| LOWER-008 | **Owner choice** | PPP handoff only if PPP is selected; otherwise state the validated ABI-only boundary. |
| LOWER-009 | **Hard** | Logical call/return to physical ABI boundary. |
| LOWER-010 | **Defer** | Async state/pinning/cancellation excluded. |
| LOWER-011/012 | **Defer** | Generics/trait dispatch excluded. |
| LOWER-013 | **Defer** | Unsafe/raw pointer/FFI excluded. |
| LOWER-014 | **Defer for immutable first slice; hard before mutating transformations** | Define invalidation once passes can change facts consumed by lowering/PPP. |
| LOWER-015 | **Hard at conformance** | Preserve source provenance for synthesized/combined IR operations. |
| LOWER-016 | **Hard at Gate B closure** | Semantic-preservation fixtures for the bounded lowering path. |
| LOWER-017 | **Defer for private in-memory first slice; hard before independently versioned interfaces.** |
| LOWER-018 | **Defer** | Serialization/debug-dump contract not required for the first in-memory lowering unit. |

## 10. Corrections and refinements to the existing Gate B dependency register

1. **IR-012 and IR-013:** the base v0.2 spec lists these as P1, but P1-01 needs provenance and direct-call identity. Their broad specification priority must not be used to defer the bounded requirements.
2. **IR-017:** the full exceptional CFG representation may be deferred, but the semantic decision about non-returning/exceptional calls cannot. Keep it explicitly coupled to IR-004/006 and CFG-021.
3. **CFG-006/013:** their broad P0 status does not force a full dominance algorithm or incremental analysis cache in an immutable one-block IR. Defer those implementations, but preserve same-block SSA ordering and define the precondition for later mutation/invalidation.
4. **CFG-017/021:** both remain hard: verifier ownership and non-returning/exceptional call treatment are not removed by the one-block profile.
5. **TYPE-016/017/019 and ABI-014/015/016:** do not defer all layout/stack/register details as generic ABI extras. The selected Windows x64 profile must specify the minimal target identity, parameter/result classification, register/stack responsibilities, alignment and outgoing argument area needed for the admitted signature range.
6. **PLACE-017/018/025:** these are conditional on semantic facts actually applying. If the owner selects a by-value, non-address-observable, no-reference/no-Drop subset, the project still needs a proof and rejection tests, not a full Place checker.
7. **SP-020:** ABI classification is always required. The PPP/ABI-only path is a separate owner decision; the ABI classifier cannot be bypassed.
8. **LOWER-007/009:** effect/evaluation preservation and ABI boundary are hard even when Smart Passing is omitted.
9. **One-block CFG does not mean “no control-flow contract”:** exactly one final terminator, call non-return behavior, and the absence/presence of exceptional exits must be explicit.

## 11. Recommended minimum Gate B decision sequence

1. Close the Gate A source authority, grammar, exact type inventory, call effects, return and termination semantics.
2. Approve a minimal logical IR identity/containment/signature/SSA/call/return contract (IR-001/002/004/005/009/013; TYPE-001/002/006/007/022; ABI-001/002/006).
3. Approve source type mapping and representation preservation (GA-05, TYPE-003/005/028, LOWER-002).
4. Approve call effects, divergence and exceptional/cleanup boundary (IR-006/017, CFG-021, applicable PLACE-013/014, ABI-021/022 only if those behaviors are admitted).
5. Approve Place/ownership/Drop applicability proof or the required semantic-fact model (IR-007/008; PLACE-001/003/006/009/013/017/018/025; LOWER-003/005).
6. Approve the bounded Windows x64 ABI profile and physical lowering handoff (TYPE-016/017/019, ABI-003/004/005/007/008/010/014/015/016/024/031).
7. Decide PPP versus ABI-only; if PPP, close its minimal input/evidence/validator/unknown/invalidation and argument/result scope (SP-001/005/006/008/010/011/013/014/015/020/028/031; ABI-025; LOWER-008).
8. Define verifier and conformance fixtures (IR-009/012, CFG-017, TYPE-029/030, ABI-030/034, LOWER-015/016).
9. Record owner approval; only then authorize implementation against the approved contract.

## 12. Status

- Gate A: **Open**.
- Gate B: **Open**.
- GA-05 source type inventory: **unselected / blocking**.
- No Gate B decision ID is closed by this audit.
- Full v0.2 specifications are present but remain Draft / Proposed; original v0.1 loss/verification statuses are unchanged.
- Lexer/parser, typed frontend, Cyrastra IR builder/verifier, ABI classifier, Smart Passing integration and source-to-COFF pipeline remain **not implemented**.
- Compiler milestone progress remains **1/10 (10%)**, bootstrap infrastructure only.

This audit narrows the P1-01 implementation surface. It does not approve the candidate subset or replace any canonical decision register.
