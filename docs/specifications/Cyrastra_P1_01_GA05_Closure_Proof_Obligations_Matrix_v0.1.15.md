# Cyrastra P1-01 — GA-05 Closure Proof Obligations Matrix

**Document ID:** CYR-P1-01-GA05-PROOF-MATRIX  
**Version:** 0.1.15  
**Date:** 2026-12-25  
**Status:** Engineering proof-obligation matrix / Proposed — not normative; reconciles accepted bounded D01–D05/D06–D10 decisions and accepted D11/D12 mapping architecture; D11 concrete schemas/mapping entry and D12 Windows x64 ABI profile/ABI-only route accepted within ICP-1; implementation/conformance remain Open  
**Authority:** CYR-SPEC-P1-01 v0.16.0; CYR-DEC-GA05-TYPE-CORE-001; CYR-DEC-GA05-TRANSFER-001; CYR-DEC-GA05-DROP-001; CYR-DEC-TYPE-MAP-001; and the canonical Gate A owner decision register  
**Branch:** `develop`  
**Gate status:** GA-05 Open / blocking; Gate A Open; dependent Gate B contracts Open

## 1. Purpose and non-authority

This matrix converts the twelve detailed GA-05 review items (D01–D12) into independently reviewable closure obligations. It is intended to prevent a type decision from being treated as complete merely because a spelling or backend carrier has been selected.

This document:
- does not approve any additional D01–D12 option beyond the explicit accepted decisions referenced above;
- does not change the canonical Gate A register;
- does not define normative Cyrastra syntax or semantics;
- does not authorize Lexer/Parser, typed frontend, source-to-IR or ABI implementation;
- does not establish that the current compiler has any of the listed proof capabilities.

The canonical Gate A register remains the only authority for owner dispositions. A future normative P1-01 revision must contain the selected clauses; Gate B owning specifications must define their own schemas and verification contracts.

## 2. Closure model

GA-05 can close only when all four evidence classes exist and agree:

1. **Owner disposition:** every detailed choice is explicitly Accepted, Rejected or Deferred in the canonical register. An accepted high-level ICP-1 premise does not silently settle its detailed wording.
2. **Normative source contract:** the versioned P1-01 authority defines exact source identity, value semantics, legal positions, transfer semantics and exclusions.
3. **Compiler-owned proof:** each admitted source/typed-IR construct is checked against the closed contract. Proofs are bound to a compilation snapshot and fail closed when missing or stale.
4. **Cross-layer conformance:** source fixtures, typed representation, logical IR, ABI mapping and Smart Passing boundaries demonstrate preservation without conflating identity domains.

A row is not closed by documentation cross-reference alone. A proof obligation is not satisfied by a package-provided boolean, LLVM type spelling, ABI register assignment, or an unverified assumption.

## 3. D01–D12 proof obligation matrix

| ID | Owner question / current state | Normative clause required | Compiler-owned proof obligation | Minimum conformance evidence | Downstream owner |
|---|---|---|---|---|---|
| D01 | Exact source spelling and canonical Type identity — Accepted within ICP-1; concrete SourceTypeId schema accepted within ICP-1 by CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 | Case-sensitive spelling; one profile-scoped source Type identity; identity/version scope; exact equality predicate; unknown names rejected | Resolve each annotation to a stable SourceTypeId; prove all equal annotations reference the same canonical identity; reject unresolved names | Canonical spelling accepted; case variant and unknown spelling rejected; same LLVM carrier cannot make distinct source IDs compatible | Gate A; TYPE-001/002/006/007 |
| D02 | Width, signedness and mathematical value domain — Accepted within ICP-1 | Fixed width, signedness and mathematical domain stated independently of host/backend | Type metadata carries exact width/signedness/domain; no target-derived inference; lowering map preserves the domain | Metadata assertions; reject wrong width/signedness; target variation leaves source domain unchanged | Gate A; TYPE-003/005 |
| D03 | Representation-independent mathematical value semantics — Accepted within ICP-1 | State whether values are mathematical and representation opaque; define a value-preservation relation; explicitly exclude implied bitwise guarantees | Validate every admitted operation against the abstract value domain; ensure lowering does not expose carrier representation | Same logical behavior under different legal carriers; source equality/diagnostics independent of LLVM type names | Gate A; TYPE-005; IR lowering |
| D04 | Alias policy — empty ICP-1 alias set Accepted | Exact alias set and canonicalization rule; if empty, state that explicitly for P1-01 only | Reject every unlisted alias before typed IR; imports/metadata cannot inject aliases | Canonical spelling accepted; each excluded alias rejected; full-language alias roadmap unaffected | Gate A; TYPE-006/007 |
| D05 | Legal positions and expression domain — Accepted within ICP-1 by CYR-DEC-GA05-D05-001 | Parameter/result annotation positions; ParameterReference and DirectCallResult node kinds; closed exclusions and context boundary | AST/typed-AST verifier accepts only listed positions/forms; no unknown node may pass through permissive fallback | Positive fixtures for every admitted position/form; negative fixtures for every excluded category | Gate A; PAR/SEM; IR-004/005 |
| D06 | Parameter binding immutability/storage identity — bounded logical semantics Accepted; grammar/proof details Open | Immutable logical binding; source cannot rebind it or observe its storage identity; ParameterId is declaration identity, not physical storage | Reject rebinding/address-taking/address comparison/reference construction/implicit borrow; preserve snapshot-scoped declaration identity; prove no admitted operation exposes storage identity | Assignment/address/borrow negatives; positive parameter-value use after D05/grammar closure; typed AST verifier evidence | CYR-DEC-GA05-TRANSFER-001; Gate A; PLACE and IR |
| D07 | Logical by-value argument transfer Accepted; call scope/evidence Open | Admitted arguments transfer logical values only; no source borrow/reference/Place/caller-storage capability; physical byte copy not required | For every eventually admitted call, prove exact callee, ordered mapping and type compatibility; independently prove no excluded borrow/retention/escape capability; keep effects/normal return separate | Positive call only after GA-06/07/08 closure; borrow/reference/Place negatives; wrong arity/type; stale call proof invalidation | CYR-DEC-GA05-TRANSFER-001; GA-06/07/08; IR call; PLACE |
| D08 | Logical by-value result/provenance Accepted; expression inventory/evidence Open | Result has declared logical source type and exact expression provenance; no source-visible borrow/reference/Place/caller-storage capability; unobservable physical sharing remains permitted | Preserve provenance separately from ABI location; reject observable borrowed results; ABI lowering owns ordinary call-result extraction/placement; SP-031 remains non-call only | Return-expression fixtures only after GA-09/13 closure; borrowed-result negatives; IR provenance and caller/callee ABI agreement | CYR-DEC-GA05-TRANSFER-001; GA-09/13; IR return; ABI; SP-031 |
| D09 | Exact Int64 no-Drop type property and complete ICP-1 applicability/proof subjects Accepted; proof schemas, validators and issuance Open; producer authorities selected | The exact canonical ICP-1 Int64 has only its abstract integer value, no embedded reference/resource payload and no user Drop/per-value source ownership destruction obligation. PlaceNonApplicability and OwnershipCleanupNonApplicability remain separate proof families; their exact ICP-1 subjects and normal source exit coverage are accepted by CYR-DEC-P1-01-D09-PROOF-SCOPE-001. | PlaceNonApplicability producer is Frontend Profile Conformance Analysis under CYR-DEC-GATEB-PLACE-NA-001; OwnershipCleanupNonApplicability producer is Source Ownership/Drop Cleanup Analysis under CYR-DEC-GATEB-CLEANUP-NA-001. Require complete typed subject, approved applicability catalog, exact SourceTypeId/profile provenance, complete calls and required exits, snapshot binding, invalidation and independent validation. Never infer from LLVM carrier/width. | Positive exact-Int64 type-property proof; complete profile coverage; reject Place-dependent/unknown operation; independent cleanup proof; reject wrapper/other type and carrier-only heuristic; missing/stale/partial proof fails closed; Place and cleanup proofs cannot substitute | CYR-DEC-GA05-DROP-001; CYR-DEC-GATEB-PLACE-NA-001; CYR-DEC-GATEB-CLEANUP-NA-001; CYR-DOC-0027/0083/0085/0086/0088 |
| D10 | Exact canonical source Type identity; no implicit conversion — Accepted within ICP-1 | Exact source Type identity equality; explicit promotion/conversion/cast policy | Type checker compares canonical source identities, not LLVM carriers or width alone; reject unapproved conversions | Same ID accepted; distinct ID with same carrier rejected; conversion/cast fixtures rejected if excluded | Gate A; TYPE-006/028; SEM |
| D11 | Identity-domain separation and explicit versioned mapping architecture plus concrete ICP-1 SourceTypeId/LogicalIRTypeId schemas and Int64 mapping entry — Accepted; serialization and implementation Open | Explicit mappings and provenance across four distinct identity domains | Validate exact typed SourceTypeId → LogicalIRTypeId tuple and mapping-rule generation; preserve source provenance; reject cross-domain IDs and carrier/ABI inference | Exact Int64 mapping; cross-domain ID rejection; generation compatibility; snapshot separation; collision rejection; target-only change preserves mapping; same LLVM carrier does not collapse IDs | TYPE; IR; ABI; backend |
| D12 | Target-independent mapping architecture, bounded Windows x64 Int64 ABI profile and explicit ABI-only route — Accepted within ICP-1; implementation/conformance Open | Source type contract remains target-independent; ABI classifier owns physical classification; Smart Passing may not alter semantics | Validate exact cyrastra.windows-x86_64.microsoft-x64.int64.v1 profile, positional integer argument classification, RAX result, frame/unwind obligations and caller/callee agreement. ABI-only is explicitly selected for ICP-1; no-call is rejected; no implicit PPP/ABI route switching. SP-031 is limited to Smart Passing at non-call transfer boundaries and does not transfer ordinary call-result extraction/ABI return placement away from ABI lowering | Target/profile mismatch rejected; positions 1–4 RCX/RDX/R8/R9; positions 5+ stack; 32-byte shadow space; 16-byte stack alignment; RAX result; register/unwind obligations; ABI-only route accepted without PPP; no-call and implicit route switching rejected; SP-031 remains separate | ABI-001…; SP-008/010/013/014/020; SP-031

## 3.1 D05 accepted inventory and residual proof boundary

D05 is Accepted within ICP-1 by CYR-DEC-GA05-D05-001. The only legal annotation positions are ordinary function parameter types and function result types, and the only admitted value-expression node kinds are ParameterReference and DirectCallResult. This is a node-kind inventory, not concrete grammar or context authorization. In particular, call argument contexts remain under GA-06; return placement and fallthrough remain under GA-09/13. All other annotation positions and expression families listed in the decision record are excluded from ICP-1. The conformance matrix must retain positive/negative scenarios as Blocked until grammar, dependent decisions and implementation exist.

## 4. Cross-cutting proof rules

### 4.1 Identity domains are non-interchangeable

The implementation must preserve at least these distinct concepts:

- **SourceTypeId:** identity selected by source-language name resolution and type checking.
- **IR TypeId:** logical type entity used by Cyrastra IR.
- **LLVM carrier:** backend representation selected by lowering.
- **ABI class:** target-specific physical classification of a logical parameter/result.

Equality in one domain does not establish equality in another. In particular, LLVM `i64` is not a source-language type declaration and does not determine the Microsoft x64 ABI contract by itself.

### 4.2 Proof provenance and invalidation

Every compiler-owned proof must identify:
- the exact subject (type, parameter, call, result or function);
- the compilation/source snapshot and relevant IR revision;
- the authoritative producer and verifier version;
- assumptions and dependent analyses;
- the conditions that invalidate it.

Any edit or transformation changing source identity, signature, call target, argument order, result provenance, type graph, ownership facts, target profile or relevant IR must invalidate dependent proof records. Missing, unknown or stale evidence is rejection, not permission.

### 4.3 No-Drop is not a termination or effects proof

The absence of ownership cleanup does not establish:
- purity;
- normal return;
- absence of divergence;
- absence of panic, exceptions or unwind;
- cancellation safety;
- absence of runtime cleanup unrelated to source Drop.

Those facts belong to separate call-effect and CFG contracts. An acyclic call graph plus a single syntactic return is not sufficient unless the admitted call contract separately proves normal return.

### 4.4 ABI and Smart Passing ordering

Logical source and IR semantics must be fixed before physical lowering. ABI classification is mandatory for physical call emission. Smart Passing is a distinct optional physical optimization and cannot substitute for ABI classification or semantic proof.

Ordinary physical ABI result extraction and callee result placement belong to ABI lowering, independently of whether Smart Passing is selected. SP-031 concerns the separate unresolved scope of Smart Passing at non-call transfer boundaries (for example, return-value optimization beyond ordinary ABI transport, aggregates, closure/task captures); it must not be used to assign ABI ownership of ordinary call results.

### 4.5 Call-result ABI ownership versus SP-031

The cross-contract audits establish a distinction that must remain explicit in every closure packet:

- A direct call's logical result is an IR value with the callee's logical result Type.
- Physical extraction of that result at the caller and physical placement by the callee are ordinary ABI-lowering responsibilities, validated against the same logical signature and target profile.
- SP-031 does not decide who performs those ordinary ABI duties. It decides whether Smart Passing may optimize additional **non-call transfer boundaries**, such as return-value transfer optimizations, aggregates, closure/task captures.
- A PPP argument proof cannot be reused as result evidence. Conversely, ordinary ABI result classification does not establish source-level by-value semantics or ownership non-applicability.

Therefore, ordinary call-result conformance fixtures and SP-031 non-call-transfer fixtures must be separate.

## 5. Required fixture families

The existing P1-01 Conformance Fixture Matrix remains the fixture registry. This matrix adds the following minimum coverage requirements; it does not mark any fixture executable or passing.

| Family | Required positive cases | Required negative/adversarial cases |
|---|---|---|
| Source identity | Canonical annotation and consistent repeated use | Unknown spelling, case variant, excluded alias, duplicate/incompatible identity |
| Domain | Exact signed-64 metadata | Unsigned/different-width substitution; target-dependent source domain |
| Expression/position | Every approved parameter/result/value form | Every excluded syntax node and annotation position |
| Parameter/call | Immutable parameter reference and valid resolved direct call | Rebinding, address observation, borrow, wrong target, arity/type mismatch, escape |
| Result / ABI | Logical value return; call-result SSA value; caller extraction and callee ABI placement agree | Borrowed/aliased result, mismatched type, unproven provenance, wrong ABI class/profile |
| Ownership | Compiler-produced no-Drop proof for admitted graph | Ownership payload, Drop, cleanup edge, missing/stale proof |
| Identity mapping | Stable source-to-IR provenance | Source/IR ID collapse; equal LLVM carrier treated as source equality |
| ABI/Smart Passing | ABI classification from logical signature; separately validated PPP where selected; separate SP-031 non-call transfer fixture | Target mismatch, ABI omission, unvalidated PPP, semantic-mode mutation, implicit ABI-only fallback, call-result ABI test incorrectly delegated to SP-031 |

Each fixture must have a stable ID, exact source/IR input, expected diagnostic or proof outcome, dependency decision IDs, and lifecycle state. A fixture is **Blocked** until all decisions it exercises are approved and its required implementation exists.

## 6. Closure checklist

GA-05 remains Open until all are true:

- [ ] D01–D05 and D10 have explicit owner dispositions.
- [ ] D06–D09 and D11–D12 have precise normative wording and compiler-verifiable acceptance criteria.
- [ ] P1-01 contains the complete type and expression allowlists/exclusions.
- [ ] Source type identity and equality are explicit and versioned.
- [ ] Logical source value semantics and lowering preservation are explicit.
- [ ] Parameter, call and result transfer proofs are compiler-owned and snapshot-bound.
- [ ] No-Drop/ownership non-applicability is proven independently from CFG/effects.
- [ ] SourceTypeId, IR TypeId, LLVM carrier and ABI class remain distinct.
- [ ] ABI and Smart Passing ownership boundaries are explicit.
- [ ] Positive and negative conformance fixtures exist, execute, and pass.
- [ ] Gate B owning specifications and verifier contracts are closed consistently.

## 7. Findings and unresolved owner choices

1. **This matrix does not create owner decisions.** CYR-DEC-GA05-TYPE-CORE-001 accepts D01/D02/D03/D04/D10, and CYR-DEC-GA05-TRANSFER-001 accepts bounded D06/D07/D08 semantics within ICP-1. The matrix only records their proof obligations; it does not widen their scope.
2. **Accepted ICP-1 premises still require proof criteria.** Immutable logical by-value semantics and exclusion of ownership/Drop are not self-verifying; D06–D08 semantic acceptance does not close grammar or call/return eligibility.
3. **D05 boundary after acceptance.** The semantic type-position and value-node allowlists are Accepted within ICP-1 by CYR-DEC-GA05-D05-001. Concrete grammar remains Open, and the node inventory does not select call argument contexts, return placement, evaluation order or normal-return/effect rules.
4. **D07/D08 require call and return closure.** The semantic transfer contract depends on GA-06/07/08/09/13 and Gate B call/CFG rules.
5. **D09 is only partially resolved.** The exact built-in ICP-1 Int64 type has an accepted no-ownership-payload/no-user-Drop property, but function-level PlaceNonApplicability and OwnershipCleanupNonApplicability require independent compiler-owned proofs over the closed type/operation/call/exit inventory. No carrier heuristic is permitted.
6. **D11/D12 are boundary decisions, not implementation details.** Source, IR, LLVM and ABI identities remain separate; Smart Passing remains downstream and optional.

## 8. Cross-contract reconciliation notes

The following points were verified against the focused GA-05 source identity audit, the Source/IR/ABI/Smart Passing cross-contract audit, the Place/ownership non-applicability audit, the integrated TYPE/IR/ABI/Smart Passing readiness audit, the result/return transfer audit, the Smart Passing/ABI/Place/IR cross-spec audit, the evidence lifecycle proposal and the canonical Gate B dependency register:

1. No direct contradiction exists in the broad separation of source semantics, logical IR, ABI classification and optional Smart Passing.
2. The source-to-IR/LLVM value-preservation relation remains unapproved and unimplemented.
3. Producer authorities are selected: Frontend Profile Conformance Analysis for profile-scoped PlaceNonApplicability, and Source Ownership/Drop Cleanup Analysis for OwnershipCleanupNonApplicability. Exact applicability inventory, complete proof subject/exit coverage, schemas and validators remain Open.
4. Unknown, missing, stale or conditional evidence cannot authorize a PPP identity plan or an ABI-only path.
5. The ABI-only route is explicitly selected for ICP-1 by CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001; it is not an implicit fallback. No-call is rejected for ICP-1. General Smart Passing routes for future profiles remain separately Open.
6. Ordinary call-result ABI extraction/placement is distinct from SP-031's non-call Smart Passing scope.
7. No-Drop/non-applicability does not prove normal return, purity, absence of divergence, panic, unwind, cancellation or other effects.

These are clarifications of proof ownership and boundaries, not new source-language semantics.

## 9. Changelog

- **0.1.7 — 2026-12-25:** Records the bounded ICP-1 D05 acceptance: parameter/result annotation positions and ParameterReference/DirectCallResult node kinds; call argument contexts and return/effect placement remain separately owned. Previous v0.1.6 retained unchanged.

- **0.1.6 — 2026-12-25:** Reconciles D01–D04/D10 with the accepted ICP-1 type-core decision and D11/D12 mapping-architecture portions with CYR-DEC-TYPE-MAP-001. Concrete Type ID schemas, ICP-1 mapping entry, LLVM carrier, ABI classification and PPP-vs-ABI-only/no-call route remain Open. No Gate A/B closure or implementation authorization is created.
- **0.1.5 — 2026-12-25:** Reconciles D09 with CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001. Records selected producer authorities for the independent PlaceNonApplicability and OwnershipCleanupNonApplicability proof families; exact scope, coverage, schema, validator and proof issuance remain Open. No analysis omission, gate closure or implementation is authorized.
- **0.1.4 — 2026-12-25:** Corrects the D09 proof-obligation row to distinguish the Accepted exact-Int64 type-level no-ownership-payload/no-user-Drop property from the still-Open function-level PlaceNonApplicability and OwnershipCleanupNonApplicability proofs and producer routes. No analysis omission, gate closure or implementation is authorized.
- **0.1.3 — 2026-12-25:** Reconciles D09 with CYR-DEC-GA05-DROP-001: the exact built-in ICP-1 Int64 type-level no-ownership-payload/no-user-Drop property is Accepted, while function-level PlaceNonApplicability and OwnershipCleanupNonApplicability remain Open with independent proof obligations and unresolved producer authorities. No analysis omission, gate closure or implementation is authorized.
- **0.1.2 — 2026-12-25:** Reconciles the proof matrix with CYR-DEC-GA05-TYPE-CORE-001 and CYR-DEC-GA05-TRANSFER-001. Marks bounded D06/D07/D08 semantic cores Accepted while retaining their grammar/call/return proof dependencies; D09 remains Open with independent Place/Cleanup proof obligations and unresolved producer authority. No additional decision, gate closure or implementation status is created.
- **0.1.1 — 2026-12-24:** Reconciles D08/D09/D12 with the result/return, Place non-applicability, Smart Passing and evidence lifecycle audits. Explicitly separates ordinary call-result ABI lowering from SP-031 non-call Smart Passing scope; records unresolved PlaceNonApplicability producer ownership; prohibits implicit ABI-only fallback. No owner decision, normative clause, gate closure or implementation status changed.
- **0.1.0 — 2026-12-24:** Initial proof-obligation matrix derived from the GA-05 worksheet, owner review packet, Gate B type/ABI/Smart Passing proposals and evidence lifecycle audits. No owner decision, normative clause, gate closure or implementation status changed.


- **0.1.7 — 2026-12-25:** Reconciles the matrix with accepted D09 proof subjects and D11 concrete ICP-1 identity schemas/mapping entry; keeps proof issuance, serialization, implementation, D12 physical route and cross-layer conformance open.


## 10. D12 bounded Windows x64 ABI profile reconciliation — 2026-12-25

CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 accepts profile cyrastra.windows-x86_64.microsoft-x64.int64.v1 for x86_64-pc-windows-msvc/COFF, LLVM i64 as the backend carrier for the signed-64 logical type, positional RCX/RDX/R8/R9 and stack argument classification, 32-byte shadow space, 16-byte stack alignment, RAX scalar result, register preservation and required platform unwind metadata. It explicitly selects ABI-only for ICP-1 calls/results; PPP is not required for this trivial scalar route, and no-call is rejected. Smart Passing remains a separate package for future nontrivial strategy choices; SP-031 remains open globally. ABI classifier/backend implementation and cross-layer conformance remain required.

- **0.1.8 — 2026-12-25:** Records the accepted bounded D12 ABI profile and explicit ABI-only route while preserving implementation, unwind emission and conformance as Open obligations.


## 11. D09 evidence schema proposal reconciliation — 2026-12-25

[P1-01 D09 Proof Evidence Schema and Validation Contract v0.1.6](Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.2.md) proposes the common immutable evidence envelope, distinct Place/cleanup payloads, complete role coverage, result states, dependency/invalidation rules, independent validation and VLU consumption. It is explicitly Proposed/non-normative and does not close D09. CYR-DOC-0085/0086/0088 remain the owners of frontend producer lifecycle, identity/dependency records and VLU acceptance/preservation. Exact IDs, serialization, cache keys and APIs remain open. No proof instance or implementation exists.

- **0.1.9 — 2026-12-25:** Adds a reference to the proposed D09 evidence schema contract; proof issuance and hosting contracts remain Open.


## 12. D09 evidence state-model refinement — 2026-12-25

The v0.1.1 proposal separates immutable producer outcome, independent validator verdict and external freshness lookup. Place and cleanup validation contracts remain separate. This removes ambiguity about mutating an immutable proof when a dependency becomes stale. No owner decision, proof issuance or implementation is implied.

- **0.1.10 — 2026-12-25:** Reconciles the D09 evidence schema proposal v0.1.1 state-model refinement.


## 13. D09 source-unit proof scope clarification — 2026-12-25

D09 proposal v0.1.2 clarifies that the proof subject remains the complete typed source unit regardless of eventual VLU lowering-unit granularity. A function VLU must retain parent source-unit/module context and prove membership in the full unit-level proof coverage; it cannot narrow or reissue the D09 proof. VLU-01 remains open. No D09 proof issuance or implementation is implied.

- **0.1.11 — 2026-12-25:** Reconciles D09 schema proposal v0.1.2 source-unit/VLU scope clarification.


## 14. D09 reconciliation with accepted VLU function/module context — 2026-12-25

CYR-DEC-0088-VLU-001 v0.2.0 has already accepted one function per VLU plus a separately validated immutable module-validation context. The earlier VLU-01-open statement is stale. D09 proofs remain complete source-unit scoped; function VLU checks exact membership and consumes module context independently. The D09 schema v0.1.3 uses an opaque 0086-owned unit identity reference and does not create SourceUnitId. SESSION-001 identity mapping and proof issuance remain Open.

- **0.1.12 — 2026-12-25:** Reconciles D09 with accepted VLU-OD-01/08 and canonical unit identity ownership.


## 15. D09 canonical unit-identity owner wording correction — 2026-12-25

D09 proposal v0.1.4 consistently treats the unit identity as an opaque reference resolved by CYR-DOC-0086. The current 0086 v0.2 text does not define a SourceUnitId field; exact mapping and encoding remain Open under SESSION-001. No competing identity is created.

- **0.1.13 — 2026-12-25:** Reconciles D09 schema v0.1.4 canonical unit identity ownership wording.


## 16. D09 snapshot/result/publication identity ownership — 2026-12-25

D09 v0.1.5 no longer assumes canonical field names or domains for CompilationSnapshotId, EvidenceId or issued_at_revision. It uses opaque references resolved by 0086 (snapshot) and 0085 (producer result/publication generation). SESSION-001 and FRONT-005/018 remain Open; no new identity domain is created.

- **0.1.14 — 2026-12-25:** Reconciles D09 schema v0.1.5 identity ownership.


## 17. Final D09 canonical identity wording reconciliation — 2026-12-25

D09 v0.1.6 uses only opaque owner-resolved references for snapshot/unit identities (0086) and producer-result/publication generation (0085/0086 context). It does not assume finalized field names or create ID domains. SESSION-001 and FRONT-005/018 remain Open.
