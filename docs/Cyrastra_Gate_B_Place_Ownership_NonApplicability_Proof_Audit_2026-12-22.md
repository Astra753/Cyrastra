# Cyrastra Gate B — Place / Ownership Non-Applicability Proof Audit — 2026-12-22

**Date:** 2026-12-22  
**Status:** Audit / Proposed — no owner decision recorded  
**Branch:** `develop`  
**Scope:** Establish what would be required to omit Place, initialization, Move/Copy, Borrow, Drop and ownership metadata from the bounded P1-01 profile, and how that evidence must gate Smart Passing.

## 1. Executive result

The current architecture correctly distinguishes SSA value identity from semantic Place identity. The bounded IR proposal can represent a parameter as a typed SSA value, but that representation does not prove that the source parameter has no Place, storage identity, initialization state, mutability, borrow, or lifetime semantics.

The GA-05 Int64 proposal suggests a plain scalar with no user-visible object identity, Drop behavior, embedded reference or ownership-bearing payload. The Smart Passing proposal requires an explicit plain-by-value mode and authoritative Place/ownership non-applicability evidence. The CFG/Place reconciliation explicitly rejects inferring non-applicability from a scalar label or from the absence of syntax in a draft grammar.

These positions are consistent. The missing artifact is a **closed, owner-approved, compiler-checkable proof** scoped to the exact admitted source profile, type identity, semantic operation and compilation snapshot.

**Conclusion:** P1-01 may avoid implementing the general Place/ownership machinery only if the owner approves a sufficiently narrow source semantic envelope and the compiler can mechanically establish every required exclusion. If any admitted operation depends on storage identity, mutation, address-taking, borrowing, initialization, move/copy distinction, destruction or cleanup, the relevant Place/ownership facts must be preserved and validated instead.

This audit does not prove that the candidate Int64 profile is ownership-trivial. It defines the proof obligation.

## 2. Evidence reviewed

- [GA-05 Bounded Int64 Source Type Contract Proposal](Cyrastra_GA05_Bounded_Int64_Source_Type_Contract_Proposal_2026-12-22.md)
- [Gate B CFG, Place and Smart Passing Reconciliation](Cyrastra_Gate_B_CFG_Place_Smart_Passing_Reconciliation_2026-12-22.md)
- [Gate B Minimal Structural IR Contract Proposal](Cyrastra_Gate_B_Minimal_Structural_IR_Contract_Proposal_2026-12-22.md)
- [Gate B Smart Passing Minimal Int64 Contract Proposal](Cyrastra_Gate_B_Smart_Passing_Minimal_Int64_Contract_Proposal_2026-12-22.md)
- [P1-01 Int64 Source / IR / ABI / Smart Passing Cross-Contract Audit](Cyrastra_P1_01_Int64_Source_IR_ABI_Smart_Passing_Cross_Contract_Audit_2026-12-22.md)
- [Gate B Closure Decision Dependency Register](Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md)
- [Gate B Result and Return Transfer Closure Audit](Cyrastra_Gate_B_Result_Return_Transfer_Closure_Audit_2026-12-22.md)

The underlying CYR-DOC-0083 Place Model & Borrow Checking IR Contract and CYR-DOC-0088 Semantic Fact Preservation Contract remain separate authorities whose full normative originals are not established in the current evidence set. This audit therefore does not restate or replace them.

## 3. Identity domains that must remain distinct

| Domain | Meaning | Invalid shortcut |
|---|---|---|
| Source binding identity | A declared parameter/local/function binding in source semantics. | Treating spelling/name as globally unique identity. |
| Source Place identity | A semantic storage location, where the language defines one. | Assuming every binding is or is not a Place without source rules. |
| Logical IR Value identity | A typed SSA definition/use identity. | Treating SSA identity as storage identity. |
| Physical address | A target-level address produced by lowering when required. | Inferring a source Place from an LLVM pointer or machine address. |
| Smart Passing carrier identity | A candidate mapping from logical call operands to ABI classifier inputs. | Treating identity mapping as proof of source by-value semantics or NoAlias. |
| ABI location | Register/stack/hidden physical transport selected for a target profile. | Letting PPP choose or certify physical placement. |

A P1-01 parameter may have a source binding and a logical SSA parameter value even if no semantic Place is needed. Conversely, if source rules make the parameter mutable, addressable, borrowable, or observable by identity, the compiler cannot erase the corresponding Place facts merely because the chosen IR is SSA-based.

## 4. What must be proven before Place/ownership can be omitted

The following proof bundle is conjunctive. Every applicable item must be approved at the language level and represented by compiler-checkable facts.

### 4.1 Source feature closure

The approved Gate A grammar and semantic contract must establish that the bounded profile excludes, at minimum:

- local declarations and assignment/reassignment, unless their storage and initialization semantics are specified;
- address-of, dereference, pointer/reference types and address-space operations;
- borrow/reference parameters and results, including implicit borrowing;
- aggregate, tuple, array, object and field projections;
- partial moves, explicit move operations and user-defined copy/move behavior;
- user-defined destructors, Drop, finalization and resource-bearing values;
- closures/captures, callbacks, indirect calls and hidden environment pointers;
- FFI or external calls that can observe addresses or require ownership transfer;
- panic, throw, unwind, cancellation and cleanup paths that can create destruction obligations;
- volatile/atomic access or any other operation whose semantics depend on a storage location.

This is not a claim that every listed feature must be excluded from Cyrastra permanently. It is the minimum exclusion inventory to evaluate for this proposed P1-01 slice.

### 4.2 Value and binding semantics

For every admitted source type and operation, the source contract must state:

1. whether parameter binding is immutable or mutable;
2. whether argument passing and result transfer are logical by-value transfers;
3. whether the source program can observe the identity or address of parameter/result storage;
4. whether any copy/move distinction is observable;
5. whether values can contain references, handles or ownership-bearing payloads;
6. whether any value can carry a destruction or cleanup obligation;
7. whether calls can borrow, retain, mutate through, or otherwise expose argument storage;
8. whether the function result can alias or borrow from an argument or local storage.

The candidate GA-05 Int64 text gestures toward several of these properties, but does not yet close the full list. In particular, “storage address identity and pointer exposure are not defined” is an unresolved policy boundary, not a proof of absence.

### 4.3 Type and operation closure

A proof cannot be attached to a vague label such as “scalar”. It must be scoped to:

- canonical source Type identity and version;
- exact source profile / admitted feature set;
- operation class (parameter binding, call argument, call result, function return, local binding if later admitted);
- logical signature identity where relevant;
- semantic passing mode;
- relevant target-independent ownership traits;
- exact compiler analysis and snapshot that produced the evidence.

An approved Int64 property cannot automatically be generalized to future integers, floats, pointers, aggregates, aliases or user-defined types.

### 4.4 Compiler-checkable evidence

The compiler must obtain an authoritative fact from one of two mechanisms:

**Mechanism P — Profile-level non-applicability proof**

A versioned, owner-approved profile descriptor declares a closed set of admitted types and operations and records the semantic exclusions above. A compiler-owned checker validates that the actual typed program belongs entirely to that profile and that no construct outside the closed set entered the IR.

**Mechanism A — Analysis-produced facts**

A Place/ownership analysis emits explicit facts for the exact type/value/operation, such as Place identity, initialization state, Move/Copy mode, borrow/escape status and Drop obligations. Smart Passing consumes these facts; it does not infer them.

A hybrid is possible: profile-level proof for globally excluded feature families, plus explicit facts for the remaining admitted operations.

A prose assertion in a proposal, a missing AST node kind, an empty ownership table, or an LLVM scalar type is not sufficient evidence.

## 5. Proposed proof object and validator contract

The following is a conceptual review model, not an approved schema or API.

| Evidence field | Required meaning |
|---|---|
| Proof identity/version | Stable identity and schema version of the proof producer. |
| Profile identity/version | Exact approved P1-01 source/type/feature profile. |
| Subject | Exact source Type, binding/value, operation and signature identities. |
| Semantic mode | Approved by-value / binding / ownership mode for the subject. |
| Exclusion set | Explicitly enumerated features and semantic obligations proven inapplicable. |
| Producer | Compiler-owned authority that generated the evidence. |
| Snapshot | Source/typed-IR revision and dependency fingerprint. |
| Validity | Complete, current, non-conditional and scoped to the exact subject. |
| Provenance | Source declaration/call/return spans and resolved symbol/type identities. |

The compiler-owned validator must reject evidence when:
- the type, operation, profile or signature is outside its scope;
- the evidence is missing, unknown, conditional, stale or produced by an untrusted source;
- a later pass adds or exposes an address, reference, aggregate, borrow, ownership operation, cleanup or unsupported call;
- a source/IR mutation invalidates the dependency fingerprint;
- the plan claims NoAlias, purity, non-escape or non-divergence without an independent authoritative producer.

Validation must fail closed. Rejection means no identity PPP plan and no silent ABI-only fallback unless a separate owner-approved ABI-only route has its own applicability proof.

## 6. Required SSA / Place boundary

If the approved profile proves no Place-dependent semantics for a particular operation, the IR may carry a typed SSA value without a Place mapping for that operation. The proof must be attached to the exact type/operation profile and preserved through verifier handoff.

If a Place-dependent semantic exists, the compiler must preserve a typed relation from the source binding/value to its Place and all required initialization, Move/Copy, borrow, alias and Drop facts. The IR must not fabricate a Place from an SSA ID or machine address.

Minimum verifier checks for the bounded path:

1. Every parameter SSA value maps to an approved logical parameter position and Type.
2. Every call operand maps to the resolved callee parameter under the approved semantic passing mode.
3. The selected Place/ownership proof or analysis facts cover that exact operand and operation.
4. No required fact is dropped between typed frontend, logical IR, Smart Passing validation and ABI lowering.
5. Any transformation that changes addressability, storage, aliasing, ownership or lifetime invalidates dependent evidence.
6. A verifier cannot mark a function/call as ownership-trivial merely because the IR contains no explicit ownership opcode.

## 7. Relationship to Smart Passing

Place/ownership non-applicability is a prerequisite, not a result of Smart Passing.

The correct dependency direction is:

1. Gate A approves source types, binding/passing/return semantics and excluded constructs.
2. Typed frontend resolves exact source Type, symbol, call and signature identities.
3. Compiler semantic analysis establishes Place/ownership facts or a profile-level non-applicability proof.
4. Logical IR preserves the required identities and provenance.
5. Smart Passing may propose a strategy using that evidence.
6. Compiler-owned PPP validator independently validates scope, freshness, target/profile and semantic preconditions.
7. ABI classifier performs physical classification regardless of whether PPP is selected.

PPP must not:
- decide that a source type is by-value;
- declare a Place absent because it is not represented in IR;
- infer no Drop from a primitive-looking backend type;
- infer NoAlias, non-escape, purity or non-divergence;
- authorize a missing ownership analysis;
- select physical registers or stack offsets;
- convert unknown evidence into an identity plan.

The earlier SP-031 result/return boundary is separate. An argument-only PPP proof says nothing about call-result extraction or function-return placement.

## 8. Owner decision alternatives

| Option | Architecture | Consequences |
|---|---|---|
| **A — Narrow profile-level proof** | Owner approves a closed P1-01 type/operation inventory and semantic exclusions; compiler validates profile membership and evidence. | Lowest implementation cost for the bounded slice. Requires unusually precise source semantics and a fail-closed profile checker. No general ownership engine is claimed. |
| **B — Minimum Place/ownership facts** | Implement a small semantic Place model and the subset of initialization/Move/Copy/Borrow/Drop facts actually required. | More robust and extensible, but increases IR, analysis and verifier scope. Exact subset still depends on Gate A. |
| **C — Expand P1-01 semantics** | Admit richer mutation, references, ownership-bearing types or cleanup and implement corresponding semantic machinery. | Broadest capability; substantially expands Gate A grammar, Gate B IR/CFG, diagnostics, verifier and runtime obligations. |
| **D — Defer calls / Smart Passing** | Keep the source profile free of call boundaries until value/address/ownership semantics are closed. | Avoids prematurely freezing the call contract, but reduces the P1-01 feature slice and delays ABI/PPP validation. |

**Engineering recommendation:** Option A is a reasonable target only if Gate A can genuinely approve a closed, immutable, by-value parameter/result profile and the compiler can mechanically validate it. If parameter mutation, address observability, borrow, alias or cleanup semantics remain open, do not use Option A; select B or narrow the language profile further. No option is selected by this audit.

## 9. Separate Smart Passing integration choice

The Place proof does not decide whether PPP is mandatory. The architecture must separately resolve:

- **PPP required for each admitted direct call:** validator accepts a canonical identity plan only after all evidence is present.
- **ABI-only route:** allowed only under a distinct, owner-approved applicability predicate and validator; never an implicit fallback.
- **No call/PPP in P1-01:** defer call lowering until semantic and ownership contracts close.

Whichever path is selected, physical ABI classification remains mandatory. The plan/route must be tied to the exact source/IR snapshot, type/profile identity, target ABI profile, layout environment and backend capability context.

## 10. Conformance evidence required after approval

| Test family | Positive case | Negative case |
|---|---|---|
| Profile membership | Every admitted type/operation belongs to the approved closed profile. | Unapproved type, operation or feature enters the profile. |
| Parameter binding | Immutable by-value binding has approved semantic mode and provenance. | Mutable/addressable/borrowed binding accepted without corresponding facts. |
| Address observability | No admitted source operation can observe parameter/result storage identity. | Address exposure or identity comparison slips through an exclusion proof. |
| Type scoping | Proof for the approved canonical Int64 identity is accepted only in its declared scope. | Proof is reused for another type, alias or profile version. |
| Place mapping | Required Place facts are mapped and preserved when semantics require them. | SSA ID is substituted for Place identity or a required Place is dropped. |
| Ownership | Approved no-Drop/no-reference type has current authoritative evidence. | Drop/reference/ownership payload appears but is treated as trivial. |
| Call boundary | Argument evidence covers exact callee, parameter position, type and operation. | Stale callee/signature or wrong argument position accepted. |
| Mutation/invalidation | Any relevant IR/type/profile change invalidates dependent proof/PPP. | Stale evidence remains accepted after mutation. |
| PPP authority | Compiler validator independently checks producer, scope and evidence. | Package self-approves or invents semantic facts. |
| Fail-closed behavior | Missing evidence rejects the candidate route. | Unknown evidence silently becomes identity PPP or ABI-only lowering. |
| Cleanup/effects | Excluded cleanup/effect families cannot enter the positive profile. | A call with cleanup/unwind/Drop obligation is treated as normal-returning trivial scalar. |

These are test families, not existing tests. No source fixtures should be added until the relevant Gate A decisions are approved.

## 11. Required closure sequence

1. Close AUTH-01 and the Gate A source authority path.
2. Close GA-05, including exact Type identity, signedness/width, by-value semantics, binding mutability, address observability, ownership and result rules.
3. Close GA-06…GA-10 call, declaration, return and result semantics.
4. Reconcile the approved source profile with CYR-DOC-0083 and CYR-DOC-0088; explicitly classify PLACE-001/003/006/007/009/010/012/013/014/017/018/025 as required, deferred or proven inapplicable for P1-01.
5. Choose the evidence mechanism and define compiler-owned producer/validator responsibilities.
6. Decide PPP-required vs approved ABI-only vs no-call path; close SP-010/013/014/020 and ABI-025.
7. Close SP-031 separately for call results/returns.
8. Define evidence invalidation and verifier phase handoffs.
9. Only then authorize the corresponding analysis, PPP, ABI-lowering and conformance implementation.

## 12. Status and non-claims

- GA-05 remains Open / blocking.
- Gate A and Gate B remain Open.
- Place/ownership/Drop non-applicability is **not proven**.
- No source by-value/address-identity rule is approved by this audit.
- No Place model, ownership analysis, proof producer, PPP validator or ABI-only bypass is implemented or claimed.
- SP-031 remains Open; result/return scope is not inferred from argument evidence.
- Existing LLVM IR → COFF fixtures remain backend/toolchain evidence only.
- Compiler implementation progress remains 1/10 (10%).

## 13. Changelog

- **2026-12-22:** Added focused audit defining the Place/ownership non-applicability proof obligation, identity-domain boundaries, compiler evidence requirements, owner alternatives and conformance families. No owner decision or implementation status changed.


## 14. ICP-1-specific applicability review — 2026-12-23

**Status:** Bounded engineering audit / Proposed. This section does not approve GA-05, choose owner Option A/B, close any PLACE decision, or establish a proof producer.

### 14.1 Exact candidate surface reviewed

The GA-05 bounded Int64 proposal currently proposes:
- exactly one canonical signed 64-bit source type, with no aliases in P1-01;
- use only in explicit ordinary-function parameter and result annotations;
- expression forms limited to parameter references and direct-call results;
- no local declarations/storage declarations;
- no integer literals as return operands, arithmetic, comparisons, casts, conversions, globals, constants, pointers/references/address operations, or aggregate construction/extraction.

The same proposal states as a candidate owner rule that Int64 has no user-visible object identity, no Drop behavior, no embedded reference and no ownership-bearing payload. It expressly leaves storage address identity, pointer exposure and mutation undefined. GA-05 remains Open / blocking, so none of these candidate restrictions is yet an accepted source rule.

### 14.2 Feature-by-feature applicability matrix

| Semantic concern | ICP-1 candidate evidence | Current disposition | Minimum closure needed |
|---|---|---|---|
| Source binding identity | Function parameters and parameter-reference expressions remain in scope | **Required** | Stable resolved declaration identity and source provenance; names/SSA IDs are not substitutes |
| Semantic Place root for a parameter | Candidate excludes locals and address/reference operations, but does not decide whether a parameter binding is semantically a Place | **Unknown / owner decision** | GA-05 must define binding mutability, storage identity and whether parameter reads require Place semantics; if Place is not needed, approve the exact read-only operation exclusion |
| Field/tuple/index projections | Aggregates and projections are outside the candidate type/operation surface | **Conditionally excludable** | Gate A grammar/type/profile checker must reject all aggregate/projection forms and prevent aliases or hidden aggregate payloads |
| Initialization / Move Paths | No local storage declarations; only parameter reads and call results are proposed | **Partially excludable, not yet proven** | Define parameter initialization at call entry, immutable binding, argument/result value transfer, and whether Copy/Move distinction is observable; no local/partial initialization may enter |
| Borrow / reborrow / NLL | Reference types and address operations are proposed excluded; implicit borrowing and all call escape behavior are not fully closed | **Conditionally excludable** | Explicitly exclude explicit and implicit borrow, reference-bearing values, escaping/retained arguments, callbacks, closure captures and indirect calls; close direct-call contract |
| Alias / NoAlias | No address operation or reference type is proposed; storage identity is unresolved | **Not proven** | Do not emit NoAlias from absence of pointers in syntax. Close address observability and call mutation/retention rules; otherwise keep Unknown |
| Drop / type destruction | GA-05 candidate says Int64 has no Drop, references or ownership payload | **Candidate premise only** | Owner must accept exact canonical Type identity and no-Drop/no-resource-bearing property; checker must enforce exact type/profile identity |
| Source ownership cleanup | No locals/aggregates/Drop-bearing values are proposed | **Conditionally excludable after the above closures** | Prove every parameter/result/call value has no Drop obligation, no hidden ownership payload, no ownership transfer, and no admitted operation can create one |
| Runtime exceptional cleanup | GA-05 does not define panic/unwind/abort/cancellation; GA-13 and runtime contracts remain open | **Not excludable by this proof** | Keep exceptional exits in CallEffectSummary / NormalReturnProof and runtime contracts. A no-Drop proof does not prove no panic/unwind/runtime cleanup path |
| Async/suspension cleanup | Async/task/capture semantics are not admitted by the narrow candidate | **Conditionally excludable** | Gate A profile must explicitly reject async/suspension/task/capture constructs; runtime async cleanup remains a future profile dependency |
| Unsafe / FFI / raw pointers | Pointer/address forms are proposed excluded; external-call boundary is not fully approved | **Conditionally excludable** | Explicitly reject unsafe, raw pointer, FFI, external and indirect call forms for this profile, or define independent contracts. Do not infer their absence from missing AST nodes |
| Physical backend storage | ABI may place a logical scalar in a register or stack slot; spills may create machine storage | **Not a source Place fact** | Preserve source/IR/ABI identity separation; machine storage does not create source Place, and source Place absence does not determine ABI placement |

### 14.3 What can be excluded without implementing the general ownership engine

If (and only if) the owner approves the full restricted source envelope and the typed frontend enforces it, P1-01 can plausibly avoid implementing the general machinery for:
- field/aggregate projections and dynamic index overlap;
- borrow regions, reborrowing and NLL;
- partial moves and field-sensitive initialization;
- user-defined Drop and partial destruction;
- async borrow-across-suspension and cancellation ownership;
- raw-pointer provenance, unsafe aliasing and FFI ownership transfer.

This is a profile-level exclusion, not proof that those features do not exist in Cyrastra. It does not remove source declaration identity, exact type identity, parameter binding semantics, call/result transfer semantics, source provenance, or the need to reject unsupported constructs before lowering.

### 14.4 Minimum hybrid proof shape

A defensible P1-01 route is a hybrid of owner-approved profile closure and compiler-checked membership, not a general Place engine and not an empty ownership table:

1. **Profile closure:** exact grammar/typed-operation allowlist; exactly one canonical Int64 identity; explicit exclusion list for local storage, mutation, address/reference, borrow, aggregate, Move/Copy customization, Drop, async, unsafe, FFI, indirect/external calls and unsupported exits.
2. **Type property:** accepted type authority states Int64 has no reference/ownership-bearing payload and no Drop/destruction obligation.
3. **Binding and transfer property:** accepted GA-05/GA-06/GA-09 contracts define immutable parameter binding and logical by-value argument/result behavior, including the absence of observable source storage identity and implicit borrowing.
4. **Closed call set:** every direct callee resolves to an admitted function/signature in the same approved profile; unknown/external/indirect calls are rejected or separately specified.
5. **Compiler validation:** frontend proves every declaration, expression, call and result belongs to the exact approved profile and snapshot. Unsupported constructs cannot be erased by lowering and then treated as absent.
6. **Independent validation:** lowering/IR/PPP validators check exact type, operation, signature, provenance and snapshot references; no consumer promotes Unknown to a positive fact.

A profile proof may establish that no Place-dependent operation is admitted for a specific parameter read or value transfer. It must not claim that source binding identity itself disappears. If GA-05 instead defines parameters as Places, preserve the minimum binding-to-Place relation even if projections/borrow/Drop analyses are unnecessary.

### 14.5 Separate ownership cleanup from exceptional/runtime cleanup

The earlier term CleanupNonApplicabilityProof is too broad unless its subject is narrowed.

For this P1-01 proposal, define its candidate scope as **source ownership/Drop cleanup non-applicability** only: no admitted value has a Drop obligation, and no admitted operation creates, transfers, or consumes such an obligation.

It must not certify:
- that calls cannot diverge or fail;
- that panic, throw, unwind, abort or cancellation cannot occur;
- that runtime stack unwinding or process-level cleanup is absent;
- that the function is normal-returning;
- that exceptional continuations may be omitted from IR.

Those are CallEffectSummary / NormalReturnProof and runtime/IR exit-contract responsibilities. This audit therefore recommends renaming the candidate contract to OwnershipCleanupNonApplicabilityProof or otherwise fixing its schema scope before any API is designed. No rename is approved here.

### 14.6 Authority and provenance limits

- GA-05's Int64 properties are a proposal, not accepted source semantics.
- CYR-DOC-0027 v0.1 remains Unverified; archive §§32/34 are archive-derived material, not authenticated original clauses.
- CYR-DOC-0083 v0.2 is a new Draft / Proposed edition derived from surviving summaries and archive sections; it is not the original 0027 and its PLACE decisions remain Open.
- CYR-DOC-0050, 0051 and 0076 remain Unverified in the checked source-recovery audit. Their full semantics cannot be inferred from 0083 or backend representation.
- The narrow profile may exclude pointer/unsafe/FFI/aggregate features by explicit owner-approved language-profile restriction; this does not reconstruct or close those full-language authorities.
- CYR-DOC-0088 full normative original is not established in the current evidence set; preserve its handoff role as a draft dependency, not as recovered authority.

### 14.7 Revised closure matrix

| Item | P1-01 disposition today | Required next closure |
|---|---|---|
| PLACE-001 Place root categories/identity | Unknown for parameters | GA-05 binding decision; preserve source declaration identity regardless |
| PLACE-003 alias lattice | Defer only if no address/reference/aggregate operations are admitted | GA-05/GA-06 address and call rules; reject all unsupported forms |
| PLACE-006 Move Path | Candidate local/partial paths excluded; parameter transfer unresolved | immutable binding + exact by-value transfer + non-observable Copy/Move distinction |
| PLACE-007 initialization state | Locals/branch merges excluded; parameter initialization premise unresolved | call-entry parameter initialization contract |
| PLACE-009/010 borrow facts/NLL | Excludable only with explicit no-borrow/no-reference/escape closure | source profile + direct-call/argument retention contract |
| PLACE-012 call escape summaries | Not excludable from syntax alone | direct callee closure and no-retain/no-borrow call contract |
| PLACE-013 Drop obligation representation | May be unnecessary for exact no-Drop Int64 profile | accepted Type no-Drop property and no ownership-bearing payload |
| PLACE-014 panic/unwind/abort/cancellation | Not covered by ownership no-Drop proof | GA-13, runtime exit and call-effect contracts |
| PLACE-015 async/Pin | Defer if async/task/suspension fully excluded | explicit source-profile rejection |
| PLACE-016 raw pointer/FFI/unsafe | Defer if all such operations and calls are rejected | explicit source-profile rejection; full authority recovery remains separate |
| PLACE-017 ownership metadata in IR | No general metadata if proof succeeds; exact proof/provenance handoff still needed | CYR-DOC-0088/0089/0092 contracts |
| PLACE-018 verifier/invalidation | Required for any proof consumed downstream | exact evidence scope, provenance and invalidation contract |
| PLACE-025 transformation preservation | Required for any retained proof | lowering/IR transformation preserve-or-invalidate rules |

### 14.8 Disposition

Option A remains a plausible engineering target for the restricted P1-01 slice, but **is not presently justified or selected**. The first unresolved owner premise is GA-05 parameter binding/address observability and the exact Int64 no-Drop/type property. GA-06/07/08/09/13 and the closed-call/normal-return proof remain necessary. No Place/ownership/cleanup proof is established, no PLACE decision is closed, no tests are implemented, and no C++ interface is authorized.


## 15. Producer-authority disposition update — 2026-12-25

The producer-authority alternatives discussed in §§4.4, 14.4 and 14.8 are resolved at the architecture level by CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001:

- Profile Conformance Analysis under CYR-DOC-0085 is the sole producer for profile-scoped PlaceNonApplicability. It must validate a complete typed subject against an explicit approved applicability catalog. It does not produce positive Place/ownership facts.
- Source Ownership/Drop Cleanup Analysis under CYR-DOC-0027/0083 is the sole producer for the independent OwnershipCleanupNonApplicability result. It must cover the complete subject and the exits required by the approved ownership contract.
- The accepted CYR-DEC-GA05-DROP-001 Int64 type property is now an input to, not a substitute for, the function-level cleanup proof.
- CYR-DOC-0085 coordinates frontend lifecycle; CYR-DOC-0086 owns snapshot compatibility; CYR-DOC-0088/VLU validates/consumes the evidence. None of these coordinators or boundary validators becomes the semantic proof producer.

This resolves only producer selection. It does not close PLACE-001…025, the complete P1-01 grammar/type/operation/call inventory, proof schema, exit taxonomy, validator, or any proof instance. A Place-dependent operation remains unsupported by the narrow profile unless separately admitted with positive Place/ownership facts. Ownership cleanup proof does not establish absence of runtime exceptional cleanup, effects, divergence or non-normal return. Gate A/B remain Open and no implementation is authorized.



## 16. Accepted ICP-1 D09 applicability and proof-subject boundary — 2026-12-25

CYR-DEC-P1-01-D09-PROOF-SCOPE-001 accepts the complete ICP-1 construct inventory and exact subjects for both proof families. This supersedes the earlier audit's open status on *applicability inventory/subject selection only*; it does not supersede any open schema, validator or proof-issuance obligation.

### 16.1 PlaceNonApplicability

The complete typed source unit is the proof subject. The producer must cover function/signature declarations, parameter bindings and annotations, every ParameterReference, direct-call target and call edge, ordered argument/formal mapping, DirectCallResult, return operand, source provenance and snapshot dependencies. D06 explicitly makes a parameter reference a logical value read, not a source Place. All other Place-dependent forms are excluded from ICP-1. Every admitted role requires an explicit applicability disposition; binding/declaration identity and exact SourceTypeId remain required. This is not a positive Place proof and does not erase source identity.

### 16.2 OwnershipCleanupNonApplicability

The independent subject covers every parameter value at entry, each reference occurrence, every argument transfer, each direct-call result, each returned value, all transitive same-unit callees and every required source ownership exit. The accepted Int64 no-Drop/no-ownership-payload property is necessary but insufficient: the analysis must also account for the complete operation and transfer inventory.

### 16.3 Exit boundary and non-substitution

Each function has one source return path, no branch/loop/early-return/fallthrough, and a complete acyclic same-unit call graph. GA-13 compositional normal-return evidence is an independent required dependency. The cleanup proof covers the single normal source exit; it does not prove absence of host failures, panic/unwind/abort/cancellation or runtime cleanup. Place and cleanup results remain independent and neither substitutes for the other.

Both results bind to the exact compatible snapshot, source unit, profile generation, complete typed subject, producer version and dependency closure. Unknown mutation impact invalidates. Missing/Unknown/Unsupported/Invalid/Stale/Cancelled/InternalFailure/Conflicting/partial states fail closed.

The decision does not define serialization schemas, IDs, cache keys, CFG encoding, validator APIs, VLU representation, preservation records or implementation. No proof instance exists and no implementation is authorized. Gate A/B remain Open.


## 17. D09 evidence schema proposal reconciliation — 2026-12-25

The accepted subject/applicability boundary in §16 is now accompanied by the non-normative [P1-01 D09 Proof Evidence Schema and Validation Contract v0.1.1](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.1.md). The proposal defines a common immutable evidence envelope, separate Place and cleanup payloads, complete role manifests, explicit result states, dependency closure/invalidation and independent VLU validation.

This is a schema proposal only. It deliberately delegates identity encodings/dependency records to CYR-DOC-0085/0086 and VLU capability/atomic acceptance/preservation to CYR-DOC-0088. It does not create proof instances, select cache keys or APIs, close general PLACE decisions, or authorize implementation. D09 proof issuance remains Open.


## 18. Immutable evidence and freshness-state refinement — 2026-12-25

The schema proposal is now v0.1.1. The immutable producer record contains a producer outcome; independent proof-family validation yields a separate verdict; current freshness is queried from the session/frontend lifecycle and never mutates the proof. NotRun/Missing are lookup states, while Stale is a validation state. Place and cleanup retain separate validation contracts even if they share implementation utilities. This clarification does not authorize proof issuance or implementation.
