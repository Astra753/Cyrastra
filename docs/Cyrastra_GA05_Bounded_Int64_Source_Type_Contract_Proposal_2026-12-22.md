# Cyrastra GA-05 — Bounded Int64 Source Type Contract Proposal — 2026-12-22

**Status:** Draft / Proposed — owner decision required; no type approved  
**Gate:** A / GA-05, with Gate B TYPE/ABI dependencies  
**Target profile:** Windows x86-64, `x86_64-pc-windows-msvc`, COFF, Microsoft x64 ABI family  
**Related investigation:** `Cyrastra_GA05_Source_Scalar_Type_and_Windows_ABI_Investigation_2026-12-22.md`

## 1. Purpose

This document turns the GA-05 evidence investigation into a concrete, reviewable candidate contract for the first P1-01 source type.

It is a proposal, not a normative language specification. It does not recover CYR-DOC-0025, approve `Int64`, close Gate A or Gate B, or authorize a conforming parser/type checker. The owner must explicitly choose the new bounded-contract path or require recovery of the historical source authority.

## 2. Recommendation

For P1-01, consider admitting exactly one source scalar type:

- source spelling: `Int64`;
- canonical source identity: one signed, fixed-width, 64-bit integer type;
- aliases: none in P1-01;
- legal positions: explicit function parameter and explicit function result annotations only;
- expressions: parameter reference or direct-call result only;
- conversions/operators/literals: excluded;
- type compatibility: exact canonical source type identity.

The archive explicitly names `Int64`, but only in overview and Draft / Proposed material. This proposal chooses it as the smallest useful candidate for review, not as a recovered or accepted rule.

## 3. Candidate source semantics

### 3.1 Identity and domain

If approved, `Int64` denotes one distinct source type whose mathematical value domain is:

`−2^63 … 2^63 − 1`.

Its width is exactly 64 bits and does not depend on host architecture or target pointer width. Its signedness is signed.

The exact source type identity must be represented independently of:
- source spelling and alias names;
- AST node identity;
- symbol/declaration identity;
- Cyrastra IR Type ID;
- LLVM type spelling;
- target ABI classification.

No alias is admitted in the P1-01 profile. In particular, `Int` and `Long` are not alternate spellings of the admitted type in this bounded profile. Their full-language status remains a separate decision.

### 3.2 Value and ownership category

Candidate rule for owner review: `Int64` is a plain scalar value with no user-visible object identity, no destructor/Drop behavior, no embedded reference, and no ownership-bearing payload. Passing or returning it preserves the same logical integer value.

This rule is a necessary explicit decision, not a conclusion that follows automatically from the word “scalar”. If the owner does not approve these properties, the Place/ownership/Drop applicability analysis must be reopened and the P1-01 profile expanded accordingly.

The proposal does not define storage address identity, pointer exposure, mutation, atomics, volatile access, serialization, or FFI representation.

### 3.3 Admitted uses

The type may appear only:
- in an explicit parameter annotation of an ordinary function;
- as the explicit result type of an ordinary function;
- as the type of a parameter reference;
- as the logical type of a direct-call result.

No local variable or storage declaration is admitted in the bounded source profile.

### 3.4 Compatibility

For the one-type profile, a parameter argument is compatible with a parameter only when both have the same canonical source type identity. A function result is compatible with its declared result only under the same exact identity rule.

No numeric promotion, narrowing, widening, reinterpretation, implicit conversion, cast, or overload-based conversion is admitted.

Because only one type is proposed, mixed-width and signed/unsigned compatibility rules are outside the profile rather than implicitly defined.

### 3.5 Excluded operations

The P1-01 positive subset excludes:
- integer literals as return operands;
- arithmetic, bitwise, shift and unary operations;
- comparisons and boolean conversion;
- casts and reinterpretation;
- implicit conversions and promotions;
- constants/globals/locals;
- pointer/reference/address operations;
- aggregate construction or extraction.

Therefore this contract does not define overflow, division, shift, comparison, literal inference, or constant-folding semantics. Those remain owned by the future full source type specification and must not be inferred from this restricted profile.

## 4. Representation boundaries

The following mapping is a candidate chain, and each boundary has a separate owner:

| Layer | Candidate | Authority / closure requirement |
|---|---|---|
| Source type | Canonical signed `Int64` | GA-05 and recovered/new source type specification |
| Typed AST | Resolved source Type identity | CYR-DOC-0084 plus source type contract |
| Cyrastra IR | Dedicated signed 64-bit integer IR type entity | CYR-DOC-0089/0094; TYPE-001/003/005/006 |
| LLVM | `i64` | Backend lowering contract, after IR type approval |
| Windows x64 call boundary | Integer argument/result class | CYR-DOC-0095 target profile and ABI classifier |

The LLVM type `i64` is a representation candidate, not the source type definition. The source type identity and signedness must remain available to diagnostics and any future operations whose semantics depend on signedness.

## 5. Windows x64 ABI profile implications

The project has accepted the Windows x86-64 target and Microsoft x64 ABI family. For the proposed 64-bit integer:
- each logical parameter is classified as an integer argument under the selected ABI;
- parameter positions 1–4 use the Microsoft x64 integer argument register positions; later positions use the ABI stack argument area;
- a scalar result fitting in 64 bits is returned through the integer return register;
- caller shadow space, stack alignment, and caller/callee obligations follow the selected Microsoft x64 profile.

For an exactly 64-bit value represented as LLVM `i64`, no width extension or truncation is required merely to adapt the logical width to 64 bits. This does not settle any LLVM attributes, ABI metadata, register allocator behavior, or physical lowering algorithm. Those remain CYR-DOC-0095 / CYR-DOC-0096 implementation decisions.

The ABI classification must be performed from the logical signature and explicit target profile. It must not be inferred from a textual source name or a manually selected LLVM type.

Official platform references:
- Microsoft Learn, *x64 Calling Convention*: https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention
- Microsoft Learn, *x64 Software Conventions*: https://learn.microsoft.com/en-us/cpp/build/x64-software-conventions

## 6. Gate B dependencies

If the owner approves this source contract, the following Gate B items become the minimum relevant dependency set:

| Decision | Required bounded resolution |
|---|---|
| TYPE-001/002 | IR Type entity identity and scope sufficient for the one primitive type |
| TYPE-003 | Admit exactly one signed 64-bit integer primitive in the P1-01 IR profile |
| TYPE-005 | Preserve signedness and 64-bit width; arithmetic/overflow/conversion semantics may remain uninstantiated only while such operations are excluded |
| TYPE-006 | Exact type equality for the admitted primitive; no alias canonicalization needed in P1-01 |
| TYPE-007 | Canonicalization must not merge distinct source identities; implementation strategy may remain open if equality is deterministic |
| TYPE-022 | Function signature references the admitted Type ID for parameters/result |
| TYPE-028 | Preserve source type identity/provenance through lowering |
| ABI-001/002 | Logical signature shape/identity for direct functions |
| ABI-003/004/005 | Explicit versioned Windows x64 ABI profile identity |
| ABI-006 | Direct callee identity and ordered logical arguments |
| ABI-007/008 | Parameter/result classification for this one type |
| ABI-010 | State that no width adaptation is needed for exact 64-bit logical values; define any target-required extension behavior only if applicable |
| ABI-015/016 | Register assignment, shadow space, stack argument area and alignment for the selected profile |
| SP-010/013/014/020 | Explicitly decide whether calls use a validated PPP or a direct ABI-classifier path; do not silently bypass Smart Passing |

This is a dependency proposal, not a closure of these decisions. Place/ownership omission remains conditional on approval of §3.2 and reconciliation with CYR-DOC-0083.

## 7. Source-level conformance plan

Once concrete source grammar is approved, add tests for:

### Positive cases
1. Function parameter declared with the canonical admitted type.
2. Function result declared with the canonical admitted type.
3. Return of a parameter of the same type.
4. Direct call whose argument and result types match exactly.
5. Forwarded call result returned without changing the logical value.
6. Multiple parameters, including calls with more than four parameters, once the source grammar supports them.

### Negative cases
1. Unknown or unapproved type name.
2. Alias spelling `Int` or `Long` if aliases remain excluded from P1-01.
3. Wrong type in a call argument.
4. Wrong return type.
5. Implicit conversion or cast.
6. Literal/operator/local/pointer/aggregate use outside the admitted subset.
7. Unsupported type used in parameter or result position.

Do not author concrete Cyrastra source fixtures until the seven grammar productions and type annotation syntax are approved. Abstract test descriptions may be prepared now.

## 8. IR and ABI conformance plan

### IR tests
- A valid function signature references the approved signed-64-bit IR Type ID.
- A call argument with a different Type ID is rejected unless the approved equality contract says they are equivalent.
- A return value must match the logical result type.
- Source Type identity and source provenance remain traceable after lowering.
- Malformed/unknown Type IDs are rejected.
- Target-specific ABI data is absent from target-independent logical IR.

### ABI tests
- Caller and callee use the same explicit Windows x64 ABI profile/version.
- Integer parameters in register positions and stack positions are classified consistently.
- Return classification is consistent with the scalar 64-bit rule.
- The ABI-lowered signature remains distinct from the logical signature.
- Unsupported/stale profile or layout facts are rejected.
- Compiler-generated LLVM/COFF fixtures eventually replace manual LLVM-only evidence for end-to-end conformance.

## 9. Open decisions that this proposal intentionally does not settle

- Whether the historical CYR-DOC-0025 can be recovered.
- Whether the owner selects the new bounded-contract path.
- Whether the source name `Int64` is retained or changed.
- Full-language `Int`/`Long` alias status.
- Two's-complement representation as a language-visible guarantee versus mathematical value-domain wording.
- Exact Cyrastra IR Type ID schema and signedness encoding.
- Exact LLVM attributes and ABI-lowering algorithm.
- Smart Passing PPP versus direct classifier route.
- Diagnostic codes, wording, coordinate units and parser recovery.
- Source grammar and concrete annotation/call syntax.

## 10. Owner decision record (not yet completed)

| Field | Value |
|---|---|
| Decision | GA-05 bounded Int64 profile |
| Proposed disposition | Approve / Approve with edits / Reject / Defer |
| Owner | Not recorded |
| Decision date | Not recorded |
| Authority path | Recover CYR-DOC-0025 / Approve new bounded P1-01 source type contract |
| Approved specification version | Not recorded |
| Related Gate B decisions | TYPE-001/002/003/005/006/007/022/028; ABI-001…008/010/015/016; SP-010/013/014/020 |
| Conformance evidence | Not implemented |

## 11. Status

This document is a decision-ready proposal only. No source type is approved. GA-05 remains Open; Gate A and Gate B remain Open. No parser, type checker, IR type registry, ABI classifier, LLVM lowering, or compiler source-to-object implementation is authorized or claimed by this proposal.


## 12. Windows x64 ABI follow-up

The target-specific ABI candidate is documented separately in `Cyrastra_Gate_B_Windows_x64_Int64_ABI_Profile_Proposal_2026-12-22.md`. The source contract remains target-independent: source `Int64` identity/width/signedness must not depend on RCX/RDX/R8/R9, stack slots, RAX or LLVM calling-convention details. No ABI decision is approved by the source-type proposal.


## 13. Source type identity and value semantics closure follow-up

See the [GA-05 Source Type Identity and Value Semantics Closure Audit](Cyrastra_GA05_Source_Type_Identity_and_Value_Semantics_Closure_Audit_2026-12-22.md). The audit identifies unresolved owner choices around representation, formal by-value parameter/result semantics, address observability and compiler-checkable Place/ownership applicability. This proposal remains Draft / Proposed; no source type is approved and GA-05 remains Open / blocking.


## 14. Detailed owner decision packet — 2026-12-23

The [GA-05 Detailed Source Type Contract Decision Packet](Cyrastra_GA05_Detailed_Source_Type_Contract_Decision_Packet_2026-12-23.md) now separates the accepted ICP-1 Option A direction from twelve unresolved detailed source-type clauses (D01–D12). It covers source Type identity/spelling, width/domain, representation, aliases, legal positions/expressions, parameter binding, argument transfer, result transfer, Drop/ownership, compatibility, identity-layer boundaries and target/Smart Passing separation.

The packet does not choose AUTH-01 Path A/Path B. Its review identifiers are not canonical Gate A IDs and its engineering recommendations are not owner decisions. The accepted ICP-1 premises remain accepted; detailed GA-05 remains Open / blocking until a versioned normative authority and compiler-checkable closure evidence exist. No implementation is authorized.


## 15. Path B reconciliation — 2026-12-24

The owner selected Path B. The new source authority is CYR-SPEC-P1-01 v0.1.0. This supersedes the proposal's former unresolved authority-path question only; it does not approve the candidate spelling `Int64`, exact value domain, representation, alias policy, expression inventory, or any Gate B mapping. Those remain governed by the GA-05 closure worksheet and canonical GA register. CYR-DOC-0025 remains Unverified, not recovered or superseded.
