# Cyrastra — D11 / IR Type Entity / Mapping Authority Integration Audit

**Document ID:** CYR-P1-01-D11-TYPE-INTEGRATION-AUDIT  
**Version:** 0.3.0  
**Date:** 2026-12-25  
**Status:** Non-normative integration audit; no additional owner decision or implementation authorization  
**Branch:** `develop`

## 1. Scope

Audits accepted D11 and source-to-logical-IR mapping decisions against CYR-DOC-0088 v0.2/v0.3, CYR-DOC-0089 v0.2/v0.3, CYR-DOC-0094 v0.2, CYR-DOC-0095 v0.2 and accepted D12.

## 2. Accepted identity layers

1. **SourceTypeId** — stable identity under the source semantic authority/profile generation.
2. **LogicalIRTypeId** — stable, backend-independent semantic/catalog identity under the logical IR type contract generation.
3. **IR Type ID handle** — context/module-scoped identity handle for a concrete IR type entity, as currently described by 0089/0094.
4. **LLVM type identity** — backend representation identity.
5. **ABI classification** — target-specific physical call-boundary classification.

Only the first two have concrete bounded ICP-1 tuples under D11. The exact relationship between LogicalIRTypeId and the context-scoped IR Type ID handle remains Open under TYPE-001/002. 0089/0094 must define an explicit resolution/reference relation; neither identity may be substituted for the other by assumption.

## 3. Mapping authority reconciliation

CYR-DOC-0088 v0.2 §6.1 and §21 incorrectly assigned the source-to-IR mapping to 0094. CYR-DOC-0094 §17 and accepted CYR-DEC-TYPE-MAP-001 instead assign:
- CYR-DOC-0088: mapping relation, rule/version, applicability, rejection, dependency binding and semantic preservation;
- CYR-DOC-0094: logical IR type entities/references, well-formedness, equality/canonicalization and type semantics.

CYR-DOC-0088 v0.3 corrects its stale statements and records the unresolved LogicalIRTypeId/entity-handle bridge.

CYR-DOC-0089 v0.2 §240 and §348 contained the same stale mapping-owner assignment to 0094. CYR-DOC-0089 v0.3 now assigns mapping to 0088 and type entity/reference ownership to 0094. This document consumes valid type references and records that a typed SSA value must ultimately reference a valid IR type entity.

The v0.3 editions remain Draft/Proposed; they do not promote the broader specifications to normative or executable status.

## 4. D12 / 0095 boundary

D12 accepts only the bounded ICP-1 Windows x64 profile and ABI-only call route for the exact D11 signed-64 logical type. It does not close the general CYR-DOC-0095 schema. ABI-only means no PPP for the bounded scalar call route; a mandatory ABI classifier and independent validator remain required. LLVM i64 is a carrier, not a source/logical identity.

## 5. Required resolution order

1. CYR-DOC-0088 owns and specifies the mapping rule and preservation evidence.
2. CYR-DOC-0094 defines the logical type entity and equality/well-formedness.
3. CYR-DOC-0089 defines how SSA values/operands refer to valid IR type entities.
4. TYPE-001/002 must define the relationship between stable LogicalIRTypeId and context-scoped IR Type ID handle, including context/module scope, table ownership, allocation, lifetime and invalidation.
5. CYR-DOC-0095 consumes verified logical type/entity/signature references and produces target-bound classification.
6. D12 supplies the exact bounded target profile; backend carrier selection remains downstream.

Do not invent a second identity domain, numeric encoding, interning registry or serialized representation before the owning contracts close.

## 6. Status

- D11 ICP-1 SourceTypeId/LogicalIRTypeId tuples and Int64 mapping entry: Accepted.
- CYR-DEC-TYPE-MAP-001 authority split: Accepted.
- CYR-DOC-0088 v0.3: Draft/Proposed; mapping ownership reconciled.
- CYR-DOC-0089 v0.3: Draft/Proposed; type-reference boundary reconciled.
- CYR-DOC-0094 TYPE-001/002: Open for IR Type entity/handle schema and relationship to LogicalIRTypeId.
- D12 bounded ICP-1 Windows x64 ABI profile and ABI-only route: Accepted.
- CYR-DOC-0095 general ABI schema/implementation: Open.
- Gate A/B: Open; compiler implementation progress: 1/10 (10%).

## 7. Changelog

- **0.2.0 — 2026-12-25:** Adds CYR-DOC-0089 v0.3 reconciliation and clarifies the full SourceTypeId → LogicalIRTypeId → IR Type entity/reference → target ABI pipeline. No TYPE-001/002 closure or implementation authorization.


## 8. Bounded TYPE-001/002 resolution — 2026-12-25

CYR-DEC-P1-01-IR-TYPE-ENTITY-001 now accepts, for ICP-1 only, the relationship between stable LogicalIRTypeId and module-local TypeId:
- each live IRModule owns its own type table;
- table key is the full LogicalIRTypeId tuple;
- one immutable type entity exists per logical identity in one module;
- TypeId is an opaque handle valid only within that live IRModule;
- the sole ICP-1 entity is SignedInteger{bit_width=64} and carries the exact D11 LogicalIRTypeId.

CYR-DOC-0094 v0.3 partially resolves TYPE-001/002 for ICP-1; CYR-DOC-0089 v0.4 consumes the module-local TypeId in typed SSA values and references. Handle representation, allocation, IRModule stable identity, serialization, reclamation and future type families remain Open. This is not a global TYPE-001/002 closure.

- **0.3.0 — 2026-12-25:** Integrates the accepted bounded module-local IR Type entity decision and updated 0089/0094 drafts.
