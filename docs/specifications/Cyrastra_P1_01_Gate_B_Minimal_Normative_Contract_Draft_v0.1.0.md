# Cyrastra P1-01 — Gate B Minimal Normative Contract Draft

**Document ID:** CYR-P1-01-GATE-B-MINIMAL-CONTRACT  
**Version:** 0.1.0  
**Status:** Draft / Proposed — not normative authority; owner approval required  
**Branch:** `develop`  
**Created:** 2026-12-24  
**Gate state:** Gate A Open; Gate B Open  
**Prerequisite authority:** `Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.1.0.md`  
**Related audit:** `audits/Cyrastra_P1_01_Gate_B_Cross_Contract_Consistency_Audit_v0.1.0.md`

## 1. Purpose

This document consolidates the smallest proposed Gate B contract boundary for the bounded P1-01 compiler slice. It is intended to make the dependencies between logical IR, type/signature validation, call semantics, control flow, Place/ownership analysis, target ABI classification and optional Smart Passing explicit.

It is a new proposal, not a reconstruction of historical CYR-DOC originals and not a replacement for the owning specifications CYR-DOC-0089/0094/0095/0091/0083/0074/0084/0088. If this draft conflicts with an owner-approved decision or the future normative P1-01 specification, the approved authority prevails.

**No item in this document is Approved by publication.** All candidate rules below remain Proposed until the owner records the relevant decision IDs as Accepted.

## 2. Scope boundary

The intended first slice is a single compilation unit containing ordinary statically typed functions, parameter references, direct calls and one normal result path, using the narrow ICP-1 Option A type direction already accepted at the profile-direction level.

The following remain outside the scope unless explicitly admitted by Gate A:
- local variable declarations and mutable storage;
- literals, arithmetic, casts and other value-producing expressions;
- generics, traits, aggregates, pointers and user-defined types;
- indirect calls, function pointers, dynamic dispatch and FFI;
- multi-block control flow, loops and exceptional CFG;
- async/task operations and runtime operations;
- cross-module linking and stable external ABI promises.

This list is a candidate feature boundary, not a claim that the corresponding source grammar or semantics are already approved. In particular, GA-05's detailed source Type contract remains blocking.

## 3. Contract layers and authority

| Layer | Normative owner when approved | Contract responsibility | Explicit non-responsibility |
|---|---|---|---|
| Source language | CYR-SPEC-P1-01 and Gate A decisions | Source types, grammar, scopes, argument evaluation, call effects, return and termination semantics | IR layout, machine registers |
| Typed frontend | CYR-DOC-0084 and approved frontend contract | Resolved declarations/references, logical types, semantic facts, source provenance | Physical ABI assignment |
| Logical IR | CYR-DOC-0089 and CYR-DOC-0094 | Function/value/type identity, ordered logical operands, calls, results, terminators, provenance | Source grammar and target register placement |
| CFG/semantic verifier | CYR-DOC-0091 plus IR verifier contract | Structural validity, definitions/uses, termination and required semantic invariants | Assuming that a call returns normally |
| Place/ownership | CYR-DOC-0083 | Place, initialization, Move, Borrow, Drop and cleanup facts, or a compiler-checkable proof of non-applicability | Inferring non-applicability from a scalar backend carrier |
| ABI classifier | CYR-DOC-0095 and selected target profile | Target-specific physical parameter/result classification and calling obligations | Changing logical source/IR types |
| Smart Passing | CYR-DOC-0074 and approved integration contract | Optional proposal for semantic-to-carrier transformations with evidence | ABI classification or self-approval |
| LLVM/backend | CYR-DOC-0088 and backend contract | Lower validated logical and physical contracts to target code | Redefining source semantics or bypassing verification |

A layer may consume facts from another layer only through an explicit, versioned contract. A lower layer must not manufacture or reinterpret a fact owned by a higher layer.

## 4. Logical IR minimum profile

The following structural model is proposed for the first bounded slice:

1. One IR compilation unit represents the one source compilation unit admitted by Gate A.
2. The unit contains uniquely identified function definitions.
3. Each function has one ordered logical parameter list, one logical result Type identity and one entry block.
4. Each parameter is represented as a definition of a logical SSA value at function entry.
5. The entry block contains an ordered sequence of supported operations and exactly one final terminator.
6. Each operation result, if any, defines a unique SSA value.
7. Every SSA use refers to a definition valid under the selected one-block ordering and function scope.
8. The initial operation family is limited to the direct-call behavior required by the approved source subset. This draft intentionally does not assign a concrete opcode name, operand encoding or serialized record schema.
9. The normal return terminator refers to a logical value compatible with the function's declared result Type.
10. Every diagnostic-relevant IR entity retains source provenance or an explicit synthetic-origin marker.

### 4.1 SSA and identity invariants

- Function, block, operation and value identities must be unique within their explicitly defined identity scope.
- A value has exactly one defining origin: a function parameter or one operation result.
- Duplicate definitions, unresolved uses, cross-function uses and invalid identity references are rejected.
- Definition-before-use is checked in the one-block profile.
- Numeric IDs are identifiers, not semantic type equality or proof of provenance.
- The concrete ID allocation, lifetime, context ownership and serialization remain decisions of CYR-DOC-0089/0094.

### 4.2 Deliberately deferred IR features

Block arguments, inter-block edges, dominator trees, dominance frontiers, constants, nested regions, multi-result operations, memory operations, aggregate values, exceptional edges and persistent textual/binary IR serialization are not instantiated by this proposed profile. Their general designs are not deleted or globally decided.

## 5. Logical type and function signature contract

### 5.1 Source and IR type separation

The source Type identity, logical IR Type identity, LLVM carrier type and target ABI class are separate identity/representation domains.

If and only if Gate A approves the detailed GA-05 source contract, the first profile may map its single approved source signed-64-bit type to one corresponding logical IR integer Type. The exact source spelling, canonical identity, aliases, value domain, representation and legal positions must come from the approved GA-05 text; this draft does not choose them.

LLVM `i64` is a possible backend carrier, not the source Type definition and not the logical IR Type identity.

### 5.2 Type identity and compatibility

The approved IR type contract must define:
- the scope in which a Type identity is valid;
- how missing, foreign and stale Type identities are rejected;
- exact equality/compatibility for the admitted primitive;
- how signedness and width are preserved;
- how source Type provenance survives lowering.

A raw numeric Type ID must not be treated as globally meaningful unless the approved identity model guarantees that property.

### 5.3 Function signatures

A logical function signature is target-independent and contains:
- exact function identity;
- ordered parameter Type identities;
- one result Type identity for this candidate profile;
- any source-approved semantic parameter/result mode required for validation.

It must not contain physical register assignments, stack offsets, shadow-space layout, LLVM calling-convention spelling or machine preservation rules.

The legality of zero-parameter functions, zero-argument calls, parameter/result aliasing, and the precise argument value domain remains subject to Gate A owner decisions and the P1-01 grammar consistency audit. This draft intentionally does not resolve those questions.

## 6. Direct-call and effect contract

A supported direct call must refer to the exact resolved callee function identity. Its logical operands are ordered and must match the approved callee signature in count and logical Type compatibility.

The call contract must preserve the source-defined argument evaluation order. The IR must not reorder, duplicate or omit argument evaluation unless a separately approved semantic rule permits it.

The following are distinct facts and must not be conflated:
- the callee declaration is resolved;
- argument count and logical types are valid;
- the call operation is structurally valid;
- the call may produce a value on a normal-return path;
- the callee is proven to return normally;
- the call is pure or has no observable effects.

A result Type does not prove normal return. Acyclic call graphs alone do not prove absence of divergence, panic, unwind or other exceptional behavior.

**Proposed conservative rule:** unknown call effects remain unknown/conservative and must not be treated as pure. The exact effect lattice, divergence/non-returning representation, panic/unwind behavior and permitted call graph policy require Gate A and owning-spec decisions.

No compiler optimization may remove, duplicate or reorder a call based solely on this draft.

## 7. Return and control-flow contract

The candidate one-block IR function has one entry block and one final normal-return terminator. Operations after a terminator are invalid. The normal-return value must match the logical result Type.

This does not settle whether the source subset can express:
- a call that never returns;
- a panic or exceptional exit;
- cleanup or Drop during exit;
- cancellation or unwinding;
- a function with no normal return.

Gate A must either exclude these behaviors from the first source subset with precise semantics, or Gate B must represent the necessary non-normal exits and cleanup obligations. The implementation must not silently convert an unknown call into a guaranteed normal return.

Full multi-block CFG, loops and dominance algorithms may be deferred while the approved subset is genuinely one-block and straight-line. The verifier still checks entry-block existence, ordered operations, valid definitions/uses, one final terminator and the approved termination/effect constraints.

## 8. Place, ownership, initialization and Drop

SSA value identity is not Place identity. The absence of a pointer or aggregate in the first profile does not by itself prove that ownership or cleanup obligations are absent.

Before omitting Place/ownership machinery from the bounded profile, the compiler must have an approved, checkable non-applicability proof covering:
- the complete Gate A source construct inventory;
- the exact admitted Type contract;
- parameter initialization and call-boundary semantics;
- Move/copy/borrow/reference and address-identity behavior;
- Drop/destructor and cleanup obligations;
- normal and non-normal exit paths;
- the exact source/IR snapshot and relevant contract versions.

The proof must be produced or independently validated by compiler-owned analysis. A Smart Passing package cannot authoritatively certify its own applicability. If the proof is unavailable, stale or incomplete, the compiler must retain the required Place/ownership analysis or reject the unsupported profile; it must not assume non-applicability.

The detailed choice between full minimal Place facts and a profile-level proof remains Open under CYR-DOC-0083 and the Gate A decisions.

## 9. ABI boundary

### 9.1 Mandatory classifier

Physical call emission requires an independent ABI classification for the logical signature and exact target profile. ABI classification is mandatory regardless of whether Smart Passing/PPP is selected.

### 9.2 Candidate target profile

The existing proposal identifies Windows x86-64 / Microsoft x64 as the first target ABI family and proposes the project profile key:

`cyrastra.windows-x86_64.microsoft-x64.int64.v1`

This key, its detailed classification rules and its versioning policy remain Proposed. The accepted platform direction does not automatically approve this project profile.

### 9.3 Logical-to-physical separation

The ABI classifier consumes a validated logical signature and returns a separate physical classification. That result is tied to:
- target triple and target descriptor;
- project ABI profile identity and version;
- logical signature identity;
- relevant data-layout and backend capability context.

Physical classification may describe registers, stack slots, shadow/home space, alignment, preserved/clobbered registers and physical result transport. None of those facts may be written back as source-level semantics or overwrite the logical signature.

An unsupported classification must fail explicitly. No silent fallback to another calling convention is permitted.

### 9.4 Toolchain separation

The project ABI profile and toolchain identity are distinct. The physical build/classification fingerprint must eventually include both the ABI profile version and the relevant LLVM/backend/target configuration. Updating LLVM must not silently redefine the project ABI; changing the project ABI must invalidate dependent physical artifacts.

The exact fingerprint schema, linker, Windows SDK, deployment baseline and LLVM version policy remain separate toolchain decisions.

## 10. Smart Passing boundary

The project's separate Smart Passing component architecture is Accepted. Its concrete package API, PPP schema, pipeline placement, validator contract and first-slice applicability are not.

The following invariants are proposed:
1. Smart Passing does not own source semantics, type identity, ownership facts or ABI classification.
2. It may propose a semantic-to-carrier transformation only from current, compiler-owned evidence.
3. It cannot approve its own proposal or set compiler-owned validation state.
4. The compiler independently validates the proposal against the current IR snapshot, semantic evidence, target ABI classification and backend capability.
5. Missing, stale, contradictory or unknown evidence rejects the proposal; it never becomes an implicit identity plan.
6. Rejection of a PPP proposal does not itself authorize physical emission. An independently approved ABI-only path must exist, otherwise compilation stops.
7. No physical call is emitted without successful ABI classification.

### 10.1 Open integration choice

The owner must explicitly select one of:
- **PPP path:** PPP is used for the admitted call boundary and validated by the compiler; or
- **ABI-only path:** Smart Passing is not in the first physical call path, and the compiler uses a separately approved direct semantic-to-ABI contract.

This draft does not choose between them.

### 10.2 SP-031 result boundary

The recommended narrow boundary is for Smart Passing to cover call arguments only, while logical call results and function returns remain owned by IR and ABI lowering. However, this is not an approved SP-031 decision. Result handling must be stated explicitly in the owner decision and tests; no implicit expansion of PPP scope is permitted.

## 11. Verifier pipeline

The following phase separation is proposed. Exact phase order and APIs remain subject to the owning specifications.

| Phase | Minimum responsibility | Reject examples |
|---|---|---|
| 1. Structural IR verification | Valid identities, containment, one entry block, operation ordering, final terminator | Duplicate IDs, invalid function/block references, operation after terminator |
| 2. SSA verification | One definition per value, valid parameter/result definitions, same-function valid uses | Undefined value, duplicate definition, cross-function use |
| 3. Logical type/signature verification | Valid Type identities, parameter/result compatibility, approved source-to-IR mapping | Foreign Type ID, wrong signedness/width, invalid return type |
| 4. Call/effect verification | Exact resolved callee, ordered arguments, arity/type match, approved evaluation/effect facts | Wrong callee, argument mismatch, unproven effect/termination claim |
| 5. Place/ownership verification | Required facts or complete bounded-profile non-applicability proof | Missing Drop/borrow/init fact, stale proof |
| 6. ABI classification/validation | Supported physical signature under exact target/profile | Unsupported type/profile, mismatched caller/callee classification |
| 7. Optional PPP validation | Independent plan/evidence validation if PPP selected | Stale snapshot, unsupported semantic mode, fabricated evidence |
| 8. Backend precondition verification | Only current, validated contracts enter LLVM lowering | Missing validation result, profile mismatch, stale physical contract |

A verifier result must identify the exact IR snapshot and dependencies it validates. Any mutation to a relevant dependency invalidates the corresponding evidence/classification unless an approved preservation rule proves it remains valid.

The ordering between Place/ownership and PPP must ensure that PPP cannot consume unvalidated semantic facts. The final ordering is an owner/specification decision.

## 12. Required conformance evidence

Gate B closure requires positive and negative fixtures at each boundary, including at minimum:

### Logical IR and SSA
- one valid function with parameter definitions and a normal return;
- duplicate function/value identity rejection;
- undefined and cross-function SSA use rejection;
- operation-after-terminator rejection;
- missing or duplicate terminator rejection;
- invalid source provenance rejection.

### Types and signatures
- approved primitive mapping fixture;
- wrong width/signedness rejection;
- foreign/stale Type identity rejection;
- parameter/result mismatch rejection;
- logical signature unchanged across target profile selection.

### Calls and effects
- exact direct callee identity;
- ordered argument and arity/type validation;
- argument evaluation order preservation fixture;
- unknown effects remain conservative;
- no inference of normal return from result Type or acyclic call graph alone.

### Place/ownership
- required Place/ownership/Drop facts validated where applicable; or
- approved profile-level non-applicability proof accepted;
- missing, stale, wrong-snapshot and incomplete proof rejected.

### ABI and Smart Passing
- logical signature mapped to a supported target classification;
- unsupported target/type/profile rejected;
- physical classification changes do not mutate logical IR;
- PPP proposal accepted only with independent current evidence if PPP is selected;
- PPP rejection does not bypass ABI checks;
- ABI-only path tested if selected.

Hand-authored LLVM IR → COFF fixtures remain backend/toolchain evidence only. They are not source-to-IR, compiler ABI-classifier or Smart Passing conformance evidence.

## 13. Owner decisions required before Gate B closure

| Decision group | Required owner disposition | Current status |
|---|---|---|
| Gate A / GA-05 | Exact source Type identity, spelling, domain, representation, aliases, legal positions and transfer semantics | Open / blocking |
| Gate A / GA-06…GA-09, GA-13 | Argument domain/order, call graph and recursion policy, normal-return/effect semantics, result transfer | Open / blocking |
| IR-001/002/004/005/009/012/013 | Minimal identity, SSA, function/block, call/return, provenance and verifier contract | Open |
| TYPE-001/003/005/006/022/028 | Type identity/equality, admitted primitive, signedness/width and signature mapping | Open |
| CFG-001/002/004/007/011/017/021 | One-block termination and non-normal-exit policy | Open / conditional |
| IR-007/008 + PLACE decisions | Place/ownership/Drop facts or valid non-applicability proof | Open / blocking |
| ABI-001/002/003/004/006/007/008/024 | Logical signature and selected versioned physical ABI contract | Open |
| SP-010/013/014/020/031 + ABI-025 | PPP vs ABI-only, evidence policy, placement and result boundary | Open |
| IR-009 + TYPE-029/030 + ABI-030/034 | Verifier phase contract and conformance fixtures | Open |

No decision group is closed by this draft. Proposed recommendations must be copied into the canonical owner decision registers and explicitly accepted there before this document can be promoted.

## 14. Gate B exit criteria

Gate B may close only when:
- Gate A has closed the exact source subset and detailed GA-05/call/return semantics;
- logical IR identity, SSA, type/signature, call and terminator contracts are approved;
- all applicable Place/ownership obligations are represented or proven inapplicable;
- the selected target ABI profile and physical classification contract are approved;
- PPP-vs-ABI-only and SP-031 are explicitly decided;
- verifier phase responsibilities and fail-closed invalidation are approved;
- positive/negative fixtures pass for all accepted invariants;
- canonical decision registers and the normative P1-01 specification record the approvals and traceability.

Until then, Gate A and Gate B remain Open. This draft does not authorize conforming Lexer/Parser, source-to-IR, ABI or Smart Passing implementation.

## 15. Non-decisions

This document does not approve:
- the detailed source `Int64` contract or any source grammar production;
- a concrete IR opcode catalogue, serialized IR schema or numeric ID allocator;
- the candidate Windows ABI profile key or its full rule set;
- a PPP schema, package API or integration option;
- a particular LLVM calling-convention enum or linker;
- exception, panic, unwind, cancellation or cleanup semantics;
- the order of every compiler pass;
- implementation of a lexer, parser, typed frontend, IR, verifier or backend.

## 16. Changelog

- **0.1.0 — 2026-12-24:** Initial consolidated Gate B minimal contract draft. Establishes proposed layer ownership, logical/physical separation, conservative call/effect boundary, Place/ownership proof requirement, mandatory ABI classification, optional Smart Passing and verifier/conformance responsibilities. No owner decision approved.
