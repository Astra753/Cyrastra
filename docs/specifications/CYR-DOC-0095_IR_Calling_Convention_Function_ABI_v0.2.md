# Cyrastra IR Calling Convention & Function ABI Specification v0.2

**Canonical ID:** CYR-DOC-0095  
**Legacy ID:** 94122  
**Version:** 0.2  
**Lifecycle:** Draft / Proposed  
**Source status:** Original v0.1 — Lost — Owner Declared. This v0.2 is a new edition, not a reconstruction.  
**Provenance:** Authored on 2026-12-19 from the surviving registry summary, Source Verification Matrix, and calling-convention/ABI integration constraints preserved in master archive v1.2 and current repository records. The independent original specification text is unavailable.  
**Related specifications:** CYR-DOC-0004 Cyrastra IR; CYR-DOC-0025 Type Semantics; CYR-DOC-0026 Control Flow & Execution; CYR-DOC-0027 Ownership & Lifetime; CYR-DOC-0043 Runtime ABI; CYR-DOC-0044 Runtime Bootstrap & Process Lifecycle; CYR-DOC-0050 Memory Model & Pointer Provenance; CYR-DOC-0074 Smart Passing; CYR-DOC-0075 Calling Convention & Function ABI; CYR-DOC-0076 Type Layout & Data Representation; CYR-DOC-0083 Place Model & Borrow Checking IR Contract; CYR-DOC-0088 Frontend–IR Boundary & Lowering; CYR-DOC-0089 IR Core Instruction Set & Value Model; CYR-DOC-0090 IR Memory, Addressing & Pointer Semantics; CYR-DOC-0091 IR CFG & Dominance; CYR-DOC-0092 IR Optimization; CYR-DOC-0094 IR Type System & Layout Semantics; CYR-DOC-0096 IR Instruction Selection & Machine Code Generation.

> **Status notice:** This specification defines a proposed boundary between logical IR function signatures and target-specific call lowering. It does not select a concrete platform ABI, register assignment, stack layout, symbol mangling scheme, or FFI compatibility promise. All unresolved choices remain Open.

## 1. Purpose

This document defines the IR-level contract for function calls, parameter passing, return values, call-site compatibility, and the lowering boundary between logical Cyrastra functions and target-specific ABI mechanisms.

The central invariant is:

**A logical function signature is not the same thing as its physical ABI-lowered representation.**

The logical signature describes the function's typed inputs, result, and relevant language-level effects/contracts. ABI lowering determines how those inputs and results cross a particular call boundary under a specified target ABI.

Physical lowering must preserve the logical call semantics. A target ABI must never redefine source-language ownership, borrowing, type identity, or observable behavior.

## 2. Scope and non-goals

### 2.1 In scope

- Logical IR function signatures and call-site type compatibility.
- Direct and indirect call representation.
- Parameter and result lowering boundary.
- Calling-convention identity and target ABI selection.
- Register, stack, indirect, and aggregate classification as target-lowering concerns.
- Hidden parameters and ABI-generated temporaries.
- Variadic and foreign-call boundary requirements.
- Caller/callee responsibilities and call-preserved state.
- Tail-call eligibility boundary.
- Unwind and exceptional call edges at the IR boundary.
- ABI validation, diagnostics, conformance, and cache dependencies.
- Integration with Smart Passing, type/layout, ownership, memory, and code generation.

### 2.2 Explicit non-goals

This document does not finalize:
- source-language function type syntax or overload resolution;
- the complete source-level calling convention specification;
- any platform-specific ABI such as a particular OS/CPU ABI;
- exact register names, stack offsets, shadow space, red zones, or register classes;
- symbol mangling, linker symbol resolution, or executable format;
- ownership, borrowing, Move/Copy, initialization, or Drop semantics;
- pointer provenance or memory access rules;
- type layout algorithms;
- exception, panic, cancellation, or async runtime semantics;
- FFI safety policy in full;
- concrete backend instruction selection.

These belong to their designated source-language, runtime, memory, layout, and target specifications.

## 3. Terminology

**Logical Function Signature** — the IR-level callable contract consisting of parameter types, result type, and signature-level attributes/effects.

**Call Site** — an IR operation invoking a callable entity.

**Callee** — the function being invoked.

**Caller** — the function containing the call site.

**Calling Convention** — a named/versioned rule set governing the physical call boundary.

**Target ABI** — the platform/target-specific application binary interface selected for a call boundary.

**ABI-lowered Signature** — a target-specific representation derived from a logical signature, including any ABI-generated parameters/results and physical classifications.

**Parameter Classification** — the ABI decision describing how a logical parameter is conveyed physically.

**Return Classification** — the ABI decision describing how the logical result is conveyed physically.

**Indirect Passing** — conveying a value through an address or pointer-like carrier rather than directly as one or more physical values. This does not itself imply source-level borrowing or ownership transfer.

**Hidden Parameter** — a physical ABI parameter not present as an explicit source-level parameter, such as a context or result-storage pointer when required by an ABI.

**Call Clobber Set** — target-defined machine state that a call may modify.

**Call-Preserved Set** — target-defined machine state that must be preserved across a call under the selected convention.

**Variadic Call** — a call whose argument list includes arguments outside a fixed parameter list, subject to a defined variadic contract.

## 4. Core invariants

1. Every call must be type-checked against a valid logical function signature before target ABI lowering.
2. The logical signature and ABI-lowered signature must remain distinguishable in compiler data structures and diagnostics.
3. ABI lowering may change physical representation, but must preserve logical argument/result values and their observable semantics.
4. Physical indirection does not imply a source-level Borrow, Move, Copy, or ownership transfer.
5. The ABI layer must not invent or erase Drop obligations, lifetime constraints, initialization facts, or aliasing permissions.
6. Every ABI-lowered call must identify the target ABI and relevant version/configuration.
7. Caller and callee must agree on the same ABI contract for a call boundary.
8. Unsupported or incompatible ABI lowering must produce a defined diagnostic or compilation failure; it must not silently fall back to a semantically different signature.
9. Target-specific ABI facts must not leak into target-independent IR unless represented through an explicit, validated lowering boundary.
10. Any transformation changing a call signature, parameter representation, result representation, or ABI dependency must preserve or invalidate dependent call/ABI analyses and cached plans.

## 5. Logical function signature

A logical function signature contains, at minimum:
- an ordered sequence of parameter Type IDs;
- a result Type ID or explicit no-result/unit representation;
- signature identity and relevant generic substitutions after applicable monomorphization;
- call-relevant semantic attributes whose ownership is defined by source-language specifications;
- variadic status, if supported by the function kind;
- calling-convention selection or an explicit default convention identity.

The exact IR encoding is Open. Signature identity must not be conflated with a symbol name, function address, SSA Value ID, or ABI-lowered signature ID.

Parameter names are not required for ABI identity unless another language contract explicitly makes them relevant. Source-level names and diagnostic provenance should remain available separately.

## 6. Call-site model

A call site must reference a callable value or a resolvable direct callee and provide operands compatible with the logical signature.

The call contract must distinguish:
- direct call to a known function entity;
- indirect call through a callable value;
- call through a function pointer/reference-like value;
- intrinsic or compiler/runtime call with an explicitly declared special contract;
- foreign call governed by an external ABI contract.

A call site must not infer the callee signature solely from a symbol name or physical operand sequence. Indirect calls require a validated callable type/signature relationship.

The exact opcode inventory and operand schema remain owned by CYR-DOC-0089 and its future call-operation detail.

## 7. Parameter classification and lowering

### 7.1 General rule

Each logical parameter is classified under the selected target ABI and layout environment. The classification may yield:
- one or more direct physical values;
- an indirect address-based carrier;
- a split/coerced representation;
- a stack-passed representation;
- a target-specific special form;
- an unsupported result.

This list describes possible categories, not a selected policy for any particular target.

### 7.2 Classification inputs

A classification decision may depend on:
- logical parameter type;
- type layout and alignment under the target layout environment;
- parameter attributes permitted by the language/ABI contract;
- target ABI identity and version;
- target features and data model;
- variadic/fixed-parameter position;
- foreign versus native boundary;
- relevant ownership and representation facts, without changing their semantics.

A classification result must record or be reproducible from its complete dependency set.

### 7.3 No semantic inference from physical form

A parameter passed indirectly is not automatically borrowed. A parameter passed directly is not automatically copied. The source-level semantic operation is determined before or independently of physical classification.

If the ABI requires a temporary, its creation and destruction must preserve the logical call's lifetime, exception, panic, and cleanup obligations. Those obligations are supplied by the owning semantic/runtime contracts.

## 8. Return classification

The logical result type remains distinct from its physical return form.

A target ABI may classify a result as:
- direct return in one or more physical values;
- indirect result storage supplied by the caller;
- split or coerced result;
- a target-specific special return form;
- unsupported.

If indirect result storage is required, the compiler must model the hidden physical parameter explicitly in the ABI-lowered signature. It must not pretend that the logical function has an extra source-level parameter.

The result-storage lifetime, initialization, and Drop behavior remain governed by ownership and initialization contracts. The ABI layer may define where result bytes are placed, but not when the logical result becomes initialized or is destroyed.

## 9. ABI-lowered signature and hidden parameters

ABI lowering derives a physical signature from a logical signature and a fully specified target ABI context.

The lowered form may contain:
- explicit physical parameters corresponding to logical parameters;
- ABI-generated hidden parameters;
- physical result components or an indirect result pointer;
- calling-convention attributes;
- call-preserved/clobbered state metadata;
- stack/register classification metadata;
- alignment and extension/coercion requirements.

Every generated component must retain provenance to the logical parameter/result or to the ABI rule that introduced it.

The exact schema and serialization are Open. Hidden parameters must never be exposed as source-visible arguments unless a separate language feature explicitly defines them.

## 10. Calling-convention identity and target context

A call boundary must resolve to a specific calling-convention identity. The identity must be stable enough to prevent accidental mixing of incompatible caller/callee assumptions.

The target context should identify:
- target architecture and platform environment;
- ABI/calling-convention name and version;
- relevant data model and layout environment;
- target features affecting classification;
- language ABI version where applicable;
- foreign ABI identity when crossing an external boundary.

The exact target descriptor schema and compatibility rules are Open. A generic label such as "native" is insufficient as a cache key unless it resolves deterministically to a fully identified target ABI context.

## 11. Caller and callee responsibilities

### 11.1 Caller responsibilities

The caller must:
- evaluate logical arguments according to language evaluation semantics;
- establish any required temporary or result storage;
- place physical arguments according to the selected ABI;
- satisfy required alignment and extension rules;
- preserve call-preserved machine state as required by the ABI;
- treat call-clobbered state as unavailable after the call unless restored/recomputed;
- handle the physical return form and reconstruct the logical result;
- preserve cleanup obligations across normal and exceptional exits.

### 11.2 Callee responsibilities

The callee must:
- interpret incoming physical arguments according to the same ABI contract;
- establish logical parameter values with the required types and semantics;
- produce the logical result using the ABI-defined physical return form;
- preserve required machine state;
- honor unwind/exception and cleanup obligations;
- not assume undocumented properties of caller-provided storage or padding.

Caller/callee conformance must be validated as a paired contract.

## 12. Aggregate, coercion, and extension rules

Aggregate classification may split, coerce, indirectly pass, or otherwise transform a logical aggregate according to the target ABI. Such transformations must preserve the logical value and must be justified by the target ABI and the applicable type layout.

Integer extension, truncation, floating-point promotion, vector coercion, and aggregate decomposition are ABI operations only when the selected ABI explicitly requires them. They must not silently change the source-level type or numeric semantics.

Padding bytes are not logical fields. ABI lowering must not treat unspecified padding contents as meaningful program data.

Exact aggregate classification rules remain Open pending the source Type Layout and target ABI contracts.

## 13. Variadic calls

Variadic calls require an explicit contract for:
- fixed versus variadic argument boundaries;
- default argument promotions, if any;
- runtime representation and retrieval;
- type metadata or caller/callee agreement;
- target ABI classification;
- restrictions for native and foreign functions.

A compiler must reject a variadic call when it cannot prove the required call-boundary contract. No default promotion or varargs representation is approved by this draft.

## 14. Foreign calls and FFI boundary

Foreign calls must identify the external ABI and any applicable FFI compatibility contract. The native Cyrastra ABI must not be assumed compatible with a foreign ABI merely because the logical types appear similar.

FFI lowering must validate:
- supported type mappings;
- representation and layout compatibility;
- parameter and return classification;
- calling-convention identity;
- variadic restrictions;
- ownership/lifetime transfer rules;
- callback and unwind behavior where applicable.

The full FFI safety policy belongs to the dedicated FFI specification. This document defines only the IR ABI boundary.

## 15. Tail calls and call-site transformations

A tail-call or sibling-call transformation is legal only when the transformed call preserves the required logical behavior and satisfies the target ABI's constraints.

Eligibility may depend on:
- caller/callee calling-convention compatibility;
- parameter and result physical classification;
- stack and frame constraints;
- cleanup and Drop obligations;
- unwind behavior;
- target-specific restrictions.

A compiler must not convert an ordinary call into a tail call merely because the IR control-flow shape appears suitable. The ABI and semantic constraints must be checked.

## 16. Unwind, panic, and exceptional call behavior

The call contract must make normal and exceptional continuation behavior explicit in IR or in a separately validated call-effect model.

A call that may unwind, panic, or otherwise transfer control exceptionally must not be treated as an ordinary non-throwing call without proof. Cleanup and Drop obligations on exceptional paths remain owned by the control-flow, ownership, and runtime specifications.

The exact unwind ABI, personality/runtime integration, and exception object representation remain Open.

## 17. Smart Passing integration

Smart Passing may propose a physical strategy for a logical parameter/result only within the ABI's legal classification space.

Required boundaries:
- Smart Passing does not choose or rewrite the logical function signature.
- Smart Passing cannot change Borrow into Copy, Move into Borrow, or otherwise alter semantic ownership.
- ABI classification is an independent legality constraint on physical strategies.
- The compiler validates a Physical Passing Plan against the logical signature, layout, ownership facts, alias evidence, target ABI, and backend capabilities.
- A fallback is valid only if it preserves both semantic and ABI contracts.
- If no legal physical strategy exists, compilation must fail or use an independently proven ABI-compliant strategy; it must not silently change semantics.

The package API and precise plan schema remain Open and are governed by the Smart Passing specification/recovery work.

## 18. Interaction with IR, types, memory, and code generation

| Concern | Normative owner |
|---|---|
| Logical IR values and call instruction structure | CYR-DOC-0089 |
| Logical function/type identity and type well-formedness | CYR-DOC-0094 and source type specifications |
| Type size, alignment, and layout facts | CYR-DOC-0094 / CYR-DOC-0076 |
| Place, ownership, borrow, Move, initialization, Drop | CYR-DOC-0083 and source ownership specifications |
| Pointer/address/provenance semantics | CYR-DOC-0090 |
| CFG and exceptional edge structure | CYR-DOC-0091 and control-flow/runtime specifications |
| Alias and memory dependence | CYR-DOC-0093 |
| ABI classification and physical call contract | This specification, with target ABI profiles |
| Passing strategy proposal | Smart Passing package |
| Passing-plan semantic validation | Compiler |
| Machine-specific legalization and instruction emission | CYR-DOC-0096 |

The ABI layer consumes logical type/layout and semantic facts; it does not become their normative owner.

## 19. ABI validation and diagnostics

Before code generation, the compiler must validate that:
- every call has a well-formed logical signature;
- direct and indirect callee types are compatible;
- caller and callee use the same ABI identity;
- every logical parameter/result has a supported classification;
- hidden parameters and physical results are consistent;
- required layout/alignment facts are valid for the target environment;
- Smart Passing plans satisfy both semantic and ABI constraints;
- call-preserved/clobbered state metadata is complete for the selected convention;
- variadic and foreign calls satisfy their explicit contracts;
- cached ABI classifications match all current dependencies.

Diagnostics should distinguish at least:
- malformed logical call/signature;
- incompatible caller/callee ABI;
- unsupported target classification;
- missing or stale layout/target facts;
- invalid Smart Passing plan;
- unsupported FFI/variadic combination;
- internal inconsistency in ABI lowering.

Exact diagnostic codes and wording remain Open.

## 20. Cache validity and incremental compilation

An ABI classification or lowered signature cache must be keyed by all inputs that can affect it, including:
- logical signature identity/version;
- transitive Type IDs and relevant type definitions;
- layout environment and version;
- target triple/platform and ABI identity/version;
- target features affecting classification;
- calling-convention attributes;
- FFI/variadic mode;
- relevant compiler/ABI lowering version.

Changes to any dependency invalidate the affected classification and all derived physical call plans. Cache reuse across targets or ABI versions is forbidden unless compatibility is explicitly proven.

The concrete cache key and dependency graph are Open and must be reconciled with CYR-DOC-0092 and incremental build design.

## 21. Conformance requirements

A conforming IR producer, verifier, and ABI-lowering implementation must eventually test at least:

1. Logical signatures remain distinct from ABI-lowered signatures.
2. Direct calls validate against the callee's logical signature.
3. Indirect calls validate the callable type and signature.
4. Caller and callee ABI identities must match.
5. Parameter classification is deterministic for identical complete inputs.
6. Return classification preserves the logical result.
7. Hidden parameters are introduced only by explicit ABI rules and retain provenance.
8. Aggregate coercion/splitting preserves the logical value.
9. Physical indirection does not change ownership or borrowing semantics.
10. ABI lowering preserves initialization and Drop obligations.
11. Unsupported target classifications produce defined failures.
12. Variadic calls are rejected unless a complete contract exists.
13. Foreign calls require explicit external ABI identity.
14. Tail-call transformations respect ABI and cleanup constraints.
15. Unwind-capable calls preserve exceptional control-flow obligations.
16. Smart Passing plans are validated against ABI constraints.
17. Call-preserved/clobbered state metadata is complete.
18. ABI caches invalidate on signature, layout, target, or ABI-version changes.
19. Target-specific physical details do not leak into pre-lowering target-independent IR.
20. Caller and callee generated under the same ABI profile interoperate in cross-module conformance tests.

These are required test categories, not evidence that an implementation or executable test suite exists.

## 22. Cross-specification review

Reviewed against the available CYR-DOC-0083 v0.2, 0089 v0.2, 0090 v0.2, 0094 v0.2, and repository summaries for CYR-DOC-0043, 0075, and 0076.

**Result:** no direct contradiction was identified in the available material. This is provisional consistency, not a complete ABI compatibility proof. The full originals of several source ABI documents remain unverified or unavailable, and no target ABI profile or code-generation receiver contract has yet been formally validated.

### Findings

- **CF-0095-01 — Logical/physical separation:** consistent with CYR-DOC-0089's separation of IR values from target-specific representation.
- **CF-0095-02 — Type/layout authority:** consistent with CYR-DOC-0094; ABI classification consumes layout but does not redefine type identity or layout semantics.
- **CF-0095-03 — Pointer and indirection boundary:** consistent with CYR-DOC-0090; physical indirect passing does not prove provenance or source-level borrowing.
- **CF-0095-04 — Ownership and Drop:** consistent with CYR-DOC-0083; ABI lowering must preserve obligations without becoming their owner.
- **CF-0095-05 — Smart Passing boundary:** conceptually consistent with the accepted package architecture; exact package API and plan validation contract remain open.
- **CF-0095-06 — Target legalization:** requires CYR-DOC-0096 and concrete target ABI profiles before end-to-end conformance can be established.

### Gaps and dependencies

- **GAP-0095-01:** source-level calling convention and function ABI originals require provenance review.
- **GAP-0095-02:** target ABI profile schema, versioning, and compatibility rules are undefined.
- **GAP-0095-03:** exact parameter/result classification algorithms are target-specific and not selected.
- **GAP-0095-04:** aggregate, vector, zero-sized, and dynamically sized type ABI behavior depends on unresolved layout decisions in CYR-DOC-0094.
- **GAP-0095-05:** unwind, panic, cancellation, and cleanup ABI integration remains unresolved.
- **GAP-0095-06:** varargs and default promotions have no approved contract.
- **GAP-0095-07:** FFI type mapping and ownership transfer need a dedicated normative contract.
- **GAP-0095-08:** call-preserved/clobbered state and target legalization require backend/target descriptions.
- **GAP-0095-09:** Smart Passing plan schema and ABI validation API remain open.
- **GAP-0095-10:** ABI cache invalidation must be integrated with optimizer and incremental compilation.

## 23. Open decisions

All decisions below remain Open:

- **ABI-001:** Exact logical function-signature IR schema.
- **ABI-002:** Function/signature identity scope and canonicalization.
- **ABI-003:** Default native calling-convention identity.
- **ABI-004:** Calling-convention and target ABI profile schema.
- **ABI-005:** ABI profile versioning and compatibility policy.
- **ABI-006:** Direct versus indirect call representation details.
- **ABI-007:** Parameter classification result schema.
- **ABI-008:** Return classification result schema.
- **ABI-009:** Aggregate splitting/coercion rules per target ABI.
- **ABI-010:** Integer extension/truncation rules.
- **ABI-011:** Floating-point and vector parameter/result classification.
- **ABI-012:** Hidden parameter inventory and ordering.
- **ABI-013:** Indirect result storage and initialization boundary.
- **ABI-014:** Caller/callee stack-frame responsibilities.
- **ABI-015:** Register assignment and call-preserved/clobbered sets per target.
- **ABI-016:** Stack alignment, outgoing argument area, and platform-specific frame rules.
- **ABI-017:** Variadic function support and default promotions.
- **ABI-018:** Foreign ABI selection and FFI compatibility matrix.
- **ABI-019:** Callback and function-pointer ABI compatibility.
- **ABI-020:** Tail-call and sibling-call eligibility.
- **ABI-021:** Unwind and exception ABI integration.
- **ABI-022:** Panic/cancellation cleanup interaction.
- **ABI-023:** ABI attributes and their semantic ownership.
- **ABI-024:** ABI lowering phase placement in the compiler pipeline.
- **ABI-025:** Smart Passing plan/ABI validation interface.
- **ABI-026:** Physical temporary lifetime and cleanup representation.
- **ABI-027:** Zero-sized and dynamically sized parameter/result ABI.
- **ABI-028:** ABI classification cache key and invalidation.
- **ABI-029:** Cross-module and separately compiled unit compatibility.
- **ABI-030:** ABI diagnostics taxonomy and stable diagnostic codes.
- **ABI-031:** Target feature dependence and feature compatibility.
- **ABI-032:** Native ABI stability and versioning guarantees.
- **ABI-033:** Symbol-level ABI identity interaction with mangling/linker.
- **ABI-034:** Conformance fixture format and target matrix.

## 24. Required follow-up

1. Reconcile how target legalization and machine code generation consume ABI-lowered signatures with the existing CYR-DOC-0096 v0.2 draft.
2. Reconcile this draft with the full source-level Calling Convention & Function ABI and Runtime ABI originals when available.
3. Define at least one concrete target ABI profile before claiming executable interoperability.
4. Integrate ABI classification with CYR-DOC-0092/0093 analysis preservation and CYR-DOC-0094 layout/cache validity.
5. Formalize the Smart Passing package/compiler validation interface without changing the accepted package architecture.
6. Add executable caller/callee interoperability, aggregate, indirect-return, FFI, and cross-target tests.

## 25. Changelog and recovery record

- **v0.2 — 2026-12-19:** New edition authored from surviving registry and integration summaries. Original v0.1 remains Lost — Owner Declared. Adds logical/physical signature separation, call-site model, parameter/result classification boundaries, hidden parameters, caller/callee responsibilities, variadic/FFI/tail-call/unwind constraints, Smart Passing integration, ABI validation, cache validity, conformance categories, and ABI-001…ABI-034. This is not a reconstruction of the lost original.


## 26. Bounded ICP-1 D12 ABI profile decision — 2026-12-25

For ICP-1/P1-01 only, [CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001](../decisions/CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001_ICP1_Windows_x64_ABI_and_ABI_only_Route_v0.1.0.md) selects project ABI profile cyrastra.windows-x86_64.microsoft-x64.int64.v1 for x86_64-pc-windows-msvc/COFF. It accepts positional integer parameter classification (RCX/RDX/R8/R9, then stack), 32-byte shadow space, 16-byte stack alignment, RAX scalar Int64 result, register preservation and required platform unwind metadata. The logical signed-64 IR type uses LLVM i64 as backend carrier without erasing source/logical signedness identity.

The explicitly selected route for this exact profile is ABI-only; no PPP is required for the trivial Int64 argument/result boundary, while ABI classification and compiler-owned validation remain mandatory. This is a profile-scoped decision and does not resolve the general CYR-DOC-0095 ABI schema, other target profiles, FFI, exception propagation or Smart Passing SP-031. The draft's general ABI decisions remain Open; implementation and source-generated conformance are not established.
