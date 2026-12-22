# Cyrastra — Specification Recovery & Reconstruction Plan

**Version:** 1.0  
**Status:** Active working plan  
**Date:** 2026-12-19  
**Scope:** Replacement and consolidation work for unavailable specifications and archive-derived standalone documents.

## 1. Purpose

This plan converts the project-wide source audit into an ordered specification recovery programme. It distinguishes:
- unavailable originals that the owner declared lost;
- complete draft text preserved only inside the master archive;
- summaries that are evidence but insufficient for a complete specification;
- existing documents whose responsibilities overlap and must be reconciled before new normative contracts are written.

This plan does not itself approve any language or compiler design decision.

## 2. Source disposition

### 2.1 Owner-declared lost originals

| Source | Status | Required treatment |
|---|---|---|
| CYR-DOC-0074 v0.1 — Smart Passing Formal Semantics | Lost — Owner Declared | Create a new v0.2; explicitly state it is not a recovered v0.1 |
| CYR-DOC-0083–0096 | Lost — Owner Declared | Create new editions or merge narrowly scoped responsibilities after overlap analysis |
| Self-Hosting & Compiler Bootstrap v0.1 | Lost — Owner Declared; summary survives | Create a new edition from summary plus current architecture; open questions remain open |
| Async I/O & Event Loop v0.1 | Lost — Owner Declared; summary survives | Create a new edition from summary plus current architecture; open questions remain open |
| Historical DOCX snapshots v0.1–v1.1 | Unavailable for this audit | Do not reconstruct historical exports; generate future snapshots from canonical repository sources |

### 2.2 Archive-derived specifications

The following full Draft / Proposed sections survived in master archive v1.2 and have been extracted without substantive rewriting:
- CYR-DOC-0102 — Generic Constraints & Where Clauses, archive §16.
- CYR-DOC-0103 — Generic Associated Types, archive §22.
- CYR-DOC-0104 — Generic Functions & Monomorphization, archive §24.

Their source status is Partial — archive text available. Independent original WritingBlock/file provenance is not confirmed. They remain Draft / Proposed.

## 3. Reconstruction order

The order below follows semantic and compiler-pipeline dependencies, not the numerical order of the old registry.

### Wave A — Core semantic and IR contracts (P0)

1. **CYR-DOC-0083 — Place Model & Borrow Checking IR Contract.** New edition v0.2 created from surviving archive summaries on 2026-12-19; original v0.1 remains Lost — Owner Declared. v0.2 defines the working Place/Projection, Move Path, Borrow Fact, Drop Obligation, CFG and ownership-checked IR contract. Review and decision closure remain required.
2. **CYR-DOC-0084 — Typed AST & Frontend IR.** Define typed frontend representation, identity, source locations, type/ownership annotations, and invariants.
3. **CYR-DOC-0088 — Frontend–IR Boundary & Lowering Contract.** Define what semantic facts must survive lowering and what may be recomputed.
4. **CYR-DOC-0089 — IR Core Instruction Set & Value Model.** Define values, instructions, blocks, terminators, effects, and verifier obligations.
5. **CYR-DOC-0090 — IR Memory, Addressing & Pointer Semantics.** Define memory operations, addresses, pointer provenance, aliasing-relevant semantics, and address spaces.
6. **CYR-DOC-0091 — IR CFG & Dominance Analysis.** Define CFG structure, dominance, post-dominance, reachability, and control-flow invariants.
7. **CYR-DOC-0094 — IR Type System & Layout Semantics.** Define IR types, layout representation, alignment, aggregate layout, and target-independent constraints.
8. **CYR-DOC-0095 — IR Calling Convention & Function ABI.** Define the IR-level function ABI contract and its relation to language ABI and target lowering.

**Exit gate:** each contract has explicit invariants, ownership of facts, verifier requirements, and links to the existing language/ABI specifications. No codegen or Smart Passing plan may assume unresolved semantics.

### Wave B — Analysis, frontend orchestration, and verification (P0/P1)

9. **CYR-DOC-0093 — IR Alias Analysis & Memory Dependence.** Define alias evidence, memory dependencies, validity scope, and invalidation.
10. **CYR-DOC-0092 — IR Optimization Framework & Pass Manager.** Define pass contracts, analysis preservation/invalidation, deterministic pipelines, and semantic-preservation requirements.
11. **CYR-DOC-0085 — Frontend Pass Manager & Semantic Pipeline.** Define phase ordering, analysis dependencies, diagnostics, and invalidation.
12. **CYR-DOC-0086 — Compiler Context & Compilation Session.** Define compilation-unit/session identity, shared state, concurrency boundaries, and multi-project isolation.
13. **CYR-DOC-0087 — Frontend Pipeline Conformance & Verification.** Define test fixtures and phase-level conformance criteria.

**Exit gate:** every analysis has an explicit producer, consumer, validity scope, and invalidation rule. Transformations cannot silently preserve stale facts.

### Wave C — Code generation and target integration (P0)

14. **CYR-DOC-0096 — IR Instruction Selection & Machine Code Generation.** Define target-independent selection input, target-specific legalization boundary, and codegen validation.

**Exit gate:** the IR contract is stable enough for LLVM lowering; target-specific facts do not leak into backend-independent IR.

### Wave D — Smart Passing v0.2 (P0, cross-cutting)

15. **CYR-DOC-0074 v0.2 — Smart Passing Formal Semantics.** Create a new edition, not a reconstruction. Define Semantic Passing vs Physical Passing, semantic invariants, input evidence, Physical Passing Plan, validation authority, plan preservation/invalidation, fallback legality, ABI/layout constraints, and failure model.

Smart Passing must be reconciled with CYR-DOC-0083, 0090, 0092, 0093, 0094, 0095 and 0096, plus existing Ownership/Lifetime, Type Layout, Calling Convention, and Cyrastra IR specifications.

**Exit gate:** the compiler remains the authority for language semantics; Smart Passing may select only physically legal strategies; compiler validation rejects plans that violate semantic contracts.

### Wave E — Runtime architecture summaries (P1)

16. **Self-Hosting & Compiler Bootstrap — new edition.** Define Stage 0/1/2, bootstrap trust, reproducibility, compiler versioning, and conformance gates. Do not select the Stage 0 implementation language without a separate decision.
17. **Async I/O & Event Loop — new edition.** Define Event Loop vs Scheduler, readiness/completion abstraction, Task integration, cancellation, cleanup, blocking I/O, fairness, and platform backend contracts.

These documents depend on the accepted compiler/runtime architecture and must not invent unresolved cancellation, pinning, scheduler, or shutdown semantics.

## 4. Existing-document overlap review

Before accepting replacements, establish the authority boundary for these groups:

| New/replacement scope | Existing related records | Required distinction |
|---|---|---|
| Place/Borrow IR | CYR-DOC-0027, 0050, 0074 | Language ownership semantics vs IR place representation vs physical passing |
| Typed AST / Frontend IR | CYR-DOC-0002, 0003, 0004 | Parser AST vs semantically typed frontend representation vs core IR |
| IR core / memory / CFG | CYR-DOC-0004 | Core instruction semantics vs memory model vs control-flow invariants |
| IR layout / ABI | CYR-DOC-0075, 0076, 0043 | Language type layout vs function ABI vs runtime-internal ABI vs IR-level ABI |
| Alias / optimizer | CYR-DOC-0014 | Alias evidence and memory dependence vs optimization policy and pass legality |
| Linker / startup / loader / module | CYR-DOC-0060, 0061 and CYR-DOC-0097–0101 | Linking vs executable metadata vs process startup vs runtime loading vs source module system/reflection |

No pair is considered a duplicate solely because the titles overlap. Each must define a distinct normative scope and a single authority for every shared contract.

## 5. Document authoring template

Every replacement must include:
1. Canonical ID, title, version, lifecycle and source provenance.
2. Normative scope and explicit non-goals.
3. Terms and data model.
4. Invariants and authority boundaries.
5. Algorithms or state transitions where relevant.
6. Error/failure behavior.
7. Interactions with dependent specifications.
8. Conformance requirements and test cases.
9. Open decisions with stable IDs.
10. Changelog and supersession/recovery note.

A section copied from a summary is not a normative rule unless it is explicitly revalidated and accepted.

## 6. Progress tracking

- [x] Inventory and record owner-declared source loss.
- [x] Extract archive sections 16, 22 and 24 into CYR-DOC-0102–0104.
- [x] Add provenance, registry records, and cross-links.
- [ ] Complete full-original source verification for the 101 historical registry entries; the current 106-record matrix already assigns a source-disposition category to every Canonical ID.
- [ ] Complete overlap/authority map for replacement groups.
- [~] Draft all 17 planned core recovery specifications — drafting denominator complete; owner review, source verification, cross-spec reconciliation, and decision closure remain pending.
- [~] Review Wave B specifications; drafts exist, but owner review, source verification, and cross-spec reconciliation remain pending.
- [~] Review Wave C specification; draft exists, but owner review, source verification, and cross-spec reconciliation remain pending.
- [x] Draft Smart Passing v0.2 (`CYR-DOC-0074`); reconcile its dependency contracts and close SP-001…SP-032 before approval.
- [x] Draft new Self-Hosting (`CYR-DOC-0105 v0.2`) and Async I/O (`CYR-DOC-0106 v0.2`) editions; their original v0.1 sources remain Lost — Owner Declared and all design decisions remain subject to review.
- [ ] Add conformance tests and acceptance decisions.
- [ ] Generate a new master archive/export from canonical repository sources.

## 7. Completion criteria

The recovery programme is not complete until:
- every source has an explicit disposition;
- every new document has a unique Canonical ID and provenance;
- all overlapping specifications have explicit authority boundaries;
- every accepted normative contract has conformance criteria;
- Registry, History, Roadmap, README and the master archive agree;
- repository history contains the complete reviewed change set;
- an independent backup has been configured and verified.


### CYR-DOC-0083 progress record

- [x] Record original v0.1 as Lost — Owner Declared; do not reconstruct it as an original.
- [x] Create new edition v0.2 from surviving §§32, 34 and 36 plus the registry summary.
- [x] Define draft contracts for Place/Projection, overlap, access kinds, Move Paths, Borrow Facts, Drop obligations, CFG and IR boundary.
- [ ] Reconcile all Open decisions PLACE-001…PLACE-020 with Type, Ownership, Control Flow, Pointer Provenance and IR specifications.
- [ ] Review and accept/reject each Proposed rule explicitly.
- [ ] Define executable conformance tests and verifier checks.


### Cross-specification review gate — CYR-DOC-0083

- [x] Compare v0.2 against surviving Ownership & Lifetime Phase 1/2 and Core Semantics Integration Audit evidence.
- [x] Record provisional consistency findings and evidence limitations in CYR-DOC-0083 §18.
- [x] Add PLACE-021…PLACE-025 for Class aliasing, field-sensitive borrow evidence, dereference provenance, partial Move/custom Drop, and IR proof preservation.
- [ ] Obtain/author the dependent Pointer Provenance, Type Layout, CFG and IR contracts before claiming full compatibility.
- [ ] Resolve PLACE-001…PLACE-025 with explicit owner decisions.

## Recovery progress — 2026-12-19: CYR-DOC-0084

**Completed draft:** [CYR-DOC-0084 v0.2 — Typed AST & Frontend IR](specifications/CYR-DOC-0084_Typed_AST_Frontend_IR_v0.2.md).

- Original v0.1 remains `Lost — Owner Declared`; v0.2 is a new edition, not a reconstruction.
- Source basis: surviving registry summary for entry 84 and master-archive integration material in §§36 and 38.
- Defined proposed authority boundaries for AST, Resolved AST, Typed AST, Frontend IR, and Cyrastra IR.
- Added identity/provenance requirements for nodes, symbols, types, transformed nodes, and diagnostics.
- Established that Place identity and ownership facts are referenced from their owning contracts; CYR-DOC-0083 remains the sole Place/borrow authority.
- Recorded TAST-001…TAST-018 as Open decisions.
- Cross-specification result: no direct contradiction found in available material; provisional consistency only.

**Next in Wave A:** CYR-DOC-0088 Frontend–IR Boundary & Lowering Contract, after confirming the receiving IR requirements and preserving the dependency order. CYR-DOC-0085 and CYR-DOC-0087 remain subsequent frontend pass/conformance work; do not treat this draft as proof that the pipeline is implemented.

## Recovery progress — 2026-12-19: CYR-DOC-0088

**Completed draft:** [CYR-DOC-0088 v0.2 — Frontend–IR Boundary & Lowering Contract](specifications/CYR-DOC-0088_Frontend_IR_Boundary_Lowering_Contract_v0.2.md).

- Original v0.1 remains `Lost — Owner Declared`; v0.2 is a new edition, not a reconstruction.
- Source basis: surviving registry summary and master archive §§36 and 38.
- Formalized lowering preconditions, authority boundaries, semantic preservation invariants, construct-level obligations, Smart Passing integration, source provenance, and fact preservation/recomputation/invalidation.
- Recorded the archive's CSI-INV-001…010 as explicit requirements and added LOWER-001…LOWER-018 as Open decisions.
- Cross-specification review against CYR-DOC-0083 v0.2 and CYR-DOC-0084 v0.2 found no direct contradiction in available evidence; provisional consistency only.
- The receiving IR contracts CYR-DOC-0089…0095 and executable conformance strategy remain to be authored.

**Next in Wave A:** CYR-DOC-0089 — IR Core Instruction Set & Value Model. This is the receiving contract required to make the lowering output structurally precise.

## Recovery progress — 2026-12-19: CYR-DOC-0089

**Completed draft:** [CYR-DOC-0089 v0.2 — IR Core Instruction Set & Value Model](specifications/CYR-DOC-0089_IR_Core_Instruction_Set_Value_Model_v0.2.md).

- Original v0.1 remains `Lost — Owner Declared`; v0.2 is a new edition, not a reconstruction.
- Source basis: surviving registry summary for entry 89 and master archive integration material in §§36 and 38.
- Defined the proposed module/function/block containment model, SSA values, block arguments, instruction/terminator roles, effect boundary, operation families, provenance, and structural verifier requirements.
- Deliberately did not freeze concrete opcode spellings, memory semantics, CFG/dominance, type layout, or ABI; those belong to receiving specifications.
- Cross-spec review against CYR-DOC-0083, 0084, and 0088 v0.2 found no direct contradiction in available material. Compatibility remains provisional.
- Added IR-001…IR-018 as Open decisions.

**Next in Wave A:** CYR-DOC-0090 — IR Memory, Addressing & Pointer Semantics. This is required to define the memory operations and pointer/address distinctions that the core value model intentionally leaves to a dedicated contract.


## Recovery progress — 2026-12-19: CYR-DOC-0090 v0.2

A new edition of CYR-DOC-0090, IR Memory, Addressing & Pointer Semantics, has been created at `docs/specifications/CYR-DOC-0090_IR_Memory_Addressing_Pointer_Semantics_v0.2.md`.

- The v0.1 original remains `Lost — Owner Declared`; v0.2 is not represented as a recovered original.
- Source basis is the surviving registry summary, Source Verification Matrix, and integration constraints recorded for master archive §§36, 38 and 39.
- The draft distinguishes SSA Value, Place, Address, Pointer, and Memory Object; defines proposed contracts for address derivation, provenance, loads/stores, permissions, alignment, address spaces, alias evidence, and transformation invalidation.
- MEM-001…MEM-024 remain Open.
- Atomic/volatile/fence semantics are deliberately not invented and remain Open.
- Cross-spec review against CYR-DOC-0083, 0084, 0088 and 0089 found no direct contradiction in available material. This is provisional consistency only; full pointer-provenance, layout, CFG, alias, ABI, and runtime contracts remain dependencies.
- Implementation and conformance tests are not established.

**Next in Wave A:** CYR-DOC-0091 — IR CFG & Dominance Analysis.


## Recovery progress — 2026-12-19: CYR-DOC-0091 v0.2

A new edition of CYR-DOC-0091, IR Control Flow Graph & Dominance Analysis, has been created at `docs/specifications/CYR-DOC-0091_IR_CFG_Dominance_Analysis_v0.2.md`.

- The v0.1 original remains `Lost — Owner Declared`; v0.2 is not a reconstruction.
- The draft defines proposed contracts for CFG structure, reachability, dominance, post-dominance, dominance frontiers, loops, exceptional/cleanup/suspension flow, and analysis invalidation.
- CFG-001…CFG-022 remain Open. Exceptional, cleanup, and async edge semantics have not been invented.
- Cross-spec review against CYR-DOC-0083, 0084, 0088, 0089 and 0090 found no direct contradiction in available material. This is provisional consistency only.
- Implementation and conformance tests are not established.

**Next in Wave A:** CYR-DOC-0094 — IR Type System & Layout Semantics. CYR-DOC-0092 and 0093 remain required analysis dependencies and will be addressed in their planned Wave B order.


## Recovery progress — 2026-12-19: CYR-DOC-0094 v0.2

Created [CYR-DOC-0094 v0.2 — IR Type System & Layout Semantics](specifications/CYR-DOC-0094_IR_Type_System_Layout_Semantics_v0.2.md) as a new edition. The v0.1 original remains Lost — Owner Declared; v0.2 is not a reconstruction.

- The draft defines IR type identity/categories, well-formedness, recursive and opaque types, type equality/canonicalization boundaries, logical type versus representation, layout environments, size/alignment/aggregate layout, zero-sized and dynamically sized types, layout query/cache validity, and verifier/conformance requirements.
- TYPE-001…TYPE-030 remain Open. No primitive inventory, aggregate ABI, target data-layout schema, or physical calling convention is approved by this draft.
- Cross-spec review against CYR-DOC-0083, 0084, 0088, 0089, 0090 and 0091 found no direct contradiction in available material. This is provisional consistency only; CYR-DOC-0092/0093/0095/0096 and full source-level type/layout originals remain outstanding.
- Implementation and passing conformance tests are not established.

**Next in Wave A:** CYR-DOC-0095 — IR Calling Convention & Function ABI. CYR-DOC-0092 and 0093 remain required analysis dependencies and will be addressed in their planned Wave B order.


## Recovery progress — 2026-12-19: CYR-DOC-0095 v0.2

Created [CYR-DOC-0095 v0.2 — IR Calling Convention & Function ABI](specifications/CYR-DOC-0095_IR_Calling_Convention_Function_ABI_v0.2.md) as a new edition. The v0.1 original remains Lost — Owner Declared; v0.2 is not a reconstruction.

- The draft separates logical IR function signatures from ABI-lowered physical signatures; defines direct/indirect calls, parameter/result classification boundaries, hidden parameters, caller/callee obligations, aggregate coercion, variadic/FFI boundaries, tail-call constraints, unwind behavior, Smart Passing integration, ABI validation, and cache dependencies.
- ABI-001…ABI-034 remain Open. No concrete target ABI, register assignment, stack layout, varargs policy, FFI promise, or ABI stability guarantee is approved.
- Cross-spec review against available CYR-DOC-0083, 0089, 0090, 0094 and surviving ABI summaries found no direct contradiction. This is provisional consistency only; CYR-DOC-0092/0093/0096 and complete source ABI originals remain outstanding.
- Implementation and passing interoperability tests are not established.

**Next in Wave A:** CYR-DOC-0096 — IR Instruction Selection & Machine Code Generation. CYR-DOC-0092 and 0093 remain required analysis dependencies and will be addressed in their planned Wave B order.


## Recovery progress — 2026-12-19: CYR-DOC-0095 v0.2

Created [CYR-DOC-0095 v0.2 — IR Calling Convention & Function ABI](specifications/CYR-DOC-0095_IR_Calling_Convention_Function_ABI_v0.2.md) as a new edition. The v0.1 original remains Lost — Owner Declared; v0.2 is not a reconstruction.

- The draft separates logical IR signatures from ABI-lowered signatures and defines call-site requirements, parameter/result classification boundaries, hidden parameters, caller/callee obligations, aggregate/coercion boundaries, variadic and FFI constraints, tail calls, unwind behavior, Smart Passing integration, ABI validation, cache validity, and conformance categories.
- ABI-001…ABI-034 remain Open. No concrete platform ABI, register assignment, stack layout, varargs policy, or FFI compatibility promise is approved.
- Provisional cross-spec review against CYR-DOC-0083, 0089, 0090, 0091 and 0094 found no direct contradiction in available material. Full CYR-DOC-0043/0075 review, target ABI profiles, and receiver contracts 0092/0093/0096 remain outstanding.
- Implementation and passing conformance tests are not established.

**Next in Wave A:** CYR-DOC-0096 — IR Instruction Selection & Machine Code Generation. CYR-DOC-0092 and 0093 remain required analysis dependencies and will be addressed in their planned Wave B order.


## Recovery progress — 2026-12-19: CYR-DOC-0096 v0.2

Created [CYR-DOC-0096 v0.2 — IR Instruction Selection & Machine Code Generation](specifications/CYR-DOC-0096_IR_Instruction_Selection_Machine_Code_Generation_v0.2.md) as a new edition. The v0.1 original remains Lost — Owner Declared; v0.2 is not a reconstruction.

- The draft defines backend input/target identity, instruction selection and coverage, target legalization, Machine IR boundary, register classes/constraints, register allocation and spills, memory and CFG lowering, ABI integration, frame construction, atomics/volatile, runtime helpers, machine transformations, object-emission boundary, reproducibility/cache dependencies, verifier requirements, and CODEGEN-001…CODEGEN-034.
- CODEGEN-001…CODEGEN-034 remain Open. No target architecture, machine opcode set, register allocator, object format, linker, or supported-target matrix is approved by this draft.
- Provisional cross-spec review against CYR-DOC-0083, 0089, 0090, 0091, 0094 and 0095 found no direct contradiction in available material. CYR-DOC-0092/0093, complete target ABI profiles, target description, and LLVM compatibility contracts remain dependencies.
- LLVM remains the selected first backend, but this draft does not make LLVM-specific constructs normative Cyrastra IR semantics. No backend implementation or passing conformance suite is established.

**Wave A status:** the planned core IR recovery documents through CYR-DOC-0096 have been drafted as new editions where required. Continue with Wave B in dependency order: CYR-DOC-0093 (Alias Analysis & Memory Dependence), then CYR-DOC-0092 (IR Optimization Framework & Pass Manager), followed by frontend orchestration/conformance documents 0085–0087. Existing CYR-DOC-0088 is already present and should not be recreated.


## Recovery progress — 2026-12-19: CYR-DOC-0093 v0.2

Created [CYR-DOC-0093 v0.2 — IR Alias Analysis & Memory Dependence](specifications/CYR-DOC-0093_IR_Alias_Analysis_Memory_Dependence_v0.2.md) as a new Draft / Proposed edition. The v0.1 original remains Lost — Owner Declared; v0.2 is not a reconstruction.

The draft defines conservative alias outcomes, memory-location/range evidence, Mod/Ref, memory-dependence categories, call/escape reasoning, CFG scope, analysis dependency tracking and invalidation, optimizer integration, and the Smart Passing evidence boundary. ALIAS-001…ALIAS-028 remain Open. Cross-spec review against available CYR-DOC-0083/0084/0088/0089/0090/0091/0094/0095/0096 material found no direct contradiction; this is provisional consistency, not a compatibility proof. No implementation or passing tests are claimed.

**Wave B status:** CYR-DOC-0093 is drafted. Next: CYR-DOC-0092 — IR Optimization Framework & Pass Manager. After 0092, continue with CYR-DOC-0085, 0086, and 0087.

**Recovery progress:** 10 of 17 planned core recovery documents are complete; 7 remain. CYR-DOC-0102–0104 remain separately tracked archive-derived documents and are not included in the denominator.


## Recovery progress — 2026-12-19: CYR-DOC-0092 v0.2

Created [CYR-DOC-0092 v0.2 — IR Optimization Framework & Pass Manager](specifications/CYR-DOC-0092_IR_Optimization_Framework_Pass_Manager_v0.2.md) as a new Draft / Proposed edition. The v0.1 original remains Lost — Owner Declared; v0.2 is not a reconstruction.

The draft defines pass descriptors and scopes, pipeline ordering, analysis dependencies and validity, preservation/invalidation, transformation legality, verifier integration, determinism, parallel execution boundaries, diagnostics, caching, and backend/Smart Passing authority boundaries. OPT-001…OPT-030 remain Open. Cross-spec review against available CYR-DOC-0083/0088/0089/0090/0091/0093/0094/0095/0096 material found no direct contradiction; this is provisional consistency, not a compatibility proof. No implementation or passing tests are claimed.

**Wave B status:** CYR-DOC-0093 and CYR-DOC-0092 are drafted. Next: CYR-DOC-0085 — Frontend Pass Manager & Semantic Pipeline, followed by CYR-DOC-0086 and CYR-DOC-0087.

**Recovery progress:** 11 of 17 planned core recovery documents are complete; 6 remain. CYR-DOC-0102–0104 remain separately tracked archive-derived documents and are not included in the denominator.


## Recovery progress — 2026-12-19: CYR-DOC-0085 v0.2

Created [CYR-DOC-0085 v0.2 — Frontend Pass Manager & Semantic Pipeline](specifications/CYR-DOC-0085_Frontend_Pass_Manager_Semantic_Pipeline_v0.2.md) as a new Draft / Proposed edition. The v0.1 original remains Lost — Owner Declared; v0.2 is not a reconstruction.

The draft defines frontend stage/pass responsibilities, dependency ordering, semantic fact ownership, representation transitions, metadata preservation/invalidation, error recovery, verification barriers, incremental compilation boundaries, diagnostics, and lowering handoff. FRONT-001…FRONT-025 remain Open. Provisional cross-spec review against available CYR-DOC-0083/0084/0088/0089/0092 material found no direct contradiction; this is provisional consistency, not a compatibility proof. No implementation or passing tests are claimed.

**Wave B status:** CYR-DOC-0093, CYR-DOC-0092, and CYR-DOC-0085 are drafted. Next: CYR-DOC-0086 — Compiler Context, Compilation Session & Multi-Project Compilation, followed by CYR-DOC-0087.

**Recovery progress:** 12 of 17 planned core recovery documents are complete; 5 remain. CYR-DOC-0102–0104 remain separately tracked archive-derived documents and are not included in the denominator.


## Recovery progress — 2026-12-19: CYR-DOC-0086 v0.2

Created [CYR-DOC-0086 v0.2 — Compiler Context, Compilation Session & Multi-Project Compilation](specifications/CYR-DOC-0086_Compiler_Context_Compilation_Session_Multi_Project_Compilation_v0.2.md) as a new Draft / Proposed edition. The v0.1 original remains Lost — Owner Declared; v0.2 is not a reconstruction.

The draft defines compiler process/context/session boundaries, snapshot and identity domains, project/unit/workspace isolation, session state ownership and lifecycle, dependency tracking, incremental reuse, cache validity, parallel execution, cancellation, diagnostics attribution, and artifact publication. SESSION-001…SESSION-028 remain Open. Provisional cross-spec review against available CYR-DOC-0084/0085/0088/0092 material found no direct contradiction; this is provisional consistency, not a compatibility proof. No implementation or passing tests are claimed.

**Wave B status:** CYR-DOC-0093, CYR-DOC-0092, CYR-DOC-0085, CYR-DOC-0086, and CYR-DOC-0087 are drafted. The next planned core recovery document is CYR-DOC-0074 v0.2 — Smart Passing Formal Semantics, a cross-cutting contract depending on Place/Borrow, memory/pointer, alias, optimizer, type/layout, ABI, and code-generation specifications.

**Recovery progress:** 14 of 17 planned core recovery documents are drafted; 3 remain. CYR-DOC-0102–0104 remain separately tracked archive-derived documents.

## Recovery progress — 2026-12-19: CYR-DOC-0087 v0.2

Created [CYR-DOC-0087 v0.2 — Frontend Pipeline Conformance & Verification](specifications/CYR-DOC-0087_Frontend_Pipeline_Conformance_Verification_v0.2.md) as a new Draft / Proposed edition. Original v0.1 remains Lost — Owner Declared; v0.2 is not a reconstruction. The draft defines frontend conformance levels, fixture metadata, pass/stage/transition/integration/session tests, structural and semantic oracles, diagnostic attribution, differential/property/metamorphic/fuzz testing, fact invalidation, determinism, regression lifecycle, and lowering-boundary checks. FPC-001…FPC-025 remain Open. Provisional review against available 0084/0085/0086/0088/0092/0093 material found no direct contradiction. Full source reconciliation and executable fixtures remain outstanding; no implementation or passing conformance suite is claimed.

**Recovery progress:** 14 of 17 planned core recovery documents are complete; 3 remain. CYR-DOC-0102–0104 remain separately tracked archive-derived documents.


### CYR-DOC-0074 pre-authoring audit and task map — 2026-12-19

**Status:** preliminary dependency/authority audit completed from the available repository editions and surviving master-archive summaries. This is sufficient to map the work, but not a full source-verification sign-off for older specifications whose independent originals remain Unverified or summary-only.

#### Confirmed architectural boundaries

1. Language/compiler semantics own the logical passing mode. Smart Passing may select a physical representation only; it cannot change Copy/Move/Borrow meaning, ownership, lifetime, alias permissions, observable Drop behavior, or evaluation semantics.
2. CYR-DOC-0083 owns Place/Projection, move/initialization, borrow facts, and Drop obligations. Smart Passing consumes these facts; it does not create or weaken them.
3. CYR-DOC-0090 owns IR memory/address/pointer/provenance semantics. A physical indirect strategy cannot invent pointer provenance, extend lifetime, or imply unique access.
4. CYR-DOC-0093 owns alias/Mod-Ref evidence. Unknown or invalid evidence is conservative and cannot be promoted to NoAlias by Smart Passing.
5. CYR-DOC-0094 and source-level CYR-DOC-0076 own layout facts; CYR-DOC-0095 and source-level CYR-DOC-0075 own ABI classification. Physical plans must satisfy both independently.
6. CYR-DOC-0092 owns optimization-pass validity/preservation; CYR-DOC-0096 owns backend legalization/code generation. Smart Passing cannot bypass either boundary.
7. Smart Passing's separate internal-package architecture is accepted, but a separate package codebase/implementation is not established. API, Physical Passing Plan schema, pipeline placement, evidence handoff, compiler validator, and conformance suite remain Open.

#### Risks requiring explicit treatment

- Copy Elision must not erase observable Copy/Move/Drop semantics or change source-level identity guarantees.
- Register/stack/indirect passing must not change logical parameter modes, aliasing, pointer provenance, or lifetime.
- Temporary materialization and direct construction must preserve initialization and cleanup obligations.
- Escape-analysis evidence must be scoped, attributable, conservative, and invalidated when dependencies change.
- ABI legality and target/backend capability are independent constraints; a preferred strategy may be rejected even when semantically safe.
- FFI, variadic calls, async suspension, cancellation, panic/unwind, and Drop cleanup require explicit boundaries rather than assumed support.
- Optimizer transformations and incremental caches must invalidate or revalidate affected Physical Passing Plans.

#### Ordered task map

| Task | Priority | Dependencies | Readiness criterion |
|---|---|---|---|
| SP-AUD-01: Reconcile source-level ownership/Copy/Move/Drop rules | P0 | CYR-DOC-0027; archive §5; CYR-DOC-0083 | Every semantic passing mode traces to one authoritative rule; unresolved Copy/Drop behavior stays Open |
| SP-AUD-02: Reconcile pointer/provenance/alias evidence | P0 | CYR-DOC-0050/0051 summaries; CYR-DOC-0090/0093 | Evidence classes, scope, unknown state, and invalidation are explicit |
| SP-AUD-03: Reconcile type layout and ABI constraints | P0 | CYR-DOC-0075/0076 summaries; CYR-DOC-0094/0095 | Logical signature, layout, target ABI, and physical classification have non-overlapping authority |
| SP-AUD-04: Define Smart Passing package boundary and pipeline placement | P0 | CYR-DOC-0088/0092/0096; accepted package decision | Inputs/outputs and compiler validation authority are explicit; no implementation claim |
| SP-AUD-05: Define Physical Passing Plan data model | P0 | SP-AUD-01…04 | Plan binds logical operation, chosen physical strategy, evidence, target context, and dependency fingerprint |
| SP-AUD-06: Define legal strategies and fallback behavior | P0 | SP-AUD-01…05 | Each strategy has preconditions, semantic/ABI constraints, rejection conditions, and semantics-preserving fallback |
| SP-AUD-07: Define preservation/invalidation lifecycle | P0 | CYR-DOC-0092/0093/0095/0096 | Stale plans cannot survive changed IR, alias, layout, ABI, or target facts |
| SP-AUD-08: Define conformance and failure model | P0 | CYR-DOC-0087; all prior tasks | Positive/negative tests cover semantic equivalence, ABI legality, invalid evidence, fallback, and invalidation |

**Do not begin normative strategy selection until SP-AUD-01…04 have been reconciled.** The new v0.2 may record unresolved choices as Open; it must not silently decide them from archive summaries.


## Recovery progress — 2026-12-19: CYR-DOC-0074 v0.2

Created [CYR-DOC-0074 v0.2 — Smart Passing Formal Semantics](specifications/CYR-DOC-0074_Smart_Passing_Formal_Semantics_v0.2.md) as a new Draft / Proposed edition. Original v0.1 remains Lost — Owner Declared; v0.2 is not a reconstruction. The document defines the Semantic Passing / Physical Passing boundary, authority ownership, semantic-preservation invariants, Copy/Move Elision constraints, evidence and escape-analysis requirements, conceptual Physical Passing Plan, compiler-owned validation, ABI/layout/backend constraints, invalidation, FFI/async/exception boundaries, and conformance requirements. SP-001…SP-032 remain Open. Provisional review against archive summaries and CYR-DOC-0083/0087/0090/0092/0093/0094/0095/0096 found no direct contradiction in available material. Source-level CYR-DOC-0027/0050/0051/0075/0076/0043 remain Unverified; full reconciliation, package/API decisions, implementation, and executable tests remain outstanding.

**Recovery progress:** 15 of 17 planned core recovery documents are drafted; 2 remain: Self-Hosting & Compiler Bootstrap (new edition) and Async I/O & Event Loop (new edition).

## Next recovery block audit — Self-Hosting & Compiler Bootstrap / Async I/O & Event Loop — 2026-12-19

**Status:** preliminary dependency and authority audit completed. Both independent v0.1 originals are owner-declared lost; only short summaries survive in master archive v1.2 Part II. This audit is sufficient to define the authoring order and task map, but not to claim full source verification or implementation readiness.

### A. Source evidence and current status

- Self-Hosting & Compiler Bootstrap v0.1: only Stage 0/1/2 summary survives. Stage 0 is an external-language/toolchain compiler; Stage 1 is a Cyrastra compiler built by Stage 0; Stage 2 can rebuild itself and is checked through bootstrap comparison and reproducible tests. The Stage 0 implementation language is explicitly Open.
- Async I/O & Event Loop v0.1: only a short architecture summary survives. Event Loop is separate from Scheduler; async I/O does not imply a new OS thread; async functions are represented through Task<T>; I/O readiness/completion and execution of runnable tasks are separated by interfaces; platform backends must not leak into language semantics.
- Neither original full specification is available. New editions must be labelled new editions, not recovered originals.

### B. Self-Hosting & Compiler Bootstrap — authority map

1. **Compiler semantics and pipeline:** CYR-DOC-0085/0088 define frontend stages and lowering boundaries; CYR-DOC-0089–0096 define IR, memory, CFG, optimizer, alias, layout, ABI and backend contracts. Bootstrap must consume these contracts, not redefine them.
2. **Build orchestration and reproducibility:** CYR-DOC-0064/0065 own build task graphs, fingerprints, cache and reproducibility policy. The bootstrap specification owns the compiler-specific stage chain and its verification gates, not a second general build system.
3. **Toolchain and platform:** CYR-DOC-0066/0067 own toolchain discovery/versioning, LLVM/linker/SDK/sysroot and cross-compilation context. Stage outputs must record exact toolchain identity.
4. **Artifact and startup boundary:** CYR-DOC-0097/0098 and CYR-DOC-0044 own linking, executable metadata, program entry, and runtime/process bootstrap. Compiler bootstrap is not runtime startup; these boundaries must remain separate.
5. **Session and provenance:** CYR-DOC-0086 owns compilation snapshot/session identity; bootstrap artifacts and comparisons must bind to source revision, target, configuration, dependencies, and compiler/toolchain versions.
6. **LLVM:** LLVM is the selected first backend, but its version, packaging, stage-0 dependency, and bootstrap availability are not fixed by the surviving summary.

#### Risks / unresolved points

- Do not select the Stage 0 language without an explicit decision; do not assume the initial compiler is written in Cyrastra.
- Stage 0, Stage 1 and Stage 2 must have explicit capability boundaries and accepted source-language subsets; no circular dependency may be hidden in the build graph.
- Bootstrap comparison must distinguish semantic/compiler-output equivalence from byte-for-byte artifact reproducibility.
- Compiler versioning, IR format compatibility, generated sources, LLVM/linker/SDK identity, and host/target separation must be part of provenance.
- A successful self-rebuild is not by itself proof of correctness or trustworthiness; independent tests and a defined trust root are required.
- Bootstrap trust model, independent rebuild strategy, artifact attestation, stage promotion gates, and rollback policy remain Open.

#### Ordered task map

| Task | Priority | Dependencies | Readiness criterion |
|---|---|---|---|
| SH-AUD-01: Define Stage 0/1/2 capability and responsibility boundaries | P0 | surviving Stage 0/1/2 summary; CYR-DOC-0085/0088 | Each stage has explicit input/output, compiler role, and allowed source subset; no circular build dependency |
| SH-AUD-02: Reconcile compiler pipeline and IR compatibility | P0 | CYR-DOC-0085/0088/0089/0096 | Stage artifacts bind to a defined compiler/IR contract and compatibility policy |
| SH-AUD-03: Reconcile build graph, cache and reproducibility | P0 | CYR-DOC-0064/0065; CYR-DOC-0086 | Declared inputs, toolchain identity, fingerprints, clean/incremental behavior and reproducibility levels are explicit |
| SH-AUD-04: Reconcile toolchain/LLVM/platform dependencies | P0 | CYR-DOC-0066/0067/0096 | Host/target roles and LLVM/linker/SDK versions are recorded; Stage 0 language remains a decision, not an assumption |
| SH-AUD-05: Define bootstrap trust and comparison model | P0 | SH-AUD-01…04 | Trust root, independent test evidence, comparison scope, and failure handling are explicit |
| SH-AUD-06: Define versioning, artifact provenance and stage promotion | P1 | SH-AUD-01…05; CYR-DOC-0097/0098 | Every stage artifact can be traced and accepted/rejected reproducibly |
| SH-AUD-07: Define bootstrap conformance gates and recovery | P1 | CYR-DOC-0087; SH-AUD-01…06 | Each stage has executable positive/negative gates and documented rollback/rebuild path |

**Authoring order:** create Self-Hosting & Compiler Bootstrap v0.2 first. Keep Stage 0 language, trust-root details, compiler/IR compatibility policy, and exact comparison method Open until owner decisions and source reconciliation support them. Do not merge this with runtime process bootstrap.

### C. Async I/O & Event Loop — authority map

1. **Language async/control-flow meaning:** CYR-DOC-0026 owns async/await and source control-flow semantics; CYR-DOC-0027 and CYR-DOC-0083 own borrow/lifetime/Drop and suspension safety.
2. **Task lifecycle and structured concurrency:** CYR-DOC-0039 and CYR-DOC-0042 own Task/TaskGroup/runtime API integration; CYR-DOC-0041 owns Runtime lifecycle; CYR-DOC-0040 owns Scheduler/executor/threading. Their source originals are Unverified.
3. **Event Loop vs Scheduler:** Event Loop owns I/O readiness/completion observation and dispatch of I/O events; Scheduler owns selection/dispatch of runnable Tasks; Executors perform task execution. This is a proposed authority separation consistent with the surviving summary, not a finalized API.
4. **I/O platform abstraction:** CYR-DOC-0067 owns SDK/platform providers; the async I/O document may define a portable backend interface but cannot hardcode one OS mechanism as language semantics.
5. **IR/ABI/lowering:** CYR-DOC-0088/0091/0095/0096 own suspension metadata preservation, CFG relations, call ABI and backend lowering. They explicitly leave state-machine, cancellation, and platform-specific details Open.
6. **Process startup/shutdown:** CYR-DOC-0044/0098 own runtime startup and shutdown. Event Loop lifecycle must integrate without duplicating the process bootstrap contract.

#### Risks / unresolved points

- Keep Event Loop, Scheduler, Executor, ThreadPool, and compiler/build task scheduler distinct.
- Do not choose readiness-based or completion-based I/O globally until the backend abstraction and platform matrix are reviewed.
- Cancellation semantics, safe points, cleanup, TaskGroup propagation, shutdown drain/cancel policy, and panic/unwind remain unresolved.
- Blocking I/O offload, fairness, backpressure, timer integration, error delivery, callback lifetime, and FFI integration need explicit owners.
- Async suspension, Pinning, self-referential state, Send/Sync, and Drop require source-level ownership/runtime reconciliation.
- No one-OS-thread-per-async-task assumption is permitted; exact executor/thread-pool policy remains Open.

#### Ordered task map

| Task | Priority | Dependencies | Readiness criterion |
|---|---|---|---|
| AIO-AUD-01: Reconcile Task/Thread/Scheduler/Executor terminology | P0 | CYR-DOC-0039/0040/0041/0042 | Each subsystem has a non-overlapping responsibility and lifecycle |
| AIO-AUD-02: Reconcile async suspension and ownership safety | P0 | CYR-DOC-0026/0027; CYR-DOC-0083/0088/0091 | Live values, borrows, Pin, Drop, cancellation and CFG facts have explicit owners |
| AIO-AUD-03: Define Event Loop I/O abstraction boundary | P0 | surviving archive summary; CYR-DOC-0067 | Readiness/completion backends can be represented without leaking platform details into language semantics |
| AIO-AUD-04: Reconcile cancellation, cleanup and shutdown | P0 | CYR-DOC-0039/0041/0044/0098 | Task, Event Loop, Runtime and process shutdown contracts compose without double ownership |
| AIO-AUD-05: Define blocking I/O and backpressure integration | P1 | CYR-DOC-0038/0040/0042 | Blocking offload, queue bounds, fairness and overload behavior have explicit policy owners |
| AIO-AUD-06: Reconcile ABI/backend/platform contracts | P1 | CYR-DOC-0043/0067/0095/0096 | Backend capabilities and FFI/runtime ABI are explicit per platform |
| AIO-AUD-07: Define conformance/platform matrix | P1 | CYR-DOC-0087; AIO-AUD-01…06 | Tests cover event delivery, task scheduling separation, cancellation, cleanup, fairness and platform differences |

**Authoring order:** Async I/O & Event Loop follows the Self-Hosting draft. Do not select a concrete readiness/completion strategy, cancellation policy, or thread-pool topology from the summary alone.

### D. Source verification limitations

The registry/source matrix marks CYR-DOC-0039/0040/0041/0042/0044/0064/0065/0066/0067/0098 as Unverified or summary-only; CYR-DOC-0028/0030/0033/0034 as Partial / Missing. CYR-DOC-0083/0088/0091/0095/0096 are new Draft / Proposed editions and preserve unresolved async/runtime/ABI contracts. Full original source reconciliation remains required. No runtime, event loop, scheduler, compiler bootstrap, or self-hosting implementation is established by these documents.


## Recovery progress — 2026-12-19: CYR-DOC-0105 v0.2

Created [CYR-DOC-0105 v0.2 — Self-Hosting & Compiler Bootstrap](specifications/CYR-DOC-0105_Self_Hosting_Compiler_Bootstrap_v0.2.md) as a new Draft / Proposed edition. Original v0.1 remains Lost — Owner Declared; v0.2 is not a reconstruction. The document defines Stage 0/1/2 responsibilities, host/target separation, bootstrap dependency graph, language-subset gates, IR/toolchain provenance, reproducibility and stage comparison, bootstrap trust, promotion gates, recovery, and separation from runtime process startup. SH-001…SH-024 remain Open. Provisional review against available 0085/0086/0088/0089/0096 and registry summaries found no direct contradiction; source-level build/toolchain/runtime dependencies remain Unverified. No compiler stage or bootstrap chain is implemented or claimed.

**Recovery progress:** 16 of 17 planned core recovery documents are drafted; 1 remains. CYR-DOC-0102–0104 remain separately tracked archive-derived documents; CYR-DOC-0105–0106 are new editions within the 17-document recovery denominator.


## Recovery progress — 2026-12-19: CYR-DOC-0106 v0.2

Created [CYR-DOC-0106 v0.2 — Async I/O & Event Loop](specifications/CYR-DOC-0106_Async_IO_Event_Loop_v0.2.md) as a new Draft / Proposed edition. Original v0.1 remains Lost — Owner Declared; v0.2 is not a reconstruction. The document defines Event Loop/Scheduler/Executor/ThreadPool authority boundaries, readiness/completion abstraction, I/O operation lifecycle, Task integration, cancellation races, ownership/lifetime/Pin/Drop obligations, blocking I/O, fairness/backpressure, platform providers, startup/shutdown, and conformance. AIO-001…AIO-032 remain Open. Provisional review against archive summaries and available 0083/0085/0086/0088/0091/0095/0096 contracts found no direct contradiction; source-level runtime/concurrency/FFI dependencies remain Unverified or Partial / Missing. No implementation or passing platform tests are claimed.

**Recovery progress:** 17 of 17 planned core recovery documents are drafted. This closes the drafting denominator only; source reconciliation, owner review, decision closure, implementation, and conformance remain outstanding.

## Gate A historical source authority availability recheck — 2026-12-22

The connected-source recheck is recorded in [Gate A Historical Authority Recovery Check](Cyrastra_Gate_A_Historical_Authority_Recovery_Check_2026-12-22.md). The connected Library currently exposes the consolidated master archive and project navigation documents, but no independently retrievable original copies for CYR-DOC-0001/0002/0003/0025/0026/0072. Exact title-oriented search returned no standalone records; repository tree/search checks likewise found no standalone originals.

This is not a permanent-loss declaration. All six source records remain Unverified. Path A can be reopened if the owner supplies an exact historical export or verified external source locator. If no such source is available, Path B requires explicit approval of a new versioned bounded P1-01 authority; do not silently reconstruct or relabel the archive as the original.

No historical source authority has been recovered or replaced by this check. ICP-1 Option A profile direction is now Accepted by the owner; AUTH-01 Path A/Path B remains unselected, the detailed GA-05 contract remains blocking, Gate A/B remain Open, and conforming Lexer/Parser implementation remains unauthorized.



## ICP-1 and authority-recovery status — 2026-12-22

The owner has accepted ICP-1 Option A as the initial compiler profile direction. This is separate from AUTH-01: no historical source authority has been recovered, all six Gate A source records remain Unverified, and Path A/Path B remains unselected. The accepted profile direction does not make the recovery decision, does not turn the bounded grammar draft into a normative specification, and does not close detailed GA-05 or Gate B. Any new bounded authority must still be explicitly approved and versioned; no historical source is to be reconstructed or relabeled as original.
