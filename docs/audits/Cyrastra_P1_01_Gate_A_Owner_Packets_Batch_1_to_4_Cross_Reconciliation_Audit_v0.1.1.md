# Cyrastra P1-01 — Gate A Owner Packets Batch 1–4 Cross-Packet Reconciliation Audit

**Document ID:** CYR-P1-01-GATE-A-PACKET-CROSS-RECONCILIATION  
**Version:** 0.1.1  
**Date:** 2026-12-25  
**Status:** Audit complete / non-normative  
**Branch:** `develop`  
**Canonical authority:** `docs/Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md`  
**Scope:** Batch 1 v0.1.0; Batch 2 v0.1.1 (supersedes Batch 2 v0.1.0); Batch 3 v0.1.0; Batch 4 v0.1.0; Clause-Level Normative Edit Checklist v0.2.0 (supersedes stale 2026-12-23 version); CYR-SPEC-P1-01 v0.1.0; Conformance Fixture Matrix v0.1.8.

## 1. Executive result

The four owner-resolution packets form a coherent proposal set when read together with the canonical Gate A register and the selected Path B authority decision. No recommendation in any packet is an owner-approved language rule. No Gate A status is changed by this audit.

**One documentary status inconsistency was found and corrected:** Batch 2 v0.1.0 described GA-16 as Open in its status summary, while the canonical register marks GA-16 Proposed. Batch 2 v0.1.1 corrects both references and explicitly distinguishes canonical status Proposed from remaining closure work. The v0.1.0 file is retained unchanged for history and is superseded by v0.1.1.

A minor numbering defect was also found in Batch 3's dependency sequence: the list moves from item 6 to item 8. This does not change the stated dependency relation; correct it in a later revision if the packet is otherwise revised.

No substantive contradiction was found between the selected recommendations in Batches 1–4 after applying the clarifications below. The earlier checklist was additionally stale about AUTH-01, not a conflict in the owner packets. Several deliberate alternatives remain open and must not be collapsed into one presumed decision.

## 2. Canonical state — source of truth

The canonical register is the only authority for GA statuses and owner dispositions.

| Decision | Canonical status | Reconciliation |
|---|---|---|
| AUTH-01 | Path B selected; historical originals remain Unverified | Batch 1 and later packets correctly treat CYR-SPEC-P1-01 v0.1.0 as the new bounded authority, not a recovered original. |
| GA-01 | Proposed | Batch 2 recommends COFF object only; not approved. |
| GA-02 | Proposed | Batch 2 recommends one source file; not approved. |
| GA-03 | Proposed | Batch 2 recommends ordinary free functions only; not approved. |
| GA-04 | Proposed | Batch 2 recommends explicit annotations/exact type identity; not approved. |
| GA-05 | ICP-1 Option A direction Accepted; detailed contract Open / blocking | Batch 1 correctly distinguishes accepted high-level immutable by-value Int64 direction from unapproved D01–D12 details and Gate B proof obligations. |
| GA-06 | Proposed | Batch 1 and Batch 3 Bundle A align on direct same-unit calls and parameter-reference-only arguments. Nested call arguments remain an explicit alternative in Bundle B. |
| GA-07 | Open | Whole-unit declaration collection/forward references are recommendations only; no binding policy approved. |
| GA-08 | Proposed | Reject-all-cycles is the narrow recommendation if forward calls are admitted; recursion remains an owner choice. |
| GA-09 | Proposed | One return with parameter-reference or direct-call result is a candidate, not normative. |
| GA-10 | Proposed | Unit/Void/Never exclusion remains a candidate. |
| GA-11 | Proposed | Excluding locals remains a candidate. |
| GA-12 | Proposed | Restricting expressions to parameter references/direct-call results remains a candidate. |
| GA-13 | Proposed | Strict normal-return-only proof and explicit effect/exit representation are alternative architectures; neither is selected. |
| GA-14 | Proposed | Namespace bundle and snapshot-local SymbolId are recommendations; lexical equality and lifecycle details remain open. |
| GA-15 | Proposed | Internal-only source linkage remains a recommendation; it is separate from LLVM/COFF mechanics. |
| GA-16 | Proposed | Minimum diagnostic contract is closure-critical; exact authority, coordinates, code/severity, ordering and recovery details remain open. |

The accepted Path B and ICP-1 Option A direction are the only owner dispositions relevant to this packet set. Neither closes Gate A or Gate B. Gate A and Gate B remain Open.

## 3. Packet-to-register traceability

| Packet | Primary coverage | Consistency result | Remaining dependency |
|---|---|---|---|
| Batch 1 v0.1.0 | GA-05 D01–D12; GA-06…GA-13; GA-14…GA-16 constraints | Consistent with ICP-1 accepted direction and canonical register; all detailed recommendations remain unapproved | AUTH-01 Path B authority; detailed GA-05; call/effect and Place/Cleanup proof; Gate B mappings |
| Batch 2 v0.1.1 | GA-01…GA-04, GA-11, GA-14, GA-15, GA-16 deferral boundary | Consistent after GA-16 status correction; recommended case-sensitive namespace bundle remains separate from lexical Unicode/character-set policy | GA-07 declaration set; lexical identity rules; CYR-DOC-0008; source/linkage contracts |
| Clause checklist v0.2.0 | Decision-to-clause map and Gate A/B execution checklist | Reconciled to Path B selection; prior 2026-12-23 version had stale AUTH-01 status and unchecked disposition | Historical source authority provenance; exact Gate A/Gate B closure conditions |
| Batch 3 v0.1.0 | Integrated GA-06/07/08/09/13 | Bundle A aligns with Batch 1's narrow call/return recommendation; B and C are explicitly alternative, broader profiles | GA-14 stable binding; GA-05 exact type; Place/Cleanup proofs; CFG/effect/normal-return contract |
| Batch 4 v0.1.0 | GA-14 identity and GA-16 diagnostic protocol | Consistent with Batch 2 after distinguishing snapshot-local stability from cross-snapshot persistence and source namespace policy from lexical equality | GA-07/15; CYR-DOC-0084/0085/0086; CYR-DOC-0008; source-coordinate authority |

## 4. Coupled recommendation reconciliation

### 4.1 Declaration inventory, identity and call graph

The coherent narrow recommendation is:
1. collect the complete eligible declaration set for the single source unit;
2. apply duplicate and source-visibility rules;
3. assign context-bound declaration identities;
4. resolve references to those identities;
5. create call edges only from resolved identities;
6. validate graph completeness;
7. apply the owner-selected recursion policy.

This is consistent across Batch 1, Batch 3 Bundle A and Batch 4. Batch 2 supplies a candidate namespace bundle, not a binding or lexical specification.

**Important distinction:** Batch 4's recommended snapshot-local SymbolId is stable only inside its owning snapshot/context. It is not a globally persistent identity across edits or sessions. That can satisfy GA-14's stable resolved-declaration requirement only if the normative contract defines identity equality, ownership, snapshot compatibility, invalidation and stale/foreign rejection. The bare ID value is never meaningful outside its owner/context.

### 4.2 Call arguments and empty lists

Batch 1 and Batch 3 Bundle A recommend parameter-reference-only arguments. Batch 3 Bundle B deliberately preserves nested direct-call results as an alternative requiring explicit sequencing and effect analysis. These are mutually exclusive profile choices until the owner selects one.

The empty-list issue remains unresolved: if the profile has no literal/constant terminal producer and each function must return a parameter or call result, a zero-parameter leaf cannot produce an admitted value. Requiring at least one parameter/argument is a candidate restriction, not an accepted parser rule. Do not silently impose it.

### 4.3 Recursion and normal return

If forward references and recursion exclusion are both selected, the compiler must construct a complete resolved call graph and reject every cycle, including self, mutual and longer cycles. An incomplete graph cannot be called acyclic.

Even a complete acyclic graph plus one syntactic return does not alone establish normal return. A proof must also establish the exact admitted body/argument inventory, internal-only targets, signature correctness, current callee summaries, and independent Place/ownership/Drop/Cleanup obligations. Runtime failure outside the source-language contract must be separately bounded. Batch 3 correctly distinguishes a strict proof route from explicit effect/exit representation.

### 4.4 Symbol identity and lexical equality

The recommended namespace bundle (one function namespace, one parameter namespace per function, duplicate rejection, disjoint lookup categories) does not determine:
- identifier character set;
- Unicode normalization;
- malformed UTF-8 policy;
- keyword recognition;
- source-coordinate units.

Case sensitivity is an equality-policy candidate, not a complete lexical contract. Batch 4 correctly preserves this separation. The Stage 0 byte-exact NameTable behavior is implementation evidence, not language authority.

### 4.5 Diagnostic protocol

Batch 2 v0.1.1 and Batch 4 align on a minimum diagnostic contract that cannot defer stable identity, source-coordinate semantics, deterministic ordering, producer/snapshot provenance or safe phase gating. IDE fix-its, localization and richer multi-file presentation may be deferred only if explicitly scoped.

The recommendation to use half-open UTF-8 byte ranges internally plus snapshot-bound conversion is not yet a source-language/editor protocol. CYR-DOC-0008 remains Unverified; exact codes, severity, versioning, precedence and cycle grouping remain unresolved. No public diagnostic codes should be implemented from these packets.

### 4.6 Source linkage and object representation

GA-15 internal-only linkage is a source-level candidate. It must not be inferred from LLVM linkage defaults or from successful COFF object emission. The source declaration visibility, object symbol visibility and target ABI are separate contracts.

## 5. Documentary findings and corrections

| ID | Finding | Severity | Disposition |
|---|---|---|---|
| DOC-GA-001 | Batch 2 v0.1.0 labels GA-16 Open, while canonical register marks it Proposed | Medium — status inconsistency | Corrected in Batch 2 v0.1.1; v0.1.0 retained and superseded |
| DOC-GA-007 | Clause-Level Normative Edit Checklist dated 2026-12-23 still says AUTH-01 Path A/Path B unselected and leaves the owner action unchecked after Path B was selected on 2026-12-24 | High — stale authority-path blocker | Corrected in checklist v0.2.0; Path B marked selected, CYR-SPEC-P1-01 v0.1.0 referenced, historical originals remain Unverified; old checklist retained and superseded |
| DOC-GA-002 | Batch 3 dependency list skips item number 7 | Low — editorial | No semantic effect; fix on next revision |
| DOC-GA-003 | Batch 2 case-sensitive recommendation could be misread as a full lexical policy | Medium — interpretation risk | Batch 2 and Batch 4 both explicitly keep character set/Unicode/coordinate rules separate; preserve this caveat in normative drafting |
| DOC-GA-004 | Batch 4 snapshot-local SymbolId could be mistaken for cross-revision persistence | Medium — identity risk | Audit clarifies scope; normative contract must define owner/snapshot context and stale-handle behavior |
| DOC-GA-005 | Batch 3 Bundle A non-empty parameter/argument restriction is not approved | Medium — profile boundary | Preserve as explicit owner choice; do not encode as a grammar fact prematurely |
| DOC-GA-006 | Batch 3 structural normal-return argument could be overgeneralized beyond its closed profile | High — semantic risk | Keep all premises explicit; do not infer general termination, purity or runtime-failure freedom |

## 6. Conformance fixture reconciliation

Conformance Fixture Matrix v0.1.8 contains 132 unique scenario IDs. All 132 are marked Blocked. This is a specification/test-design inventory only:
- no scenario is implemented as an executable source-language conformance test;
- no scenario is passing;
- no positive source-to-object conformance result is claimed;
- Stage 0 infrastructure tests remain separate and do not close Gate A.

The existing matrix covers the decision families introduced by Batches 1–4, including source type identity, calls, forward declarations, cycles, return/effects, SymbolId/snapshot validity, namespaces, coordinates, diagnostic provenance/order and invalid-state gating. This audit adds no fixture IDs because the only corrected issue was documentary status consistency, not a missing source-language behavior case.

## 7. Recommended closure sequence — not an owner decision

1. **Authority and profile:** keep Path B selected; prepare the next CYR-SPEC-P1-01 revision only after exact clauses and exclusions are owner-approved.
2. **Identity prerequisites:** decide GA-14 namespace/identity policy together with GA-07 declaration visibility and GA-15 source eligibility; separately close the lexical identifier contract.
3. **Type contract:** resolve detailed GA-05 D01–D12 and its PlaceNonApplicability/CleanupNonApplicability proof producers; map logical source Type identity through IR and target ABI without conflation.
4. **Callable semantics:** decide GA-06 argument domain/evaluation/empty-list rule, GA-08 recursion, GA-09 return/fallthrough, GA-13 effects/normal-return route as one coupled package.
5. **Diagnostics:** reconcile CYR-DOC-0008 and decide GA-16 coordinates, codes/severity, deterministic ordering, recovery and emission gating.
6. **Gate B:** close logical IR, type, CFG/effect, verifier, Place/ownership, ABI and Smart Passing boundaries against the selected Gate A profile.
7. **Implementation authorization:** only after the relevant Gate A and Gate B contracts, conformance expectations and producer authority are closed should the project authorize a conforming Lexer/Parser and source-to-IR pipeline.

This ordering is an engineering recommendation. The owner may choose a different sequence, but dependencies must be explicitly satisfied.

## 8. Implementation and gate status

- Gate A: **Open**.
- Gate B: **Open**.
- AUTH-01: **Path B selected**; historical originals remain Unverified.
- ICP-1 Option A direction: **Accepted**.
- Detailed GA-05: **Open / blocking**.
- GA-01…GA-04 and GA-06…GA-16: statuses remain exactly as shown in the canonical register.
- Conformance fixtures: 132 proposed, all Blocked.
- Source Lexer/Parser, semantic source frontend and source-to-IR implementation: not authorized by this audit.
- Compiler implementation progress: **1/10 (10%)**. Documentation/audit work earns no implementation credit.

## 9. Changelog

- **0.1.1 — 2026-12-25:** Expanded reconciliation to include the clause-level normative edit checklist. Found and corrected its stale AUTH-01 Path B status in checklist v0.2.0; preserved historical originals as Unverified. Updated the executive result, scope, traceability and finding register.
- **0.1.0 — 2026-12-25:** Initial cross-packet reconciliation of Gate A Batches 1–4 against the canonical register, Path B authority and fixture matrix. Identified the GA-16 status inconsistency and corrected it in Batch 2 v0.1.1. No owner decision or gate status changed.
