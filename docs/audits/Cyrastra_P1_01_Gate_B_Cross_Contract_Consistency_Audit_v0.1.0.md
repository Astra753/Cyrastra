# Cyrastra P1-01 — Gate B Cross-Contract Consistency Audit

**Document ID:** CYR-P1-01-GATE-B-CROSS-CONTRACT-AUDIT  
**Version:** 0.1.0  
**Status:** Audit and recommendations; no Gate B decision approved  
**Authority:** CYR-SPEC-P1-01 v0.1.0; Gate A owner register; CYR-DOC-0089/0094/0095/0091/0083/0074/0084/0088 v0.2  
**Created:** 2026-12-24  
**Gate:** A Open; B Open

## 1. Purpose and scope

This audit checks whether the existing bounded P1-01 proposals for logical IR types, Windows x64 ABI classification and Smart Passing can form one coherent contract after Gate A is closed.

Reviewed:
- `Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md`;
- `Cyrastra_Gate_B_Int64_IR_Type_Profile_Proposal_2026-12-22.md`;
- `Cyrastra_Gate_B_Windows_x64_Int64_ABI_Profile_Proposal_2026-12-22.md`;
- `Cyrastra_Gate_B_Smart_Passing_Minimal_Int64_Contract_Proposal_2026-12-22.md`;
- `Cyrastra_P1_01_GA05_Closure_Worksheet_v0.1.0.md`;
- `Cyrastra_P1_01_Grammar_Consistency_Audit_v0.1.0.md`;
- the Gate A and Gate B primary-decision dependency records.

This is a contract consistency audit, not an implementation specification. It does not approve an opcode, IR schema, Type identity, ABI profile, PPP schema, or source-language rule.

## 2. Executive result

The three proposals have a sound high-level separation:

1. Source semantics define logical type identity and value/call behavior.
2. Cyrastra IR preserves logical values, signatures, resolved call identity and provenance.
3. ABI classification maps logical signatures to a target-specific physical contract.
4. Smart Passing may propose semantic-to-carrier transformations only when independently justified; it cannot replace ABI classification or approve its own proposal.
5. LLVM lowering consumes validated contracts and must not redefine source semantics.

No direct contradiction was found in that separation. However, the current proposals are not jointly closable because several shared boundaries are still Open, and one important terminology boundary needs to be made explicit before an implementation contract is drafted.

## 3. Findings

### GB-X-01 — Gate A is a hard prerequisite for logical Type identity

**Severity:** Blocking

The IR type proposal correctly treats its signed 64-bit primitive as conditional on GA-05. The source Type identity, IR Type identity, LLVM carrier and ABI class must remain distinct.

The word `Int64`, an LLVM `i64` carrier, or a Windows 64-bit register does not independently establish:
- source-level type identity;
- signed mathematical value semantics;
- permitted source expressions;
- alias policy;
- exact source/IR compatibility.

**Required closure evidence:** approved GA-05 clause, source-to-IR mapping, type equality rule and verifier fixtures. Until then TYPE-003 and dependent IR/ABI mappings remain Open.

### GB-X-02 — The logical IR contract must not encode physical ABI facts

**Severity:** Required invariant

The IR and ABI proposals agree that logical signatures contain ordered logical parameter/result types and that register assignments, stack offsets, shadow space, LLVM calling-convention details and physical preservation obligations belong to the target ABI layer.

**Recommendation:** make this a normative invariant in the IR/ABI boundary:
- target-independent IR contains no physical register or stack-slot assignment;
- ABI lowering produces a separate physical signature/classification tied to an exact target profile identity/version;
- changing the target profile invalidates physical classifications without changing logical Type identity or source signatures.

This is a proposed contract clarification, not an approval of the concrete Windows profile.

### GB-X-03 — Call operation, call effects and normal return are separate facts

**Severity:** Blocking

A valid direct-call reference, exact arity/type correspondence and a result Type do not prove that the callee returns normally. Acyclic call graphs do not prove absence of panic, unwind, divergence or external effects.

The current proposals correctly state that Smart Passing must not infer purity or non-divergence. The IR proposal still needs an explicit owner decision on how the first profile represents or excludes exceptional/non-returning behavior.

**Required closure evidence:** Gate A decisions for evaluation order, call effects and termination; IR call/terminator semantics; verifier rules preventing a normal-return claim from being inferred solely from a call's result Type.

### GB-X-04 — Return values and call results need one consistent logical value model

**Severity:** Blocking

The IR type proposal requires call results and returns to match the logical function result Type. The Smart Passing proposal leaves SP-031 open as to whether the package covers call results/function returns or only call arguments.

**Recommendation:** keep the initial responsibility boundary simple:
- IR owns the logical call result and logical return value/terminator;
- the ABI classifier owns physical result classification;
- Smart Passing covers argument transformation only unless SP-031 is explicitly approved to include results;
- no Smart Passing plan may change the logical result Type or source return semantics.

This is a recommended default, not an owner decision.

### GB-X-05 — Place/ownership/Drop non-applicability cannot be inferred from scalar representation

**Severity:** Blocking for the proposed omission path

The Smart Passing proposal requires compiler-owned evidence that the admitted type and operation have no applicable borrow, ownership transfer, escape, retention, Drop or cleanup obligation. The GA-05 worksheet also separates this proof from the source type's signed width.

**Required closure evidence:** approved source construct/type inventory; explicit parameter initialization and call-boundary semantics; compiler-verifiable proof tied to the exact source/IR snapshot; independent validation and invalidation on dependency changes.

Do not remove Place/ownership verifier phases merely because the logical type is represented by LLVM `i64`.

### GB-X-06 — Smart Passing is optional for physical legality; ABI classification is not

**Severity:** Required invariant

The proposals consistently assign physical legality to the ABI classifier. The project has accepted a separate Smart Passing component architecture, but has not selected PPP placement, schema, validator API, applicability policy or result coverage.

**Recommendation:** keep the first implementation decision split:
- ABI classification is mandatory before physical call emission;
- PPP is conditional and may not override ABI results;
- if PPP is not selected for the first profile, record an explicit ABI-only path and its semantic preconditions;
- if PPP is selected, the compiler independently validates its proposal and evidence;
- unknown/stale evidence must not silently become an identity plan.

No PPP option is selected by this audit.

### GB-X-07 — ABI profile identity and toolchain identity must be separate but jointly fingerprinted

**Severity:** Required before physical emission

The Windows ABI proposal introduces a project profile identifier/version. The build/toolchain contracts separately identify LLVM, target triple, linker, SDK and deployment baseline.

**Recommendation:** the physical classification/build fingerprint should include both:
- ABI profile identity/version and target descriptor;
- relevant backend/toolchain identity and capability version.

A toolchain update must not silently mutate the project ABI profile; a project ABI change must invalidate dependent physical call artifacts even if LLVM is unchanged.

Exact fingerprint schema remains Open.

### GB-X-08 — Verifier responsibility must be layered and independently observable

**Severity:** Blocking for Gate B closure

The current proposals identify multiple validators but do not yet define one complete ordered verifier pipeline.

**Required separation:**
1. IR structural verifier: containment, identity uniqueness, valid definitions/uses, terminator placement.
2. Logical type/signature verifier: valid Type identities, exact parameter/result compatibility.
3. Call/effect verifier: resolved callee, ordered arguments, evaluation/effect and termination facts.
4. Place/ownership verifier or explicit profile-level non-applicability verifier.
5. ABI classifier/validator: supported physical classification for exact target profile.
6. Optional PPP validator: validates a package proposal but does not replace the preceding validators.
7. Backend precondition verifier: only accepted, current physical contracts reach LLVM lowering.

The exact phase order, diagnostic ownership and data structures must be reconciled with CYR-DOC-0089/0092/0095/0083/0088.

### GB-X-09 — Existing hand-authored LLVM fixtures are not source-to-IR or compiler ABI evidence

**Severity:** Evidence boundary

The current COFF/LLVM fixtures demonstrate selected backend and toolchain behavior using hand-authored LLVM IR. They do not prove:
- source Type mapping;
- Cyrastra logical signature construction;
- source call evaluation/effects;
- IR verifier correctness;
- ABI classification generated from Cyrastra source;
- Smart Passing applicability or validation.

The test strategy must preserve these evidence labels and add source-to-object fixtures only after Gate A/B closure.

## 4. Recommended minimal contract boundary

The following is a conceptual responsibility map, not an approved record schema or opcode list:

| Layer | Owns | Must not own |
|---|---|---|
| Source authority / typed frontend | Source Type identity, function/parameter semantics, name binding, evaluation order, call effects, return rules | LLVM types, registers, stack offsets |
| Logical IR | Function identity, logical signature, parameter definitions, SSA values, resolved direct-call target, ordered logical operands, logical result, return terminator, source provenance | Source grammar decisions, physical ABI placement |
| Logical IR verifier | Structure, definition/use integrity, Type/signature/call/return compatibility and required semantic facts | Trusting unverified producer flags |
| Place/ownership analysis | Required ownership facts or compiler-checkable bounded-profile non-applicability evidence | Inferring no-Drop solely from scalar carrier |
| ABI classifier | Versioned target-specific physical parameter/result classification and calling obligations | Changing logical Type identity or source passing semantics |
| Smart Passing | Optional validated semantic-to-carrier proposal under approved applicability evidence | ABI classification, source semantics, self-approval |
| LLVM backend | Lower validated logical/physical contracts to LLVM and COFF | Reinterpreting source or bypassing verifiers |

## 5. Gate B closure checklist

Gate B must not close until all applicable items have explicit owner-approved contracts and tests:

- [ ] Gate A source subset and detailed GA-05 contract approved.
- [ ] Logical Type identity, equality, scope and source mapping defined.
- [ ] Function/signature/parameter/result identity defined.
- [ ] Minimal IR containment, SSA definition/use and provenance rules defined.
- [ ] Direct-call identity, argument order, evaluation order and effects defined.
- [ ] Return and non-normal-exit behavior defined.
- [ ] Place/ownership/initialization/Drop applicability proven or represented.
- [ ] Windows x64 project ABI profile versioned and selected.
- [ ] ABI classifier inputs, outputs, unsupported cases and verifier defined.
- [ ] Smart Passing disposition recorded: selected PPP path or explicit ABI-only path.
- [ ] SP-031 result boundary explicitly resolved.
- [ ] Ordered verifier phases and failure diagnostics defined.
- [ ] Positive and negative IR fixtures cover every accepted invariant.
- [ ] Source-to-object tests are distinguished from hand-authored LLVM fixtures.
- [ ] Owner approval is recorded in canonical decision registers and the versioned P1-01 specification.

## 6. Non-decisions

This audit does not:
- approve the spelling `Int64` or its exact source Type identity/value contract;
- approve the proposed Windows x64 ABI profile identifier or version;
- choose a Smart Passing integration option;
- approve a PPP schema or package API;
- define an IR opcode catalogue or serialized schema;
- define panic/unwind/exception semantics;
- authorize Lexer/Parser, source-to-IR or ABI implementation;
- close Gate A or Gate B.

## 7. Recommended next work

1. Finish owner-facing GA-05 and GA-06…GA-16 decisions; no downstream document can replace them.
2. Reconcile the logical IR/Type/call/return contract text with the above responsibility boundaries.
3. Resolve the Place/ownership/Drop proof path.
4. Resolve ABI profile selection and toolchain tuple independently.
5. Record an explicit Smart Passing disposition, including SP-031.
6. Only after those closures, draft the normative Gate B change set and conformance fixtures.

## 8. Changelog

- **0.1.0 — 2026-12-24:** Initial cross-contract audit of bounded P1-01 IR, Windows x64 ABI and Smart Passing proposals. No owner decision or implementation approved.
