# Cyrastra Gate B — Result and Return Transfer Closure Audit — 2026-12-22

**Date:** 2026-12-22  
**Status:** Audit / Proposed — no owner decision recorded  
**Branch:** `develop`  
**Scope:** P1-01 logical call results, function returns, ABI result classification and Smart Passing boundary (SP-031).

## 1. Executive result

The current proposals describe compatible pieces of the result path, but do not yet define one approved end-to-end contract.

The key distinction is:

- **Logical result semantics:** what value a source function returns, its source/IR type, and how a direct-call expression produces a logical result.
- **Physical ABI result transfer:** how the selected target ABI transports that logical result between caller and callee.
- **Smart Passing:** whether a Physical Passing Plan participates in the result/return boundary, or is restricted to call arguments.

The Windows x64 Int64 ABI proposal classifies the candidate scalar 64-bit result through RAX. The minimal IR proposal separately models a call-result SSA value and a function return terminator. The Smart Passing proposal explicitly leaves result/return participation open under SP-031 and gives argument-only PPP as its initial safe scope.

These facts are not contradictory. They are also not sufficient to close SP-031. In particular, a physical RAX classification does not establish source-level by-value semantics, call-result identity, result type correctness, or the compiler phase that extracts and validates the result.

**Conclusion:** the cleanest bounded architecture is to keep logical result semantics in the source/type/IR contracts and physical result transport in ABI lowering. If PPP is selected as argument-only, call-result extraction and function-return classification must be explicitly owned by ABI lowering and covered by independent verifier/conformance tests. This is an engineering recommendation, not an owner decision.

## 2. Evidence reviewed

- [Gate B Closure Decision Dependency Register](Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md)
- [Smart Passing Minimal Int64 Contract Proposal](Cyrastra_Gate_B_Smart_Passing_Minimal_Int64_Contract_Proposal_2026-12-22.md)
- [Int64 Source / IR / ABI / Smart Passing Cross-Contract Audit](Cyrastra_P1_01_Int64_Source_IR_ABI_Smart_Passing_Cross_Contract_Audit_2026-12-22.md)
- [Minimal IR Contract Proposal](Cyrastra_Gate_B_Minimal_IR_Contract_Proposal_2026-12-22.md)
- [Minimal Structural IR Contract Proposal](Cyrastra_Gate_B_Minimal_Structural_IR_Contract_Proposal_2026-12-22.md)
- [Int64 IR Type Profile Proposal](Cyrastra_Gate_B_Int64_IR_Type_Profile_Proposal_2026-12-22.md)
- [Windows x64 Int64 ABI Profile Proposal](Cyrastra_Gate_B_Windows_x64_Int64_ABI_Profile_Proposal_2026-12-22.md)
- [P1-01 Frontend-to-IR Implementation Contract Proposal](Cyrastra_P1_01_Frontend_to_IR_Implementation_Contract_Proposal_2026-12-22.md)
- [P1-01 Call Graph, Effects and Termination Closure Audit](Cyrastra_P1_01_Call_Graph_Effects_and_Termination_Closure_Audit_2026-12-22.md)

All reviewed proposals remain Draft / Proposed. This audit does not promote them to normative authority.

## 3. Boundary-by-boundary responsibility

| Boundary | Required invariant | Owning contract/phase | Closure still required |
|---|---|---|---|
| Source function result | A function's declared result category/type and return operand semantics are explicit. | Gate A GA-04, GA-05, GA-09, GA-10, GA-12 | Approve result-type inventory and exact return grammar/semantics. GA-05 remains blocking. |
| Source call expression | A direct call resolves to one callee; its result exists only when the logical signature has a result. | Gate A GA-06, GA-07, GA-14 | Approve call syntax, argument domain, call evaluation and result expression semantics. |
| Typed frontend | Each function and call carries the resolved logical result type and provenance. | Frontend-to-IR/VLU contract | Define the exact validated facts and rejection conditions; do not infer a type from LLVM. |
| Logical IR call | A result-bearing call defines exactly one typed SSA result; a no-result call defines none. | IR-002/004/005; minimal structural IR proposal | Approve operation/result schema, identity domains, and verifier rules. |
| Logical function return | Return terminator carries a value matching the enclosing logical result type, or no value for an approved no-result signature. | IR-004/005 and TYPE signature contract | Approve no-result representation and return opcode/schema; reject mismatches. |
| ABI result classification | Logical result type and target profile determine physical return classification. | ABI-001/002/006 and Windows x64 ABI profile | Approve source-to-IR mapping, target profile identity and exact classification input. |
| Caller-side extraction | The call's physical result is converted into the logical IR call-result value without changing its logical type/value. | ABI lowering + semantic-preservation verifier | Define the lowering and proof/check that physical result extraction matches the logical signature. |
| Callee-side placement | The logical return value is emitted using the ABI result classification for the same signature/profile. | ABI lowering + target verifier | Define the lowering and verify caller/callee agreement. |
| Smart Passing | Explicitly state whether PPP covers arguments only or arguments plus result/return. | SP-031 | Owner must select scope; argument-only and result-inclusive models must not be conflated. |
| PPP validator | If result transfer is in PPP scope, validate result-side mapping; otherwise ensure PPP cannot claim ownership of it. | Compiler-owned PPP validator | Define exact validation obligations after SP-031 selection. |

## 4. What the current proposals establish — and what they do not

### 4.1 Logical IR

The minimal structural IR proposal requires:
- a direct call to carry ordered logical argument values;
- a result-bearing call to define one result SSA value;
- that result's Type to match the callee's logical result Type;
- a return terminator to return a value compatible with the function result Type;
- no dummy SSA value for a no-result call.

This is a coherent logical model. It does not settle the concrete opcode schema, source no-result semantics, or physical result lowering.

### 4.2 Windows x64 ABI

The candidate Windows x64 profile classifies a scalar signed 64-bit result through RAX. It also distinguishes the logical signature from physical classification.

That classification is conditional on an approved source/IR Int64 mapping and exact target ABI profile. It does not prove that the source language has approved Int64, that the source result is by-value, or that the caller/callee lowering is implemented.

### 4.3 Smart Passing

The Smart Passing proposal:
- allows a candidate identity plan for admitted Int64 call arguments;
- forbids the package from selecting physical registers/stack offsets or approving its own plan;
- leaves the ABI classifier mandatory for physical call emission;
- leaves call-result/return transfer open under SP-031.

Therefore, the current argument-only PPP candidate cannot be cited as evidence for result-side transfer. If the owner selects argument-only PPP, result handling must remain an explicit independent ABI-lowering responsibility.

## 5. SP-031 owner decision alternatives

| Option | Scope | Required contract |
|---|---|---|
| **A — Argument-only PPP** | PPP describes call arguments only. | State explicitly that call-result extraction and function-return placement are outside PPP and owned by ABI lowering. Define their logical-to-physical mapping and independent verification. |
| **B — PPP includes result/return** | PPP covers argument mappings plus call-result extraction and function-return placement. | Extend PPP schema, evidence, applicability predicate and validator to represent result-side mapping. Define caller/callee symmetry and result provenance. |
| **C — No PPP for P1-01** | ABI classifier directly owns all physical parameter/result classification for the bounded slice. | Define a strict compiler-owned applicability predicate and proof that every admitted type/operation is ABI-trivial. Define how future non-trivial types are prevented from bypassing Smart Passing. |

**Engineering recommendation:** Option A is the narrowest boundary consistent with the current minimal PPP proposal. It avoids making a semantic argument identity plan responsible for an ABI result path it does not currently model. Option C may be simpler for a genuinely trivial slice but changes the architectural decision and requires an explicit owner-approved bypass policy. Option B is viable only if result-side PPP has a concrete need and a separately specified validator contract.

No option is selected by this audit.

## 6. Required invariants for any selected option

1. Source Type identity, logical IR Type identity, LLVM representation and physical ABI classification remain distinct domains.
2. A call-result SSA definition exists if and only if the approved logical signature has a result in the admitted profile.
3. The call-result Type matches the resolved callee's logical result Type.
4. A function return value matches the enclosing function's logical result Type.
5. The caller and callee use the same selected target ABI profile and compatible logical signature.
6. Physical result extraction/placement cannot silently change the logical value or signed interpretation.
7. Provenance for the source call, callee signature and returned value remains available to diagnostics and verification.
8. No-result behavior is explicit; a dummy value, hidden result pointer or implicit Unit/Void/Never equivalence must not be invented.
9. Unknown or stale type/ABI/effect facts fail closed; the compiler does not emit a physical call or return on guessed semantics.
10. If the admitted call can diverge, throw, unwind, cancel or require cleanup, the control-flow/effect contract must represent that behavior; a normal return cannot be fabricated after it.

## 7. Conformance matrix required after approval

| Test family | Positive case | Negative case |
|---|---|---|
| Logical signature | Result-bearing function has one valid result Type. | Missing/invalid result Type or unsupported result category. |
| Call-result definition | Result-bearing direct call defines one SSA value of the callee result Type. | Missing result definition, duplicate definition, or wrong Type. |
| No-result call | Approved no-result call defines no SSA result. | Dummy result Value or use of a nonexistent result. |
| Return validation | Returned Value matches enclosing function result Type. | Wrong Type, missing value, or extra value for a no-result signature. |
| ABI profile | Caller and callee classify the same approved result under the same target profile. | Mismatched profile, unsupported Type or inconsistent result classification. |
| Caller extraction | Physical return is materialized as the expected logical call-result SSA value. | Wrong register/class, wrong logical Type, or lost provenance. |
| Callee placement | Logical return is emitted using the approved physical result classification. | Caller/callee disagreement or invalid return lowering. |
| PPP scope | Selected PPP option validates exactly the boundaries it claims. | Argument-only PPP claims result coverage, or result-inclusive PPP omits result evidence. |
| Semantic preservation | Source/IR logical result is preserved across call and return lowering. | Changed value, type identity or signed interpretation. |
| Effects/termination | Admitted normal-returning call reaches a valid return terminator. | Non-returning/exceptional call followed by fabricated normal return. |

These are fixture families, not existing tests. No source fixtures should be authored until Gate A grammar/type rules are approved.

## 8. Required edits before implementation authorization

1. Record SP-031 owner choice in the canonical Gate B dependency register.
2. If Option A is selected, amend the ABI and minimal IR contracts to name ABI lowering as owner of caller extraction and callee result placement, with verifier obligations.
3. If Option B is selected, extend the PPP record and validator contract with result-side mapping, evidence and invalidation.
4. If Option C is selected, specify the ABI-only applicability proof and fail-closed behavior; do not treat it as an implicit fallback.
5. Close GA-05 source type identity/value semantics and its source-to-IR mapping.
6. Close no-result semantics (GA-10), call/return grammar and effects/termination.
7. Add conformance tests only after the above decisions are normative.

## 9. Status and non-claims

- SP-031 remains Open.
- GA-05 remains Open / blocking.
- Gate A and Gate B remain Open.
- No PPP scope option is selected.
- No source type or source by-value/address-identity rule is approved by this audit.
- No result-lowering implementation, ABI classifier, PPP validator or source-to-object conformance is claimed.
- Existing LLVM IR → COFF fixtures remain backend/toolchain evidence only.
- Compiler implementation progress remains 1/10 (10%).

## 10. Changelog

- **2026-12-22:** Added focused result/return transfer closure audit. Separated logical result semantics, physical ABI result transfer and Smart Passing scope; enumerated SP-031 options and downstream invariants. No owner decision or implementation status changed.


## 11. SP-031 scope clarification after primary-text review — 2026-12-23

A primary-text reread of CYR-DOC-0074 §18 confirms that SP-031 asks whether Smart Passing may optimize **non-call transfer boundaries** (returns, aggregates, closure/task captures). The earlier options in §5 remain useful architecture alternatives, but must be read with this narrower owner boundary:

- Logical call-result SSA creation belongs to the logical IR call/result contract (IR-005 and CYR-DOC-0089/0094).
- Physical caller-side result extraction and callee-side result placement belong to ABI classification/lowering (ABI-008 and CYR-DOC-0095 §§8, 11).
- Logical source return/result semantics and ownership remain source-language/type responsibilities (GA-05/GA-09 and their owning authorities).
- SP-031 decides whether Smart Passing additionally optimizes non-call return/result transfers; it does not, by itself, transfer all physical result work to PPP.
- If argument-only PPP is selected, ABI lowering still owns physical call-result extraction and callee result placement. If PPP is proposed for a non-call return transfer, SP-031 plus the applicable PPP schema/evidence/validator decisions must explicitly cover it.

This clarification supersedes any reading of §§1, 3, 5 or 8 that treats SP-031 alone as the owner of all call-result extraction. SP-031 remains Open; no option is selected.
