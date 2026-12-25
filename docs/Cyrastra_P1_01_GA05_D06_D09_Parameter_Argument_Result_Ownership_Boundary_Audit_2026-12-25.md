# Cyrastra P1-01 — GA-05 D06–D09 Parameter, Argument, Result & Ownership Boundary Audit

**Document ID:** CYR-P1-01-GA05-TRANSFER-OWNERSHIP-BOUNDARY-AUDIT  
**Version:** 0.1.0  
**Date:** 2026-12-25  
**Status:** Cross-specification engineering audit / Proposed — non-normative; no owner decisions recorded  
**Branch:** `develop`  
**Scope:** Reconcile GA-05 D06–D09 across source parameter bindings, call arguments, logical results, Place/ownership/Drop, typed frontend, logical IR, ABI lowering and Smart Passing.

## 1. Executive conclusion

D06–D09 share a single semantic boundary: source-level values and bindings must have precise language meaning before any physical storage or transfer strategy is selected.

The current accepted directions are not yet closed normative contracts:
- D06: immutable logical by-value parameter binding; exact wording and proof remain Open.
- D07: logical by-value argument transfer; eligible call set and no-borrow/no-retention/no-escape proof remain Open.
- D08: logical by-value result; result provenance and source-visible alias restrictions remain Open.
- D09: no ownership-bearing payload, user Drop or source ownership cleanup for the bounded profile; proof producer and complete proof scope remain Open.

A source-level by-value rule does **not** require a physical byte copy at every boundary. ABI registers, stack slots, indirect transport and backend materialization are implementation mechanisms. They must preserve the logical semantics and must not expose an address or storage identity that the source contract excludes.

The next safe step is owner disposition plus proof-contract closure. This audit does not authorize implementation of parameter/call/result typing, borrow checking or Drop analysis.

## 2. Authority and ownership boundaries

| Concern | Candidate authority | Required separation |
|---|---|---|
| Source parameter/argument/result semantics | CYR-SPEC-P1-01; GA-05 D06–D09 and coupled GA-06/07/08/09/13 | Defines observable language semantics and admitted forms |
| Name/declaration identity and typed semantic facts | CYR-DOC-0003 lineage; CYR-DOC-0025; CYR-DOC-0084 | Produces declaration, binding, parameter and expression facts; must not invent source transfer semantics |
| Place, projections, borrow and ownership facts | CYR-DOC-0083 | Owns Place/borrow/ownership representation and analyses where applicable; its producer role for PlaceNonApplicability is still an owner decision |
| Source CFG, call graph and effects | Source semantic producer authorities; CYR-DOC-0085 lifecycle coordination | Call eligibility, call edges, effects, normal return and CFG are distinct facts |
| Logical call/return values and signatures | CYR-DOC-0089/0091/0094 | Represents logical operands, call results, signatures and CFG; does not encode physical ABI classes as logical types |
| Source-to-IR mapping and preservation | CYR-DOC-0088 | Validates lowering preconditions and semantic preservation; does not originate source facts |
| Physical parameter/result transport | CYR-DOC-0095 | Owns target ABI classification and ordinary call argument/result transport |
| Optional transfer optimization | CYR-DOC-0074 | Smart Passing remains separate and cannot redefine source semantics or replace ABI classification |
| Session/snapshot and evidence lifecycle | CYR-DOC-0086; frontend orchestration CYR-DOC-0085; post-IR lifecycle CYR-DOC-0092 | Owns identity compatibility, freshness, invalidation and publication boundaries |

These documents are new editions or reconstructed contracts where the original v0.1 source was declared lost. This audit does not claim historical recovery or promote any Draft/Proposed specification.

## 3. D06 — immutable parameter binding and storage identity

### 3.1 Semantic question

A parameter declaration introduces a named logical binding to the argument value accepted by the function. The candidate P1-01 direction is immutable and by-value, with no source-observable address or storage identity.

The owner must distinguish:
- **binding immutability:** the parameter name cannot be rebound or assigned;
- **value semantics:** reads denote the logical parameter value;
- **declaration identity:** each parameter has a stable compiler declaration identity within its owning function/snapshot;
- **physical storage:** a backend may use a register, stack slot, spill slot, rematerialized value or other representation;
- **address observability:** whether source code can obtain, compare, retain or otherwise observe a parameter's storage address.

These are not interchangeable. Immutable binding alone does not imply that the backend never writes a spill slot. Conversely, physical materialization does not grant source code an address identity.

### 3.2 Candidate owner questions

1. Is assignment/rebinding to a parameter excluded from P1-01?
2. Are address-taking, address comparison, reference creation, implicit borrowing and storage retention all excluded?
3. Is a parameter reference a value-producing expression only, with no source-level Place semantics?
4. Is ParameterId a declaration identity scoped by function and compilation snapshot, rather than a runtime location?
5. Does the profile admit any operation that can expose or mutate parameter storage indirectly?

The first four align with the existing recommendation, but none is an owner-approved normative clause. The fifth must be answered by the final closed syntax/operation inventory.

### 3.3 Compiler proof obligations

For every admitted parameter reference:
- resolve it to exactly one parameter declaration in the owning function;
- preserve its ParameterId/declaration provenance through typed frontend and lowering;
- reject assignment, rebinding, address-taking, address comparison, reference construction or implicit borrow if excluded by the owner-approved profile;
- reject unresolved or unsupported constructs rather than treating them as ordinary reads;
- prove that no admitted operation exposes parameter storage identity;
- bind the result to the current source snapshot and invalidate it when the declaration, body, binding graph or profile changes.

ParameterId must not be used as a physical register/stack identity. Backend location assignment is a separate, target-dependent artifact.

### 3.4 Non-claims

D06 does not prove:
- function purity;
- absence of side effects from calls;
- normal return;
- absence of divergence, panic, exceptions, unwind or cancellation;
- absence of backend spills or temporary storage.

## 4. D07 — logical by-value argument transfer

### 4.1 Semantic question

D07 concerns the meaning of an argument at a resolved call boundary. It is not a requirement that every argument be copied byte-for-byte. The source contract says what the callee logically receives; ABI lowering determines how the target transports it.

For the bounded P1-01 candidate, a call is only eligible if all coupled call decisions establish:
- a statically resolved in-profile callee;
- exact arity and ordered parameter-to-argument correspondence;
- source-type compatibility under the approved identity/equality rule;
- admitted argument expression forms;
- permitted declaration visibility and recursion/call-graph rules;
- explicit call-effect and normal-return facts wherever downstream reasoning requires them.

No argument may silently acquire a borrow, retained reference or escape contract when those are excluded by the source profile.

### 4.2 Candidate owner questions

1. Is by-value the only source transfer mode in P1-01?
2. Are borrow, reference, pointer, alias-retention and escape semantics all excluded from the admitted profile?
3. Is argument evaluation restricted to the currently proposed parameter-reference forms, or can other value-producing expressions be admitted?
4. Does the call contract require exact ordered mapping to the callee's parameter declarations?
5. Are external, indirect, virtual/dynamic, closure and cross-module calls excluded?
6. Is callee retention forbidden as a source semantic property, or merely unrepresentable in the bounded subset? The normative text must say which.

The call set is coupled to GA-06/07/08/09/13. D07 cannot independently approve a call grammar or evaluation order.

### 4.3 Compiler proof obligations

For every admitted call:
- bind the call expression to one exact callee declaration/function identity;
- prove declaration visibility and call-graph eligibility under the approved profile;
- prove exact arity and positional argument mapping;
- prove each argument's source Type identity equals the corresponding parameter Type under the approved source equality relation;
- prove the admitted argument expression is a value expression, not a Place/reference/borrow;
- prove no excluded borrow, retention or escape capability is introduced by the typed representation or lowering;
- keep call effects, divergence and normal-return facts separate from transfer semantics;
- invalidate call and transfer evidence when callee identity/signature, argument order, argument type, call graph, source snapshot or profile changes.

A complete call graph does not prove no escape. A no-escape proof does not prove normal return. A no-Drop proof does not prove a call is effect-free.

### 4.4 Physical transport boundary

ABI lowering owns ordinary physical argument classification and transport. A backend may choose registers, stack slots, indirect passing or legal materialization as dictated by the target ABI. Such choices cannot:
- change the logical by-value contract;
- create source-visible address identity;
- authorize a source conversion;
- substitute for source type checking;
- be used as proof that no ownership/Drop behavior exists.

Smart Passing may optimize only within its separately approved contract. It cannot replace mandatory ABI classification or manufacture semantic transfer facts.

## 5. D08 — logical result, provenance and aliasing

### 5.1 Semantic question

A function result is a logical value described by the function's source result Type. A result's provenance identifies which admitted source expression produced it. It is not a physical return register, stack slot or hidden ABI pointer.

The existing bounded proposal allows a result to be derived from an admitted parameter reference or a direct-call result. That proposal remains subject to GA-05 D05 and GA-09/13 owner decisions.

The owner must define whether the result:
- is always a logical by-value value;
- can ever denote caller storage, a borrowed Place or a retained reference;
- can alias an input in a way observable under the admitted operations;
- is restricted to the admitted result-expression inventory;
- carries any lifetime/ownership obligation.

### 5.2 Candidate owner questions

1. Is every P1-01 function result logically by-value?
2. Are reference/borrow/Place results and caller-storage references excluded?
3. Is aliasing prohibited as an observable source property, or simply unobservable because the profile admits no operation that can observe it?
4. Is result provenance a typed semantic fact identifying the exact source expression and logical result type?
5. Are direct-call results permitted only under the exact call eligibility/effect contract?
6. Are return, divergence, exception/unwind and cancellation modeled separately from result transfer?

The audit recommends stating observability precisely. Prohibiting every possible physical alias is too strong: two logical values may share immutable backend storage or be rematerialized if no source operation can observe that choice. The source contract should prohibit observable reference/borrow semantics, not dictate physical allocation.

### 5.3 Compiler proof obligations

For every admitted return:
- resolve the return expression and its exact source Type identity;
- record result provenance independently from ABI return location;
- prove the expression belongs to the owner-approved result-expression inventory;
- reject reference/borrow/Place-return forms if excluded;
- prove the logical result does not carry an excluded caller-storage or retained-reference capability;
- validate the return against the function's logical result Type;
- preserve result identity and semantics through source-to-IR lowering;
- invalidate result evidence when the expression, call target, source type, signature, CFG or profile changes.

### 5.4 ABI result ownership

Ordinary call-result extraction by the caller and physical result placement by the callee are ABI-lowering responsibilities under the same logical signature and target ABI profile.

This ownership is independent of Smart Passing:
- a logical IR call result is not an ABI register;
- ABI result classification is not source-level by-value proof;
- SP-031 does not own ordinary call-result extraction or callee ABI return placement;
- any additional Smart Passing optimization at non-call transfer boundaries is a separate decision and requires its own evidence.

## 6. D09 — ownership payload, Drop and cleanup

### 6.1 Semantic question

D09 asks whether the exact closed P1-01 type and operation inventory can carry ownership-bearing payload, require user-defined Drop, or trigger source ownership cleanup.

The proof must be about the admitted semantic type/operation graph, not the current physical representation. An integer-shaped LLVM carrier is not sufficient evidence. A scalar may be wrapped, tagged, associated with cleanup metadata or acquire ownership semantics in another profile; conversely, the P1-01 owner may explicitly exclude those constructs.

### 6.2 Three independent questions

The following must not be collapsed:

1. **PlaceNonApplicability:** whether the admitted construct/profile requires Place and borrow/ownership analysis at all.
2. **Ownership/Drop absence:** whether the exact admitted types and operations contain ownership-bearing payload or user Drop behavior.
3. **CleanupNonApplicability:** whether source ownership cleanup obligations can arise for the admitted function/CFG/exit set.

A proof for one does not prove the others. In particular:
- profile conformance is not automatically a PlaceNonApplicability proof;
- a PlaceNonApplicability proof is not automatically a CleanupNonApplicability proof;
- absence of user Drop does not prove absence of runtime cleanup;
- absence of cleanup does not prove purity or normal return.

### 6.3 Candidate owner questions

1. Which authority produces PlaceNonApplicability: Profile Conformance or Place/Ownership Analysis? The current Gate B register explicitly leaves this open.
2. Which authority produces CleanupNonApplicability, and what exact exit kinds and source constructs must it cover?
3. Does the proof quantify over the complete admitted type graph and all operations reachable in the function, or only declared source types?
4. How are unknown, unsupported, stale, invalid and internal-failure results represented?
5. Can any plugin, metadata, source annotation or downstream backend assert these facts? The recommended answer is no: proof must be compiler-owned and validated against its authoritative producer.
6. What happens when a new operation, type feature, exit kind or profile revision is added? Existing proof must fail closed until its coverage is extended.

### 6.4 Compiler proof obligations

A future approved proof route must:
- identify the exact source profile and contract version;
- identify the complete type/operation/function/CFG subject set covered;
- establish completeness of the analyzed subject set, not just absence of findings in a partial traversal;
- account for every admitted operation that can introduce ownership, Drop or cleanup;
- distinguish Place/borrow facts from cleanup facts;
- reject unsupported or unknown constructs rather than assuming no ownership;
- be bound to source snapshot, semantic graph and relevant analysis versions;
- be invalidated by edits to types, operations, calls, control flow, exits, profile rules or producer version;
- be independently validated at the relevant consumer boundary;
- preserve provenance so a downstream pass cannot forge or widen the proof scope.

The exact proof schema, producer selection, pass boundaries and algorithm are deliberately not selected here.

### 6.5 Excluded conclusions

A no-ownership/Drop/cleanup result must not be interpreted as proof of:
- no side effects;
- no I/O;
- no panic or exception;
- no unwind or cancellation;
- no divergence;
- normal return;
- thread safety or Send/Sync;
- absence of allocator/runtime activity unrelated to source ownership cleanup.

## 7. Cross-contract findings

| Finding | Audit result |
|---|---|
| Logical by-value vs physical copy | Must remain distinct; ABI/backend may transport without a literal copy |
| Parameter declaration vs storage location | ParameterId is semantic declaration identity, not register/stack identity |
| Immutable binding vs backend writes | Source immutability does not prohibit spills or temporary materialization |
| Argument transfer vs call effects | Separate facts; no-borrow/no-escape does not imply purity or normal return |
| Call graph vs normal return | Acyclicity/completeness alone is insufficient to prove normal return |
| Result provenance vs ABI result | Result is logical IR/source value; physical extraction/placement belongs to ABI lowering |
| Result aliasing vs physical sharing | Prohibit observable borrow/reference semantics, not unobservable backend sharing |
| PlaceNonApplicability vs CleanupNonApplicability | Independent proof families and likely distinct producers/consumers |
| No Drop vs no runtime cleanup | Not equivalent; runtime exception/unwind/cancellation cleanup is separate |
| Smart Passing vs ordinary ABI | SP-031 cannot own ordinary ABI argument/result classification or transport |
| Source facts vs LLVM carrier | Physical representation cannot originate or prove source semantic facts |

No unconditional direct contradiction was established in the reviewed clauses. This is a focused consistency finding, not a closure of the complete Gate A or Gate B contract set.

## 8. Proposed closure sequence

1. Owner explicitly confirms or revises the accepted D06–D09 directions in the canonical Gate A register.
2. Close D06 alongside GA-14 declaration identity and GA-04/GA-05 source type equality.
3. Close D07 jointly with GA-06/07/08 call target, visibility, argument mapping, evaluation and recursion decisions.
4. Close D08 jointly with GA-09/13 result, return, divergence and exit semantics.
5. Close D09 only after the owner selects PlaceNonApplicability and CleanupNonApplicability evidence authorities and exact coverage.
6. Publish normative source clauses in a new CYR-SPEC-P1-01 revision; do not make this audit normative by implication.
7. Update CYR-DOC-0083/0084/0088/0089/0091/0092/0095 under their respective authorities.
8. Define snapshot-bound producer evidence and invalidation before allowing consumers to rely on it.
9. Add executable positive/negative fixtures only after owner decisions and receiving contracts close.

## 9. Proposed conformance additions

Conformance Fixture Matrix v0.1.6 adds six blocked scenarios:
- **P1-SEM-025:** immutable parameter binding and no source-observable storage identity; reject rebinding/address/implicit borrow forms if excluded.
- **P1-IR-019:** exact ordered argument-to-parameter mapping and logical type correspondence; physical ABI transport remains separate.
- **P1-IR-020:** logical result provenance is preserved independently of physical ABI result location.
- **P1-PLC-011:** source-visible borrowed/reference result is rejected where excluded, while unobservable backend storage sharing is not mistaken for a source alias violation.
- **P1-PLC-012:** PlaceNonApplicability and CleanupNonApplicability are separate proof families; one cannot substitute for the other.
- **P1-VER-015:** incomplete, unknown, unsupported, stale or partial ownership/cleanup evidence fails closed and cannot be widened by a consumer.

All 116 scenarios remain Blocked. These are test-design proposals only; no owner decision, proof schema, producer API, pass ID or implementation is authorized.

## 10. Status and non-claims

- D06–D09 remain accepted high-level directions with detailed wording/proof Open; this audit approves none.
- GA-06/07/08/09/13 remain Open and coupled to the call/return profile.
- PlaceNonApplicability producer selection remains Open.
- CleanupNonApplicability producer and coverage contract remain Open.
- CYR-DOC-0083/0084/0088/0089/0091/0092/0095 remain Draft/Proposed under their own authorities.
- No parameter/call/result/ownership API, proof schema, analysis algorithm or implementation has been selected.
- Gate A and Gate B remain Open.
- Compiler implementation progress remains **1/10 (10%)**.

## 11. Changelog

- **2026-12-25:** Added D06–D09 transfer/ownership boundary reconciliation and six blocked conformance scenarios. No owner decision or implementation status changed.


## 12. Producer authority decision reconciliation — 2026-12-25

The previously open producer choices in §6.4 and §8 are resolved at the Gate B architecture level:

- CYR-DEC-GATEB-PLACE-NA-001 selects Frontend Profile Conformance Analysis as the sole producer of profile-scoped PlaceNonApplicability. Positive Place/ownership facts remain with the source Place/ownership analyses.
- CYR-DEC-GATEB-CLEANUP-NA-001 selects Source Ownership/Drop Cleanup Analysis as the sole producer of OwnershipCleanupNonApplicability. This is independent of PlaceNonApplicability.
- CYR-DEC-GA05-DROP-001 supplies only the exact built-in Int64 type-level no-ownership-payload/no-user-Drop property. It does not establish a function-level proof.
- The cleanup result is limited to source ownership/Drop obligations and does not establish no runtime exceptional cleanup, no effects, no divergence or normal return.

The decisions select producer authority, not proof schemas or executable analyses. Complete type/operation/call/exit coverage, evidence lifecycle, independent validation and implementation remain Open. Gate A/B and GA-05 remain Open/blocking; no compiler implementation milestone is earned.



## D09 evidence schema proposal — 2026-12-25

The accepted D09 subject boundary and producer authority decisions are now supported by the non-normative [P1-01 D09 Proof Evidence Schema and Validation Contract v0.1.2](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.1.md). The proposal preserves independent Place and cleanup results, exact complete role coverage, typed snapshot/source-unit identity, direct/transitive dependency closure, fail-closed result states and VLU validation. It does not make the type-level no-Drop property sufficient for function-level cleanup proof, and it keeps GA-13 normal-return evidence independent.

The proposal does not approve serialization, ID encoding, cache keys, APIs, producer algorithms, validators or proof issuance. CYR-DOC-0085/0086/0088 own the hosting contracts. D09 proof issuance, GA-05 and Gate A/B remain Open.


## D09 immutable evidence state clarification — 2026-12-25

Schema v0.1.1 separates immutable producer outcome, independent validator verdict and external freshness lookup. Place and cleanup validation contracts are distinct. A stale dependency does not mutate a published proof; it produces a separate stale validation result and invalidates dependent VLU acceptance. This remains a proposal, not proof issuance.
