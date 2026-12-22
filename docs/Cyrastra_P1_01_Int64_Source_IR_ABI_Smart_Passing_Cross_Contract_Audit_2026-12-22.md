# Cyrastra P1-01 Int64 Source / IR / ABI / Smart Passing Cross-Contract Audit — 2026-12-22

**Status:** Audit / Proposed follow-up — no owner decision or implementation status changed  
**Scope:** Four linked bounded P1-01 proposals, plus their Gate A/Gate B and existing frontend/IR/Place/ABI dependencies  
**Reviewed artifacts:**
- `Cyrastra_GA05_Bounded_Int64_Source_Type_Contract_Proposal_2026-12-22.md`
- `Cyrastra_Gate_B_Int64_IR_Type_Profile_Proposal_2026-12-22.md`
- `Cyrastra_Gate_B_Windows_x64_Int64_ABI_Profile_Proposal_2026-12-22.md`
- `Cyrastra_Gate_B_Smart_Passing_Minimal_Int64_Contract_Proposal_2026-12-22.md`
- CYR-DOC-0074 v0.2, CYR-DOC-0083 v0.2, CYR-DOC-0084 v0.2, CYR-DOC-0088 v0.2, CYR-DOC-0089/0094/0095 and Gate B dependency/reconciliation documents.

## 1. Executive result

No direct contradiction was found in the four proposals' core separation of concerns:

1. Source `Int64` identity and value semantics are source-language decisions.
2. Cyrastra IR has a target-independent signed 64-bit logical type and logical function signature.
3. The Windows x64 ABI classifier derives a separate physical signature from the logical signature and an explicit versioned target profile.
4. Smart Passing may propose a semantic-to-carrier strategy but does not assign physical registers/stack slots.
5. The compiler, not the package, owns PPP validation and acceptance.
6. LLVM `i64` is a backend carrier, not the source or IR type authority.

The chain is conceptually coherent but **not yet decision-closed**. The principal blockers are source-level by-value semantics, exact representation-preservation evidence, the ownership/Place non-applicability proof, the PPP-vs-ABI-only owner choice, and the result/return boundary under SP-031.

No Gate A/Gate B decision is closed by this audit.

## 2. Cross-contract consistency matrix

| Boundary | Source proposal | Consumer proposal | Audit result |
|---|---|---|---|
| Source identity → IR Type | One canonical signed Int64; distinct source identity | One signed 64-bit logical IR primitive with explicit source mapping | Consistent, provided source Type identity is carried as provenance and not replaced by numeric IR Type ID |
| Type width/signedness | 64-bit signed mathematical domain | IR preserves signedness/width; LLVM carrier candidate is `i64` | Consistent at type level; exact representation/value-preservation proof remains open |
| Function signature | Explicit parameter/result annotations | Ordered logical Type IDs and result Type ID | Consistent; exact source grammar and annotation syntax remain Gate A blockers |
| Direct call | Resolved direct callee, ordered arguments, exact type match | IR direct call with resolved callee and ordered logical operands | Consistent; concrete call grammar, evaluation order and call effects still require source authority |
| Source passing mode → Smart Passing | Source proposal calls Int64 plain scalar and says pass/return preserves logical value | PPP preconditions require explicit plain by-value mode and no address identity | **Incomplete evidence:** source proposal does not yet state a separately approved formal parameter passing-mode rule or a complete observable-address exclusion proof |
| Ownership/Place/Drop → PPP | Candidate no Drop/reference/ownership payload; pointer/reference operations excluded | PPP requires authoritative operation-scoped proof or facts | Consistent in intent, not yet proven; absence of grammar constructs alone is insufficient |
| Logical IR → ABI | IR excludes physical register/stack data | ABI derives physical signature from logical signature + versioned profile | Consistent |
| ABI parameter passing | Signed Int64 integer-class, positional registers then stack | PPP preserves logical order and defers placement | Consistent; physical classification must be performed independently for every call |
| ABI result → IR call result/return | Source permits Int64 function result | IR has logical call result and return type; ABI returns scalar result in RAX | **Boundary ownership incomplete:** physical result classification exists, but PPP result/return participation is intentionally open under SP-031 |
| PPP proposal → compiler validation | Package proposes, cannot approve itself | Compiler-owned validator checks exact snapshot, evidence, ABI and backend | Consistent |
| Unknown/stale facts | No source semantics may be inferred | Identity plan rejected; no physical call absent independently approved path | Consistent and fail-closed |
| Backend mapping | LLVM i64 candidate only | ABI profile does not select LLVM enum/attributes or exact data layout | Consistent; LLVM lowering remains open |
| Tests/evidence | Abstract tests only until grammar approval | Manual LLVM fixtures are backend smoke tests only | Consistent; no source-to-object conformance evidence exists |

## 3. Findings requiring resolution

### F-01 — Source by-value semantics is not explicit enough

The GA-05 proposal §3.2 proposes a plain scalar without user-visible object identity, Drop, embedded references or ownership-bearing payload, and says passing/returning preserves the logical integer value. The Smart Passing proposal §2.2 additionally requires an explicitly approved *plain by-value scalar transfer* and absence of user-visible address identity at the call boundary.

These are compatible intentions, but the latter cannot yet be cited as a closed source rule. GA-05 §3.2 also says storage address identity and pointer exposure are not defined. The source contract should explicitly state, as a proposed bounded rule, that P1-01 parameter binding and function result transfer are by-value logical-value transfers, and that no admitted source construct can observe parameter/result storage address identity. This remains an owner decision, not a fact inferred from the current proposal.

**Required closure:** GA-05 owner decision plus an explicit source contract clause. If rejected, Smart Passing's identity plan is inapplicable and Place/ownership analysis must be expanded.

### F-02 — Signed integer representation mapping needs a preservation proof

GA-05 §3.1 defines the mathematical domain `−2^63 … 2^63 − 1` but leaves two's-complement representation as an open language-visible decision. The IR proposal maps the logical signed 64-bit type to LLVM `i64` as a backend carrier candidate. This is not a contradiction: the language may define mathematical values independently of physical representation.

However, the implementation contract must prove that source-to-IR and IR-to-LLVM mappings preserve every value and the signed interpretation at all admitted boundaries. Do not silently turn the LLVM bit pattern into the source type definition. The ABI transfer is bitwise register/stack transport; source-value interpretation belongs to the language/backend mapping contract.

**Required closure:** approve either a representation-independent source semantic model with a formal LLVM lowering preservation obligation, or an explicit representation rule. Keep LLVM attributes/data layout/backend details in their proper specs.

### F-03 — Place/ownership non-applicability must be a typed proof, not a grammar inference

The four proposals agree that “scalar” is not proof and that missing ownership facts must fail closed. GA-05 excludes pointer/reference/address and aggregate constructs and proposes no Drop/ownership payload. The Smart Passing plan still needs a proof scoped to exact Type identity, operation, and source/IR profile.

**Required closure:** Gate A must approve the exact type and admitted construct inventory; the frontend/type system must provide a compiler-owned profile applicability fact (or Place/ownership analysis facts) consumed by the validator. A prose statement that no ownership constructs appear in the subset is insufficient as a runtime/compiler proof.

### F-04 — PPP coverage is deliberately narrower than the ABI contract

The Smart Passing proposal's safe initial scope is argument-only. It explicitly leaves call-result/return transfer participation open under SP-031. The ABI proposal separately classifies Int64 results through RAX. These are not contradictory: ABI result lowering can be independent of PPP.

But the implementation plan must name the owner of the call-result boundary: logical call result creation, result Type validation, ABI return extraction, and function return placement. Until SP-031 is resolved, do not claim that the identity PPP covers full call/return transfer.

**Required closure:** choose one of:
- argument-only PPP, with ABI lowering explicitly owning call-result extraction and function return classification; or
- PPP includes call-result/return transfer with a defined result-side mapping and validation contract.

The first is the narrower P1-01 choice; this audit recommends it for owner review, not as an accepted decision.

### F-05 — PPP versus direct ABI-only path remains a real architectural choice

The ABI proposal compares PPP for every call, ABI classifier only for trivial calls, and a uniform Smart Passing boundary returning an identity plan. The minimal PPP proposal deliberately does not choose among them and does not authorize an ABI-only fallback.

**Required closure:** owner decision must choose whether PPP is mandatory for every bounded direct call or whether a formally specified ABI-only path is permitted. If the identity plan is selected, define a compiler-owned applicability predicate and validator. If bypass is selected, define the exact proof predicate and tests preventing accidental bypass for future non-trivial types.

### F-06 — Call effects and non-returning/exceptional behavior are outside the identity plan

Smart Passing does not infer purity, non-divergence, absence of exceptions or cleanup obligations. The one-block IR profile does not itself prove these properties. This is consistent with the earlier CFG/Place/Smart Passing reconciliation.

**Required closure:** source call semantics and the IR effect contract must define which exits/effects are representable. If the initial source subset permits only normal returning calls, make that an explicit source restriction and test it. Otherwise the IR and validation pipeline must preserve exceptional/non-returning behavior.

### F-07 — ABI profile identity is conceptually sound, but reproducibility inputs remain open

The project profile ID includes architecture, environment, target triple, COFF and Microsoft x64 ABI family. The PPP context also includes target/profile, layout environment and backend capability. The documents correctly avoid pinning the LLVM calling-convention enum, LLVM version, data layout and exact linker.

**Required closure:** ABI profile descriptor needs a versioned, deterministic definition and compatibility rules. Backend/toolchain identity and exact data layout must be separately included in compilation/cache fingerprints. A profile ID alone must not imply a particular LLVM build or SDK.

## 4. Invariants to preserve during implementation

1. Source Type identity ≠ IR Type ID ≠ LLVM type spelling ≠ ABI classification.
2. Logical function signature remains target-independent.
3. ABI classifier is mandatory for physical call emission even if PPP is not selected.
4. Smart Passing cannot assign registers, stack offsets, shadow space or RAX.
5. Smart Passing cannot establish source semantics, ownership facts, purity, NoAlias, non-escape or non-divergence.
6. Package output is untrusted until compiler-owned validation accepts it.
7. Missing, stale, unknown or mismatched evidence cannot be treated as proof.
8. No ABI-only fallback is permitted until an owner decision explicitly defines it.
9. PPP result/return scope remains open under SP-031; do not imply it is included.
10. Hand-authored LLVM IR → COFF fixtures do not prove source frontend, IR verifier, PPP, or compiler ABI lowering.

## 5. Minimum owner decision set to unlock the bounded implementation

The following is a dependency-ordered decision set, not a request to approve the whole language.

### Gate A — source contract
1. Select the authority path: recover CYR-DOC-0025, or approve a new versioned bounded P1-01 source contract.
2. Approve/reject the exact `Int64` identity, signedness, width, aliases excluded, and legal positions.
3. Explicitly decide by-value parameter/result semantics and observable address/object identity.
4. Decide whether all admitted values are Drop-free and contain no references/ownership-bearing payload; define compiler evidence.
5. Approve the exact bounded function/call/return grammar and declaration/call-resolution policies.
6. Define call evaluation order and allowed call effects/exits for the one-block slice.

### Gate B — logical IR and ABI
7. Approve the minimum Type entity identity/equality/provenance and function signature/call/return contracts.
8. Approve the versioned Windows x64 Int64 ABI profile and separate logical/physical signature boundary.
9. Decide whether P1-01 requires PPP for every direct call or permits a strictly specified ABI-only path.
10. Decide PPP argument-only scope versus result/return scope under SP-031.
11. Approve the compiler-owned validation and fail-closed/fallback contract.
12. Define deterministic evidence invalidation and target/toolchain/layout cache identity.

### Frontend/implementation prerequisites
13. Close the minimum source grammar evidence and diagnostics/recovery contract.
14. Specify typed AST → logical IR lowering and a verifier test suite.
15. Define the minimal ABI classifier output contract and backend capability interface.
16. Only then authorize implementation of the bounded frontend, logical IR producer/verifier, ABI classifier and (if selected) Smart Passing proposal/validator.

## 6. Recommended bounded implementation order after approval

1. Freeze the owner-approved source subset and conformance fixtures.
2. Implement lexer/parser and deterministic source diagnostics.
3. Implement declaration collection, name resolution and stable source Type/Symbol identities.
4. Implement exact Int64 type checking and call/return validation.
5. Produce validated typed frontend representation.
6. Implement minimal logical IR Type/signature/function/call/return entities and verifier.
7. Implement target-independent logical-to-physical ABI input boundary.
8. Implement the versioned Windows x64 Int64 ABI classifier and its independent tests.
9. Implement Smart Passing only after the owner chooses PPP versus ABI-only; if PPP is selected, implement the proposal record, evidence handles, validator and invalidation tests.
10. Implement LLVM lowering from accepted logical/physical contracts, then compiler-generated COFF conformance.
11. Keep P1-02 process entry/runtime and P1-03 executable linking separate from P1-01 compile-to-object.

This ordering does not require the entire ownership system, generic solver, async runtime, or full language to be implemented before the bounded slice. It does require explicit, evidence-backed proof that excluded semantic families cannot enter the slice.

## 7. Evidence classification

| Evidence currently available | What it proves | What it does not prove |
|---|---|---|
| Windows COFF hand-authored LLVM IR fixtures | Selected LLVM/COFF object format, relocations, argument layout and global-data section behavior for fixtures | Cyrastra source parsing/type checking, IR generation/verifier, PPP, compiler ABI lowering |
| Docs CI | Markdown/link integrity for the repository state | Language conformance, compiler correctness or implementation |
| Draft proposals in this audit | Design intent, dependencies, open choices and test requirements | Owner approval or executable behavior |
| Microsoft Learn x64 documentation | Platform ABI rules | Cyrastra source semantics or the project's exact compiler implementation |

## 8. Status

No direct contradiction was found, but the four-contract chain is not implementation-ready until the owner decisions in §5 are recorded. Gate A and Gate B remain Open. All four source/IR/ABI/Smart Passing proposals remain Draft / Proposed. No parser, type checker, IR type registry/verifier, ABI classifier, Smart Passing package/API/validator, LLVM lowering, or end-to-end source-to-object pipeline is claimed as implemented.


## 9. P1-01 semantic fact minimum-set follow-up — 2026-12-22

The [Semantic Fact Minimum Set and Exclusion Proof Audit](Cyrastra_P1_01_Semantic_Fact_Minimum_Set_and_Exclusion_Proof_Audit_2026-12-22.md) generalizes the findings in F-01/F-03/F-06: Place/ownership non-applicability requires an approved typed proof, and a one-return body does not prove normal-return/effect properties of callees. The audit keeps source Type, by-value/address-identity, call-effect and ownership proof obligations separate from PPP and ABI. GA-05, SP-031 and PPP-vs-ABI-only remain open.
