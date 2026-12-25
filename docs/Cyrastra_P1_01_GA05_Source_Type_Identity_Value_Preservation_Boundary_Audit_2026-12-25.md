# Cyrastra P1-01 — GA-05 Source Type Identity & Value-Preservation Boundary Audit

**Document ID:** CYR-P1-01-GA05-SOURCE-TYPE-IDENTITY-BOUNDARY-AUDIT  
**Version:** 0.1.0  
**Date:** 2026-12-25  
**Status:** Cross-specification engineering audit / Proposed — non-normative; no owner decisions recorded  
**Branch:** `develop`  
**Scope:** Reconcile GA-05 D01–D05 and D10–D12 across source Type identity, typed frontend, logical IR Type identity, value semantics, LLVM carrier, layout and target ABI.

## 1. Executive conclusion

GA-05 cannot be closed by choosing a spelling such as `Int64`, assigning an LLVM `i64` carrier, or selecting the Microsoft x64 target. These are separate decisions in separate identity domains.

The audit finds that the current specifications are directionally consistent about separating source semantics, logical IR types, backend representation and ABI classification. They do not yet define the normative relations between those domains. The source contract, canonical identity scope, equality rule, signed-64 mathematical domain, representation observability, alias/conversion policy, legal source positions, and lowering preservation relation remain open.

The safe next step is to close the owner decisions and their proof obligations explicitly, not to create a type checker or silently choose the obvious implementation representation.

## 2. Authority and source documents

| Concern | Candidate owner | Current boundary |
|---|---|---|
| Source spelling, source Type identity, source equality, value domain, source positions and conversions | CYR-SPEC-P1-01; canonical GA-05 D01–D05/D10 | Normative source contract; currently Open |
| Source type fact and typed semantic metadata | CYR-DOC-0025 lineage; CYR-DOC-0084 v0.2 | Producer and Typed AST representation; canonical identity algorithm remains Open |
| Logical IR Type identity, equality, canonicalization and layout | CYR-DOC-0094 v0.2 | Owns IR TypeId and logical IR type/layout contracts; decisions TYPE-001… remain Open |
| Source-to-IR mapping and semantic preservation | CYR-DOC-0088 v0.2 | Owns lowering boundary and preservation obligations; LOWER-002 remains Open |
| Session/snapshot compatibility and evidence freshness | CYR-DOC-0086 v0.2; frontend lifecycle CYR-DOC-0085 v0.2 | Owns snapshot/session and frontend fact lifecycle; exact identity schema remains Open |
| Physical parameter/result classification | CYR-DOC-0095 v0.2 | Owns target ABI classification; must not redefine source or logical type meaning |
| Optional physical transfer optimization | CYR-DOC-0074 v0.2 | Smart Passing is separate; must preserve source and logical semantics |

These roles may be implemented in shared components, but their decisions and evidence must remain distinguishable. A lower layer cannot silently become the authority for an upper layer.

## 3. Four identity domains plus their handles

The following domains must not be collapsed:

1. **Source type identity** — the language-level type selected by source type resolution under a specific language/profile authority.
2. **Logical IR type identity** — the IR type entity referenced by typed IR values, operands and signatures.
3. **LLVM carrier identity/representation** — the backend type/representation selected by lowering and target data-layout constraints.
4. **ABI classification** — the target-specific physical classification of a logical parameter/result at a call boundary.

An implementation handle such as `SourceTypeId` or `IR TypeId` is not automatically a globally stable semantic identity. Its scope, lifetime, equality and persistence rules must be specified. In particular:

- AST NodeId identifies a syntax/semantic node, not a type.
- SymbolId identifies a declaration, not a type.
- SourceTypeId identifies or references a source semantic type, not its spelling alone.
- IR TypeId identifies an IR type entity, not a source type or LLVM object.
- LLVM type equality does not prove source type equality.
- ABI class equality does not prove source type or logical IR type equality.

The compiler must preserve explicit provenance/mapping between domains where a later consumer needs it. It must not infer an upstream identity from a downstream representation.

## 4. GA-05 closure obligations by decision

### D01 — Source spelling and canonical identity

**Known:** the project accepted the high-level ICP-1 direction of one canonical signed-64 source type. The exact spelling and detailed identity rule remain Open.

**Required owner decisions:**
- exact canonical source spelling and lexical category;
- whether the source identity is profile-scoped, language-version-scoped, or has another explicit scope;
- exact equality predicate for source types;
- whether aliases exist in P1-01 and, if none, the explicit closed alias inventory;
- rejection behavior for unknown, case-variant and excluded names.

**Required compiler proof:**
- every admitted type annotation resolves to one authoritative SourceType identity;
- repeated uses under the same applicable source contract resolve consistently;
- unresolved/unsupported spellings cannot acquire a default or inferred type;
- equality decisions use the source type relation, never carrier equality.

**Not yet decided:** whether SourceTypeId is interned per compilation context, language profile, compiler process, or another scope. The audit does not select an ID allocation algorithm or promise stable numeric IDs across sessions.

### D02 — Width, signedness and mathematical domain

**Known:** signed 64-bit is the accepted direction. Exact normative wording and edge semantics remain Open.

**Required owner decisions:**
- exact mathematical value domain;
- signedness and width;
- whether the domain is independent of host integer types and target data model;
- overflow, underflow, parsing and conversion behavior wherever those operations are admitted.

**Required compiler proof:**
- source semantic metadata carries the approved domain independently of LLVM/host types;
- target changes cannot change the source value domain;
- every admitted operation and conversion preserves or explicitly implements the domain;
- no host-language signed overflow assumption is used as the language definition.

The often-proposed interval `−2^63 … 2^63−1` remains a candidate pending the owner disposition. This audit does not approve it.

### D03 — Value semantics and representation observability

**Required owner decisions:**
- whether source values are abstract mathematical values with representation opacity;
- which operations, if any, expose bit patterns, endianness, padding or storage representation;
- the exact semantic preservation relation required during lowering.

**Required compiler proof:**
- every admitted source operation is interpreted according to the source contract;
- LLVM carrier selection cannot introduce observable semantics excluded by the source contract;
- representation-sensitive operations are rejected unless explicitly admitted and specified;
- cross-target lowering preserves the source-level behavior.

No bitwise, reinterpretation, layout or serialization guarantee may be inferred merely from a fixed-width source type.

### D04 — Alias policy

The P1-01 profile needs a closed, deterministic spelling set. The candidate empty-alias policy is not owner-approved.

If the owner selects no aliases, the compiler must reject all unlisted aliases before typed IR and prevent imports, metadata or internal canonicalization from making them valid source spellings. Internal type interning is not a source alias.

### D05 — Legal positions and expression domain

The source type inventory is coupled to the approved grammar and expression domain. The type cannot be closed separately from:
- allowed annotation positions;
- allowed value-producing expressions;
- parameter and result forms;
- permitted call/return operations;
- excluded literals, operators, casts, locals or other constructs, if the owner adopts those exclusions.

The current proposal of explicit function parameter/result annotations and parameter/direct-call expressions remains Proposed. Empty parameter/argument behavior and terminal value production remain an independent grammar/call issue.

### D10 — Equality and conversions

**Required owner decisions:**
- exact source type equality relation;
- implicit conversion/promotion policy;
- explicit cast/reinterpretation policy;
- whether any type identity can be structurally or representation-equivalent without being source-equal.

**Required compiler proof:**
- type checking compares canonical source identities using the approved equality relation;
- no conversion is inserted unless an explicit approved rule authorizes it;
- same carrier or same width cannot make distinct source types compatible;
- conversion operations, if ever admitted, carry explicit semantic provenance.

### D11 — Source-to-IR identity mapping

The mapping is not an equality relation and need not be one-to-one in every future profile. For P1-01 it must nevertheless be explicit, total for admitted source types, versioned and verifiable.

Required mapping evidence:
- source type identity and source contract version;
- destination logical IR TypeId and IR type contract version;
- mapping rule identity/version;
- source semantic domain and logical IR semantic domain;
- proof that the mapping preserves the approved value semantics;
- explicit downstream representation decisions, kept separate from the source-to-IR map.

A mapping may not be inferred solely from an LLVM carrier name or integer width. The IR owner must state the logical semantics of the destination type. If the IR cannot represent the source contract without semantic loss, lowering must reject rather than silently weaken the contract.

### D12 — Target mapping and Smart Passing boundary

The source contract must remain target-independent. The logical IR type must not acquire target ABI semantics merely because one target is initially supported.

The physical pipeline is conceptually:

`SourceType` → verified logical IR type mapping → target layout/legalization where needed → ABI classification for the logical signature → physical call lowering.

Smart Passing is a separate optional physical optimization. It cannot:
- define source Type identity;
- establish source value semantics;
- replace logical IR typing;
- replace mandatory ABI classification;
- authorize an otherwise-invalid type conversion;
- prove Place/ownership/Drop non-applicability.

Ordinary call argument transport and call-result extraction/placement remain ABI/backend responsibilities. Any additional Smart Passing optimization at non-call transfer boundaries is separately governed by its own contract. PPP-versus-ABI-only and any no-PPP route remain unresolved; there is no implicit fallback.

## 5. Value-preservation relation — required shape, not a selected formula

A future normative contract needs to state what it means for a source value and its logical IR representation to correspond.

At minimum, the proof must cover:
- domain preservation (every admitted source value has a valid logical IR representation);
- operation preservation (admitted source operations have equivalent IR behavior);
- equality/comparison preservation (if admitted);
- call parameter/result preservation;
- no accidental exposure of carrier-specific behavior;
- target-independent source meaning;
- explicit handling of invalid, poison, undef, overflow or other IR-level exceptional values where the chosen IR semantics contain such states.

This audit intentionally does not choose a formal simulation relation, refinement mapping, bit-vector model, or proof calculus. Those choices require owner agreement among the source language, IR and lowering authorities.

## 6. Cross-specification consistency findings

| Finding | Result |
|---|---|
| SourceTypeId vs IR TypeId | Consistent separation in principle; source identity scope and IR mapping remain Open |
| Source Type vs LLVM carrier | No valid identity substitution; mapping and preservation proof remain Open |
| Source value domain vs host/target integer | Must be independent; exact domain clause remains Open |
| Logical IR type vs layout | CYR-DOC-0094 distinguishes logical type and layout environment; equality/layout rules remain Open |
| Logical signature vs physical ABI | CYR-DOC-0095 owns ABI classification; exact target profile remains Open |
| Type metadata in Typed AST | CYR-DOC-0084 requires resolved type references but explicitly leaves canonical type identity algorithm Open |
| Lowering preservation | CYR-DOC-0088 requires type preservation but delegates exact mapping to CYR-DOC-0094; LOWER-002 remains Open |
| Ownership applicability | A scalar carrier cannot prove absence of Place/ownership/Drop; D09 and proof producer remain Open |

No direct unconditional contradiction was found in the reviewed clauses. This is a focused consistency finding, not proof that the full source/IR/ABI specifications are closed.

## 7. Required owner decisions and closure order

1. Decide D01 canonical spelling, source identity scope and equality.
2. Decide D02 exact value domain and overflow/conversion-relevant semantics.
3. Decide D03 representation opacity and admitted representation-observing operations.
4. Decide D04 alias policy.
5. Decide D05 exact source type positions and expression inventory jointly with grammar/call decisions.
6. Decide D10 equality and conversion rules.
7. Update CYR-SPEC-P1-01 with owner-approved normative clauses and decision provenance.
8. Close the receiving logical IR type semantics and identity/equality contract in CYR-DOC-0094.
9. Close the explicit source-to-IR mapping and preservation verifier in CYR-DOC-0088.
10. Validate target ABI classification separately in CYR-DOC-0095 and Smart Passing boundaries separately in CYR-DOC-0074.
11. Implement and execute positive, negative and cross-target conformance evidence only after the above contracts are closed.

D06–D09 remain coupled to parameter/call/result and Place/ownership/cleanup decisions. This audit does not claim that resolving D01–D05/D10–D12 alone closes GA-05.

## 8. Proposed conformance additions

Conformance Fixture Matrix v0.1.5 adds six blocked scenarios:
- **P1-SEM-023:** repeated canonical source type annotations resolve to the same source identity under the same profile contract; spelling is not itself the identity.
- **P1-SEM-024:** source identity from an incompatible profile/specification generation is rejected; no cross-profile identity aliasing.
- **P1-IR-017:** source-to-logical-IR mapping preserves the approved source value domain independently of LLVM carrier.
- **P1-IR-018:** source equality, logical IR type equality, layout compatibility and ABI compatibility are not conflated.
- **P1-ABI-010:** changing target ABI classification does not mutate source type identity or source value domain.
- **P1-PLC-010:** an LLVM scalar/integer carrier alone cannot establish PlaceNonApplicability, ownership absence or CleanupNonApplicability.

All 110 scenarios remain Blocked. These are test-design proposals only; no test implementation, owner decision, API or type-checker authorization is implied.

## 9. Status and non-claims

- ICP-1 Option A remains an accepted high-level direction only.
- GA-05 D01–D12 detailed dispositions remain governed by the canonical register; this audit approves none.
- Gate A and Gate B remain Open.
- SourceTypeId scope, exact Int64 domain, aliases, conversions, expression inventory and preservation relation remain Open.
- CYR-DOC-0084/0088/0094/0095 remain Draft/Proposed; this audit does not promote them.
- No SourceTypeId allocation schema, interning algorithm, type-checker API, lowering algorithm, ABI profile or implementation has been selected.
- Compiler implementation progress remains **1/10 (10%)**.

## 10. Changelog

- **2026-12-25:** Added focused GA-05 source identity/value-preservation boundary reconciliation and six blocked conformance scenarios. No owner decision or implementation status changed.


## Current D12 disposition — 2026-12-25

CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 accepts the bounded project ABI profile cyrastra.windows-x86_64.microsoft-x64.int64.v1 for x86_64-pc-windows-msvc/COFF. It fixes LLVM i64 as the backend carrier for the signed-64 logical type without collapsing SourceTypeId/LogicalIRTypeId, positional RCX/RDX/R8/R9 and stack argument classification, 32-byte shadow space, 16-byte stack alignment, RAX scalar result, register preservation and required platform unwind metadata.

The route is explicitly ABI-only for ICP-1 direct calls and ordinary call results. No PPP is required for this trivial scalar profile; ABI classification and compiler validation remain mandatory. The no-call route is rejected because direct calls are admitted. Smart Passing remains a separate shipped package for future nontrivial strategy choices; SP-031 remains open globally.

This accepts D12's bounded profile/route design only. ABI classifier implementation, LLVM lowering, COFF frame/unwind emission, caller/callee validation and source-generated conformance remain Open. GA-05 and Gate A/B remain Open.


## Current D11/D12 and IR Type entity status reconciliation — 2026-12-25

The historical status statements above are superseded by the following accepted bounded decisions:

- **D11:** CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 accepts the exact ICP-1 SourceTypeId, LogicalIRTypeId and Int64-to-signed-64 mapping entry.
- **Mapping authority:** CYR-DEC-TYPE-MAP-001 assigns the mapping relation/preservation contract to CYR-DOC-0088 and logical IR type entities/references to CYR-DOC-0094. Proposed 0088 v0.3 and 0089 v0.3/v0.4 reconcile stale owner wording.
- **IR Type entity:** CYR-DEC-P1-01-IR-TYPE-ENTITY-001 accepts the bounded ICP-1 LogicalIRTypeId-to-module-local-TypeId relation and module-local table ownership. CYR-DOC-0094 v0.3 partially resolves TYPE-001/002 for the exact signed-64 entity. Handle representation, allocation, serialization, reclamation and future types remain Open.
- **D12:** CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 accepts the bounded Windows x64 profile, LLVM i64 carrier and explicit ABI-only route for ICP-1 direct calls. The general CYR-DOC-0095 ABI schema, classifier implementation and conformance remain Open.
- **GA-05:** D11/D12 design decisions are accepted within ICP-1; GA-05 itself remains Open until D09 proof issuance/validation, implementation evidence and remaining diagnostic/source contracts close.

These bounded decisions do not close Gate A or Gate B and do not authorize compiler implementation. Compiler implementation progress remains 1/10 (10%).
