# Cyrastra P1-01 — Consolidated Gate A Owner Decision Agenda

**Document ID:** CYR-P1-01-OWNER-DECISION-AGENDA  
**Version:** 0.5.0  
**Date:** 2026-12-25  
**Status:** Decision-preparation / Proposed — no owner decisions approved by this agenda  
**Branch:** `develop`  
**Canonical authority:** `docs/Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md`  
**Supporting analysis:** Gate A sequencing matrix v0.1.0; Owner Resolution Batches 1–4; GA-05 proof matrix v0.1.6; Normative Change Package v0.1.1; Gate B dependency register.

## 1. Purpose

This agenda consolidates the existing Gate A decision backlog into a small number of ordered owner-review sessions. It reduces repeated questions across Batches 1–4 and makes dependencies explicit.

It is **not** a new decision register. It does not change any canonical status, accept a recommendation, select a grammar, or authorize compiler implementation. Every decision must be recorded in the canonical Gate A register first; the normative specification and dependent Gate B owners are updated afterward.

## 2. Current baseline

| Item | Canonical state |
|---|---|
| AUTH-01 | Path B Selected; CYR-SPEC-P1-01 is a new bounded authority, currently v0.11.0; historical originals remain Unverified |
| ICP-1 Option A | High-level initial compiler profile direction Accepted |
| GA-05 D01–D10 | Bounded ICP-1 decisions Accepted; D09 applicability/proof subjects accepted, with schemas/validators/issuance Open; D11 concrete ICP-1 type identities and mapping accepted, with registry/implementation/conformance Open; D12 Windows x64 ABI profile and ABI-only route accepted, with backend validation/conformance Open |
| GA-05 D11/D12 | D11 concrete ICP-1 SourceTypeId/LogicalIRTypeId tuples and Int64 mapping accepted by CYR-DEC-P1-01-D11-TYPE-IDENTITY-001; D12 Windows x64 ABI profile and ABI-only route accepted by CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001; implementation and conformance remain Open |
| GA-01…GA-04 | Accepted within ICP-1 by CYR-DEC-GA01-GA04-001 |
| GA-06 | Accepted within ICP-1 by CYR-DEC-GA-CALL-RETURN-001 |
| GA-07 | Accepted within ICP-1 by CYR-DEC-GA-CALL-RETURN-001 |
| GA-01…GA-04 | Accepted within ICP-1 by CYR-DEC-GA01-GA04-001 |
| Gate A / Gate B | Open |
| Grammar Candidate | Non-normative candidate only |
| Conformance Matrix v0.2.46 | 341 unique scenarios; all Blocked |
| Implementation authorization | Not granted for conforming Lexer/Parser, typed frontend or source-to-IR |

**Status caution:** the agenda's recommended options are recommendations only. “Recommended” never means “accepted”.

## 3. Decision sequence

The sequence is dependency-driven. It is not a requirement to decide everything in one sitting.

| Order | Review session | Decisions | Why this order |
|---:|---|---|---|
| 0 | P1-01 boundary | GA-01, GA-02, GA-03, GA-04, GA-10, GA-11, GA-12, GA-15 | Establish the exact milestone, source unit and admitted declaration/expression envelope before detailed semantic closure. |
| 1 | Names and identity | GA-14 plus lexical LEX-01…LEX-11 dependencies | Declaration collection, references, calls and diagnostics require unambiguous identity and coordinate rules. |
| 2 | Source type contract | GA-05 D01–D12 | Type identity/value/transfer rules are a hard blocker for typing, signatures and source-to-IR mapping. |
| 3 | Calls and exits | GA-06, GA-07, GA-08, GA-09, GA-13; result/local/expression boundaries GA-10/11/12 | The call/return/effect profile and the result/local/expression boundary package are accepted within ICP-1; grammar and proof schemas remain open. |
| 4 | Diagnostics | GA-16 and the diagnostic authority / coordinate decisions | Final diagnostics depend on selected syntax, name binding, source spans and semantic failure modes. |
| 5 | Gate A closure review | All admitted GA and lexical decisions | Check exact normative clauses, exclusions, fixtures and Gate B traceability; only then consider Gate A closure. |

The ordering allows policy decisions in Session 0 to be considered early, but any unresolved upstream dependency must be carried forward explicitly.

## 4. Session 0 — P1-01 boundary

### 4.1 GA-01 — milestone output

**Recommendation:** P1-01 compiles admitted source declarations to Windows x86-64 COFF object files only. Process entry, executable linking, runtime startup and final executable production remain later milestones.

**Owner must choose:** object-only scope or a larger milestone including linking/runtime. If larger, the source, runtime and toolchain contracts must expand together.

**Evidence:** positive object artifact; explicit absence/deferment of executable/startup contract; object/target identity fixtures.

### 4.2 GA-02 — source-unit scope

**Recommendation:** one physical source file per P1-01 compilation unit; no imports, modules, packages or cross-file resolution.

**Owner must choose:** one file versus multi-file/module scope. A multi-file choice expands snapshot identity, declaration collection, visibility, diagnostics and incremental invalidation.

**Evidence:** single-unit acceptance; import/module/cross-file references rejected or handled exactly as selected.

### 4.3 GA-03 — declaration category

**Recommendation:** ordinary free functions only; exclude generics, methods, closures, async functions, variadics, traits and dynamic dispatch from P1-01.

**Owner must choose:** exact admitted function forms and exclusions.

**Evidence:** one positive fixture per admitted form and negative fixtures for each excluded declaration category.

### 4.4 GA-04 — annotations and conversions

**Recommendation:** explicit parameter and result annotations; no inference, implicit conversion, promotion, cast or reinterpretation in P1-01.

**Owner must choose:** exact annotation positions and whether any explicit conversion is admitted. Do not derive conversion semantics from backend casts.

**Evidence:** missing annotation and conversion fixtures; exact source Type identity checks delegated to GA-05.

### 4.5 GA-10 — result categories

**Disposition:** Accepted within ICP-1 by CYR-DEC-GA-EXPR-BOUNDARY-001. Every function requires an explicit exact canonical Int64 result. Unit, Void, Never, inferred/omitted result types and all other result categories are excluded from ICP-1. Their full-language semantics remain future work.

**Dependency:** GA-05 and GA-09.

### 4.6 GA-11 — locals

**Disposition:** Accepted within ICP-1 by CYR-DEC-GA-EXPR-BOUNDARY-001. No source local declarations or source local storage are admitted. Backend temporaries/spills remain permitted when unobservable and semantics-preserving. The independent Place/Cleanup proofs remain mandatory.

### 4.7 GA-12 — expressions

**Recommendation:** use the narrowest expression set consistent with the chosen call profile; do not admit literals, operators, casts or conversions until their typing, evaluation, overflow and IR semantics are closed.

**Disposition:** Accepted within ICP-1 by CYR-DEC-GA-CALL-RETURN-001. Arguments are resolved ParameterReferences only; nested call results are rejected. The broader alternatives remain possible future-profile work.

### 4.8 GA-15 — visibility/linkage

**Disposition:** Accepted within ICP-1 by CYR-DEC-GA14-GA15-GA16-001. All source functions are internal to the one source compilation unit; public/exported/external/imported/cross-unit declarations and references are excluded. Exact LLVM/COFF linkage, mangling, symbol collision and dead-function emission remain backend-owned/Open.

**Evidence:** P1-SEM-059…060 remain Blocked pending grammar, backend contracts, authorization and executable tests.

## 5. Session 1 — names, declaration identity and lexical prerequisites

### 5.1 GA-14 — namespaces and lookup

**Disposition:** Accepted within ICP-1 by CYR-DEC-GA14-GA15-GA16-001. There is one function namespace per source unit and one parameter namespace per function. Names are unique within their namespace; cross-kind spelling reuse is allowed because reference categories are syntactically distinct. Function lookup is same-unit; parameter lookup is function-local. Lookup is exact and case-sensitive without case folding or Unicode normalization. Whole-unit declaration collection precedes resolution. Forward calls remain allowed.

Concrete identifier repertoire/tokenization remains with the lexical contract. Successful identities are opaque and bound to the immutable CompilationSnapshotId and SourceUnitId; they are not persistent across revisions. Concrete SymbolId schema/allocation/serialization remain Open.

### 5.2 Symbol identity lifetime

**Disposition:** snapshot-local declaration identity is Accepted within ICP-1 by CYR-DEC-GA14-GA15-GA16-001. Identity is stable only inside its immutable snapshot/unit context; stale/foreign/recovery identities fail closed. Cross-revision persistence is not promised. The concrete SymbolId representation remains Open.

### 5.3 Lexical dependencies

LEX-01…LEX-11 must settle at least:
- source encoding and BOM;
- newline forms;
- canonical source-span units and external coordinate conversion;
- tabs and display columns;
- identifier classes, case and normalization;
- keyword matching;
- whitespace/comments;
- separators/statement termination;
- literal/operator token inventory, conditional on GA-12;
- invalid input, EOF and deterministic recovery.

**Recommendation:** choose canonical half-open UTF-8 byte ranges internally, with snapshot-bound line indexing and explicit conversion to display/editor coordinates. This is a candidate only; it does not set Unicode identifier policy or editor coordinate conventions.

## 6. Session 2 — GA-05 source Type contract (hard blocker)

ICP-1 Option A is now partially closed by explicit bounded decisions. D01–D04/D10 and D06–D08 are Accepted within ICP-1; D09's exact Int64 type property and bounded applicability/proof subjects are Accepted; schemas, validators and proof issuance remain Open. D11's concrete ICP-1 identity schemas and mapping entry are Accepted; D12's Windows x64 profile and ABI-only route are Accepted. CYR-DEC-TYPE-MAP-001 accepts identity separation and explicit mapping architecture. D05 is Accepted within ICP-1 by CYR-DEC-GA05-D05-001 (parameter/result annotations only; ParameterReference and DirectCallResult node kinds); GA-05 remains blocking for D09 proof issuance, D11 implementation/conformance and D12 ABI backend implementation/conformance.

| Item | Owner must decide | Current recommendation / boundary |
|---|---|---|
| D01 | Exact spelling, canonical SourceTypeId scope and equality | Accepted: exact case-sensitive `Int64`, profile-generation-scoped semantic identity; concrete SourceTypeId schema remains Open |
| D02 | Signedness, width and exact mathematical value domain | Accepted: signed fixed-width 64-bit mathematical domain −2^63…2^63−1, independent of host/backend |
| D03 | Mathematical value semantics vs bit representation | Accepted: representation-independent mathematical values; physical representation is not source-observable; no implied bitwise/two's-complement guarantee |
| D04 | Alias set and canonicalization | Accepted: empty alias set for ICP-1; only exact `Int64` spelling is admitted |
| D05 | Legal type positions and expression forms | Accepted within ICP-1 by CYR-DEC-GA05-D05-001: parameter/result annotations; ParameterReference and DirectCallResult node kinds. Call argument contexts are now fixed by CYR-DEC-GA-CALL-RETURN-001. |
| D06 | Parameter immutability and observable storage/address identity | Immutable logical by-value binding; no address/borrow observation unless explicitly added |
| D07 | Argument transfer, borrow, retention and escape | Logical by-value; ICP-1 call applicability is fixed by CYR-DEC-GA-CALL-RETURN-001; no borrow/reference transfer |
| D08 | Result transfer and result provenance | Logical by-value result; ABI owns physical call-result extraction/placement |
| D09 | Ownership payload, Drop and cleanup | Compiler-owned proof over exact admitted types/operations; PlaceNonApplicability and CleanupNonApplicability remain separate |
| D10 | Type compatibility and conversion | Accepted: exact canonical SourceTypeId equality; no promotion, implicit conversion, cast or reinterpretation |
| D11 | Source/IR/LLVM/ABI identity mapping | Mapping architecture Accepted: four distinct identity domains and explicit versioned, semantics-preserving mapping; concrete Type ID schemas/entries remain Open |
| D12 | Target independence and physical transfer route | Target-independent mapping, Windows x64 Int64 ABI profile and explicit ABI-only route Accepted within ICP-1; ABI implementation/conformance Open |

**GA-05 closure requires four aligned evidence classes:** explicit owner dispositions; normative source clauses; compiler-owned snapshot-bound proofs that fail closed; cross-layer source/IR/ABI/Smart Passing conformance. Documentation cross-reference alone is insufficient.

**Blocking subchoices that must not be collapsed (reconciled 2026-12-25):**
- PlaceNonApplicability producer authority is selected as Frontend Profile Conformance Analysis; exact applicability inventory, evidence schema, validator and proof issuance remain Open.
- OwnershipCleanupNonApplicability producer authority is independently selected as Source Ownership/Drop Cleanup Analysis; complete subject/exit coverage, evidence schema, validator and proof issuance remain Open.
- No-Drop is not a normal-return or effects proof.
- Equal LLVM carriers or ABI classes do not imply equal source Type identity.
- CYR-DEC-TYPE-MAP-001 accepts target-independent source-to-logical-IR mapping architecture; CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 accepts concrete ICP-1 IDs/mapping; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 accepts the Windows x64 profile and ABI-only route.

## 7. Session 3 — integrated calls, declarations, returns and effects

**Accepted within ICP-1**

The coupled semantic profile is closed by CYR-DEC-GA-CALL-RETURN-001 and recorded in CYR-SPEC-P1-01 v0.7.0:

- GA-06: direct same-unit calls only; exact arity/type; ordered ParameterReference-only arguments; nested calls as arguments excluded.
- GA-07: whole-unit declaration collection before body/call resolution; same-unit forward calls permitted.
- GA-08: reject every cycle in the complete resolved call graph; recursion excluded.
- GA-09: exactly one return as the only executable body operation; operand is a same-function ParameterReference or one DirectCallResult; every function has at least one parameter; no fallthrough.
- GA-13: empty source-effect set and compositional, snapshot-bound normal-return evidence; missing/unknown/stale/contradictory evidence fails closed.

The non-empty parameter rule resolves the zero-parameter terminal-producer contradiction without adding literals or changing D05. Concrete grammar, effect-summary schemas, CFG/IR/VLU contracts, GA-16 diagnostic subcontracts and Gate B proof validators remain Open. The decision does not waive independent D09 Place/Cleanup proofs or authorize implementation.

## 8. Session 4 — minimum diagnostics (GA-16)

**Disposition:** The minimum ICP-1 diagnostic contract is Accepted by CYR-DEC-GA14-GA15-GA16-001: structured stable category, producer phase, primary/related spans, snapshot/unit provenance, deterministic ordering, half-open UTF-8 byte spans, Error-only severity, invalid/recovery isolation, separation of internal failures and fail-closed COFF object gating on frontend errors or failed required proofs.

**Still Open:** final public code allocation/compatibility, localization/rendering, invalid encoding/BOM/newline/tab and external coordinate conversion, grammar-dependent parser recovery/budgets, cycle grouping/primary-edge policy, independent-error precedence/cascade rules, and reconciliation/replacement of historical CYR-DOC-0008.

## 9. Explicit deferrals vs silent omissions

A feature can be deferred from P1-01 only if its exclusion is explicit and bounded. Candidate deferrals:
- multi-file modules/imports/packages;
- generics, methods, closures, async and dynamic dispatch;
- local variables/storage;
- literals/operators/casts/conversions;
- Unit/Void/Never;
- public/exported/external declarations;
- branches, loops and exceptional control flow.

Deferring a feature from P1-01 does not define its future full-language semantics and does not remove it from the long-term Cyrastra roadmap.

## 10. Decision recording protocol

For every owner choice, update the canonical Gate A register with:
1. selected option or exact custom rule;
2. rejected alternatives and reason;
3. status and decision date;
4. normative clause(s) to amend;
5. dependent Gate B owning documents;
6. required positive/negative fixture IDs and expected results;
7. proof producer, consumer, provenance and invalidation obligations;
8. explicit P1-01 exclusions and later-milestone deferrals.

Then update the normative specification and the relevant Gate B owner specifications. Keep prior versions immutable. Never promote a fixture from Blocked until it is implemented and independently verified.

## 11. Gate A closure exit checklist

Gate A can be considered closed only when:
- every GA-01…GA-16 and applicable LEX decision is Accepted, Rejected or explicitly Deferred with owner-approved scope;
- CYR-SPEC-P1-01 contains the exact approved clauses and complete grammar/lexical contract;
- GA-05 D01–D12 owner choices and proof obligations agree;
- GA-14 identity and GA-16 diagnostics are precise and snapshot-bound;
- calls, effects, return and normal-return semantics are coherent;
- every admitted and excluded construct has appropriate positive/negative fixtures;
- Gate B mappings are consistent and no source rule improperly dictates LLVM/ABI/Smart Passing representation;
- the canonical register, spec, fixture matrix, registry, roadmap and history agree.

Gate A closure alone does not close Gate B or automatically authorize the entire source-to-object implementation. Implementation authorization must explicitly state which frontend and lowering work is permitted and which Gate B contracts are already closed.

## 12. Current non-claims

- No owner decision is made by this agenda.
- No GA status changes.
- No grammar or normative clause is approved.
- No test scenario is implemented or passing.
- No Lexer/Parser, typed frontend or source-to-IR implementation is authorized.
- Gate A and Gate B remain Open.
- Compiler implementation progress remains 1/10 (10%).

## 13. Changelog

- - - **0.2.2 — 2026-12-25:** Records accepted concrete ICP-1 grammar and fail-fast parser boundary by CYR-DEC-P1-01-GRAMMAR-001; updates normative/fixture baselines to v0.13.0/v0.2.18. Full-language grammar, public diagnostic details, GA-05 proof/type mapping and Gate B remain open. Previous v0.2.1 retained unchanged.
- **0.2.1 — 2026-12-25:** Records accepted bounded ICP-1 lexical profile LEX-01…LEX-11 by CYR-DEC-P1-01-LEX-001; updates normative/fixture baselines to v0.12.0/v0.2.17. Parser grammar, display coordinates, parser recovery and empty-unit validity remain open. Previous v0.2.0 retained unchanged.
- **0.2.0 — 2026-12-25:** Records accepted ICP-1 GA-01…GA-04 milestone, source-unit, function and annotation boundaries; updates the normative and fixture baselines to v0.11.0/v0.2.16. Concrete grammar/lexical rules and remaining Gate B obligations remain open. Previous v0.1.9 retained unchanged.
- **0.1.9 — 2026-12-25:** Records accepted ICP-1 GA-14/15 and the minimum GA-16 diagnostic contract; updates the normative and fixture baselines to v0.10.0/v0.2.15. Concrete grammar, lexical rules and GA-16 subcontracts remain open. Previous v0.1.8 retained unchanged.
- **0.1.8 — 2026-12-25:** Records the accepted bounded ICP-1 GA-10/11/12 result/local/expression boundary decision and updates the agenda status summary. Concrete grammar, diagnostics and Gate B proof contracts remain open. Previous v0.1.7 retained unchanged.
- **0.1.7 — 2026-12-25:** Records the accepted bounded ICP-1 GA-10/11/12 result/local/expression boundary decision and updates the source authority/matrix baselines. Concrete grammar, diagnostics and Gate B proof contracts remain open. Previous v0.1.6 retained unchanged.
- **0.1.6 — 2026-12-25:** Updates the agenda baseline to CYR-SPEC-P1-01 v0.8.1 and Conformance Matrix v0.2.13 after cross-document reconciliation. The integrated semantic bundle remains accepted; concrete grammar, diagnostics and Gate B proof contracts remain open. Previous v0.1.5 retained unchanged.
- **0.1.5 — 2026-12-25:** Reconciles the agenda after acceptance of CYR-DEC-GA-CALL-RETURN-001 and updates the normative authority baseline to v0.8.0. The integrated semantic bundle is closed within ICP-1; grammar, diagnostic and Gate B proof contracts remain open. Previous v0.1.4 retained unchanged.

- **0.1.4 — 2026-12-25:** Records the accepted bounded ICP-1 GA-06/07/08/09/13 call/return/effect profile and updates the source authority/matrix baseline. Concrete grammar, proof schemas and Gate A/B closure remain open. Previous v0.1.3 retained unchanged.

- **0.1.3 — 2026-12-25:** Records the bounded ICP-1 D05 acceptance while preserving GA-06/09 context boundaries and the remaining D09/D11/D12 blockers.
- **0.1.2 — 2026-12-25:** Updates the GA-05 Session 2 table to distinguish Accepted bounded ICP-1 decisions from remaining Open schemas, mapping entries, proofs and physical ABI/Smart Passing choices. No D05 choice, GA-05 closure or implementation authorization is created.
- **0.1.1 — 2026-12-25:** Reconciles the baseline with CYR-SPEC-P1-01 v0.5.0, accepted GA-05 ICP-1 decisions, CYR-DEC-TYPE-MAP-001, the selected independent D09 proof producers and Conformance Matrix v0.2.9 (170 Blocked scenarios). Historical candidate recommendations remain non-normative; GA-05, Gate A and Gate B remain Open.
- **0.1.0 — 2026-12-25:** Consolidated the existing Gate A register, sequencing matrix and Owner Resolution Batches 1–4 into ordered owner-review sessions. Preserved all canonical statuses, recorded recommended options and alternatives, and made the GA-05, identity, call/effect and diagnostic dependencies explicit. No owner decision or implementation authorization added.


## 13. D09 applicability and proof-subject closure — 2026-12-25

Accepted CYR-DEC-P1-01-D09-PROOF-SCOPE-001. The ICP-1 typed construct inventory and exact subjects are now defined for both independent D09 proof families. PlaceNonApplicability covers every declaration/binding/reference/call/argument/result/return role and requires explicit per-role applicability. OwnershipCleanupNonApplicability covers every parameter/reference/argument/result/return value, transitive callee and the single normal source exit of each function. The accepted Int64 no-Drop property is necessary but not sufficient. GA-13 normal-return evidence remains a separate dependency; runtime exceptional cleanup is outside this proof. Evidence schemas, validators, proof issuance and implementation remain open. GA-05 remains open for D11/D12 implementation and conformance; Gate A/B remain open.


## 14. D11 concrete ICP-1 type identities and mapping — 2026-12-25

Accepted CYR-DEC-P1-01-D11-TYPE-IDENTITY-001. The exact SourceTypeId tuple is (CYR-SPEC-P1-01, ICP-1, type semantic generation 1, BuiltinInt64). The exact LogicalIRTypeId tuple is (CYR-DOC-0094, P1-01-LogicalTypeCatalog, contract generation 1, SignedInteger{bit_width=64}). The sole mapping rule is P1-01-SOURCE-INT64-TO-IR-SIGNED-I64 v1. Type IDs are distinct from snapshot identity and from each other; mapping evidence remains snapshot-bound. Full tuple equality, typed wrappers, generation rules and collision rejection are defined. Serialization and implementation remain open. D12 profile and ABI-only route are accepted; D09 proof issuance and D11/D12 implementation/conformance remain Open; GA-05/Gate A remain Open.


## 15. D12 Windows x64 ABI profile and ABI-only route — 2026-12-25

Accepted CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001. ICP-1 selects project ABI profile cyrastra.windows-x86_64.microsoft-x64.int64.v1 for x86_64-pc-windows-msvc/COFF, LLVM i64 carrier, positional RCX/RDX/R8/R9 and stack arguments, 32-byte shadow space, 16-byte stack alignment, RAX scalar result, register preservation and required platform unwind metadata. The explicit ABI-only route is selected; PPP is not required for this trivial scalar profile, and no-call is rejected because direct calls are admitted. Smart Passing remains a separate shipped package for future nontrivial strategy choices; SP-031 remains open globally. ABI/backend implementation and conformance remain Open; GA-05/Gate A remain Open.


## 16. D09 evidence schema proposal status — 2026-12-25

The D09 applicability and proof subjects are Accepted. A non-normative evidence schema/validation proposal is now available as CYR-P1-01-D09-EVIDENCE-SCHEMA v0.1.0. It defines separate Place and cleanup evidence envelopes, complete subject-role coverage, fail-closed result states, snapshot/dependency binding, independent validation and VLU consumption. It does not close D09: CYR-DOC-0085/0086/0088 hosting contracts, concrete validators, proof issuance and executable conformance remain Open. No implementation is authorized.


## 17. D09 evidence schema refinement — 2026-12-25

The D09 schema proposal is now v0.1.1. Producer outcomes, independent validator verdicts and external freshness are separate state domains; proof records remain immutable. Place and cleanup validation contracts are distinct. This is a clarification of the Proposed Gate B contract, not an accepted owner decision or proof-issuance authorization.


## 18. D09 source-unit proof scope clarification — 2026-12-25

The D09 evidence proposal is now v0.1.2. Both proof families remain complete source-unit scoped even if a future VLU uses function-level lowering units; function VLU must retain source-unit/module context and validate membership in full proof coverage. VLU-01 remains open. This is a proposal clarification, not a Gate B closure or implementation authorization.


## 19. D09 and VLU accepted-decision reconciliation — 2026-12-25

The current D09 evidence proposal is v0.1.3. It corrects a stale VLU-01-open statement: CYR-DEC-0088-VLU-001 v0.2.0 already accepts function-level VLU plus a separate immutable module-validation context (VLU-OD-01/08). D09 proofs remain source-unit scoped and are consumed without narrowing. The D09 unit identity is an opaque reference to the canonical CYR-DOC-0086 identity; SESSION-001 mapping remains Open. This is a reconciliation, not a new owner decision or proof-issuance authorization.


## 20. D09 canonical unit identity ownership clarification — 2026-12-25

D09 schema v0.1.4 now consistently treats unit identity as an opaque reference resolved by CYR-DOC-0086. The current 0086 v0.2 draft does not define a SourceUnitId field; SESSION-001 remains Open for exact canonical mapping/encoding. No competing ID or alias is approved. Accepted VLU-OD-01/08 remain binding.


## 21. D09 snapshot/result/publication identity owner clarification — 2026-12-25

D09 evidence proposal v0.1.5 uses opaque references for canonical snapshot identity (0086), producer-result identity (0085) and publication generation (0085/0086 context). It no longer assumes that CompilationSnapshotId or EvidenceId are approved canonical fields. SESSION-001 and FRONT-005/018 remain Open.


## 22. D09 final canonical identity reference reconciliation — 2026-12-25

D09 v0.1.6 uses opaque references resolved by 0086 (snapshot/unit identity) and 0085 (producer-result/publication generation). It does not assume canonical field names or encodings; SESSION-001 and FRONT-005/018 remain Open.


## 23. SESSION-001/002 and FRONT-005/018 identity-publication reconciliation — 2026-12-25

The cross-specification audit identifies the following owner-review order:
1. SESSION-001: settle compiler context/session/snapshot identity domains and their conceptual binding, without treating candidate SourceSnapshotId/CompilationSnapshotId names as canonical.
2. SESSION-002: independently settle compilation-unit granularity and identity mapping; SESSION-001 alone cannot resolve D09 source-unit references.
3. SESSION-007/008: reconcile source-semantic snapshot inputs and target/configuration context.
4. FRONT-005: settle typed semantic fact handles and producer-result identity.
5. FRONT-018: settle two distinct transactional obligations—pass-local mutation isolation and atomic immutable result publication.

All remain Proposed/Open. D09 v0.1.6 opaque references remain the correct interim representation; proof issuance remains Open.


## 24. Stage 0 source-handle versus durable identity boundary — 2026-12-25

The current SourceManager identity and SourceId are process-local in-memory ownership handles, not durable 0086 identities or cache keys. Existing tests prove only local isolation and span/source membership. A future 0086-owned identity mapping must bind durable source/session/snapshot/unit identities to these internal handles without reusing their process-local values. SESSION-001/002/007 remain Open.


## 25. SESSION-001 partial disposition and baseline reconciliation — 2026-12-25

Accepted CYR-DEC-SESSION-001-IDENTITY-001 closes the conceptual meanings and separation of CompilerContextId, CompilationSessionId and SnapshotId. SESSION-001 remains partially Open for concrete formats, allocation, collision policy, serialization and persistence. SESSION-002/007/008 remain Open. See CYR-DOC-0086 v0.3 and the Snapshot Identity Owner Resolution Packet v0.1.2.

This agenda baseline is reconciled with the later accepted D11/D12 decisions: D11's concrete ICP-1 type identity tuples and Int64 mapping are Accepted; D12's Windows x64 ABI profile and ABI-only route are Accepted. Their implementation/backend validation/conformance remain Open. D09 proof issuance remains Open. The current conformance matrix is v0.2.31 with 307 unique scenarios, all Blocked. Gate A/B remain Open and no source frontend implementation authorization is added.

- **0.3.5 — 2026-12-25:** Corrects stale D11/D12 and GA-01…04 status summaries, updates the conformance baseline, and records the partial SESSION-001 conceptual identity disposition.


## 26. SESSION-002 partial disposition — 2026-12-25

Accepted CYR-DEC-SESSION-002-UNIT-001: within ICP-1, one physical source file is exactly one compilation unit per invocation. The canonical hosting identity is 0086 CompilationUnitId, distinct from SourceFile identity, SourceRevision and SnapshotId. It is opaque and snapshot-scoped for ICP-1; concrete allocation/encoding and future multi-file/module identity remain Open. Older P1-01 `SourceUnitId` wording is descriptive and does not create a second canonical type.

CYR-DOC-0086 baseline is v0.4; source authority v0.27.0; conformance matrix v0.2.32 (311 unique scenarios, all Blocked). SESSION-002 is partially resolved only. SESSION-007 remains Open; D09 proof issuance and Gate A/B remain Open.

- **0.3.6 — 2026-12-25:** Records partial SESSION-002 ICP-1 unit granularity/identity disposition and updates source/matrix baselines.


## 27. SESSION-007/008 partial disposition — 2026-12-25

Accepted CYR-DEC-SESSION-007-SOURCE-SNAPSHOT-001 and CYR-DEC-SESSION-008-TARGET-CONTEXT-001. SourceFileId identifies a logical source resource; SourceRevision exact admitted bytes; SourceSnapshotId source-semantic inputs and generated-source provenance; SESSION-001 SnapshotId the complete compilation-input view. CompilationSnapshotId is not a separate canonical identity. TargetContextId is an immutable versioned target/ABI/backend context. Target-only changes invalidate target-dependent ABI/physical outputs, not source facts whose complete dependency closure excludes target dimensions. VLU cross-target acceptance reuse remains CYR-DOC-0088-owned.

Both SESSION decisions are partial: concrete schemas, allocation, hashing, serialization, persistence, source rename/move, target descriptor canonicalization and cross-context cache/reuse remain Open. SESSION-006 dependency graph and SESSION-009 environment admission remain Open. CYR-DOC-0086 baseline v0.5; source authority v0.28.0; conformance matrix v0.2.33 (318 unique scenarios, all Blocked). Gate A/B remain Open; no implementation authorization.

- **0.3.7 — 2026-12-25:** Records SESSION-007/008 partial decisions and updates source/matrix baselines.


## 28. SESSION-009 partial disposition — 2026-12-25

Accepted CYR-DEC-SESSION-009-ENV-INPUT-001: environment and external-tool state is default-deny for reusable results; all affecting inputs require explicit admission and dependency declaration. Undeclared influence makes affected results non-reusable. Secret values are excluded from ordinary metadata and secret-dependent results are non-reusable across sessions/processes absent a future secure protocol. External-tool results require exact tool/version, invocation, inputs and consumed-output provenance.

SESSION-009 is partial: concrete schemas, allowlist, sandboxing, secure secret protocol, filesystem capture, cache and reproducibility remain Open. CYR-DOC-0086 v0.6; source authority v0.29.0; conformance matrix v0.2.34 (325 unique scenarios, all Blocked). Gate A/B remain Open.

- **0.3.8 — 2026-12-25:** Records SESSION-009 partial decision and updates source/matrix baselines.


## 29. SESSION-006 dependency-graph authority blockers — 2026-12-25

SESSION-006 remains Open. The non-normative SESSION-006 taxonomy audit distinguishes workspace membership, package/project dependency, source module/import, build task, frontend fact, IR analysis, declaration/name-resolution and call graphs. No generic graph schema/revision/cycle policy is accepted. CYR-DOC-0007 and CYR-DOC-0063 remain Source Verification Unverified and their standalone originals were not found in the inspected tree. CYR-DOC-0086 v0.7 explicitly limits itself to binding typed owner-defined graph revision references after those owners are established.

The conformance matrix adds P1-VER-063…066 as blocked design safeguards. Current matrix v0.2.35 has 329 unique scenarios, all Blocked. Gate A/B remain Open.

- **0.3.9 — 2026-12-25:** Records SESSION-006 authority blockers and updates 0086/matrix baselines.


## 30. D09 evidence schema / SESSION-007/008/009 reconciliation — 2026-12-25

D09 evidence schema proposal v0.1.8 reconciles accepted proof subjects with source-semantic snapshot identity, complete snapshot identity, target context and default-deny environment/external-tool inputs. The accepted D09 decision's historical CompilationSnapshotId phrase is interpreted as the opaque canonical snapshot identity reference owned by CYR-DOC-0086, not a new identity field/domain.

P1-01 source authority v0.30.0 cross-links the proposal. Conformance Matrix v0.2.36 adds P1-VER-067…072; total 334 unique scenarios, all Blocked. This does not promote the schema proposal to normative authority or close D09 schema/validator/issuance, SESSION-001/009, Gate A or Gate B.

- **0.4.0 — 2026-12-25:** Records D09 identity reconciliation and updates source/matrix baselines.


## 31. D09 immutable proof compatibility refinement — 2026-12-25

D09 schema proposal v0.2.0 resolves immutable issuing-snapshot binding against SESSION-008 target-only reuse. The proof retains its original snapshot identity; a later consumer may reuse it only after CYR-DOC-0086 independently validates source-semantic snapshot and complete declared dependency compatibility. No proof mutation or reissuance is allowed. Matrix v0.2.37 adds P1-VER-072 and refines P1-VER-068. Source authority v0.31.0; 335 unique scenarios, all Blocked. Gate A/B remain Open.

- **0.4.1 — 2026-12-25:** Records immutable D09 proof compatibility refinement and updated source/matrix baselines.


## 32. D09 issuing/consuming snapshot separation — 2026-12-25

D09 schema proposal v0.2.0 clarifies that proofs retain immutable issuing snapshot identities, while each VLU binds to its current consuming snapshot. CYR-DOC-0086 must independently validate source-semantic snapshot and complete dependency compatibility. Place/Cleanup proofs must cover the same exact typed source unit and source-semantic snapshot; complete-snapshot references may differ only under an explicitly validated compatibility transition. Matrix v0.2.38 adds P1-VER-073; 336 unique scenarios, all Blocked. Source authority v0.40.0. Gate A/B remain Open.

- **0.4.2 — 2026-12-25:** Records D09 issuing/consuming snapshot separation and updated source/matrix baselines.


## 33. D11 / IR entity / ABI integration reconciliation — 2026-12-25

The D11 integration audit identifies the unresolved distinction between stable LogicalIRTypeId and CYR-DOC-0094's context/module-scoped IR Type ID handle. TYPE-001/002 and 0089/0094 must define the entity/reference resolution and ownership before implementation; no competing ID domain is created. CYR-DOC-0088 v0.3 reconciles stale mapping-owner wording: 0088 owns mapping relation/preservation, 0094 owns logical IR type entities and semantics. D12 is bounded ICP-1 ABI acceptance, not full 0095 closure.

Source authority v0.33.0 cross-links the audit; matrix v0.2.39 adds five blocked integration fixtures, total 341. Gate A/B remain Open.

- **0.4.3 — 2026-12-25:** Records D11/IR entity and D12/0095 integration boundaries and updated source/matrix baselines.


## 34. Conformance fixture identifier uniqueness correction — 2026-12-25

A uniqueness audit found P1-ABI-020 and P1-ABI-021 collided with earlier fixtures. Matrix v0.2.40 renames the newly added D12 integration scenarios to P1-ABI-022 and P1-ABI-023. Total unique scenario identifiers: 341, all Blocked. Source authority v0.34.0.

- **0.4.4 — 2026-12-25:** Records corrected fixture IDs and updated source/matrix baselines.


## 35. Final D12 fixture identifier correction — 2026-12-25

The matrix uniqueness check found P1-ABI-022/023 were already allocated. New D12 integration fixtures now use P1-ABI-026/027; existing P1-ABI-020…023 remain unchanged. Matrix v0.2.41 has 345 unique IDs, all Blocked. Source authority v0.35.0.

- **0.4.5 — 2026-12-25:** Records final unique D12 fixture IDs and current baselines.


## 36. D12 integration fixture IDs — final unused allocation — 2026-12-25

P1-ABI-024/025 were pre-existing IDs; the new D11/D12 integration fixtures now use P1-ABI-026/027. Matrix v0.2.42 contains 341 unique IDs, all Blocked. Source authority v0.36.0.

- **0.4.6 — 2026-12-25:** Records the final unused D12 integration IDs and current baselines.


## 37. D11 logical identity to IR type entity/reference reconciliation — 2026-12-25

CYR-DOC-0089 v0.3 now reconciles its stale mapping-owner wording and separates stable LogicalIRTypeId from the context/module-scoped IR Type ID handle. Audit v0.2.0 records the full mapping/reference/ABI pipeline. TYPE-001/002 remain Open for exact entity handle schema, resolution, table ownership, allocation and lifetime. Matrix v0.2.43 adds P1-SEM-086…088 and P1-IR-025; total 362 unique scenarios, all Blocked. Source authority v0.37.0. Gate A/B remain Open.

- **0.4.7 — 2026-12-25:** Records CYR-DOC-0089 v0.3 and D11 type-reference integration.


## 38. Bounded ICP-1 IR Type entity handle decision — 2026-12-25

Accepted CYR-DEC-P1-01-IR-TYPE-ENTITY-001. For ICP-1, stable LogicalIRTypeId resolves through a module-local table to an opaque TypeId handle owned by one live IRModule. Each module has one immutable entity per full logical identity; the exact signed-64 descriptor is fixed. CYR-DOC-0094 v0.3 partially resolves TYPE-001/002; CYR-DOC-0089 v0.4 records TypeId consumption by typed SSA values. Handle encoding, allocation, serialization, reclamation and general type inventory remain Open. Matrix v0.2.44 adds six blocked fixtures; 351 unique scenarios. Source authority v0.38.0. Gate A/B remain Open.

- **0.4.8 — 2026-12-25:** Records the bounded module-local TypeId decision and updated source/matrix baselines.


## 39. Accepted ICP-1 GA-16 diagnostic codes and cycle policy — 2026-12-25

CYR-DEC-GA16-DIAGNOSTIC-CODES-001 accepts stable public code strings, additive compatibility, 1-based line/byte-column presentation, deterministic one-per-SCC cycle diagnostics and no-recovery alignment with accepted lexer/parser boundaries. Remaining Open: localization/message catalogue/renderer, display columns/tab expansion, external UTF-16/LSP conversion, independent-error precedence, duplicate-event suppression and historical CYR-DOC-0008 recovery/replacement.

Source authority v0.39.0 cross-links the decision; matrix v0.2.45 adds 11 blocked diagnostics fixtures, total 362 unique IDs. GA-16 is partially closed within ICP-1; Gate A/B remain Open.

- **0.4.9 — 2026-12-25:** Records accepted GA-16 code/coordinate/SCC subcontracts and updated source/matrix baselines.


## 40. GA-16 line/byte-column presentation clarification — 2026-12-25

Source authority v0.40.0 and matrix v0.2.46 now state the accepted 1-based logical line and 1-based source-byte column presentation. LF/CRLF handling and tab-as-one-source-byte-column are fixed; display-column/tab-stop and external UTF-16/LSP conversion remain Open. Fixture count unchanged at 362 unique IDs, all Blocked.

- **0.5.0 — 2026-12-25:** Records the GA-16 presentation-coordinate clarification and updated source/matrix baselines.
