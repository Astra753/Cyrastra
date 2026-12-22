# Cyrastra Gate B — Int64 IR Type Profile Proposal — 2026-12-22

**Status:** Draft / Proposed — conditional on Gate A approval; no IR type approved  
**Depends on:** GA-05 and `Cyrastra_GA05_Bounded_Int64_Source_Type_Contract_Proposal_2026-12-22.md`  
**Scope:** Minimal one-type P1-01 IR profile; Windows x86-64 target is a separate ABI concern.

## 1. Purpose and boundary

This proposal describes the smallest conceptual Cyrastra IR type profile that could represent the candidate source `Int64` if Gate A approves it.

It does not define the complete IR type system, serialized Type entity schema, numeric Type IDs, opcode set, data-layout encoding, LLVM lowering implementation, or target ABI classifier. It does not approve any Gate B decision. It must not be used to implement a conforming type registry before Gate A and Gate B closure.

The source type, IR type, LLVM type, and physical ABI form remain separate identity/representation domains.

## 2. Candidate logical IR type

If the source contract is approved, the minimal IR profile needs exactly one integer primitive with these semantic properties:

| Property | Candidate |
|---|---|
| Kind | Integer primitive |
| Width | 64 bits |
| Signedness | Signed |
| Logical value domain | Same domain as the approved source `Int64` contract |
| Source association | One approved source Type identity |
| IR identity | One valid IR Type ID in the scope selected by TYPE-001/002 |
| Operations admitted in P1-01 | Type-bearing function parameters, direct-call operands/results, and function results only |
| Layout | Fixed-width logical value; target-specific alignment/layout environment remains separately owned |
| ABI | Not encoded into the logical type; classified under the selected ABI profile |

This is a semantic profile, not a concrete serialized record. The exact field names and storage representation remain open.

## 3. Type identity and equality

For the bounded profile, the verifier must be able to distinguish the admitted signed-64-bit integer type from:
- any unsigned 64-bit integer type;
- signed integers of other widths;
- booleans and floating-point types;
- opaque, aggregate, pointer-like or function types.

Candidate equality rule: the admitted primitive's logical type equality is exact agreement on primitive kind, width and signedness within the selected type context. Source alias identity does not arise in P1-01 because aliases are excluded by the candidate source contract.

This does not settle global interning, module/context scope, Type ID allocation, or the full language's nominal/structural equality policy. Those remain TYPE-001/002/006/007 decisions. The implementation must not compare raw numeric Type IDs as a substitute for the approved equality relation unless the chosen identity model guarantees that equivalence.

## 4. Signedness and operation semantics

The IR type must preserve signedness as semantic metadata or as an equivalent explicit property of the type/operation contract. It must not silently collapse the source signed type into an unsigned source type merely because both may use LLVM `i64` as a backend carrier.

The P1-01 profile excludes arithmetic, comparisons, shifts, division, casts and literals. Therefore this bounded profile does not instantiate:
- signed overflow behavior;
- division/remainder edge cases;
- arithmetic right/left shift semantics;
- signed/unsigned comparison rules;
- conversion and truncation rules;
- constant/literal typing.

TYPE-005 is not thereby deleted or globally closed. It remains required for the admitted type's signedness/width preservation and must be expanded when any operation whose semantics depend on signedness or overflow is admitted.

## 5. Function signature and call integration

A valid logical function signature references the admitted Type ID for every parameter and for the result. A direct-call operation:
- references the resolved callee identity;
- carries ordered logical argument values;
- validates argument count and logical type compatibility against the callee signature;
- produces a result of the logical result type where the source contract permits a result.

A return terminator/value must match the function's logical result type. ABI-lowered parameters/results must be represented separately and must not overwrite the logical signature.

This proposal does not choose the concrete IR opcode or serialized operand schema; those belong to CYR-DOC-0089 and ABI-001/002/006.

## 6. Source-to-IR mapping

If GA-05 approves the candidate source type, the frontend lowering contract should contain one explicit mapping entry:

`Approved source Type identity for Int64` → `approved Cyrastra signed-64-bit integer IR Type ID`.

The mapping must be deterministic and preserve:
- source type identity for diagnostics/provenance;
- width and signedness;
- parameter/result compatibility;
- logical signature identity.

It must not be derived from LLVM spelling or target ABI classification. CYR-DOC-0088 owns the lowering obligation; CYR-DOC-0094 owns IR type entities; source semantics remain owned by the approved source type authority.

## 7. LLVM boundary

LLVM `i64` is the candidate backend carrier for a 64-bit integer. The backend mapping is permitted only after the Cyrastra IR type contract is approved.

The LLVM mapping must not erase the source/IR signedness identity in compiler metadata or semantic state. Signedness influences operations and conversions when those are later admitted, even though the integer width carrier itself is `i64`.

This proposal does not choose LLVM attributes, calling convention enum, parameter attributes, return attributes, data layout, target features, or ABI lowering details.

## 8. Verifier obligations for the bounded profile

A future verifier should reject:
1. missing or foreign Type IDs;
2. a parameter/result type outside the approved profile;
3. a direct-call operand whose logical type is not compatible with the corresponding parameter;
4. a call result whose type does not match the callee's logical result;
5. a return value whose type does not match the function result;
6. attempts to use excluded operations/types in this profile;
7. target-specific ABI information embedded in the target-independent logical type;
8. inconsistent source-type provenance or a mapping to a different logical type.

The verifier must distinguish malformed IR from a valid logical type that is unsupported by the selected target ABI.

## 9. Decision dependency mapping

| Gate B decision | Required bounded resolution if GA-05 is approved |
|---|---|
| TYPE-001/002 | Define Type entity identity and scope sufficient for one primitive; exact schema/ID allocation may be separately versioned |
| TYPE-003 | Admit the signed 64-bit integer primitive in the P1-01 IR profile |
| TYPE-005 | Preserve signedness and width; defer arithmetic/overflow/conversion operation semantics only while those operations remain excluded |
| TYPE-006 | Define exact equality for this primitive; distinguish it from unsigned and other-width integer types |
| TYPE-007 | Ensure canonicalization does not erase source-visible distinctions; global interning may remain open |
| TYPE-022 | Ensure function signatures refer to valid parameter/result Type IDs |
| TYPE-028 | Preserve type identity and source provenance through lowering/verifier |
| ABI-001/002/006 | Keep logical signature/callee/argument identity separate and validated |
| ABI-003/004/005/007/008/010/015/016 | Classify this type under an explicit versioned Windows x64 profile before physical emission |
| SP-010/013/014/020 | Decide whether physical calls require validated PPP or a direct ABI classifier path |

No decision above is approved by this proposal.

## 10. Required tests

### IR producer/verifier
- valid signature with the admitted Type ID;
- reject wrong width or signedness;
- reject foreign/missing Type ID;
- reject call argument mismatch;
- reject result mismatch;
- reject return mismatch;
- preserve source type identity/provenance through lowering;
- prove target ABI facts do not leak into logical IR.

### Backend/ABI integration
- classify caller and callee consistently under one explicit profile;
- test register and stack argument positions;
- test return classification;
- reject ABI profile/version mismatch;
- compare compiler-generated LLVM/COFF against expected object-level invariants once source-to-IR lowering exists.

Manual LLVM IR fixtures remain backend smoke tests and do not satisfy the source-to-IR producer/verifier tests.

## 11. Status

This is a conditional IR profile proposal only. GA-05 remains Open; Gate A and Gate B remain Open. No IR type schema, Type ID, LLVM mapping, ABI classifier, parser, type checker, verifier or compiler implementation is approved or claimed.


## 12. Conditional Windows x64 ABI profile dependency

See `Cyrastra_Gate_B_Windows_x64_Int64_ABI_Profile_Proposal_2026-12-22.md`. The candidate profile is target-specific and must not be encoded into the logical signed-64-bit IR type. It derives a separate physical signature under an explicit versioned profile. The profile proposal covers register/stack argument classification, shadow space, stack alignment, RAX return, and register preservation. It remains conditional on GA-05 and does not close ABI or Smart Passing decisions.


## 13. Smart Passing boundary follow-up

See `Cyrastra_Gate_B_Smart_Passing_Minimal_Int64_Contract_Proposal_2026-12-22.md`. The logical IR signature and direct-call operands are Smart Passing inputs; they do not contain physical register/stack assignments. The candidate identity plan preserves ordered logical argument values and types, while the ABI classifier independently derives physical parameter/result classification. The proposal is conditional and does not close Gate B or SP decisions.
