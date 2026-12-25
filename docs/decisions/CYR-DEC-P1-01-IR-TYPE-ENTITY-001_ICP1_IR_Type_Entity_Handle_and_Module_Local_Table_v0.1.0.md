# Cyrastra — ICP-1 IR Type Entity Handle and Module-Local Type Table Decision

**Decision ID:** CYR-DEC-P1-01-IR-TYPE-ENTITY-001  
**Date:** 2026-12-25  
**Authority:** Project technical decision under the owner's explicit delegation to accept verified, bounded engineering decisions  
**Scope:** CYR-DOC-0089/0094; TYPE-001/002; ICP-1/P1-01 only  
**Status:** Accepted bounded logical-identity-to-entity relationship and module-local type-table ownership; handle representation, allocation, serialization and general type inventory remain Open  
**Branch:** develop

## 1. Decision

For ICP-1, accept:
1. LogicalIRTypeId remains the stable semantic/catalog identity defined by D11.
2. CYR-DOC-0094 IR Type entity is a concrete entity owned by one live IRModule.
3. Existing IR Type ID is an opaque handle scoped to that owning IRModule instance.
4. Each IRModule owns its own type table; no context-global or process-global canonical TypeId is introduced.
5. The module-local table is canonicalized by the full LogicalIRTypeId tuple and contains at most one immutable entity for each logical identity.
6. Source-to-logical mapping and module-local entity resolution are separate steps.
7. For ICP-1 the only entity is the exact signed 64-bit logical integer.

This is a bounded disposition, not a complete TYPE-001/002 closure for future Cyrastra types or modules.

## 2. Identity layers and non-interchangeability

| Identity/reference | Meaning | Scope |
|---|---|---|
| SourceTypeId | Source-language semantic type identity | Source authority/profile generation |
| LogicalIRTypeId | Backend-independent logical IR type identity | Logical IR catalog/contract generation |
| IR Type ID (TypeId) | Opaque handle to an IR Type entity | One live IRModule instance |
| LLVM type identity | Backend carrier identity | LLVM context/backend |
| ABI classification | Physical call-boundary classification | Exact target ABI context/version |

The first two are D11 semantic identities. TypeId is an IR entity handle, not a third semantic type catalog. A TypeId from one IRModule is foreign in every other IRModule, even if the numeric/token representation happens to match. A LogicalIRTypeId may be resolved independently in multiple modules, yielding different module-local TypeId handles.

No identity may be inferred from spelling, width, layout, LLVM carrier, ABI class, register or stack location.

## 3. IR type entity descriptor

For ICP-1 the canonical IR type entity descriptor is logically:

~~~text
IRTypeEntity {
    logical_type_id: LogicalIRTypeId,
    kind: SignedInteger,
    parameters: { bit_width: 64 }
}
~~~

The logical_type_id must equal the exact D11 tuple:

(CYR-DOC-0094, P1-01-LogicalTypeCatalog, 1, SignedInteger{bit_width=64})

The descriptor's kind and parameters must agree exactly with the catalog entry. A mismatch is a hard registry/IR construction error. The entity is immutable after publication into its module-local type table.

This decision does not define storage bytes, numeric TypeId width, pointer representation, hash algorithm, slot allocation, serialized encoding or a stable public textual form.

## 4. Module-local table and handle semantics

- Each live IRModule owns one TypeId namespace and one type entity table.
- The table key is the full LogicalIRTypeId tuple, not a spelling, width, descriptor hash or backend carrier.
- Within one module, resolving the same LogicalIRTypeId returns the same TypeId handle.
- Conflicting descriptors for one LogicalIRTypeId are rejected; they do not create a second entity.
- Different LogicalIRTypeIds remain distinct even if their current physical carriers/layouts happen to match.
- TypeId equality is meaningful only within its owning live IRModule.
- Destroying the IRModule ends the validity of all its TypeId handles. Handles are not persisted, serialized or reused as cross-session cache keys.
- Reconstructing an IRModule resolves each needed LogicalIRTypeId through its own table and obtains new local handles.
- Hashing may accelerate lookup, but full LogicalIRTypeId equality must resolve collisions.

Module-local ownership is selected for isolation, deterministic verification, simple lifetime management and avoiding global synchronization/contention. It does not prevent target-independent reuse of the stable logical identity or mapping result.

## 5. Required source-to-IR pipeline

1. Source semantic analysis resolves exact SourceTypeId.
2. CYR-DOC-0088 applies the explicit versioned mapping rule and produces a snapshot/dependency-bound mapping result containing SourceTypeId and LogicalIRTypeId.
3. The destination IR builder asks the owning IRModule's CYR-DOC-0094 type table to resolve that LogicalIRTypeId.
4. CYR-DOC-0094 validates the descriptor and returns the module-local TypeId handle.
5. CYR-DOC-0089 typed SSA values, block arguments and operands reference that valid TypeId.
6. The verifier checks TypeId ownership/lifetime and descriptor/logical identity consistency.
7. CYR-DOC-0095 consumes verified logical signature/type facts to classify the physical ABI; D12 applies only the bounded Windows x64 profile.

The source-to-logical mapping result does not contain or manufacture a module-local TypeId. A module-local TypeId does not grant mapping provenance or snapshot compatibility.

## 6. Rejection conditions

Reject:
- a SourceTypeId passed where LogicalIRTypeId or TypeId is required;
- a LogicalIRTypeId passed directly as a TypeId without module-table resolution;
- a TypeId used with a foreign or destroyed IRModule;
- missing, ambiguous or stale logical identity resolution;
- two descriptors registered for the same LogicalIRTypeId in one module;
- one logical identity resolving to conflicting descriptors across modules;
- TypeId or descriptor inferred from LLVM i64, target ABI, width alone or spelling;
- stale mapping result used to construct a current IR entity;
- a typed SSA value referencing a missing or foreign TypeId.

Failure is closed: no verified IR module or accepted VLU may be published from the affected unit.

## 7. Scope of TYPE-001/002 disposition

**Bounded ICP-1 decisions:**
- LogicalIRTypeId is distinct from TypeId.
- TypeId is an opaque handle scoped to one live IRModule.
- type-table ownership is module-local.
- one immutable entity per LogicalIRTypeId per module.
- exact ICP-1 signed-64 descriptor is fixed.

**Still Open:**
- numeric width/representation of TypeId;
- slot/index allocation and generation counters;
- whether the opaque handle is pointer-like, index-like or tagged;
- IRModule identity and serialized module schema;
- type-table storage layout, lookup structure, memory reclamation and concurrency;
- cross-module type equivalence for future profiles;
- persistent IR/cache format and migration;
- complete primitive/aggregate/pointer/function/opaque/unsized type inventory;
- global equality/canonicalization rules beyond the single ICP-1 entity.

No implementation is authorized by this decision alone.

## 8. Reopening criteria

Reopen if ICP-1 admits another logical IR type, module ownership proves incompatible with the required verifier/lifetime model, cross-module type entities must be directly shared, or a measured performance requirement demonstrates that module-local canonicalization is materially inadequate. Any change must preserve the identity-domain separation and add positive/negative fixtures.

## 9. Changelog

- **0.1.0 — 2026-12-25:** Accepts the bounded ICP-1 LogicalIRTypeId-to-module-local TypeId entity relationship, exact signed-64 descriptor and module-local table ownership. Handle representation, serialization, general type inventory and implementation remain Open.
