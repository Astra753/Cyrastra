# Cyrastra — Smart Passing / ABI / Place / IR Cross-Specification Audit — 2026-12-23

**Status:** Non-normative engineering audit. No owner decision, authority promotion or implementation permission.  
**Branch:** develop  
**Reviewed:** CYR-DOC-0074, 0083, 0089, 0090, 0094, 0095; Smart Passing Architecture Audit and Technical Register; P1-01 ICP-1 strategy-legality analysis.

## 1. Executive conclusion

The proposed responsibility split is internally coherent: language and semantic analyses determine Semantic Passing; Place/ownership and memory authorities supply facts; Smart Passing proposes a physical plan; a compiler-owned validator accepts or rejects it; ABI classification and backend legalization independently constrain physical realization.

No direct unconditional contradiction was established. The architecture is nevertheless not ready for implementation. Eight closure seams remain:

1. Exact package API and typed input/output ownership.
2. PPP-vs-ABI-only applicability and fallback.
3. Boundary between plan validator, Place verifier, IR verifier, ABI validator and backend legalization.
4. Distinction between physical address carrier and source Place/borrow/memory object.
5. Strategy legality and target policy ownership.
6. Argument versus result/return coverage (SP-031).
7. Plan identity, determinism, invalidation and incremental rebuild.
8. Testable internal package integration and linkage lifecycle.

The accepted internal bundled package architecture does not close these contracts and does not authorize a placeholder target.

## 2. Responsibility model — consistency check

| Concern | Correct owner | Smart Passing may do | Must not do |
|---|---|---|---|
| Source type and value semantics | Source type authority / GA-05 | Consume approved logical type facts | Define Int64, Copy, Move or source conversions |
| Place, ownership, borrow, initialization, Drop | Source ownership authority and 0083 | Consume validated facts and scoped non-applicability proof | Invent NoAlias, borrow, lifetime, ownership or Drop facts |
| Memory object, address, provenance, access | 0090 and source memory/unsafe authorities | Consume valid evidence where strategy needs it | Treat a physical carrier as source Place or manufacture provenance |
| Logical IR value/type/signature | 0089/0094/0095 | Reference stable identities | Rewrite logical type/signature to fit a preferred carrier |
| ABI classification | 0095 and selected target ABI profile | Respect classifier output | Assign registers/stack slots or redefine ABI |
| Physical strategy proposal | Smart Passing package | Propose a constrained PPP | Self-approve proposal or bypass semantic authorities |
| Plan acceptance | Compiler-owned validator | Supply evidence references | Use package-generated valid flag as proof |
| Machine legalization/emission | Backend / 0096 | Consume validated plan if selected | Override semantics or bypass target legality |

**Finding:** This split is consistently stated in 0074 §§4, 9, 12–13 and 0095 §§7, 17–19. It should be preserved as the design invariant.

## 3. Findings

### SPABI-01 — Package API ownership is still conceptual

0074 §11 explicitly says PPP is conceptual and does not approve schema, field names, serialization or package API. The Technical Register also says package API is open.

**Required closure:** define typed request/response and error model, ownership/lifetime of referenced facts, version compatibility, deterministic behavior, cancellation/failure behavior and whether the package is pure/in-process. The compiler must own all semantic fact production and final acceptance. The API must not expose mutable authority-bearing objects that the package can rewrite.

**Owner:** Smart Passing contract (0074) with frontend/IR owners for input identities.  
**Disposition:** Owner decision + targeted amendment; blocking.

### SPABI-02 — PPP versus ABI-only path is not selected

0074 describes proposal, validation, rejection and fallback. ICP-1 strategy analysis correctly states that no implicit ABI-only fallback is authorized. If PPP is selected but its proposal is unavailable/invalid, compilation cannot silently switch to an unapproved route.

**Required closure:** explicitly choose (a) PPP mandatory for a defined operation class, (b) PPP optional with separately approved ABI-only route, or (c) no PPP for P1-01. Define exact eligibility and fail-closed behavior for each. A fallback is a separately validated strategy, not an exception to semantic proof.

**Owner:** project owner / SP-008/010/011/013/014 and ABI-025.  
**Disposition:** Owner choice; blocking.

### SPABI-03 — Validation stages overlap in wording but not necessarily in authority

0074 §12 requires compiler-owned validation of semantic invariants, evidence, ABI, target and cleanup. 0083 §11.3 defines ownership-checked IR verification. 0090 §15 defines memory/pointer verification. 0094 §8 and 0095 §19 define type/ABI verification. 0096 owns backend legalization.

**Risk:** “compiler validator” can be read as a monolithic duplicate verifier, or conversely each verifier may assume another one has checked the same property.

**Required closure:** define a validation responsibility matrix. The PPP validator should orchestrate/consume authoritative verifier results and check plan-specific consistency; it must not replace Place, memory, type, IR or ABI verifiers. Every acceptance claim needs a producer, subject, snapshot, dependency set and failure result. Separate structural IR validity, ownership validity, memory validity, logical type/signature validity, ABI legality and backend legalization.

**Owner:** 0074 orchestrates plan acceptance; each domain spec owns its verifier.  
**Disposition:** Targeted amendments to 0074/0083/0089/0090/0094/0095/0096; blocking.

### SPABI-04 — Physical address carrier is not a source Place or Borrow

0074 §§6–7 distinguishes direct, stack and indirect physical strategies and explicitly says physical indirection does not imply source Borrow. 0083 defines Place as a semantic storage/access abstraction. 0090 separately defines Memory Object, address derivation and provenance. 0095 §7.3 forbids semantic inference from physical form.

**Finding:** The distinction is present and coherent. It needs to be enforced in the PPP schema and verifier interfaces, not just prose.

**Required closure:** distinct typed identities for logical value, source Place, memory object, address/provenance and physical carrier. An ABI-mandated indirect carrier may be physical-only; it must not create source Place, source Borrow, alias permission or user-observable address identity. Conversely, if source semantics expose an address, ABI indirection cannot stand in for source provenance proof.

**Owner:** 0083/0090 for semantic storage/address facts; 0095 for ABI carrier; 0074 for PPP mapping.  
**Disposition:** Add explicit identity-domain mapping; hard invariant.

### SPABI-05 — Strategy legality and policy ownership need a complete matrix

0074 §6 enumerates candidate strategy classes but says exact vocabulary/combinations and target capability model remain Open. The ICP-1 matrix narrows the current candidate: DirectValueIdentity only, no register assignment, stack-slot selection, indirect carrier, split/coercion, implicit temporary or elision. ABI classifier/backend own physical locations and legalization.

**Required closure:** define strategy legality by semantic mode × logical type/layout category × ABI profile × target capability × evidence availability. Keep policy preferences separate from legality. The package may rank only legal candidates; it cannot encode platform register names or stack layout as an authoritative decision. For ICP-1, retain the narrow candidate only if its prerequisites are approved.

**Owner:** 0074 + 0095 + 0096; source semantic owners define the semantic modes.  
**Disposition:** Owner decision and conformance matrix; blocking.

### SPABI-06 — Argument PPP must not imply result/return PPP

0074 §5 includes result transfer as a semantic operation, but the P1-01 analysis states SP-031 remains Open and recommends argument-only PPP as a possible narrow scope. 0095 §8 independently owns return classification; 0088 owns logical source-to-IR return preservation.

**Required closure:** decide whether PPP covers arguments only, arguments and results, or another explicit operation set. If argument-only, result extraction and callee return placement remain ABI/lowering responsibilities and must be validated independently. No argument evidence may be reused to prove return transfer.

**Owner:** SP-031; 0088/0089/0095 consume the selected boundary.  
**Disposition:** Owner choice; blocking for call/result implementation.

### SPABI-07 — Plan determinism and invalidation are not operationally specified

0074 §§11/14 require snapshot and target scoping, preservation and invalidation. 0095 §20 covers ABI cache validity. 0090 §12.3 covers memory/alias invalidation. The exact plan identity and dependency protocol remain open.

**Required closure:** specify whether identical normalized inputs and revisions produce the same plan; plan key components; schema/compiler/IR/target/ABI/backend version coupling; transitive evidence dependencies; invalidation after IR rewrite, type/layout change, ABI change, alias/Place mutation or backend capability change; and whether a stale plan is recomputed or rejected. No cross-snapshot reuse absent explicit compatibility proof.

**Owner:** 0074 for plan validity; 0085/0086 for frontend facts/snapshot; 0092 for optimization invalidation; 0095 for ABI cache identity.  
**Disposition:** Targeted amendments; blocking for incremental compilation.

### SPABI-08 — Accepted package architecture has no implementation lifecycle contract yet

The Architecture Audit records that the internal package boundary and bundled delivery are Accepted, while static linkage vs internal shared module, build integration and version coupling remain open. The current implementation has no Smart Passing target/API; the audit explicitly advises against a placeholder target.

**Required closure:** after API and authority closure, decide in-process linkage, build target boundaries, test ownership, version compatibility and packaging. The package should be separately testable and bundled with the compiler; it is not a user-installed tool or a separate compiler executable. Do not duplicate source semantic analyses inside the package.

**Owner:** project architecture decision + build system owner.  
**Disposition:** Defer implementation until SPABI-01…07 close.

## 4. ICP-1 bounded candidate — current safe interpretation

The current DirectValueIdentity proposal is not “pass everything in a register” and not “no ABI lowering”. It means only that Smart Passing introduces no additional semantic-to-carrier transformation before independent ABI classification.

For the bounded P1-01 candidate, the following remain prohibited unless separately approved and proven:
- Smart Passing register or stack-slot assignment.
- Creating an address or indirect carrier.
- Creating a temporary or changing storage identity.
- Splitting/coercing a logical value.
- Inferring Copy, Move, Borrow, NoAlias, non-escape or lifetime facts.
- Inferring purity, normal return, no panic/unwind or no runtime cleanup.
- Treating argument-only PPP as return proof.

The ABI classifier may still assign physical registers/stack locations and perform ABI-defined result handling. The backend may legalize the approved ABI representation. These are not Smart Passing decisions.

This is an interpretation of the current proposal, not owner approval of the source profile, PPP route or ABI profile.

## 5. Required closure order

1. AUTH-01 and source-level ownership/type/ABI/layout authority recovery or explicit replacement.
2. GA-05 and source call/return/effect/Place applicability decisions.
3. Stable source declaration → IR function → logical signature identity mapping.
4. ABI profile and classifier inputs/outputs in 0095.
5. Explicit PPP-vs-ABI-only choice and SP-031 result scope.
6. Typed package API and evidence protocol.
7. Validator/verifier responsibility matrix and fail-closed outcomes.
8. Strategy legality matrix and deterministic plan/invalidation contract.
9. Package build/linkage lifecycle.
10. Conformance tests and only then separately testable package implementation.

## 6. Status

- Internal bundled Smart Passing package architecture: **Accepted** at project level.
- Conceptual Semantic Passing / Physical Passing separation: documented proposal; source authorities remain unresolved.
- PPP schema/API/pipeline placement/validator interface: Open.
- PPP vs ABI-only route: Open.
- SP-031 result/return scope: Open.
- Strategy legality and target policy: Open.
- Source authorities CYR-DOC-0027/0075/0076: Unverified per current registry.
- v0.2 documents 0074/0083/0089/0090/0094/0095: Draft / Proposed per registry.
- No Smart Passing target/API/implementation/tests authorized by this audit.
- Gate A/B remain Open; compiler milestone progress remains 1/10 (10%).

## 7. Changelog

- **2026-12-23:** Audited Smart Passing, Place/ownership, memory/provenance, IR, type/layout and ABI responsibility boundaries. No unconditional direct contradiction found; eight closure seams recorded. No normative status or owner decision changed.
