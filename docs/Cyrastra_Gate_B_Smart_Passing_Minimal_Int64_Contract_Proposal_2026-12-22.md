# Cyrastra Gate B — Smart Passing Minimal Int64 Contract Proposal — 2026-12-22

**Status:** Draft / Proposed — conditional on Gate A and Gate B owner decisions  
**Scope:** Candidate P1-01 direct-call boundary for the proposed signed `Int64`-only profile  
**Primary authority:** CYR-DOC-0074 v0.2 (Draft / Proposed; original v0.1 owner-declared lost)  
**Related:** GA-05 bounded Int64 source contract; Gate B Int64 IR type profile; Windows x64 Int64 ABI profile; CYR-DOC-0083/0088/0092/0094/0095.

## 1. Purpose and status boundary

This proposal specifies the smallest Smart Passing contract worth considering for the bounded P1-01 call profile. It translates the conceptual requirements in CYR-DOC-0074 §§4, 9, 11–14 into a conditional, reviewable candidate.

It does not approve the source-level `Int64` type, its passing semantics, the PPP schema, package API, pipeline placement, or compiler validator. It does not close SP-001, SP-008…SP-015, SP-020, ABI-025, or any Gate B decision. It does not claim that a Smart Passing package or compiler integration exists.

## 2. Preconditions — all must be established

The candidate identity plan is applicable only if all of the following are approved and mechanically represented by authoritative compiler analyses:

1. GA-05 approves one canonical signed fixed-width 64-bit `Int64` source type and its value semantics.
2. The source contract explicitly approves the parameter passing mode as plain by-value scalar transfer, with no user-visible object identity or address identity at the call boundary.
3. The source contract explicitly establishes no ownership transfer, borrow, reference, pointer, destructor/Drop, custom copy behavior, or cleanup obligation for this type in the bounded profile.
4. The frontend and logical IR identify the exact resolved callee, ordered arguments, logical parameter/result types, and call provenance.
5. The call is a fixed-prototype direct call under the bounded source profile; no variadic, indirect, foreign, callback, or dynamically dispatched call is involved.
6. Required evaluation order and call effects are already established by the source/IR contract. Smart Passing does not infer purity, non-divergence, or absence of exceptional behavior.
7. The target descriptor selects the exact proposed Windows x64 ABI profile version, and the ABI classifier independently returns supported classifications for all parameters and the result.
8. Place/ownership analysis either supplies the required facts or an approved, checkable non-applicability proof for this exact type and operation.

If any precondition is missing, stale, conditional, failed, or unknown, the identity plan is not eligible. The compiler must not manufacture a passing mode or treat the word “scalar” as proof.

## 3. Proposed responsibility split

| Component | Owns | Must not do |
|---|---|---|
| Source/type/ownership analyses | Semantic passing mode, type identity, Place/ownership/Drop applicability and call semantics | Delegate language semantics to Smart Passing |
| Logical IR | Resolved call identity, ordered logical operands, logical signature/result and provenance | Store physical registers or stack offsets |
| Smart Passing package | Propose the bounded semantic-to-carrier identity strategy; cite evidence and dependencies | Choose ABI registers, alter logical mode, infer NoAlias/non-escape, or approve its own plan |
| ABI classifier | Derive physical parameter/result classification from logical signature + exact target profile | Change source type or semantic passing mode |
| Compiler PPP validator | Independently accept/reject the proposal against current IR, evidence, ABI and backend capability | Trust a package “valid” flag |
| LLVM/backend lowering | Legalize and emit only accepted physical contracts | Bypass validation or reinterpret source semantics |

The ABI classifier is mandatory for physical call emission whether or not PPP is used. Smart Passing does not replace ABI classification.

## 4. Candidate identity-plan semantics

If all preconditions hold, Smart Passing may propose a canonical **DirectValueIdentity** strategy for each admitted logical `Int64` call argument:

- one logical argument maps to one same-typed physical value carrier at the semantic/ABI boundary;
- no address-taking, indirection, temporary materialization, aggregate split, coercion, copy, move, borrow, ownership transfer, or storage reuse is introduced;
- no logical value is duplicated or dropped;
- argument order and evaluation order are unchanged;
- the logical result remains the callee's declared logical result type;
- the plan does not assign RCX/RDX/R8/R9, stack offsets, shadow-space slots, RAX, or LLVM attributes. Those are ABI/backend outputs.

“Identity” here means no additional Smart Passing transformation between the already-resolved logical argument and the ABI classifier's input. It does not mean the physical register/stack representation is identical to an SSA value, and it does not mean no backend lowering is required.

The bounded plan may cover call arguments and the logical call-result boundary only if SP-031 is explicitly resolved to include those boundaries. Otherwise its initial scope is limited to call arguments, with result handling owned by ABI lowering. The proposal does not silently settle SP-031.

## 5. Conceptual minimum PPP record

The first implementation should use an in-memory typed record, not a persisted interchange format. The following is a conceptual field inventory, not an approved serialization schema or field naming:

| Field group | Minimum information |
|---|---|
| Identity | Plan identity; schema version; compilation snapshot/revision |
| Operation | Exact logical call operation ID; resolved callee declaration/function ID; source provenance |
| Signature | Logical function signature identity; ordered argument Value IDs and Type IDs; result Type ID |
| Semantic facts | Authoritative semantic passing mode ID; approved type/profile applicability proof; Place/ownership/Drop non-applicability proof or required facts |
| Strategy | `DirectValueIdentity`; ordered one-to-one argument-to-carrier mapping; explicit absence of Smart Passing-created temporary/address/split/coercion |
| Target context | Target triple; project ABI profile ID/version; layout environment identity; backend capability context |
| Evidence | Producer identity, subject, revision, validity scope and dependency fingerprint for every relied-on fact |
| Validation linkage | Pending/accepted/rejected state owned by compiler; validator result; rejection category; fallback relation if any |

The package may return a proposal record, but it must not be able to set the compiler-owned accepted state. The compiler validator should produce a separate validation result tied to the exact proposal and snapshot.

No JSON schema, stable package ABI, external serialization, global ID allocator, or cache persistence is proposed for P1-01.

## 6. Required evidence and applicability predicate

The compiler should evaluate an explicit predicate equivalent to:

`EligibleIdentityPlan(call, snapshot, target) = P1 && P2 && P3 && P4 && P5 && P6 && P7 && P8`

where P1–P8 are the preconditions in §2. This expression is explanatory; no concrete API or executable predicate syntax is selected.

Minimum evidence records:

| Evidence | Producer | Required scope |
|---|---|---|
| Approved source type and passing-mode contract | Gate A-approved source specification / type checker | Exact Type identity and parameter position |
| Logical call signature | Name/type resolution + logical IR verifier | Exact call and callee revision |
| Argument/result type equality | Type checker / IR verifier | Each ordered argument and declared parameter/result |
| Place/ownership/Drop applicability | Ownership/Place analysis or approved profile-level proof | Exact type, operation and admitted feature profile |
| Evaluation/effect facts | Source semantics and IR effect contract | Exact call; no unsupported purity/divergence assumption |
| ABI profile/classification | ABI classifier | Target, profile version, logical signature |
| Backend capability | Backend target query | Selected target/features and lowering version |
| Provenance/revision | Frontend/IR provenance and compilation snapshot | Exact source/IR snapshot |

An absence of ownership-bearing features in a proposed grammar document is not by itself a proof. The approved Gate A type/construct inventory and compiler's typed semantic representation must jointly establish the precondition.

## 7. Compiler validation obligations

The validator must independently verify:

1. The proposal references an existing, well-formed logical call in the current IR snapshot.
2. The callee is the exact resolved direct function identity.
3. Ordered argument count and logical Type IDs match the callee signature.
4. The approved semantic passing mode is present and matches the proposal's allowed mode.
5. The type and non-applicability evidence is authoritative, complete, current, and scoped to the exact operation.
6. No Place/ownership/borrow/initialization/Drop obligation has been omitted where the approved profile requires one.
7. No plan-created temporary, address, copy, move, borrow, split, coercion, or storage reuse exists in the identity mapping.
8. The ABI classifier has independently accepted the logical signature under the exact target/profile version.
9. Backend capability and legalization requirements are satisfied.
10. The plan's snapshot and all dependency fingerprints remain current.
11. The plan does not claim purity, non-divergence, non-escape, NoAlias, or other unrelated semantic facts.
12. The call result is handled according to the separately approved SP-031 / ABI result boundary.

A package-generated boolean or self-authored evidence is insufficient. Validation is performed by the compiler or by compiler-owned verifiers whose results it checks.

## 8. Failure, unknown evidence, and fallback

The candidate default is **reject the identity proposal and use no Smart Passing transformation** when a precondition is not established.

That does not automatically mean the compiler may emit a physical call. The compiler may proceed only if a separate, approved direct ABI path exists and independently satisfies the logical/ABI/backend contracts. If no such path is approved, compilation stops with a structured diagnostic.

| Condition | Required behavior |
|---|---|
| Missing/unknown semantic mode | Reject proposal; do not infer by-value |
| Missing ownership/Place proof | Reject proposal; request required analysis or fail bounded profile |
| Stale evidence/snapshot mismatch | Invalidate and recompute; never reuse |
| Type/signature mismatch | Reject as malformed or semantically invalid |
| ABI profile unsupported/mismatch | Reject physical lowering |
| Backend cannot legalize | Reject this strategy; fallback only to an independently validated strategy |
| Validator internal failure | Fail closed; do not mark accepted |
| No valid fallback | Stop compilation with attributable diagnostic |

Whether a direct ABI-only fallback path is allowed is an owner decision coupled to SP-013/SP-014/SP-020 and ABI-025. This proposal does not silently select Option B from the prior ABI document.

## 9. Plan invalidation

At minimum, invalidate/revalidate the plan when any of these change:
- callee identity, call operands/order, logical signature, parameter/result Type IDs;
- semantic passing mode or type profile approval/version;
- Place/ownership/borrow/initialization/Drop applicability facts;
- source or IR snapshot, source provenance, or compilation-unit identity;
- evaluation order, CFG, call effects, divergence/exception/cleanup classification;
- target triple, ABI profile identity/version, ABI classification, layout environment;
- backend capability, target features, legalization rules;
- PPP schema/version or any evidence dependency fingerprint.

An optimization pass may preserve a plan only with an explicit preservation proof covering every dependency it mutates. If it cannot prove preservation, it invalidates the plan. Reusing an SSA ID or keeping an instruction in the same position is not sufficient.

## 10. Package boundary and delivery model

The project-level architecture of Smart Passing as a separate internal system package bundled with the compiler is accepted. This proposal does not prescribe a public library, plugin, dynamic-loading boundary, separate process, network service, or user-installable package.

Candidate internal API shape, purely conceptual:
- input: immutable call-context view + authoritative evidence handles + target/profile context;
- output: untrusted PPP proposal or a structured “not applicable / cannot propose” result;
- compiler service: validates proposal and owns accepted/rejected state;
- no direct mutation of logical IR or source semantic facts by Smart Passing.

The exact language/API, ownership of data structures, error transport, memory lifetime, threading, package versioning and pass-manager integration remain SP-009/SP-010/SP-011/SP-014 decisions.

## 11. Minimal conformance matrix

### Positive tests (after owner approval and implementation)
1. One-argument Int64 direct call produces one-to-one identity argument mapping.
2. Four-argument call preserves positional logical argument order.
3. Five-/six-argument calls preserve logical order; ABI classifier independently assigns stack positions.
4. Callee and caller logical signatures agree.
5. The ABI classifier's profile identity/version is preserved in validation context.
6. A valid plan is accepted only for its originating snapshot.
7. Equivalent immutable snapshots produce deterministic equivalent proposals.

### Negative tests
1. Semantic passing mode absent, unknown or not by-value.
2. Int64 source contract or no-Drop/non-reference property not approved.
3. Ownership/Place applicability evidence absent or stale.
4. A parameter Type ID differs from the corresponding logical argument.
5. Wrong callee identity or stale declaration reference.
6. Plan adds an address, temporary, copy, move, borrow, coercion or split.
7. ABI profile ID/version mismatch.
8. Unsupported target/backend capability.
9. Evidence claims NoAlias/non-escape/purity not supplied by an authoritative producer.
10. Plan reused after call/signature/CFG/effect/target/evidence mutation.
11. Package tries to mark its own proposal accepted.
12. Validator failure or no legal fallback.

These are test requirements, not implemented tests. Existing hand-authored LLVM IR → COFF fixtures do not test this Smart Passing contract.

## 12. Decision mapping

| Decision | Candidate resolution in this proposal |
|---|---|
| SP-001 | Not resolved globally; identity path requires one exact owner-approved semantic mode |
| SP-008 | Minimal in-memory PPP conceptual record only; serialized schema remains Open |
| SP-009 | Internal bundled package boundary; API remains Open |
| SP-010 | Candidate invocation at resolved direct-call boundary; exact per-call/per-value policy remains Open |
| SP-011 | Evidence handles with producer/scope/revision/dependency identity; concrete protocol remains Open |
| SP-013 | Missing/unknown/stale evidence rejects identity plan; fallback policy remains Open |
| SP-014 | Compiler-owned validator independently checks proposal; exact interface and diagnostic taxonomy remain Open |
| SP-015 | Invalidate on any changed dependency; pass-manager integration remains Open |
| SP-020 | ABI classifier owns physical classification; exact profile decision remains separately Open |
| ABI-025 | Conditional validator handoff only if PPP is selected; exact ABI/PPP interface remains Open |
| SP-031 | Call-result/return transfer scope remains Open; initial safe option is argument-only PPP |

## 13. Owner decisions required

The owner must explicitly decide:
1. Whether GA-05's plain scalar/by-value/no-Drop/no-reference semantics are approved.
2. Whether PPP is mandatory for the bounded direct-call slice or an ABI-only path is permitted.
3. Whether the identity plan covers call arguments only or also call results/return transfer.
4. Whether the proposed minimal in-memory record is sufficient for the first implementation.
5. Which unknown-evidence failure mode is required, and whether a conservative ABI-only fallback is permitted.
6. Whether the compiler's validator is a distinct pass/service or a verifier phase owned by ABI lowering.

Until these decisions are recorded, no Smart Passing API or implementation should be started.

## 14. Status

Draft / Proposed only. GA-05, Gate A and Gate B remain Open. SP-001…SP-032 remain as recorded in CYR-DOC-0074 unless explicitly closed by an owner decision. No PPP schema, Smart Passing package API, compiler validator, ABI lowering, or source-to-object compiler implementation is claimed.


## 15. D12 route decision reconciliation — 2026-12-25

The owner-delegated bounded D12 decision [CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001](decisions/CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001_ICP1_Windows_x64_ABI_and_ABI_only_Route_v0.1.0.md) selects the explicit ABI-only route for ICP-1. The exact Int64 by-value argument/result profile has no additional Smart Passing strategy choice after source/logical semantics and the Microsoft x64 ABI classifier are fixed. No DirectValueIdentity PPP is required or produced for this profile; ABI classification and compiler validation remain mandatory.

The no-call route is rejected because direct same-unit calls are admitted by ICP-1. This is not an implicit fallback: ABI-only is the selected route. Smart Passing remains a separate shipped internal package for future profiles with genuine strategy choices. SP-031 remains Open globally; ordinary call-result extraction and callee result placement remain ABI responsibilities.

This proposal's PPP schema/API/validator candidates are not approved for ICP-1. They remain future-profile design material. No package implementation, PPP validator or ABI implementation is claimed.
