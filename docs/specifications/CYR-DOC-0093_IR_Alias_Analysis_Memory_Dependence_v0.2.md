<!-- CYR-DOC-0093 | v0.2 | New edition; original v0.1 owner-declared lost -->

# Cyrastra IR Alias Analysis & Memory Dependence Specification v0.2

- **Canonical ID:** CYR-DOC-0093
- **Legacy ID:** 94120
- **Version:** 0.2
- **Lifecycle:** Draft / Proposed
- **Source status:** Original v0.1 — Lost — Owner Declared. This v0.2 is a new edition, not a recovered or reconstructed copy.
- **Provenance:** Authored on 2026-12-19 from the surviving registry summary, Source Verification Matrix, and memory/IR integration constraints preserved in master archive v1.2 and current repository records. The independent original specification text is unavailable.
- **Related specifications:** CYR-DOC-0004 Cyrastra IR; CYR-DOC-0027 Ownership & Lifetime; CYR-DOC-0050 Memory Model & Pointer Provenance; CYR-DOC-0051 Unsafe Code & Safety Contracts; CYR-DOC-0074 Smart Passing Formal Semantics; CYR-DOC-0083 Place Model & Borrow Checking IR Contract; CYR-DOC-0088 Frontend–IR Boundary & Lowering Contract; CYR-DOC-0089 IR Core Instruction Set & Value Model; CYR-DOC-0090 IR Memory, Addressing & Pointer Semantics; CYR-DOC-0091 IR CFG & Dominance; CYR-DOC-0092 IR Optimization Framework & Pass Manager; CYR-DOC-0094 IR Type System & Layout Semantics; CYR-DOC-0095 IR Calling Convention & Function ABI; CYR-DOC-0096 Instruction Selection & Machine Code Generation.
- **Last updated:** 2026-12-19

> **Status notice:** This document proposes a target-independent contract for alias analysis and memory-dependence reasoning. It does not claim an implemented analysis, a complete source memory model, or a finalized optimization policy. Rules marked Proposed/Open remain non-normative until reviewed and approved.

## 1. Purpose

This specification defines the evidence model and correctness boundary for determining whether IR memory accesses may refer to overlapping storage, and whether one memory operation may affect another.

Its central invariant is:

**An optimization may rely on non-aliasing or memory independence only when the relevant conclusion is justified by valid evidence whose dependencies and validity scope are known.**

Alias analysis is an information-producing compiler analysis. It does not grant source-language permissions, change ownership, or make an otherwise illegal access legal.

## 2. Scope and non-goals

### 2.1 In scope

- Alias relations between memory locations and accesses.
- Memory-location abstraction and access-range reasoning.
- Conservative alias query outcomes.
- Mod/Ref and memory-dependence queries.
- Evidence provenance, confidence, and validity scope.
- Integration with CFG, dominance, memory effects, and optimization.
- Analysis invalidation and recomputation after IR transformations.
- Interactions with ownership/borrow facts, pointer provenance, layout, ABI, and Smart Passing.
- Verifier and conformance requirements.

### 2.2 Explicit non-goals

This document does not finalize:
- the source-language pointer, reference, ownership, borrow, or unsafe semantics;
- pointer provenance rules or legal address derivation;
- a complete Memory SSA representation;
- atomic ordering, volatile behavior, synchronization scopes, or data-race semantics;
- a particular alias-analysis algorithm, precision target, or complexity bound;
- a complete opcode inventory;
- target-specific register, stack, or machine alias rules;
- a universal no-alias promise for distinct types, fields, variables, or SSA values;
- the full optimizer pass manager or transformation legality framework.

Those matters remain with the designated language, memory, IR, concurrency, optimizer, and backend specifications.

## 3. Terminology

**Memory Location** — an abstract description of storage potentially accessed by an operation. It may identify an object, a range, or a conservative set of possible locations.

**Memory Access** — an operation that reads, writes, reads-and-writes, allocates, frees, escapes, or otherwise affects memory under its effect contract.

**Alias** — a relationship in which two locations or accesses may designate overlapping storage.

**MustAlias** — two location descriptions are proven to designate the same relevant storage range under the query's interpretation.

**PartialAlias** — two locations are proven to overlap, but are not equivalent as complete ranges.

**NoAlias** — the queried locations are proven disjoint for the stated scope and assumptions.

**MayAlias** — the available evidence cannot rule out overlap.

**Unknown** — the analysis cannot provide a reliable classification, for example because required provenance or effect information is absent or invalid. Whether this is represented separately from MayAlias is Open; both are conservative for transformations.

**Mod/Ref** — a query describing whether an operation may modify and/or read a queried location.

**Memory Dependence** — a relation describing whether an earlier or potentially concurrent-in-order memory operation may affect the value or observable behavior of a later operation.

**Evidence** — validated facts supporting an analysis result, together with the source, dependencies, assumptions, and validity scope of those facts.

**Analysis Result** — a query answer accompanied by the evidence and validity information required to use it safely.

## 4. Core correctness invariants

1. Different SSA Value IDs do not prove that the values designate different storage.
2. Different pointer values, address expressions, source variable names, or allocation-site IDs do not independently prove NoAlias.
3. Different field paths or field IDs do not independently prove disjointness when roots may alias, fields may overlap, or interior mutability/union-like representation applies.
4. Type inequality or layout inequality does not prove NoAlias.
5. A NoAlias result must be tied to a specific query interpretation, memory locations, program point or region, and valid evidence.
6. Unknown or missing evidence must never be upgraded to NoAlias by heuristic default.
7. Alias analysis cannot weaken ownership, borrow, provenance, lifetime, or access-permission requirements.
8. An analysis result is usable only while all of its evidence dependencies remain valid.
9. Memory independence is stronger than absence of a direct pointer equality; effects, escapes, calls, and ordering must also be considered.
10. A conservative answer may reduce optimization opportunities, but an unsound optimistic answer is not permitted.

## 5. Memory-location abstraction

### 5.1 Conceptual location descriptor

An analysis location may require some or all of the following facts:

- possible Memory Object identities or an explicit unknown-object state;
- byte offset or a symbolic offset expression;
- access extent/size or an unknown extent;
- address space;
- pointer provenance and derivation facts;
- source Place/Projection relation, when retained;
- lifetime and validity scope;
- access kind and permissions;
- relevant layout environment/version;
- escape/capture and external visibility information.

This is a conceptual model, not an approved serialized schema or API.

### 5.2 Object identity

A distinct-object proof may justify NoAlias only when object identities are valid and the objects are known to be simultaneously distinct for the query scope.

An allocation-site identity alone is insufficient where multiple dynamic instances can be created from the same site. Conversely, different derivation paths may still reach the same object.

Stack-slot reuse, object relocation, lifetime end, allocator reuse, and address reuse must be represented consistently with CYR-DOC-0090 and the governing runtime/language memory model.

### 5.3 Range identity

Where object identity is shared or uncertain, analysis may reason about byte ranges. A range proof must account for:
- base object/provenance;
- offset expression and its assumptions;
- access extent;
- integer overflow and bounds validity;
- layout and representation version;
- possible dynamic extent or symbolic uncertainty.

If any necessary component is unknown, the result must remain conservative.

### 5.4 Place and field paths

Place overlap and borrow legality are owned by CYR-DOC-0083. Alias analysis may consume validated Place facts, but must not reinterpret source field paths as automatically disjoint memory ranges.

Distinct projections can be treated as disjoint only if the owning representation and alias rules prove that:
- the roots designate the same known object or otherwise have a valid relation;
- the projected fields occupy disjoint ranges;
- no union, overlapping representation, aliasing handle, or interior-mutability rule invalidates the conclusion;
- the relevant layout facts are valid at the query point.

## 6. Alias query model

### 6.1 Query inputs

An alias query must identify:
- the two locations or accesses being compared;
- the query kind and interpretation (whole location, access range, or another defined scope);
- the relevant program point, CFG region, or temporal scope;
- assumptions and analysis context;
- the analysis/evidence version used to answer.

The exact API and query data structure remain Open.

### 6.2 Result domain

The conceptual result domain is:

| Result | Meaning | Optimization use |
|---|---|---|
| MustAlias | Same relevant location/range is proven | May combine reasoning only under the exact query semantics |
| PartialAlias | Overlap is proven, but ranges differ | Must preserve overlapping effects |
| NoAlias | Disjointness is proven for the query scope | May support transformations that require disjointness |
| MayAlias | Overlap cannot be ruled out | Treat as potentially overlapping |
| Unknown | Evidence/query cannot be evaluated reliably | Treat conservatively |

Whether MayAlias and Unknown are distinct lattice elements is Open. NoAlias must never be used as a synonym for “not observed to alias.”

### 6.3 Query-specific guarantees

A result for two pointer values is not automatically a result for all accesses derived from them. A result for fixed byte ranges is not automatically valid for a wider access, a different program point, a different object lifetime, or a different layout environment.

The result must state or imply a precisely bounded scope.

## 7. Evidence sources and authority

Potential evidence sources include:

- validated distinct Memory Object identities;
- valid pointer provenance and derivation constraints from CYR-DOC-0090;
- validated non-overlapping byte ranges;
- source-level Place/borrow facts from CYR-DOC-0083;
- known access extents and layout facts from CYR-DOC-0094;
- function effect and call summaries, when their contracts are validated;
- escape/capture and lifetime information;
- CFG and dominance facts from CYR-DOC-0091;
- explicit language or FFI guarantees from their owning specifications.

Evidence must retain its authority and dependencies. An analysis must not manufacture provenance, lifetime, exclusivity, or access permission.

### 7.1 Ownership and borrowing

Ownership and borrow checking define semantic permissions and lifetimes. Alias analysis may consume those facts as evidence, but must not independently declare a mutable/shared borrow legal or change a borrow's lifetime.

A NoAlias fact derived from borrow information is valid only for the region and assumptions covered by that borrow proof. Reborrow, escape, suspension, calls, and other relevant transitions may invalidate or narrow the fact.

### 7.2 Pointer provenance

Pointer provenance and address derivation are owned by CYR-DOC-0090 and the language memory model. Alias analysis may use provenance to distinguish possible objects/ranges only when the provenance evidence is valid.

Unknown provenance does not prove that two pointers alias, but it prevents a NoAlias conclusion that depends on distinguishing their targets.

### 7.3 Type and layout

Type IDs and type inequality are not alias proofs. Layout facts may support range calculations only when the relevant type/layout environment and version are valid.

## 8. Mod/Ref and effect reasoning

### 8.1 Conceptual Mod/Ref outcomes

For a queried location, an operation may be classified as:
- NoModRef — proven neither to read nor modify the location;
- Ref — may read but does not modify;
- Mod — may modify but does not read;
- ModRef — may both read and modify;
- Unknown — effects cannot be bounded.

The exact bitset/API representation is Open. Unknown must be treated conservatively.

### 8.2 Operation effects

Memory effects must come from the IR operation contract and validated summaries. The absence of an effect annotation is not proof of purity or NoModRef.

Operations that may allocate, free, reallocate, capture pointers, invoke callbacks, access global state, or interact with external/runtime state require appropriate effect treatment.

### 8.3 Calls

A call may affect memory reachable through arguments, globals, captured state, runtime state, or external interfaces. A call summary may narrow this only when:
- the callee identity and summary are valid;
- indirect-call target sets are sufficiently bounded;
- effects and escape behavior are represented;
- FFI/external behavior is covered by an explicit contract;
- summary dependencies remain current.

An absent or stale summary must not be interpreted as a pure call.

## 9. Memory dependence

### 9.1 Dependence categories

The analysis may identify:
- read-after-write (RAW / true dependence);
- write-after-read (WAR / anti-dependence);
- write-after-write (WAW / output dependence);
- read-after-read (RAR), where relevant to ordering or observability;
- unknown or external dependence.

The categories describe possible memory interaction, not a complete scheduling policy.

### 9.2 Dependence query

A dependence query must consider:
- possible alias/overlap;
- access kind and extent;
- control-flow reachability and ordering;
- operation effects and call behavior;
- memory ordering/atomic/volatile rules, when defined by their owning specification;
- object lifetime and provenance;
- exceptional, cleanup, and other control-flow edges where they affect execution.

### 9.3 Ordering

A NoAlias result may remove a dependence caused solely by overlapping storage, but it does not remove unrelated ordering constraints, side effects, synchronization, exceptions, or observable behavior.

This document does not define whether a particular pair of operations may be reordered. That legality belongs to CYR-DOC-0092 and the language/IR effect and concurrency contracts.

### 9.4 Memory SSA boundary

Memory SSA, memory tokens, access graphs, dependence graphs, and sparse representations are candidate implementation models, not approved choices in this specification.

Any selected representation must preserve the observable effects and dependencies required by the IR semantics. Its identity model and update rules must be specified before it becomes normative.

## 10. Interprocedural and escape reasoning

Interprocedural analysis may refine alias and Mod/Ref information using validated function summaries, call graph information, parameter escape facts, global access sets, and return-value provenance.

The analysis must conservatively handle:
- indirect calls and unresolved targets;
- callbacks and re-entrant calls;
- FFI and external functions;
- function pointers or dynamic dispatch;
- captured references and closures;
- global or thread-local state;
- runtime-managed objects and reflection;
- pointer values stored into externally visible memory.

No assumption that a function cannot retain or mutate a pointer may be made without an owning contract or valid summary.

## 11. CFG and temporal validity

Alias relations can be path- and program-point-sensitive. A fact established on one CFG path is not automatically valid on another path or after a merge.

The analysis may use reachability, dominance, post-dominance, loop, and edge-kind information from CYR-DOC-0091. It must account for:
- branch-specific facts and merge points;
- loops and repeated dynamic instances;
- exceptional/unwind and cleanup paths;
- suspension/resumption and cancellation paths once those semantics are defined;
- object lifetime transitions and calls.

Path-sensitive facts must be joined conservatively at control-flow merges. The exact join lattice and precision policy are Open.

## 12. Analysis dependencies and invalidation

### 12.1 Dependency record

Every reusable result must be associated with the facts on which it depends, potentially including:
- IR function/module revision;
- queried instruction and location identities;
- pointer/provenance derivation facts;
- object identity and lifetime facts;
- access extents and layout environment/version;
- CFG revision and relevant edge policy;
- call graph and effect-summary versions;
- ownership/borrow proof versions;
- analysis algorithm/configuration version.

This list is a minimum conceptual checklist, not a finalized cache key.

### 12.2 Invalidation triggers

A result must be invalidated or revalidated when a transformation changes any dependency that could affect it, including:
- pointer/address derivation or provenance;
- Memory Object identity, allocation, lifetime, or reuse;
- access kind, extent, offset, or alignment;
- escape/capture behavior or call targets;
- function effects or summaries;
- type/layout environment or representation;
- CFG edges, reachability, dominance, or relevant path conditions;
- ownership, borrow, Move, initialization, or Drop facts;
- memory ordering or operation effects.

### 12.3 Preservation

A transformation may preserve a result only when it can demonstrate that the result's full dependency set and scope remain valid. Keeping the same SSA ID or instruction position is not sufficient.

If preservation cannot be proved, the analysis must be invalidated and recomputed or downgraded to a conservative result.

## 13. Optimizer integration

CYR-DOC-0092 owns optimization legality and pass-manager behavior. This document supplies alias and memory-dependence facts; it does not authorize a transformation by itself.

An optimization may use NoAlias or NoModRef only if:
1. the query scope matches the transformed operations;
2. all evidence is valid at the relevant program points;
3. no unmodeled effect or ordering constraint blocks the transformation;
4. the transformation preserves ownership, provenance, lifetime, initialization, Drop, and observable behavior;
5. the result is invalidated or updated if the transformation changes its dependencies.

Examples of potentially supported transformations, once their independent legality contracts are defined, include load/store forwarding, dead-store elimination, redundant-load elimination, loop memory-dependence reasoning, and memory-operation scheduling.

These examples do not assert that any such optimization is implemented or currently legal in every case.

## 14. Smart Passing integration

The accepted project-level architecture specifies Smart Passing as a separate internal system package with an independently testable boundary, intended to ship with the Cyrastra compiler. The existence of a separate package codebase or an implementation is not established by the available repository evidence. Its detailed API, Physical Passing Plan format, compiler validation interface, pipeline placement, and physical linkage remain open.

For Smart Passing:
- semantic ownership/borrow/move/copy meaning remains authoritative in the compiler and language contracts;
- alias and memory-dependence evidence may be supplied as validated analysis inputs;
- the package may not infer a new semantic borrow, lifetime, exclusivity, or NoAlias guarantee merely to justify a preferred physical passing strategy;
- any Physical Passing Plan that depends on disjointness or non-escape must identify the evidence and validity conditions;
- the compiler validates the plan against current IR, ownership, provenance, layout, ABI, and alias-analysis facts before lowering;
- plan preservation/invalidation must follow the dependency rules in §12.

This section does not define the Smart Passing API or choose static/shared/internal linkage.

## 15. Diagnostics and failure behavior

An analysis failure, unsupported construct, stale summary, or missing evidence must produce a conservative result or an explicit analysis diagnostic. It must not silently produce an optimistic NoAlias/NoModRef result.

Diagnostics should identify the query or transformation that required stronger evidence and, where practical, the missing or invalidated dependency. Exact diagnostic IDs and user-facing wording are Open.

A conservative fallback may reduce optimization quality but must preserve program semantics.

## 16. Verifier and conformance requirements

A conforming analysis/verifier implementation must eventually test at least:

1. Distinct SSA IDs are not treated as proof of distinct storage.
2. Distinct pointer expressions may still alias.
3. Distinct field paths are not assumed disjoint without root and layout evidence.
4. Multiple allocations from one site are not conflated as one object.
5. Distinct live object identities can support NoAlias only under a valid identity/lifetime contract.
6. Overlapping and disjoint byte ranges are classified correctly when bounds and provenance are known.
7. Unknown provenance does not produce optimistic NoAlias.
8. Type inequality does not produce NoAlias.
9. Mod/Ref summaries are conservative for unknown calls and external functions.
10. Stale call summaries are rejected or invalidated.
11. CFG path facts are not incorrectly generalized across merges.
12. Memory dependence considers access kinds and extents.
13. Atomic/volatile/order constraints are not inferred from alias results.
14. IR transformations invalidate dependent alias and memory-dependence results.
15. Ownership/borrow facts are consumed only within their valid proof scope.
16. Smart Passing plans cannot rely on stale or fabricated alias evidence.
17. Unknown analysis outcomes preserve correctness through conservative fallback.

These are required test categories; no implementation or passing test suite is claimed.

## 17. Cross-specification authority map

| Concern | Normative owner |
|---|---|
| Source ownership, borrow, Move, initialization, Drop | CYR-DOC-0083 and source ownership specifications |
| Frontend-to-IR preservation of semantic facts | CYR-DOC-0088 |
| SSA values, instructions, effects, and core IR model | CYR-DOC-0089 |
| Memory objects, addresses, pointer provenance, access evidence | CYR-DOC-0090 and language memory model |
| CFG, reachability, dominance, edge semantics | CYR-DOC-0091 |
| Alias relations, Mod/Ref, memory dependence | **This specification (CYR-DOC-0093)** |
| IR types, layout, offsets, layout environment | CYR-DOC-0094 |
| ABI and call-boundary classification | CYR-DOC-0095 |
| Target legalization and machine-level lowering | CYR-DOC-0096 |
| Optimization legality, pass manager, preservation protocol | CYR-DOC-0092 |
| Smart Passing architecture and formal passing semantics | CYR-DOC-0074 and accepted project-level package decision |

Where scopes overlap, the listed owner controls its domain. Alias analysis consumes facts from other owners; it does not redefine them.

## 18. Open decisions

The following decisions remain Open and must not be treated as approved merely because this document names them.

- **ALIAS-001:** Whether MayAlias and Unknown are separate result states or one conservative state.
- **ALIAS-002:** Exact alias-query API and location descriptor schema.
- **ALIAS-003:** Memory Object identity and lifetime-token representation.
- **ALIAS-004:** Whether range analysis is byte-based, typed, symbolic, or hybrid.
- **ALIAS-005:** Symbolic offset expression language and overflow semantics.
- **ALIAS-006:** Treatment of zero-sized objects and address identity.
- **ALIAS-007:** Field-sensitive analysis eligibility and aggregate representation exceptions.
- **ALIAS-008:** Union/overlapping-field and interior-mutability modeling.
- **ALIAS-009:** Integration of Place overlap facts with pointer-derived memory locations.
- **ALIAS-010:** Provenance representation consumed by alias analysis.
- **ALIAS-011:** Treatment of integer/pointer conversions and provenance loss.
- **ALIAS-012:** Escape/capture lattice and external visibility model.
- **ALIAS-013:** Function effect and Mod/Ref summary schema.
- **ALIAS-014:** Indirect-call target-set precision and fallback policy.
- **ALIAS-015:** Interprocedural analysis scope and recursion handling.
- **ALIAS-016:** Memory SSA versus alternative dependence representations.
- **ALIAS-017:** Dependence graph identity and incremental update model.
- **ALIAS-018:** Path-sensitive alias fact lattice and CFG merge policy.
- **ALIAS-019:** Loop-carried dependence representation.
- **ALIAS-020:** Exceptional, cleanup, suspension, and cancellation edge treatment.
- **ALIAS-021:** Atomic, volatile, fence, and synchronization integration with concurrency contracts.
- **ALIAS-022:** Analysis preservation API and transformation invalidation granularity.
- **ALIAS-023:** Analysis cache keys, versioning, and cross-session reuse.
- **ALIAS-024:** Precision/performance budgets and required fallback thresholds.
- **ALIAS-025:** Alias evidence schema and validation boundary for Smart Passing.
- **ALIAS-026:** Whether alias analysis is a compiler-owned service, standalone package, or set of pass-local analyses.
- **ALIAS-027:** Required diagnostic taxonomy and stable diagnostic identifiers.
- **ALIAS-028:** Target-independent versus backend-specific alias facts and legalization boundary.

## 19. Cross-specification review

Reviewed against the available v0.2 drafts and repository records for CYR-DOC-0083, 0084, 0088, 0089, 0090, 0091, 0094, 0095, and 0096, plus the surviving summaries for CYR-DOC-0027, 0050, 0051, and 0074.

**Result:** no direct contradiction was identified in the available material. This is provisional consistency, not a complete compatibility proof. The full originals of several source specifications are unavailable, and the optimizer contract CYR-DOC-0092 has not yet been authored as a standalone replacement.

### Findings

- **CF-0093-01 — SSA identity:** consistent with CYR-DOC-0089; SSA identity is not storage identity.
- **CF-0093-02 — Pointer/provenance boundary:** consistent with CYR-DOC-0090; alias analysis consumes provenance and does not create access authority.
- **CF-0093-03 — Place/borrow authority:** consistent with CYR-DOC-0083; source overlap and borrow legality remain outside alias-analysis authority.
- **CF-0093-04 — CFG scope:** consistent with CYR-DOC-0091; path-sensitive facts require explicit scope and conservative joins.
- **CF-0093-05 — Type/layout boundary:** consistent with CYR-DOC-0094; type inequality alone is not a no-alias proof.
- **CF-0093-06 — ABI boundary:** consistent with CYR-DOC-0095; call-boundary representation does not independently establish alias facts.
- **CF-0093-07 — Codegen boundary:** consistent with CYR-DOC-0096; target lowering consumes validated facts but does not redefine target-independent alias semantics.
- **CF-0093-08 — Optimizer dependency:** CYR-DOC-0092 must own transformation legality and pass-manager invalidation; exact preservation protocol remains pending.
- **CF-0093-09 — Smart Passing:** the accepted package architecture is compatible at the boundary level; evidence schema and compiler validation API remain open.

### Gaps and dependencies

- **GAP-0093-01:** CYR-DOC-0092 must define how analyses are registered, queried, preserved, invalidated, and recomputed across passes.
- **GAP-0093-02:** CYR-DOC-0090 must finalize provenance facts and their identity/lifetime validity model.
- **GAP-0093-03:** CYR-DOC-0094 must define stable layout/range facts before precise field/byte-range analysis can be normative.
- **GAP-0093-04:** CYR-DOC-0091 and the control-flow/runtime contracts must define exceptional and suspension edge semantics.
- **GAP-0093-05:** Language memory/concurrency specifications must define atomic, volatile, and synchronization behavior before dependence-based reordering can rely on them.
- **GAP-0093-06:** Smart Passing v0.2 must define the evidence handoff and validation boundary without granting the package semantic authority.
- **GAP-0093-07:** Call effects, FFI escape behavior, and callback semantics need authoritative summaries/contracts.

## 20. Required follow-up

1. Reconcile this specification with the existing CYR-DOC-0092 v0.2 pass-manager and analysis-preservation draft, especially §12.
2. Reconcile this specification with the full CYR-DOC-0090 and CYR-DOC-0094 contracts after their open decisions are reviewed.
3. Define the language-level provenance and concurrency contracts required for sound memory reasoning.
4. Define the compiler/Smart Passing evidence handoff and validation API.
5. Derive executable conformance tests before claiming implementation readiness.

## 21. Changelog and recovery record

### v0.2 — 2026-12-19

- Created as a new edition after the owner-declared loss of the original v0.1.
- Authored from surviving registry and archive integration summaries; not represented as a reconstruction.
- Established conservative alias-result and memory-dependence boundaries.
- Added explicit evidence, scope, invalidation, Mod/Ref, call, CFG, optimizer, and Smart Passing integration requirements.
- Added ALIAS-001…ALIAS-028 as Open decisions.
- Added provisional cross-specification review and explicit unresolved dependencies.
- No implementation or conformance-test completion is claimed.
