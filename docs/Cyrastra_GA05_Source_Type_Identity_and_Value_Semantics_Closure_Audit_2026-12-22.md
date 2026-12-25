# Cyrastra GA-05 — Source Type Identity and Value Semantics Closure Audit — 2026-12-22

**Status:** Audit / Proposed — no owner decision recorded  
**Gate:** Gate A / GA-05; dependencies in Gate B TYPE, ABI, PLACE and SP  
**Scope:** Evidence and closure requirements for the proposed one-type P1-01 profile  
**Decision authority:** The canonical Gate A register remains the only GA decision register.

## 1. Executive conclusion

The proposed one-type signed `Int64` profile is the smallest coherent candidate currently documented, but it is not yet a closed source type contract.

The evidence supports only these limited statements:

- The master archive overview lists `Int64` among integer type names.
- The archive overview describes `Int` as an alias of `Int64`; this is summary evidence, not an accepted alias rule.
- Archive §30 contains more detailed integer/alias proposals, but §30 is Draft / Proposed and does not replace the unverified historical source type authority CYR-DOC-0025.
- The Microsoft x64 ABI evidence supports a platform-side classification for a hypothetical signed 64-bit logical integer. It does not establish that Cyrastra has approved such a source type.
- Current IR, ABI and Smart Passing documents are conditional proposals, not source-language authorities.

Therefore:
- GA-05 detailed contract remains **Open / blocking**; the ICP-1 Option A profile direction has since been accepted by the owner.
- `Int64` remains a candidate, not an approved source type.
- `Int = Int64` remains unapproved.
- LLVM `i64` is not a source type definition.
- No source type checker, Type registry, source-to-IR mapping or ABI classifier is authorized by this audit.

## 2. Reviewed evidence and authority

| Evidence | What it establishes | What it does not establish |
|---|---|---|
| Master archive §3 overview | Names integer families including Int8/16/32/64/128 and unsigned variants; describes aliases | Normative type identity, exact alias semantics, type checker rules or ABI mapping |
| Master archive §30 | Draft proposals for integer ranges, aliases, overflow, conversions and numeric behavior | Accepted semantics; CYR-DOC-0025 recovery; complete bounded P1-01 contract |
| CYR-DOC-0025 historical authority | Required authority for source type semantics | Currently unverified/unavailable as a standalone original in reviewed connected sources |
| GA-05 bounded Int64 proposal | Concrete candidate for one canonical signed 64-bit source type and restricted uses | Owner approval, address-identity rule, formal passing semantics or complete ownership exclusion |
| CYR-DOC-0094 v0.2 | Draft IR type/layout proposal and ownership of logical IR type entities | Source type meaning; it is a new edition, not recovered source authority |
| CYR-DOC-0095 v0.2 / Windows x64 profile | Draft target ABI classification model | Source type existence or approved source-to-IR mapping |
| CYR-DOC-0074 v0.2 / Smart Passing proposals | Draft PPP boundaries and validation model | Source by-value semantics or Place/ownership non-applicability proof |
| Microsoft x64 documentation | Platform ABI rules for integer-class parameters/results | Any Cyrastra source-language rule |

Evidence classification is intentionally conservative: archive summaries and Draft / Proposed documents must not be silently promoted to Accepted authority.

## 3. Candidate source type profile — unresolved owner choices

The existing proposal offers a one-type profile:

| Property | Candidate | Closure still required |
|---|---|---|
| Source spelling | `Int64` | Owner must approve spelling or choose another |
| Canonical identity | One distinct signed fixed-width 64-bit source Type | Define identity scope and relation to source declarations/aliases |
| Value domain | `−2^63 … 2^63 − 1` | Approve mathematical value semantics and representation-preservation obligation |
| Alias policy | No aliases in P1-01 | Explicitly exclude `Int`, `Long` and other spellings in this profile |
| Legal positions | Explicit parameter/result annotations only | Approve concrete annotation grammar and exact source contexts |
| Expressions | Parameter reference or direct-call result | Approve expression grammar, call resolution and evaluation/effect policy |
| Compatibility | Exact canonical source Type identity | Define how identity is compared across declarations and calls |
| Literals/operators | Excluded | Ensure grammar and semantic checker reject them in the admitted profile |
| Conversions | Excluded | Define rejection and diagnostic category |
| Local/global storage | Excluded | Keep profile boundary explicit |
| Pointer/reference/address constructs | Excluded | Approve complete construct inventory and address observability rule |
| Drop/ownership payload | Candidate says none | Approve as source semantic facts, not infer from scalar spelling |

A type called “scalar” is not automatically plain by-value, address-unobservable, Drop-free or ownership-free. Each property requires explicit source authority.

## 4. Critical missing source semantics

The following gaps are not interchangeable and must be decided separately.

### 4.1 Value model and representation

Two possible source models remain:

- **Representation-independent value semantics:** source values are mathematical signed 64-bit integers; backend representation is an implementation detail. Lowering must prove value preservation for all admitted operations.
- **Explicit representation semantics:** source contract specifies a concrete bit representation in addition to width and signedness.

The first is a viable bounded-language design, but it still requires a formal source-to-IR/LLVM preservation obligation. The second couples more source semantics to representation. Neither is selected here.

### 4.2 Parameter and result transfer

The current GA-05 proposal says passing/returning preserves the logical integer value, but it does not close the complete formal rule required by Smart Passing and Place analysis.

Owner must decide independently:

1. Are parameter bindings logical by-value transfers?
2. Are call arguments copied as values, or can they borrow/reference caller storage?
3. Is a function result a logical value transfer?
4. Can result values alias, borrow from, or retain parameter/local storage?
5. Is parameter binding mutable/addressable in the admitted profile?
6. Can source code observe the identity/address of parameter or result storage?

The bounded Option A direction described here was subsequently accepted by the owner as ICP-1: immutable logical by-value parameter/result semantics and no observable source address identity for the initial profile. This acceptance does not close the detailed Type identity/value/alias/transfer contract. If any proposed exclusion cannot be proven from the final source contract, the corresponding Place/ownership/borrow/alias facts remain required.

### 4.3 Ownership, Drop and hidden cleanup

The proposed no-Drop/no-reference/no-ownership-payload category must be an explicit source-level rule. The compiler cannot infer it from LLVM `i64`, an integer type name, or absence of aggregate syntax.

The owner must decide whether the admitted profile excludes:
- references and implicit borrowing;
- address-taking and address comparison;
- mutable/addressable parameter storage;
- user-defined Drop/destruction/finalization;
- hidden ownership-bearing payloads;
- cleanup, unwind or exceptional obligations at calls/returns.

If these exclusions are not complete, a Place/ownership analysis or narrower language profile is required.

## 5. Source type identity must remain separate from representation

Required identity domains:

1. source Type identity;
2. typed AST / declaration identity;
3. Cyrastra logical IR Type identity;
4. LLVM carrier type;
5. target ABI classification.

Required invariants:

- No source Type identity is derived from LLVM type spelling.
- No IR Type ID is substituted for source Type identity in diagnostics/provenance.
- Two source types with equal LLVM carriers are not automatically source-compatible.
- Signedness and width survive source-to-IR mapping even when LLVM uses `i64` as the carrier.
- ABI classification is derived from the logical signature and explicit target profile, not from source spelling.
- Target-specific physical signature must not overwrite the logical function signature.

The one-type proposal is compatible with these invariants, conditional on approval and explicit preservation tests.

## 6. Gate B dependency closure

| Dependency family | What must be closed after GA-05 | Current status |
|---|---|---|
| TYPE-001/002/003/005/006/007/022/028 | Logical Type identity, signedness/width, equality, signature references and provenance | Draft / Proposed |
| CYR-DOC-0088 lowering | Total source-Type → logical-IR-Type mapping and preservation evidence | Open |
| ABI-001/002/003/004/005/007/008/010/015/016 | Logical signature and target-profile-specific parameter/result classification | Draft / Proposed |
| PLACE-001…025 | Actual Place/ownership facts or approved typed non-applicability proof | Not established |
| SP-010/013/014/020 | PPP boundary, validator and ABI-only alternative policy | Open |
| SP-031 | Whether PPP covers call results/function returns | Open |
| CFG/effects | Normal return, divergence, exception, unwind and cleanup behavior of calls | Open |

GA-05 approval alone does not close these dependencies. It provides source premises from which the downstream contracts can be specified.

## 7. Minimum compiler-checkable proof bundle

Before a producer may assert that the one-type profile is plain by-value and has no Place/ownership obligations, compiler-owned validation must establish:

- approved source Type identity and exact profile version;
- approved source construct inventory and proof that no unsupported constructs enter the typed program;
- parameter/result passing-mode facts for each admitted operation;
- address-observability exclusion for each admitted source operation;
- no-reference/no-borrow/no-escape facts or approved profile proof;
- no-Drop/no-cleanup obligations for each admitted type/operation;
- exact source and IR provenance/snapshot identity;
- complete dependency fingerprints and invalidation behavior;
- independent verifier identity and successful validation result.

Proof coverage must name exact type identities and operation classes. A proof for call arguments does not prove call-result extraction or function-return placement. SP-031 remains independent.

## 8. Conformance plan after owner approval

Do not create concrete source fixtures until grammar/lexical authority is approved.

### Source-level positive families
- canonical type in parameter annotation;
- canonical type in result annotation;
- same-type parameter forwarding;
- same-type direct-call argument and result forwarding;
- exact identity preserved across declaration and call binding.

### Source-level negative families
- unknown/unapproved type;
- alias use when aliases are excluded;
- type mismatch in argument or result;
- literal, operator, conversion, cast, local, pointer/reference or aggregate use outside the profile;
- address-taking/identity observation if excluded;
- unsupported Drop/ownership-bearing behavior if introduced by later syntax.

### IR and lowering families
- valid logical signed-64-bit type identity and signature;
- reject unsigned/different-width/foreign Type identities;
- reject stale or cross-context Type references;
- preserve source type provenance and signedness;
- verify source-to-IR mapping is total for every admitted source type;
- verify LLVM carrier lowering preserves the logical value;
- verify logical signature remains separate from ABI-lowered signature.

### Place/ownership proof families
- reject missing type/operation coverage;
- reject stale profile/snapshot evidence;
- reject unlisted aliases or future type identities;
- reject address-observable, borrowed, Drop-bearing or cleanup-bearing operation;
- reject a proof supplied by an untrusted package without compiler validation.

### ABI/result families
- caller/callee profile agreement;
- correct integer parameter classification for register and stack positions;
- correct scalar result classification;
- independent result extraction/placement tests if PPP is argument-only;
- SP-031 tests matching the owner-selected scope.

## 9. Owner decision checklist

No default selection is implied.

| Decision | Options requiring explicit disposition | Current state |
|---|---|---|
| Authority path | Recover/verify CYR-DOC-0025; or approve new versioned bounded source authority | Open |
| Type spelling/identity | Approve `Int64`; amend spelling; reject/defer | Open |
| Width/signedness/value domain | Approve signed 64-bit mathematical domain; choose another contract | Open |
| Representation | Representation-independent value semantics + preservation proof; or explicit representation rule | Open |
| Aliases | Exclude all aliases in P1-01; or approve specified alias identity rules | Open |
| Legal positions/expressions | Approve exact bounded positions and forwarding-only expression domain; amend | Open |
| Passing/result semantics | Immutable by-value logical values; or define borrowing/addressable alternatives | Open |
| Address observability | Prohibit all observation in profile; or require Place/alias facts | Open |
| Ownership/Drop | Approve no-reference/no-Drop/no-hidden-cleanup profile; or implement required facts | Open |
| Type compatibility | Exact source Type identity; or specify conversion/alias compatibility | Open |
| Gate B mapping | Approve downstream TYPE/IR/ABI work only after source decision | Blocked |
| Result/return scope | Resolve SP-031 independently | Open |

Record owner dispositions only in the canonical Gate A and Gate B registers. This audit is supporting evidence, not a second decision register.

## 10. Recommended narrow closure path

Engineering recommendation, not an owner decision:

1. Select the authority path explicitly.
2. If Path B is selected, approve a versioned bounded source-type authority that names exactly one canonical signed 64-bit type, excludes aliases and operations, and defines immutable logical by-value parameter/result semantics.
3. Explicitly prohibit address observation, borrowing, references, Drop and hidden cleanup in the admitted profile.
4. Require compiler-owned typed proof of profile membership and operation coverage.
5. Keep source Type, logical IR Type, LLVM carrier and ABI classification identities separate.
6. Close source-to-IR preservation, ABI classification and SP-031 as separate downstream contracts.
7. Only then specify the type/binding producer APIs and source conformance fixtures.

If the owner does not want these restrictions, do not force the one-type profile through by assumption; expand the semantic model and the corresponding Place/ownership/IR contracts.

## 11. Status and non-claims

- AUTH-01 Path A/Path B remains unselected.
- CYR-DOC-0025 remains Unverified.
- GA-05 remains Open / blocking.
- No source type, alias, representation or by-value/address-identity rule is approved.
- No Place/ownership non-applicability proof exists.
- TYPE, ABI, PLACE, SP and SP-031 dependencies remain open/proposed.
- No type checker, IR type registry, ABI classifier or source-to-object conformance is implemented or claimed.
- Compiler implementation progress remains 1/10 (10%).

## 12. Changelog

- **2026-12-22:** Audited GA-05 source evidence, the bounded Int64 proposal and dependent IR/ABI/Smart Passing/Place contracts. Separated source type identity, representation, passing/result semantics and ownership applicability. No owner decision or implementation status changed.


## 13. Decision simulation follow-up

The [GA-05 Decision Simulation](Cyrastra_GA05_Decision_Simulation_2026-12-22.md) compares the narrow by-value Int64 profile, Int64 with actual Place/ownership facts, and deferral with a P1-01 scope change. The recommended Option A was subsequently accepted as the ICP-1 profile direction by the owner. This does not close GA-05's detailed contract: AUTH-01 Path A/Path B remains unselected, GA-05 detailed closure remains Open / blocking, and the exact source Type identity/value/alias/transfer rules are still not normative.


## 14. ICP-1 reconciliation — 2026-12-22

The audit's original recommendations are historical where superseded by `Cyrastra_Initial_Compiler_Profile_A_Decision_2026-12-22.md`. Current status: ICP-1 Option A direction Accepted; AUTH-01 unselected; detailed GA-05 Open / blocking. No claim is made that the recovered historical authority has been found or that the exact source Type contract, Place/ownership proof, IR mapping or ABI classifier is closed.


## 15. Detailed owner decision packet reconciliation — 2026-12-23

The [GA-05 Detailed Source Type Contract Decision Packet](Cyrastra_GA05_Detailed_Source_Type_Contract_Decision_Packet_2026-12-23.md) converts the remaining GA-05 details into twelve review cards (D01–D12). This resolves a presentation gap in the earlier checklist: ICP-1 Option A direction is already Accepted, while individual source Type clauses remain unapproved.

The packet keeps the following separate:
- accepted profile premises (immutable logical by-value parameter/result semantics; no observable source address identity; no borrowing/references, ownership-bearing payload, Drop or hidden ownership cleanup, subject to normative wording/proof);
- detailed owner choices (spelling/canonical identity, domain, representation, aliases, legal positions/expressions, binding/argument/result details, exact compatibility);
- normative specification requirements (grammar linkage, type equality, transfer/escape/ownership clauses);
- compiler/Gate B proof requirements (profile membership, source-to-IR preservation, verifier/provenance/invalidation, ABI and SP-031).

AUTH-01 Path A/Path B remains unselected; CYR-DOC-0025 remains Unverified; GA-05 detailed contract remains Open / blocking. The packet does not create normative authority or authorize implementation.


## 16. Authority-path reconciliation — 2026-12-24

The owner selected Path B. CYR-SPEC-P1-01 v0.1.0 is now the new versioned authority track; this does not recover CYR-DOC-0025 or any other historical original. Earlier AUTH-01 unselected statements in this audit are historical. The accepted ICP-1 Option A premises remain binding within their recorded scope; detailed GA-05 remains Open pending explicit owner choices, normative wording and compiler-checkable proof. The new GA-05 closure worksheet is `specifications/Cyrastra_P1_01_GA05_Closure_Worksheet_v0.1.0.md`. Gate A/B remain Open.


## Current D11 disposition — 2026-12-25

The previously open concrete ICP-1 identity/mapping item is now accepted by CYR-DEC-P1-01-D11-TYPE-IDENTITY-001. SourceTypeId is the full tuple (CYR-SPEC-P1-01, ICP-1, type semantic generation 1, BuiltinInt64); LogicalIRTypeId is the full tuple (CYR-DOC-0094, P1-01-LogicalTypeCatalog, contract generation 1, SignedInteger{bit_width=64}). The mapping rule P1-01-SOURCE-INT64-TO-IR-SIGNED-I64 v1 is the only admitted mapping. Semantic/catalog generations are not snapshot IDs; mapping and consumer evidence remain snapshot-bound. Full tuple equality, nominally distinct typed wrappers, key conflict rejection and explicit cross-generation compatibility are required.

This closes D11 concrete identity and mapping design only within ICP-1. Serialization, registry/interner implementation, full type catalog, LLVM representation, D12 ABI/Smart Passing route and executable conformance evidence remain open. GA-05 remains Open.
