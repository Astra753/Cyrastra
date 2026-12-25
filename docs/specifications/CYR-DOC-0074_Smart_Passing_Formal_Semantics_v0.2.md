<!-- CYR-DOC-0074 | v0.2 | New edition; original v0.1 owner-declared lost -->

# Cyrastra Smart Passing Formal Semantics Specification v0.2

- **Canonical ID:** CYR-DOC-0074
- **Legacy ID:** 85371
- **Version:** 0.2
- **Lifecycle:** Draft / Proposed
- **Source status:** Original v0.1 — Lost — Owner Declared. This v0.2 is a new edition, not a recovered or reconstructed copy.
- **Provenance:** Authored 2026-12-19 from the surviving master archive v1.2 (§§5, 32.10, 34, 36 and 38 as available in the consolidated document), the registry/source-verification summaries, and current contracts CYR-DOC-0083, 0090, 0092, 0093, 0094, 0095 and 0096. The independent original v0.1 text is unavailable.
- **Related specifications:** CYR-DOC-0027 Ownership & Lifetime; CYR-DOC-0026 Control Flow & Execution; CYR-DOC-0043 Runtime ABI; CYR-DOC-0050 Memory Model & Pointer Provenance; CYR-DOC-0051 Unsafe Code & Safety Contracts; CYR-DOC-0075 Calling Convention & Function ABI; CYR-DOC-0076 Type Layout & Data Representation; CYR-DOC-0083 Place Model & Borrow Checking IR Contract; CYR-DOC-0087 Frontend Pipeline Conformance & Verification; CYR-DOC-0088 Frontend–IR Boundary & Lowering; CYR-DOC-0090 IR Memory/Pointer Semantics; CYR-DOC-0092 IR Optimization Framework & Pass Manager; CYR-DOC-0093 IR Alias Analysis & Memory Dependence; CYR-DOC-0094 IR Type System & Layout; CYR-DOC-0095 IR Calling Convention & Function ABI; CYR-DOC-0096 Instruction Selection & Machine Code Generation.
- **Last updated:** 2026-12-19

> **Status notice:** This document proposes the semantic and validation contract for Smart Passing. The architecture of Smart Passing as a separate internal system package is accepted at project level. A separate package codebase, executable implementation, stable API, compiler validator, or conformance suite is not established by available evidence. This specification does not claim implementation.

## 1. Purpose

Smart Passing separates the language-level meaning of passing a value from the physical representation used to implement that operation.

**Semantic Passing** is determined by the language and compiler semantic analyses. **Physical Passing** is a constrained implementation choice made after the semantic operation is known. Smart Passing may propose a physical strategy, but it cannot change the logical function signature, ownership, Copy/Move/Borrow behavior, lifetime, aliasing permissions, initialization state, observable Drop behavior, or evaluation semantics.

The central correctness condition is:

> For every accepted physical plan, executing the plan must be observationally equivalent to executing the already-established semantic passing operation, under the language's approved observable-behavior model and the selected target ABI.

This specification defines the authority boundary, evidence requirements, conceptual plan model, candidate strategy classes, validation, fallback, invalidation, and conformance obligations. It intentionally leaves unresolved language semantics and target-specific choices Open.

## 2. Scope and non-goals

### 2.1 In scope

- Semantic Passing versus Physical Passing.
- Authority boundaries between language semantics, Smart Passing, compiler validation, ABI, optimizer, and backend.
- Inputs and evidence required to propose a physical strategy.
- Conceptual Physical Passing Plan and its provenance.
- Candidate physical strategies and legality constraints.
- Semantic preservation, including Copy/Move/Drop and lifetime.
- Escape-analysis and alias/provenance evidence constraints.
- Plan validation, rejection, fallback, and invalidation.
- ABI/layout/backend integration.
- FFI, async, panic/unwind, cancellation, and cleanup boundaries.
- Testing, diagnostics, and readiness criteria.

### 2.2 Non-goals

This document does not redefine the ownership model, Copy trait, Move semantics, borrowing, lifetime inference, Place overlap, pointer provenance, unsafe contracts, type layout, target ABI, IR instruction set, optimizer semantics, LLVM behavior, runtime lifecycle, or FFI ownership policy.

It does not select a concrete register allocator, stack-frame layout, platform ABI, aggregate classification algorithm, cache format, package API, or machine-specific strategy priority.

## 3. Terminology

- **Semantic Passing:** the language-level operation already selected by type checking, ownership analysis, call resolution, and other authoritative semantic stages.
- **Physical Passing:** the concrete carrier/placement strategy used to implement a semantic operation at a call boundary or other defined transfer boundary.
- **Logical value:** the value and identity/ownership contract described by the language and logical IR.
- **Physical carrier:** a register value, stack location, address-based carrier, temporary, or target-defined component used to transport or materialize a logical value.
- **Physical Passing Plan (PPP):** a proposed, evidence-backed description of how a semantic operation will be physically implemented.
- **Plan validator:** compiler-owned validation that decides whether a proposed plan satisfies semantic, IR, ABI, target, and backend constraints.
- **Evidence:** a fact from an authoritative producer, with subject, scope, revision, assumptions, and validity dependencies.
- **Fallback:** an alternative physical strategy selected when a preferred strategy is unavailable or invalid, provided the alternative independently satisfies all contracts.
- **Observable behavior:** behavior that the language specification defines as externally or semantically observable, including relevant effects, identity, lifetime, Drop, ordering, and FFI interactions.

## 4. Normative authority boundaries

| Concern | Authority | Smart Passing may |
|---|---|---|
| Logical parameter/result mode and value semantics | Language semantics and semantic analysis | Consume the resolved mode; never rewrite it |
| Copy, Move, Borrow, lifetime, initialization, Drop | Ownership/type/Place contracts, including CYR-DOC-0083 and source-level owners | Preserve and validate supplied facts |
| Place identity and projection overlap | CYR-DOC-0083 | Consume validated Place facts |
| Pointer provenance and access validity | CYR-DOC-0090 and source memory/unsafe owners | Consume valid evidence; never invent it |
| Alias and Mod/Ref conclusions | CYR-DOC-0093 | Consume scoped, valid results |
| Type identity and layout | CYR-DOC-0094 / CYR-DOC-0076 | Query target-contextual layout |
| Logical call signature and physical ABI legality | CYR-DOC-0095 / CYR-DOC-0075 | Propose only within ABI-permitted space |
| Plan acceptance | Compiler-owned validator | Supply a proposal and evidence |
| Analysis validity/preservation | CYR-DOC-0092 | Declare dependencies; obey invalidation |
| Target legalization and machine emission | CYR-DOC-0096 | Supply a validated plan; cannot bypass legalization |
| Source provenance and diagnostics | Frontend/IR provenance contracts | Preserve origin links |

No lower-level physical component may override a higher-level semantic authority. A Smart Passing result is a proposal, not proof that its own assumptions are valid.

## 5. Semantic Passing model

Semantic Passing must be resolved before physical strategy selection. It identifies the logical operation and its obligations. At minimum, the semantic record must be able to distinguish the following conceptual cases, without prescribing final source syntax or a complete enum:

- **Borrowed access:** access is granted under a validated borrow/lifetime contract; no ownership transfer is implied.
- **Mutable borrowed access:** access is exclusive within the scope defined by the borrow contract; physical indirection does not weaken exclusivity.
- **Owned transfer / Move:** ownership and the associated cleanup obligation transfer according to the source language rules.
- **Copy operation:** a new logical value is produced under the Copy contract. Whether a physical copy can be elided is a separate question and remains constrained by observable semantics.
- **Shared or managed handle:** the logical handle/reference-counting/GC contract remains intact; moving or copying a handle is not automatically equivalent to cloning or transferring the referent.
- **Return/result transfer:** initialization, ownership, lifetime, and Drop of the logical result remain governed by the source-level contract.
- **Unsafe/raw-pointer transfer:** access authority, provenance, lifetime, and unsafe preconditions remain explicit; physical transport does not validate them.

This list is a conceptual classification for the boundary, not a final exhaustive language-level passing-mode taxonomy. The exact mode set and relationships must be reconciled with CYR-DOC-0027, 0025, 0050, 0051, 0075, and 0076.

A semantic operation must carry enough information to identify its logical source/destination, type, mode, relevant Place/ownership facts, and call/result context. An unresolved or erroneous semantic mode is not eligible for normal plan selection.

## 6. Physical strategy classes

The following are candidate classes, not an approved ranking or guarantee that every target supports them:

1. **Direct register/value passing:** one or more physical values carry the logical value.
2. **Stack-based passing:** a physical stack location carries or stages the value under the ABI contract.
3. **Indirect/address-based passing:** an address or pointer-like carrier designates storage for the logical value.
4. **Temporary materialization:** a temporary is created where required by evaluation, lifetime, ABI, alignment, or backend constraints.
5. **Direct construction into destination storage:** construction is performed in the final permitted storage when the language, IR, lifetime, and ABI contracts allow it.
6. **Representation splitting/coercion:** one logical value is represented by multiple physical components or an ABI-defined coercion.
7. **Copy/Move elision:** an otherwise distinct intermediate physical operation is omitted only when the logical semantics and observable-behavior model permit it.

The exact strategy vocabulary, combinations, and target capability model remain Open. The existence of a physical strategy does not establish that it is legal for a particular semantic operation.

## 7. Semantic preservation invariants

Every accepted plan must preserve all applicable invariants below.

### 7.1 Ownership and value semantics

- A Borrow must not become an ownership transfer.
- An ownership transfer must not silently become a Borrow.
- Physical copying must not silently create an additional logical Copy operation.
- Physical indirection must not be interpreted as a source-level Borrow.
- Physical direct passing must not be interpreted as a source-level Copy.
- A moved-from source must not regain logical usability because bytes remain in a register or temporary.
- A physical duplicate of a representation must not create duplicate ownership or cleanup responsibility.

### 7.2 Lifetime and storage

- A plan must not extend a source lifetime or shorten a required destination lifetime.
- A temporary must remain alive for every use required by the semantic and call contract, and no longer than permitted by the owning lifetime rules.
- Address-based passing must not create a dangling address or escape a local beyond its valid lifetime.
- Storage reuse is legal only when memory-object identity, provenance, aliasing, initialization, and Drop obligations remain valid.
- A plan must respect pinning/address-stability obligations where those contracts apply.

### 7.3 Drop and cleanup

- Every initialized owned value retains exactly the required active Drop obligation.
- Move transfers the obligation according to the ownership contract; the source must not also destroy the transferred value.
- Elision must not remove an observable Drop or cause a Drop to execute more or fewer times than allowed.
- Partial initialization and partially moved aggregates must retain field-sensitive cleanup facts.
- Normal return, error propagation, panic/unwind, and async cancellation cleanup must remain valid.

### 7.4 Evaluation and effects

- Evaluation order and side-effect order remain unchanged.
- Calls, volatile/atomic effects, synchronization, exceptions, panic, cancellation, and externally visible operations cannot be removed, duplicated, or reordered unless another owning specification explicitly proves the transformation legal.
- A physical plan cannot change aliasing permissions or introduce a new legal access path.

### 7.5 Identity and representation

- Logical type identity and source provenance remain traceable through physical components.
- Padding bytes, unspecified representation details, and unused physical components are not treated as logical value data.
- Any split/coerced representation must be reconstructible as the required logical value under the target ABI contract.

## 8. Copy Elision and Move Elision

Copy Elision and Move Elision are not blanket permissions to remove semantic operations.

### 8.1 Copy Elision

A physical copy may be omitted only if all of the following are established by the relevant language and IR contracts:

- the logical Copy contract is preserved;
- the source remains usable exactly as required;
- no observable copy effect, identity change, instrumentation, volatile access, or other specified behavior is removed;
- the destination receives a value equivalent under the language's value/identity model;
- initialization and Drop obligations remain correct;
- aliasing and mutation behavior are unchanged;
- the target ABI and representation constraints are satisfied.

Whether Cyrastra's Copy operation is always unobservable, whether user-defined Copy behavior exists, and which contexts permit elision remain Open. Until these are resolved, a plan must not assume that Copy is freely elidable.

### 8.2 Move Elision

Move Elision may remove an intermediate physical transfer only if the logical ownership transfer, moved-from state, initialization state, destination identity requirements, and Drop obligation transfer remain exactly as required.

A compiler must not use a physical move-elision optimization to make a logically moved-from place accessible again.

### 8.3 Construction into destination storage

Direct construction is permitted only where the frontend/IR has established the destination and evaluation contract, the destination storage is valid, and cleanup for partial construction is correct. The plan must not change observable evaluation order or constructor/initializer effects.

## 9. Evidence requirements

A physical plan may rely only on evidence supplied by authoritative producers. Each fact used must identify its subject and validity scope.

| Evidence class | Producer/owner | Minimum use constraint |
|---|---|---|
| Semantic mode, type, logical signature | Type/semantic analysis and logical IR | Must refer to the exact operation and revision |
| Place, initialization, Move/Borrow/Drop | CYR-DOC-0083 and source ownership rules | Must cover the relevant CFG paths and program point |
| Pointer provenance/access validity | CYR-DOC-0090 and memory model | Unknown provenance cannot justify a stronger access/escape claim |
| Alias/Mod-Ref | CYR-DOC-0093 | NoAlias must be proven for the exact query scope |
| Layout | CYR-DOC-0094 / source type layout | Must match target and layout environment |
| ABI classification | CYR-DOC-0095 / target ABI profile | Must match caller, callee, target, and ABI identity |
| Backend capability/legalization | CYR-DOC-0096 | Must be supported by selected target/backend |
| CFG, effects, call and escape facts | CFG/effect/ownership analysis owners | Must include relevant calls, paths, and suspension/exception behavior |

Missing, stale, failed, conditional, or unknown evidence must never be treated as a positive proof. The plan validator may request recomputation, reject the plan, or choose a separately validated conservative strategy.

Smart Passing cannot manufacture a NoAlias result, pointer provenance, non-escape guarantee, ownership permission, lifetime extension, or ABI fact.

## 10. Escape analysis

Escape analysis may contribute evidence about whether a value, reference, address, or storage object can outlive a local scope or become observable outside a defined region. It is not itself an ownership or provenance authority.

An escape result must state:
- the subject (value, address, object, capture, or storage);
- the scope (function, call, region, task, thread, or module boundary);
- the program/IR revision and relevant CFG/call context;
- the assumptions about callees, callbacks, FFI, reflection, unsafe code, and external visibility;
- whether the result is proven, conditional, unknown, or invalidated;
- the dependencies that must trigger recomputation.

Unknown or externally visible behavior is conservative. An unproven non-escape result cannot justify stack allocation, lifetime shortening, storage reuse, or omission of required materialization. A local proof cannot be generalized to callbacks, FFI, async tasks, or another function without an explicit contract.

## 11. Physical Passing Plan — conceptual contract

The Physical Passing Plan (PPP) is a conceptual compiler artifact. This specification does not approve a serialized schema, package API, or exact field names.

A plan should identify, at minimum:

- stable plan identity and schema/version;
- source semantic operation identity and provenance;
- logical type and logical function signature/parameter/result identity;
- Semantic Passing mode supplied by the owning analysis;
- selected physical strategy and any component mapping;
- source and destination storage/carrier descriptions;
- temporary/materialization requirements;
- evidence references and their producers;
- target triple, ABI identity/version, layout environment, and backend capability context;
- IR revision and dependency fingerprint;
- required cleanup/Drop/initialization obligations;
- validation status, rejection reasons, and fallback relationship.

A plan must be scoped to the exact compilation snapshot and target context for which it was validated. A plan must not be reused across incompatible logical signatures, target ABIs, layout environments, IR revisions, or invalidated evidence dependencies.

The plan records a decision and its proof dependencies; it does not become an authority for the underlying semantic facts.

## 12. Validation authority and pipeline placement

### 12.1 Proposed pipeline boundary

The following is a logical ordering proposal; exact pass placement and package API remain Open:

1. Resolve types, overloads, and logical call signatures.
2. Complete required control-flow and ownership/borrow/initialization/Drop analysis.
3. Establish Place, pointer/provenance, alias, effect, and escape facts required by the candidate strategy.
4. Obtain target layout and ABI classification constraints.
5. Smart Passing proposes a Physical Passing Plan.
6. Compiler-owned validation checks semantic invariants, evidence validity, ABI legality, target support, and cleanup obligations.
7. The plan is accepted, rejected, or replaced by an independently validated fallback.
8. Lowering/optimization/backend consume only plans compatible with their current IR and target revisions; transformations must preserve or invalidate the plan as required.

This order does not require every analysis to run as one linear pass. It requires the evidence to be valid and available at the point of validation.

### 12.2 Compiler validator

The compiler is the final authority for plan acceptance. It must independently verify, or delegate to authoritative verifiers, at least:

- semantic operation identity and mode;
- ownership, borrow, initialization, and Drop obligations;
- source/destination lifetime and storage validity;
- provenance and alias evidence;
- type/layout compatibility;
- logical signature and target ABI constraints;
- backend support/legalization;
- snapshot/revision and dependency validity;
- required fallback and cleanup behavior.

A package-generated “valid” flag is not sufficient. The compiler must not accept a plan solely because Smart Passing produced it.

### 12.3 Failure behavior

The validator must distinguish malformed plan, missing evidence, stale plan, semantic violation, ABI incompatibility, unsupported target strategy, backend legalization failure, and internal validator failure. A rejected plan must not be silently treated as accepted.

## 13. ABI, layout, and backend constraints

- The logical function signature remains the source/IR semantic contract.
- ABI lowering derives a physical signature from the logical signature and target ABI context.
- Smart Passing may choose only within the ABI-legal classification space.
- Register, stack, indirect, split, or coerced representation must match the target ABI profile.
- Hidden ABI parameters remain physical details and must not become source-visible parameters.
- Indirect result storage must preserve initialization, lifetime, and Drop contracts.
- Layout results must be tied to the correct target/layout environment.
- Backend legalization may reject a preferred strategy; it cannot change language semantics to make it legal.
- LLVM is a selected first backend, not the owner of Cyrastra's logical semantics or Smart Passing correctness.

The exact target profiles, classification algorithms, register/stack preferences, and LLVM mapping remain Open and belong to the relevant ABI/backend specifications.

## 14. Plan preservation and invalidation

A validated plan remains usable only while all semantic, IR, evidence, and target dependencies remain valid.

At minimum, invalidate or revalidate a plan when a transformation changes:
- logical operation, type, signature, or Semantic Passing mode;
- source/destination Place, initialization, Move/Borrow/Drop, or cleanup facts;
- pointer derivation, provenance, object identity, access extent, or lifetime;
- alias/Mod-Ref, escape, capture, call target, or effect summaries;
- CFG edges, dominance, suspension, exceptional paths, or evaluation order relevant to the plan;
- type layout, representation attributes, target data layout, ABI profile, or calling-convention identity;
- target features, backend capability, legalization assumptions, or plan schema;
- any dependency fingerprint used to validate the plan.

A pass may preserve a plan only when its mutation contract proves that all relevant dependencies and semantics remain valid. Keeping an SSA value ID or instruction position unchanged is not sufficient. If preservation cannot be proved, invalidate and recompute.

## 15. FFI, async, exceptions, and concurrency boundaries

### 15.1 FFI

Foreign calls require an explicit external ABI and FFI ownership/lifetime contract. Native Cyrastra semantics are not automatically compatible with C or another foreign ABI. Callback retention, allocator ownership, pointer lifetime, foreign aliasing, and unwind behavior are owned by FFI/unsafe/runtime specifications. Smart Passing must not infer them.

### 15.2 Async and suspension

A value retained across suspension may become part of an async state object or task frame under the async/runtime contract. A plan must preserve borrow/lifetime, pinning/address-stability, Send/Sync, cancellation, and Drop obligations. A stack-only strategy is not valid merely because the value is local before suspension.

### 15.3 Panic, unwind, and cancellation

A strategy must preserve cleanup obligations on every supported exit path. Whether panic unwinds or aborts, how cancellation reaches safe points, and how async state is destroyed are defined by runtime/ownership contracts, not by Smart Passing.

### 15.4 Concurrency and atomics

Physical placement cannot weaken synchronization, atomic ordering, thread-safety, or aliasing requirements. A strategy that changes storage visibility or lifetime across threads requires the relevant concurrency and memory-model evidence.

## 16. Diagnostics and observability

The implementation should provide structured diagnostic identities for at least these failure classes; final codes and wording are Open:

- semantic operation unresolved or invalid;
- ownership/borrow/Drop preservation failure;
- missing or stale evidence;
- unsupported or invalid escape assumption;
- provenance or alias proof insufficient;
- layout or ABI incompatibility;
- backend strategy unsupported or legalization rejected;
- stale/incompatible Physical Passing Plan;
- no valid fallback available;
- internal plan validator failure.

Diagnostics should identify the logical operation, source provenance, rejected strategy, failed constraint, evidence dependency, and relevant target/ABI context. User-facing messages must not expose unstable internal object identifiers as the only explanation.

## 17. Conformance and testing requirements

Tests must be derived from authoritative semantic and ABI specifications. A fixture cannot resolve an Open language rule by itself.

Required test families:

1. **Semantic mode preservation:** Borrow remains Borrow; Move remains Move; Copy remains Copy under the accepted observable-behavior contract.
2. **Drop correctness:** no lost, duplicated, or wrongly timed Drop obligations across direct, indirect, temporary, elided, and fallback strategies.
3. **Initialization:** partial construction, partial moves, and destination initialization remain valid.
4. **Lifetime/escape:** stack/temporary strategies are rejected when lifetime or escape proof is insufficient.
5. **Alias/provenance:** Unknown or stale evidence cannot justify NoAlias, storage reuse, or non-escape.
6. **ABI/layout:** candidate plans are checked against logical signature, target ABI, aggregate classification, and layout environment.
7. **Fallback:** rejection of a preferred strategy selects only a separately validated legal alternative.
8. **Invalidation:** changes to IR, CFG, alias, provenance, layout, ABI, or target facts invalidate affected plans.
9. **FFI/async/exception:** retained pointers, callbacks, suspension, cancellation, panic/unwind, and cleanup obey their owning contracts.
10. **Differential equivalence:** where an independent reference model exists, compare observable behavior across physical strategies for a bounded supported subset.
11. **Determinism:** equivalent snapshots and target contexts produce equivalent plans or explicitly equivalent legal choices; unstable nondeterminism must not affect program semantics.
12. **Negative tests:** malformed, stale, incomplete, semantically invalid, ABI-invalid, and unsupported plans are rejected with attributable diagnostics.

CYR-DOC-0087 owns frontend conformance infrastructure. CYR-DOC-0092 owns optimizer pass validity. This document defines Smart Passing-specific obligations, not a separate general test framework.

## 18. Open decisions

All decisions below remain Open unless explicitly marked Proposed; none are silently accepted by this draft.

- **SP-001:** Exact Semantic Passing mode taxonomy and canonical representation.
- **SP-002:** Whether Copy is always semantically unobservable, and the precise Copy Elision legality model.
- **SP-003:** Move Elision rules and source moved-from observability.
- **SP-004:** Whether Copy may be user-defined and whether such behavior is observable.
- **SP-005:** Logical value identity and address identity guarantees for value types.
- **SP-006:** Formal observable-behavior/equivalence model used by physical transformations.
- **SP-007:** Complete candidate strategy vocabulary and permitted combinations.
- **SP-008:** Physical Passing Plan schema, serialization, identity, and versioning.
- **SP-009:** Smart Passing package API and compiler/package boundary.
- **SP-010:** Exact pipeline placement and whether selection is per call, per value, or per compilation unit.
- **SP-011:** Evidence reference format and cross-analysis query protocol.
- **SP-012:** Escape-analysis algorithm, interprocedural summaries, and external-call assumptions.
- **SP-013:** Handling of unknown/conditional evidence and whether a conservative fallback is mandatory.
- **SP-014:** Compiler validator interface, verifier stages, and failure taxonomy.
- **SP-015:** Plan preservation/invalidation protocol with CYR-DOC-0092.
- **SP-016:** Interaction with partial moves, custom Drop, and field-sensitive initialization.
- **SP-017:** Temporary lifetime and direct-construction contract.
- **SP-018:** Stack allocation, storage reuse, and object-identity constraints.
- **SP-019:** ZST, dynamically sized, fat-pointer, and aggregate physical strategies.
- **SP-020:** Target ABI profiles and aggregate classification ownership.
- **SP-021:** LLVM-specific mapping and capability query boundary.
- **SP-022:** FFI and callback strategy constraints with source FFI specifications.
- **SP-023:** Async state, suspension, pinning, and cancellation interactions.
- **SP-024:** Panic/unwind/abort cleanup requirements for each supported target/runtime.
- **SP-025:** Atomic, volatile, synchronization, and cross-thread storage constraints.
- **SP-026:** Diagnostic IDs, compatibility policy, and explanation format.
- **SP-027:** Conformance matrix, reference model, and differential test subset.
- **SP-028:** Determinism and reproducibility guarantees for plan selection.
- **SP-029:** Performance-cost model and strategy-selection policy; optimization must not weaken correctness.
- **SP-030:** Version compatibility and cache-key requirements for persisted/reused plans.
- **SP-031:** Whether Smart Passing may optimize non-call transfer boundaries (returns, aggregates, closure/task captures).
- **SP-032:** Final approval criteria and which decisions require source-language specification updates.

## 19. Cross-specification review — 2026-12-19

### 19.1 Evidence reviewed

- Master archive v1.2 summary: language overview §5; Ownership & Lifetime Resolution Phase 1 §32.10; Phase 2 §34; Core Semantics Integration Audit §36; and surviving Smart Passing/ABI integration summaries.
- CYR-DOC-0083 v0.2 — Place Model & Borrow Checking IR Contract.
- CYR-DOC-0090 v0.2 — IR Memory, Addressing & Pointer Semantics.
- CYR-DOC-0092 v0.2 — IR Optimization Framework & Pass Manager.
- CYR-DOC-0093 v0.2 — IR Alias Analysis & Memory Dependence.
- CYR-DOC-0094 v0.2 — IR Type System & Layout Semantics.
- CYR-DOC-0095 v0.2 — IR Calling Convention & Function ABI.
- CYR-DOC-0096 v0.2 — IR Instruction Selection & Machine Code Generation.
- CYR-DOC-0087 v0.2 — Frontend Pipeline Conformance & Verification.

### 19.2 Findings

- **CF-0074-01 — Semantic/physical boundary:** consistent with archive §5, §32.10 and §36.2. Semantic mode precedes physical plan selection.
- **CF-0074-02 — Ownership and Drop:** consistent with CYR-DOC-0083; Smart Passing consumes validated Place/ownership facts and cannot create permissions or cleanup obligations.
- **CF-0074-03 — Pointer provenance:** consistent with CYR-DOC-0090; unknown provenance cannot justify stronger access, escape, or storage-reuse assumptions.
- **CF-0074-04 — Alias evidence:** consistent with CYR-DOC-0093; Unknown/MayAlias remain conservative and NoAlias requires scoped proof.
- **CF-0074-05 — Optimizer lifecycle:** consistent with CYR-DOC-0092; plan preservation requires valid dependencies and conservative invalidation.
- **CF-0074-06 — Type/layout:** consistent with CYR-DOC-0094; logical type identity remains distinct from target-dependent representation.
- **CF-0074-07 — ABI:** consistent with CYR-DOC-0095; Smart Passing cannot choose outside the ABI-legal space or rewrite the logical signature.
- **CF-0074-08 — Backend:** consistent with CYR-DOC-0096; target legalization/backend capability can reject a plan but cannot redefine language semantics.
- **CF-0074-09 — Conformance:** consistent with CYR-DOC-0087; tests must assert frontend/Smart Passing contracts and do not imply an implemented harness.

**Result:** no direct contradiction was identified in the available material. This is provisional consistency, not a complete compatibility proof. The original source-level ownership, memory, unsafe, layout, ABI, and runtime specifications remain Unverified in the source registry; their summaries contain Proposed/Open rules.

### 19.3 Gaps and dependencies

- **GAP-0074-01:** CYR-DOC-0027 v0.1 is Unverified. Copy/Move/Drop and lifetime rules must be reconciled against the complete authoritative source before SP-002…SP-006 are closed.
- **GAP-0074-02:** CYR-DOC-0050 and 0051 v0.1 are Unverified. Pointer provenance, unsafe, external memory, and escape assumptions require source reconciliation.
- **GAP-0074-03:** CYR-DOC-0075 and 0076 v0.1 are Unverified. Source ABI and layout requirements must be reconciled with IR contracts and concrete target profiles.
- **GAP-0074-04:** CYR-DOC-0043 Runtime ABI v0.1 is Unverified. Drop Glue, panic/unwind, async, and runtime helper boundaries remain incomplete.
- **GAP-0074-05:** CYR-DOC-0092/0093/0095/0096 define conceptual receiver contracts but their APIs, schemas, target profiles, and implementation details remain Open.
- **GAP-0074-06:** Accepted separate-package architecture does not establish an existing codebase or executable package.
- **GAP-0074-07:** The exact observable behavior of Copy and Move, including user-defined effects and identity, is not fully settled by the available source summaries.
- **GAP-0074-08:** No Physical Passing Plan schema, compiler validator, executable corpus, or passing tests are established.

## 20. Readiness criteria

Ready for owner review when:
- source-level ownership/Copy/Move/Drop rules are reconciled and their unresolved decisions explicitly retained;
- memory/provenance/unsafe/alias evidence authorities and validity scopes are reconciled;
- source type layout and ABI contracts are reconciled with IR receiver specifications;
- the Smart Passing package/API and compiler validator boundary are explicitly decided;
- PPP schema, strategy legality, fallback, and invalidation contracts are specified;
- conformance cases trace to authoritative semantic rules and a defined observable-behavior model.

Smart Passing may be called implemented only when a package implementation, compiler validator, plan lifecycle, integration, and reproducible conformance results exist. Document completion alone is insufficient.

## 21. Changelog and recovery record

### v0.2 — 2026-12-19

- Created a new edition because original v0.1 is Lost — Owner Declared.
- Formalized Semantic Passing versus Physical Passing and the authority boundary.
- Defined semantic-preservation invariants, Copy/Move Elision constraints, evidence requirements, escape-analysis boundaries, conceptual Physical Passing Plan, compiler validation, ABI/layout/backend integration, invalidation, and conformance obligations.
- Added SP-001…SP-032 as Open decisions.
- Added provisional cross-specification findings and source-verification gaps.
- No package implementation, compiler validator, executable conformance corpus, or passing tests are claimed.


## 22. Bounded P1-01 Int64 identity-plan proposal — 2026-12-22

See `Cyrastra_Gate_B_Smart_Passing_Minimal_Int64_Contract_Proposal_2026-12-22.md`. This is a conditional application proposal, not an amendment that closes SP decisions. It requires explicit approval of the source type's plain by-value/no-Drop/no-reference semantics and authoritative evidence for the exact call/snapshot. The candidate `DirectValueIdentity` plan introduces no address, temporary, copy, move, borrow, split, coercion or storage reuse. It does not assign physical registers/stack slots; the ABI classifier owns those facts independently.

The proposal distinguishes the package's untrusted plan proposal from compiler-owned validation/acceptance, specifies evidence scope and invalidation, and fails closed on unknown/stale facts. A direct ABI-only fallback is not implicitly authorized. Initial result/return transfer scope remains open under SP-031; the conservative candidate is argument-only. SP-008/009/010/011/013/014/015/020/031 remain Open.


## 23. Bounded ICP-1 ABI-only route decision — 2026-12-25

For the exact ICP-1 Int64 by-value call/result profile, CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 explicitly selects ABI-only classification. No PPP is required or produced because the profile presents no additional physical strategy choice after source/logical semantics and ABI classification are fixed. The ABI classifier remains mandatory; ABI-only is not an implicit fallback from a rejected PPP.

The accepted Smart Passing package architecture remains intact. The package remains a separate internal system package shipped with the compiler and is reserved for future profiles/operations with genuine physical strategy choices. This bounded decision does not close SP-001…SP-032 globally, does not approve a package API or PPP schema, and does not close SP-031 non-call transfer scope.
