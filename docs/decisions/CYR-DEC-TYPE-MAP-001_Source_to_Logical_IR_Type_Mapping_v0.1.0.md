# Cyrastra — Source-to-Logical-IR Type Mapping Decision

**Decision ID:** CYR-DEC-TYPE-MAP-001  
**Version:** 0.1.0  
**Decision date:** 2026-12-25  
**Authority:** Project technical decision under the owner's explicit delegation  
**Canonical specification owners:** CYR-DOC-0088 (mapping relation and preservation), CYR-DOC-0094 (logical IR type entities and well-formedness)  
**Related authorities:** CYR-DOC-0025, CYR-DOC-0073, CYR-DOC-0084, CYR-DOC-0086, CYR-DOC-0088, CYR-DOC-0089, CYR-DOC-0094, CYR-DOC-0095  
**Status:** Bounded mapping architecture Accepted; concrete source/IR type inventory and mapping entries remain Open  
**Branch:** develop

## 1. Decision scope

This decision closes the architectural ownership and correctness boundary for source-to-logical-IR type mapping. It does not define the complete source type system, concrete IR type schema, Type ID scope, primitive inventory, integer overflow semantics, nominal/structural equality, LLVM representation or ABI classification.

It is based on a direct review of the current CYR-DOC-0084/0088/0094 drafts, the VLU owner addendum CYR-DEC-0088-VLU-001, the Snapshot Identity direction, and the P1-01 source profile decision history. No direct contradiction was found.

The decision is deliberately split into accepted invariants and deferred concrete entries. The first are binding for P1-01 design; the second cannot be guessed.

## 2. Accepted authority split

1. **CYR-DOC-0025 and the applicable source semantic authorities** define source type identity, meaning, compatibility and source-visible distinctions.
2. **CYR-DOC-0073** owns inference, substitution and trait/associated-type resolution where applicable; it supplies resolved semantic identities, not an alternative lowering mapping.
3. **CYR-DOC-0084** carries source type references and semantic annotations in the Typed AST. It does not redefine source type meaning or independently choose IR types.
4. **CYR-DOC-0088** owns the explicit source-to-logical-IR mapping relation, its version, applicability, rejection behavior and per-fact semantic-preservation obligations.
5. **CYR-DOC-0089 and CYR-DOC-0094** own logical IR type entities, references and well-formedness. They do not redefine source type semantics.
6. **CYR-DOC-0095** consumes verified logical IR types for target-specific ABI classification. It cannot change source or logical IR type identity.
7. LLVM carrier types and physical ABI classes are downstream representation domains; neither is a source-to-logical-IR mapping authority.

This resolves the ownership gap identified by the 2026-12-23 Identity/Snapshot/VLU Cross-Specification Contradiction Audit F-04 without transferring source semantics into 0094.

## 3. Accepted mapping invariants

### TM-01 — Explicit, versioned relation

Every source type consumed by lowering must resolve through an explicit mapping rule applicable to the exact source type identity, source-profile/rule version and relevant substitution context. The mapping relation is versioned independently from source Type IDs and logical IR Type IDs.

No consumer may infer a mapping from a type's spelling, width, apparent layout, LLVM carrier, ABI class or coincidental structural similarity.

### TM-02 — Distinct identity domains

SourceTypeId, LogicalIRTypeId, LLVM type identity and ABI classification remain distinct domains. A mapping connects them in stages; it does not make them interchangeable.

The concrete scope/allocation/interning model for either Type ID remains with its canonical specification and is not decided here.

### TM-03 — Semantics-preserving mapping

A mapping must preserve every source-visible type property required by the admitted profile, including as applicable:
- value domain and signedness;
- width and overflow/conversion semantics;
- nominal identity and equality distinctions;
- function parameter/result meaning;
- ownership, borrowing, initialization and Drop obligations;
- pointer/reference provenance and access constraints;
- aggregate invariants and observable representation guarantees.

The mapping may use a logical IR representation that differs structurally from the source representation, but the relation must carry sufficient evidence for CYR-DOC-0088's preservation obligations. A carrier with the same bit width is not by itself proof of semantic equivalence.

### TM-04 — No implicit conversion

Type mapping is not a conversion operation. If a source program performs a conversion/coercion, it must be selected by the source semantic authorities and represented explicitly in the logical IR contract. The mapping layer must not silently insert truncation, extension, reinterpretation, sign change, wrapping, saturation or any other conversion.

### TM-05 — Non-injective mapping requires proof

The mapping relation is not assumed to be one-to-one. Multiple source types may share a logical representation only if the source-visible identity/equality distinctions and all required operations remain expressible and verifiable. If that cannot be proved, distinct logical IR types or explicit semantic metadata are required.

Conversely, one source type may require a structured logical representation only when the approved IR contract defines that representation and its preservation proof. No one-to-many expansion is assumed for P1-01.

### TM-06 — Target-independent mapping

Source-to-logical-IR mapping is target-independent. Its dependencies may include source profile, source type authority/version, resolved substitution, mapping-rule version and logical IR contract version. They must not include target triple, target ABI classification, physical register/stack assignments, LLVM carrier choices or target data layout.

Target-specific layout and ABI classification occur after logical IR type validation. A target-only change cannot change the logical mapping result; it invalidates downstream target-dependent results only.

### TM-07 — Fail closed

Missing, ambiguous, unsupported, stale, malformed or conflicting mappings reject the affected VLU/lowering unit. They must not be replaced with an opaque catch-all, integer, pointer, byte array, LLVM type or guessed fallback unless an approved source/IR contract explicitly defines that mapping.

A failed mapping cannot publish an Accepted VLU or a successfully lowered/verified function.

### TM-08 — Snapshot and dependency binding

Each mapping result is bound to the exact source type identity, source/profile authority version, mapping-rule version, logical IR contract version and complete dependency closure. It is consumed only through the canonical snapshot and compatibility rules owned by CYR-DOC-0086.

Cross-session reuse requires explicit compatibility validation. Mapping identity does not itself grant cross-snapshot reuse.

### TM-09 — VLU and preservation integration

A VLU consumes mapping results as immutable, authoritative evidence. The VLU validator checks presence, provenance, scope, version, dependency closure and freshness; it does not create mappings.

For each source type fact consumed by lowering, CYR-DOC-0088 must record the applicable preservation disposition and proof/evidence reference. Structural IR verification alone is insufficient to prove source type semantics were preserved.

## 4. P1-01 application and explicit deferrals

The accepted ICP-1 Option A direction remains a narrow immutable by-value Int64 first-profile direction. This decision does not close its detailed source identity, signed value domain, representation independence, permitted positions, alias/escape rules, or semantic transfer contract. Those remain GA-05 owner decisions.

Once GA-05 and the relevant source authority are accepted, a concrete P1-01 mapping entry may be added for the approved canonical source type. Until then:
- no Int64 SourceTypeId or LogicalIRTypeId schema is invented here;
- no LLVM integer type is selected here;
- no Microsoft x64 ABI classification is selected here;
- no layout or register/stack behavior is inferred;
- no source syntax or grammar is approved.

The same discipline applies to every later type family.

## 5. Conformance requirements

The following properties are mandatory test targets:
1. Every consumed source type has exactly one applicable, explicit mapping decision for its exact semantic context, or lowering rejects it.
2. A source Type ID cannot be passed where a logical IR Type ID is required, and neither can be confused with LLVM/ABI identities.
3. A mapping cannot silently change signedness, value domain, overflow or conversion semantics.
4. Distinct nominal source types do not collapse solely because their current layouts match.
5. A non-injective mapping is accepted only when all source-visible distinctions remain represented and verified.
6. Missing, ambiguous, unsupported, stale or version-incompatible mapping evidence fails closed.
7. Target-only changes preserve the target-independent mapping result while invalidating target-dependent layout/ABI results.
8. VLU cannot be accepted with a missing mapping or incomplete mapping dependency closure.
9. Every consumed mapping has an explicit lowering-preservation disposition.
10. No mapping is inferred from LLVM carrier or ABI class.

The associated P1-01 fixtures are added as Blocked test-design scenarios. No implementation or passing test is claimed.

## 6. Reopening criteria

Reopen this decision only if:
- an approved source semantic requires target-dependent meaning before logical IR;
- the explicit mapping relation cannot preserve an admitted type distinction;
- a verified performance or representation requirement demonstrates that the current identity split is materially inadequate;
- an approved IR contract requires a different mapping granularity.

Any reopening must include compatibility impact, a source-semantic proof, an IR verifier plan and new conformance fixtures. A preference for simpler code or LLVM convenience is not sufficient.

## 7. Changelog

- **0.1.0 — 2026-12-25:** Accepted mapping ownership, identity separation, explicit/versioned mapping, semantics preservation, no implicit conversion, proof requirement for non-injective mapping, target independence, fail-closed behavior and VLU/snapshot integration. Concrete type inventory and mapping entries remain Open; no source semantic or implementation authorization added.


## 8. Bounded ICP-1 D11 concrete entry reconciliation — 2026-12-25

The previously deferred concrete ICP-1 identity schemas and first mapping entry are now accepted by [CYR-DEC-P1-01-D11-TYPE-IDENTITY-001](CYR-DEC-P1-01-D11-TYPE-IDENTITY-001_ICP1_Type_Identity_and_Mapping_Entry_v0.1.0.md). That decision defines the exact SourceTypeId and LogicalIRTypeId tuples, authority/catalog generations, collision and compatibility rules, snapshot separation, and the sole Int64-to-signed-64 logical IR mapping rule. This is a bounded ICP-1 addition; it does not define the complete source or IR type catalog. The architecture invariants in this decision remain in force. LLVM carrier, ABI classification, serialization and implementation remain open.
