# Cyrastra GA-05 — Decision Simulation — 2026-12-22

**Status:** Engineering comparison / Proposed — no owner decision recorded  
**Gate:** Gate A GA-05, with Gate B TYPE / PLACE / ABI / SP dependencies  
**Purpose:** Compare three coherent policy options for the P1-01 source type profile. This document is a decision-support simulation, not a normative source specification, not a second decision register and not an implementation authorization.

## 1. Decision under simulation

The decision is not merely whether to spell a type `Int64`. The owner must select a coherent package covering:

- source Type identity and value domain;
- representation-independent versus representation-coupled semantics;
- aliases and exact type compatibility;
- parameter and result transfer;
- address observability and mutability;
- borrowing, ownership, Drop and hidden cleanup;
- compiler proof or analysis requirements;
- source-to-logical-IR mapping;
- ABI and Smart Passing boundaries.

All three options assume that AUTH-01 must first be resolved. If Path A is selected, the recovered CYR-DOC-0025 source authority must be verified and reconciled. If Path B is selected, the owner must explicitly approve a new versioned bounded source authority. This simulation does not choose either path.

## 2. Three options

### Option A — Narrow immutable by-value Int64 profile

Admit exactly one canonical signed 64-bit source type for explicit function parameter/result annotations and the restricted forwarding expressions already proposed. Exclude aliases, literals, operators, conversions, locals, globals, references, address-taking, address comparison, mutable/addressable parameter storage, Drop-bearing values and hidden cleanup from the admitted profile.

Candidate semantic rule for owner review:
- parameters and results are logical immutable by-value transfers;
- source code cannot observe storage identity or address;
- no borrowing or reference can be created or retained;
- the admitted type has no Drop or ownership-bearing payload;
- source Type identity remains distinct from IR Type, LLVM carrier and ABI classification.

A compiler-owned typed applicability proof must validate complete coverage of the exact source profile and snapshot. No Place/ownership fact may be omitted merely because the implementation currently has no syntax for it.

**Key trade-off:** smallest coherent P1-01 path, at the cost of a deliberately restrictive language subset and strict proof obligations.

### Option B — Int64 plus real Place/ownership semantics

Admit the same signed 64-bit source type, but do not assume storage is unobservable or transfer is purely by value. Model the admitted addressability, mutability, aliasing, borrow, initialization, move, escape, and cleanup behavior using explicit Place/ownership facts wherever source semantics require them.

This option is not automatically “full ownership for Int64”. The owner must define the exact source constructs that make Places observable and which ownership dimensions apply. If the language permits references, address-taking, borrowing or aliasing, the corresponding semantics and verifier obligations must be specified. Drop may remain absent for this primitive only if that is explicitly approved.

**Key trade-off:** more faithful to a richer source language and less dependent on a broad non-applicability proof, but expands Gate A grammar/semantics and Gate B analysis substantially.

### Option C — Defer Int64 and remove typed scalar calls from P1-01

Do not approve an Int64 source contract for the first vertical slice. Keep source type identity, value semantics and source-to-IR mapping unselected until the historical authority is recovered or a later source profile is approved.

This option requires changing P1-01's deliverable. A compile-to-object vertical slice that claims typed parameter/result calls cannot proceed with no approved source type. The project must either:
- explicitly defer typed source calls and re-scope the first milestone to bootstrap/infrastructure or another independently approved language subset; or
- return later with a different source type candidate and a complete contract.

It is not permissible to use LLVM `i64`, an ABI classification or an archive summary as a silent substitute for source type authority.

**Key trade-off:** lowest immediate risk of accidentally freezing incorrect source semantics, but it blocks the current typed call path and delays the executable vertical slice.

## 3. Comparative matrix

| Dimension | A — Narrow by-value | B — Place/ownership facts | C — Defer Int64 |
|---|---|---|---|
| Source type | One canonical signed Int64 | One canonical signed Int64 | None selected for P1-01 |
| Parameter/result | Immutable logical by-value | Explicit transfer/Place rules; may include addressable/borrowed semantics | No typed scalar call contract |
| Address observability | Explicitly prohibited | Defined and analyzed where admitted | Unresolved / excluded from milestone |
| Aliases | Excluded | Must be explicitly defined; can still be excluded | Deferred |
| Operators/conversions | Excluded | Excluded initially or separately specified | Deferred |
| Place analysis | Typed non-applicability proof | Real Place facts for admitted constructs | Not required for removed scope; no claim of non-applicability |
| Ownership/borrow | Typed proof of absence for exact profile | Required facts for admitted ownership behavior | Deferred with source semantics |
| Drop/cleanup | Explicitly excluded/proven absent | Model if admitted; primitive no-Drop rule may be approved | Deferred |
| Source → logical IR | One total explicit mapping | Mapping plus Place/ownership/effect preservation | No mapping for Int64 |
| LLVM/ABI | Conditional signed i64 carrier and target classification | Same carrier may be used, but source Place/effect semantics remain separate | No source-driven Int64 lowering |
| Smart Passing | Argument-only PPP or ABI-only boundary must be separately selected; SP-031 remains independent | PPP/ABI boundary must account for Place/ownership and result semantics | No Int64 PPP path |
| Gate A cost | Medium: strict semantic exclusions and concrete proof | High: more grammar and semantic rules | Low immediate closure cost, but P1-01 re-scope required |
| Gate B cost | Medium: TYPE + mapping + proof verifier + ABI/SP | High: TYPE + PLACE + ownership/borrow + CFG/effects + ABI/SP | Defers those dependencies; no progress on typed call path |
| Future extensibility | Narrow base; extensions require new profile/version | Better groundwork for addressable/borrowed constructs | Preserves freedom but postpones design |
| Main risk | Overclaiming non-applicability or incomplete exclusion proof | Under-specifying Place/ownership/effects despite larger scope | Quietly treating the milestone as complete without a typed source path |
| Current authorization | Not authorized | Not authorized | Not selected; milestone impact not approved |

## 4. Gate A consequences

| Gate A area | Option A | Option B | Option C |
|---|---|---|---|
| GA-01/02 | Keep one bounded source unit | Same, but grammar may admit more constructs | Re-scope source-unit milestone |
| GA-03/04 | Ordinary function + explicit parameter/result annotations | Same plus addressability/borrow-relevant syntax if admitted | No typed function signature in current slice |
| GA-05 | Approve exact Int64 identity/value domain and exclusions | Approve Int64 plus full relevant Place/ownership semantics | Keep source inventory unselected |
| GA-06/07/08 | Direct calls, order and recursion still require closure | Same, with richer call/borrow/effect interactions | Defer typed direct calls |
| GA-09/10/13 | Return and control-flow profile still must close | Same plus lifetime/cleanup/control-flow interactions | Re-scope; do not assume Unit/Void/Never |
| GA-11/12 | Locals/operators/literals excluded | Explicitly decide whether any are admitted; otherwise exclude | Deferred |
| GA-14/15/16 | Symbol identity, visibility and diagnostics still required | Same, with additional provenance/borrow diagnostics | Only infrastructure diagnostics in revised scope |

No option automatically closes GA-01…GA-16. Option A and B require explicit GA-05 approval. Option C preserves GA-05 as open and changes the milestone boundary.

## 5. Gate B consequences

### Option A — required minimum

- TYPE: source Type identity, logical IR Type identity, exact equality, signedness/width and signature references.
- Lowering: total source-Type-to-logical-IR mapping and preservation proof.
- Place: compiler-checked, typed, profile- and snapshot-bound non-applicability proof covering every admitted type and operation.
- Effects/CFG: call normal-return/divergence/exception/cleanup contract remains necessary.
- ABI: target-specific parameter/result classification from the logical signature.
- SP: choose PPP scope or ABI-only path; SP-031 result/return transfer remains independent.
- VLU: reject missing, stale, incomplete or cross-snapshot evidence.

### Option B — required expanded model

Everything in Option A except non-applicability proof is replaced by applicable semantic facts. Depending on approved constructs, add:
- canonical Place identity and projection;
- mutability and addressability;
- alias and escape facts;
- initialization and move state;
- borrow/reborrow and lifetime/region facts;
- call effects and cleanup obligations;
- CFG-sensitive validation and invalidation.

The owner may keep some dimensions out of scope, but each exclusion must be explicit and justified by the exact grammar profile. Do not implement unused analyses speculatively.

### Option C — deferred model

- No Int64 source Type or source-to-IR mapping in the current P1-01 profile.
- No Int64 ABI or Smart Passing conformance claim.
- Existing IR/ABI/PPP proposals remain conditional architecture work, not source compiler evidence.
- P1-01 milestone must be re-scoped and its success criteria rewritten before implementation proceeds.

## 6. Engineering cost and risk assessment

Qualitative scale: Low / Medium / High. This is a relative planning estimate, not a person-day estimate.

| Work item | A | B | C |
|---|---:|---:|---:|
| Gate A source decision package | Medium | High | Low |
| Type identity and type checker | Medium | Medium–High | Deferred |
| Place/ownership proof or analysis | Medium | High | Deferred |
| Call/effect/CFG closure | Medium | High | Deferred from scalar call path |
| IR type and mapping | Medium | Medium | Deferred |
| ABI/return lowering | Medium | Medium–High | Deferred |
| Conformance fixture families | Medium | High | Re-scope fixtures |
| Future language expansion cost | Medium | Low–Medium | Unknown / postponed |
| Risk of semantic under-modeling | Medium if proof incomplete | Medium if facts incomplete | Low for omitted scope |
| Risk of schedule delay | Medium | High | High for current P1-01 objective |

Option A is not “free”: the proof that Place/ownership is inapplicable may require more precise source exclusions than expected. Option B is not inherently safer if its expanded semantics remain vague. Option C avoids premature commitment but does not deliver the current typed-call milestone.

## 7. Recommended engineering direction

**Recommendation for owner review: Option A, conditional on explicit approval of all exclusions and a compiler-checkable proof.**

Reasons:
1. It is the smallest coherent profile that can support the proposed P1-01 typed direct-call path.
2. It keeps the source Type identity separate from IR, LLVM and ABI identities.
3. It avoids prematurely implementing general borrowing/ownership machinery for constructs not admitted by the bounded grammar.
4. It makes the proof burden explicit and fail-closed.
5. It leaves future richer types and addressable/borrowed constructs to a later profile, rather than pretending they are already supported.

This recommendation is invalid if the intended P1-01 source subset must already support address-taking, references, mutable parameter storage, observable aliases or cleanup-bearing values. In that case Option B is the honest path.

Option C is preferable to either A or B if the owner does not want to approve a new source authority and the original CYR-DOC-0025 cannot be recovered. The milestone must then be explicitly re-scoped; no source-type semantics should be inferred.

## 8. Owner decision prompts

Record final choices only in the canonical Gate A register. At minimum the owner must decide:

1. AUTH-01: Path A historical recovery or Path B new normative bounded authority?
2. GA-05 profile: Option A, Option B, or Option C?
3. If A: approve the complete by-value/address-unobservable/no-borrow/no-Drop/no-cleanup exclusion package, or list every exception.
4. If B: list the exact source constructs admitted and the Place/ownership facts required for each.
5. If C: approve a revised P1-01 milestone boundary and success criteria.
6. Source spelling and canonical Type identity: approve `Int64`, change it, or defer it?
7. Value domain and representation model: approve mathematical signed-64-bit value semantics with preservation proof, or specify another model?
8. Alias and exact compatibility policy?
9. Parameter transfer and result/return transfer separately?
10. SP-031: argument-only PPP, result-inclusive PPP, or ABI-only path?

No default is selected by this checklist.

## 9. Stop conditions

Do not proceed to implementation of source type checker, Type registry, Place proof, ABI classifier or typed call lowering while any of the following remain unresolved:

- AUTH-01;
- GA-05 source Type identity and value semantics;
- parameter and result transfer;
- address observability and ownership applicability;
- source-to-logical-IR mapping;
- call effects and termination behavior;
- SP-031 / ABI boundary for result and return.

No source fixtures are normative until the grammar and lexical authority is approved.

## 10. Status and non-claims

- This simulation makes no owner decision.
- AUTH-01 remains unselected.
- GA-05 remains Open / blocking.
- Option A is a recommendation only.
- Option B is a coherent expanded alternative, not approved.
- Option C requires an explicit P1-01 scope change, not approved.
- Gate A and Gate B remain open.
- No type checker, Place/ownership producer, VLU, source-to-IR mapping or ABI lowering is implemented by this document.
- Compiler implementation progress remains 1/10 (10%).

## 11. Changelog

- **2026-12-22:** Compared narrow by-value Int64, Int64 with applicable Place/ownership facts, and deferral of Int64 with P1-01 re-scope. Added Gate A/Gate B consequences, relative cost/risk, owner decision prompts and stop conditions. No owner decision or implementation status changed.


## 12. Owner disposition — 2026-12-22

The project owner selected **Option A for the first working compiler**, with the temporary versioned profile label **ICP-1**. Option B is deferred to later profiles if/when addressable, borrowed or ownership-bearing source constructs are admitted. Option C is not selected for the current P1-01 objective.

This owner decision does not permanently remove any previously documented Cyrastra language capability. ICP-1 exclusions are local to the initial compiler profile only; later profiles must account for the broader language vision and specify the required semantic facts and compatibility rules. See the [Initial Compiler Profile A Decision](Cyrastra_Initial_Compiler_Profile_A_Decision_2026-12-22.md).

The selection is a direction, not implementation authorization. AUTH-01, the exact GA-05 source type contract, full exclusion inventory, typed proof, source grammar, Gate B dependencies and SP-031 remain open.
