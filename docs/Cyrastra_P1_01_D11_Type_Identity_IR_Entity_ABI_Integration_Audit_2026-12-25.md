# Cyrastra — D11 / CYR-DOC-0088 / CYR-DOC-0094 / D12 Type Identity Integration Audit

**Document ID:** CYR-P1-01-D11-TYPE-INTEGRATION-AUDIT  
**Version:** 0.1.0  
**Date:** 2026-12-25  
**Status:** Non-normative integration audit; no additional owner decision or implementation authorization  
**Branch:** `develop`

## 1. Scope

Audits:
- CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 v0.1.0;
- CYR-DEC-TYPE-MAP-001 v0.1.0;
- CYR-DOC-0088 v0.2 and reconciled v0.3;
- CYR-DOC-0094 v0.2;
- CYR-DOC-0095 v0.2;
- CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 v0.1.0;
- current P1-01 source authority and Conformance Matrix v0.2.38.

## 2. Accepted identity and mapping decisions

D11 accepts, only for ICP-1:
- SourceTypeId = (CYR-SPEC-P1-01, ICP-1, generation 1, BuiltinInt64);
- LogicalIRTypeId = (CYR-DOC-0094, P1-01-LogicalTypeCatalog, generation 1, SignedInteger{bit_width=64});
- mapping rule P1-01-SOURCE-INT64-TO-IR-SIGNED-I64, version 1;
- full-tuple equality, nominally distinct identity wrappers, deterministic interning, full equality after hash lookup, generation compatibility and snapshot separation.

The mapping is target-independent and is not a conversion. LLVM carrier and ABI class are not part of either identity.

## 3. Finding A — mapping ownership contradiction in CYR-DOC-0088 v0.2

CYR-DOC-0088 v0.2 §6.1 states that exact source-to-IR mapping belongs to CYR-DOC-0094. Its LOWER-CF-02 finding and §21 closure order repeat that allocation. CYR-DOC-0094 v0.2 §17 instead assigns source-to-IR mapping to CYR-DOC-0088 and assigns IR type entities/references to CYR-DOC-0089 and CYR-DOC-0094. CYR-DEC-TYPE-MAP-001 §2 confirms that split.

This is a genuine ownership-text inconsistency, not a disagreement about the mapping's semantics. Reconciled in proposed CYR-DOC-0088 v0.3:
- 0088 owns the mapping relation, rule/version, applicability, failure behavior, dependency binding and preservation;
- 0094 owns logical IR type entities/references, well-formedness and type semantics.

CYR-DOC-0088 v0.3 remains Draft/Proposed and does not promote 0094 or the mapping decision to a complete executable contract.

## 4. Finding B — LogicalIRTypeId versus CYR-DOC-0094 Type ID

D11 defines LogicalIRTypeId as a stable semantic/catalog identity, explicitly independent of CompilationSnapshotId. CYR-DOC-0094 v0.2 §3 defines Type ID as an identity handle for an IR type entity within a defined compilation/module scope; §§5.1 and 20 leave entity storage schema, interning, module ownership, Type ID scope and type-table ownership Open.

These terms must not be silently treated as identical:
- D11's LogicalIRTypeId is a semantic identity in a versioned catalog.
- 0094's Type ID is currently described as a context/module-scoped IR entity handle.
- A mapping from a stable logical identity to a context-scoped IR entity/reference is required, but its exact handle schema, allocation, table ownership and lifecycle remain Open.

No new TypeId or handle domain is created by this audit. The proposed 0088 v0.3 records the boundary and defers the exact relation to TYPE-001/002 and the 0089/0094 integration. A verifier must reject an unresolved, foreign, stale or ambiguous logical-identity-to-entity resolution.

## 5. Finding C — D12 does not close the general ABI specification

D12 accepts a bounded ICP-1 Windows x64 profile:
- target x86_64-pc-windows-msvc and COFF;
- exact D11 LogicalIRTypeId with LLVM i64 carrier;
- Microsoft x64 positional integer argument classification;
- direct RAX result;
- explicit ABI-only route for admitted direct calls; no PPP for this bounded scalar call route;
- no implicit fallback between PPP and ABI-only.

This is not a complete CYR-DOC-0095 schema or general ABI closure. 0095 v0.2 remains Proposed; calling-convention identity, complete ABI-lowered signature schema, target context, classifier result schema, validation and implementation remain Open. D12's bounded profile is an input to those contracts, not a substitute for them.

The Smart Passing package remains separate. SP-031 remains Open for general/non-call transfer and future profiles.

## 6. Required identity pipeline

The only safe conceptual chain at this point is:

1. source semantic analysis resolves exact SourceTypeId;
2. CYR-DOC-0088 mapping rule resolves exact LogicalIRTypeId and records preservation/dependencies;
3. CYR-DOC-0094/0089 resolve or materialize the corresponding valid IR type entity/reference under their eventual approved handle contract;
4. IR verifier validates logical type/entity consistency;
5. CYR-DOC-0095 consumes the verified logical type and signature;
6. D12's bounded Windows x64 profile classifies the physical call;
7. backend selects LLVM i64 as carrier and emits COFF while retaining source/logical provenance.

No stage may infer identity from spelling, width, layout, LLVM carrier, ABI class, register or stack location.

## 7. Additional conformance obligations

Add blocked fixtures for:
- logical identity versus context-scoped IR Type ID non-interchangeability;
- unresolved/ambiguous logical-identity-to-IR-entity resolution;
- mapping-owner consistency (0088 vs 0094);
- exact D12 profile classification while keeping ABI result target-dependent and type identity target-independent;
- rejection of LLVM i64 as a semantic identity;
- ABI-only route must not be treated as permission to bypass the mandatory classifier.

All fixtures remain Blocked until schemas, validators, compiler implementation and source-to-COFF conformance exist.

## 8. Status

- D11 bounded ICP-1 identity tuples and Int64 mapping entry: Accepted.
- CYR-DEC-TYPE-MAP-001 mapping architecture/authority split: Accepted.
- CYR-DOC-0088 v0.2: Draft/Proposed, contains stale ownership statements.
- CYR-DOC-0088 v0.3: Draft/Proposed, reconciles ownership and records unresolved entity-handle bridge.
- CYR-DOC-0094 TYPE-001/002: Open for IR Type entity/handle schema, scope and table ownership.
- D12 bounded Windows x64 ABI profile and ABI-only route: Accepted for ICP-1.
- CYR-DOC-0095 complete ABI schema and implementation: Open.
- Gate A and Gate B: Open.
- Compiler implementation progress: 1/10 (10%).

## 9. Changelog

- **0.1.0 — 2026-12-25:** Identifies and reconciles the 0088/0094 mapping ownership inconsistency; distinguishes D11 LogicalIRTypeId from the unresolved 0094 context-scoped IR Type ID handle; records the bounded D12 versus general 0095 boundary.
