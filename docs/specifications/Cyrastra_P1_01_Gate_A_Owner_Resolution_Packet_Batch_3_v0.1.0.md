# Cyrastra Gate A — Owner Resolution Packet, Batch 3
## Integrated GA-06 / GA-07 / GA-08 / GA-09 / GA-13 Call, Declaration, Recursion and Exit Profile

**Document ID:** CYR-P1-01-GATE-A-OWNER-RESOLUTION-BATCH-3  
**Version:** 0.1.0  
**Date:** 2026-12-25  
**Status:** Owner review packet / Proposed — no decisions approved  
**Branch:** `develop`  
**Authority:** `docs/Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md` remains the sole canonical Gate A decision register. Batch 1 remains the source of detailed GA-05 and call/return recommendations. This packet does not replace either.

## 1. Purpose and boundary

This packet turns the integrated GA-06/07/08/09/13 dependency audit into explicit, reviewable option bundles. It seeks a coherent P1-01 profile, not a collection of individually attractive but incompatible decisions.

It does not:
- approve any owner choice or alter canonical status;
- close GA-05 or any of GA-06/07/08/09/13;
- approve GA-14 identity or GA-16 diagnostics;
- define normative grammar or modify the language specification;
- authorize Lexer/Parser, call-graph, effect, CFG, type-checking or IR implementation.

The candidate profile remains source-to-object only. LLVM and Windows x86-64 ABI cannot define source-language call semantics.

## 2. Current canonical status

| Decision | Canonical status | Open owner question |
|---|---|---|
| GA-06 — calls | Proposed | Call domain, argument expression domain, evaluation order, zero-argument policy and exact grammar |
| GA-07 — declaration visibility/order | Open | Declaration-before-use or whole-file collection/forward references; duplicate and visibility policy |
| GA-08 — recursion | Proposed | Reject every call-graph cycle or admit recursion with explicit semantics |
| GA-09 — return | Proposed | Body shape, return operand, fallthrough and call-result behavior |
| GA-13 — control flow/effects | Proposed | Strict normal-return-only profile with proof, or explicit representation of selected effects/exits |
| GA-14 — name identity | Proposed | Stable declaration identity and lookup rules; prerequisite for graph construction |
| GA-16 — diagnostics | Proposed | Deterministic diagnostics and cycle witness/precedence policy |

GA-05 remains Open/blocking. D06–D09 are accepted high-level directions only; detailed contracts and proofs remain open. Gate A and Gate B remain Open.

## 3. Decision dependency order

The decisions cannot be implemented or closed in arbitrary order.

1. **GA-07 + GA-14:** define declaration visibility, namespace/duplicate behavior and stable function identity. No graph may be built from unresolved textual names.
2. **GA-08:** choose recursion policy. If cycles are prohibited, define graph completeness and cycle rejection for self, mutual and longer cycles.
3. **GA-06:** define eligible call forms, argument expression domain, exact ordered mapping, arity/type rules and evaluation semantics.
4. **GA-09:** define body/return form, result compatibility and fallthrough.
5. **GA-13:** define admitted effects/exits and the evidence needed to prove normal return or represent divergence/exception/cleanup.
6. **GA-05 D06–D09 and Place/ownership:** prove parameter, argument, result and cleanup properties independently.
7. **Gate B:** define logical call/result IR, CFG/exit representation, effect verification, ABI classification and lowering preservation.
8. **GA-16:** close deterministic diagnostic identity/order after the semantic error classes and graph rules are fixed.

GA-07 and GA-14 are prerequisites to GA-08. GA-06 and GA-09 depend on GA-05 type identity. GA-13 depends on the admitted call/body set and cannot be inferred from syntax shape alone.

## 4. Coherent option bundle A — narrow acyclic normal-return profile

**Recommendation for owner review only. No option is approved.**

| Decision | Candidate disposition | Required proof / consequence |
|---|---|---|
| GA-07 | Collect all top-level function declarations in the one source unit before body binding; allow forward references within that unit | Reject duplicates under the approved namespace policy; assign stable FunctionId before resolving calls |
| GA-14 dependency | Use resolved stable declaration identity; no downstream textual re-lookup | Every call edge references exactly one FunctionId from the same compatible source snapshot |
| GA-08 | Reject every cycle in the complete resolved call graph | Detect self, mutual and arbitrary-length cycles; graph completeness must be proven before acyclicity is claimed |
| GA-06 | Permit only direct, statically resolved in-unit calls; each argument is a parameter reference; exact arity and exact approved source Type identity | No nested call arguments, function values, indirect/external calls or dynamic dispatch; preserve positional mapping |
| GA-06 evaluation | Parameter-reference arguments are pure reads under the candidate subset; define a deterministic source order (recommended left-to-right) and preserve positional order in IR/ABI | Even if order is not observably effectful in this subset, compiler transformations cannot reorder the argument-to-parameter mapping |
| GA-06 empty lists | Require at least one parameter on every function and exact non-empty argument list on every call | Without a literal/constant/global terminal producer, a zero-parameter leaf cannot return an admitted value. This restriction is an explicit owner choice, not a parser convenience |
| GA-09 | Exactly one return per function; return operand is a parameter reference or one direct-call result; no fallthrough | Typed result must equal the declared logical result Type under the approved GA-05 equality rule |
| GA-13 | Admit only the restricted straight-line body and internal calls; no branches, loops, panic/throw, unwind, cancellation, defer or explicit cleanup | A profile-scoped normal-return proof may be possible by induction over the complete acyclic graph, but only after every premise below is owner-approved and compiler-checked |
| GA-13 evidence | Prove complete graph, acyclicity, exact body/operand whitelist, internal-only call targets, exact signatures, current callee summaries and independent ownership/cleanup obligations | Unknown, Unsupported, Invalid, Stale or incomplete evidence fails closed; no inferred purity from absence of syntax |
| GA-09/13 boundary | Distinguish normal source completion from process/runtime failure outside the language-level execution contract | Owner must state which runtime failures are outside the source semantic guarantee; do not silently claim universal termination |

### 4.1 Conditional structural normal-return argument

Under Bundle A, a bounded proof could be constructed by induction over the complete acyclic call graph:

- A leaf function has no call operand and returns an admitted parameter value.
- A non-leaf function has exactly one admitted direct call as its return operand.
- The callee is in the same source unit and has a strictly lower position in a topological ordering of the acyclic graph.
- Each function has no other admitted operation, branch, loop, explicit exceptional exit or cleanup construct.
- Each call has exact argument/parameter mapping and an approved logical type relation.
- The callee's normal-return evidence is current and valid for the same source snapshot/profile.
- Place/ownership/Drop and cleanup non-applicability are established by their own authorities, not inferred from graph acyclicity.

This is a candidate proof for P1-01 only. It is not a theorem about full Cyrastra. Acyclicity alone is insufficient. A one-return syntax tree alone is insufficient. No-Drop alone is insufficient. The proof does not establish purity or absence of all side effects unless the complete admitted operation inventory and effect rules explicitly establish those properties.

### 4.2 Risks and costs

- This is the smallest coherent call/return profile.
- It excludes useful expression composition and may be too restrictive for early user programs.
- It depends on a strong, mechanically checkable profile-conformance proof and complete snapshot-bound call graph.
- If any additional operation, external call, effect or exit is admitted, the proof premises must be reopened.

## 5. Coherent option bundle B — nested call arguments with explicit sequencing

This bundle may be selected if the owner wants expression composition in the first source slice.

| Decision | Candidate disposition | Required proof / consequence |
|---|---|---|
| GA-07 | Whole-unit declaration collection and forward calls, subject to owner approval | Same identity and duplicate obligations as Bundle A |
| GA-08 | Recursion may still be prohibited; if so, complete graph cycle validation remains mandatory | Multiple call edges per function must all be represented |
| GA-06 | Permit nested direct-call results in argument expressions, subject to a closed expression grammar | Each nested call contributes a call edge, result type, provenance and effect dependency |
| GA-06 evaluation | Define left-to-right argument evaluation and sequencing; define whether nested calls within an argument are permitted recursively | IR and lowering must preserve the observable order; no call reordering absent a proof of equivalence |
| GA-09 | Return operand may be a parameter reference or a direct-call result, with nested argument expression trees if admitted | Exact type and result provenance checks are required at every nested node |
| GA-13 | Either retain a rigorously proven normal-return-only contract or represent selected effects/exits | A one-call-per-function structural argument no longer applies; all nested call nodes and ordered execution must be analyzed |

Bundle B increases frontend, IR, CFG and effect-analysis requirements. It is not compatible with treating the body as a single call operation without defining nested evaluation. If recursion is prohibited, graph acyclicity still bounds interprocedural call depth, but it does not by itself establish the effect or normal-return properties of every call.

## 6. Coherent option bundle C — recursion or broader control flow admitted

This is a broader language slice, not a small adjustment to Bundle A.

If recursion is admitted:
- GA-08 must not require acyclicity;
- the compiler must define recursive function semantics, stack/resource behavior and the relevant runtime boundary;
- termination cannot be guaranteed for all calls;
- GA-13/IR/CFG must represent divergence or the contract must explicitly permit nontermination;
- effect summaries must not mark recursive calls normally returning without a sound proof;
- diagnostics and conformance fixtures must cover recursive calls without falsely rejecting them as cycles.

If multiple returns, branches or loops are admitted:
- GA-09/GA-13 must define reachability, fallthrough, definite return and exit kinds;
- CFG/SSA verification becomes materially broader;
- exceptional and cleanup exits need explicit treatment;
- a one-block normal-return-only profile is no longer sufficient.

Bundle C must not be combined with the claim that every admitted call has a finite normal-return proof.

## 7. GA-13: two valid architectural routes

The owner must choose a semantic scope, not merely omit effects from IR.

### Route 13-A — strict profile with compiler-owned proof

The source profile excludes all constructs that can introduce non-normal exits or cleanup obligations. A compiler-owned analysis proves that the exact source unit conforms to the closed profile and that every admitted call satisfies the normal-return contract. Unknown or stale evidence rejects the profile.

Advantages: smallest IR/CFG surface and simplest first object-emission path.

Costs: narrow language subset; proof must be complete, versioned and fail-closed. PlaceNonApplicability, ownership/Drop and CleanupNonApplicability remain distinct obligations.

### Route 13-B — explicit effects and exits

The language admits a selected set of effects or non-normal exits. Source semantics, typed frontend, logical IR, CFG and verifier explicitly represent them. ABI/runtime lowering must preserve the relevant behavior.

Advantages: broader source expressiveness and less reliance on a global exclusion proof.

Costs: more IR terminators/effects, runtime/ABI decisions, cleanup semantics and conformance coverage. This route cannot be claimed complete until those contracts are specified.

A hybrid is possible only if the owner defines the exact admitted effect set and exact proof/representation boundary. “Unknown means no effect” is never valid.

## 8. Required semantic distinctions

| Fact | Establishes | Does not establish |
|---|---|---|
| Declaration completeness | All declarations in the selected source unit are known | Every call resolves or graph is acyclic |
| Call target resolution | One exact callee declaration is selected | Callee is normally returning |
| Call graph completeness | Every admitted call edge is represented | No cycle or no effects |
| Acyclicity | No cycle in the complete graph, if recursion is prohibited | No divergence/exception/cleanup inside a callee |
| Argument mapping | Ordered arguments correspond to parameter declarations/types | Purity, normal return or no escape unless separately proved |
| Return typing | Return expression has the declared logical result Type | Physical ABI return correctness |
| NormalReturnProof | Call completes normally under explicit premises | No Drop/cleanup unless independently covered |
| PlaceNonApplicability | Place/borrow/ownership analysis is inapplicable under its authority | Cleanup absence or normal return |
| CleanupNonApplicability | No source ownership cleanup applies within its exact coverage | No panic, unwind, cancellation, runtime cleanup or divergence |
| ABI classification | Physical argument/result transport for a target profile | Source-level call or type semantics |

## 9. Minimum conformance evidence required before closure

| Area | Positive evidence | Negative / boundary evidence |
|---|---|---|
| GA-07 declaration set | Forward call resolves after complete collection, if approved | Duplicate, unresolved and incompatible snapshot identities rejected |
| GA-08 cycles | Complete acyclic graph accepted, if prohibition approved | Self-cycle, two-node cycle and longer cycle rejected; incomplete graph cannot claim acyclic |
| GA-06 argument domain | Exact ordered direct call with matching arity/types | Nested call argument rejected in Bundle A; accepted in Bundle B only with sequencing evidence |
| GA-06 empty lists | Non-empty exact argument mapping under the chosen rule | Zero-parameter function and zero-argument call handled according to explicit owner decision |
| GA-09 return | Parameter return and direct-call result return | Missing/multiple return, wrong type, unsupported operand and fallthrough rejected |
| GA-13 normal return | Leaf and transitive call-chain proof under every approved premise | Unknown effect, divergence, exception, cleanup, stale summary and incomplete graph fail closed or are explicitly represented |
| Gate B handoff | Logical call/result and CFG/effect facts survive lowering | ABI class, LLVM carrier or Smart Passing plan cannot substitute for source proof |

## 10. Decision-record procedure

Owner dispositions must be entered only in the canonical Gate A register. For each decision, record:
- selected option or explicit custom rule;
- rejected alternatives and reason;
- normative source clause to be amended;
- dependent Gate B owner documents;
- required fixture IDs and expected results;
- proof producer/consumer authority and invalidation dependencies;
- whether the decision changes the P1-01 milestone boundary.

After owner dispositions, create a new normative CYR-SPEC-P1-01 revision and update owning Gate B specifications. Do not copy this packet into the normative specification wholesale.

## 11. Current closure blockers

1. GA-05 D01–D12 exact source type and transfer contract.
2. GA-14 stable source declaration identity and name-resolution policy.
3. GA-06 call/argument domain, order and empty-list rule.
4. GA-07 visibility/forward-reference policy.
5. GA-08 recursion policy and complete graph evidence.
6. GA-09 return/fallthrough/result semantics.
7. GA-13 effect/exit route and normal-return evidence.
8. PlaceNonApplicability and CleanupNonApplicability producer/coverage decisions.
9. Gate B logical call/result, CFG/effect, verifier and ABI contracts.
10. GA-16 deterministic diagnostics.

No individual choice can close the integrated profile while its required dependencies remain unresolved.

## 12. Status and non-claims

- All recommendations in this packet are Proposed, not approved.
- Canonical GA-06/07/08/09/13 statuses remain unchanged.
- GA-05 remains Open / blocking.
- GA-14 and GA-16 remain separate open dependencies.
- Gate A and Gate B remain Open.
- No grammar clause, proof schema, pass ID, compiler API or implementation is authorized.
- Compiler implementation progress remains **1/10 (10%)**.

## 13. Changelog

- **2026-12-25:** Initial integrated owner-resolution packet. Added three coherent option bundles, conditional normal-return proof premises, explicit effect/exit routes and closure evidence. No owner decision approved.
