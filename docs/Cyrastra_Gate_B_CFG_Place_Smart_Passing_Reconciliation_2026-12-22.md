# Gate B — CFG, Place/Ownership and Smart Passing Reconciliation

**Date:** 2026-12-22  
**Status:** Draft / Proposed — dependency review, not normative  
**Branch:** `develop`  
**Related proposal:** `Cyrastra_Gate_B_Minimal_IR_Contract_Proposal_2026-12-22.md`

## 1. Purpose

This review checks the Gate B minimum IR proposal against three adjacent contracts:

- CYR-DOC-0091 v0.2 — IR CFG & Dominance Analysis;
- CYR-DOC-0083 v0.2 — Place Model & Borrow Checking IR Contract;
- CYR-DOC-0074 v0.2 — Smart Passing Formal Semantics.

All three documents remain Draft / Proposed. The original v0.1 sources for 0083 and 0074 are declared lost; their v0.2 editions are new documents based on surviving summaries and related material. This review is therefore provisional contract reconciliation, not recovery of normative authority or owner approval.

## 2. Executive findings

1. **The one-block candidate is a legitimate bounded profile, not a replacement for the general CFG model.** It still needs a designated entry block, exactly one terminator, valid instruction ordering and SSA definition/use checks. For a single block with no edges, inter-block dominance and block-argument transport are not exercised. Do not claim the full dominance subsystem is implemented or required to be fully implemented before this bounded profile can be represented.
2. **The single-block restriction does not erase source-level control-flow or ownership obligations.** Gate A must prove the admitted source constructs cannot create hidden branching, early exits, divergence, cleanup, or other path-sensitive requirements. The frontend must validate source semantics before lowering.
3. **Place/ownership cannot yet be declared absent.** A parameter may be a Place root in the semantic model even if the candidate IR uses a parameter SSA value. Whether the exact approved scalar types and constructs require Place, initialization, borrow, Move/Copy, or Drop facts depends on Gate A and the source ownership authorities.
4. **IR parameter SSA values and semantic Places are different identity domains.** A parameter SSA value is a logical IR value. A Place denotes a semantic storage location. A mapping or explicit statement of non-applicability is required wherever ownership, address, initialization or lifetime semantics depend on a parameter Place. Do not equate the two identities.
5. **Smart Passing is not automatically a required optimization pass for every scalar call.** The ABI handoff is required; a nontrivial Physical Passing Plan is only needed if the selected architecture routes that transfer through Smart Passing. The current drafts do not settle whether a validated identity/direct scalar strategy is implicit, explicit, or selected per call.
6. **Smart Passing cannot authorize semantics.** If used, it consumes validated semantic mode, Place/ownership, CFG, provenance, effect, type/layout and ABI facts; compiler-owned validation remains final authority. Unknown or stale evidence cannot be treated as proof.

## 3. Reconciliation matrix

| Topic | Gate B proposal | 0091 / 0083 / 0074 authority | Finding and required adjustment |
|---|---|---|---|
| One entry block | Requires one entry block | 0091 §4.2 and §5 | Consistent. The entry must belong to the function CFG. |
| One final return | Requires exactly one final terminator | 0089 plus 0091 §5 | Consistent as a candidate subset. Exact terminator identity and return semantics remain owned by 0089/source control-flow. |
| CFG edge model | No edges in the positive subset | 0091 §§4–5 | No edge records or block arguments are instantiated for this subset. General CFG invariants remain future obligations. |
| Dominance | No inter-block dominance needed in one block | 0091 §7.4 | Intra-block definition/use order still applies under 0089. Do not claim full dominance analysis is unnecessary for future multi-block IR. |
| Reachability | Straight-line body only | 0091 §6 | A one-block CFG has a trivial entry-reachable block, but source divergence, non-returning calls, or exceptional exits cannot be silently ruled out until Gate A and call-effect contracts establish that. |
| Return/control-flow | One return terminator | 0091 §6.3 and §11 | Normal return only is an assumption to verify. Unwind, abort, diverging and cleanup paths remain outside the bounded profile unless explicitly represented or proven impossible. |
| Parameter value | Typed SSA parameter | 0089 and 0094 | Valid IR value concept. It is not automatically the same entity as a source parameter Place. |
| Parameter Place | Not represented explicitly in the current Gate B proposal | 0083 §§3–4 | Must be resolved at Gate A: either define the semantic Place-to-SSA relationship, or document why no Place-dependent facts are needed for the admitted constructs. |
| Initialization / Move / Copy | Candidate proposal says conditional | 0083 §§6–7, 11 | Conditionality is correct, but cannot be decided solely from “scalar” label. Exact source type and value semantics are prerequisites. |
| Borrow facts | No borrow operations planned | 0083 §8 | Exclusion must be justified by the admitted syntax/types and source semantics; a source reference/borrow feature cannot be smuggled into the slice. |
| Drop obligations | Not instantiated only if proven unnecessary | 0083 §§3, 7, 10–11 | Do not assume scalar means no Drop until type inventory and language rules prove it. |
| Provenance | Required on diagnostic-relevant IR | 0083 §11 and 0074 §11 | Preserve provenance for values, calls and return; exact metadata encoding remains open. |
| Physical passing | ABI validation separated from logical call | 0074 §§4, 11–13 | Correct authority boundary. ABI classification must be known before any accepted physical plan. |
| Smart Passing plan | No concrete plan schema in Gate B | 0074 §§11–12 | Keep schema/API Open. Clarify whether baseline scalar passing uses Smart Passing or direct ABI lowering. |
| Plan invalidation | Not fully detailed in Gate B | 0074 §14, 0091 §13 | Any future CFG/Place/ownership/ABI/target mutation must preserve or invalidate dependent plan evidence. |

## 4. Required semantic/IR boundary for parameters

The bounded IR may represent a parameter as an SSA value. That does not settle the frontend semantic representation.

Before Gate A closes, the project must decide whether an admitted parameter:
- is an immutable or mutable source binding;
- has a semantic Place root and initialization state;
- may be moved, copied, borrowed, addressed, or reassigned;
- can carry a type with Drop behavior;
- has observable identity/address semantics.

The lowering contract should then choose one of two explicit outcomes for each relevant fact:

1. **Preserve/map:** provide a verifiable relation from the source parameter/Place/ownership fact to the IR value and any required metadata.
2. **Prove not applicable:** record that the approved subset excludes the construct or semantic property, so no corresponding IR ownership/Place fact is required.

Silently dropping a required fact is prohibited by 0088 §10. A raw SSA value must not be used as a substitute for a Place, and a Place must not be inferred from a machine address.

## 5. CFG scope and one-block profile

For the proposed one-block subset:

- The function has one designated entry block.
- The block has one final terminator.
- No successor edges or block arguments are emitted.
- Same-block SSA definition/use ordering remains mandatory.
- The block is entry-reachable by construction, assuming no malformed function structure.
- No inter-block dominance tree, dominance frontier, loop analysis, or post-dominance result is needed for this specific positive profile.

The verifier must still reject malformed terminator structure, invalid value uses, type mismatches and unsupported control-flow constructs. The frontend must not lower a source construct to a one-block function if its semantics require a branch, cleanup edge, exceptional continuation or other unrepresented control-flow behavior.

This does not resolve CFG-001…CFG-022. In particular, CFG-003/004/007/010/011/013/017/021 remain relevant before broader control flow, cleanup, unwind or analysis-preserving transformations are implemented.

## 6. Ownership and Drop gating

CYR-DOC-0083 requires tracking initialization and Move Paths, borrow regions, and Drop obligations where those semantics apply. Its open decisions include PLACE-001, 006, 009, 013, 017, 018 and 025.

Therefore Gate B should not add placeholder ownership metadata merely for architectural completeness, but must not claim ownership analysis can be skipped until the following are known:

1. Exact Gate A source type and construct inventory.
2. Source Copy/Move/borrow/initialization and parameter-binding rules.
3. Whether any admitted type can have Drop or managed identity.
4. Whether source function calls can transfer ownership, borrow, or produce cleanup obligations.
5. Whether any required facts must survive the frontend-to-IR boundary.

If all admitted constructs are proven ownership-trivial, document the proof and the excluded semantic surface. Otherwise, preserve the minimum ownership/initialization/Drop facts required by 0083. A future multi-block extension must consume CFG facts from 0091 rather than reconstruct a private incompatible graph.

## 7. Smart Passing and ABI handoff

The logical call in Cyrastra IR should remain independent of physical placement.

The minimum ordering supported by 0074 §12.1 is:

1. Resolve types and logical call signature.
2. Complete required control-flow and ownership/borrow/initialization/Drop analysis.
3. Establish only the Place, provenance, alias, effect and escape facts required by the candidate physical strategy.
4. Obtain target layout and ABI classification constraints.
5. If the architecture invokes Smart Passing, obtain a proposed Physical Passing Plan.
6. Compiler-owned validation checks semantic preservation, evidence validity, ABI legality, target support and cleanup obligations.
7. Only accepted plans reach the corresponding lowering/backend consumer.

Open point: 0074 does not yet settle whether a direct scalar call must always receive a PPP, whether a default ABI strategy is implicit, or whether plan selection is per call/value/unit (SP-010, SP-013, SP-014). Do not invent a plan record or assert that Smart Passing has been implemented.

The ABI contract remains required even if Smart Passing is deferred: logical parameter/result types must be classified according to the selected target ABI before physical code generation. Existing LLVM IR ABI fixtures are not evidence of Cyrastra PPP validation.

## 8. Proposed Gate B amendments

Amend the Gate B minimum contract with these explicit constraints:

- Add a note that parameter SSA identity and source Place identity are distinct; each required semantic fact must be mapped or proven not applicable.
- Keep the one-block CFG as a profile restriction, not a redefinition of the general CFG model.
- Require same-block SSA ordering even though inter-block dominance is not instantiated.
- Mark source divergence, non-returning calls, unwind, cleanup and exceptional exits as unresolved Gate A/call-effect dependencies, not automatically excluded by one-block form.
- Keep ownership/Drop omission conditional on the approved source type/construct inventory and an explicit semantic proof.
- Require ABI classification for every physical call; require a PPP only if the approved pipeline uses Smart Passing for that boundary.
- Keep PPP schema, package API, strategy vocabulary and selection placement Open.
- State that no Place, borrow, Drop, CFG analysis, Smart Passing, IR verifier or lowering implementation is established.

## 9. Closure dependencies

| Area | Decisions / evidence needed |
|---|---|
| Gate A source semantics | Approved parameter mutability/binding, call/return, exact type inventory, Copy/Move/Borrow/Drop and control-flow exclusions. |
| IR core | IR-001/002/004/005/006/009/013; exact SSA parameter definition, call and return operation contracts. |
| CFG | CFG-001/002/003/004/007/010/011/013/017/021 as relevant to the selected subset and future extensions. |
| Place/ownership | PLACE-001/006/009/013/017/018/025, or explicit evidence-based deferral/non-applicability for the bounded subset. |
| Smart Passing | SP-001/008/009/010/011/013/014/015 and a decision whether the first call path requires PPP. |
| ABI/type | TYPE-001/003/005/022; ABI-001/006/007/008/024 and a concrete target profile. |

## 10. Status

This review found no direct contradiction between the three reviewed drafts and the Gate B proposal, but it identified missing explicit boundaries around parameter Place identity, one-block CFG scope, path-sensitive semantic exclusions, and Smart Passing applicability.

Gate B remains Open. Gate A remains Open. All reviewed specifications remain Draft / Proposed. No compiler, CFG analysis, Place/borrow checker, ownership verifier, Smart Passing package/API, PPP validator, Cyrastra IR verifier or source-to-object pipeline implementation is claimed.

## 11. Changelog

- **2026-12-22:** Initial CFG / Place / Smart Passing reconciliation review for Gate B.


## 12. Current Gate A call/effect dependency reconciliation — 2026-12-25

CYR-DEC-GA-CALL-RETURN-001 now accepts the bounded ICP-1 source call/return/effect profile: same-unit direct calls, exact ordered ParameterReference arguments, whole-unit declaration collection, complete call-graph acyclicity, one-return bodies, non-empty parameter lists, empty source effects and compositional snapshot-bound normal-return evidence.

This closes the Gate A semantic selection dependency for GA-06/07/08/09/13, but it does not close the Gate B producer/consumer contracts. The CFG/effect/normal-return producer must still define its fact subjects, complete dependency closure, snapshot compatibility, invalidation, publication and validator behavior. VLU must consume immutable evidence fail-closed. PlaceNonApplicability and OwnershipCleanupNonApplicability remain independent required proofs; neither is implied by empty effects or acyclicity.

Logical call/result entities, CFG/effect summary schemas, IR verification, VLU acceptance, ABI classification and PPP-vs-ABI-only remain Open. Gate B remains Open. No Gate B analysis, verifier, VLU, ABI or Smart Passing implementation is claimed.
