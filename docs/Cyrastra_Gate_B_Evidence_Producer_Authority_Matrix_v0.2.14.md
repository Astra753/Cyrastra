# Cyrastra Gate B — Evidence Producer Authority Matrix

**Document ID:** CYR-GATE-B-EVIDENCE-PRODUCER-AUTHORITY  
**Version:** 0.2.14  
**Date:** 2026-12-25  
**Status:** Cross-specification engineering analysis / Proposed — not normative; no owner decisions recorded  
**Branch:** `develop`  
**Scope:** Assign candidate authority boundaries for semantic fact production, validation, lifecycle coordination, preservation and consumption across the P1-01 frontend, VLU, logical IR, Smart Passing and ABI pipeline.

## 1. Executive result

This matrix reconciles the existing Frontend Semantic Fact Producer Matrix, Evidence Pipeline Authority Reconciliation Audit, VLU Closure Review, GA-05 v0.1.1 and Gate B cross-contract audits.

The governing rule is **one declared semantic producer authority per fact family, with separate validators and lifecycle coordinators**. A validator may reject, validate scope/freshness or certify a boundary; it must not manufacture an upstream semantic fact. A coordinator may schedule and invalidate results; it must not become the source-language semantic authority.

The current architecture therefore remains layered:

1. **CYR-DOC-0086** owns compilation-session and immutable snapshot identity/compatibility.
2. **CYR-DOC-0085** owns frontend stage orchestration and frontend fact lifecycle/invalidation.
3. Source semantic authorities and their analyses produce source facts: syntax, binding, source types, source CFG/effects and Place/ownership.
4. **CYR-DOC-0088** owns the frontend-to-IR lowering boundary, VLU acceptance contract and per-fact lowering preservation obligations.
5. **CYR-DOC-0089/0091/0094** own logical IR identity/structure, IR CFG and IR type semantics.
6. **CYR-DOC-0092** owns post-IR analysis lifecycle, preservation/invalidation and verifier integration.
7. **CYR-DOC-0074** defines Smart Passing boundaries; a compiler-owned validator must validate a proposed PPP against authoritative facts.
8. **CYR-DOC-0095** owns target-specific ABI classification and physical call/result lowering.

Producer authority is now selected by CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001:
- **PlaceNonApplicability:** Frontend Profile Conformance Analysis is the sole profile-scoped producer; positive Place/ownership facts remain with the source Place/ownership analyses.
- **OwnershipCleanupNonApplicability:** Source Ownership/Drop Cleanup Analysis is the sole producer of the independent source ownership/Drop cleanup result.

The exact profile inventory and proof subjects are accepted. Evidence schema/validation proposal is documented in CYR-P1-01-D09-EVIDENCE-SCHEMA v0.2.2; it remains Proposed/non-normative. Validators, proof issuance and implementation remain Open. These decisions do not close Gate A/B or authorize implementation.

## 2. Role definitions

| Role | Responsibility | Prohibited authority expansion |
|---|---|---|
| Semantic authority | Defines the meaning and admissibility rules for a fact | Must not be replaced by a pass manager, VLU, PPP or backend |
| Fact producer | Computes one typed fact/result for an exact subject and dependency scope under its semantic authority | Must not claim facts outside its declared domain |
| Representation owner | Defines how the fact is referenced in AST/Typed AST/IR or a boundary object | A field/ID does not prove the fact is correct |
| Lifecycle coordinator | Orders analyses and coordinates recomputation/invalidation in its domain | Must not create semantic truth or override producer results |
| Boundary validator | Checks required facts, producer authority, scope, compatibility, freshness and completeness | Must not fill missing facts or convert Unknown into success |
| Preservation validator | Checks a declared preservation claim against the transformation and relevant invariants | Must not invent the original semantic fact or self-approve a pass claim |
| Consumer | Uses an accepted fact without re-resolving or redefining it | Must not silently substitute a different fact or infer a missing one |
| Conformance oracle | Checks expected behavior against an approved contract | Is not a production semantic fact producer |

A component may implement more than one role, but the role and authority must remain explicit in its contract. This is a logical separation, not a requirement for separate processes or binaries.

## 3. Evidence producer authority matrix

| ID / fact family | Semantic authority | Candidate sole producer | Validator / acceptance authority | Lifecycle coordinator | Consumers | Current disposition |
|---|---|---|---|---|---|---|
| EA-01 Snapshot compatibility | CYR-DOC-0086 | No semantic producer; session coordinator issues canonical snapshot identity and compatibility result | Session/snapshot validator under 0086; VLU checks referenced identity | CYR-DOC-0086 | All frontend producers, VLU, lowering, target-dependent stages | Ownership boundary identified; exact identity schema and compatibility rules Open |
| EA-02 Source-profile conformance | CYR-SPEC-P1-01 plus approved grammar and semantic clauses | Frontend profile-conformance analysis over source/validated artifacts | Profile-conformance validator; VLU consumes its typed result | CYR-DOC-0085 | Semantic analyses, VLU | Candidate role; exact profile rules and proof schema blocked by Gate A/GA-05 |
| EA-03 Syntax and recovery state | CYR-SPEC-P1-01 lexical/grammar authority; historical lexer/parser authorities subject to source verification | Lexer/parser | Parser/AST validity checks; VLU rejects unsupported recovery/error state | CYR-DOC-0085 | Declaration collection, resolver, later semantic analyses | Authority path selected, but grammar/lexical contract and implementation remain open |
| EA-04 Declaration and binding resolution | Approved name/scope semantics; P1-01 GA-14 and call decisions | Declaration collector and name/scope resolver | Binding-result validator; VLU checks total resolution and exact Symbol identity | CYR-DOC-0085 | Type checker, call graph, CFG/effects, lowering | Producer role identified; detailed rules and Symbol identity contract Open |
| EA-05 Source Type and signature facts | Approved source type authority and GA-05; CYR-DOC-0025 lineage | Source type checker / signature analysis | Typed-AST and source-type validators; VLU checks completeness and exact SourceTypeId identity | CYR-DOC-0085 | Call analysis, source CFG/effects, Place analysis, source-to-IR mapping | GA-05 blocking; canonical identity/domain/compatibility clauses Open |
| EA-06 Selected operation and call graph | Approved name/call/overload semantics; GA-06/07/08 and applicable trait rules | Operation/callee resolver; module call-graph analysis | Call-target and graph-completeness validator; cycle policy validator only after owner selection | CYR-DOC-0085 | Effect analysis, VLU, lowering | GA-06/07/08 Open; no recursion or forward-reference policy assumed |
| EA-07 Source CFG, reachability and exits | Approved source execution/control-flow authority; CYR-DOC-0026 lineage | Source CFG analysis over resolved and typed source operations | Source-CFG completeness/exit validator; VLU checks required profile coverage | CYR-DOC-0085 | Effect/termination and ownership analyses, VLU | Source CFG producer distinct from IR CFG analysis; exact schema/semantics Open |
| EA-08 Call effects, divergence and normal-return facts | Approved source call/effect/termination contract; GA-08/09/13 | Source effect and termination analysis over call graph, source CFG and callee summaries | Effect-summary and normal-return proof validator; VLU rejects Unknown | CYR-DOC-0085 | VLU, lowering, IR semantic verifier | Open; syntactic return, acyclic graph or no-Drop proof is insufficient |
| EA-09 Place, initialization, Move, borrow and Drop facts | Approved source ownership/lifetime authority; CYR-DOC-0027 lineage and CYR-DOC-0083 shared Place/borrow/ownership-to-IR contract | Place/ownership analysis (including initialization/Move, borrow/reborrow and Drop sub-analyses as admitted) | Domain-specific Place/ownership validators; VLU checks completeness and exact subject/snapshot | CYR-DOC-0085 before IR; CYR-DOC-0092 only for post-IR analysis lifecycle | Semantic-preservation validation, lowering, PPP validator, IR ownership verifier | Producer role identified; PLACE-001…019 and source ownership rules remain Open; no implementation claimed |
| EA-10 PlaceNonApplicability | CYR-SPEC-P1-01 plus CYR-DOC-0027/0083 Place applicability semantics | **Frontend Profile Conformance Analysis** under CYR-DOC-0085; sole producer for exact profile-scoped non-applicability | Independent typed proof/VLU boundary validator; complete typed subject, applicability catalog, producer provenance and snapshot closure required | CYR-DOC-0085 coordinates dependencies; CYR-DOC-0086 owns snapshot compatibility | Lowering preservation validator, PPP validator where relevant, IR verifier | **Producer authority and ICP-1 role inventory Accepted — CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0.** Evidence schema v0.2.1 remains Proposed; independent validator and proof issuance remain Open. |
| EA-11 OwnershipCleanupNonApplicability | CYR-DOC-0027 source ownership/Drop semantics plus CYR-DOC-0083 shared Place/Drop contract | **Source Ownership/Drop Cleanup Analysis** as a distinct result in the source ownership/Drop analysis domain; sole producer | Independent cleanup proof validator and VLU/lowering boundary; requires complete typed values, operations, calls, required CFG/exits and exact type/profile provenance | CYR-DOC-0085 coordinates frontend result lifecycle; CYR-DOC-0086 owns snapshot compatibility | Lowering, ownership/IR cleanup verifier, PPP validator where relevant | **Producer authority and ICP-1 value/transfer/normal-exit coverage Accepted — CYR-DEC-GATEB-CLEANUP-NA-001 and CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0.** Evidence schema v0.2.1 remains Proposed; independent validator and proof issuance remain Open; runtime exceptional cleanup/effects remain excluded. |
| EA-12 Source provenance | Source-coordinate contract, CYR-DOC-0084 representation requirements and CYR-DOC-0088 preservation | Frontend source-map/provenance producer | Provenance validator; lowering validates origin mapping | CYR-DOC-0085 | Diagnostics, VLU, lowering and IR provenance verifier | Producer role identified; coordinate units/schema and transformation provenance Open |
| EA-13 Source-to-logical-IR mapping | Approved source type/operation semantics plus receiving logical IR contracts | CYR-DOC-0088 lowering adapter performs the mapping; it does not produce source semantic facts | Source/IR mapping and lowering-preservation validator under 0088; IR type verifier validates receiving entities | CYR-DOC-0085 hands off; CYR-DOC-0088 validates boundary | Logical IR builder, IR verifiers, ABI classifier downstream | Mapping contract Open; SourceTypeId, LogicalIRTypeId, LLVM carrier and ABI class remain distinct |
| EA-14 VLU acceptance verdict | CYR-DOC-0088 boundary contract, consuming upstream authorities | Compiler-owned VLU validator produces a boundary verdict, not a semantic fact | Atomic VLU validation itself; downstream lowering checks accepted handle/version | CYR-DOC-0085 coordinates inputs; CYR-DOC-0086 supplies snapshot compatibility | Lowering only | VLU-OD-01/04/05/06/07/08/09/10 accepted by CYR-DEC-0088-VLU-001 v0.2.0; exact handle/capability implementation, LOWER details and validator API remain Open |
| EA-15 Logical IR structural/type/CFG facts | CYR-DOC-0089/0091/0094 | IR builder and domain-specific IR analyses/verifiers | Corresponding structural, type and CFG verifiers | CYR-DOC-0092 coordinates post-IR analyses and invalidation | IR transforms, backend, ABI lowering | Owning documents remain Draft/Proposed; no source-to-IR pipeline |
| EA-16 IR analysis validity and preservation | CYR-DOC-0092 | Individual IR analysis produces its own result; pass manager does not produce semantic facts | CYR-DOC-0092 pass-manager/verifier integration validates validity and preservation claims | CYR-DOC-0092 | IR transforms, IR verifier, PPP/ABI stages consuming IR analyses | OPT decisions Open; no second global evidence manager should be introduced |
| EA-17 Physical Passing Plan validation | CYR-DOC-0074 and approved semantic/Place/CFG/ABI inputs | Smart Passing package/proposal may produce a candidate plan; compiler-owned PPP validator produces acceptance/rejection verdict | Compiler-owned PPP validator; requires current authoritative input facts and ABI constraints | Frontend coordinator for upstream facts; IR pass manager for post-IR dependencies; exact PPP lifecycle Open | ABI lowering only after acceptance | PPP-vs-ABI-only/no-call route and SP-031 Open; PPP cannot produce source Type, Place, effect or ABI facts |
| EA-18 ABI classification and physical result transport | CYR-DOC-0095 target ABI contract and exact target profile | Compiler-owned target ABI classifier/lowering | ABI classifier/backend verifier; caller/callee consistency checks | Target/snapshot identity coordinated by CYR-DOC-0086; target ABI domain under 0095 | Physical call emission, caller result extraction and callee result placement | Mandatory before physical call emission; detailed ABI profile/decisions Open |

## 4. Explicit conflict and non-substitution register

| Conflict / tempting shortcut | Required resolution |
|---|---|
| Profile conformance vs Place/ownership as EA-10 producer | Resolved: Frontend Profile Conformance Analysis is the sole profile-scoped PlaceNonApplicability producer; it cannot produce positive Place facts. |
| PlaceNonApplicability vs OwnershipCleanupNonApplicability | Separate proof families and producers: Profile Conformance for the former; Source Ownership/Drop Cleanup Analysis for the latter. Neither substitutes for the other. |
| Source CFG vs IR CFG | Source CFG/effects are frontend facts needed before lowering; CYR-DOC-0091 owns logical IR CFG representation/analysis. Neither substitutes for the other. |
| Frontend fact lifecycle vs IR analysis lifecycle | CYR-DOC-0085 coordinates frontend facts; CYR-DOC-0092 coordinates post-IR analyses. No competing global pass manager. |
| VLU verdict vs semantic fact | VLU acceptance certifies dependency completeness for a lowering boundary; it does not create type, binding, effect, ownership or provenance facts. |
| Lowering preservation vs IR pass preservation | CYR-DOC-0088 validates source-to-IR mapping/preservation; CYR-DOC-0092 validates post-IR pass analysis-preservation claims. |
| Semantic preservation verifier as one undifferentiated authority | Decompose into source fact producer, 0088 lowering-boundary validator, owning IR verifiers and 0092 pass-preservation validator. No separate producer authority is established. |
| PPP validator vs ABI classifier | PPP validator accepts/rejects an optional semantic-to-carrier plan; ABI classifier independently owns target physical classification and ordinary call/result transport. |
| No-Drop vs normal return/effects | OwnershipCleanupNonApplicability is limited to source ownership/Drop cleanup. It does not prove purity, termination, no panic/unwind/cancellation, runtime cleanup absence or normal return; EA-08 remains separate. |
| LLVM carrier vs source/IR/ABI type identities | No cross-domain identity inference. A matching LLVM carrier does not establish source type equality or ABI classification. |

## 5. Invalidation ownership

Invalidation is domain-owned. The coordinator that notices a dependency change does not thereby become the producer of the invalidated fact.

| Changed input or fact | Primary invalidation owner | Required downstream effect |
|---|---|---|
| Source bytes, language/profile version, frontend configuration or source dependency graph | CYR-DOC-0086 snapshot/session | New or incompatible snapshot; all source-derived facts and VLU become non-current |
| Syntax/AST/recovery or source provenance | CYR-DOC-0085 and owning frontend producer | Invalidate declaration/binding and all dependent semantic facts; rebuild provenance |
| Declaration, namespace, binding or callee target | CYR-DOC-0085 plus resolver | Invalidate SourceType/signature where dependent, call graph, effects, CFG-dependent call facts, Place and VLU |
| Source type/operation rule or canonical Type identity | CYR-DOC-0085 plus type/operation analysis | Invalidate typed facts, Place projections/ownership, source-to-IR mapping and VLU |
| Call graph, source CFG, call effects or termination assumptions | CYR-DOC-0085 plus owning source analysis | Invalidate dependent effect/normal-return, ownership dataflow and VLU |
| Place, alias, initialization, Move, borrow or Drop semantics/facts | CYR-DOC-0085 plus Place/ownership producer | Invalidate relevant ownership/cleanup proofs, VLU, lowering evidence and dependent PPP plans |
| Frontend-to-IR mapping or provenance disposition | CYR-DOC-0088 boundary | Invalidate affected lowered entities and semantic-preservation evidence; rerun/validate lowering |
| Logical IR mutation or IR analysis dependency | CYR-DOC-0092 and owning IR analysis | Invalidate dependent IR analyses and preservation claims; do not retroactively repair stale frontend facts |
| Target triple, ABI profile, data layout or backend capability | CYR-DOC-0086 target/config snapshot binding and CYR-DOC-0095 | Invalidate ABI classification and target-dependent PPP validation; source Type semantics remain target-independent |
| PPP proposal/schema/input evidence | Compiler-owned PPP validator under CYR-DOC-0074 | Invalidate PPP verdict; no physical use until revalidated |

Unknown mutation impact is conservative invalidation, not implicit preservation. Exact preservation record schema remains open and must reconcile with CYR-DOC-0085 and CYR-DOC-0092 rather than define a competing taxonomy.

## 6. Validator boundaries

### 6.1 VLU validator

The VLU validator is an atomic boundary validator. It verifies that every required source fact exists, comes from its declared authority, refers to the exact subject/scope and compatible canonical snapshot, has complete current dependencies, and is admissible under the approved profile. It returns an acceptance verdict/capability or rejection with diagnostics.

It does not:
- re-resolve names or overloads;
- infer SourceType identity;
- build a missing call graph or effect summary;
- infer Place/ownership/Drop non-applicability;
- create source provenance;
- invent a source-to-IR mapping;
- turn Unknown, Missing, Stale or Conflicting evidence into success.

### 6.2 Lowering preservation validator

Under CYR-DOC-0088, the lowering boundary validates each consumed source fact's disposition: preserved as an equivalent logical IR fact, recomputed by an approved receiving analysis, or explicitly invalidated because no downstream consumer relies on it. It checks mapping/provenance and rejects silent fact loss.

It is not the producer of the original source fact. It is not the post-IR pass manager and it cannot use a successful structural IR verification as a substitute for source semantic preservation.

### 6.3 IR preservation and verifier integration

CYR-DOC-0092 owns the validity lifecycle for analyses after logical IR exists. Individual analyses produce their domain results; the pass manager checks declared dependencies, invalidation and preservation claims. CYR-DOC-0089/0091/0094 own their corresponding logical IR contracts and verifier domains.

No generic verifier may certify semantic facts outside its domain. A single phrase such as “IR verified” must not collapse structural, type, CFG/effect, ownership, provenance, ABI and Smart Passing validation into one Boolean.

### 6.4 Smart Passing and ABI validators

A PPP validator checks a candidate plan against the authoritative source/IR semantic facts, Place/ownership facts or approved proof, call/effect constraints and the target ABI inputs required by the approved route. It cannot manufacture those inputs.

The ABI classifier independently classifies the logical signature for the exact target profile and owns ordinary physical parameter/result transport, including caller extraction of call results and callee placement of returned values. SP-031 remains limited to the separately unresolved Smart Passing scope at non-call transfer boundaries.

## 7. Minimum conformance fixture obligations

These are proposed fixture families, not executable tests. They should be mapped to the existing P1-01 Conformance Fixture Matrix only after owner decisions and owning schemas close.

| Fixture family | Positive case | Negative / invalidation case | Primary authority |
|---|---|---|---|
| EPA-SNAP | All fact handles belong to one compatible snapshot | Cross-snapshot handle, stale source/profile revision | CYR-DOC-0086 |
| EPA-BIND | Every use resolves to exact Symbol identity | Unresolved/ambiguous name, changed callee invalidates dependent facts | Name-resolution authority / 0085 |
| EPA-TYPE | Canonical SourceTypeId preserved through typed representation | Unknown Type, different SourceTypeId with same LLVM carrier | GA-05 / source type authority |
| EPA-CALL | Complete module call graph and exact callee identity | Missing edge, unresolved call, prohibited cycle after policy approval | GA-06/07/08 / 0085 |
| EPA-EFFECT | Every admitted call has a current effect/normal-return result | Divergence/exception/cleanup unknown treated as normal return | GA-08/09/13 / source execution authority |
| EPA-PLACE | Required Place/ownership facts are complete | Missing Move/Borrow/Drop fact or stale ownership dependency | CYR-DOC-0083 / source ownership authority |
| EPA-PLACE-NA | Approved typed non-applicability proof is accepted | Grammar-only exclusion, scalar-label shortcut, forged/stale proof | Owner-selected EA-10 producer |
| EPA-CLEANUP-NA | Approved cleanup non-applicability proof covers every admitted exit | Reuse of Place proof as Drop proof; unknown exit behavior | Cleanup/Drop authority |
| EPA-VLU | Complete compatible dependency closure atomically accepted | Missing, conflicting, stale, recovery-state or unknown dependency | CYR-DOC-0088 |
| EPA-LOWER | Every source fact has an explicit preserve/recompute/invalidate disposition | Silent fact drop, source/IR identity conflation | CYR-DOC-0088 |
| EPA-IR-PRESERVE | IR pass preserves only validated analysis invariants | Unverified preservation claim or mutation without invalidation | CYR-DOC-0092 |
| EPA-PPP-ABI | Accepted PPP and ABI class agree for the exact target profile | PPP used as ABI classifier; ABI-only fallback without owner approval | CYR-DOC-0074 / 0095 |

## 8. Required owner decisions and blockers

1. Close GA-05 D01–D12 and the source type/value/address-observability clauses.
2. Close GA-06/07/08/09/13 and the source CFG/call/effect/normal-return contract.
3. Close the exact EA-10 profile applicability catalog, proof subject and validator contract under CYR-DEC-GATEB-PLACE-NA-001.
4. Close the EA-11 ownership/Drop analysis inputs, complete subject/exit coverage and validator contract under CYR-DEC-GATEB-CLEANUP-NA-001.
5. Close the relevant CYR-DOC-0083 Place/ownership decisions and source ownership authority.
6. Reconcile frontend fact producer schemas and lifecycle with CYR-DOC-0084/0085/0086.
7. Close VLU/lowering acceptance and preservation decisions under CYR-DOC-0088.
8. Close logical IR/type/CFG/verifier and post-IR analysis lifecycle decisions under CYR-DOC-0089/0091/0092/0094.
9. Explicitly decide PPP-required, approved ABI-only, or no-PPP/no-call route; no implicit fallback.
10. Close ABI classification and ordinary call/result transport under CYR-DOC-0095.

The order is a dependency proposal, not an owner-approved sequence. No decision is approved by this matrix.

## 9. Authority and source-status caveats

- CYR-DOC-0083/0085/0086/0088/0092 v0.2 are Draft / Proposed new editions; they are not recovered historical v0.1 originals.
- CYR-DOC-0074 and other Gate B owners remain subject to their current registry status and open decision IDs.
- Path B is selected; CYR-SPEC-P1-01 v0.1.0 is the new bounded authority track. Historical originals remain Unverified.
- Existing Frontend Semantic Fact Producer Matrix and VLU closure artifacts remain useful proposals; this matrix reconciles authority boundaries and does not silently supersede their source records.
- Gate A and Gate B remain Open. GA-05 remains Open / blocking. SP-031 and PPP-vs-ABI-only remain Open.
- No compiler producer, VLU validator, preservation validator, PPP validator or ABI lowering implementation is claimed by this document.

## 10. Changelog

- **0.2.0 — 2026-12-25:** Reconciles EA-10/EA-11 with CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001. Records Profile Conformance as sole profile-scoped PlaceNonApplicability producer and Source Ownership/Drop Cleanup Analysis as sole OwnershipCleanupNonApplicability producer. Exact proof inventories/schemas/validators and implementation remain Open; no gate closure or implementation milestone changed.
- **0.1.0 — 2026-12-25:** Added a cross-domain producer/validator/coordinator/consumer authority matrix. Reconciled source fact production, VLU validation, lowering preservation, post-IR analysis lifecycle, Smart Passing validation and ABI classification. Kept PlaceNonApplicability and CleanupNonApplicability producer authority explicitly unresolved. No owner decision, normative clause, gate status or implementation milestone changed.


## 7. D09 evidence schema proposal — 2026-12-25

The proposed [P1-01 D09 Proof Evidence Schema and Validation Contract v0.1.6](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.2.md) refines EA-10/EA-11 payload and validation obligations without changing producer authority. It preserves independent Place and cleanup results, exact snapshot/source-unit binding, typed subject manifests, complete role coverage, fail-closed statuses and VLU validation. CYR-DOC-0085/0086/0088 still own the hosting contracts. This proposal does not approve ID encodings, cache keys, serialization or APIs; no proof issuance or implementation is claimed.


## 8. D09 immutable evidence state clarification — 2026-12-25

The D09 proposal v0.1.1 distinguishes producer outcome, independent proof-family validator verdict and external freshness. A proof record remains immutable after publication; staleness is represented by a separate validation/validity result. Place and cleanup validators have separate contracts, while shared utilities may be reused without merging authority. This remains Proposed; no validator or proof producer implementation exists.


## 9. D09 source-unit proof scope and VLU granularity — 2026-12-25

The v0.1.2 D09 proposal clarifies that evidence subjects remain complete source units. A future function-scoped VLU must retain the parent SourceUnitId/module context and validate its function membership against the full source-unit proof coverage; it cannot reissue a narrowed proof. This does not decide VLU-01. The schema remains Proposed; no proof issuance or implementation exists.


## 10. D09/VLU module-context and identity reconciliation — 2026-12-25

Accepted VLU-OD-01/08 require one function per VLU plus an independently Accepted immutable module-validation context. D09 Place and Cleanup proofs remain full source-unit scoped and do not replace that context. Each function VLU checks its membership in the complete D09 coverage and consumes module context under the same compatible snapshot/dependency generation. D09 schema v0.1.3 now refers to the 0086-owned canonical unit identity through an opaque reference; it does not invent SourceUnitId. SESSION-001 identity mapping and proof issuance remain Open.


## 11. D09 canonical unit identity owner wording correction — 2026-12-25

D09 v0.1.4 no longer claims that CYR-DOC-0086 already defines SourceUnitId. It requires an opaque unit-identity reference resolved by 0086's canonical compilation-unit/source-unit mapping. SESSION-001 remains Open for exact identity representation and encoding. The accepted function-VLU/module-context architecture remains unchanged.


## 12. D09 snapshot and producer-result identity ownership — 2026-12-25

D09 v0.1.5 now uses opaque owner-resolved references: canonical snapshot identity from 0086; producer-result identity and atomic publication generation from 0085, bound to the 0086 session/snapshot context. Source revision, snapshot identity, producer result and publication generation remain distinct. The schema does not create CompilationSnapshotId or EvidenceId domains. SESSION-001 and FRONT-005/018 remain Open.


## 13. Final D09 canonical identity reference wording — 2026-12-25

D09 v0.1.6 removes all active assumptions about canonical snapshot/unit/result ID field names. Opaque references resolve through 0086 for snapshot/unit identities and 0085 for producer-result/publication generation. SESSION-001 and FRONT-005/018 remain Open.


## 14. Current D09 proof-scope, schema and fixture reconciliation — 2026-12-25

The former v0.2.7 table rows correctly identified the two D09 producer authorities but understated the accepted closure of their ICP-1 subject inventories. Current bounded status:

- PlaceNonApplicability producer authority and exact typed source-unit applicability roles are Accepted by CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0.
- OwnershipCleanupNonApplicability producer authority and exact typed source-unit value/transfer/single-normal-exit coverage are Accepted by CYR-DEC-GATEB-CLEANUP-NA-001 and CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0.
- The two proof families remain independent, independently produced, independently validated and independently invalidated.
- D09 evidence schema v0.2.1 is Proposed/non-normative. It is not a wire format or implementation authorization.
- VLU-OD-01/04/05/06/07/08/09/10 are accepted by CYR-DEC-0088-VLU-001 v0.2.0. Function VLU plus a separately validated immutable module context is binding. D09 proofs remain complete source-unit scoped.
- The conformance matrix v0.2.47 contains 376 unique scenarios, all Blocked, including P1-D09-001…014.

Remaining D09 implementation blockers are the canonical 0085 producer/fact lifecycle interfaces, 0086 identity/dependency/compatibility schemas, 0088 VLU capability/atomic acceptance/lowering-preservation interfaces, proof-family-specific independent validators, producer implementation and executable conformance. The proof subject is Accepted; proof schema and issuance are not.

- **0.2.8 — 2026-12-25:** Reconciles EA-10/EA-11/EA-14 with accepted D09 proof scope and VLU decisions; records D09 schema v0.3.0 and fixture matrix v0.2.47. No proof issuance, implementation or Gate B closure claimed.


## 15. D09 schema v0.2.2 and CompilationUnitId reconciliation — 2026-12-25

The current D09 evidence schema is CYR-P1-01-D09-EVIDENCE-SCHEMA v0.2.2, Proposed/non-normative. It corrects the residual historical source-baseline note to CYR-SPEC-P1-01 v0.40.0 and resolves the D09 unit reference to the conceptual CompilationUnitId domain accepted by SESSION-002. Concrete identity representation/allocation and 0085/0086/0088 hosting schemas remain Open.

The current D09 proof-scope decision is CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0. It accepts complete source-unit subjects and exact Place/cleanup role coverage, including one normal source exit per function. It does not accept evidence schema serialization, proof IDs, validator algorithms or implementation.

The current fixture baseline is Conformance Matrix v0.2.50: 376 unique scenarios, all Blocked. P1-D09-001…014 are dedicated D09 evidence, freshness and VLU integration scenarios.

- **0.2.9 — 2026-12-25:** Updates current D09 schema baseline to v0.2.2 and records the accepted conceptual CompilationUnitId boundary. Proof schema/issuance remain Open; Gate B remains Open.


## 16. D09 schema field cross-reference and current fixture baseline — 2026-12-25

D09 evidence schema v0.3.0 uses compilation_unit_identity_ref as an opaque typed reference to the conceptual CompilationUnitId domain accepted under SESSION-002. It does not define the identity representation, allocation, serialization or persistence. Conformance Matrix v0.2.48 updates schema references only; it preserves 376 unique fixture IDs, all Blocked.

- **0.2.10 — 2026-12-25:** Updates D09 schema and conformance matrix references to v0.2.3/v0.2.48 after the field cross-reference correction. No producer, validator or proof issuance is implemented.


## 17. Current D09 cross-specification baseline — 2026-12-25

The current D09 cross-specification integration audit is v0.2.2. It aligns the v0.2.3 Proposed evidence schema, accepted D09 proof scope and producer decisions, 0085/0086/0088 ownership boundaries and the 376-scenario matrix v0.2.48. This matrix remains a non-normative authority analysis; it does not approve schema or implementation.

- **0.2.11 — 2026-12-25:** Records current D09 integration audit v0.2.3 and matrix v0.2.48. No implementation or gate closure.


## 18. Current D09 historical-status correction — 2026-12-25

Conformance Matrix v0.2.49 now explicitly treats the early v0.1.1 "producer authority unresolved" note as historical and superseded. Current EA-10/EA-11 status remains: producer authority and proof subjects Accepted; schema v0.2.3 Proposed; validators, proof issuance and implementation Open. The current integration audit is v0.2.3; matrix baseline is v0.2.49 with 376 unique Blocked scenarios.

- **0.2.12 — 2026-12-25:** Records the historical-status correction and current D09 matrix/integration baseline. No implementation or gate closure.


## 19. Accepted D09 logical schema and conformance status — 2026-12-25

CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001 accepts CYR-P1-01-D09-EVIDENCE-SCHEMA v0.3.0 as the normative logical schema and validation contract. EA-10/EA-11 producer authority and proof subjects remain Accepted. The accepted schema does not close concrete 0085/0086/0088 hosting interfaces, identity encodings, pass/fact APIs, validator algorithms, proof issuance or implementation.

Conformance Matrix v0.2.50 contains 380 unique scenarios, all Blocked. P1-D09-015…018 cover proof-family schema versioning, independent producer/validator state, owner-resolved identity references and lowering-preservation dispositions. The current integration audit is v0.2.4.

- **0.2.13 — 2026-12-25:** Records accepted logical D09 schema v0.3.0 and current matrix/integration baseline. No proof producer, validator or Gate B implementation claimed.


## 20. VLU and lowering contract current D09 reconciliation — 2026-12-25

The current VLU owner addendum is CYR-DEC-0088-VLU-001 v0.3.1; the current lowering-owner specification is CYR-DOC-0088 v0.4.0. Both now recognize the accepted D09 proof scope and logical evidence schema v0.3.0. Function VLU plus immutable module context, atomic acceptance, lifetime, dependency closure and per-fact lowering disposition remain binding accepted architecture.

Concrete 0088 capability/handle representation, publication and reclamation algorithms, and lowering-preservation record encoding remain Open. This does not reopen or duplicate the D09 semantic producer authorities. Current D09 integration audit is v0.2.5; Conformance Matrix v0.2.50 has 380 unique Blocked scenarios.

- **0.2.14 — 2026-12-25:** Records current VLU addendum/lowering specification reconciliation with accepted D09 logical schema. No VLU implementation or proof issuance claimed.
