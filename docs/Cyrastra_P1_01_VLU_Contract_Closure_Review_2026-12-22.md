# Cyrastra P1-01 — VLU Contract Closure Review — 2026-12-22

**Status:** Cross-specification closure review / Proposed — no owner decisions recorded  
**Branch:** develop  
**Purpose:** Determine whether the current Validated Lowering Unit (VLU) proposal is precise enough to become an implementation contract, identify its unresolved choices, and reconcile it with CYR-DOC-0084/0085/0086/0088/0092. This review does not authorize implementation.

## 1. Executive conclusion

The VLU concept is useful and internally coherent as a **read-only, snapshot-bound lowering capability** over a selected source lowering unit and its authoritative semantic dependencies. The current proposal is not yet a closed contract.

The most important correction is to separate four things that the current prose sometimes groups together:

1. **Frontend artifacts** — AST / Resolved AST / Typed AST and, if later selected, Frontend IR. Their representation and identity rules belong to CYR-DOC-0084 and frontend orchestration to CYR-DOC-0085.
2. **Authoritative semantic facts** — binding, types, CFG/effects, Place/ownership and provenance, produced by their owning semantic analyses.
3. **VLU acceptance verdict** — a compiler-owned validation result that certifies a particular lowering unit and dependency closure for one snapshot/profile/contract version. It is not itself a semantic fact.
4. **VLU handle/view** — a read-only capability referencing the accepted artifacts and verdict. It is not a second AST, global evidence database, or new semantic authority.

**Recommendation:** retain the Typed AST-backed VLU as the first P1-01 candidate, but define it as an accepted, versioned capability over immutable artifact identities and typed evidence references. Do not materialize a separate Frontend IR solely to implement VLU. This recommendation does not close TAST-010/TAST-017 or LOWER-001.

## 2. Authority and source status

| Concern | Authority |
|---|---|
| AST / Resolved AST / Typed AST / optional Frontend IR and node identity | CYR-DOC-0084 |
| Frontend stage order, semantic fact lifecycle and frontend invalidation | CYR-DOC-0085 |
| Session/snapshot identity and source/configuration binding | CYR-DOC-0086 |
| Lowering-unit boundary, preconditions, semantic preservation and rejection | CYR-DOC-0088 |
| Post-IR analysis lifecycle and preservation/invalidation | CYR-DOC-0092 |
| Source type/operation semantics | Approved source/type specifications; GA-05 remains blocking |
| Place/ownership/borrow/Drop facts | CYR-DOC-0083 and applicable approved language semantics |
| Logical IR types and structure | CYR-DOC-0089/0091/0094 |
| ABI and Smart Passing | CYR-DOC-0095 and CYR-DOC-0074, subject to their open decisions |

CYR-DOC-0084/0085/0086/0088/0092 v0.2 are Draft / Proposed new editions. The v0.1 originals for 0085/0086/0088/0092 are recorded as owner-declared lost; 0084 is likewise a new edition from surviving summaries. These documents are not recovered originals, and their decision IDs remain open. This review does not upgrade their authority status.

## 3. What is already coherent

The current proposal establishes several useful constraints:

- VLU is read-only and bound to one exact compilation snapshot.
- It represents one candidate lowering unit plus all semantic dependencies required by that unit.
- It must not be a serialized Frontend IR or a separately allocated graph by default.
- Source Type, logical IR Type, LLVM carrier and physical ABI classification remain distinct identity/authority domains.
- Lowering may translate approved facts but may not invent types, bindings, effects, ownership, cleanup or ABI facts.
- Error/recovery nodes, stale facts, unsupported constructs, unresolved calls and missing mappings reject normal lowering.
- A normal-return terminator may be emitted only when the approved effect/termination profile justifies it.
- VLU consumption is read-only; a dependency mutation makes the old handle non-current.
- Structural IR verification does not substitute for frontend semantic or ABI validation.

These constraints should be retained, subject to the closure decisions below.

## 4. Closure findings

### VLU-01 — Lowering-unit granularity is not fully settled

CYR-DOC-0088 leaves lowering-unit granularity open. The P1-01 proposal recommends one function per VLU, grouped into one module output. This is a plausible bounded choice, but the source profile may contain cross-function dependencies: forward declarations, resolved callees, recursion/cycle checks, visibility and module-wide uniqueness.

**Required distinction:** per-function VLU acceptance must depend on a separately validated compilation-unit/module context where a decision is module-scoped. A function VLU cannot certify module-wide facts merely by carrying a function Symbol ID.

**Owner choice:** one-function VLU plus module validation context; one module-wide VLU; or another explicit unit. Recommendation: one-function VLU plus a shared immutable module-validation context.

### VLU-02 — Snapshot identity must be borrowed from CYR-DOC-0086

The proposal currently lists session identity and source revision, exact source/AST snapshot, configuration and dependency fingerprints. These must not become a competing identity scheme.

**Required contract:** every VLU references the canonical snapshot identity owned by CYR-DOC-0086 and separately records the identities/revisions of the frontend artifacts and analyses it consumes. Artifact revisions are not substitutes for the snapshot ID.

Open: exact identity encoding, allocation, persistence, revision semantics and cache key.

### VLU-03 — The accepted object must be distinct from its validation verdict

The proposal uses “VLU” for both a view and the fact that validation succeeded. This can blur an untrusted candidate with an accepted lowering capability.

**Recommended state model:**
- Candidate: assembled but not accepted; not consumable by normal lowering.
- Accepted: all required checks passed for the exact snapshot/profile/dependency closure.
- Rejected: at least one required check failed; carries diagnostics/reasons.
- Stale: previously accepted, but a dependency or compatibility identity no longer matches the current compilation state.

Unknown/missing evidence is a rejection reason, not a permissive state. The exact enum/API remains open. A stale historical VLU may remain inspectable but cannot be consumed as current.

### VLU-04 — Dependency closure needs explicit ownership and completeness

A VLU must name every semantic result it consumes and each result's producer, scope, revision, schema/version and dependencies. A list of fingerprints without producer authority is insufficient.

The dependency closure must include transitive premises needed for the lowering decision, not just immediate Typed AST nodes. The VLU validator must detect:
- missing dependencies;
- conflicting results from different producers/versions;
- cross-snapshot references;
- dependency cycles where prohibited;
- stale source/profile/type-map/analysis versions;
- a dependency whose own prerequisites are invalid.

CYR-DOC-0085 owns frontend fact lifecycle; CYR-DOC-0086 owns snapshot compatibility. The VLU validator consumes those contracts rather than reimplementing their managers.

### VLU-05 — “Read-only” requires an enforceable lifetime model

A const pointer or view alone does not guarantee freshness or lifetime safety. The contract must define:
- which owner retains AST/Typed AST/artifact storage;
- whether a VLU handle may outlive the session or invocation;
- how a handle prevents use-after-free;
- whether accepted VLU objects are immutable values or handles into immutable session-owned storage;
- how concurrent mutation/revision publication is excluded during acceptance and lowering.

**Recommendation:** session-owned immutable snapshot storage; VLU holds owning/retained snapshot and artifact handles, or a lifetime token that prevents access after owner destruction. Acceptance and lowering must observe one stable snapshot. Raw borrowed spans/pointers must not escape without a lifetime guarantee.

Exact mechanism is implementation-open and must align with CYR-DOC-0086.

### VLU-06 — Frontend representation choice remains open

CYR-DOC-0084 leaves the Frontend IR shape and lifecycle open (TAST-010/TAST-017). The P1-01 proposal chooses a Typed AST-backed view as the bounded first approach.

This is compatible only if the VLU does not silently become a normalized Frontend IR in disguise. If normalization requires stable operation-level identities or a graph independent of syntax nodes, the project must explicitly revisit the Frontend IR decision.

**Recommendation:** use Typed AST references for P1-01 only if the admitted source subset can express all required call/effect/control-flow/provenance facts without inventing a second representation. Keep the alternative available.

### VLU-07 — Semantic completeness needs an explicit proof matrix

A generic “all frontend results successful” condition is not precise enough. For each admitted source construct, the contract must identify required evidence and its authoritative producer.

| Required evidence | Producer authority | VLU acceptance condition |
|---|---|---|
| Source/profile conformance | Approved source-profile validator | Exact approved profile and complete validation for the unit/context |
| Declaration and binding | Name resolver under CYR-DOC-0085 | Every consumed reference resolves to a stable declaration identity |
| Source types/signatures | Approved type system | Total, non-error source Type identities; exact compatibility |
| Source-to-IR type mapping | Approved mapping contract / IR type authority | Every consumed type has an approved semantics-preserving mapping |
| Call graph/recursion | Approved resolver/semantic graph analysis | Required module-wide constraints proved for the exact snapshot |
| CFG/reachability/effects | Control-flow/effect authority | All behavior needed by the selected IR profile is explicit |
| Place/ownership/borrow/init/Drop | CYR-DOC-0083 and semantic owners | Required facts present, or an explicitly approved non-applicability proof |
| Source provenance | Frontend provenance producer | Every diagnostic-relevant entity has valid source or synthetic provenance |
| Dependency freshness | Session/frontend owners and VLU validator | Complete transitive dependency closure is current |

The PlaceNonApplicability row remains unresolved. A profile-conformance validator must not be assumed to have authority to prove it until CYR-DOC-0083 and owner decisions explicitly allow that route.

### VLU-08 — The VLU must be target-independent

The proposal lists target-independent lowering configuration, while ABI and target validation happen later. This boundary must be explicit.

**Recommended split:**
- VLU contains source profile, semantic facts, target-independent logical IR contract version and source-to-logical-IR type mapping.
- Target/ABI stage consumes verified logical IR plus target profile and approved ABI/PPP decisions.
- A VLU must not contain physical register/stack assignments, LLVM carrier assumptions or target-specific ABI classification.

If any source-level construct requires target-dependent semantic facts before logical IR, that dependency must be explicitly specified rather than smuggled into VLU.

### VLU-09 — Validation must be atomic and fail closed

A VLU must not become consumable while validation is incomplete or while its dependencies can change underneath it.

**Recommended acceptance sequence:**
1. Pin one immutable compilation snapshot and approved profile/version.
2. Resolve the lowering unit and module-context dependencies.
3. Collect authoritative fact handles and transitive dependency closure.
4. Validate producer identity, scope, schema/version, snapshot and dependency freshness.
5. Validate semantic completeness and all profile-specific proof obligations.
6. Validate source-to-logical-IR mappings and target independence.
7. Publish one immutable Accepted VLU verdict atomically.
8. Lower only from that accepted snapshot-bound capability.
9. Revalidate at the lowering boundary if the architecture permits any intervening publication or mutation.

If any step fails, publish Rejected/Stale rather than a partially accepted capability. Diagnostic-only partial IR policy remains a separate compilation-unit decision.

### VLU-10 — Evidence preservation across lowering is a separate contract

VLU acceptance does not prove that the resulting IR preserved every semantic fact. CYR-DOC-0088 owns the translation obligations; CYR-DOC-0092 owns later IR analysis preservation/invalidation.

The lowering adapter must produce provenance and semantic-evidence mappings sufficient for the IR verifier to check what must survive. For each consumed fact, choose:
- represented directly in IR;
- represented by an explicit IR metadata/evidence reference;
- discharged by a formally approved proof at the lowering boundary.

The adapter must not silently drop a fact because the first P1-01 IR has no operation for it. Exact evidence mapping and preservation certificate remain open.

### VLU-11 — Error isolation and partial output are independent

A rejected VLU must never produce a function marked as verified. Whether other independent functions can lower for diagnostics when one VLU fails is not determined by the VLU contract. Module-wide constraints (duplicate declarations, forward calls, recursion) may make otherwise separate function units dependent.

Do not infer “one VLU per function” implies “independent compilation.” The module validation context must determine which failures invalidate only one unit and which invalidate all dependent units.

## 5. Proposed VLU boundary

The following is a conceptual contract, not a concrete C++ struct or API:

```text
ValidatedLoweringCapability
  snapshot_ref                 // CYR-DOC-0086-owned identity
  profile_ref                  // owner-approved source profile/version
  lowering_unit_ref            // function or other approved unit
  module_context_ref           // module-wide facts required by the unit
  frontend_artifact_refs[]     // CYR-DOC-0084 artifact identities
  semantic_fact_refs[]         // typed, producer-owned fact handles
  dependency_closure_ref       // transitive dependency identity/revision
  logical_ir_contract_ref      // approved target-independent IR contract
  source_to_ir_type_map_ref    // approved mapping/version
  provenance_ref               // source/synthetic origin relationships
  acceptance_verdict           // candidate / accepted / rejected / stale
```

The handle is consumable only when the verdict is Accepted and all referenced owners guarantee lifetime and freshness. The shape above is deliberately not a public API, serialized schema or allocation decision.

## 6. Owner decision register for VLU closure

| ID | Owner decision required | Options / consequences | Engineering recommendation (non-binding) |
|---|---|---|---|
| VLU-OD-01 | Lowering-unit granularity | Function unit; module unit; other. Affects isolation and dependency scope. | Function unit + module validation context. |
| VLU-OD-02 | VLU representation | Typed AST-backed view; materialized Frontend IR; hybrid. Affects TAST-010/017 and stable identity. | Typed AST-backed view for P1-01, conditional on adequacy. |
| VLU-OD-03 | Accepted-state model | Separate candidate/verdict; immutable accepted object; explicit state machine. Affects API and invalidation. | Separate candidate and immutable accepted capability with explicit verdict. |
| VLU-OD-04 | Snapshot binding | Reuse CYR-DOC-0086 ID; derive new VLU-local identity; embed revision tuple. | Reuse canonical snapshot ID; add only VLU-specific dependency identity. |
| VLU-OD-05 | Dependency closure | Immediate-only; transitive closure; producer-managed closure. | Transitive closure with producer-owned dependencies and validator completeness check. |
| VLU-OD-06 | Lifetime | Borrowed session view; retained immutable snapshot handle; copied snapshot artifact. | Retained immutable snapshot handle/lifetime token. |
| VLU-OD-07 | Validation publication | Incremental visible state; atomic accepted publication; transactional retry. | Atomic acceptance against one pinned snapshot. |
| VLU-OD-08 | Module-scoped semantic checks | Per-function only; module context; whole-module validation. | Explicit module context for forward refs, uniqueness and call graph. |
| VLU-OD-09 | Target dependency | Target-independent VLU; target-bound VLU; split capability. | Target-independent VLU; ABI/PPP later. |
| VLU-OD-10 | Evidence-to-IR preservation | Direct IR representation; metadata references; discharged proof; mixed per-fact policy. | Explicit per-fact disposition under CYR-DOC-0088. |
| VLU-OD-11 | Partial output | Fail whole module; isolate independent units; diagnostic-only partial IR. | Keep unspecified until module dependency policy is approved; never call partial IR a successful build. |

Recommendations are not accepted decisions. GA-05, AUTH-01, SP-031, PPP-vs-ABI-only and relevant CYR-DOC-0083/0084/0085/0086/0088/0092 decisions remain open.

## 7. Required conformance tests after approval

No normative fixtures should be authored until the source grammar/profile is approved. Once approved, the VLU contract should have tests for:

1. Accepted VLU references exactly one canonical snapshot and approved profile.
2. Cross-snapshot fact handle is rejected.
3. Missing transitive dependency is rejected.
4. Dependency producer/schema version mismatch is rejected.
5. Stale source, Typed AST, type-map, CFG/effect or ownership dependency is rejected.
6. Recovery/error node in the consumed closure is rejected.
7. Missing source-to-IR type mapping is rejected.
8. Module-wide call-graph failure invalidates all dependent VLU capabilities.
9. Mutation cannot race acceptance/lowering against the pinned snapshot.
10. VLU cannot outlive or dereference destroyed snapshot storage.
11. Target-specific ABI data cannot enter the target-independent VLU.
12. Rejected/stale VLU cannot emit a verified IR function.
13. Every consumed semantic fact has an explicit IR representation, evidence reference or approved proof disposition.
14. Lowering failure cannot publish partially accepted output as successful.
15. A valid independent unit may proceed only if the approved module dependency policy permits it.

## 8. Required edits before implementation authorization

1. Reconcile this review with CYR-DOC-0088 LOWER-001/002/014/015/016/017 and CYR-DOC-0084 TAST-002/003/004/010/017/018.
2. Obtain owner decisions VLU-OD-01…11 or explicitly defer items not required for the first implementation slice.
3. Close AUTH-01 and GA-05; settle the source type and Place/ownership proof obligations.
4. Close the module/call/effect/termination assumptions in Gate A.
5. Approve the minimal logical IR and source-to-IR type mapping in Gate B.
6. Define the VLU evidence handoff with CYR-DOC-0085/0086/0088 and align post-IR preservation with CYR-DOC-0092.
7. Only then specify C++ types/APIs and conformance fixtures.

## 9. Status and non-claims

- This is a closure review, not an owner approval.
- The VLU remains Proposed and unimplemented.
- No concrete C++ API, struct, serialization, lifetime mechanism or state machine is approved.
- No Typed AST, Frontend IR, parser, type checker, VLU validator or logical IR producer is claimed implemented.
- No source type inventory is selected; GA-05 remains blocking.
- Gate A and Gate B remain open.
- No grammar fixture or source-to-object conformance result is added.
- Compiler implementation progress remains 1/10 (10%).

## 10. Changelog

- **2026-12-22:** Reviewed the P1-01 VLU proposal against CYR-DOC-0084/0085/0086/0088/0092. Separated frontend artifacts, semantic facts, VLU acceptance verdict and read-only capability; identified module-context, dependency closure, lifetime, atomicity, target-independence and evidence-preservation decisions. No owner decisions or implementation status changed.


## 11. Semantic fact producer matrix follow-up — 2026-12-22

The [Frontend Semantic Fact Producer Matrix](Cyrastra_P1_01_Frontend_Semantic_Fact_Producer_Matrix_2026-12-22.md) now audits each fact required by VLU: snapshot, syntax/recovery, binding, source types, selected operations, call graph, CFG/reachability/divergence, effects/termination, Place, initialization/Move, borrow/reborrow, Drop, provenance, artifact identity, source-to-IR mapping and lowering preservation.

The matrix distinguishes semantic authority, concrete producer, representation owner, lifecycle coordinator, boundary validator and consumer. It finds that the authority map is useful but producer interfaces are not yet closed: pass IDs/APIs, fact identity/scope, prerequisites, dependency closure and unknown/error states remain incomplete. CYR-DOC-0085 §9 requires these fields but does not itself instantiate the producer implementations. GA-05, source ownership and relevant PLACE/TAST/FRONT/SESSION/LOWER decisions remain open. No VLU validator or semantic producer is claimed implemented.


## 12. Minimum semantic fact and exclusion-proof audit — 2026-12-22

The [Semantic Fact Minimum Set and Exclusion Proof Audit](Cyrastra_P1_01_Semantic_Fact_Minimum_Set_and_Exclusion_Proof_Audit_2026-12-22.md) distinguishes facts mandatory for P1-01 from semantic families that may be omitted only after an approved typed proof. It finds that snapshot, binding, types, callee identity, call graph, CFG/effects, provenance, source-to-IR mapping and preservation remain mandatory. Place/ownership/borrow/Drop cannot be marked NotApplicable from grammar exclusions alone; a proof producer or actual analysis facts are required. A one-return body does not establish normal termination of a callee. GA-05 and SP-031 remain open; no implementation authorization changes.


## 13. Frontend fact dependency graph and stage barriers — 2026-12-22

The [Frontend Fact Dependency Graph and Stage Barriers Proposal](Cyrastra_P1_01_Frontend_Fact_Dependency_Graph_and_Stage_Barriers_Proposal_2026-12-22.md) derives a candidate B0–B7 chain and clarifies that a function VLU requires a validated module context for declaration inventory, call graph and transitive effect premises. It also identifies potential cycles in type/trait resolution, CFG/ownership, call/effect summaries and incremental invalidation.

No total pass order is selected. Cycles require explicit iteration, convergence and failure contracts under CYR-DOC-0085; all stage barriers remain proposed and unimplemented.


## 14. Semantic producer closure package — 2026-12-22

The [Semantic Producer Closure Package](Cyrastra_P1_01_Semantic_Producer_Closure_Package_2026-12-22.md) provides the required decision sequence and producer contract template before VLU APIs are designed. It makes GA-05, call/effect/termination and Place/ownership applicability hard semantic prerequisites, and requires complete typed evidence, dependency freshness and per-fact lowering dispositions.

The package does not select VLU-OD-01…11 or authorize implementation. VLU remains Proposed / unimplemented; GA-05 remains blocking.


## 15. Owner decision resolution — 2026-12-25

The project technical authority exercised the explicit delegation to independently approve bounded technical decisions. The following VLU-OD decisions are now Accepted by [CYR-DEC-0088 VLU Owner Decision Addendum](decisions/CYR-DEC-0088_VLU_Owner_Decision_Addendum_v0.1.0.md):

- **VLU-OD-01:** one function per VLU, with a separately validated immutable module-validation context.
- **VLU-OD-02:** read-only Typed-AST-backed view for P1-01; no duplicate Frontend IR solely for VLU.
- **VLU-OD-03:** separate Candidate / Accepted / Rejected / Stale lifecycle; only immutable Accepted capability is consumable.
- **VLU-OD-04:** canonical CYR-DOC-0086 snapshot identity; VLU-specific artifact/fact/dependency references do not replace it.
- **VLU-OD-05:** complete transitive dependency closure; producer-owned direct dependencies and validator completeness checks.
- **VLU-OD-06:** retained immutable snapshot/artifact lifetime token or equivalent owning handle.
- **VLU-OD-07:** atomic acceptance against one pinned snapshot; no partial Accepted capability.
- **VLU-OD-08:** explicit immutable module-validation context for module-scoped premises.
- **VLU-OD-09:** target-independent VLU payload and logical mapping; ABI/physical decisions remain downstream.
- **VLU-OD-10:** explicit per-fact Preserve / Recompute / Invalidate disposition.
- **VLU-OD-11:** conservative default: rejected/stale VLU never produces verified IR; independent units proceed only when dependency closure proves independence. Full partial-build policy remains deferred.

These are architectural decisions for P1-01, not source-language semantic decisions. Exact APIs, schemas, storage/concurrency mechanisms, type mapping, Place/Cleanup non-applicability proof producers, call/effect/termination semantics, PPP-vs-ABI-only and SP-031 remain open. No implementation is authorized by this decision record.

Conformance Matrix v0.2.4 adds P1-VER-029…035. The total is 152 unique fixtures, all Blocked.



## 14. Current D09 Place/Cleanup evidence reconciliation — 2026-12-25

The unresolved producer-authority statement in §4/VLU-07 is superseded for the bounded ICP-1 profile by accepted decisions:

- CYR-DEC-GATEB-PLACE-NA-001 selects Frontend Profile Conformance Analysis as the sole producer of profile-scoped PlaceNonApplicability.
- CYR-DEC-GATEB-CLEANUP-NA-001 selects Source Ownership/Drop Cleanup Analysis as the sole producer of the independent OwnershipCleanupNonApplicability result.
- CYR-DEC-P1-01-D09-PROOF-SCOPE-001 accepts the complete ICP-1 subject/applicability inventory and source normal-exit coverage.

The non-normative CYR-P1-01-D09-EVIDENCE-SCHEMA v0.1.2 now proposes the separate immutable proof payloads, complete role coverage, producer outcome/validator verdict/freshness separation, snapshot/dependency binding and independent validation. The proposal does not close VLU-03/04/05/09/10, the CYR-DOC-0088 capability/preservation contract, or the CYR-DOC-0085/0086 hosting schemas.

For the bounded ICP-1 lowering gate, VLU must consume two distinct proof-family validation verdicts when both D09 facts are required. The proof subject remains the complete typed source unit; any narrower lowering unit must retain the exact SourceUnitId and module/source-unit context and demonstrate that its function/operation scope is covered by the unit-level proof. It must not reinterpret a source-unit proof as a new function-local proof. The exact lowering-unit granularity remains open under VLU-01.

The accepted Place producer authority does not make Profile Conformance a general ownership producer. Cleanup remains independent and requires its own Source Ownership/Drop Cleanup Analysis. GA-13 normal-return evidence is separate. Neither D09 result proves absence of runtime exceptional cleanup, effects, divergence or panic.

This reconciliation updates the current status only; it is not an owner decision on the open VLU contracts and authorizes no implementation. Gate A/B remain Open.


## 15. Superseding status correction — VLU-01 and D09 module context — 2026-12-25

The status statement in §4 that VLU-01 remains open is stale and is superseded by the accepted owner addendum CYR-DEC-0088-VLU-001 v0.2.0:

- **VLU-OD-01 Accepted:** one VLU per source function, dependent on a separately validated immutable module-validation context.
- **VLU-OD-08 Accepted:** the module context is explicit, immutable, snapshot-bound, dependency-complete and independently verdict-bearing. It covers every module-scoped premise required by the source profile, including declaration inventory, duplicate/namespace checks, binding and applicable call-graph/effect constraints.
- **VLU-OD-04/05/06/07 Accepted:** canonical 0086 snapshot binding, complete transitive dependency closure, retained immutable lifetime and atomic acceptance.

This is not a new decision. The review's remaining VLU blockers are the still-open detailed contracts and implementation obligations (including VLU-03/04/05/09/10, producer/identity schemas and LOWER-001/014), not the already selected function/module architecture.

D09 proofs remain scoped to the complete typed source unit. A function VLU validates exact function/operation membership in that proof coverage and separately consumes the Accepted module-validation context. Neither D09 proof substitutes for module context or the VLU verdict.

The prior D09 field `SourceUnitId` is not established by CYR-DOC-0086 v0.2, whose identity list names Compilation Unit ID and leaves SESSION-001 open. D09 proposal v0.1.3 therefore uses an opaque `source_unit_identity_ref` that must resolve through 0086's canonical identity contract; it creates no competing identity. Exact mapping remains Open.



## 16. D09 identity reference terminology correction — 2026-12-25

The current D09 evidence schema is v0.1.4. It does not assert that CYR-DOC-0086 already defines SourceUnitId; it carries an opaque `source_unit_identity_ref` that must resolve through the canonical 0086 compilation-unit/source-unit identity contract. Exact mapping and encoding remain Open under SESSION-001. This is a terminology/authority correction only and does not change accepted VLU-OD-01/08.


## 17. D09 snapshot/result identity field ownership correction — 2026-12-25

D09 schema v0.1.5 removes assumed canonical fields `CompilationSnapshotId`, `EvidenceId` and `issued_at_revision`. The current 0086 v0.2 draft lists a Snapshot ID but leaves SESSION-001 open; the 0085 frontend lifecycle packet proposes ProducerResultId but leaves FRONT-005/018 open. D09 therefore uses opaque references resolved by 0086 for snapshot identity and by 0085 for producer-result identity/publication generation. Source revision, snapshot identity, producer result and publication generation are separate. No new ID domain or encoding is created.
