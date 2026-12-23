# Cyrastra GA-05 — Detailed Source Type Contract Decision Packet — 2026-12-23

**Status:** Owner decision aid / Draft — no detailed GA-05 clause is approved by this packet  
**Gate:** Gate A / GA-05; dependent Gate B TYPE, IR, ABI, PLACE and Smart Passing contracts  
**Profile:** ICP-1, first working compiler only  
**Authority:** `Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md` remains the canonical Gate A decision register. This packet is not a second register.

## 1. Purpose and decision boundary

This packet converts the remaining detailed GA-05 questions into individually reviewable decisions. It does **not** ask the owner to choose between ICP-1 Option A/B/C again.

The owner has already accepted the **Option A direction** for ICP-1:
- a narrow initial source profile;
- immutable logical by-value parameter/result semantics;
- no observable source address/storage identity;
- exclusion of borrowing/references, ownership-bearing payload, Drop and hidden ownership cleanup, subject to exact normative wording and compiler-checkable proof.

That accepted direction is a binding project premise. It is not a complete source type specification. In particular, it does not by itself approve the spelling `Int64`, its exact type identity/domain, alias policy, representation model, legal syntax positions, expression domain, type equality rule, source-to-IR mapping, ABI classification or Smart Passing route.

The authority path remains unresolved:
- **Path A:** recover and verify CYR-DOC-0025 and any relevant original authority.
- **Path B:** explicitly approve a new, versioned bounded P1-01 source authority.
- **Path C/defer:** not selected for the current P1-01 objective; would require an explicit milestone re-scope.

A continuation request, an engineering recommendation, or the existence of this packet does not select Path B. No normative new authority may be silently created from archive summaries or Draft / Proposed documents.

## 2. Current accepted premises versus open clauses

| Topic | Current state | Boundary |
|---|---|---|
| ICP-1 profile direction | **Accepted** | Option A direction only; initial profile, not permanent language restriction |
| Immutable logical by-value parameter/result semantics | **Accepted direction** | Detailed binding/transfer clauses and edge cases remain to be specified |
| No observable source address/storage identity | **Accepted direction** | Exact construct inventory and compiler-checkable enforcement remain open |
| Borrowing/references, ownership-bearing payload, Drop and hidden ownership cleanup excluded from ICP-1 | **Accepted direction, subject to exact contract/proof** | Does not prove no panic/unwind/runtime cleanup or normal return |
| Source spelling `Int64` | Open | Candidate only; not yet approved as the exact language spelling |
| Signed 64-bit type identity and mathematical value domain | Open in detailed GA-05 | Must be normative and distinct from LLVM/ABI representation |
| Representation model | Open | Mathematical value semantics vs source-visible bit representation |
| Alias policy | Open in detailed contract | ICP-1 candidate excludes aliases; full-language alias vision remains separate |
| Legal type positions and expression forms | Open | Grammar and semantic subset must agree |
| Exact type equality/compatibility | Open | No implicit promotion/conversion can be assumed without a rule |
| Source-to-IR mapping and preservation | Gate B Open | Must preserve logical source identity and provenance |
| Windows x64 ABI classification | Gate B Open | Derived from logical signature and explicit target profile |
| Smart Passing path and result/return coverage | Gate B Open | PPP-vs-ABI-only and SP-031 remain separate decisions |
| AUTH-01 Path A/Path B | Open / unselected | No new normative bounded authority until explicit approval |

## 3. Decision cards

The labels GA05-D01…D12 are packet-local review identifiers, **not new canonical Gate A IDs**. Each card separates an owner choice from the normative specification and verification work that follows.

### GA05-D01 — Source spelling and canonical source Type identity

**Question:** What is the one admitted ICP-1 source type called, and what makes it the same type across declarations and calls?

Options:
- **A.** Approve spelling `Int64` as one canonical, built-in source Type identity.
- **B.** Approve another spelling, with one canonical identity.
- **C.** Defer selection pending CYR-DOC-0025 recovery / authority decision.

Engineering recommendation: A, because it matches the smallest existing candidate and avoids expanding the initial type inventory. This is not approval.

Minimum normative clauses:
- exact case-sensitive spelling and lexical classification;
- one canonical source Type identity, not inferred from a textual name at later stages;
- identity scope/version and equality semantics;
- rejection of unknown type names;
- stable provenance from source annotation through typed representation.

Conformance families:
- same canonical type in parameter and result annotations resolves to the same identity;
- an unknown or unapproved spelling is rejected;
- same LLVM carrier does not make a different source Type identity compatible.

Gate B: TYPE-001/002/006/007/022/028; CYR-DOC-0084 and 0089/0094 mappings.

### GA05-D02 — Width, signedness and mathematical value domain

**Question:** What exact source values does the admitted type denote?

Options:
- **A.** Signed fixed-width 64-bit integer with mathematical domain `−2^63 … 2^63−1`.
- **B.** Another explicit width/signedness/domain.
- **C.** Defer until historical authority is recovered.

Engineering recommendation: A for ICP-1, consistent with the accepted direction and existing proposal.

Minimum normative clauses:
- exact width and signedness;
- exact mathematical value domain;
- whether the source-visible semantics are defined independently of machine representation;
- no inference from pointer width, host architecture, LLVM spelling or ABI register class.

Conformance families:
- accepted type metadata reports signedness and width exactly;
- unsigned, different-width and unknown type identities are rejected;
- source-to-IR mapping preserves signedness/width metadata.

Gate B: TYPE-003/005/006/028; CYR-DOC-0094 and 0088.

### GA05-D03 — Value semantics versus explicit bit representation

**Question:** Does the source contract define mathematical values only, or expose a concrete bit representation?

Options:
- **A. Representation-independent value semantics:** values are mathematical signed 64-bit integers; backend representation is private, with a value-preservation obligation.
- **B. Explicit representation semantics:** specify the bit representation as a source-visible guarantee, including any consequences for future bit-level operations.
- **C. Defer.

Engineering recommendation: A for ICP-1 because bitwise, shift, reinterpretation, pointer and serialization operations are outside the candidate subset. Do not silently import a two's-complement language guarantee from LLVM or Windows.

Minimum normative clauses:
- source value domain;
- representation opacity/visibility;
- exact preservation relation required of lowering;
- statement that excluded bit-level operations have no implied semantics.

Conformance families:
- backend carrier changes do not change source type identity;
- lowering preserves every admitted logical value;
- source diagnostics and type equality do not depend on LLVM type spelling.

Gate B: TYPE-005/028, IR type mapping and lowering preservation; ABI must remain downstream and separate.

### GA05-D04 — Alias policy

**Question:** Which alternate source names, if any, denote the admitted Type in ICP-1?

Options:
- **A.** No aliases in ICP-1; `Int`, `Long` and all other names are rejected unless separately admitted.
- **B.** Admit an explicit finite alias list with specified identity semantics.
- **C.** Defer.

Engineering recommendation: A. It avoids introducing alias resolution and ambiguity into the first typed slice. It does not decide the full-language status of aliases.

Minimum normative clauses:
- exact alias set (empty under A);
- whether any alias would be identical or distinct if later admitted;
- rejection behavior for excluded names.

Conformance families:
- `Int64` resolves to the canonical identity if D01 selects it;
- `Int`/`Long` are rejected under A;
- alias spellings cannot enter the typed program through imports, metadata or lowering.

Gate B: TYPE-006/007/028 and source-to-IR provenance.

### GA05-D05 — Legal annotation positions and admitted expression domain

**Question:** Where can the Type appear, and which typed expressions can produce it?

Options:
- **A.** Explicit ordinary-function parameter/result annotations only; expressions limited to parameter references and approved direct-call results.
- **B.** Add a specifically enumerated set of local/global/storage or expression forms, each with its own semantic contract.
- **C.** Defer.

Engineering recommendation: A for ICP-1. The current bounded proposal excludes local/global declarations, literals as operands, operators, casts, conversions, aggregates, pointer/reference/address operations and implicit typing.

Minimum normative clauses:
- complete positive allowlist of declaration positions and expression forms;
- complete negative/exclusion inventory;
- exact relationship to GA-03/04/06/09/11/12/13 and the grammar authority;
- requirement that unsupported forms be rejected before lowering, never erased and then treated as absent.

Conformance families:
- accepted parameter/result annotation and forwarding forms;
- reject local/global, literal/operator, cast/conversion, aggregate, pointer/reference/address and unlisted expression forms;
- reject any form whose type cannot be proven from the closed subset.

Gate B: TYPE-022/028, IR-004/005/006/013, PLACE and SP applicability.

### GA05-D06 — Parameter binding mutability and storage identity

**Question:** What does a parameter binding mean inside the function?

Accepted direction: immutable logical by-value parameter; source address/storage identity is not observable.

Remaining specification choices:
- **A.** A parameter is an immutable logical binding with no source-observable storage identity; implementation may use registers, stack slots or spills without changing source semantics.
- **B.** Any source-visible addressability/mutability is required; this conflicts with the accepted ICP-1 direction and would require an explicit owner-level revision, not an implementation assumption.

Engineering recommendation: A.

Minimum normative clauses:
- assignment/rebinding to parameters is excluded;
- no address-taking, address comparison, pointer/reference conversion or implicit borrow;
- physical storage chosen by ABI/register allocator is not a source-level Place or identity;
- every parameter reference resolves to a stable declaration identity;
- parameter initialization at call entry is defined.

Conformance families:
- parameter references resolve to the correct declaration;
- assignment/address-taking/borrow attempts are rejected;
- register allocation/spilling does not introduce source-observable identity;
- stale or cross-function parameter identities are rejected.

Gate B: PLACE-001/003/006/007/009/010/012, TYPE-022/028, ABI logical signature and provenance.

### GA05-D07 — Argument transfer and borrowing/retention

**Question:** How does an argument cross a direct-call boundary?

Accepted direction: immutable logical by-value transfer, with no source-observable address identity.

Minimum candidate:
- argument contributes a logical value, not a reference to caller storage;
- no explicit or implicit borrow is formed;
- callee cannot retain, return, capture or otherwise expose caller storage identity;
- only resolved direct calls to functions admitted by the same closed profile are eligible;
- external, indirect, callback and FFI calls are rejected unless separately specified.

Remaining owner choice:
- **A.** Confirm the above closed transfer rule for all ICP-1 direct calls.
- **B.** Narrow the admitted call set further (for example, calls excluded until callee closure is available).
- **C.** Revise the accepted profile direction explicitly; this would reopen Place/ownership and Gate A/B consequences.

Engineering recommendation: A if GA-06/07/08 close the direct-call set; otherwise B until they do.

Conformance families:
- exact arity and canonical Type identity at each argument;
- reject unknown, indirect, external or out-of-profile callees;
- reject borrowed/retained/escaping argument semantics;
- validate every call edge against the same profile/snapshot.

Gate B: ABI-006/007/008, SP-010/013/020, PLACE-009/010/012 and call-effect dependencies.

### GA05-D08 — Result transfer and aliasing

**Question:** What does a function result mean, and can it refer to parameter/caller storage?

Accepted direction: immutable logical by-value result, with no source-observable address identity.

Minimum candidate:
- result is a logical value of the exact declared source Type;
- result does not alias, borrow from, or retain parameter/local/caller storage;
- direct-call result identity is distinct from the callee declaration and from the source Type identity;
- result transfer remains separate from argument PPP unless SP-031 explicitly includes it.

Owner choices:
- **A.** Confirm a pure logical by-value result with no storage alias/borrow.
- **B.** Defer call-result expressions/returns until SP-031 and result semantics close.
- **C.** Revise ICP-1 direction explicitly, reopening dependent decisions.

Engineering recommendation: A as the semantic rule; use B as the implementation gate if SP-031 is not closed.

Conformance families:
- result Type identity exactly matches declared result;
- result carries no reference/borrow/alias provenance;
- reject mismatched result and unsupported result forms;
- test call-result extraction/placement independently from argument passing.

Gate B: TYPE-022/028, ABI-007/008, SP-031, IR-005/006/009/013.

### GA05-D09 — Drop, ownership-bearing payload and ownership cleanup

**Question:** What ownership/destruction obligations can the admitted Type carry?

Accepted ICP-1 direction excludes ownership-bearing payload, Drop and hidden ownership cleanup.

Minimum normative clauses:
- the exact admitted Type has no embedded reference or ownership-bearing payload;
- it has no user-defined Drop/destruction/finalization obligation;
- no admitted operation creates/transfers/consumes a source ownership cleanup obligation;
- proof scope is source ownership/Drop cleanup only.

Explicit non-claim: this does **not** prove no panic, divergence, exception, unwind, abort, cancellation, process/runtime cleanup or normal-return guarantee. Those remain call-effect, normal-return and runtime/IR responsibilities.

Owner choice:
- **A.** Confirm no-Drop/no-ownership-payload for the exact ICP-1 Type and closed operation set.
- **B.** Require the relevant Place/ownership/Drop facts and expand the profile/implementation.
- **C.** Defer the Type.

Engineering recommendation: A, conditional on D01/D02/D05/D07/D08 and a compiler-checked proof.

Conformance families:
- reject any hidden/unknown ownership-bearing payload or Drop-bearing Type;
- reject operations with uncovered ownership transfer;
- reject stale or incomplete ownership proof;
- keep exceptional exits/effects represented independently.

Gate B: PLACE-013/014/017/018/025, IR-007/008/009, CYR-DOC-0083/0088/0092, CallEffectSummary and NormalReturnProof.

### GA05-D10 — Type compatibility and conversion policy

**Question:** When are two values compatible with a parameter or result?

Options:
- **A.** Exact canonical source Type identity only; no promotion, conversion, cast, reinterpretation or overload conversion.
- **B.** Add a finite explicit conversion/compatibility relation.
- **C.** Defer.

Engineering recommendation: A for the one-Type profile.

Minimum normative clauses:
- exact equality predicate;
- identity comparison is not string comparison or LLVM carrier equality;
- no implicit conversion;
- explicit rejection behavior for all excluded conversions.

Conformance families:
- same canonical identity accepted;
- distinct source Type identity rejected even if same LLVM carrier;
- unsigned/different-width/alias identity rejected under the approved profile;
- no implicit conversion inserted by frontend or lowering.

Gate B: TYPE-006/007/022/028, IR type verifier and lowering preservation.

### GA05-D11 — Source Type / IR Type / LLVM / ABI identity boundary

**Question:** How is the source Type represented without collapsing language semantics into backend details?

Required architecture boundary:
1. source Type identity;
2. declaration/binding identity and typed AST provenance;
3. logical Cyrastra IR Type identity;
4. LLVM carrier (candidate `i64`);
5. explicit target ABI classification.

Owner choice:
- **A.** Confirm these are distinct identity domains with explicit mappings and preservation checks.
- **B.** Defer exact mapping schema, but preserve the separation as a mandatory design invariant.
- **C.** Any proposal to collapse identities requires a separately justified revision and is not recommended.

Engineering recommendation: A for the boundary; leave exact IDs/schema to Gate B normative contracts.

Conformance families:
- source Type ID is not derived from LLVM type spelling;
- logical IR Type references are valid and context-scoped;
- LLVM `i64` carrier does not replace signedness/source identity;
- ABI-lowered signature does not overwrite logical signature;
- source provenance survives lowering.

Gate B: TYPE-001/002/003/005/006/007/022/028; IR-004/005/006/013; ABI-001/002/003/004/005/007/008/010/015/016.

### GA05-D12 — Target mapping and Smart Passing boundary

**Question:** What does GA-05 itself decide, and what must remain downstream?

GA-05 owns source Type meaning and logical parameter/result semantics. It must not choose physical register/stack placement or silently select a Smart Passing implementation path.

Required separations:
- source semantics are target-independent;
- Windows x64 ABI classification derives from the logical signature and versioned target profile;
- LLVM `i64` is a backend carrier candidate, not the source Type authority;
- PPP-vs-ABI-only remains a separate SP decision;
- argument PPP scope does not imply result/return PPP scope; SP-031 remains independent.

Owner choices:
- **A.** Confirm the boundary and defer physical mapping to Gate B.
- **B.** Re-scope GA-05 to include target-dependent source semantics (not recommended; would create portability and authority coupling).

Engineering recommendation: A.

Conformance families:
- same source signature retains same logical meaning across targets;
- Windows x64 classifier consumes logical types and explicit target profile;
- stale/mismatched ABI profile is rejected;
- result transfer is tested separately under SP-031.

Gate B: ABI-001…008/010/015/016, SP-010/013/014/020 and SP-031.

## 4. Owner-decidable restrictions versus normative work

The following distinctions prevent a policy choice from being mistaken for a closed compiler contract.

| Owner can approve as ICP-1 profile restriction | Still requires normative source/semantic clauses | Still requires compiler/Gate B proof |
|---|---|---|
| One source type only | Exact canonical Type identity and value domain | Typed Type identity validation |
| No aliases | Alias identity/rejection semantics | Reject aliases in every admitted input path |
| Parameter/result annotations only | Exact legal positions and grammar linkage | Profile membership checking |
| No operators, conversions, locals, aggregates, pointers/references | Exact excluded construct inventory and diagnostic obligations | Fail-closed typed frontend validation |
| Immutable, by-value parameters/results | Binding, transfer, result and non-aliasing semantics | Call/return verifier and provenance |
| No source-observable address identity | Definition of observability and forbidden operations | Place/address non-applicability proof |
| No borrowing or retention | Direct-call and escape semantics | Closed call graph and no-borrow/no-escape validation |
| No Drop/ownership payload | Type property and operation coverage | Ownership cleanup proof and invalidation |
| Target-independent source semantics | Source-to-IR value-preservation relation | IR verifier, lowering proof, ABI classifier |

A profile restriction is owner policy. It becomes implementation-ready only when it has precise normative wording, a complete accepted/excluded construct inventory, compiler rejection rules, and independently checkable proof coverage.

## 5. Recommended minimal coherent package (non-binding)

For review efficiency, the following package is the narrowest coherent candidate consistent with the accepted ICP-1 direction:

1. D01: one canonical built-in source Type named `Int64`.
2. D02: signed fixed-width 64-bit mathematical value domain.
3. D03: representation-independent source value semantics.
4. D04: no aliases in ICP-1.
5. D05: explicit ordinary-function parameter/result annotations only; only parameter references and approved direct-call results.
6. D06: immutable non-addressable logical parameter binding; physical storage is unobservable.
7. D07: direct calls transfer logical values; no borrow/retention; only closed same-profile callees.
8. D08: results are logical by-value values; no alias/borrow; result/return implementation waits for SP-031.
9. D09: exact Type and admitted operations have no ownership payload or Drop; ownership cleanup proof is separate from runtime exceptional behavior.
10. D10: exact canonical Type identity compatibility only; no conversions.
11. D11: source, declaration, logical IR, LLVM and ABI identity domains remain distinct.
12. D12: source semantics target-independent; Windows x64 ABI and Smart Passing decisions remain Gate B-owned.

This is an engineering recommendation, not an owner selection. It cannot be promoted to normative authority without resolving AUTH-01 and recording explicit owner approval.

## 6. Cross-decision dependencies and closure order

Recommended sequence:
1. Resolve AUTH-01 Path A/Path B.
2. D01–D04: identity, value domain, representation and alias policy.
3. D05: legal source positions/operations, reconciled with approved grammar and GA-03/04/06/09/11/12/13.
4. D06–D08: binding, argument and result transfer; reconcile GA-06/07/08/09/13 and SP-031.
5. D09: no-Drop/ownership property and source-only cleanup proof, reconciled with PLACE-013/014/017/018/025.
6. D10–D12: equality, identity-layer mapping, ABI/Smart Passing boundary.
7. Convert accepted clauses into source-level abstract conformance cases; concrete source fixtures wait for grammar/lexical approval.
8. Close dependent Gate B specifications and verifier obligations.
9. Only then authorize type/binding producers, frontend and lowering implementation.

D06–D09 are coupled: no-Place/ownership claims are not valid if call arguments/results can borrow, escape, retain or hide ownership. D08 cannot be closed by argument-only PPP; SP-031 remains independent. D09 cannot close panic/unwind/runtime cleanup.

## 7. Minimum acceptance criteria for detailed GA-05 closure

GA-05 cannot be marked closed until all of the following are true:
- AUTH-01 path is explicitly selected and provenance is recorded;
- each D01–D12 card has an explicit owner disposition or a documented reason why it is outside GA-05;
- accepted clauses exist in a versioned normative authority, not only in this packet;
- grammar and type/operation allowlist are mutually consistent;
- source Type identity/domain/alias/equality are unambiguous;
- parameter, argument, result and return semantics are complete;
- address, borrow, escape, ownership payload and Drop exclusions are compiler-checkable;
- exceptional/runtime behavior is not accidentally excluded by the ownership proof;
- source-to-IR value preservation and identity mapping are specified;
- Windows x64 ABI and Smart Passing/SP-031 are closed in their own authorities;
- positive and negative abstract conformance cases are approved;
- independent verifier, provenance, invalidation and fail-closed behavior are specified.

Passing this checklist is not a claim that implementation already exists.

## 8. Abstract conformance catalogue

Concrete Cyrastra source fixtures are intentionally deferred until grammar/lexical authority is approved.

**Type identity/value**
- accept one approved canonical Type identity;
- reject unknown, unsigned, different-width or unapproved source types;
- reject aliases if D04 selects an empty alias set;
- preserve mathematical value domain and signedness metadata;
- reject source compatibility inferred solely from equal LLVM carriers.

**Binding and calls**
- accept immutable parameter reference;
- reject parameter assignment, address-taking, address comparison and borrow;
- accept only exact-type direct call to a resolved in-profile callee;
- reject indirect, external, callback, FFI and out-of-profile calls;
- reject call arguments that borrow, retain or expose caller storage;
- reject stale/unresolved callee identities.

**Results and ownership**
- accept exact-type logical result forwarding;
- reject result alias/borrow/retention of source storage;
- reject Drop-bearing/ownership-bearing type or operation;
- reject incomplete or stale ownership-cleanup proof;
- keep panic/divergence/exception/unwind/cancellation tests separate from no-Drop tests.

**IR and ABI**
- preserve source Type and declaration provenance through logical IR;
- reject malformed or stale Type IDs;
- verify source-to-IR mapping for every admitted operation;
- keep logical and ABI-lowered signatures distinct;
- test Windows x64 parameter/result classification independently;
- test SP-031 result/return path independently from argument PPP.

## 9. Decision record template

Record final owner choices only in the canonical Gate A register and the relevant Gate B register. This template is for preparing that update; an empty field is not approval.

| Field | Value |
|---|---|
| Packet review IDs | D01–D12 |
| AUTH-01 path | Unselected |
| Owner disposition per card | Not recorded |
| Rationale / conditions | Not recorded |
| Normative authority document/version | Not recorded |
| Effective ICP-1 profile version | Not recorded |
| Gate B dependencies accepted for follow-up | Not recorded |
| Conformance evidence | Not implemented |
| Implementation authorization | Not granted |

## 10. Current status and non-claims

- ICP-1 Option A direction: **Accepted**.
- AUTH-01 Path A/Path B: **Open / unselected**.
- Detailed GA-05: **Open / blocking**.
- CYR-DOC-0025: **Unverified**.
- Gate A and Gate B: **Open**.
- D01–D12: review cards only; no detailed owner dispositions recorded.
- No source type specification is made normative by this packet.
- No Place/ownership non-applicability proof is established.
- No type checker, Type registry, source-to-IR mapping, ABI classifier or source-to-object compiler implementation is claimed.
- Compiler implementation progress remains **10%**.

## 11. Changelog

- **2026-12-23:** Created a detailed GA-05 owner decision packet aligned with the accepted ICP-1 Option A direction. Separated accepted profile premises from open source Type clauses, provided twelve review cards, distinguished owner restrictions from normative/compiler proof obligations, and preserved AUTH-01 and Gate B blockers. No owner decision or implementation status changed.


## 15. Authority-path reconciliation — 2026-12-24

The owner selected **Path B** on 2026-12-24. The new authority track is CYR-SPEC-P1-01 v0.1.0 at `docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.1.0.md`. This is a new bounded specification, not recovered historical text. The earlier statement in §1 that AUTH-01 remains unselected is historical and is superseded by this dated decision note. D01–D05 and D10 remain detailed owner choices; D06–D09 and D11–D12 retain accepted direction/premises but require exact normative wording and compiler proof. See `Cyrastra_P1_01_GA05_Closure_Worksheet_v0.1.0.md`. No detailed GA-05 clause is approved by Path B alone; Gate A/B remain Open.
