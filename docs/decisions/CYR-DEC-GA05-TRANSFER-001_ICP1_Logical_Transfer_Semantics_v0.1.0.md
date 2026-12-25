# Cyrastra — ICP-1 Logical Parameter, Argument and Result Semantics

**Decision ID:** CYR-DEC-GA05-TRANSFER-001  
**Date:** 2026-12-25  
**Authority:** Project technical decision under the owner's explicit delegation to accept verified, bounded engineering decisions  
**Scope:** CYR-SPEC-P1-01 / ICP-1 only; logical source semantics, not concrete syntax or ABI  
**Status:** D06 logical binding core, D07 logical transfer mode, and D08 logical result mode Accepted within the exact scope below; D05 remains Open; D07 call eligibility and D08 result-expression inventory remain conditional on GA-06/07/08/09/13; D09 remains Open; GA-05 remains Open/blocking  
**Branch:** develop

## 1. Review basis

Reviewed the canonical Gate A register, CYR-SPEC-P1-01 v0.2.0, CYR-DEC-GA05-TYPE-CORE-001, the D06–D09 transfer/ownership boundary audit, GA-05 proof-obligation matrix v0.1.1, the evidence producer authority matrix, and the relevant CYR-DOC-0083/0084/0088/0089/0091/0095 boundaries.

The decision adopts only semantic invariants that are independent of unresolved grammar, call evaluation order, call graph policy, return forms, ownership proof producer, LLVM carrier and ABI classification.

## 2. D06 — immutable logical parameter binding

**Accepted for ICP-1:**

1. A function parameter introduces an immutable logical binding to the argument value accepted at the call boundary.
2. The parameter binding cannot be reassigned or rebound by source code.
3. A parameter reference, where later admitted by D05 and the grammar, denotes the logical parameter value; it does not denote a source-observable storage location.
4. ICP-1 admits no source operation that obtains, compares, mutates, retains or exports a parameter's address or storage identity. Address-taking, address comparison, reference construction, implicit borrowing and mutation through an alias are excluded from ICP-1.
5. Parameter declaration identity is distinct from runtime/backend storage. A ParameterId identifies a declaration in its owning function and compatible compilation snapshot; it is not a register, stack slot, spill slot or globally persistent ID.
6. Backend spills, stack materialization, rematerialization and register allocation remain permitted when unobservable and semantics-preserving.

**Still open:** exact grammar, identifier resolution, parameter positions and the complete admitted expression/operation inventory. This decision does not authorize parameter-reference syntax or a typed frontend implementation.

## 3. D07 — logical by-value argument transfer

**Accepted for ICP-1:**

1. The source-level transfer mode for an admitted function argument is logical by-value.
2. The callee receives the argument's logical value, not a source-level borrow, reference, pointer, Place, or caller-storage capability.
3. ICP-1 defines no argument transfer mode that permits the callee to mutate the caller's binding or observe caller storage identity.
4. Passing/forwarding a value to another eligible call remains value transfer; it does not create a borrow or retention capability.
5. This rule does not require a physical byte copy. ABI registers, stack slots, indirect transport, coalescing and backend materialization are implementation mechanisms, provided they preserve the logical contract and do not expose excluded source capabilities.
6. Logical transfer semantics do not imply purity, absence of I/O, absence of divergence, exception freedom, cancellation freedom, or normal return.

**Conditional / not decided:** which calls and argument expressions are eligible; direct-call target resolution; forward declaration policy; recursion/cycle policy; argument evaluation order; external/indirect call policy; and exact argument-to-parameter matching mechanics. These remain under D05 and GA-06/07/08/13. No call grammar or call graph rule is approved here.

## 4. D08 — logical by-value result and provenance

**Accepted for ICP-1:**

1. The result of an admitted function return is a logical by-value result of the declared source result type.
2. A result does not carry a source-visible reference, borrow, Place, caller-storage identity, or retained-reference capability.
3. Result provenance identifies the exact admitted source expression and its logical source type independently of the physical return location.
4. The source contract prohibits observable reference/borrow aliasing; it does not prohibit unobservable physical sharing, register coalescing, rematerialization or backend storage reuse.
5. Ordinary call-result extraction by the caller and physical result placement by the callee belong to target ABI lowering under the logical signature. They are not owned by SP-031.
6. Smart Passing may only optimize separately approved non-call transfer boundaries; it cannot change result semantics or replace ordinary ABI classification/transport.

**Conditional / not decided:** which return expressions are admitted, whether direct-call results may be returned, exactly one-return/fallthrough rules, result provenance graph shape, and divergence/exception/unwind/cancellation behavior. These remain under D05 and GA-09/13 plus Gate B call/CFG contracts.

## 5. Cross-cutting semantic boundary

The following distinctions are mandatory:

- immutable source binding is not immutable physical storage;
- logical by-value is not a mandatory byte-for-byte copy;
- no source-visible address is not a prohibition on backend spills;
- value forwarding is not borrowing or reference retention;
- result provenance is not an ABI return register;
- absence of observable aliasing is not a prohibition on physical storage sharing;
- transfer semantics are not proof of purity, no-Drop, cleanup non-applicability or normal return.

No source rule may be inferred from LLVM carrier type, ABI class, register choice or stack layout.

## 6. D09 remains independently open

This decision does not claim that Int64 alone proves absence of ownership-bearing payload, user Drop or cleanup. D09 still requires:

- a closed source type and operation inventory;
- complete analysis coverage of every admitted type, operation and relevant exit;
- separate PlaceNonApplicability and CleanupNonApplicability proof families;
- compiler-owned, fail-closed, snapshot-bound evidence;
- independent consumer validation and invalidation on source/profile/producer changes;
- an explicit owner decision on PlaceNonApplicability producer authority (Profile Conformance vs Place/Ownership Analysis) and an independent CleanupNonApplicability producer route.

Neither this decision nor a scalar type label can substitute for those proofs. D09, GA-05, Gate A and Gate B remain Open.

## 7. Implementation boundary

The normative P1-01 authority may state the accepted logical transfer invariants. It may not yet authorize a conforming parser, type checker, call checker, return checker, ownership analysis, source-to-IR lowering, ABI emission or Smart Passing implementation. D05, call/return semantics, D09, D11 and D12 remain blockers.

## 8. Reopening criteria

Reopen only if a verified language requirement conflicts with these bounded semantics, if ICP-1 is expanded to admit references/borrows/pointers or mutable parameters, or if an approved operation makes storage identity or aliasing source-observable. Any reopening must include compatibility analysis and positive/negative fixtures.

## 9. Changelog

- **0.1.0 — 2026-12-25:** Accepted the bounded D06 logical binding core, D07 logical by-value transfer mode and D08 logical by-value result/provenance boundary. Kept grammar, call eligibility/order, return-expression inventory, D09 proof route, D11/D12 and GA-05/Gate A/Gate B open. No implementation authorized.
