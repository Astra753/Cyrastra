# Cyrastra Gate B Readiness — GA-06 / GA-07 / GA-08 / GA-09 / GA-13 Options Audit

**Date:** 2026-12-22  
**Branch:** `develop`  
**Status:** Bounded readiness audit / Proposed — no owner decision or specification status changed  
**Scope:** Gate B readiness for the alternatives recorded in the Gate A Owner Decision Consolidation Packet §§12–17, under ICP-1 Option A direction.

## 1. Executive result

The Gate B v0.2 draft specifications and existing P1-01 readiness/reconciliation audits provide substantial *topic coverage*, but they do not yet provide closed normative contracts or closure evidence for any of the GA-06/07/08/09/13 alternatives.

The distinction is important:

- **Covered in draft:** a specification identifies the relevant concept, invariant, authority boundary or conformance category.
- **Partially covered:** the draft gives a general contract, but the selected ICP-1 profile needs a narrower, explicit rule or compiler-verifiable proof.
- **Not covered as a dedicated decision:** no decision ID or complete contract was found for the specific issue; downstream obligations still exist.
- **Closed:** only an explicit owner-approved decision plus the required normative specification and conformance evidence can close an item. None of the reviewed Gate B IDs is closed by this audit.

The main result by Gate A item:

| Gate A item | Gate B readiness | What is covered | Remaining closure blocker |
|---|---|---|---|
| GA-06 calls | **Partial; option-dependent** | IR call shape/effects, logical signatures, ABI classification, optional PPP boundary | Exact source call admission, argument domain/evaluation order, result semantics and effect/termination contract |
| GA-07 declaration visibility | **Partial** | Resolved callee identity and logical signature identity | Unit/declaration collection policy, stable binding identity, visibility and forward-reference rules |
| GA-08 recursion | **No dedicated Gate B decision** | Downstream call identity, effects, termination and exceptional-exit obligations | Owner choice plus call-graph validation or explicit recursive execution contract |
| GA-09 return | **Partial** | Return terminator, typed result, logical signature, physical result classification | Exact source return grammar, all-path return/fallthrough rule and callee normal-return guarantee |
| GA-13 effects/control flow | **Partial; option-dependent** | General effect categories, conservative unknown effects, CFG/exception/cleanup models | Exact admitted effect set, source-level exclusions or complete representation, and compiler-owned proof |

ICP-1 Option A narrows the initial type direction only. It does not settle any of these five Gate A choices or prove that calls, recursion, divergence, exceptions, cleanup, Place or Drop are absent.

## 2. Evidence and authority boundary

Reviewed on `develop`:

- Gate A Owner Decision Consolidation Packet §§12–17.
- Gate B Closure Decision Dependency Register §§1–10.
- Gate B P1-01 Decision-ID Scope and Readiness Audit §§3–12.
- Gate B CFG / Place / Smart Passing Reconciliation.
- Gate B Result and Return Transfer Closure Audit.
- Gate B Place / Ownership Non-Applicability Proof Audit.
- P1-01 Call Graph, Effects and Termination Closure Audit.
- CYR-DOC-0089 v0.2 (IR core), 0091 v0.2 (CFG), 0094 v0.2 (IR types), 0095 v0.2 (ABI), 0083 v0.2 (Place/ownership), 0074 v0.2 (Smart Passing).

The six specifications are Draft / Proposed. Their decision tables leave the relevant IDs Open or Proposed. The v0.2 files are not proof that any lost v0.1 source has been recovered. Existing audits are also non-normative. Their presence does not close an owning decision.

## 3. GA-06 — direct-call admission and argument domain

### Option A — no calls in P1-01

**Gate B consequence:** the call operation, call-site argument association, callee identity, call effects and physical call lowering are not instantiated in the positive subset. The compiler must reject call syntax deterministically. Function signature and exported function ABI questions may still exist independently of intra-unit call sites.

**Coverage:** IR-005/006/013, ABI-006/007/008 and TYPE-022 describe the relevant call boundary, but become deferred for call-site construction only if no calls are admitted. ABI classification remains required for any emitted externally callable function. This option does not settle GA-09 return semantics or GA-13 non-call effects.

**Readiness:** technically the smallest call surface, but it changes the intended function/direct-call slice. The owner must explicitly accept that scope change; a normative grammar and rejection rule are still required.

### Option B — direct calls with parameter-reference-only arguments

**Gate B consequence:** a call operation is required, with a resolved callee identity, ordered logical arguments, signature compatibility, result association and conservative effect classification. The source argument domain is narrow, but the callee may still diverge or have exceptional/cleanup behavior unless GA-13 excludes it and evidence proves that exclusion.

**Coverage:**
- IR-005: operation and operand/result shape — draft coverage.
- IR-006: effects and unknown-effect conservatism — general coverage; no closed source call-effect summary contract.
- IR-013 / ABI-006: direct callee identity and logical argument/result association — draft coverage.
- TYPE-022 / ABI-001/002: function signature and compatibility — draft coverage.
- ABI-007/008: physical parameter/result classification — draft coverage, not an accepted Windows x64 profile.
- SP-010/013/020 and ABI-025: conditional on PPP selection; no path selected.
- SP-031: result/return transfer remains separately Open.

**Readiness:** partial. A parameter-reference-only argument domain reduces expression evaluation complexity, but does not itself settle argument evaluation order, alias/address observability, call effects, divergence, return transfer or Place obligations.

### Option C — nested direct-call results allowed

**Gate B consequence:** all Option B obligations apply, plus nested expression evaluation order, sequencing of effects, result typing and SSA definition/use order. For an expression such as a call receiving another call's result, the source contract must define which call executes first and whether the language permits any reordering. The lowering must preserve that order.

**Coverage:** IR-002/005/006/013, TYPE-022, ABI-006/007/008 and LOWER-007/009 provide relevant general boundaries. The reviewed drafts do not close the source evaluation-order rule or a complete call-result-to-return transfer contract. SP-031 remains Open.

**Readiness:** partial with an additional source-semantic blocker. Do not treat a call opcode and typed SSA result as sufficient evidence of correct nested evaluation.

## 4. GA-07 — declaration visibility and forward references

### Option A — declaration-before-use

**Gate B consequence:** the frontend can resolve a call only to a previously collected declaration. A single-pass or staged declaration collection policy still needs exact unit and scope rules. The source language must state whether a declaration without a body is permitted and how duplicate declarations are handled.

**Coverage:** IR-013 and ABI-001/002 require stable resolved function/signature identity. They do not define source visibility, declaration ordering, duplicate declaration rules or whether prototypes are legal.

**Readiness:** partial. A declaration-before-use restriction is an owner-level profile choice, but must be written as a normative source rule and tested with positive/negative fixtures. The compiler must still carry stable declaration identity into typed frontend and IR.

### Option B — whole-unit declaration collection / forward references

**Gate B consequence:** the frontend must collect declarations for the whole approved compilation unit before resolving bodies/calls, assign stable declaration IDs, and validate duplicate/incompatible declarations. The call graph must be complete before recursion policy can be checked.

**Coverage:** IR-013 and ABI-001/002 cover the downstream identity/signature consumer. The reviewed Gate B register does not define the whole-unit symbol collection algorithm or its source visibility semantics. Cross-unit visibility is not implied and would expand module/linkage obligations.

**Readiness:** partial. The owner can choose the profile's forward-reference policy, but the normative declaration model, identity lifecycle and conformance cases remain required. GA-07 and GA-08 must be reviewed together.

## 5. GA-08 — recursion

### Option A — prohibit recursion

**Gate B consequence:** after all call targets are resolved, the compiler must construct or otherwise validate the complete admitted call graph and reject every cycle, including self-recursion and indirect cycles. This is a source/typed-frontend semantic validation, not an IR CFG dominance algorithm. The proof must be bound to the exact compilation unit/snapshot and declaration identities.

**Coverage:** IR-013 provides resolved call edges; IR-006 and CFG-021 carry downstream effect and non-returning/exceptional concerns. No dedicated recursion decision ID or complete call-graph acyclicity contract was identified in the checked Gate B register/specifications.

**Readiness:** not closed. Gate B has enough downstream concepts to consume validated call identities, but not a dedicated recursion rule, producer contract or conformance proof. GA-07 Option B requires full-unit resolution before cycle validation.

### Option B — permit recursion

**Gate B consequence:** no finite-termination guarantee may be inferred from call-graph structure. The language/runtime contract must define the supported recursive call semantics and how ordinary return, divergence, stack/resource exhaustion and exceptional termination are classified. A one-block function CFG does not model interprocedural recursion.

**Coverage:** IR-006, IR-004/017 and CFG-021 are relevant but do not constitute a complete recursive execution/resource contract. ABI-006 carries call identity, not recursion safety.

**Readiness:** not closed. This is not solved by simply omitting a cycle check. The owner must choose whether recursion is in the first profile; if admitted, normative call/runtime behavior and tests are needed.

## 6. GA-09 — function body and return contract

### Option A — one return / bounded straight-line body

**Gate B consequence:** each admitted function has a bounded body and one final normal-return terminator. The source grammar must define the exact statement set, return form and whether every function must return a value. A call to a callee cannot be assumed to return normally merely because the caller contains one syntactic return.

**Coverage:** IR-004/005/009, TYPE-022, ABI-001/002/006/007/008 and SP-031 cover relevant structural, logical and physical boundaries. IR verifier requirements include a final terminator and return type compatibility. The result/return audit separates logical return from physical ABI result transfer.

**Readiness:** partial. Exact source grammar, missing-return/fallthrough behavior, call-result rules and normal-return guarantees remain open. SP-031 is independent and remains Open.

### Option B — allow selected control flow with all-path return

**Gate B consequence:** a one-block-only IR profile is no longer sufficient for all admitted functions. Branch/merge/exit edges, reachability, post-dominance or equivalent all-path-return reasoning, and possibly block arguments become relevant. Each path must have a valid result or a defined non-returning/exceptional exit.

**Coverage:** CFG-003/004/007/010/017/021, IR-004/009/017 and the relevant type/ABI IDs provide general draft concepts. The current one-block proposal intentionally defers full graph algorithms and does not define the selected multi-block subset.

**Readiness:** not ready for implementation. This option expands Gate B scope and requires a new bounded CFG contract, not just an amendment to the one-block return rule.

## 7. GA-13 — effects and control-flow boundary

### Option A — straight-line, effect-restricted

**Gate B consequence:** branches, loops, panic/throw/unwind, cancellation, cleanup and other non-returning/exceptional constructs are excluded. However, the compiler must prove that every admitted call satisfies the same boundary. A syntactic ban on source constructs is insufficient if an admitted callee can diverge, panic or require cleanup.

**Coverage:** IR-006 requires conservative unknown effects; IR-004/017 and CFG-004/007/011/021 describe exits and cleanup; PLACE-013/014 and CYR-DOC-0083 cover Drop/cleanup obligations. The drafts provide vocabulary and invariants, not a closed source-level effect set or a compiler-owned proof that the admitted call graph obeys it.

**Readiness:** partial. This is the narrowest control-flow choice, but still needs a normative effect/termination contract and a sound callee validation policy. Unknown effects must fail closed; they cannot be silently treated as pure or normally returning.

### Option B — represent selected effects

**Gate B consequence:** every admitted effect/exit must have a representation and verifier contract. Depending on the selected set this can require exceptional/cleanup edges, Drop obligations, effect summaries, exit modeling and additional CFG analyses.

**Coverage:** IR-006/017; CFG-003/004/007/011/017/021; PLACE-013/014/017/018/025; ABI unwind-related decisions and Smart Passing preservation rules are relevant. Their full semantics remain Open/Proposed.

**Readiness:** not ready for the current one-block contract without scope expansion. The owner must enumerate the admitted effects; each one then requires normative semantics, representation, producer/consumer ownership and positive/negative conformance.

### Option C — defer calls and nontrivial control flow

**Gate B consequence:** call, callee identity, argument evaluation, call effects and call-result dependencies can be deferred from the positive P1-01 slice. A return-only function subset remains possible, subject to exact source type/result and return semantics.

**Coverage:** much of IR-005/006/013 and ABI-006/007/008 is no longer instantiated by internal call sites. ABI classification can still be required for emitted functions. This option materially changes the intended first vertical slice and must be reconciled with the roadmap objective.

**Readiness:** technically reduces the call/effect surface, but requires an explicit owner-approved scope change and deterministic rejection of excluded constructs. It is not a silent implementation shortcut.

## 8. Owner profile restrictions versus normative/technical closure

| Decision class | Examples | What the owner can choose | What still needs specification/evidence |
|---|---|---|---|
| Profile scope | No calls; declaration-before-use; recursion prohibited; one return; straight-line only | Which constructs are admitted in ICP-1 | Exact grammar, semantic meaning, deterministic rejection and conformance tests |
| Source semantics | Argument evaluation order; result type; normal return; effect guarantees | Policy direction and constraints | Normative rules, resolved authority, typed facts and compiler-checkable proof |
| IR contract | Call/result op shape, SSA identity/order, terminators, effects | High-level architecture constraints | Exact schemas, verifier rules, producer/consumer phase ownership and tests |
| ABI | Logical signature, parameter/result classification, register/stack obligations | Target/profile scope | Versioned profile, exact classification, mapping and positive/negative ABI fixtures |
| Place/ownership | Non-applicability versus preserving facts | Admitted types/constructs and policy | Typed, exact-scope, snapshot-bound proof or required ownership facts and verifier obligations |
| Smart Passing | PPP versus ABI-only; argument-only versus result/return | Pipeline architecture choice | SP-010/013/014/020/031, validator and conformance contract if PPP is selected |

An owner choice can narrow the required implementation surface; it cannot by itself create a complete compiler-verifiable contract. Conversely, technical specifications cannot select the source-language profile on the owner's behalf.

## 9. Cross-decision dependencies that must be resolved together

1. **GA-07 + GA-08:** declaration visibility determines whether the call graph is complete. Forward references plus recursion prohibition require whole-unit resolution and cycle rejection.
2. **GA-06 + GA-13:** call admission requires evaluation order, effects, divergence and exceptional-exit treatment. Nested call results amplify the sequencing requirement.
3. **GA-09 + GA-13:** a single return statement does not prove normal termination if a call can diverge, panic, unwind or require cleanup.
4. **GA-06 + GA-09 + SP-031:** logical call-result and function-return semantics are distinct from physical ABI result transport and optional PPP result participation.
5. **GA-05 + Place/ownership:** accepted Int64 direction does not prove the absence of semantic Places, address identity, Move/Copy/Drop or ownership obligations. The proof must use the final exact source contract and snapshot.
6. **GA-07 + ABI-001/002/006:** resolved declaration identity must remain stable through typed frontend, logical signature and IR call construction.

## 10. Required closure evidence

Before Gate B can close for the selected options, the project needs, at minimum:

- An explicit owner disposition for GA-06/07/08/09/13 in the canonical Gate A register.
- A normative source contract for the chosen call, declaration, recursion, return and effect subset, supported by resolved authority or explicit approval of a new bounded authority.
- Stable declaration/function/signature identity and a deterministic call-resolution policy.
- If recursion is prohibited, a compiler-owned call-graph acyclicity check with self-cycle and indirect-cycle negative fixtures; if admitted, explicit recursive call/runtime semantics.
- A call-effect and termination contract that never treats unknown effects as pure or normally returning.
- Logical call/result/return type and SSA contracts, separate from physical ABI result transfer.
- A versioned Windows x64 ABI profile and caller/callee parameter/result classification fixtures for the admitted signature range.
- A documented PPP-versus-ABI-only decision; if PPP is selected, closure of applicable SP decisions including SP-031 and compiler-owned validation.
- A typed, profile- and snapshot-scoped Place/ownership/borrow/Drop non-applicability proof, or preservation and verification of all applicable facts.
- Positive and negative conformance fixtures for every selected option and every explicitly excluded construct.

## 11. Status and non-claims

- ICP-1 Option A direction: **Accepted**; detailed GA-05: **Open / blocking**.
- GA-06 / GA-07 / GA-08 / GA-09 / GA-13: **no option selected**.
- Gate A and Gate B: **Open**.
- AUTH-01 Path A / Path B: **unselected**.
- IR / CFG / TYPE / ABI / PLACE / SP decision IDs: **not closed by this audit**.
- No normative source rules or conformance fixtures are created by this audit.
- No Lexer/Parser, typed frontend, Cyrastra IR builder/verifier, ABI classifier, Smart Passing integration or source-to-COFF compiler implementation is authorized or claimed.
- Compiler milestone progress remains **1/10 (10%)**.

## 12. Changelog

- **2026-12-22:** Initial option-by-option Gate B readiness review for GA-06/07/08/09/13, checked against the current Gate B register and standalone v0.2 draft decision tables. Supersedes no authority; records coverage and remaining blockers only.
