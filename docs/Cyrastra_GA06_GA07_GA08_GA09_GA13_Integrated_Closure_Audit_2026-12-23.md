# GA-06 / GA-07 / GA-08 / GA-09 / GA-13 — Integrated Closure Audit — 2026-12-23

**Status:** Non-normative engineering audit; no owner choices recorded  
**Branch:** develop  
**Scope:** Integrated consistency review of the five Gate A decisions and their Gate B proof/IR/ABI dependencies.  
**Authority:** The canonical Gate A Source Subset Owner Decision Proposal remains the sole owner decision register. This audit neither selects options nor creates source-language rules.

## 1. Executive conclusion

The existing owner-review packet and Gate B readiness audit are mutually consistent. They are sufficiently detailed to present options, but **not sufficiently closed to authorize implementation**. No missing decision can safely be inferred from ICP-1 Option A, the one-block IR proposal, the Windows x64 ABI proposal, or Smart Passing drafts.

The integrated dependency is:

1. GA-07 defines which declarations are visible and when.
2. GA-14 supplies stable resolved declaration identity; Gate B must not repeat name lookup.
3. GA-08 determines whether recursion is admitted. If excluded, complete call-graph acyclicity validation is mandatory.
4. GA-06 defines admitted calls, argument expressions, arity/type rules and evaluation order.
5. GA-09 defines function result/return behavior and operand domain.
6. GA-13 determines which control-flow exits/effects are excluded or represented, including effects of every admitted callee.
7. Gate B consumes compiler-owned, current evidence and preserves logical result semantics separately from physical ABI transfer.

The central technical correction is that **acyclicity is not a normal-return proof**. It only bounds call-chain depth when the graph is complete and recursion is excluded. It says nothing by itself about a callee that diverges, panics, throws, unwinds, cancels, or requires cleanup.

## 2. Current owner status — unchanged

| Decision | Current canonical status | What remains unselected |
|---|---|---|
| GA-06 — calls | Proposed | Call admission details; argument domain; evaluation order; zero-argument policy; exact grammar |
| GA-07 — declaration visibility/order | Open | Declaration-before-use vs whole-unit collection/forward references; duplicate and visibility rules |
| GA-08 — recursion | Proposed | Prohibit all cycles vs admit recursion and define its semantics |
| GA-09 — return | Proposed | Body subset; exact return operand; fallthrough/missing-return; call-result return behavior |
| GA-13 — control flow/effects | Proposed | Exclude effects with sound proof vs represent a selected effect/exit set |
| GA-14 — name resolution | Proposed | Stable declaration identity and exact resolution contract remain to be closed |
| GA-16 — diagnostics | Proposed | Deterministic diagnostic precedence and cycle witness policy remain to be specified |

ICP-1 Option A remains accepted as a profile direction only. Detailed GA-05 remains Open / blocking. AUTH-01 Path A/Path B remains unselected. Gate A and Gate B remain Open.

## 3. Integrated consistency findings

### 3.1 GA-07 and GA-14 must precede call-graph construction

Whole-unit declaration collection is only a candidate policy. If forward references are approved, the compiler must first collect declarations, reject duplicates under an approved name policy, assign stable declaration identities, and resolve every direct call against that complete declaration set.

The call graph must use resolved declaration identities, never textual names. The same identity must survive typed frontend and lowering handoff. Gate B's proposed identity chain (source Symbol → IR Function → LogicalSignature) remains incomplete in normative drafts; the cross-register audit records the intended ownership split but does not close it.

**Closure dependency:** GA-07 + GA-14 + frontend Symbol identity/lifecycle + lowering binding/provenance. No second downstream name lookup.

### 3.2 GA-08 recursion exclusion is conditional on complete graph evidence

If the owner selects recursion prohibition:
- self-recursion, mutual recursion and longer cycles must all be rejected;
- the graph must include every admitted call in the entire source unit;
- unresolved, duplicate or unsupported declarations cannot be silently omitted from the graph;
- cycle diagnostics need deterministic selection and source provenance;
- graph evidence must be tied to the exact source snapshot and approved profile.

If recursion is admitted, acyclicity must not be required or claimed. Recursive call/runtime semantics and resource/termination behavior need a separate contract.

**Closure dependency:** GA-07 visibility policy + GA-14 resolved identities + GA-08 owner choice + compiler-owned graph completeness/cycle validation.

### 3.3 GA-06 argument domain determines sequencing obligations

The parameter-reference-only proposal is materially narrower than nested call results. It avoids nested-call evaluation side effects, but it does not eliminate the need to preserve argument position, signature matching and ABI order.

If nested calls are admitted, the source contract must define evaluation order and the IR/lowering path must preserve it. The compiler cannot reorder nested calls merely because the final call is direct or the function has one block.

The zero-argument case and exact call grammar are still explicit gaps in the owner packet; they must not be guessed from archive fragments.

**Closure dependency:** GA-06 + GA-05 source Type identity + GA-14 stable callee identity + IR call/result schema + call-effect analysis.

### 3.4 GA-09 single return is not proof of normal return

A one-return body can establish a simple local syntactic shape after the grammar is approved. It does not establish:
- that a call in the return operand completes normally;
- that every callee has no exceptional or non-returning exit;
- that a function cannot fall through under the selected grammar;
- that source result type and logical IR result agree;
- that physical ABI result extraction/placement is correct.

The source return contract, logical IR call-result/return contract and physical ABI result path are separate responsibilities. SP-031 concerns Smart Passing at non-call transfer boundaries; it does not own call-effect inference or physical call-result extraction.

**Closure dependency:** GA-05 + GA-06 + GA-09 + GA-13; IR logical result/return verifier; ABI caller extraction/callee placement. SP-031 remains a separate decision.

### 3.5 GA-13 requires effect closure across every admitted callee

A source-level ban on panic, throw, loops or explicit cleanup does not prove that an admitted call is safe for a normal-return-only profile. The profile must either:
1. reject any callee whose effects/exits are not proven within the approved boundary; or
2. represent the selected divergence, exceptional and cleanup behavior in the source/IR/CFG contracts.

Unknown effects must remain conservative and fail closed. No unknown or stale summary may be treated as pure, cleanup-free or normally returning.

The candidate proof decomposition already identified in the Gate B audit is useful as a responsibility map:
- SnapshotCompatibility — canonical session/snapshot authority (0086);
- CallGraphCompleteness — complete resolved call graph;
- CallGraphAcyclicity — conditional on recursion prohibition;
- CallEffectSummary — per-function effects and exit classification;
- NormalReturnProof — proof of normal completion for calls admitted by the profile;
- OwnershipCleanupNonApplicabilityProof — only source ownership/Drop cleanup, not general exceptional/runtime cleanup.

These names are conceptual evidence categories, not approved APIs, pass IDs or a universal EvidenceRecord schema. Frontend pass lifecycle/invalidation, session snapshot identity, lowering handoff and post-IR analysis retain their separate owners.

**Closure dependency:** GA-13 + GA-06/07/08/09 + GA-05/Place/ownership authority + evidence producer/lifecycle contracts + IR/CFG verifier.

## 4. Proof obligations: do not collapse distinct facts

| Fact | What it proves | What it does not prove |
|---|---|---|
| CallGraphCompleteness | All eligible call edges for the exact source unit are represented | Acyclicity, no effects, normal return |
| CallGraphAcyclicity | No cycle exists in a complete graph, if recursion is prohibited | No divergence or exceptional exit inside a callee |
| CallEffectSummary | Approved effects/exits for a specific function and snapshot | Correctness of another function or freshness after edits |
| NormalReturnProof | A callee satisfies the approved normal-return boundary under stated premises | Absence of ownership Drop unless separately covered |
| OwnershipCleanupNonApplicabilityProof | No source ownership/Drop cleanup applies within its exact scope | No panic, unwind, abort, cancellation, runtime cleanup or divergence |
| PlaceNonApplicability | Place/borrow/ownership analysis is inapplicable under a validated profile/type proof | No Drop, no effects, or normal return |

Every proof consumed by lowering or verification must be compiler-owned, typed where applicable, bound to the exact profile and source snapshot, dependency-complete, and invalidated when any relevant input changes. A proposal from Smart Passing cannot manufacture or certify these facts.

## 5. Gate B readiness and ownership boundaries

| Concern | Primary owner | Gate B consequence |
|---|---|---|
| Source spelling/grammar and profile exclusions | Gate A + resolved source authority | No concrete source fixtures or parser grammar before closure |
| Declaration visibility and stable source identity | GA-07/GA-14 + frontend name/scope resolution | Gate B receives resolved identities; no textual lookup |
| Call graph and recursion | GA-08 + compiler-owned interprocedural analysis | Complete graph and conditional cycle evidence |
| Logical call/result/return | IR and TYPE contracts | Function identity, signature, ordered arguments, result SSA value and return verifier |
| Effects and exits | Source semantic contract + IR/CFG effect contracts | Unknown remains conservative; exceptional/non-returning behavior represented or rejected |
| Physical arguments/results | ABI classifier/lowering | Caller/callee symmetry under versioned target profile |
| Smart Passing | PPP proposal + independent compiler validator | PPP remains untrusted; ABI classification remains mandatory |
| Evidence freshness | Session/snapshot and frontend pass lifecycle | Stale or incomplete facts reject downstream consumption |

The Windows x64 candidate ABI and LLVM carrier types cannot define source semantics. Likewise, a logical by-value result does not decide the physical return mechanism, and an argument PPP does not prove result/return handling.

## 6. Minimum closure order — recommendation, not owner approval

1. Resolve AUTH-01 explicitly: recover authenticated historical authority or approve a new bounded authority. Do not silently choose Path A or B.
2. Close GA-05 detailed source Type contract sufficiently to define the admitted source Type and transfer facts.
3. Decide GA-07 and GA-14 together: visibility, duplicate handling, and stable declaration identity.
4. Decide GA-08: recursion policy and, if excluded, complete graph cycle validation.
5. Decide GA-06: call syntax, argument domain, arity, zero-argument case and evaluation order.
6. Decide GA-09: exact body/return form, result compatibility and fallthrough behavior.
7. Decide GA-13: effect/exit boundary and evidence needed to prove every admitted call conforms.
8. Close dependent IR/CFG/TYPE/ABI/PLACE/SP contracts, then authorize concrete conformance fixtures and frontend implementation.

This is a dependency order for review and specification work. It is not a selection of any option.

## 7. Safe work now versus blocked work

**Safe now**
- maintain the existing owner decision packet as the sole choice presentation;
- keep the canonical Gate A register as the sole place for owner dispositions;
- refine traceability and abstract conformance obligations without writing source fixtures;
- reconcile evidence producer ownership and invalidation dependencies without freezing APIs;
- continue source-authority recovery and normative draft cross-checks.

**Blocked**
- lexer/parser grammar and concrete Cyrastra source fixtures;
- function declaration collector/name resolver implementation for this profile;
- call graph, recursion, call-effect and normal-return proof implementation;
- source CFG/effect semantics and cleanup proof APIs;
- logical call/result lowering and verifier semantics for this slice;
- physical call/result emission and Smart Passing package/API implementation.

No blocker is resolved by a one-block function shape or by the accepted ICP-1 direction alone.

## 8. Changelog

- **2026-12-23:** Added integrated GA-06/07/08/09/13 closure audit. Cross-checked the Gate A owner options, Gate B readiness, call-graph/effects/termination audit, result/return boundary audit and current identity/evidence-lifecycle findings. No owner option selected, no normative specification edited, no gate status changed, and no implementation authorized. Compiler milestone progress remains 1/10 (10%).
