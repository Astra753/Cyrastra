# Cyrastra Gate B — Integrated TYPE / IR / ABI / Smart Passing / Evidence Readiness Audit — 2026-12-23

**Status:** Integrated closure audit — Draft / Proposed; no owner decisions recorded  
**Branch:** develop  
**Scope:** P1-01 one-unit, ordinary-function, direct-call, return and Windows x86-64 COFF object slice.  
**Gate status:** Gate A Open; Gate B Open.  
**Implementation status:** No Cyrastra source-to-IR, VLU, PPP validator or ABI lowering implementation is authorized by this audit.

## 1. Executive conclusion

Gate B has a substantial set of detailed proposals and useful cross-document reconciliations, but it is not implementation-ready. The central issue is not missing design prose in isolation: the contracts are not yet closed as a compatible, authority-backed chain.

The minimum chain is:

1. approved source authority/profile and GA-05 type/value contract;
2. frontend artifacts and semantic facts with stable source/declaration identity;
3. a complete, current, module-aware evidence dependency closure;
4. an accepted, immutable VLU capability for one pinned snapshot;
5. logical IR construction preserving every required semantic fact;
6. independently staged structural, type/signature and semantic-preservation verification;
7. optional Smart Passing proposal and compiler-owned validation, if the owner selects PPP;
8. independent target ABI classification and physical result/argument lowering;
9. backend/object verification and end-to-end conformance evidence.

No downstream layer can repair a missing upstream semantic fact. The package boundary for Smart Passing is accepted architecturally, but its API, PPP schema, exact pipeline placement and validation contracts remain open. The bounded Windows x64 Int64 ABI profile is a proposal, not an approved source/ABI implementation contract.

## 2. Authority and status boundary

Reviewed the Gate B dependency register, compiler-owned evidence pipeline audit, evidence authority reconciliation, lifecycle proposal, minimal structural IR proposal, VLU closure review, minimal Smart Passing Int64 proposal, Windows x64 Int64 ABI profile proposal, and the current Gate A GA-05 decision packet / unified GA matrix.

The primary v0.2 documents CYR-DOC-0074, 0083, 0084, 0085, 0086, 0088, 0089, 0091, 0092, 0094 and 0095 remain Draft / Proposed in the current project authority model. New editions do not silently replace historical authorities marked Unverified/Lost. The owner decision register remains canonical.

| Layer | Authority boundary | Current status |
|---|---|---|
| Source type/value/ownership semantics | Gate A + source authorities, especially GA-05 | Blocking; ICP-1 Option A direction accepted, detailed contract open |
| Frontend artifacts and facts | CYR-DOC-0084/0085 and semantic source authorities | Proposals; exact producer APIs and fact contracts open |
| Snapshot/session compatibility | CYR-DOC-0086 | Proposal; exact identity/dependency compatibility contract open |
| Frontend-to-IR handoff | CYR-DOC-0088 | Proposal; exact preservation/disposition contract open |
| Place/ownership/borrow/init/Drop | CYR-DOC-0083 and source authorities | Conditional; cannot be omitted without scoped compiler proof |
| Logical IR / SSA | CYR-DOC-0089 | Proposal; bounded structural contract not approved |
| CFG / reachability / termination | CYR-DOC-0091 plus source call/control-flow authority | Proposal; one-block shape does not prove normal return |
| Post-IR analysis lifecycle | CYR-DOC-0092 | Proposal; invalidation/preservation authority not instantiated |
| Logical types/layout | CYR-DOC-0094 | Proposal; exact primitive/type mapping blocked by GA-05 |
| Logical signatures / physical ABI | CYR-DOC-0095 and accepted target direction | Proposal; bounded Int64 profile not approved |
| Smart Passing | CYR-DOC-0074 | Package architecture accepted; PPP schema/API/placement/validator open |
| VLU | Cross-contract boundary | Conceptual read-only handoff; not an approved type/API |

## 3. Readiness matrix

| Contract family | Minimum P1-01 requirement | Current gap | Disposition |
|---|---|---|---|
| Source profile | Exact grammar, types, declarations, calls, return and exclusions | AUTH-01 unselected; GA-05 detailed contract open; other GA decisions Proposed | Hard upstream blocker |
| Snapshot identity | One canonical compilation snapshot and compatible source/profile/config revisions | SESSION identity, compatibility and dependency schema remain open | Required, not closed |
| Frontend artifacts | Stable declaration/reference/type/call identities with provenance | TAST artifact identity and recovery contracts remain proposals | Required, not closed |
| Semantic facts | Named producers, explicit outcomes, subjects, scopes and dependency revisions | Fact kinds, producer APIs, ownership and lifecycle not fully instantiated | Required, not closed |
| Call graph/effects | Complete resolved graph, recursion policy, transitive effects and normal-return evidence | Gate A GA-06/07/08/09/13 open; source call authority unverified | Hard upstream blocker |
| Place/ownership | Actual facts or scoped non-applicability proof for every admitted construct | No blanket scalar exemption; Place and cleanup proofs distinct | Conditional hard blocker |
| VLU | Immutable accepted capability pinned to snapshot/profile and complete dependency closure | VLU-OD-01…11 remain owner choices/proposals; no concrete API | Required, not closed |
| Logical IR | Containment, SSA identity, direct call, return and effect semantics | IR-001…018 not closed; bounded structural contract is proposal | Required, not closed |
| IR types/signatures | Exact logical Type identity/equality and source-to-IR map | TYPE-003 and related rules depend on GA-05 | Hard blocker |
| IR verification | Structural, type/signature, semantic-preservation outcomes kept separate | IR-009 phase contract and acceptance oracle remain open | Required, not closed |
| ABI classification | Exact target profile and caller/callee-consistent parameter/result classes | Int64 profile candidate only; ABI decisions open | Required before physical emission |
| Smart Passing | If selected, untrusted PPP proposal + compiler-owned validation | PPP-vs-ABI-only and argument/result scope unresolved | Conditional; no implementation |
| Backend/object | Validated physical lowering, target capability and object checks | Existing LLVM smoke fixtures are not source-generated end-to-end proof | Required at end-to-end gate |

## 4. Critical cross-contract findings

### 4.1 Source Type, logical IR Type and physical ABI are three separate contracts

GA-05's accepted ICP-1 Option A direction is not sufficient to instantiate a type. The exact source spelling/domain, canonical identity, legal positions, value semantics and compatibility rules must be approved first.

The compiler must preserve a traceable mapping:

`SourceTypeId → LogicalIRTypeId → ABI classification → backend carrier`

This is not a chain of interchangeable aliases. The logical IR Type must not be chosen merely because it is convenient in LLVM, and physical register/stack placement must not leak into source or logical signature identity.

### 4.2 Call and return semantics must be closed before a one-block IR can be trusted

The proposed one-block function shape and normal-return terminator are only valid if the admitted source subset excludes or explicitly represents all other exits. A single syntactic return, an acyclic call graph or a no-Drop proof does not establish that every call returns normally.

At minimum, distinct evidence obligations remain:
- CallGraphCompleteness;
- conditional CallGraphAcyclicity, if recursion is prohibited;
- CallEffectSummary;
- NormalReturnProof;
- OwnershipCleanupNonApplicabilityProof, limited to source ownership/Drop cleanup.

These are conceptual evidence categories, not approved pass IDs or API schemas. Source call/effect evidence precedes lowering; IR CFG analysis cannot replace missing source facts.

### 4.3 Place and ownership cannot be erased by the word “Int64”

A scalar type label or absence of ownership syntax in a draft grammar is not proof of Place/ownership non-applicability. The exact source type and every admitted operation/transfer position must be examined.

PlaceNonApplicability and OwnershipCleanupNonApplicability are separate:
- Place applicability concerns semantic locations, roots, address observability and relevant Place obligations.
- Ownership cleanup non-applicability concerns source ownership/Drop obligations.
Neither proves absence of panic, divergence, unwind, cancellation or runtime cleanup.

### 4.4 VLU is an acceptance boundary, not a bag of booleans

VLU must not be treated as valid because it contains fields such as `ownership_trivial=true`. The current proposals correctly distinguish frontend artifacts, producer-owned semantic facts, VLU acceptance verdict and read-only lowering capability.

Still unresolved: unit granularity, representation, accepted-state model, snapshot binding, transitive dependency closure, lifetime, atomic publication, module context, target independence, fact-to-IR disposition and partial-output policy.

A rejected/stale VLU must never produce a function marked verified. Module-wide constraints may invalidate multiple function units; per-function packaging does not imply semantic independence.

### 4.5 Evidence pipeline requires category-specific authority and invalidation

A single global EvidenceRecord authority is not established. Snapshot/session compatibility belongs to CYR-DOC-0086; frontend stage/fact lifecycle to CYR-DOC-0085; semantic facts to their domain authorities/producers; frontend-to-IR handoff to CYR-DOC-0088; post-IR analysis lifecycle to CYR-DOC-0092.

Every fact consumed downstream needs:
- one named producer authority;
- exact subject and identity domain;
- producer/schema version;
- snapshot/profile context;
- explicit outcome (including Unknown/NotRun/Stale/Rejected/InternalFailure);
- dependency closure and revision identity;
- provenance and deterministic failure category.

Unknown, missing, stale or internally failed evidence must never be treated as a successful proof. Mutation requires reanalysis or an independently checked preservation contract.

### 4.6 IR verification must not collapse into one boolean

The bounded verifier needs distinct results for:
1. structural/containment/identity/SSA validity;
2. logical type/signature/call/return validity;
3. semantic preservation, provenance, effect and applicable Place/ownership obligations;
4. target ABI/profile and physical-lowering validity.

A structural pass must not imply semantic or ABI success. A function or module cannot be marked fully verified while any required phase is absent, stale or failed.

### 4.7 Smart Passing and ABI are independent

The package architecture is accepted, but this does not select PPP for every call or approve an ABI-only path.

The bounded `DirectValueIdentity` plan is only a candidate. If selected, it may preserve one-to-one logical argument identity and must not invent addresses, temporaries, copies, moves, borrows, coercions, storage reuse, alias facts or ABI placements.

The ABI classifier remains compiler-owned and required independently. PPP does not assign registers, stack slots, shadow space, return registers or LLVM attributes. SP-031 result/return transfer scope remains open; argument-only PPP is a candidate, not an accepted decision.

If PPP validation fails, an ABI-only fallback is not implied. The fallback route itself must be explicitly approved and independently valid.

## 5. Minimum closure sequence

This is a dependency-aware review order, not an owner decision:

1. **AUTH-01 + GA-05:** settle authority provenance and exact source Type/value/transfer contract.
2. **Gate A call/declaration group:** close declaration inventory, stable binding, visibility, direct-call grammar, argument evaluation, recursion, effects, return and cleanup.
3. **Snapshot + producer contracts:** settle canonical snapshot compatibility and named fact producers/outcomes/dependency closure.
4. **Place/ownership applicability:** prove the exact admitted slice's obligations or non-applicability per type/operation/position.
5. **VLU:** approve module context, immutable acceptance, lifetime, atomicity and invalidation.
6. **Logical IR/type/signature:** approve exact identity, containment, SSA, operation, terminator, source-to-IR type map and effects.
7. **Frontend-to-IR preservation + verifier:** approve per-fact disposition and distinct verification outcomes.
8. **ABI:** approve bounded target profile and caller/callee classification for admitted logical signatures.
9. **Smart Passing:** select PPP vs independently approved ABI-only path, exact scope, schema/API and compiler validator.
10. **Backend and conformance:** prove target legality and complete source-to-object behavior using approved positive/negative fixtures.

Items 3–9 may be drafted in parallel only where they do not assume unresolved source facts or promote proposal language to authority.

## 6. Gate B owner decisions that must not be inferred

1. Approve or amend the minimal structural IR containment and SSA profile (IR-001/002/004/005/009).
2. Approve exact logical Type identity and source-to-IR mapping after GA-05 (TYPE-001/003/006/022/028).
3. Close call-effect, divergence, normal-return and exceptional/cleanup representation (IR-006, CFG-004/007/011/017/021).
4. Select the Place/ownership fact producer and exact non-applicability proof scope.
5. Resolve VLU-OD-01…11 or explicitly defer nonessential choices with a documented safe boundary.
6. Approve evidence outcome, dependency, invalidation and preservation contracts without creating a false single authority.
7. Approve verifier phase result model and conformance oracle.
8. Approve bounded Windows x64 Int64 ABI profile and exact caller/callee classification.
9. Select PPP-required vs ABI-only path, argument/result scope, validator ownership and fallback policy (SP-008/009/010/011/013/014/015/020/031; ABI-025).
10. Approve object/backend acceptance criteria and end-to-end evidence.

No option is selected in this audit.

## 7. Safe work vs blocked work

### Safe without new owner decisions
- Continue cross-document authority and traceability checks.
- Audit the existing Stage 0 infrastructure independently.
- Prepare exact decision cards and conformance test plans as non-normative material.
- Verify that all proposed identity/evidence categories remain distinct.
- Maintain Gate A/Gate B dependency and status registers.

### Blocked
- Implementing VLU, evidence ledger APIs, semantic producers or verifier acceptance based on proposed schemas.
- Implementing source-to-IR mapping or typed IR using an assumed Int64 spelling/identity.
- Marking Place/ownership/Drop as NotApplicable from syntax omission or scalar representation.
- Implementing PPP or selecting an ABI-only fallback implicitly.
- Emitting physical calls or return lowering from the proposed ABI profile as though approved.
- Creating positive Cyrastra source fixtures before Gate A authority and grammar are closed.
- Claiming source-to-object correctness from hand-authored LLVM smoke tests.

## 8. Gate B exit criteria

Gate B cannot close until:
- [ ] Gate A source profile and GA-05 detailed type/value contract are approved.
- [ ] Source declaration/binding/call/effect/return semantics provide complete evidence.
- [ ] Snapshot identity and all consumed fact dependencies are current and compatible.
- [ ] Place/ownership/Drop obligations are represented or validly discharged by scoped proof.
- [ ] VLU acceptance and invalidation contracts are approved and testable.
- [ ] Logical IR, Type, signature and source-to-IR mapping are approved.
- [ ] Every required semantic fact has an explicit IR preservation/discharge disposition.
- [ ] Structural, type/signature and semantic-preservation verifiers have distinct acceptance results.
- [ ] ABI profile and caller/callee physical classification are approved and tested.
- [ ] PPP path and SP-031 scope are explicitly decided, or an approved independent ABI-only route exists.
- [ ] Backend/object validation and positive/negative end-to-end fixtures pass.
- [ ] No stale, unknown, rejected or internal-failure evidence can produce verified output.

## 9. Status and changelog

- **2026-12-23:** Created integrated Gate B TYPE/IR/ABI/Smart Passing/Evidence readiness audit. No owner decision selected, no proposal promoted to normative authority, no API/schema frozen, no source implementation or fixture authorized, and no gate status changed. Gate A and Gate B remain Open. Compiler progress remains 1/10 (10%).
