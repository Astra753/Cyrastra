# Cyrastra — ICP-1 Detailed Source Type Decisions D01–D04 and D10

**Decision ID:** CYR-DEC-GA05-TYPE-CORE-001  
**Date:** 2026-12-25  
**Authority:** Project technical decision under the owner's explicit delegation to accept verified, bounded engineering decisions  
**Scope:** CYR-SPEC-P1-01 / ICP-1 only  
**Status:** D01, D02, D03, D04 and D10 Accepted within the exact scope below; D05–D09 and D11–D12 retain their prior states; GA-05 remains Open / blocking  
**Branch:** develop

## 1. Decision basis and verification

This decision follows direct review of the canonical Gate A register §§24–28; Path B authority CYR-SPEC-P1-01 v0.1.0; GA-05 D01–D12 decision packet; D01–D12 consistency/closure audit; GA-05 proof-obligation matrix v0.1.1; source identity/value-preservation boundary audit dated 2026-12-25; CYR-DOC-0084, 0086, 0088 and 0094 drafts; and accepted CYR-DEC-TYPE-MAP-001 mapping architecture.

The owner delegated authority to make sound technical decisions when checked against Cyrastra's performance-first goals and established language architecture. The chosen package is the narrowest internally consistent interpretation of accepted ICP-1 Option A and Path B. It introduces no arithmetic, literal, conversion, pointer, aggregate or ABI behavior. The five choices are mutually consistent and do not close the coupled D05–D09 obligations.

## 2. Accepted dispositions

### D01 — Canonical source spelling and identity

**Accepted:** Int64 is the sole canonical built-in source type spelling in ICP-1.

- The spelling is exact and case-sensitive: Int64.
- No other spelling denotes this type in ICP-1.
- The semantic identity is the built-in Int64 type defined by the exact CYR-SPEC-P1-01 profile/authority generation.
- Within one compatible profile generation, every occurrence of the canonical type resolves to the same semantic source-type identity.
- A source spelling is a lookup token, not the identity itself. Internal handles/IDs remain compiler implementation references and must not be treated as globally persistent semantic identities.
- Cross-profile or cross-authority reuse requires an explicit compatibility relation; spelling equality alone is insufficient.

This decision does not prescribe numeric encoding, bit allocation, ID representation, interning algorithm or cache key.

### D02 — Width, signedness and mathematical value domain

**Accepted:** ICP-1 Int64 is a signed fixed-width 64-bit integer with the mathematical value domain −2^63 through 2^63−1 inclusive.

The domain is independent of host integer width, LLVM carrier choice, pointer width and target ABI.

P1-01 currently excludes arithmetic, numeric literals as value producers, bitwise operations, casts and conversions. Therefore this decision does not define overflow behavior for excluded operations. Any later profile that admits arithmetic or conversion must separately specify overflow, underflow, parsing, conversion and exceptional-value behavior before those operations are implemented.

### D03 — Value semantics and representation observability

**Accepted:** ICP-1 Int64 has representation-independent mathematical value semantics. Its physical bit representation is not source-observable.

- No two's-complement representation guarantee is made by this source contract.
- Endianness, padding, register choice, stack location, spill location and LLVM type spelling are not source semantics.
- P1-01 excludes operations that inspect or reinterpret the representation, including bitwise operations, pointer casts, raw memory access and representation-dependent serialization.
- Equality/compatibility decisions are based on source type identity and approved value semantics, never on physical representation.

This preserves backend freedom and allows later target-specific optimization without changing source meaning. It does not prevent a future profile from defining explicit representation-level facilities.

### D04 — Alias policy

**Accepted:** the ICP-1 source alias set is empty.

Only exact Int64 is accepted. Int, Long, case variants and any other unlisted spelling are rejected as source type names in this profile.

This is a P1-01 profile restriction only. It does not prohibit aliases in the full Cyrastra language or later profiles. Internal canonicalization/interning of the single semantic type is not a source alias.

### D10 — Type equality and conversion policy

**Accepted:** ICP-1 type compatibility uses exact canonical source-type identity.

- The only admitted source type is the canonical ICP-1 Int64.
- No implicit promotion, conversion, cast, reinterpretation or overload conversion is admitted.
- A conversion is not implied by equal width, equal value domain, equal LLVM carrier, equal ABI class or matching layout.
- Any future explicit conversion must be separately admitted by source semantics and represented explicitly in the logical IR contract.
- Mapping a source type to a logical IR type is not itself a conversion.

This rule is intentionally strict for the first profile and does not settle conversion semantics for later language profiles.

## 3. Coupling and non-decisions

These dispositions do not approve or close:
- D05: legal source positions and expression allowlist;
- D06: complete parameter binding/address-observability proof;
- D07: argument transfer, callee eligibility, borrow/retention/escape proof;
- D08: result provenance, aliasing and return transfer proof;
- D09: ownership/Place/Drop/Cleanup non-applicability producer and proof;
- D11: concrete Type ID schemas and source-to-IR mapping entries;
- D12: ABI/PPP/Smart Passing route.

The previously accepted ICP-1 direction and accepted source-to-logical-IR mapping architecture remain in force. CYR-DEC-TYPE-MAP-001 supplies the mapping boundary but does not choose an LLVM carrier or ABI class.

The accepted Int64 mathematical domain does not prove absence of Place, ownership, Drop, panic, divergence, exceptions, unwind, cancellation or runtime cleanup. Those are independent proof obligations.

## 4. Consequences and implementation boundary

The P1-01 normative authority may now state the five accepted decisions exactly as above. The compiler may not yet implement a conforming lexer/parser, type checker or source-to-IR path: Gate A remains open, D05–D09 and call/return/effect decisions remain unresolved, and Gate B contracts remain open.

Permitted follow-up work: update normative text and decision provenance; add abstract, syntax-neutral conformance fixtures; refine compiler-owned proof obligations and downstream Gate B contracts.

Not authorized: inventing a source grammar; implementing type identity from spelling alone; selecting an LLVM carrier or Microsoft x64 ABI classification by assumption; implementing arithmetic/overflow/conversion semantics; using scalar width or representation to infer no-Place/no-Drop.

## 5. Reopening criteria

Reopen any accepted disposition only if a verified language requirement conflicts with the exact bounded rule; the P1-01 profile must admit an additional type or source spelling; a later-approved source operation requires representation-visible or conversion semantics; or compatibility with a formally recovered historical authority demonstrates a material conflict.

A reopening must identify the affected decision, source compatibility impact, Gate B consequences and new positive/negative fixtures. Convenience or backend preference alone is insufficient.

## 6. Changelog

- **0.1.0 — 2026-12-25:** Accepted bounded ICP-1 dispositions D01, D02, D03, D04 and D10. D05–D09 and D11–D12 remain open/conditional as previously recorded. GA-05, Gate A and Gate B remain Open; no frontend or lowering implementation authorized.
