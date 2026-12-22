<!-- CYR-DOC-0092 | v0.2 | New edition; original v0.1 owner-declared lost -->

# Cyrastra IR Optimization Framework & Pass Manager Specification v0.2

- **Canonical ID:** CYR-DOC-0092
- **Legacy ID:** 94119
- **Version:** 0.2
- **Lifecycle:** Draft / Proposed
- **Source status:** Original v0.1 — Lost — Owner Declared. This v0.2 is a new edition, not a recovered or reconstructed copy.
- **Provenance:** Authored on 2026-12-19 from the surviving registry summary, Source Verification Matrix, Recovery Plan, master archive integration material, and current IR contracts. The independent original specification text is unavailable.
- **Related specifications:** CYR-DOC-0004 Cyrastra IR; CYR-DOC-0014 Compiler Optimization; CYR-DOC-0025 Type Semantics; CYR-DOC-0026 Control Flow & Execution; CYR-DOC-0027 Ownership & Lifetime; CYR-DOC-0050 Memory Model & Pointer Provenance; CYR-DOC-0074 Smart Passing; CYR-DOC-0076 Type Layout; CYR-DOC-0083 Place Model & Borrow Checking IR Contract; CYR-DOC-0088 Frontend–IR Boundary & Lowering Contract; CYR-DOC-0089 IR Core Instruction Set & Value Model; CYR-DOC-0090 IR Memory, Addressing & Pointer Semantics; CYR-DOC-0091 IR CFG & Dominance Analysis; CYR-DOC-0093 IR Alias Analysis & Memory Dependence; CYR-DOC-0094 IR Type System & Layout Semantics; CYR-DOC-0095 IR Calling Convention & Function ABI; CYR-DOC-0096 IR Instruction Selection & Machine Code Generation.
- **Last updated:** 2026-12-19

> **Status notice:** This document proposes a target-independent optimization and pass-manager contract. It does not claim that any optimizer, pass manager, analysis framework, or optimization pipeline is implemented. Proposed rules and Open decisions remain non-normative until reviewed and approved.

## 1. Purpose

This specification defines the framework within which Cyrastra IR transformations and analyses are registered, scheduled, executed, validated, and composed.

Its central invariant is:

**Every transformation must preserve the observable semantics of the program, and every analysis result may be used only while its declared dependencies and validity scope remain valid.**

The optimizer is not permitted to repair or redefine source-language semantics. It operates on verified IR and validated semantic facts, and must preserve the contracts owned by the language, frontend lowering, ownership, memory, type/layout, ABI, and runtime specifications.

## 2. Scope and non-goals

### 2.1 In scope

- Optimization pipeline and pass-manager responsibilities.
- Pass categories, inputs, outputs, and execution boundaries.
- Analysis registration, dependencies, queries, caching, and invalidation.
- Analysis preservation contracts across transformations.
- IR verification before and after transformations.
- Transformation legality and semantic-preservation requirements.
- Determinism, reproducibility, diagnostics, and failure handling.
- Optimization levels and pipeline configuration boundaries.
- Interactions with alias analysis, CFG, ownership, memory, layout, ABI, Smart Passing, and code generation.

### 2.2 Explicit non-goals

This document does not finalize:
- the complete source-language semantics or observable-behavior model;
- a concrete list or implementation of optimization passes;
- exact optimization-level names or their user-facing CLI spelling;
- a specific pass-manager algorithm or plugin ABI;
- a complete analysis API, cache serialization format, or distributed cache;
- target-specific machine optimization policy;
- LLVM pass selection or LLVM-specific IR semantics;
- atomic, volatile, concurrency, exception, or cancellation semantics;
- permission to change ownership, borrowing, lifetime, Drop, or ABI behavior.

Those matters remain with their designated language, IR, concurrency, ABI, and backend owners.

## 3. Terminology

**Pass** — a compiler operation that consumes a defined IR scope and produces a result, potentially modifying IR or analysis state.

**Transformation Pass** — a pass that may change IR entities, instructions, control flow, types, memory operations, or metadata.

**Analysis Pass** — a pass that computes facts about IR without changing the semantic IR being analyzed.

**Analysis Result** — a queryable result produced by an analysis, with an explicit identity, scope, dependencies, and validity state.

**Preservation Set** — the set of analyses a transformation explicitly claims to preserve, subject to validation of their dependencies.

**Invalidation** — marking an analysis result unusable because a dependency or scope changed.

**Recomputation** — producing a fresh analysis result for the current IR revision and context.

**Pass Pipeline** — an ordered or conditionally composed sequence of passes with declared execution scopes and dependencies.

**IR Revision** — a version identity for the relevant module/function/region IR state.

**Semantic Preservation** — the requirement that a transformation maintain all program-observable behavior required by the owning language and runtime contracts.

**Pass Manager** — the orchestration service responsible for pass scheduling, analysis lifecycle, verification boundaries, and failure propagation.

## 4. Architectural responsibilities

### 4.1 Optimizer boundary

The optimizer consumes IR that has passed the required structural and semantic verification gates. It may request analyses, perform transformations, and emit updated IR plus explicit preservation/invalidation information.

The optimizer must not:
- redefine source-language evaluation order or type rules;
- grant ownership, borrow, pointer, or unsafe permissions;
- invent provenance or lifetime evidence;
- alter observable exception, panic, cancellation, synchronization, or Drop behavior;
- silently change logical function signatures or ABI obligations;
- assume that backend-specific legality proves source- or IR-level legality.

### 4.2 Pass-manager responsibilities

The pass manager is responsible for:
- validating pass registration and declared requirements;
- constructing and executing a legal pipeline;
- supplying analysis services within their declared scope;
- tracking IR revisions and analysis dependencies;
- applying preservation claims and invalidation;
- running required verifiers at configured boundaries;
- propagating pass failures without silently accepting partial invalid output;
- recording enough provenance for reproducibility and diagnostics.

### 4.3 Analysis ownership

An analysis may be implemented as a reusable compiler service or as a pass-local computation. The architectural form is Open. Regardless of implementation, its contract must declare producer, consumers, scope, dependencies, validity, and invalidation behavior.

## 5. Pass model

### 5.1 Pass descriptor

A pass descriptor conceptually identifies:
- stable pass ID and version;
- pass category;
- accepted IR scope (module, function, region, block, or another declared unit);
- required IR invariants;
- required analyses and their minimum validity;
- produced analyses or artifacts;
- mutation capability;
- preservation claims;
- configuration and target dependencies;
- determinism and concurrency properties;
- failure modes and diagnostic identity.

This is a conceptual contract, not a finalized serialized schema or plugin ABI.

### 5.2 Pass categories

The framework may distinguish:
- verification passes;
- analysis passes;
- canonicalization/normalization passes;
- local transformation passes;
- CFG transformation passes;
- interprocedural passes;
- target-independent optimization passes;
- target-aware or backend preparation passes;
- instrumentation and diagnostic passes.

The exact taxonomy and mandatory categories remain Open.

### 5.3 Scope

A pass must declare the smallest IR scope at which its contract is valid. A function-local pass must not mutate unrelated functions or module-global state unless its descriptor explicitly declares such behavior.

A pass operating on nested regions must respect region identity and CFG boundaries defined by CYR-DOC-0089 and CYR-DOC-0091.

## 6. Pipeline model and ordering

### 6.1 Pipeline structure

A pipeline is a composition of pass invocations with explicit ordering, scope, configuration, and dependency constraints. It may contain conditional branches or repeated stages only when those conditions and termination rules are deterministic and declared.

A pipeline must not rely on undocumented ordering side effects.

### 6.2 Required ordering constraints

At minimum:
1. Required parsing, typing, lowering, and IR construction stages must complete before optimization of the resulting IR.
2. Structural and required semantic verifiers must run before a pass consumes assumptions that depend on those invariants.
3. An analysis must be computed for the current IR revision and scope before a pass consumes it.
4. A transformation that changes an analysis dependency must invalidate or prove preservation of the affected result before subsequent use.
5. Backend-specific legalization and machine-level optimization must occur only at their declared backend boundary.
6. Final IR/codegen validation must run before artifact emission according to the code-generation contract.

The exact default pipeline is Open.

### 6.3 Fixed-point and iterative pipelines

A pipeline may repeat passes until a declared convergence condition is reached. The condition must be explicit, bounded or otherwise safely terminating, and deterministic for a fixed input/configuration.

A pass must not cause unbounded oscillation between representations. The pass manager must support an iteration limit or another specified failure boundary. Exact policy is Open.

## 7. Analysis framework

### 7.1 Analysis descriptor

An analysis descriptor must identify:
- stable analysis ID and implementation/schema version;
- supported IR scopes;
- required prerequisite analyses;
- IR and semantic dependencies;
- result identity and query interface;
- invalidation triggers;
- preservation conditions;
- configuration/target dependencies;
- whether results are deterministic and reusable across sessions.

The final API is Open.

### 7.2 Analysis dependency graph

Analysis dependencies form a directed dependency graph. A consumer may use an analysis only after its prerequisites are valid for the same compatible scope and IR revision.

Cycles in prerequisite declarations must be rejected unless a future explicitly defined mutually-recursive analysis protocol permits them.

### 7.3 Query discipline

An analysis query must identify its subject and scope. The consumer must not treat a result for one function, region, program point, target, or IR revision as a universal fact.

Missing, failed, stale, or unsupported analysis results must be reported as unavailable/unknown or recomputed. They must never be silently interpreted as an optimistic proof.

## 8. Analysis validity and invalidation

### 8.1 Validity record

A reusable analysis result should be associated with:
- IR revision or equivalent dependency fingerprint;
- scope identity;
- prerequisite analysis versions;
- relevant CFG revision and edge policy;
- memory/provenance/alias dependencies;
- type/layout environment;
- call graph/effect summary versions;
- target/configuration identity where relevant;
- analysis implementation/schema version.

This list is a conceptual minimum, not a finalized cache key.

### 8.2 Invalidation triggers

An analysis must be invalidated or revalidated when a transformation changes any dependency that could affect its result, including:
- instruction operands, results, effects, or ordering;
- block structure, terminators, edges, or region membership;
- types, layout assumptions, offsets, or access extents;
- pointer derivation, provenance, object identity, or lifetime;
- ownership, borrow, initialization, Move, or Drop facts;
- calls, target sets, escape behavior, or effect summaries;
- target identity or target-dependent configuration;
- metadata on which the analysis explicitly depends.

### 8.3 Conservative invalidation

If a pass cannot prove that a result remains valid, it must invalidate it. The framework may later support incremental updates, but an optimization in implementation complexity must not weaken correctness.

Keeping an SSA ID, block ID, or instruction position unchanged is not sufficient proof that dependent analysis facts remain valid.

## 9. Preservation contract

### 9.1 Preservation claims

A transformation may declare a set of analyses preserved. Each claim must be justified by the transformation's declared mutation effects and the analysis dependency contract.

A preservation claim is not authoritative merely because the pass returns it. The pass manager or verifier must be able to validate the claim at the required level.

### 9.2 Preservation categories

Potential categories include:
- fully preserved;
- preserved after incremental update;
- invalidated;
- unavailable/unknown.

The exact result representation is Open.

### 9.3 No implicit preservation

Analyses are not preserved by default across arbitrary transformations. A pass that does not declare preservation must cause affected results to be invalidated according to the dependency graph.

A pass must not preserve alias, memory-dependence, dominance, ownership, or layout results solely because it considers its change “local.”

## 10. Transformation legality and semantic preservation

### 10.1 General rule

Every transformation must preserve the observable behavior defined by the language and IR contracts for all executions within its applicability conditions.

The burden of proof is on the transformation. If legality cannot be established, the pass must not apply the transformation.

### 10.2 Required semantic dimensions

Depending on the transformation, legality may depend on:
- value results and type validity;
- evaluation order and control flow;
- memory reads/writes and alias/dependence facts;
- pointer provenance and access validity;
- ownership, borrowing, Move, Copy, initialization, and Drop;
- exceptions, panic, divergence, cleanup, and cancellation;
- atomic/volatile/synchronization behavior;
- FFI and external side effects;
- ABI and calling-convention obligations;
- source provenance and debug/diagnostic requirements.

The owning specification controls each semantic domain.

### 10.3 Examples are not blanket permissions

Canonicalization, constant folding, dead-code elimination, common-subexpression elimination, load/store forwarding, dead-store elimination, loop transformations, inlining, devirtualization, and code motion are possible pass families. Their mention does not approve any particular transformation in every context.

A pass must state the preconditions and semantic dimensions relevant to its own transformation.

## 11. Verifier integration

### 11.1 Verification boundaries

The pass manager must support verification:
- before passes that require verified IR;
- after transformations that may affect structural or semantic invariants;
- at pipeline stage boundaries;
- before backend lowering and artifact emission.

The exact mandatory schedule and cost policy remain Open.

### 11.2 Verification layers

Verification may include:
- core IR structural verification from CYR-DOC-0089;
- CFG and dominance verification from CYR-DOC-0091;
- memory/pointer/provenance verification from CYR-DOC-0090;
- ownership/borrow/Place verification from CYR-DOC-0083;
- type/layout verification from CYR-DOC-0094;
- ABI/call verification from CYR-DOC-0095;
- alias and memory-dependence evidence validation from CYR-DOC-0093;
- target/codegen validation from CYR-DOC-0096.

No single verifier may silently replace the authority of another domain.

### 11.3 Invalid output

If verification fails, the pass manager must stop the affected pipeline or enter an explicitly specified recovery path. Invalid IR must not proceed to code generation as though the pass succeeded.

## 12. Determinism and reproducibility

For identical inputs, target/configuration, toolchain versions, and declared environmental dependencies, the pipeline should produce semantically equivalent output. Whether byte-for-byte identical artifacts are required is a separate reproducibility decision.

Sources of nondeterminism must be declared, including parallel scheduling, randomized heuristics, filesystem discovery, timestamps, profile data, and external tools.

A cache hit must not bypass validation of cache identity, dependencies, and version compatibility.

## 13. Parallel execution and concurrency

Independent passes or analyses may execute concurrently only when their read/write sets, scope, dependencies, and side effects permit it.

The pass manager must prevent data races and conflicting IR mutation. Parallel execution must not change semantic results or produce nondeterministic invalidation behavior.

The exact scheduler, worker model, cancellation behavior, and parallelism policy are Open. This specification does not equate compiler task parallelism with a requirement to create a new operating-system thread for every task.

## 14. Configuration and optimization levels

The framework may expose optimization profiles or levels that select pass pipelines and parameters. Their names, defaults, and CLI/API surface are Open.

A profile may trade compile time, memory use, and optimization quality, but it may not relax semantic correctness or verifier requirements.

Target-aware configuration must be explicit and must not leak target assumptions into backend-independent IR contracts.

## 15. Diagnostics and failure model

A pass may fail because of invalid input IR, unsupported constructs, unavailable analyses, resource limits, internal errors, cancellation, or failed verification.

The framework must distinguish:
- a pass not applicable under declared preconditions;
- an analysis unavailable or conservatively unknown;
- a recoverable optimization omission;
- invalid IR or a violated compiler invariant;
- an internal pass failure.

An optimization failure may safely result in skipping the optimization and retaining valid input IR, where the pass contract allows that fallback. A verifier failure or corrupted IR must not be silently treated as an ordinary missed optimization.

Diagnostics should identify the pass, IR scope/revision, failed precondition or dependency, and whether the pipeline continued or aborted. Exact diagnostic IDs remain Open.

## 16. Caching and incremental compilation

Analysis and pipeline caches may be introduced, but cache entries must be keyed by all semantic and configuration dependencies relevant to their result.

At minimum, cache validity may depend on:
- IR and source revision;
- compiler and pass implementation versions;
- analysis schema/version;
- target triple and target feature set where relevant;
- optimization profile and pass parameters;
- type/layout and ABI environment;
- prerequisite analysis fingerprints;
- relevant call/effect/provenance/ownership facts.

A stale or unverifiable cache entry must be discarded or recomputed. Cross-session and distributed cache formats remain Open.

## 17. Cross-specification authority map

| Concern | Normative owner | Optimizer relationship |
|---|---|---|
| Source semantics and observable behavior | Language specifications | Must preserve; cannot redefine |
| Place, ownership, borrow, Move, initialization, Drop | CYR-DOC-0083 and source ownership specifications | Consumes validated facts; cannot grant permissions |
| Frontend-to-IR semantic preservation | CYR-DOC-0088 | Consumes lowered facts |
| SSA, instructions, effects, core IR | CYR-DOC-0089 | Defines transformation substrate |
| Memory, addresses, pointer provenance | CYR-DOC-0090 | Supplies memory validity constraints |
| CFG, reachability, dominance, loops | CYR-DOC-0091 | Supplies control-flow facts |
| Alias, Mod/Ref, memory dependence | CYR-DOC-0093 | Supplies conservative memory analysis |
| IR types and layout | CYR-DOC-0094 | Supplies type/layout validity |
| Function ABI and call boundary | CYR-DOC-0095 | Constrains call transformations |
| Instruction selection and target lowering | CYR-DOC-0096 | Consumes optimized IR; owns backend boundary |
| Smart Passing architecture and formal passing semantics | CYR-DOC-0074 and accepted project-level package decision | Must preserve semantic/physical boundary |
| Source-level optimization policy | CYR-DOC-0014 | Must be reconciled with this IR-level framework |

Where scopes overlap, the listed owner controls its domain. The pass manager coordinates contracts; it does not absorb their normative authority.

## 18. Open decisions

The following decisions remain Open and must not be treated as approved merely because this document names them.

- **OPT-001:** Exact pass-manager architecture and public/internal API.
- **OPT-002:** Stable pass and analysis ID/version scheme.
- **OPT-003:** Required pass categories and registration lifecycle.
- **OPT-004:** Exact IR scope hierarchy and nested-region scheduling rules.
- **OPT-005:** Default optimization pipeline and stage ordering.
- **OPT-006:** Optimization-level names, defaults, and user-facing configuration.
- **OPT-007:** Fixed-point iteration limits and convergence policy.
- **OPT-008:** Analysis dependency graph representation and cycle handling.
- **OPT-009:** Analysis result identity and validity-record schema.
- **OPT-010:** Preservation result categories and validation protocol.
- **OPT-011:** Incremental analysis update versus full recomputation policy.
- **OPT-012:** Mandatory verifier placement and configurable verification modes.
- **OPT-013:** Transformation legality interface and proof/evidence representation.
- **OPT-014:** Required determinism guarantees and reproducible artifact policy.
- **OPT-015:** Parallel pass scheduling and mutation isolation model.
- **OPT-016:** Cancellation, timeout, and resource-budget behavior.
- **OPT-017:** Cache key schema, persistence format, and cross-session reuse.
- **OPT-018:** Plugin/extension model, if external pass extensions are supported.
- **OPT-019:** Diagnostic taxonomy and stable diagnostic identifiers.
- **OPT-020:** Profile-guided optimization input and profile validity model.
- **OPT-021:** Interprocedural pipeline and call-graph invalidation policy.
- **OPT-022:** Target-aware optimization boundary relative to LLVM and CYR-DOC-0096.
- **OPT-023:** Debug/source provenance preservation requirements for transformations.
- **OPT-024:** Security/isolation constraints for third-party or experimental passes.
- **OPT-025:** Memory SSA or alternative memory representation integration.
- **OPT-026:** Smart Passing plan validation and preservation hooks.
- **OPT-027:** Pass failure recovery and transactional mutation semantics.
- **OPT-028:** Compile-time and memory budgets for analysis scheduling.
- **OPT-029:** Incremental compilation interaction with pass and analysis caches.
- **OPT-030:** Conformance suite structure and reference pipeline fixtures.

## 19. Cross-specification review — 2026-12-19

### 19.1 Reviewed material

- CYR-DOC-0083 v0.2 — Place Model & Borrow Checking IR Contract.
- CYR-DOC-0088 v0.2 — Frontend–IR Boundary & Lowering Contract.
- CYR-DOC-0089 v0.2 — IR Core Instruction Set & Value Model.
- CYR-DOC-0090 v0.2 — IR Memory, Addressing & Pointer Semantics.
- CYR-DOC-0091 v0.2 — IR CFG & Dominance Analysis.
- CYR-DOC-0093 v0.2 — IR Alias Analysis & Memory Dependence.
- CYR-DOC-0094 v0.2 — IR Type System & Layout Semantics.
- CYR-DOC-0095 v0.2 — IR Calling Convention & Function ABI.
- CYR-DOC-0096 v0.2 — IR Instruction Selection & Machine Code Generation.
- Surviving registry summaries and project-level Smart Passing architecture decision.

### 19.2 Findings

- **CF-0092-01 — IR mutation boundary:** consistent with CYR-DOC-0089; transformations operate on explicit IR entities and must preserve structural invariants.
- **CF-0092-02 — CFG analyses:** consistent with CYR-DOC-0091; CFG-dependent analyses require revision-aware preservation/invalidation.
- **CF-0092-03 — Alias and memory dependence:** consistent with CYR-DOC-0093; alias results inform but do not independently authorize transformations.
- **CF-0092-04 — Memory/provenance:** consistent with CYR-DOC-0090; optimizer cannot manufacture pointer provenance or access authority.
- **CF-0092-05 — Ownership and Drop:** consistent with CYR-DOC-0083; transformations must preserve ownership, borrow, initialization, and Drop obligations.
- **CF-0092-06 — Type/layout and ABI:** consistent with CYR-DOC-0094/0095; type/layout facts and call-boundary obligations remain independently owned.
- **CF-0092-07 — Backend boundary:** consistent with CYR-DOC-0096; target legalization and machine optimization remain downstream/backend-owned.
- **CF-0092-08 — Smart Passing:** accepted package architecture remains compatible; exact plan validation hooks and API are Open.
- **CF-0092-09 — Existing optimization policy:** CYR-DOC-0014 requires full-text reconciliation to determine source-level policy versus IR pass-framework ownership.

**Result:** no direct contradiction was identified in the available material. This is provisional consistency, not a complete compatibility proof. The full originals of several source specifications are unavailable, and no implementation or passing conformance suite is established.

### 19.3 Gaps and dependencies

- **GAP-0092-01:** Full CYR-DOC-0014 review is required to settle the boundary between language-level optimization policy and IR pass orchestration.
- **GAP-0092-02:** Detailed atomic, volatile, exception, panic, cancellation, and synchronization semantics must come from their owning language/runtime specifications.
- **GAP-0092-03:** Analysis cache identity and preservation APIs require coordinated decisions across CYR-DOC-0091 and CYR-DOC-0093.
- **GAP-0092-04:** Concrete verifier phases and diagnostics need alignment with compiler validation and frontend conformance specifications.
- **GAP-0092-05:** Smart Passing v0.2 must define the exact evidence and plan-validation handshake without transferring semantic authority.
- **GAP-0092-06:** LLVM integration must be specified at the backend boundary without making LLVM pass behavior normative Cyrastra IR semantics.

## 20. Required follow-up

1. Reconcile this document with the full CYR-DOC-0014 optimization specification and assign one authority for shared policy.
2. Define analysis registration, query, preservation, and invalidation APIs with CYR-DOC-0091 and CYR-DOC-0093.
3. Review atomic, volatile, exception, cancellation, and synchronization contracts before approving transformations that depend on them.
4. Define verifier phase ownership and executable conformance fixtures.
5. Reconcile Smart Passing v0.2 with the optimizer's evidence and invalidation model.
6. Define LLVM/backend-specific optimization boundaries with CYR-DOC-0096.
7. Implement and test the pass manager only after the above contracts are reviewed and approved.

## 21. Changelog and recovery record

### v0.2 — 2026-12-19

- Created as a new edition after the owner-declared loss of the original v0.1.
- Authored from surviving registry/archive summaries and current IR integration contracts; not represented as a reconstruction.
- Defined the pass-manager boundary, pass model, pipeline constraints, analysis lifecycle, preservation/invalidation, verifier integration, determinism, caching, and failure model.
- Established semantic-preservation and authority boundaries across ownership, memory, CFG, alias, type/layout, ABI, Smart Passing, and code generation.
- Added OPT-001…OPT-030 as Open decisions.
- Added provisional cross-specification review and explicit unresolved dependencies.
- No implementation or passing conformance-test completion is claimed.


## 22. P1-01 evidence pipeline reconciliation — 2026-12-22

The [Gate B Evidence Pipeline Authority Reconciliation Audit](../Cyrastra_Gate_B_Evidence_Pipeline_Authority_Reconciliation_Audit_2026-12-22.md) maps the candidate evidence lifecycle to this specification's post-IR analysis validity, preservation and invalidation authority. It does not create a second IR analysis manager or replace the current proposed preservation categories (fully preserved, preserved after incremental update, invalidated, unavailable/unknown). The proposed preservation-certificate format remains unresolved and must be reconciled with OPT-010/013. Source-level Place non-applicability remains owned by CYR-DOC-0083 and approved source semantics, not by this pass manager. OPT-001…030 remain Open; this v0.2 edition remains Draft / Proposed.
