# Cyrastra — ICP-1 D11 Type Identity and Int64 Mapping Entry

**Decision ID:** CYR-DEC-P1-01-D11-TYPE-IDENTITY-001  
**Date:** 2026-12-25  
**Authority:** Project technical decision under the owner's explicit delegation to accept verified, bounded engineering decisions  
**Scope:** GA-05 D11; ICP-1/P1-01 only  
**Status:** Accepted concrete identity schemas and one mapping entry; general type inventory, serialized encoding, implementation and physical ABI route remain Open  
**Branch:** develop

## 1. Decision

Accepted for ICP-1:

1. a concrete, typed identity schema for SourceTypeId;
2. a separate concrete, typed identity schema for LogicalIRTypeId;
3. one canonical source-to-logical-IR mapping entry for the exact ICP-1 Int64 source type;
4. identity equality, versioning, collision prevention, snapshot binding and compatibility rules below.

The decision is limited to the exact first-profile Int64 type. It does not define the complete Cyrastra source type system or the complete logical IR type system, and it does not select LLVM representation, layout, ABI classification or Smart Passing behavior.

## 2. Identity domains

The following domains remain distinct and non-interchangeable:

- SourceTypeId — identity of a source-language type under its source semantic authority/profile generation;
- LogicalIRTypeId — identity of a backend-independent logical IR type under its IR type contract generation;
- LLVM type identity — backend representation identity;
- ABI classification — target-specific physical call-boundary classification.

A SourceTypeId cannot be passed to an API requiring LogicalIRTypeId; neither can be used as an LLVM type handle or ABI class. Conversion between identity domains is possible only through the explicit mapping relation.

## 3. Concrete SourceTypeId schema

The normative logical schema is:

~~~text
SourceTypeId {
    authority_id: SourceTypeAuthorityId,
    profile_id: SourceProfileId,
    type_semantic_generation: UInt32,
    key: SourceTypeKey
}
~~~

For ICP-1:

- authority_id = CYR-SPEC-P1-01
- profile_id = ICP-1
- type_semantic_generation = 1
- key = BuiltinInt64

The tuple is the semantic identity. The key is a closed tagged value, not a source spelling, display name, width, LLVM carrier or ABI class. The ICP-1 key inventory contains exactly BuiltinInt64.

Two SourceTypeIds are identical if and only if all four fields are equal. SourceTypeId equality is not inferred from equal mathematical domains, spellings, layouts or backend representations.

### 3.1 Semantic generation

type_semantic_generation changes only when source type identity/equality or source-visible type meaning in the profile changes. A documentation patch, grammar-only change, diagnostic change, implementation build or unrelated profile clause does not by itself increment this generation.

A change to the meaning or identity of Int64 must create a new generation and a new SourceTypeId. The old ID is never silently reinterpreted. Cross-generation reuse requires an explicit, reviewed compatibility relation; absent that relation, mapping and semantic evidence must be rebuilt.

The profile/authority generation is distinct from the CompilationSnapshotId. SourceTypeId is stable across snapshots only while the exact source authority, profile and type semantic generation remain compatible.

## 4. Concrete LogicalIRTypeId schema

The normative logical schema is:

~~~text
LogicalIRTypeId {
    authority_id: LogicalIRTypeAuthorityId,
    catalog_id: LogicalIRTypeCatalogId,
    type_contract_generation: UInt32,
    key: LogicalIRTypeKey
}
~~~

For the ICP-1 logical type catalog:

- authority_id = CYR-DOC-0094
- catalog_id = P1-01-LogicalTypeCatalog
- type_contract_generation = 1
- key = SignedInteger { bit_width: 64 }

The logical key describes a backend-independent signed 64-bit integer type entity. Its source-visible domain is the mathematical interval −2^63 through 2^63−1. This identity does not prescribe two's-complement representation, endianness, overflow behavior for operations not admitted in ICP-1, memory layout, register class, or ABI passing mode.

Two LogicalIRTypeIds are identical if and only if all four fields are equal. Logical type identity is not inferred from a source TypeId or a backend carrier. The catalog is deliberately limited to this one type key for ICP-1; no other primitive, pointer, aggregate, function, opaque or unsized type is admitted by this decision.

### 4.1 Contract generation

type_contract_generation changes when the meaning, equality/canonicalization contract or identity of the logical type entity changes. Storage encoding or compiler build changes that preserve the logical contract do not by themselves increment it.

An incompatible change creates a new generation. No old LogicalIRTypeId is silently rebound. Cross-generation use requires an explicit compatibility relation and a fresh mapping/preservation validation.

## 5. Collision and canonicalization rules

1. The ID is the full typed tuple, not the final key or an unqualified integer.
2. The authority/profile-or-catalog namespace, generation and tagged key together define the identity domain.
3. The SourceTypeId and LogicalIRTypeId wrappers are distinct nominal API types. No implicit cast or common untyped integer representation may be accepted at semantic boundaries.
4. Within one authority/profile-or-catalog generation, each key maps to exactly one immutable descriptor. Re-registering the same key with a different descriptor is a hard registry error, not a second meaning.
5. Different keys remain distinct even if their current descriptors, widths, layouts or LLVM carriers happen to match.
6. Interning must be deterministic within one registry context. Allocation order, pointer address, hash-table bucket, thread scheduling and process-local memory address are not identity.
7. Hashes may accelerate lookup but are not the identity and cannot be the sole collision check. Full tuple/key equality must resolve collisions.
8. A registry must reject malformed, unknown-generation, unknown-key, duplicate-conflicting or foreign-authority IDs.

The schema defines semantic identity; it does not mandate a serialized byte layout, persistent numeric allocation, distributed registry, or public stable string encoding. Those remain Open until a serialization/cache contract requires them.

## 6. Snapshot and compatibility boundary

SourceTypeId and LogicalIRTypeId do not contain CompilationSnapshotId. Type identity is semantic/catalog identity; snapshot identity is compilation-input identity. A mapping result and every typed/IR fact that consumes it must separately bind to:

- exact CompilationSnapshotId and SourceUnitId;
- exact SourceTypeId and LogicalIRTypeId;
- source profile/type semantic generation;
- logical IR catalog/type contract generation;
- mapping rule identity/version;
- producer and consumer contract versions;
- complete dependency closure.

The same type IDs may be reused across two snapshots only if the owning session/snapshot authority validates that the source and IR contract generations are compatible. This does not make a prior mapping result, Typed AST fact, VLU acceptance, lowering result or proof reusable across snapshots. Those artifacts remain snapshot-bound and must be revalidated or recomputed.

Target triple, data layout, LLVM context, ABI profile and physical passing plan are not part of either type ID. A target-only change preserves the target-independent mapping result but invalidates target-dependent layout/ABI/PPP results as required by their authorities.

## 7. Canonical ICP-1 mapping entry

The sole admitted mapping entry is:

| Field | Accepted value |
|---|---|
| MappingRuleId | P1-01-SOURCE-INT64-TO-IR-SIGNED-I64 |
| MappingRuleVersion | 1 |
| Applicability | Exact ICP-1 source profile and compatible semantic generations |
| SourceTypeId | (CYR-SPEC-P1-01, ICP-1, 1, BuiltinInt64) |
| LogicalIRTypeId | (CYR-DOC-0094, P1-01-LogicalTypeCatalog, 1, SignedInteger{bit_width=64}) |
| Semantic relation | One source Int64 value maps to one logical signed-64 mathematical value |
| Preservation obligation | Preserve exact source identity provenance, signed mathematical value domain and D06–D08 logical by-value signature/result meaning |
| Conversion behavior | None; mapping is not a cast, coercion, promotion, truncation or extension |
| Target dependency | None |
| LLVM carrier | Not selected by this decision |
| ABI classification / physical transport | Not selected by this decision; CYR-DOC-0095 remains authoritative |

The mapping is one-to-one for the current one-type ICP-1 inventory. No claim is made about injectivity or mapping shape for future profiles. The mapping rule version is independent of both type IDs and both type contract generations.

## 8. Required validation and invalidation

A mapping consumer must validate the full source ID, logical ID, rule ID/version, authority/profile/catalog generations, source snapshot compatibility, and exact semantic preservation obligations. It must reject:

- an unknown or different SourceTypeId, even if it has the same width or carrier;
- a different LogicalIRTypeId with an apparently equivalent descriptor;
- a stale or incompatible generation;
- an unregistered/ambiguous mapping or duplicate conflicting registry entry;
- any mapping that depends on target ABI, LLVM type identity or target layout;
- a missing or incomplete mapping/provenance record.

A change to source type semantics, logical type semantics, mapping rule, or any dependency invalidates the mapping result and dependent VLU/lowering evidence. Snapshot mutation invalidates snapshot-bound results even when the semantic type IDs remain the same.

## 9. Conformance obligations

The P1-01 fixture matrix must cover:
- exact canonical source ID resolution for every Int64 annotation;
- exact logical IR ID on every lowered value/signature;
- rejection of source/IR ID interchange;
- rejection of unknown keys, authority IDs and generations;
- duplicate-key/different-descriptor registry rejection;
- stable type IDs across compatible source snapshots with separate snapshot-bound mapping evidence;
- incompatible semantic-generation rejection;
- preservation of the Int64 mathematical domain;
- proof that target-only changes do not alter the mapping result;
- rejection of mapping inferred solely from LLVM carrier or ABI class.

All such fixtures remain Blocked until the owning Gate B schemas, validators and implementation exist.

## 10. Explicitly open boundaries

This decision does not define:
- serialized ID encoding, numeric width, memory layout, allocator, interning data structure or distributed registry;
- the full CYR-DOC-0094 type catalog or type equality rules for other type families;
- LLVM type selection, LLVM context identity, data layout or machine representation;
- Windows x64 ABI classification, argument/result transport or Smart Passing route;
- a complete VLU schema or lowering-preservation record format;
- any implementation or passing test.

GA-05 remains Open until D12 and all required Gate A evidence close. Gate A and Gate B remain Open. No source-to-IR, ABI or backend implementation is authorized by this decision.

## 11. Reopening criteria

Reopen if the accepted ICP-1 Int64 identity/domain changes, a second source or logical IR type is admitted, the source/logical type authority split changes, a cross-generation compatibility relation is required, or a verified compiler requirement demonstrates that the identity tuple cannot safely support the approved profile. Any extension must preserve the separate identity domains and provide new positive/negative fixtures.

## 12. Changelog

- **0.1.0 — 2026-12-25:** Accepts concrete ICP-1 SourceTypeId and LogicalIRTypeId schemas, generation/snapshot separation, collision and canonicalization rules, and the sole Int64-to-signed-64 logical IR mapping entry. LLVM carrier, ABI/PPP route, serialized encoding and implementation remain Open.
