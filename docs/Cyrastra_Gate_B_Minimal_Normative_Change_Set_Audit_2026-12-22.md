# Cyrastra Gate B — Minimal Normative Change-Set Audit

**Date:** 2026-12-22  
**Branch:** `develop`  
**Status:** Engineering change proposal / Proposed — not normative approval  
**Baseline:** Gate B v0.2 drafts and current P1-01 readiness audits  
**Scope:** Identify the smallest bounded additions needed to turn existing draft topic coverage into reviewable P1-01 contracts for the ICP-1 Option A direction. No source-language owner option is inferred.

## 1. Executive conclusion

The previous readiness audit established that GA-06/07/08/09/13 have partial, option-dependent Gate B coverage. This audit goes one level deeper: it identifies where the existing v0.2 drafts already state useful invariants, where they only name an open question, and what the minimum normative delta would be.

**Recommendation:** do not rewrite the six specifications and do not create a second specification for the same domains. Keep each decision in its existing owning document and add a compact P1-01 profile-resolution subsection, a precise decision disposition, and a small set of conformance fixtures. Use a single cross-document profile annex only for shared definitions and cross-links if the existing owner docs cannot avoid duplication.

The minimum change set is not yet implementable because the owner has not selected GA-06/07/08/09/13 options, GA-05's detailed contract remains blocking, AUTH-01 remains unresolved, and the normative authority for source-level call/evaluation/termination semantics is not authenticated.

## 2. Classification used

- **Reuse:** the current draft already contains the required invariant or boundary. The work is to approve, reference and test it, not restate it.
- **Narrow:** the draft contains a general rule, but P1-01 needs a bounded profile-specific statement.
- **Add:** the decision table identifies an open question but no sufficient contract exists.
- **Conditional:** required only if the owner admits the corresponding construct or selects the corresponding pipeline.
- **Defer:** the full feature/algorithm is outside the approved profile, but its exclusion must be explicit and compiler-verifiable.
- **Blocker:** cannot be closed by editing a downstream IR/ABI draft alone; requires an upstream owner decision, source authority or a new explicit normative authority.

The word "minimum" refers to the minimum contract necessary for the selected P1-01 profile, not to the minimum amount of prose.

## 3. Shared upstream blockers

| Blocker | Current evidence | Minimum required resolution |
|---|---|---|
| GA-05 detailed source type | ICP-1 Option A direction is accepted; exact source/logical Type identity, equality, value domain, signed-value preservation, aliases and transfer remain Open. TYPE-001/003/005/006/022 and ABI-001/002 depend on it. | Close a source-authoritative Int64 contract and its exact mapping to the logical IR type. Specify literals/conversions only to the extent admitted by the profile. |
| AUTH-01 | Six historical source authorities remain Unverified; Path A/Path B unselected. Draft v0.2 documents do not authenticate lost source originals. | Resolve provenance or explicitly approve a bounded replacement authority. Do not silently promote archive summaries or proposed drafts to recovered originals. |
| Gate A source subset | GA-06/07/08/09/13 have alternatives but none selected. | Record explicit owner decisions and exact profile scope before freezing the Gate B subset. |
| Source control-flow authority | CYR-DOC-0026 source semantics remain unverified; CFG-0091 explicitly assigns source evaluation order/divergence/suspension meaning upstream. | Define source evaluation sequencing, normal return, divergence and exceptional behavior for the selected profile. |

These blockers mean that a Gate B draft can be prepared, but cannot be declared normative or closed solely by this change-set audit.

## 4. IR core — CYR-DOC-0089 v0.2

The existing draft already provides a strong starting boundary: §§11–15 cover conservative effects, call/ownership separation, provenance, structural verifier requirements and conformance categories. §17 lists IR-004/005/006/009/013 as Open.

| ID | Existing draft coverage | Minimum delta for P1-01 | Classification |
|---|---|---|---|
| IR-004 | §14 requires one final terminator and rejects instructions after it; §17 asks for complete terminator inventory. | Add a profile table defining the exact allowed terminator(s), normal return shape and explicit exclusion or representation of diverging/exceptional exits. Tie it to GA-09/13. | Narrow + blocker |
| IR-005 | §§10, 12 and 14 describe operation families, call boundaries and shape checks; exact inventory is intentionally not approved. | Define only the operations instantiated by the selected profile: function parameters, any admitted direct call, and normal return. Specify operand/result arity, typing, ordering and side-effect contract. Do not add a speculative general opcode catalogue. | Narrow + blocker |
| IR-006 | §11 already states that absent effects do not imply purity and unknown effects are conservative. | Reuse that invariant. Add the P1-01 effect summary schema and the rule for missing/unknown callee effects. If calls are admitted, define whether unknown effect or termination facts reject the call/profile or force conservative behavior. | Reuse + narrow |
| IR-009 | §14 lists verifier rejection conditions and says failed IR cannot be marked verified. | Add explicit producer/consumer ownership: structural verifier, type verifier, call/signature verifier, effect/termination validator, ABI validator and conditional Place/ownership validator. Define state transitions and fail-closed behavior. | Narrow |
| IR-013 | §12.2 requires preserving callee and semantic argument/return relationships; §17 lists call representation as Open. | Define a direct-call reference to stable resolved function identity, ordered logical arguments, logical result, signature identity and same-unit scope. Explicitly defer indirect calls. | Add + blocker |

**Do not duplicate:** IR-006's unknown-effect invariant and IR-009's existing structural failure rule should be referenced and refined, not copied into a parallel document.

## 5. Type system — CYR-DOC-0094 v0.2

The current draft correctly separates target-independent type identity from ABI classification, but it does not yet close ICP-1's concrete Int64 identity or function-signature relation.

| ID | Existing draft coverage | Minimum delta for P1-01 | Classification |
|---|---|---|---|
| TYPE-001 | §20 lists exact type entity schema and Type ID scope as Open. | Define canonical Int64 IR type entity, identity domain, ownership scope and stable reference rules. | Add + GA-05 blocker |
| TYPE-003 | §20 lists primitive inventory/width model as Open. | State the exact admitted primitive set for ICP-1 (only the owner-approved subset); define signed width and reject all unsupported primitive types. | Add + GA-05 blocker |
| TYPE-005 | §20 lists signedness, overflow and conversion semantics as Open. | Define only the signed Int64 value preservation and admitted conversion/literal behavior. Explicitly exclude unapproved arithmetic/conversion families rather than inventing semantics. | Add + source authority blocker |
| TYPE-006/007 | §20 lists equality and canonicalization as Open. | Define equality and canonicalization for the admitted Int64 type and function signature identities. Avoid specifying aggregate/recursive/generic equality outside scope. | Add |
| TYPE-022 | §20 lists function type relation to ABI signatures as Open. | Define logical function type shape, ordered parameter types, result type, calling-convention-independent identity and compatibility relation for direct calls. | Add |
| TYPE-028 | §20 lists metadata preservation as Open; §19 describes dependencies. | Define which type identity/provenance metadata must survive the initial lowering path and which transformations invalidate it. | Narrow |
| TYPE-029/030 | §20 leaves verifier split and conformance format Open. | Define target-independent type checks versus target-aware layout/ABI checks; add positive/negative fixtures for Int64 and function signatures. | Narrow |

**Profile caution:** accepting Int64 as the first source type does not imply that all pointer, aggregate, layout, overflow, or future generic type rules can be collapsed into a single scalar shortcut.

## 6. ABI — CYR-DOC-0095 v0.2

The existing ABI draft already establishes logical/physical separation and identifies target profile, parameter classification, return classification and pipeline placement as Open. It explicitly says it has not selected a concrete platform ABI.

| ID | Existing draft coverage | Minimum delta for P1-01 | Classification |
|---|---|---|---|
| ABI-001 | §23 identifies logical signature schema as Open. | Define the logical signature record and its reference to TYPE-022; keep it independent of physical registers/stack. | Add |
| ABI-002 | §23 identifies identity scope/canonicalization as Open. | Define stable function/signature identity scope and duplicate/conflict handling needed by direct calls. | Add |
| ABI-003/004/005 | §23 leaves native convention and target profile/versioning open. | Select and version the exact Windows x64 target ABI profile, or explicitly defer physical call emission. Do not infer platform ABI from the host toolchain. | Blocker |
| ABI-006 | §23 identifies direct/indirect representation details as Open. | Define direct-call target reference and logical argument/result association; indirect calls excluded if not selected. | Add |
| ABI-007/008 | §23 identifies parameter and return classification as Open. | Define classification for the exact admitted signature set, including Int64 parameters/results, caller/callee agreement and unsupported-type rejection. | Add + target blocker |
| ABI-014/015/016 | §23 leaves caller/callee frame responsibilities, register assignment/call-preserved state, stack alignment and outgoing argument area Open. | For the selected Windows x64 profile, define the minimum caller/callee responsibilities, register classes and preserved/clobbered sets, stack alignment, outgoing argument area and any required frame rules for every admitted parameter/result count. Unsupported cases must be rejected; do not defer these as generic backend details if physical calls are emitted. | Add + target blocker |
| TYPE-016/017/018/019 | §20 leaves layout-environment identity, target-specific layout facts, size/alignment semantics and layout-query results Open. | Define the target/layout environment identity consumed by ABI classification and the minimum Int64 size/alignment facts and query failure model. Keep target-independent logical Type identity separate from target-specific layout facts. | Add + target blocker |
| ABI-010 | §23 leaves integer extension/truncation open. | Define whether the selected Int64 profile requires any extension/truncation at the ABI boundary and how signedness is preserved. | Conditional |
| ABI-024 | §23 identifies lowering phase placement as Open. | State exact phase order: logical IR and signature validation before physical ABI classification/lowering and target emission. | Narrow |
| ABI-025 | §23 identifies Smart Passing validation interface as Open. | Resolve only after the owner chooses PPP or ABI-only. If PPP, define plan/ABI validation handshake; if ABI-only, define the direct classifier-owned path and explicitly disallow unvalidated plan influence. | Conditional blocker |

**Target warning:** ABI-007/008 cannot be closed with a generic statement that "Int64 is passed in a register." The selected platform ABI, data model, caller/callee rules and emitted object compatibility need a versioned target contract and fixtures.

The minimal target closure also includes ABI-014/015/016 and TYPE-016/017/018/019. If the selected P1-01 profile has no hidden parameters or indirect results, ABI-012/013 may be explicitly deferred only after the profile says so; their Open status must not be mistaken for an implicit no-hidden-parameter guarantee. ABI-031 is conditional on target-feature-dependent classification, while ABI-034 is required for executable target conformance evidence.

## 7. CFG and termination — CYR-DOC-0091 v0.2

The draft already distinguishes source control-flow semantics (CYR-DOC-0026) from IR graph representation. Its decision table makes CFG-017 and CFG-021 hard semantic boundaries for P1-01, while many graph algorithms can be deferred for a one-block profile.

| ID | Existing draft coverage | Minimum delta for P1-01 | Classification |
|---|---|---|---|
| CFG-003 | §17 edge-kind taxonomy Open. | If one-block/no exceptional exits selected, define the only admitted edge/exit class and explicitly state that no inter-block edge exists. If branches admitted, define edge kinds before implementation. | Defer or add |
| CFG-004 | §17 exceptional/cleanup/suspension reachability Open. | Explicitly exclude these edge classes only if GA-13 and the call-effect contract prove they cannot arise; otherwise define reachability. | Conditional blocker |
| CFG-007 | §17 post-dominance exit modeling Open. | Defer full post-dominance algorithm only if the selected profile has one normal exit and no exceptional/diverging paths. Preserve the source-level proof obligation. | Defer |
| CFG-011 | §17 cleanup/unwind/Drop edges Open. | Defer only with a valid profile-scoped Place/Drop non-applicability proof and call-effect guarantee; otherwise define cleanup edges. | Conditional blocker |
| CFG-017 | §17 verifier ownership Open. | Define CFG structural validation owner, malformed-vs-unreachable distinction, and how the one-block profile is validated without claiming a general dominance implementation. | Narrow |
| CFG-019 | §17 says interprocedural/call-graph boundary Open. | State dominance is intraprocedural; place recursion/cycle policy in a dedicated source/typed-frontend call-graph contract, not in CFG dominance. | Add |
| CFG-021 | §17 exceptional termination/non-returning calls Open. | Define normal-return guarantee and handling of unknown, diverging, panic/unwind or aborting callees. If excluded, prove the exclusion across the admitted call graph. | Add + blocker |

**Key distinction:** CFG-021 is not a recursion decision. It concerns function exit analysis and non-returning/exceptional calls. GA-08 requires a separate interprocedural call-graph policy.

## 8. Place/ownership — CYR-DOC-0083 v0.2

The Place draft already contains source ownership authority boundaries, diagnostics, conformance categories and open Drop/cleanup decisions. It does not prove that the ICP-1 subset makes Place/ownership facts irrelevant.

| ID | Existing draft coverage | Minimum delta for P1-01 | Classification |
|---|---|---|---|
| PLACE-013 | §14 lists Drop obligation and cleanup-edge contract as Open. | Either define Drop obligation representation and cleanup edge semantics for admitted values, or attach a typed proof that no admitted value can create a Drop obligation. | Conditional blocker |
| PLACE-014 | §14 lists panic/unwind/abort/cancellation cleanup as Open. | If all such exits are excluded, bind that claim to the exact source profile and call-effect/termination evidence. Otherwise specify each admitted exit's cleanup behavior. | Conditional blocker |
| PLACE-017 | §14 lists ownership metadata in IR as Open. | Define minimum ownership-fact metadata and provenance even if the selected scalar profile proves no Move/Copy/Borrow/Drop obligations. | Narrow |
| PLACE-018 | §14 lists verifier placement/invalidation as Open. | Identify which verifier owns the profile proof, what invalidates it, and how stale/missing evidence fails closed. | Narrow |
| PLACE-025 | §14 lists transformation preservation as Open. | Define evidence preservation/invalidation across every transformation that can affect type, call, provenance, CFG or ownership facts. | Add |

A grammar restriction or a single scalar source type is not, by itself, a proof of non-applicability. The proof must be typed, exact-profile, exact-snapshot and compiler-owned. If it cannot be produced, the relevant ownership facts must be preserved and validated.

## 9. Smart Passing — CYR-DOC-0074 v0.2

The package architecture is accepted at project level; a concrete PPP path, API and validator are not established. The draft already states conservative principles and keeps result/return transfer open.

| ID | Existing draft coverage | Minimum delta for P1-01 | Classification |
|---|---|---|---|
| SP-010 | §18 leaves pipeline placement and selection granularity Open. | Owner selects PPP placement and whether decisions are per call/value/unit, or explicitly selects ABI-only. | Owner choice |
| SP-013 | §18 leaves unknown evidence/fallback Open; earlier principles require conservative behavior. | Reuse fail-closed principle; specify exact reject/no-plan behavior and forbid treating unknown evidence as trivial. | Narrow |
| SP-014 | §18 leaves validator interface Open. | If PPP selected, define compiler-owned validation inputs, outputs, failure states and evidence binding. | Conditional |
| SP-020 | §18 leaves target ABI profile/classification ownership Open. | Make ABI classifier the sole owner of physical classification; define PPP's permitted consumption of classification facts. Required even when PPP is omitted. | Narrow + target blocker |
| SP-031 | §18 explicitly leaves return/aggregate/capture optimization open; §20 says initial candidate is argument-only. | Owner must select argument-only PPP, PPP including return/result, or ABI-only. Define result/return ownership in ABI/IR regardless of PPP choice. | Owner choice + blocker |

Do not treat the accepted Smart Passing package architecture as approval to implement PPP or an ABI-only fallback.

## 10. GA-07 and GA-08 require a separate call-graph contract

No dedicated Gate B recursion decision ID was found. The minimum contract belongs at the source/typed-frontend semantic boundary and must be referenced by IR-013/CFG-019.

If recursion is prohibited:
1. Resolve all declarations and direct-call targets under the selected GA-07 visibility policy.
2. Build the complete call graph for the exact compilation unit/profile snapshot.
3. Reject self-cycles and indirect cycles.
4. Bind the result to stable declaration IDs and invalidate it if declarations/calls change.
5. Provide positive acyclic and negative direct/indirect cycle fixtures.

If recursion is permitted:
1. Do not infer termination from call-graph structure.
2. Define recursive call semantics and the treatment of divergence, stack/resource exhaustion and exceptional termination.
3. Ensure call effects and return guarantees remain conservative.
4. Add tests for direct and mutual recursion, normal return and non-returning behavior.

This is a new bounded contract requirement, not a new opcode and not a CFG dominance algorithm. Its final authority document location must be chosen by the project owner after AUTH-01/source semantics are resolved.

## 11. Minimal conformance suite

The following fixture families are sufficient as a first bounded suite; they are not yet executable tests.

| Family | Positive cases | Negative cases |
|---|---|---|
| Type/signature | One canonical Int64; exact function signature identity; matching direct call | Unknown type, incompatible result/parameter, duplicate/conflicting signature |
| Declaration identity | Declaration-before-use or whole-unit forward reference, according to selected GA-07 | Use before declaration under restrictive mode; unresolved/ambiguous/duplicate target |
| Call shape | Direct call with ordered compatible logical arguments and result | Wrong arity/type, unstable target identity, indirect call if excluded |
| Evaluation | One permitted argument form with explicitly defined order | Nested call result if excluded; reordered or duplicated effectful evaluation |
| Recursion | Acyclic graph | Self-recursion and indirect cycle if recursion prohibited |
| Return | Valid normal return matching signature | Missing return, fallthrough, incompatible result, multiple return if excluded |
| Effects/termination | Admitted callee with validated effect/termination contract | Unknown effect, divergence, panic/unwind/cleanup if excluded |
| ABI | Caller/callee agree for each admitted Int64 signature | Unsupported signature, mismatched ABI profile/version, invalid result classification |
| Place/Drop | Exact profile proof accepted and current | Missing/stale proof; Drop obligation not represented if such values admitted |
| Smart Passing | Valid plan under selected pipeline | Unknown/stale/invalid plan; result transfer not silently accepted under argument-only PPP |
| Verifier | All valid entities reach verified state | Malformed identity, type, terminator, call, effect or metadata state rejected |

Each fixture must identify its owning phase, input snapshot, expected diagnostic/result and whether it is source-level, typed-frontend, IR, ABI or Smart Passing conformance.

## 12. Proposed document-edit order

1. **Owner decisions first:** record GA-06/07/08/09/13 choices and confirm the exact ICP-1 scope; do not infer them from this audit.
2. **Close GA-05:** source/logical Int64 contract and mapping.
3. **Add source-level call/declaration/recursion/return/effect contract:** resolve AUTH-01 or approve an explicitly bounded replacement authority.
4. **CYR-DOC-0094:** close the admitted type and function-signature subset.
5. **CYR-DOC-0089:** close the instantiated operation/terminator/call/effect/verifier subset.
6. **CYR-DOC-0095:** close logical signature identity, selected Windows x64 profile, parameter/result classification and pipeline placement.
7. **CYR-DOC-0091:** close the one-block/exit/termination contract and verifier boundary; defer unused graph algorithms explicitly.
8. **CYR-DOC-0083:** attach Place/ownership/Drop proof or define required facts and cleanup semantics.
9. **CYR-DOC-0074:** close PPP/ABI-only and argument/result scope; only then define package API and validation contract if PPP is selected.
10. **Conformance:** add executable fixtures after normative clauses and phase ownership are stable.

## 13. Status and non-claims

- ICP-1 Option A direction: **Accepted**; detailed GA-05: **Open / blocking**.
- GA-06/07/08/09/13: **no option selected**.
- AUTH-01: **Open; Path A / Path B unselected**.
- Gate A and Gate B: **Open**.
- All reviewed Gate B decision IDs remain Open unless their owning register is explicitly updated by an authorized owner decision; this audit closes none.
- No v0.2 specification is promoted to normative by this document.
- No source authority is claimed recovered.
- No compiler implementation, verifier implementation or executable conformance coverage is claimed.
- No implementation is authorized; compiler progress remains **1/10 (10%)**.

## 14. Changelog

- **2026-12-22:** Initial minimum normative change-set audit. Reconciles existing v0.2 clauses with P1-01 decision IDs and specifies narrow additions, dependencies and conformance families. No owner decision or normative status changed.


## 15. Target-profile completeness reconciliation — 2026-12-22

A final cross-check against the full ABI and type decision tables identified a precision gap in §6: naming a versioned Windows x64 profile and parameter/result classification is necessary but not a sufficient minimal physical-call contract. The selected profile must also close the target/layout environment and the physical caller/callee mechanics used by every admitted signature.

For any profile that emits physical calls, the minimum target closure therefore includes:

- **TYPE-016/017/018/019:** stable layout-environment identity; separation of target-independent logical type facts from target-specific layout facts; the admitted Int64 size/alignment semantics; and a defined query result/error model.
- **ABI-003/004/005:** native calling-convention identity, target ABI profile schema and profile version/compatibility.
- **ABI-007/008:** parameter and result classification for the exact admitted signature set.
- **ABI-014/015/016:** caller/callee stack-frame responsibilities, register assignment and call-preserved/clobbered sets, stack alignment, outgoing argument area and applicable platform frame rules.
- **ABI-024:** exact logical-validation → ABI-classification/lowering → target-emission phase order.
- **ABI-034:** executable caller/callee conformance fixtures for the selected target/profile.

ABI-012/013 (hidden parameter inventory and indirect-result initialization) may be deferred only if the approved P1-01 profile explicitly excludes all cases that require them and negative fixtures prove rejection. ABI-031 is conditional on target-feature-dependent classification. ABI-028/cache invalidation can be deferred only for a strictly immutable, non-persisted first slice; it becomes required before cached classification reuse or mutation.

This refinement does not require implementing a general-purpose stack-frame generator or full ABI feature set. It requires a complete contract for the exact admitted Int64 signature range. If parameter counts or other admitted shapes can exceed the direct-register subset, stack-passed cases must be classified or explicitly rejected. The existing Gate B P1-01 Scope and Readiness Audit already marks the relevant target/layout and register/stack responsibilities as hard; this section reconciles the minimal change-set wording with that audit.

No target profile, ABI decision or Gate A option is selected here. The addition is an audit correction only; Gate B remains Open and implementation remains unauthorized.

## 16. Changelog

- **2026-12-22:** Reconciled the minimum ABI delta with TYPE-016/017/018/019 and ABI-014/015/016, including explicit treatment of hidden parameters, indirect results, target features and conformance. No owner decision or normative status changed.


## 17. Frontend identity and lowering-boundary completeness reconciliation — 2026-12-22

A further cross-check against the P1-01 semantic producer closure package and the actual CYR-DOC-0084/0088 v0.2 decision tables found that the original minimum set in §§4–9 did not name the frontend identity/provenance producers or the receiving lowering contract as explicit owners. This is a coverage gap in the change-set summary, not a reason to create a parallel specification. The source-to-logical-IR mapping and evidence handoff cannot be closed by TYPE/IR/ABI drafts alone.

The minimum cross-boundary delta is:

| Owner / decision IDs | Minimum P1-01 closure content | Dependency / condition |
|---|---|---|
| **CYR-DOC-0084 TAST-004/005/018** | Stable declaration/Symbol ID ownership and scope; canonical Type ID relationship; explicit cross-reference rules among Node, Symbol, Type, Place and CFG identity domains. Keep source declaration identity distinct from IR function/signature identity. | GA-07/GA-14 declaration and binding policy; GA-05 and TYPE-001/006/007. |
| **CYR-DOC-0084 TAST-009/014/015** | Source and synthetic provenance for declarations, parameters, calls, results and returns; preservation/recompute/invalidation and diagnostic provenance rules. | AUTH-01 grammar/coordinate authority and diagnostic contract; lowering and verifier consumers. |
| **CYR-DOC-0084 TAST-010/017** | Decide the first-slice artifact lifecycle only to the degree needed by P1-01. The Typed-AST-backed, snapshot-bound VLU is a conditional strategy already proposed; do not silently claim it resolves the Frontend IR data model or lifecycle. | P1-01 VLU Contract Closure Review; CYR-DOC-0085/0086; explicit architecture disposition. |
| **CYR-DOC-0084 TAST-011/012** | If Place/ownership facts are required, define typed handles and authority-preserving references. If ICP-1 non-applicability is accepted, carry an explicit proof reference/status rather than omitting facts. | GA-05, CYR-DOC-0083, exact-profile/snapshot-bound proof. |
| **CYR-DOC-0088 LOWER-001/002** | Define the lowering unit and a total mapping from every admitted SourceTypeId to the approved logical IR type; reject ErrorType, unsupported and unmapped cases. Keep source Type identity, logical IR Type identity, LLVM carrier and ABI classification distinct. | AUTH-01, detailed GA-05, TYPE-001/003/005/006/022. |
| **CYR-DOC-0088 LOWER-007** | Preserve source evaluation order, side effects and divergence through lowering; define the exact effect facts consumed by lowering and reject missing/unknown dependencies. | GA-06/GA-13, source execution authority, IR-006, CFG-021. |
| **CYR-DOC-0088 LOWER-008/009** | Define the Smart Passing handoff only after PPP-vs-ABI-only and SP-031 decisions; define logical call/result/return to physical ABI lowering and caller/callee result reconstruction. | SP-010/013/014/020/031, ABI-006/007/008/024 and target profile. |
| **CYR-DOC-0088 LOWER-014/015/016** | Per-fact preserve/recompute/invalidate/discharge ownership; source/synthetic diagnostic provenance; semantics-preserving lowering conformance strategy with stage-specific oracles. | CYR-DOC-0084/0085/0086, IR-009/012, verifier and conformance closure. |

The semantic producer closure package already identifies declaration/binding, source typing, call graph/effects, Place/ownership applicability, source-to-logical-IR mapping and lowering preservation as distinct producer families. The new rows above connect those producer families to their owning v0.2 decision IDs. They do not require one pass per row, nor do they authorize a VLU API, frontend pass manager, IR producer or verifier implementation.

**Correction to the minimum-set claim:** the smallest complete cross-document P1-01 set must include CYR-DOC-0084 and CYR-DOC-0088 alongside CYR-DOC-0089/0091/0094/0095/0083/0074. CYR-DOC-0085/0086 remain required coordination authorities for pass dependencies, invalidation and snapshot identity; their open contracts must be reconciled, not silently bypassed.

No TAST or LOWER decision is closed by this audit. The v0.2 documents remain Draft / Proposed; AUTH-01 and detailed GA-05 remain blocking; Gate A/B remain Open; no implementation is authorized.


### 17.1 Mapping-authority overlap — corrected after primary-text verification

The initial wording of this subsection misreported the authority map in CYR-DOC-0094 §17. That table does **not** assign source-to-IR mapping to CYR-DOC-0094; it explicitly names CYR-DOC-0088. The actual conflict is between the two specifications:

- CYR-DOC-0094 §17 assigns **Source-to-IR type mapping** to CYR-DOC-0088.
- CYR-DOC-0088 §6.1 says **exact source-to-IR type mapping belongs to CYR-DOC-0094**; its §13.2 LOWER-CF-02 likewise defers concrete mapping to CYR-DOC-0094.
- CYR-DOC-0088 §14 LOWER-002 nevertheless requires the canonical mapping and ErrorType rejection behavior.

The evidence therefore supports an unresolved cross-document ownership contradiction, not the earlier proposed split as written. A minimal reconciliation candidate is:

1. **CYR-DOC-0094 owns the canonical mapping definition/table**, because CYR-DOC-0088 §6.1 already names it as the mapping authority and CYR-DOC-0094 owns logical IR Type semantics. The table must reference the admitted source inventory from GA-05/AUTH-01 and must not invent source semantics.
2. **CYR-DOC-0088 owns the lowering-consumer contract**: require total application of the canonical mapping for every admitted source type; reject ErrorType, unsupported and unmapped cases; preserve provenance and validate the mapping version/identity. LOWER-002 should be rewritten as this consumer obligation, with an explicit normative reference to the single mapping table in CYR-DOC-0094, rather than a second mapping definition.
3. **CYR-DOC-0084 owns frontend representation and references**, including typed-node references to canonical Type IDs and ErrorType/ErrorNode lifecycle, but not the source type semantics or the mapping table itself.
4. **GA-05 / AUTH-01 own source meaning and the admitted source inventory**. Neither IR specification may infer or expand that inventory.

This is a recommended reconciliation for owner review, not an accepted authority change. Before closure, amend CYR-DOC-0094 §17 and CYR-DOC-0088 §§4, 6.1, 13.2 and LOWER-002 consistently. Preserve one authoritative mapping table and explicit consumer conformance tests. No decision is closed by this audit.


## 17.2 Clause-level reconciliation proposal for CYR-DOC-0094 / 0088 / 0084

This subsection converts the owner-review split above into a bounded edit proposal. It is intentionally written as proposed replacement/addition text and must not be copied into normative documents as Accepted language until the relevant authority owners approve it.

### A. CYR-DOC-0094 — canonical mapping definition owner

**Target:** §17 authority map; add a focused subsection under §5 or §6; TYPE-001/003/005/006 and TYPE-028/029/030 as applicable.

**Proposed authority-map row:**

> Source semantic Type to logical IR Type mapping definition and canonical mapping table — CYR-DOC-0094 (this specification); source Type meaning and admitted source inventory remain owned by the source-language type authority; CYR-DOC-0088 owns application and validation of the mapping during lowering.

**Proposed contract scope:**

- Define a total mapping relation for the exact source Type inventory admitted by the selected profile. Its domain is the source-authority-approved Type identities, not arbitrary source syntax strings or inferred LLVM types.
- Each mapping result is a canonical logical IR Type ID governed by this specification's identity/equality/canonicalization rules.
- The mapping must be deterministic for a fixed source-profile revision, source Type identity, and IR type-system revision.
- The mapping must not define source type meaning, literal typing, conversions, overflow or source compatibility; those remain upstream source-language authorities.
- The mapping must not choose target physical carriers, registers, stack locations, hidden parameters or indirect-result conventions; those remain layout/ABI/backend concerns.
- A source type outside the admitted inventory, an unresolved/error source type, or a missing mapping has no implicit fallback. It must produce a typed failure disposition and cannot be lowered as an ordinary value.
- Mapping table identity/revision must be explicit enough for lowering inputs, cached facts and conformance fixtures to reject stale or mismatched mappings.

**Decision-table disposition:** TYPE-001/003/005/006 remain open until the source Type identity/inventory and ICP-1 detailed GA-05 contract are approved. TYPE-028/029/030 remain open for metadata preservation, verifier split and conformance evidence. This proposal does not claim that a canonical Int64 mapping can already be written: the accepted ICP-1 direction is not the detailed GA-05 contract.

### B. CYR-DOC-0088 — mapping consumer and lowering validation owner

**Target:** §4 authority boundaries; §6.1; §13.2 LOWER-CF-02; §14 LOWER-002.

**Proposed §4 row:**

> Source Type to logical IR Type mapping definition — CYR-DOC-0094; lowering consumes the mapping and validates totality, profile/revision compatibility and rejection conditions. CYR-DOC-0088 does not define a competing mapping table.

**Proposed §6.1 replacement for the final ownership sentence:**

> The canonical mapping from an admitted source semantic Type identity to a logical IR Type ID is defined by CYR-DOC-0094. Lowering must apply that mapping exactly, validate that the mapping/profile/type-system revisions match the lowering input snapshot, and reject unresolved, ErrorType, unsupported or unmapped source types. Lowering must not infer a replacement mapping or derive the logical IR type from a target LLVM carrier or ABI class.

**Proposed LOWER-CF-02 disposition:**

> Concrete mapping definition is owned by CYR-DOC-0094. CYR-DOC-0088 owns the consumer-side totality, revision compatibility, failure propagation and no-fallback obligations. Both sides require cross-document conformance fixtures; this finding is not closed until the referenced mapping contract exists and the consumer behavior is tested.

**Proposed LOWER-002 replacement:**

> Define the consumer contract for the canonical source-to-logical-IR Type mapping owned by CYR-DOC-0094: input identity and revision validation, totality over the admitted source profile, ErrorType/unresolved/unsupported/unmapped rejection, failure propagation, provenance retention, stale-mapping rejection and conformance evidence. Do not define a second mapping table.

This preserves the current decision ID while narrowing its scope to the lowering consumer. It does not close LOWER-002.

### C. CYR-DOC-0084 — frontend identity and lifecycle owner

**Target:** §3 identity-domain terminology if needed; §4 authority rule; §18 TAST-005/007/018; §19 cross-specification review.

**Required distinction:**

- A source semantic Type identity/reference is produced by the source type system and is not an IR Type ID.
- A logical IR Type ID is defined and canonicalized by CYR-DOC-0094.
- A frontend node may carry a source Type reference and, only where the boundary contract requires it, a validated reference to the mapping result. It must not mint a competing IR Type ID or own the mapping table.
- ErrorType/ErrorNode and diagnostic state remain frontend semantic/recovery facts. They must never be treated as valid mapping inputs or ordinary IR values.
- Cross-reference rules must identify the owning snapshot/revision and reject stale, foreign-domain or unresolved handles.

**Proposed TAST-005 clarification:**

> Define the frontend representation and reference rules for source semantic Type identities, and the handoff of a validated logical IR Type ID produced under CYR-DOC-0094. Source Type identity and logical IR Type identity are distinct domains; CYR-DOC-0084 does not define the canonical source-to-IR mapping table.

**Proposed TAST-007 clarification:**

> Define ErrorType/ErrorNode and recovery-state representation sufficiently for downstream consumers to distinguish unresolved or invalid source typing from a valid source Type. Such states are not mappable values and must be rejected before ordinary IR production.

**Proposed TAST-018 clarification:**

> Define stable, typed cross-reference rules among Node, Symbol, source semantic Type, logical IR Type, Place and CFG identity domains, including snapshot/revision ownership and stale/foreign-handle rejection.

These clauses still depend on the upstream source Type authority, CYR-DOC-0094, CYR-DOC-0085/0086 snapshot and invalidation contracts, and the diagnostic/source-coordinate authority. They do not select a materialized Frontend IR or VLU API.

### D. Shared conformance obligations

The three documents should reference one shared fixture family rather than duplicate the mapping table:

1. Every admitted source Type maps deterministically to exactly one valid canonical logical IR Type ID for the same profile and revisions.
2. Two distinct source Type identities are not merged merely because their current physical representation would match.
3. No source Type outside the admitted profile is silently accepted.
4. ErrorType, unresolved type, unsupported type and absent mapping each produce a defined failure disposition before ordinary IR value creation.
5. A stale mapping revision, stale source snapshot or foreign identity-domain handle is rejected.
6. A valid mapped value retains source provenance through lowering without conflating source Type ID, IR Type ID, LLVM carrier or ABI classification.
7. Mapping does not decide source conversions, call ABI, register/stack placement or target legalization.

The fixture oracle must be derived from approved source and IR type contracts. Until GA-05/AUTH-01 and the relevant TYPE decisions close, only negative structural fixtures and schema-level tests can be designed; no positive ICP-1 mapping fixture should be treated as normative.

### E. Owner decisions and closure prerequisites

| Item | Owner approval required | Cannot be inferred from |
|---|---|---|
| Source Type identity/inventory and exact Int64 semantics | GA-05 / source-language authority | ICP-1 direction alone |
| Canonical mapping table and logical IR Type identity | CYR-DOC-0094 owner, coordinated with GA-05 | LOWER-002 wording alone |
| Mapping consumption, stale-version rejection and failure propagation | CYR-DOC-0088 owner | Existence of a mapping table |
| Frontend source-Type reference and ErrorType lifecycle | CYR-DOC-0084 owner | A Type ID field in an AST node |
| Snapshot/revision and invalidation semantics | CYR-DOC-0085/0086 owners | Node/Type ID stability alone |
| Conformance oracle and executable evidence | Relevant spec owners and Gate B closure process | Draft test categories |

**Disposition:** This is a clause-level proposal only. No normative specification was edited by this subsection. CYR-DOC-0094, 0088 and 0084 remain Draft / Proposed; TYPE/TAST/LOWER decisions remain Open; AUTH-01 and detailed GA-05 remain blocking; Gate A/B remain Open; no implementation is authorized.


## 18. TYPE-001/003/005/006/007/022 × ABI-001/002 interaction audit

**Scope:** primary-text review of CYR-DOC-0094 §§3–6, 14, 17–20; CYR-DOC-0095 §§3–6, 9–10, 18–23; and Gate B Dependency Register §§2, 4–5. This is a bounded contract-interaction audit, not a complete review of every type/ABI decision or target ABI rule.

### 18.1 Executive result

The current drafts establish useful domain boundaries but do not yet define a closed, non-ambiguous P1-01 contract for the interaction of primitive IR types, function types, logical function signatures and signature identity.

Three distinctions must be explicit:

1. **Source semantic Type identity** is owned upstream by the source-language type authority (GA-05/AUTH-01; historical CYR-DOC-0025 remains Unverified).
2. **Logical IR Type identity** is owned by CYR-DOC-0094 and is distinct from source Type identity, source Symbol identity and SSA Value identity.
3. **Logical callable signature identity** is owned by CYR-DOC-0095 and is distinct from a function declaration/symbol identity, a function-type Type ID, an ABI-lowered signature identity and a target machine/LLVM function type.

A function Type and a logical callable signature are related, but the current drafts do not state whether one is the canonical identity-bearing entity and the other a view/reference, or whether they are separately identified objects. TYPE-022 and ABI-001/002 therefore require an explicit ownership and reference rule before direct-call IR can be frozen.

### 18.2 Decision-by-decision coverage and required delta

| Decision | Existing draft coverage | P1-01 minimum delta | Gate status / dependency |
|---|---|---|---|
| TYPE-001 | §3 distinguishes Type ID from source Symbol/SSA IDs; §5.1 leaves schema, interning and module/context ownership Open. | Define the minimal IR Type entity, identity domain, owning compilation/module/context, stable typed references and invalid/foreign ID rejection. Do not promise process-global interning. | Open; depends on GA-05 source Type identity and TYPE-003 inventory. |
| TYPE-003 | §5.2 lists conceptual categories but explicitly says the list is not exhaustive/approved. | Admit exactly the source-authority-approved ICP-1 primitive mapping target(s), and reject every unapproved primitive. No LLVM type may be used as the source inventory oracle. | Open and Gate A-blocked; ICP-1 direction alone does not close it. |
| TYPE-005 | §20 lists signedness, overflow and conversion semantics; §2.2 excludes a complete primitive/overflow system. | For the selected scalar profile, specify only the IR value domain and bit-width/signed interpretation needed to preserve the approved source Int64 value. If arithmetic/conversions are excluded, explicitly leave arithmetic overflow/conversion families outside the slice; do not invent IR semantics for unreachable operations. | Open; GA-05 and source authority required. No arithmetic semantics implied by Int64 selection. |
| TYPE-006 | §6 separates identity/equality, but exact equality per category is Open. | Define equality for the admitted primitive IR type and the function-type/signature references used by direct calls. Preserve distinct source nominal identities where the source authority requires them; do not infer alias collapse from equal representation. | Open; depends on TYPE-001/003 and GA-05 alias policy. |
| TYPE-007 | §6.3 permits canonicalization only where equality proves equivalence; guarantees remain Open. | Specify the minimal canonicalization scope and lifetime for admitted IR types. Canonicalizing a logical IR primitive must not erase source declaration/alias identity or diagnostics. Avoid global/context-wide interning guarantees unless explicitly chosen. | Open; depends on TYPE-001/006 and snapshot/cache contracts. |
| TYPE-022 | §5.2 and §14 identify function types; ABI details are delegated to 0095. Exact function-type representation remains Open. | Define the function-type constructor and its relation to the logical callable signature: ordered parameter Type references, result/no-result reference, and any type-level qualifiers actually required. State whether function Type ID references a canonical LogicalSignatureId or structurally contains the signature; one authoritative identity rule is required. | Open; must reconcile with ABI-001/002 and IR-013. |
| ABI-001 | §5 describes a logical signature's ordered parameter Type IDs, result, semantic attributes/effects and convention selection; exact schema remains Open. | Define the signature record and its references to valid 0094 Type IDs; separate source parameter names/provenance and function declaration identity from ABI-relevant logical signature fields. | Open; depends on TYPE-001/003/005/022 and Gate A function rules. |
| ABI-002 | §5 separates signature identity from symbol name, function address, SSA Value ID and ABI-lowered signature ID; scope/canonicalization remain Open. | Define signature identity scope, equality and canonicalization consistently with TYPE-006/007. Distinguish declaration identity from signature equivalence; two declarations may share a signature without becoming the same function. | Open; depends on ABI-001, TYPE-006/007 and IR-013. |

### 18.3 Proposed identity-domain model for owner review

The following domains must not be collapsed:

| Identity domain | Owner / source | What it identifies | Must not be substituted by |
|---|---|---|---|
| SourceTypeId (or equivalent source semantic identity) | GA-05 / authenticated source type authority | A source-language semantic type under a source/profile revision | IR Type ID, LLVM type, layout class |
| IR Type ID | CYR-DOC-0094 | A logical target-independent IR type entity | SourceTypeId, SymbolId, SSA Value ID, ABI class |
| Function declaration / Symbol ID | CYR-DOC-0084 and source binding authority | A declared callable entity in its source/module scope | LogicalSignatureId or function Type ID |
| LogicalSignatureId | CYR-DOC-0095 | A canonical logical callable contract for ordered parameter/result Type references and signature-level attributes | Function declaration identity, function address, ABI-lowered signature |
| ABI-lowered signature identity | CYR-DOC-0095 under target ABI profile | A physical call contract derived from a logical signature plus target/profile/version | LogicalSignatureId or IR function Type ID |
| LLVM/backend function type | Backend/codegen boundary | A target/toolchain representation used for emission | Source or logical IR type authority |

**Important unresolved choice:** whether a function IR Type ID is a canonical wrapper/reference to a LogicalSignatureId or a separately canonicalized structural type. Both designs may be coherent; the project must select one and specify the equality and cache implications. This audit does not choose between them.

### 18.4 Proposed authority split between TYPE-022 and ABI-001/002

For owner review:

- **CYR-DOC-0094 / TYPE-022** should own the target-independent *function type constructor* and its validity as an IR Type. It defines which Type IDs may appear as parameter/result components and how a function type relates to the canonical logical signature.
- **CYR-DOC-0095 / ABI-001** should own the *logical callable signature record*: ordered parameter Type references, result/no-result, call-relevant semantic attributes/effects, variadic status if admitted, and calling-convention identity only where that is part of the logical contract.
- **CYR-DOC-0095 / ABI-002** should own LogicalSignatureId scope, equality/canonicalization and compatibility identity. It must not duplicate Type ID canonicalization.
- **CYR-DOC-0095 / ABI-003…008** should own selected convention/profile and physical parameter/result classification. Physical ABI lowering must consume, not redefine, the logical signature.
- **CYR-DOC-0089 / IR-013** should own the IR call operation's callee reference and operand/result structure, with a typed reference to the resolved declaration and validated logical signature. It must not create another signature identity system.
- **CYR-DOC-0084** owns source declaration/Symbol identity and resolved frontend references. Source overload selection/binding remains upstream; backend ABI identity is not a substitute.

This split is a proposal, not accepted authority. It requires a consistent cross-reference in 0094 §17, 0095 §§5/18, 0089 call representation, and 0084 identity rules.

### 18.5 P1-01 interaction rules and conformance cases

The minimum contract should require the following:

1. Every parameter/result Type reference in a logical signature resolves to a valid IR Type ID in the same declared type identity domain and compatible snapshot.
2. A direct call references one resolved function declaration and one logical signature; callee declaration identity and signature compatibility are independently checked.
3. Argument count/order and each argument Type ID are checked against the logical signature before ABI lowering.
4. The call result Type ID agrees with the signature result/no-result contract.
5. Equal signatures do not imply equal function declaration identity; same symbol text does not prove signature compatibility.
6. A function Type ID, if present, follows the one selected TYPE-022 ↔ ABI-001 identity rule; no duplicate canonicalization algorithms are permitted.
7. ABI-lowered signature identity is derived from LogicalSignatureId plus an explicit target ABI/profile/version and relevant layout dependencies. It cannot replace or mutate LogicalSignatureId.
8. Changing a parameter/result Type ID, signature attribute, source/profile revision, type-system revision, or target ABI profile invalidates every dependent signature/call/ABI cache according to the agreed dependency graph.
9. Unsupported, foreign-domain, stale, ErrorType-derived or unresolved Type references fail before physical call emission.
10. No source parameter names, source aliases, LLVM carrier types, register classes or stack locations may silently participate in logical signature equality unless an owning normative contract explicitly requires it.

Required negative fixtures include foreign/stale Type IDs, unknown primitive IDs, argument arity/type mismatch, result mismatch, declaration/signature mismatch, duplicate declarations with equal signatures, and target-profile mismatch. Positive fixtures must wait for GA-05/AUTH-01 and the relevant TYPE/ABI decisions to close.

### 18.6 Critical dependency order

The minimum safe order is:

1. **GA-05 / AUTH-01:** authenticate source type authority and approve exact source Type identity, admitted Int64 semantics, aliases and value domain.
2. **TYPE-001 + TYPE-003:** define the IR Type identity/schema and exact admitted primitive target inventory.
3. **TYPE-005:** define only the required signed-value preservation contract; explicitly exclude arithmetic/conversions not admitted by P1-01.
4. **TYPE-006 + TYPE-007:** close equality/canonicalization for the admitted primitive set without erasing source identity.
5. **TYPE-022 + ABI-001/002:** agree the function-type/logical-signature relationship and single signature identity rule.
6. **IR-013 + ABI-006:** bind direct-call declaration, signature, ordered arguments and result.
7. **ABI-003/004/005/007/008/024:** bind the logical signature to the selected Windows x86-64 ABI profile and physical parameter/result classification before physical call emission.
8. **TYPE-028/029/030 and ABI conformance IDs:** prove metadata preservation, verifier separation and reproducible positive/negative outcomes.

Steps 1–5 are prerequisites for freezing the typed direct-call contract. Physical call emission remains blocked until step 7. Smart Passing is a separate conditional boundary; ABI classification is mandatory regardless of PPP selection.

### 18.7 Disposition

- TYPE-001/003/005/006/007/022: **Open**.
- ABI-001/002: **Open**.
- ICP-1 Option A: **Accepted direction only**; no detailed type/signature semantics inferred.
- AUTH-01 and detailed GA-05: **Open / blocking**.
- Gate A and Gate B: **Open**.
- No normative specification was edited by this audit.
- No frontend producer, function-type constructor, signature interner, IR call builder, verifier, ABI classifier or physical call emitter is authorized by this audit.

This audit supplements §§17–17.2. It does not supersede the owning decision tables or the Gate B Dependency Register.


## 19. End-to-end direct-call identity chain audit: CYR-DOC-0084 → 0088 → 0089 → 0094 → 0095

**Scope:** bounded primary-text review of CYR-DOC-0084 §§3–4, 8–9, 18; CYR-DOC-0088 §§4–7, 9–11, 14; CYR-DOC-0089 §§3–6, 12–16; CYR-DOC-0094 §§3–8, 20; CYR-DOC-0095 §§3–6, 9–11, 23; and Gate B Dependency Register §§3–5. This audit traces direct calls only. Indirect calls, overload selection, cross-module linking, FFI and stable external ABI remain outside the positive P1-01 slice unless Gate A admits them.

### 19.1 End-to-end chain and current ownership

| Stage | Identity / fact | Current or proposed authority | Existing contract | Missing closure |
|---|---|---|---|---|
| Source declaration | Source declaration identity and resolved binding | CYR-DOC-0084 representation; source name/module rules elsewhere | Successful resolution yields Symbol ID; shadowed declarations differ; cross-module context is carried. | TAST-004 leaves allocation, module qualification and cross-session scope Open. Source binding authority and source declaration identity schema need explicit reference. |
| Frontend callable | Typed resolved callee and source signature facts | Source semantic authorities + CYR-DOC-0084 representation | Typed node may carry resolved callee/trait/overload candidate and Type reference; errors remain explicit. | Exact callable-reference type, selected-candidate identity and source-to-logical-signature handoff are not specified. |
| Lowering handoff | Accepted snapshot-bound declaration/type/effect facts | CYR-DOC-0088; VLU proposal remains conditional | Lowering must consume resolved semantic facts and reject missing/stale facts. | No approved lowering-unit API or stable mapping from frontend Symbol ID to IR Function ID. |
| IR function declaration | Function entity in one IR module | CYR-DOC-0089 | Function is a typed callable IR entity; Function ID is an IR identity domain. | No normative link to source Symbol ID, module linkage identity or LogicalSignatureId; allocation/scope/persistence Open. |
| Logical IR types | Parameter/result Type IDs | CYR-DOC-0094 | IR Type IDs are distinct from source Symbol and SSA Value IDs; function type category exists. | TYPE-001/003/005/006/007 and canonical source-to-IR mapping remain Open. |
| Logical callable signature | Ordered parameter Type IDs, result/no-result and attributes | CYR-DOC-0095 | Signature record's conceptual fields are listed; exact schema Open. | ABI-001/002 leave signature identity scope, equality and canonicalization Open. |
| IR call operation | Callee reference, operands, result | CYR-DOC-0089 with ABI-006 in 0095 | Call operation belongs to 0089; 0095 requires resolvable direct callee and compatible logical signature. | IR-013/ABI-006 do not yet define the exact pair of declaration identity and signature reference, nor all verifier consistency checks. |
| Physical ABI lowering | ABI-lowered signature and physical argument/result plan | CYR-DOC-0095 | Target/profile identity, physical classification and caller/callee agreement are required. | ABI-003…008/024 remain Open; ABI lowering must not mutate logical signature or source identity. |

### 19.2 Identity domains — required non-equivalence

The following domains must remain distinct:

1. **Source Symbol ID** — identifies a source declaration/binding in its source/module/session scope.
2. **IR Function ID** — identifies a function entity in one IR module/compilation identity domain.
3. **IR Type ID** — identifies a target-independent logical IR type.
4. **LogicalSignatureId** — identifies the logical callable contract.
5. **SSA Value ID** — identifies one value definition, including a call result where applicable.
6. **ABI-lowered signature/plan identity** — identifies a physical call contract derived under an explicit target ABI/profile/version.
7. **Backend symbol/linkage identity** — identifies the emitted/linkable entity under the linker/mangling contract; it is not the logical signature.

No equality or one-to-one mapping between these domains is implied. A source declaration may lower to an IR Function, and an IR Function must reference a validated logical signature, but the handles are not interchangeable. Two declarations may share one signature; this does not merge declaration identity. Two IR functions may have the same logical signature but distinct Function IDs. A call result SSA Value ID is not a signature or function identity.

### 19.3 Minimum direct-call invariant

For an admitted direct call, the verifier/lowering boundary must establish all of the following before physical call emission:

- The callee reference resolves to exactly one IR Function in the active IR module and compilation snapshot.
- The IR Function has exactly one valid LogicalSignatureId (or the explicitly selected canonical function-type reference model).
- The referenced signature exists in the same declared type/signature identity context and is valid for the active type-system/profile revisions.
- Every parameter Type ID and result Type ID resolves to a valid CYR-DOC-0094 IR Type.
- The call operand count and order match the signature's ordered parameters.
- Every operand's IR Type ID is compatible under the approved TYPE equality/compatibility relation; representation coincidence is not sufficient.
- The call result shape/type agrees with the signature's result/no-result contract.
- The source Symbol ID → IR Function ID provenance/binding edge is explicit where required for diagnostics, debugging and semantic traceability; it cannot be reconstructed by symbol spelling.
- The call's selected declaration and signature are not re-resolved by ABI lowering; overload/trait resolution is complete upstream.
- The ABI-lowered signature is derived from the validated LogicalSignatureId plus explicit target ABI/profile/version and required layout dependencies.
- Caller and callee use compatible ABI-lowered contracts. ABI classification may introduce physical components but cannot rewrite logical parameter/result identity.
- All source, type, signature, call, ABI and snapshot dependencies are current. A stale or foreign-domain reference rejects the call before emission.

### 19.4 Ownership split for owner review

- **CYR-DOC-0084:** source declaration/Symbol reference representation, selected-callee semantic fact representation, provenance and frontend snapshot linkage. It does not own source name resolution rules, logical IR Type semantics, IR Function identity or ABI.
- **CYR-DOC-0088:** explicit source-to-IR declaration binding/provenance handoff and validation of source semantic facts/revision dependencies. It must not infer the IR Function by symbol spelling.
- **CYR-DOC-0089:** IR Module/Function/SSA/Call entity identity and structural call operand/result shape. It must reference, not redefine, Type and logical signature authorities.
- **CYR-DOC-0094:** logical IR Type identity/equality and function-type constructor, subject to reconciliation with ABI-001/002.
- **CYR-DOC-0095:** LogicalSignatureId/schema, call-site compatibility relation, ABI-lowered signature identity and physical classification.
- **CYR-DOC-0096/backend/linkage authority:** emitted symbol/linkage identity and machine-code mapping; must consume validated IR/ABI contracts without becoming a source or logical-signature authority.

This split is proposed for owner review. It does not override existing decision tables or assign Accepted status.

### 19.5 Decision-ID closure map and exact gaps

| Decision | Required direct-call closure contribution | Present gap |
|---|---|---|
| TAST-004 | Source Symbol identity scope and typed references | Allocation/module/session identity Open |
| TAST-005 | Frontend reference to canonical logical IR Type IDs | Canonical Type ID authority and source mapping Open |
| TAST-007 | Explicit unresolved/ErrorType/ErrorNode state | Error-state schema and rejection lifecycle Open |
| TAST-018 | Typed cross-domain references and snapshot ownership | Exact cross-reference schema Open |
| LOWER-002, LOWER-009, LOWER-014/015/016 as applicable | Validate type mapping and call/return handoff; preserve declaration binding, source provenance and fact freshness | Mapping consumer, declaration-binding edge and conformance/invalidation evidence need explicit contract; LOWER-001 only determines lowering-unit granularity |
| TYPE-001/003/005/006/007 | Valid Type IDs, admitted inventory, value contract, equality/canonicalization | All remain Open; GA-05/AUTH-01 block positive fixtures |
| TYPE-022 | Function-type constructor/reference relationship | Must select relation to LogicalSignatureId |
| IR-001/002 | Module/function/value identity and SSA definitions | Function ID linkage to source declaration/signature not specified |
| IR-005/006/009/012/013 | Call/return operations, effects, verifier, provenance and direct callee | Exact direct-call reference tuple and full mismatch verifier obligations Open |
| ABI-001/002/006 | Logical signature, identity and direct call association | Schema, scope, canonicalization and declaration/signature compatibility Open |
| ABI-003/004/005/007/008/024 | Target ABI identity, parameter/result classification and pipeline phase | Physical profile/classification/phase tests Open |
| ABI-033 | Symbol-level ABI identity interaction with mangling/linker | Not needed to prove an in-memory direct call, but required before stable external/linkage contract |

The Gate B register's current labels are relevance classification, not closure evidence. Each item remains Open until its owner specification provides normative wording and passing conformance evidence.

### 19.6 Required negative conformance fixtures

At minimum, the eventual direct-call verifier must reject:

1. Source Symbol ID from another compilation/module identity domain.
2. IR Function ID from another module or stale snapshot.
3. A function with no signature or conflicting/multiple signature references.
4. A signature with missing, foreign, stale or invalid parameter/result Type IDs.
5. A call whose callee Function ID and declared signature reference disagree.
6. Wrong argument count, order or Type compatibility.
7. A result-producing call for a no-result signature, or a missing/wrong result for a value-returning signature.
8. An ErrorType/unresolved source fact that reached ordinary IR call construction.
9. A call whose declaration/signature binding was recomputed from symbol spelling or changed during ABI lowering.
10. ABI-lowered signature generated for a different target/profile/version or stale layout dependency.
11. A caller/callee ABI mismatch.
12. Reuse of a stale cached call/signature/ABI plan after a dependency changed.

Positive fixtures remain blocked until GA-05/AUTH-01, TYPE-001/003/005/006/007/022, ABI-001/002/006 and the required IR decisions are normatively closed.

### 19.7 Disposition and next closure sequence

- Direct-call identity chain is **mapped at architecture level but not contract-closed**.
- TAST-004/005/007/018, LOWER handoff, TYPE-001/003/005/006/007/022, IR-001/002/005/006/009/012/013, ABI-001/002/006 and ABI-003/004/005/007/008/024 remain Open.
- GA-05 detailed contract and AUTH-01 remain Open / blocking.
- No normative specification was edited; no identity schema, function type, signature interner, IR call builder/verifier or ABI lowering API is authorized.
- Next work should reconcile the precise declaration-to-function binding owner and TYPE-022 ↔ ABI-001/002 identity rule, then produce a clause-level redline for the direct-call tuple. Physical ABI profile work follows only after logical call identity is closed.

This audit supplements §§17–18 and does not supersede any owning specification or the Gate B Dependency Register.


## 20. Clause-level direct-call identity redline proposal

This section turns §19 findings into a minimal P1-01 owner-review proposal. It is not normative text and does not close IR-013, ABI-006, TYPE-022, ABI-001/002 or TAST-004/018. The proposed design deliberately excludes indirect calls, overload resolution, cross-module linking, function pointers, FFI and stable external symbol identity.

### 20.1 Recommended minimal identity model

For the bounded direct-call slice, use the following non-interchangeable chain:

SourceSymbolId → IR FunctionId → LogicalSignatureId → ABI-LoweredSignatureId

The chain is provenance/binding plus typed references, not ID aliasing:

- **SourceSymbolId** remains the frontend/source declaration identity.
- **IR FunctionId** is newly allocated in the destination IR module and identifies the IR function entity.
- **LogicalSignatureId** identifies the canonical logical parameter/result contract, independent of any one function declaration.
- **ABI-LoweredSignatureId** identifies the physical call contract derived under one explicit target ABI/profile/version and required layout dependencies.
- **SSA ValueId** identifies each call operand/result value and is never a function/signature identity.

Recommended minimal P1-01 relation: each IR Function has exactly one LogicalSignatureId; multiple IR Functions may reference the same logical signature. This avoids conflating declaration identity with signature equivalence.

### 20.2 Proposed clause for CYR-DOC-0084 — resolved callable reference

**Target:** §§8–9, TAST-004 and TAST-018.

> A successfully resolved direct callable reference must identify exactly one source declaration through a typed Symbol reference in its owning module/session/snapshot identity domain. The reference must preserve the selected declaration identity independently of identifier spelling and independently of the callable's logical signature. An unresolved, ambiguous, stale or foreign-domain callable reference remains an explicit error and must not be lowered as a valid callee. The frontend representation may carry a reference to the source semantic signature facts and provenance, but it does not allocate an IR FunctionId or define LogicalSignatureId.

**TAST-004 closure evidence:** shadowed declarations with identical spelling have distinct Symbol IDs; foreign module/session/snapshot handles reject; declaration identity survives resolution and lowering provenance; no spelling-based re-resolution.

**TAST-018 closure evidence:** references are typed by identity domain and carry the owning snapshot/context; SourceSymbolId cannot be passed where IR FunctionId, IR Type ID or LogicalSignatureId is expected.

### 20.3 Proposed clause for CYR-DOC-0088 — declaration binding during lowering

**Target:** §4 authority map; §§5, 6.2, 7.2, 9–11; LOWER-014/015/016 and LOWER-009 where call/return handoff is affected. LOWER-001 is only the lowering-unit granularity decision and is not the declaration-binding owner.

> For each admitted resolved direct callable declaration, lowering must consume the validated frontend Symbol reference and create or reference exactly one destination IR Function entity for that declaration within the active IR module. The resulting IR Function must retain an explicit provenance/binding edge to the source declaration identity and must reference the approved LogicalSignatureId derived from the validated source semantic signature facts. Lowering must not recover declaration identity from source spelling, must not merge distinct declarations because their signatures are equal, and must reject missing, ambiguous, stale or foreign-domain binding facts. The binding edge and signature reference must be published atomically with the lowered function entity.

The source-to-IR declaration binding is a lowering/provenance operation, not a type mapping. It must not be hidden inside the source-to-IR Type table or delegated to ABI lowering.

**Closure evidence:** one-to-one binding for each admitted source declaration within the declared lowering scope; two distinct source declarations remain distinct IR Function IDs even when they share one LogicalSignatureId; repeated use of the same declaration resolves to the same IR Function within one lowering snapshot; stale or mismatched snapshots reject; provenance is queryable without spelling-based lookup.

### 20.4 Proposed clause for CYR-DOC-0089 — IR Function and direct-call operation

**Target:** §§3–5, §12 call model, IR-001/002/005/009/012/013.

> An IR Function entity has one unique FunctionId within its owning IR module identity domain, one validated LogicalSignatureId, and zero or one source-declaration provenance reference as permitted by the lowering/linkage context. FunctionId identifies the IR function entity; it is not a SymbolId, TypeId, LogicalSignatureId, SSA ValueId or backend symbol. A direct-call operation references one IR FunctionId and an ordered sequence of SSA operand references; its result definition, if any, is determined by the referenced function's logical signature. The call operation does not repeat or independently redefine the callee signature. The verifier resolves the FunctionId, obtains its single LogicalSignatureId and checks operand/result conformance against that signature before ABI lowering.

The source-declaration provenance reference is not mandatory for compiler/runtime-generated functions without a source declaration; such functions must carry an explicit synthetic/compiler origin.

**Minimal direct-call tuple:** (callee FunctionId, ordered argument SSA ValueIds, optional result SSA ValueId, call-effect/termination facts owned by the relevant semantic contract). The signature is obtained from the referenced Function entity; no independent call-site signature ID is introduced in the minimal slice.

**IR-013 closure evidence:** valid same-module callee; exactly one signature; operand count/order/type match; result/no-result matches; declaration provenance is valid where required; call effects/termination are explicit; stale or foreign FunctionId rejects.

### 20.5 Proposed clause for CYR-DOC-0094 — function type constructor

**Target:** §5.2–5.3, §6, TYPE-022.

Recommended minimal relation for owner review:

> A Function IR Type is a target-independent type constructor whose payload references one canonical LogicalSignatureId defined by CYR-DOC-0095. It does not duplicate the ordered parameter/result schema. The Function TypeId remains an IR Type identity governed by CYR-DOC-0094; the referenced LogicalSignatureId remains a callable-contract identity governed by CYR-DOC-0095. Equality/canonicalization of Function IR Types must follow an explicit rule over the referenced LogicalSignatureId and any additional function-type qualifiers admitted by the type authority. It must not collapse distinct source declarations or FunctionIds.

This is the recommended model, not an accepted decision. If the owners prefer a structurally embedded signature instead, they must define one canonicalization authority and forbid a second competing LogicalSignatureId representation. P1-01 must not carry both independently canonicalized forms.

**TYPE-022 closure evidence:** a function TypeId resolves to exactly one valid LogicalSignatureId; parameter/result Type IDs resolve through 0094; no recursive identity ambiguity; equality/canonicalization follows ABI-002 identity rules; changing the signature invalidates the dependent Function TypeId/cache.

### 20.6 Proposed clause for CYR-DOC-0095 — logical signature and ABI derivation

**Target:** §§3–6, §§9–10, ABI-001/002/006 and ABI-024.

> A LogicalSignatureId identifies a canonical logical callable contract consisting of the ordered parameter IR TypeIds, result/no-result representation, and only those signature-level attributes/effects whose semantic owners have approved them. Its identity is independent of SourceSymbolId, IR FunctionId, function spelling, SSA ValueIds, Function TypeId, backend symbol and ABI-lowered signature identity. Multiple IR Function entities may reference one LogicalSignatureId. A logical signature must be validated before any target ABI lowering.

> ABI lowering derives an ABI-lowered signature identity from the LogicalSignatureId plus the fully identified target ABI/profile/version, relevant layout environment and target features. The derived identity must not mutate or replace LogicalSignatureId. Caller and callee must agree on compatible derived ABI contracts; mismatch is a hard validation failure.

For the minimal direct-call slice, ABI-006 should reference the IR FunctionId and obtain the signature through that function entity. ABI-006 must not invent a second callee identity or a separate call-site signature identity. If the ABI layer stores a redundant signature reference for caching/diagnostics, it must be validated equal to the function's LogicalSignatureId and invalidated with the same dependencies.

**ABI-001/002/006/024 closure evidence:** signature schema and equality tests; same signature/different functions; one function/one signature; direct call resolves the function; ABI lowering preserves logical signature identity; profile/version mismatch rejects; phase-order test proves logical IR verification precedes ABI lowering.

### 20.7 Cross-document dependency and invalidation contract

A change to any of the following must invalidate all dependent records downstream:

- source declaration identity, selected binding or module context;
- source semantic parameter/result Type facts or source profile revision;
- canonical SourceType → IR Type mapping revision;
- IR Type identity/equality/canonicalization revision;
- ordered parameter/result Type IDs or signature-level semantic attributes;
- LogicalSignatureId canonicalization/schema revision;
- IR Function-to-signature binding;
- call operands/result shape/effect/termination facts;
- target ABI/profile/version, target features or layout environment;
- ABI-lowered signature and physical classification result.

The invalidation contract must be integrated with frontend snapshot ownership (0085/0086), lowering handoff (0088), IR verification/optimization (0089/0092) and ABI cache ownership (0095). A stable numeric ID alone is not proof that its referenced semantic fact is current.

### 20.8 Decision disposition

| Decision | Redline target | Status |
|---|---|---|
| TAST-004/018 | Typed source declaration references and identity-domain separation | Open |
| LOWER-014/015/016 and LOWER-009 as applicable | SourceSymbolId → IR FunctionId binding/provenance, call/return handoff and conformance | Open; LOWER-001 remains only lowering-unit granularity |
| TYPE-022 | Function TypeId → LogicalSignatureId relation | Open |
| IR-001/002/005/009/012/013 | Function identity, direct-call tuple and verifier | Open |
| ABI-001/002/006/024 | LogicalSignatureId schema/identity, direct-call association and phase order | Open |
| ABI-003/004/005/007/008 | Physical ABI profile/classification | Open; subsequent phase |
| ABI-033 | Backend symbol/linkage identity | Deferred for in-memory P1-01; required before stable external/linkage contract |

**Disposition:** owner-review redline only. No normative specification was edited. No function identity schema, signature interner, IR call builder/verifier or ABI lowering implementation is authorized. GA-05 detailed contract and AUTH-01 remain blocking; Gate A/B remain Open.


### 20.9 Correction after CYR-DOC-0088 primary-text review

A targeted reread of CYR-DOC-0088 §14 found that the earlier §20.3 target label was too broad: **LOWER-001 is exclusively the lowering-unit granularity decision** (function/module/region scope). It does not own declaration-to-function binding. The declaration-binding proposal is therefore targeted to the existing semantic-preservation, call-lowering, provenance, validation and invalidation clauses (§§5, 6.2, 7.2, 9–11), with LOWER-014/015/016 and LOWER-009 as applicable. LOWER-002 remains exclusively the source-to-IR Type mapping decision. No new decision ID is invented, and no existing ID is closed. This correction supersedes the earlier LOWER-001 reference in §20.3.


### 20.10 Snapshot and frontend-pass authority cross-check

A targeted review of CYR-DOC-0085 §§3–4, 7–10, 13, 16–18 and CYR-DOC-0086 §§3–7, 9–12, 16, 18–19 confirms the intended authority split and narrows the redline's lifecycle wording:

- **CYR-DOC-0086** owns canonical compiler-context, compilation-session, snapshot, unit/project identity and compatibility. The direct-call binding record must reference its canonical session/snapshot identity; it must not invent a parallel CompilationSnapshotId domain. SESSION-001/002/007/008 and relevant dependency/cache decisions remain Open.
- **CYR-DOC-0085** owns frontend pass orchestration, semantic-fact producer/consumer dependencies, frontend fact validity and frontend invalidation coordination. Name/scope resolution remains the producer of resolved Symbol references; 0085 coordinates the pass/fact lifecycle but does not itself become the name-resolution authority. FRONT-005/008/009/010 and related decisions remain Open.
- **CYR-DOC-0084** owns the frontend representation of Symbol references and their typed identity-domain boundaries. It does not own the source name-resolution algorithm or IR Function allocation.
- **CYR-DOC-0088** consumes the resolved Symbol reference and compatible session/snapshot context, translates the selected declaration into the destination IR Function entity, and preserves the source-to-IR provenance/binding edge. It must not redo name lookup or manufacture a new source Symbol identity.
- **CYR-DOC-0089** owns the IR Function/call entities and structural verifier, while consuming the session/snapshot and frontend provenance references.
- **CYR-DOC-0086** owns the session/artifact publication boundary and prevention of partial successful outputs. The phrase "published atomically" in §20.3 means the IR Function, its signature reference and provenance must not become a partially valid successful lowering artifact; the concrete transaction/commit mechanism remains with the owning session/artifact lifecycle and lowering-unit contract, not an invented per-function transaction API.

This cross-check supports the proposed chain but does not close it. The canonical snapshot identity, frontend pass/fact lifecycle and artifact publication semantics all remain Draft / Proposed and their decision IDs remain Open.


## 21. Call-effect, termination, and result-transfer boundary closure review — 2026-12-23

**Scope:** bounded primary-text review of CYR-DOC-0089 §§9–12, 14–15, 17; CYR-DOC-0091 §§6, 11, 14–17; CYR-DOC-0092 §§10–11, 17–18; CYR-DOC-0095 §§5–8, 11, 16–17, 19, 21, 24; CYR-DOC-0074 §§5, 7, 9, 11–12, 15, 18; the P1-01 Call Graph/Effects/Termination Audit; the Result/Return Transfer Audit; the Semantic Fact Minimum Set Audit; and the Gate B Dependency Register. All v0.2 receiver specifications are Draft / Proposed, not approved normative authority. CYR-DOC-0026 and original source authorities remain Unverified.

### 21.1 Authority split confirmed

| Semantic/IR obligation | Owning authority / decision family | What current text establishes | Remaining closure |
|---|---|---|---|
| Source call effects, evaluation, divergence, panic/throw and source exits | Gate A GA-06/08/09/13; historical CYR-DOC-0026 remains Unverified | One-return syntax does not imply normal return; source control-flow meaning belongs to 0026 | Owner-approved source profile plus compiler-checkable rule or explicit IR representation |
| Direct-call target and call operands/result shape | CYR-DOC-0088/0089; IR-005/013; ABI-006 | Callee identity and ordered logical operands are separate from physical ABI lowering | Canonical call schema, identity, type/result verifier and conformance |
| Call effects and unknown-effect conservatism | CYR-DOC-0089 §11; IR-006; CYR-DOC-0092 §§10–11 | Missing effect annotation is not proof of purity; unknown effects are conservative | Exact effect vocabulary/lattice, summary inputs, composition and verifier ownership |
| CFG exits, divergence and exceptional/cleanup paths | CYR-DOC-0091; CFG-004/007/011/017/021; IR-004/017 | Normal return, unwind, abort, suspension and non-termination are distinct; exceptional/cleanup edges must not be encoded as normal branches | Edge/exit taxonomy, one-block applicability, exceptional/cleanup representation or a checked exclusion proof |
| ABI caller result extraction and callee result placement | CYR-DOC-0095; ABI-006/008/013/021/022/024 | Caller reconstructs the logical result; callee emits the logical result using the physical ABI form; exceptional behavior must be explicit | Exact ABI profile/classification, logical-to-physical mapping, paired caller/callee verifier and cleanup contract |
| Smart Passing strategy for logical parameter/result | CYR-DOC-0074; SP-007/010/013/014/020 and ABI-025 | PPP consumes already-established semantics/evidence and cannot create them | Exact strategy and validator scope; no implicit ABI-only fallback |
| Smart Passing on non-call transfer boundaries | CYR-DOC-0074 SP-031 | SP-031 expressly asks whether Smart Passing may optimize non-call transfer boundaries such as returns, aggregates and closure/task captures | Owner must decide whether any such boundary is in P1-01; it is not itself a call-effect or termination decision |

### 21.2 Correction: SP-031 must not absorb the entire call-result ABI boundary

A closer reading of CYR-DOC-0074 §18 gives SP-031 this exact scope: whether Smart Passing may optimize **non-call transfer boundaries** (returns, aggregates, closure/task captures). CYR-DOC-0074 §5 separately defines Return/result transfer as a semantic passing category; CYR-DOC-0095 §§8, 11 and 17 separately own ABI result classification, caller extraction and callee placement.

Therefore the earlier shorthand “SP-031 owns call-result extraction and function-return placement” is too broad if read as transferring all physical result work to Smart Passing. The contracts must distinguish:

1. **Logical call-result creation:** IR-005/0094/0089; a result-bearing call defines one SSA value of the callee's logical result type, and a no-result call defines none.
2. **Physical caller-side result extraction:** ABI-008/0095; the caller reconstructs the logical result from the target ABI's physical return form.
3. **Physical callee-side result placement:** ABI-008/0095; the callee emits the logical result using the same ABI contract.
4. **Logical source return/result semantics and ownership:** GA-05/GA-09 and the source type/control-flow authorities; this is not created by PPP.
5. **Optional Smart Passing optimization at a non-call return boundary:** SP-031; this is an additional strategy decision, not a substitute for ABI result classification or source return semantics.

The Result/Return Transfer Audit's options A/B/C remain useful as broad architecture alternatives, but their labels must not imply that SP-031 alone defines caller extraction. Under argument-only PPP, ABI lowering still owns physical call-result extraction and callee result placement. If Smart Passing is proposed for a non-call return transfer, SP-031 and the full PPP/validator/evidence contract must explicitly cover that operation. No SP-031 owner option has been selected.

### 21.3 One-block normal-return proof: necessary premises

A one-block function with one syntactic return is not sufficient evidence for normal return. A candidate proof for the bounded P1-01 profile would require all of the following premises to be approved and mechanically checked:

- admitted function bodies contain no loops, branches, hidden control transfers, or operations that can diverge;
- each function has only the explicitly admitted direct-call structure; no indirect, intrinsic, runtime, foreign, callback or unresolved call is silently treated as an ordinary source call;
- if recursion is excluded, the resolved module call graph is complete and every cycle (self or mutual) is rejected; forward declaration support does not waive this graph check;
- every leaf function and every transitive callee has a compiler-owned effect/exit summary proving the approved normal-return-only profile;
- each call target's effect/termination summary is current for the exact compilation snapshot and selected source profile;
- unknown, missing, stale or unsupported summaries fail closed; they are not interpreted as pure, non-throwing or terminating;
- the admitted operations themselves cannot panic, throw, unwind, cancel, allocate with cleanup obligations, or otherwise introduce an unrepresented exit/effect;
- no hidden ownership, Drop or cleanup obligation is introduced by parameter/result transfer or by a callee.

Under those premises, a finite acyclic call graph plus a restricted finite local body can support a profile-scoped normal-return argument. This is not a universal termination theorem for Cyrastra and does not prove that the premises are currently true. If any premise is not approved or cannot be proven, P1-01 must preserve the corresponding effect/CFG/ownership facts or reject the affected call/profile.

### 21.4 Exact Gate B decision coverage and remaining gaps

| Decision | Required P1-01 contribution | Current text coverage | Closure gap |
|---|---|---|---|
| IR-004 | Valid return/exit terminator; no fabricated normal return | 0089 distinguishes return and diverging termination | Exact terminator schema and source/CFG exit compatibility |
| IR-005 | Call operand/result schema and return operation shape | 0089 assigns call/return families to 0088/0095 | Exact operation shape, result/no-result relation and verifier |
| IR-006 | Declared/unknown effect representation and conservative composition | 0089 §11 states unknown is not pure | Effect lattice, summary contract and conformance |
| IR-013 | Direct-call reference and selected callee identity | 0089/0095 separate direct and indirect calls | Exact Function identity binding and same-snapshot validation |
| IR-017 | Exceptional control-flow representation | 0089 says exceptional/unwind terminators depend on runtime/CFG authority | P1-01 must either prove excluded or represent them |
| CFG-004 | Reachability edge-kind policy | 0091 distinguishes normal-only from exceptional/cleanup reachability | Selected one-block edge/exclusion policy |
| CFG-007 | Exit model for normal, exceptional, abort and divergence | 0091 states these are distinct | Approved exit model and verifier or bounded proof |
| CFG-011 | Cleanup/unwind edges and Drop integration | 0091 delegates source/runtime meaning and Drop to owners | No-cleanup proof or actual edge/Drop representation |
| CFG-017 | Verifier phase ownership and invalid-vs-unreachable outcomes | 0091 lists verifier requirements | Exact verifier handoff and negative fixtures |
| CFG-021 | Exceptional termination and non-returning call treatment | 0091 names this explicitly | Call-summary/exit classification and proof |
| ABI-006 | Direct call association to logical arguments/results | 0095 requires logical signature before ABI lowering | Concrete call reference/result contract and verifier |
| ABI-008 | Physical result classification | 0095 §8 separates logical result and physical return form | Selected target profile and classification algorithm |
| ABI-021/022 | Unwind/exception and panic/cancellation cleanup | 0095 §16 leaves runtime integration Open | Runtime/source authority and supported-profile exclusion or representation |
| ABI-024 | ABI lowering phase after logical validation | Register marks it required | Pipeline and phase-order conformance |
| SP-024 | Panic/unwind/abort cleanup requirements for supported runtime/target | 0074 marks Open | Runtime-specific policy; cannot be discharged by one-block form |
| SP-031 | Optional Smart Passing on non-call returns/aggregates/captures | 0074 explicitly defines non-call transfer scope | Owner choice; must remain separate from ABI caller result extraction |

### 21.5 Minimal conformance oracle after owner decisions

Positive cases must prove: a fully resolved direct call; ordered arguments matching the logical signature; a result-bearing call with exactly one matching SSA result; no-result calls with no SSA result; a valid return terminator; complete acyclic call graph when recursion is excluded; every reachable callee summary accepted under the exact snapshot/profile; and paired caller/callee ABI result classification.

Negative cases must reject: self-recursion and mutual recursion when excluded; unresolved or indirect calls outside the profile; unknown/stale effect summaries; a callee that may diverge, panic, throw, unwind, cancel or require cleanup when such behavior is excluded; a normal return fabricated after a non-returning/exceptional call; wrong/missing/extra call result; wrong return type; caller/callee ABI profile mismatch; and PPP claims outside its owner-approved operation scope.

These are future conformance requirements, not tests currently implemented or passing.

### 21.6 Disposition

- Gate A GA-06/07/08/09/13 remain Open/Proposed; ICP-1 acceptance does not decide call effects or termination.
- IR-004/005/006/013/017, CFG-004/007/011/017/021, ABI-006/008/021/022/024, SP-024 and SP-031 remain Open.
- SP-031 is narrowed to its stated non-call transfer-boundary question; it does not own the call-effect proof or the full physical ABI result boundary.
- The one-block normal-return proof is a candidate closure route only, conditional on owner-approved premises and compiler-owned evidence.
- No normative specification, owner decision, producer API, verifier implementation or source-to-object implementation is authorized.


## 22. Minimal compiler-owned proof contracts: ownership, scope and lifecycle — 2026-12-23

**Status:** Engineering decomposition / Proposed. This section does not approve a producer API, evidence schema, source semantic rule, pass ID, VLU design, or implementation.

**Primary-text basis:** CYR-DOC-0085 §§4, 6–10, 12–13, 16; CYR-DOC-0086 §§3–6, 9–12, 15–16; CYR-DOC-0087 §§4–10, 13–14; CYR-DOC-0088 §§4–8; CYR-DOC-0091 §§9–13, 16–17; CYR-DOC-0092 §§7–8, 11, 16–18; the P1-01 Semantic Fact Producer Matrix, Semantic Minimum Set Audit, Dependency Graph/Stage Barriers Proposal, Semantic Producer Closure Package, and Evidence Pipeline Authority Reconciliation Audit.

### 22.1 Governing ownership boundaries

The candidate proof set is not one global ledger and must not create a second owner for any existing domain:

| Concern | Owner | Permitted role of the proof contract |
|---|---|---|
| Source meaning of declarations, calls, evaluation, control flow, divergence and exits | Gate A and approved source authorities; CYR-DOC-0026 original remains Unverified | Define what must be established after the source rules are approved; do not invent the rules |
| Frontend fact production, dependency scheduling, freshness and invalidation | CYR-DOC-0085 plus the semantic producer that owns each fact | Coordinate source-level facts and barriers; do not become an alternative semantic authority |
| Snapshot/session/source/configuration identity and compatibility | CYR-DOC-0086 | Reference its canonical identities and compatibility decision; do not introduce a parallel Snapshot ID |
| Conformance oracle and regression evidence | CYR-DOC-0087 | Test producer outputs and rejection behavior against owner contracts; fixtures do not create semantics |
| Lowering handoff and per-fact preservation | CYR-DOC-0088 | Require valid source facts and record their preserve/recompute/invalidate disposition; do not re-resolve or manufacture them |
| Logical IR CFG, IR analysis lifecycle and post-IR invalidation | CYR-DOC-0089/0091/0092 and their owning contracts | Verify the lowered representation and post-IR analyses; do not retroactively replace source-level control-flow facts |
| Place, ownership, borrow, initialization, Move and Drop meaning | CYR-DOC-0027 / CYR-DOC-0083 and applicable source authorities | Produce actual facts or an expressly approved typed non-applicability proof; no inference from syntax alone |
| Logical call-result and physical ABI result transfer | CYR-DOC-0089/0094 and CYR-DOC-0095; SP-031 only for its separately scoped non-call transfer question | Preserve distinct logical result, ABI extraction/placement and optional non-call Smart Passing responsibilities |

The P1-01 call/effect proofs are **frontend/source facts before lowering**. CYR-DOC-0091 is the owner of the IR CFG model after logical IR exists; it is not, by itself, the producer of the source CFG needed to decide whether source lowering is valid.

### 22.2 Candidate minimum contract set

The following six names are proposed typed contract families, not approved public C++ types or serialized record names. Implementations may fuse producers; the authority, completeness, scope and validator responsibilities must remain explicit.

| Candidate contract | Producer / authority boundary | Subject and scope | Required dependencies | Fail-closed outcome |
|---|---|---|---|---|
| **SnapshotCompatibility** | CYR-DOC-0086 session/snapshot coordinator; validation is not a semantic producer | All inputs and facts consumed by one compilation/VLU/lowering operation | Canonical Snapshot ID, source revisions, project/unit, dependency graph revision, compiler/language/profile/configuration/target identities and referenced artifact snapshot identities | Reject mixed, unknown, stale, incompatible or incomplete snapshot/dependency closure |
| **CallGraphCompleteness** | Frontend call/declaration analysis under CYR-DOC-0003/0026 source rules; orchestration/invalidation by CYR-DOC-0085 | Whole approved module/unit graph, all admitted declarations and every call site in scope | Complete declaration inventory, scope/visibility rules, resolved Symbol/declaration identities, approved call syntax and external/intrinsic boundary policy | Reject unresolved, ambiguous, unsupported, omitted or stale call edges; unknown external/indirect calls cannot be silently treated as leaves |
| **CallGraphAcyclicity** | Graph analysis over the complete resolved call graph; source policy is Gate A GA-08 | Exact module graph revision and snapshot | CallGraphCompleteness, declaration/call identities, approved recursion policy | Required only if the owner selects recursion prohibition; reject self or mutual cycles. If recursion is permitted, this proof is inapplicable and an explicit fixed-point/effect-summary protocol is required instead |
| **CallEffectSummary** | Source operation/call effect analysis under approved source effect/control-flow authority; orchestration by CYR-DOC-0085 | Per function and call site, including transitive callee dependencies | Resolved call graph, admitted operation set, source CFG/control-flow facts, callee summaries, external/intrinsic contracts and approved runtime behavior | Unknown/missing/stale/unsupported effect or exit facts remain Unknown and block a profile that requires a positive guarantee |
| **NormalReturnProof** | Derived frontend proof validator over source body/CFG and effect summaries; it is not a syntax counter | Exact function plus transitive reachable callee closure under one profile and snapshot | Approved body/control-flow envelope, complete call graph, recursion policy, local-operation guarantees, current CallEffectSummary for every reachable callee | Reject if any path may diverge, throw, panic, unwind, cancel, abort or require unrepresented cleanup; one syntactic return is not sufficient |
| **CleanupNonApplicabilityProof** | Producer must be selected by the owner-approved source/ownership contract; likely coordination across CYR-DOC-0027/0083 and runtime cleanup authority | Exact admitted SourceType IDs, operations, parameter/result transfer boundaries, calls and profile version | Closed GA-05 type/value/address-observability rules, ownership/Drop applicability rules, Place/ownership facts or an approved exclusion rule, call/return effects and runtime cleanup contract | Unknown unless every covered type/operation and transitive call boundary is accounted for; no inference from scalar spelling, absence of reference syntax, or absence of a Drop declaration |

**ExceptionalExitClassification is a required output dimension of CallEffectSummary / NormalReturnProof, not a seventh independent semantic authority.** Its source-level categories and meaning must be approved by Gate A / CYR-DOC-0026 and applicable runtime/async authorities. The later IR encoding is separately governed by CYR-DOC-0089/0091/0095. Do not equate source exit classification with a particular CFG edge or terminator before those contracts are reconciled.

**PlaceNonApplicability is not CleanupNonApplicability.** A proof that a source operation does not require a Place/borrow analysis does not prove that no Drop, panic, unwind, cancellation or other cleanup obligation exists. Both proof routes remain unavailable until their source/type/ownership authorities are closed.

### 22.3 Typed result requirements without a premature universal schema

Each contract family must eventually define its own typed result payload and validator. At minimum, the contract must expose:

- contract kind and schema/version;
- authoritative producer identity and implementation version;
- exact subject identity and scope (call site, function, module, type/operation set or compilation);
- canonical Snapshot ID and relevant source/artifact/graph revision references from CYR-DOC-0086;
- prerequisite result references and the transitive dependency closure;
- provenance and the source/rule/profile version used;
- a result state distinguishing at least proven/valid, rejected/invalid, unknown/unavailable, stale, and producer/validator failure where applicable;
- deterministic completeness rules, invalidation triggers and consumer validation obligations.

This is a checklist for category-specific contracts, not an endorsement of the generic EvidenceRecord as a frozen schema. A VLU acceptance verdict is not a semantic producer result. Absence of a record is not NotApplicable. A consumer's successful structural check is not permission to upgrade Unknown into a positive proof.

### 22.4 Lifecycle and handoff

The candidate lifecycle is constrained by existing owners:

1. CYR-DOC-0086 binds one canonical source/configuration/target snapshot and session context.
2. CYR-DOC-0085 schedules frontend producers and coordinates fact freshness/invalidation; semantic producers compute only facts owned by their approved source/type/ownership authority.
3. CallGraphCompleteness precedes any acyclicity or transitive effect/termination conclusion. If recursion is allowed, the source contract must specify an explicit iterative/fixed-point protocol, convergence and failure behavior before summaries can be accepted.
4. CallEffectSummary and NormalReturnProof consume source-level control-flow and resolved call facts. The proof must be bound to the exact module graph and snapshot, not only to one function's syntax node.
5. CleanupNonApplicabilityProof remains Unknown until the owner selects an approved producer and closes the relevant type/ownership/runtime rules.
6. A VLU validator, if approved, validates completeness and compatibility of the entire required dependency closure. It does not create semantic facts.
7. CYR-DOC-0088 accepts only valid lowering inputs and records per-fact preservation/recomputation/invalidation. It must not recreate missing source facts.
8. After logical IR exists, CYR-DOC-0091/0092 own IR CFG and post-IR analysis validity/invalidation. A source proof can be consumed only through an explicit, verified mapping to the IR revision; it is not automatically an IR analysis result.

No second session/snapshot identity, frontend manager, IR manager, or generic cross-domain semantic authority is introduced.

### 22.5 Invalidation matrix

| Changed premise | Minimum affected contracts/results |
|---|---|
| Source bytes, source-unit set, language edition, approved source profile or relevant compiler rules | SnapshotCompatibility and every source-derived fact/proof in the affected dependency closure |
| Declaration set, scope, visibility, import/interface or selected callee | CallGraphCompleteness; then Acyclicity (if applicable), CallEffectSummary, NormalReturnProof, VLU and dependent lowering |
| Call argument/operation form or admitted intrinsic/external target contract | CallGraphCompleteness where target/edge changes; CallEffectSummary; NormalReturnProof; dependent VLU/lowering |
| Body operation, evaluation order, source CFG, return or exit semantics | CallEffectSummary and NormalReturnProof; relevant ownership/cleanup facts; VLU |
| Recursion policy or call graph revision | Acyclicity applicability/result and all transitive summaries/proofs that depend on the graph |
| Source Type identity, parameter/result transfer or address observability | CleanupNonApplicabilityProof and Place/ownership applicability; typing, call/result transfer, VLU and dependent ABI/PPP evidence |
| Runtime panic/unwind/cancellation/cleanup contract | CallEffectSummary, exceptional-exit classification, NormalReturnProof and CleanupNonApplicabilityProof |
| Lowered IR instructions, terminators, CFG edges or IR revision | CYR-DOC-0091/0092 IR analyses and any explicitly mapped IR evidence; source facts are not silently rewritten |
| Target ABI/layout/toolchain context | Target-dependent ABI/PPP classification and snapshot compatibility; source-only call graph facts need not be recomputed unless their declared dependencies include the changed input |

Default disposition is invalidation or recomputation. Preservation requires the relevant owning contract's proof; a stable Symbol ID, Node ID, Function ID or unchanged syntax span alone is insufficient.

### 22.6 Minimum conformance oracle

Future CYR-DOC-0087 fixtures should include:

- compatible and incompatible snapshot/dependency sets, including two sessions with same paths but different source revisions;
- complete direct-call graph versus unresolved, omitted, indirect, external or stale call edges;
- acyclic graph, self-cycle and mutual cycle when recursion is excluded;
- recursion-permitted configuration rejected from using an acyclicity result as if recursion were forbidden;
- known pure/normal-return facts only where the approved source authority defines them, plus Unknown/stale/missing callee summaries;
- one syntactic return whose callee diverges or has an exceptional/cleanup exit, proving that syntax alone cannot yield NormalReturnProof;
- source-level exceptional exit classification separated from its later IR CFG encoding;
- Place non-applicability without cleanup non-applicability, and the converse, to ensure the proofs are not conflated;
- mutation of a callee, declaration, source profile, runtime cleanup contract or snapshot invalidating every dependent proof;
- VLU rejection of missing, unknown, stale, conflicting or cross-snapshot evidence and lowering rejection of invalid handoff.

These are proposed oracle obligations, not implemented tests or passing results.

### 22.7 Unresolved closure gates and disposition

- AUTH-01 remains unresolved; no Path A/Path B is inferred.
- GA-05 remains blocking; the accepted ICP-1 direction does not close source Type identity, address observability, exact parameter/result transfer or ownership applicability.
- GA-06/07/08/09/13 remain Open/Proposed; call syntax, declaration visibility, recursion, body/return and effect/control-flow policy are not selected.
- CYR-DOC-0026 original authority remains Unverified; its v0.2 replacement status and source provenance must not be overstated.
- FRONT-001…025 and SESSION-001…028 remain Open. The exact pass descriptors, fact query schema, invalidation protocol, snapshot identity encoding and cache reuse policy are not closed.
- FPC-001…025 remain Open; CYR-DOC-0087 does not yet provide an approved fixture manifest or conformance exit criteria.
- LOWER-001… and VLU-OD decisions remain Open; no lowering-ready schema or VLU capability is approved.
- CFG-004/007/011/017/021, IR-004/005/006/013/017, ABI-006/008/021/022/024 and SP-024/031 remain Open where applicable.

**Disposition:** This decomposition is ready for owner/specification review as a bounded engineering proposal. It is not ready for C++ interfaces or implementation. No decision is closed and no compiler progress percentage changes.


## 23. ICP-1 Place/ownership applicability and cleanup proof scope — 2026-12-23

The focused Place/Ownership Non-Applicability Audit §14 now evaluates the actual GA-05 bounded Int64 candidate rather than treating scalar representation as a proof. The candidate excludes locals, aggregates, projections, pointer/reference/address operations, conversions and most operators; however GA-05 remains Open and parameter binding mutability, storage identity/address observability, implicit borrowing, Copy/Move observability and external-call boundaries are not all closed.

The resulting distinction is:

- **Potentially profile-excludable after owner approval and compiler-enforced membership:** aggregate projections, dynamic-index overlap, general borrow/NLL, partial moves, user-defined Drop, async borrow/Pin, unsafe/raw-pointer and FFI ownership machinery.
- **Still required or unresolved:** source declaration identity/provenance, exact canonical Type identity, parameter binding semantics, call/result transfer, call escape/retention policy, closed direct-call resolution and independent validation.
- **Not proven by a no-Drop premise:** normal return, absence of panic/unwind/abort/cancellation, absence of runtime cleanup, or omission of exceptional CFG/IR behavior.

The candidate CleanupNonApplicabilityProof is too broad unless its scope is narrowed to **source ownership/Drop cleanup non-applicability**. Exceptional/runtime exit behavior remains a separate CallEffectSummary / NormalReturnProof and runtime/IR responsibility. A more precise candidate name is OwnershipCleanupNonApplicabilityProof; this is a naming/scope recommendation only, not an approved API.

CYR-DOC-0027 v0.1 remains Unverified; CYR-DOC-0083 v0.2 remains a new Draft/Proposed edition with PLACE decisions Open. The audit does not establish a Place-free source language, close any PLACE item, select owner Option A, or authorize implementation.


## 11. Path B status reconciliation — 2026-12-24

The earlier AUTH-01 paragraph in §3 and later statements that Path A/Path B remains unselected are historical snapshots. The owner selected Path B on 2026-12-24; CYR-SPEC-P1-01 v0.1.0 is the new bounded authority track. Historical source originals remain Unverified and are not recovered. The substantive Gate B blockers in this audit remain: detailed GA-05 clauses, GA-06/07/08/09/13 source decisions, call/effect/termination semantics, Place/ownership proof, ABI and Smart Passing decisions, and verifier/conformance evidence. Path B alone does not close any of them or authorize implementation. See the P1-01 Decision Readiness Reconciliation v0.1.0.
