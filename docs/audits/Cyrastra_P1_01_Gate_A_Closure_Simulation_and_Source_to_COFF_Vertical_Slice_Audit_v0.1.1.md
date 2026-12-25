# Cyrastra P1-01 — Gate A Closure Simulation and Source-to-COFF Vertical-Slice Audit

**Document ID:** CYR-P1-01-GATE-A-CLOSURE-SIMULATION  
**Version:** 0.1.1  
**Date:** 2026-12-25  
**Status:** Engineering simulation / Proposed — non-normative; no owner decisions approved  
**Branch:** `develop`  
**Inputs:** CYR-SPEC-P1-01 v0.1.0; Grammar Candidate v0.1.1; Consolidated Gate A Owner Decision Agenda v0.1.0; Gate B Evidence Producer Authority Matrix v0.1.0; Evidence Lifecycle and Invalidation Contract Proposal; Frontend Fact Dependency Graph and Stage Barriers Proposal; Identity/Snapshot/VLU contradiction audit; Conformance Fixture Matrix v0.1.9.

## 1. Executive result

A coherent *candidate* P1-01 vertical slice can be described from source bytes to one Windows x86-64 COFF object, but it is not yet a closed or implementable contract. The simulation confirms that the narrowest candidate profile can be internally coherent if the owner selects a mutually consistent set of rules and if the required source evidence is explicit, complete, snapshot-bound and fail-closed.

The simulation produced six principal conclusions:

1. The source-to-object pipeline must be staged as a dependency graph, not as an assumed linear list of compiler passes. Binding, type, call-graph, source-CFG, effect/normal-return, Place/Cleanup proofs and VLU have distinct inputs and authority.
2. The current EBNF permits empty parameter and argument lists, while the candidate return-expression language has no terminal producer. Under the candidate exclusions, a zero-parameter function cannot be a valid finite acyclic call-graph leaf. This remains an owner decision, not an automatic correction.
3. Acyclicity alone does not prove normal return. However, an inductive proof is possible for the narrow profile if all call targets are internal, every function has exactly one admitted return operand, leaf functions return a parameter, and every admitted operation has a closed no-hidden-exit contract. Callee effect/normal-return evidence must still be explicit and current.
4. Logical result provenance must be tracked separately from physical ABI return transport. In an acyclic chain, source value provenance can be composed through ordered parameter-to-argument mappings; ABI lowering then independently classifies the physical result.
5. The COFF-only milestone can stop after object emission. It must not silently imply executable linking, entry-point creation, runtime startup, or process execution.
6. The current documents provide most of the required layer boundaries, but they do not yet constitute an approved operational contract. Gate A and Gate B remain Open; no source frontend or source-to-IR implementation is authorized.

**No normative clause, owner decision, implementation milestone or conformance pass is created by this simulation.**

## 2. Simulation assumptions — all conditional

For the purpose of testing consistency, this audit uses the following candidate profile. None of these assumptions is promoted to Accepted by this document.

- One physical source file is one compilation unit.
- The P1-01 milestone emits a Windows x86-64 COFF object only.
- Only ordinary free functions are admitted.
- Parameters and results use one canonical signed 64-bit source type, subject to closure of GA-05 D01–D12.
- Parameter/result annotations are explicit; no inference or implicit conversion.
- Function names are unique in the unit; parameters are unique within each function.
- All declarations are collected before body binding; same-unit forward calls are permitted.
- Calls are direct, same-unit, statically resolved and exact-arity/exact-type.
- Call arguments are parameter references only; nested calls as arguments are excluded.
- Each function has exactly one return; the operand is either a parameter reference or a direct-call result.
- No local declarations, literals, operators, casts, branches, loops, exceptions, external functions, async operations or cleanup constructs are admitted.
- The call graph is acyclic.
- All semantic facts and proofs are bound to one immutable compilation snapshot and validated for freshness.
- The ABI profile is selected and versioned separately from source-language semantics.
- Unknown, missing, stale, contradictory or foreign evidence fails closed.

If the owner selects a different option for any coupled decision, this simulation must be rerun against that exact option set.

## 3. Vertical-slice execution model

The following is a dependency-oriented stage model. It does not prescribe concrete pass IDs, APIs, schemas or threading.

| Stage | Required work | Authoritative result | Barrier / rejection condition |
|---|---|---|---|
| 0. Invocation and snapshot | Capture exact source bytes, source-unit identity, compiler/spec/profile configuration and immutable snapshot identity | CompilationSnapshotId and compatibility context under CYR-DOC-0086 | Reject mixed or incompatible source/config revisions |
| 1. Lexing and parsing | Tokenize approved lexical inventory and build syntax/recovery representation | Syntax tree and source provenance under approved grammar/lexical contract | Reject malformed syntax, invalid encoding or unapproved recovery state |
| 2. Declaration collection | Collect every function declaration in the one source unit | Complete declaration inventory and context-qualified declaration identities | Reject duplicate/invalid declarations; no body binding against partial inventory |
| 3. Binding and call resolution | Resolve parameter references and direct callees to exact declarations | Binding facts, callee identity and complete call edges | Reject unresolved, foreign, invalid or ambiguous references |
| 4. Source typing | Validate exact annotations, parameter/result positions and call argument/result compatibility | Canonical SourceTypeId facts and logical source signatures | Reject missing, unknown or mismatched type facts; never infer from LLVM types |
| 5. Call-graph validation | Construct complete resolved graph and apply owner-selected recursion policy | Snapshot-bound call graph and cycle verdict | Reject incomplete graph; apply cycle rule only if approved |
| 6. Source CFG and return analysis | Represent each function's admitted control-flow and exit behavior | Source CFG, reachability and explicit exit facts | Reject unsupported or incomplete control flow |
| 7. Effects and normal-return | Compute or prove effects, divergence and normal-return summaries using call dependencies | Producer-owned, dependency-complete effect/termination facts | Unknown, stale or incomplete callee evidence cannot authorize continuation |
| 8. Place and cleanup applicability | Produce Place/ownership facts or a valid non-applicability proof; separately prove cleanup/Drop non-applicability | Independently validated Place and Cleanup evidence | One proof cannot substitute for the other; missing proof rejects VLU |
| 9. Profile conformance and VLU | Validate exact admitted construct coverage and all required source facts as one coherent boundary | Atomic VLU acceptance result | Reject entire handoff on any missing, stale, foreign, contradictory or unknown required fact |
| 10. Source-to-IR lowering | Map source entities to logical IR while recording preserve/recompute/invalidate disposition and provenance | Logical IR plus source-to-IR mapping evidence | Reject silent fact loss or identity conflation |
| 11. Logical IR verification | Verify IR identities, types, SSA/uses, operations, calls, terminators, CFG and provenance | Verified logical IR result under owning IR authorities | Reject malformed or stale IR and dependent analysis claims |
| 12. Target ABI classification | Classify physical arguments and results under the selected Windows x64 ABI/toolchain profile | Versioned physical call classification | Reject unknown, unsupported or stale ABI profile; no physical call emission without classification |
| 13. Backend/object emission | Lower verified logical IR and ABI calls through the selected LLVM backend and emit COFF | One object artifact plus build diagnostics/metadata | No executable/runtime startup claim; no object on failed required validation |

The stage model deliberately separates source semantic facts from the components that schedule, validate, preserve or consume them. CYR-DOC-0085 coordinates frontend fact lifecycle; CYR-DOC-0086 owns snapshot identity/compatibility; CYR-DOC-0088 owns the lowering/VLU boundary; logical IR, CFG, Smart Passing and ABI remain under their respective authorities.

## 4. Worked source-shape simulation

The following is illustrative candidate syntax only. It is not approved grammar and is not an executable fixture.

```text
function leaf(value: Int64) returns Int64 {
    return value
}

function relay(input: Int64) returns Int64 {
    return leaf(input)
}
```

Conditional interpretation:

1. Lexer/parser recognize two function declarations under the approved grammar.
2. Declaration collection assigns distinct snapshot-local declaration identities.
3. Binding resolves `value`, `input` and `leaf` to exact declaration/parameter identities.
4. Type analysis assigns the canonical source type identity to both parameters, both declared results, the argument and the call result.
5. Call graph contains one edge `relay -> leaf`; it is acyclic.
6. `leaf` has a parameter-reference return. Under the closed effect model, this is the base case for normal return.
7. `relay` returns the result of `leaf(input)`; normal-return evidence is derived from the exact current summary for `leaf`, not from graph acyclicity alone.
8. Source result provenance is composed: `relay`'s result originates from `input`, through the argument mapping to `leaf.value`, then through `leaf`'s parameter return.
9. PlaceNonApplicability and CleanupNonApplicability require separate complete proofs for the admitted source inventory and every admitted exit.
10. VLU validates all required facts atomically. Lowering maps source type identity to a logical IR type without treating an LLVM carrier or ABI class as the source type.
11. Logical IR verification validates the call and return. ABI classification independently determines physical parameter and result transport.
12. Backend emission may produce a COFF object. This does not link an executable or establish a runtime entry point.

The example demonstrates a candidate composition only. It does not settle exact SourceTypeId schema, argument evaluation order, ABI profile version, object symbol policy, diagnostics, or proof schema.

## 5. Call-graph and normal-return proof simulation

### 5.1 What acyclicity establishes

A complete acyclic direct-call graph permits a topological ordering of functions. It does not, by itself, establish that any function returns normally. A callee could have unknown effects, divergence, exceptional exits or missing proof.

### 5.2 Candidate inductive proof for the narrow profile

If the owner approves all relevant restrictions, a stronger proof can be structured by induction over reverse topological order:

- **Base case:** a function whose sole return operand is a parameter reference has no further source-level call dependency. Its normal-return conclusion is valid only if the approved operation/runtime contract excludes hidden language-level divergence, panic, throw, unwind and cleanup effects for this operation.
- **Inductive step:** a function whose sole return operand is a direct call may be proven to return normally only when its exact callee identity has a current, complete normal-return summary and the call operation itself has no additional unmodeled exit.
- **Graph completeness:** every call edge and callee declaration must be resolved in the same compatible snapshot; no external or unresolved target may enter the proof.
- **Proof freshness:** a source edit, binding change, call-graph change, CFG/effect producer change or callee-summary change invalidates every transitive dependent summary.
- **Unknown state:** missing, Unknown, Unsupported, Invalid, Stale and Contradictory must remain distinct non-success states; none may be converted into a normal-return verdict.

This is a proof strategy proposal, not an approved GA-13 route. It depends on GA-06/07/08/09/13 and the Gate B source CFG/effect producer contracts.

### 5.3 Zero-parameter contradiction

The candidate grammar currently permits an empty parameter list and an empty call argument list. But the candidate return operand can only be a parameter reference or a direct call; literals and other terminal producers are excluded.

Under a finite acyclic call graph:
- a zero-parameter function cannot return a parameter reference;
- if it returns a zero-argument call, the callee must also have zero parameters under exact arity;
- following such calls must eventually reach a leaf in a finite DAG;
- that leaf still has no parameter reference or other terminal producer to return.

Therefore no zero-parameter function can form a valid finite acyclic call chain under the remaining candidate restrictions. This is stronger than a parser consistency issue: it is a semantic impossibility result for the combined candidate profile.

The owner must explicitly choose between (a) requiring non-empty parameter and argument lists for this profile, or (b) admitting a terminal value producer and defining its type/value semantics. Neither choice is made here.

## 6. Source result provenance versus physical ABI result

These are separate contracts and must not be collapsed.

| Question | Owning layer | Example |
|---|---|---|
| Which source parameter/value does this function logically return? | Source semantic/type/call-result provenance | `relay` returns the value mapped from its `input` parameter |
| Which logical IR value represents the return? | Logical IR identity/structure and IR type authority | A return operand/value ID in the function's IR |
| How is the logical result physically transported at a call boundary? | ABI classification and backend lowering | Register/stack/hidden-result classification as required by the selected ABI |
| Is an optional non-call transfer optimization legal? | Smart Passing contract and compiler-owned PPP validator | Only at an explicitly admitted non-call transfer boundary |

A source result provenance fact must not be overwritten by ABI classification. An LLVM carrier type does not establish source Type identity. Smart Passing does not own ordinary physical call-result extraction under the current authority proposal.

## 7. Snapshot and invalidation simulation

The same source bytes can be compiled under different target/ABI configurations. Source semantic facts should remain reusable only where their declared dependency closure proves target independence.

| Mutation | Facts that must be invalidated/recomputed | Facts that may remain valid, with proof |
|---|---|---|
| Source bytes change | Syntax, declaration inventory, binding, types as affected, call graph, source CFG/effects, Place/Cleanup proofs, profile conformance, VLU, lowering and all downstream dependents | Only facts whose exact dependency closure excludes the changed region and whose incremental reuse contract is approved |
| Function/parameter declaration changes | Declaration identities, affected bindings, call edges, signatures, types, CFG/effects and downstream proofs | Unrelated facts only with complete dependency tracking and stable snapshot compatibility |
| Call target changes but signature remains equal | Callee identity, call graph, transitive effects/normal-return, result provenance, dependent lowering/IR and validation | Equal logical signature may remain reusable as a signature fact; it does not preserve callee identity |
| Source type/profile rule changes | Source typing, signatures, conversions/compatibility, dependent CFG/effects and lowering | Lexical facts may remain valid if the grammar/lexical configuration is unchanged |
| Target ABI profile/data layout/toolchain changes | ABI classification, physical call lowering, target-dependent PPP verdict and object artifact | Source syntax, binding, source Type identity, target-independent logical signature and source CFG/effects, if their dependency declarations exclude target settings |
| LLVM/backend version changes | Backend compatibility checks, target lowering and object artifact; any ABI evidence whose fingerprint includes the changed toolchain | Source semantics and logical IR may remain valid if their own compatibility contracts allow it |
| Frontend producer implementation/version changes | Facts produced by that authority and all transitive dependents unless compatibility/preservation is explicitly proven | Independent facts from other producer authorities only if no dependency edge exists |

No hash format, canonical serialization, revision protocol, cache key or incremental algorithm is selected by this audit. CYR-DOC-0086 owns snapshot identity; CYR-DOC-0085 owns frontend fact lifecycle/invalidation; fact-specific producers own semantic results.

## 8. Object-boundary simulation

For the COFF-only candidate milestone, the acceptance boundary is:

- all required source and Gate B evidence is complete, current and accepted;
- source errors or internal verification failures prevent object publication;
- every function/call is lowered using the approved logical IR and target ABI contracts;
- backend output is a COFF object for the selected Windows x86-64 target;
- any temporary/intermediate files remain in the compiler's internal build area according to the eventual driver contract;
- no final executable, entry point, runtime startup or process execution is implied.

The exact object naming, atomic publication, diagnostic exit codes, debug information and linker handoff remain separate driver/toolchain decisions. They must not be invented by the grammar or source Type contract.

## 9. Findings and required disposition

| Finding | Result | Required action | Owner / dependency |
|---|---|---|---|
| SIM-01 — stage order is authority-sensitive | One linear pass list hides separate producers, validators and lifecycle coordinators | Close the frontend dependency and evidence lifecycle contracts before implementing orchestration | CYR-DOC-0085/0086; Gate B |
| SIM-02 — empty-list profile is semantically impossible | A zero-parameter call chain has no terminal producer under the current candidate restrictions | Owner must select non-empty lists or add a terminal producer; update EBNF, semantics and fixtures together | GA-05/06/07/08/09/12/13 |
| SIM-03 — acyclicity is insufficient by itself | Unknown callee effects or normal-return evidence can invalidate continuation | Select a GA-13 route and require explicit, transitive, snapshot-bound normal-return evidence | GA-06/08/09/13; CFG/effect authorities |
| SIM-04 — result provenance needs compositional mapping | A direct-call result is not just a type; the logical source value's parameter provenance traverses argument mappings | Close call/result provenance and lowering preservation contracts; keep ABI transport separate | GA-05/06/09; CYR-DOC-0088/0089/0094/0095 |
| SIM-05 — Place and cleanup proofs remain independent | A source scalar label or Place proof cannot prove absence of cleanup obligations | Select exactly one PlaceNonApplicability producer and separately select CleanupNonApplicability proof authority | GA-05 D09; PLACE decisions; Gate B |
| SIM-06 — VLU must be atomic and fail-closed | Partial or mixed-generation facts could otherwise cross the frontend/IR boundary | Close producer completeness, snapshot compatibility, publication and invalidation rules | CYR-DOC-0085/0086/0088 |
| SIM-07 — target-only changes must not contaminate source semantics | A single target-inclusive snapshot key can over-invalidate source facts; an under-specified key can mix incompatible facts | Separate snapshot identity from dependency-scoped compatibility; target-only invalidation begins at ABI/target-dependent layers | CYR-DOC-0086/0095; ABI decisions |
| SIM-08 — COFF-only output must be explicit | Object emission is not executable linking or runtime startup | Keep GA-01 milestone boundary explicit in source spec, driver and CI acceptance | GA-01; toolchain contract |
| SIM-09 — empty source unit remains open | EBNF admits zero declarations, but output/acceptance of an empty compilation unit is not fully selected | Owner must decide whether empty unit is valid and whether it yields an empty COFF object or a diagnostic/no artifact | GA-01/16; P1-LEX-006 |
| SIM-10 — diagnostics/output gating is part of the vertical slice | A correct semantic rejection is insufficient if partial object output or unstable source locations leak | Close diagnostic identity, coordinates, deterministic ordering, recovery and object-publication gating | GA-16; CYR-DOC-0008/0084/0085/0086/0088 |

## 10. Required owner decisions before a conforming vertical slice

1. **GA-01/02/03/04/10/11/12/15:** approve the exact milestone, one-file scope, admitted declarations, annotation/conversion rules and exclusions.
2. **GA-14 plus lexical LEX decisions:** approve namespace/lookup, declaration identity lifetime, encoding, identifier and coordinate contracts.
3. **GA-05 D01–D12:** approve exact source Type identity, value domain, legal positions, transfer, result provenance, Place/Cleanup obligations and target independence.
4. **GA-06/07/08/09/13:** select one coherent call/forward-reference/recursion/return/effect bundle, including empty-list policy and normal-return proof route.
5. **GA-16:** approve stable diagnostic contract, source coordinates, recovery and object-output gating.
6. **Gate B:** close logical IR, source-to-IR mapping, CFG/effects, Place/Cleanup, VLU, evidence lifecycle, ABI and explicit Smart Passing route before the corresponding implementation boundary.

No item above is silently resolved by this simulation.

## 11. Fixture coverage

Conformance Fixture Matrix v0.2.1 (with the original v0.2.0 content retained) records four composition-level scenarios:

- **P1-E2E-001:** minimal one-function source-to-COFF positive path;
- **P1-E2E-002:** acyclic call chain and compositional source result provenance;
- **P1-E2E-003:** unknown/stale normal-return evidence negative path;
- **P1-E2E-004:** empty-list/terminal-producer contradiction.

The matrix retains all 133 previous IDs and contains 137 unique scenarios. All 137 remain **Blocked**. No fixture has test code or pass evidence.

## 12. Non-claims and status

- This document is a simulation, not an executable compiler test or formal proof artifact.
- Candidate source examples are not approved syntax.
- No GA or Gate B decision is accepted, rejected or deferred by this document.
- Gate A and Gate B remain Open.
- CYR-SPEC-P1-01 remains v0.1.0; no normative v0.2.0 is published.
- No Lexer/Parser, typed frontend, source-to-IR or source-to-COFF implementation is authorized.
- Stage 0 bootstrap infrastructure remains the only completed implementation milestone.
- Compiler implementation progress remains **1/10 (10%)**.

## 13. Changelog

- **0.1.1 — 2026-12-25:** Reconciles the fixture reference to Conformance Fixture Matrix v0.2.1, which preserves the four end-to-end scenarios and explicitly records its 137-scenario version history. No technical finding or owner status changed.
- **0.1.0 — 2026-12-25:** Initial dependency-oriented Gate A closure simulation from source bytes through COFF object emission. Identified the empty-parameter semantic impossibility, conditional inductive normal-return proof requirements, source result provenance/ABI separation, snapshot invalidation boundaries and object-only acceptance boundary. No owner decision or implementation authorization added.


## 14. Current decision reconciliation — 2026-12-25

This simulation predates the accepted ICP-1 D05 and integrated call/return/effect decisions. Its conditional candidate assumptions are now bounded as follows:

- CYR-DEC-GA05-D05-001 accepts only parameter/result Int64 annotations and the ParameterReference/DirectCallResult value-node inventory.
- CYR-DEC-GA-CALL-RETURN-001 accepts direct same-unit calls with ordered ParameterReference-only arguments; complete same-unit declaration collection with forward calls; rejection of every cycle; exactly one return as the only executable body operation; at least one parameter per function; an empty source-effect set; and fail-closed compositional normal-return evidence.
- The previous zero-parameter terminal-producer contradiction is resolved by requiring non-empty parameter lists and exact non-empty call arity. Concrete grammar remains Open.
- Normal-return evidence must remain explicit, current, complete and snapshot-bound. Acyclicity alone is not a proof, and host/environment resource failures are outside the source-level guarantee.
- Independent D09 PlaceNonApplicability and OwnershipCleanupNonApplicability proofs remain mandatory and are not discharged by the call/effect profile.

CYR-SPEC-P1-01 is now v0.8.1. These decisions do not close GA-01…GA-04, GA-10…GA-12, GA-14…GA-16, remaining GA-05 D09/D11/D12 obligations, Gate B effect/CFG/IR/VLU schemas or ABI/Smart Passing. Gate A/B remain Open; no source frontend or source-to-COFF implementation is authorized. Compiler implementation progress remains 1/10 (10%).
