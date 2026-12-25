# Cyrastra IR Core Instruction Set & Value Model Specification

**Canonical ID:** CYR-DOC-0089  
**Legacy ID:** 94116  
**Version:** 0.4  
**Lifecycle:** Draft / Proposed  
**Source status:** Lost — Owner Declared (v0.1); v0.2 is a new edition based on the surviving registry summary and integration audit material  
**Normative status:** Proposed; this document does not approve a concrete opcode inventory or new source-language semantics  
**Related specifications:** CYR-DOC-0004 Cyrastra IR; CYR-DOC-0025 Type Semantics; CYR-DOC-0026 Control Flow & Execution; CYR-DOC-0027 Ownership & Lifetime; CYR-DOC-0074 Smart Passing; CYR-DOC-0075 Calling Convention & Function ABI; CYR-DOC-0076 Type Layout; CYR-DOC-0083 Place Model & Borrow Checking IR Contract v0.2; CYR-DOC-0084 Typed AST & Frontend IR v0.2; CYR-DOC-0088 Frontend–IR Boundary & Lowering Contract v0.2; CYR-DOC-0090 IR Memory, Addressing & Pointer Semantics; CYR-DOC-0091 IR CFG & Dominance; CYR-DOC-0092 IR Optimization Framework; CYR-DOC-0093 IR Alias Analysis; CYR-DOC-0094 IR Type System & Layout; CYR-DOC-0095 IR Calling Convention & Function ABI

> This is a new edition, not a reconstruction of v0.1. The original v0.1 was declared lost by the project owner. The surviving master archive provides only a registry summary for entry 89: SSA values, block arguments, instruction/terminator model, arithmetic, memory, aggregate, call, ownership, and runtime operations. The archive's §36 integration audit supplies cross-stage invariants and test categories. This document turns that evidence into a proposed core model; it does not claim that the original wording or opcode set has been recovered.

## 1. Purpose

This specification defines the proposed core structural model of Cyrastra IR: functions, basic blocks, SSA values, block arguments, instructions, terminators, effects, and verifier obligations.

It establishes the minimum semantic distinctions that must remain explicit so that later specifications can define memory, CFG, types/layout, alias analysis, ABI, optimization, and backend lowering without redefining the core value model.

**Core rule:** an IR operation must have explicit inputs, outputs, control-flow behavior, and semantic/effect classification sufficient for verification and semantics-preserving transformation.

## 2. Scope and non-goals

### 2.1 In scope

- IR module/function/region/block/value identity domains.
- SSA value and block-argument model.
- Instruction and terminator roles.
- Core operation families, described by semantic category rather than a frozen opcode list.
- Operand/result typing and use-def relationships.
- Control-flow ownership and successor argument passing.
- Effects and observable behavior at the contract level.
- Source provenance and semantic metadata handoff.
- Structural verifier invariants and conformance requirements.

### 2.2 Explicit non-goals

This document does not:
- define the complete concrete opcode spelling or serialized syntax;
- define detailed load/store, pointer provenance, address-space, alias, atomic, or volatile semantics;
- define the full CFG/dominance algorithms;
- define the complete IR type/layout system;
- define calling convention, physical parameter classification, or target ABI;
- define optimization passes or their scheduling;
- define LLVM mapping or machine instructions;
- claim that an IR parser, verifier, optimizer, or backend is implemented.

## 3. Terminology

| Term | Meaning |
|---|---|
| IR Module | A compilation container for functions, global entities, declarations, and module-level metadata. |
| Function | A typed callable IR entity with parameters, blocks, and a defined entry block. |
| Basic Block | A sequence of non-terminator instructions ending in exactly one terminator. |
| SSA Value | A value definition with one defining operation or block-argument position and zero or more uses. |
| Block Argument | An SSA value defined at a block boundary and supplied by predecessor control-flow edges. |
| Instruction | A non-terminating operation within a block that may define zero or more results. |
| Terminator | The final control-flow operation of a block; it determines successor edges or function exit. |
| Use-def relation | The explicit relation between a value definition and each operand use. |
| Effect | A semantic property of an operation relevant to observable behavior, ordering, memory, control flow, or runtime interaction. |
| Provenance | A traceable relation from an IR entity to source syntax or a synthetic/compiler-generated origin. |
| Verifier | A checker that rejects IR violating structural or semantic invariants defined by this and dependent specifications. |

## 4. Core IR architecture

The proposed containment model is:

`IR Module → Function / Global Entity → Region → Basic Block → Instruction / Terminator`

The exact need for nested Regions is Open. A minimal implementation may initially use one region per function, provided the representation can later express structured or nested control-flow constructs without changing the meaning of existing IR.

The core model is backend-independent. It must not encode LLVM-only concepts, target register names, machine stack slots, or target-specific calling convention details as fundamental IR semantics.

The IR must be explicit enough to support verification and optimization, while retaining source-level semantic facts required by CYR-DOC-0088 and CYR-DOC-0083.

## 5. Identity domains

The following identities are distinct and must not be conflated:

- Module ID;
- Function ID;
- Region ID;
- Basic Block ID;
- SSA Value ID;
- Instruction ID;
- Type ID;
- Source/Provenance ID;
- Place ID and ownership-fact references originating from frontend analysis.

IDs are scoped to a documented IR module or compilation identity domain. Their concrete width, allocation strategy, persistence across recompilation, and serialization are Open.

An ID is not a source offset, runtime address, symbol spelling, or globally persistent identifier unless a separate specification explicitly defines that property.

Transformations that replace or synthesize entities must preserve or update provenance and dependent metadata. Reusing an identity for a semantically different entity is prohibited unless the identity contract explicitly permits it.

## 6. SSA value model

### 6.1 Single-definition invariant

Each SSA Value ID has exactly one definition within its valid dominance/use scope:
- an instruction result; or
- a block argument.

A value must not be redefined by a later instruction. A transformation that changes a definition creates a new value identity or follows a formally defined replacement/renaming operation.

### 6.2 Uses and dominance

Every operand use must refer to a value definition that is valid at that use under the CFG and dominance rules.

The exact dominance relation, exceptional control-flow treatment, and incremental dominance maintenance belong to CYR-DOC-0091. This document establishes the invariant that invalid or unavailable definitions cannot be used.

### 6.3 Value semantics

An SSA value represents a typed IR value, not automatically a storage location, source Place, pointer, or owned object.

The relationship between:
- an SSA value;
- a source-level Place;
- an address or memory object;
- a runtime object identity;
must remain explicit under CYR-DOC-0083 and CYR-DOC-0090.

The IR must not infer that two values are non-aliasing merely because they have different SSA IDs.

### 6.4 Constants and immutable values

Constants may be represented as dedicated constant entities or constant-producing operations. Their exact encoding and interning policy are Open.

A constant's type and value interpretation must be explicit enough to avoid target-dependent or context-dependent ambiguity. Constant folding must preserve source-language overflow, floating-point, and conversion semantics.

## 7. Block arguments and control-flow edges

A block argument is an SSA definition at the entry boundary of a basic block. Each predecessor edge supplies an ordered argument list compatible with the target block's argument signature.

Proposed invariants:
1. Every incoming edge supplies exactly the number of arguments required by the target block.
2. Each supplied argument has a type compatible with the corresponding block argument under the IR type rules.
3. Edge arguments are associated with that specific edge; they are not implicit mutable state.
4. A block with no predecessors may still be a function entry or a structurally retained unreachable block, subject to CFG rules.
5. A transformation that redirects or merges edges must update argument mappings consistently.
6. Block arguments do not by themselves imply memory loads, ownership transfer, or source-level Move/Copy semantics.

Block arguments are the proposed core mechanism for representing values flowing across CFG edges. Whether the final IR syntax uses explicit edge operands, named successor arguments, or an equivalent encoding remains Open.

## 8. Instruction model

An instruction is a non-terminating operation contained in exactly one basic block.

Conceptual instruction record:

- instruction identity;
- operation kind;
- ordered operands;
- zero or more result definitions;
- required type information;
- effect classification;
- semantic metadata references;
- source provenance;
- optional attributes validated by the operation's owning specification.

This is a conceptual model, not an approved ABI or serialized schema.

An instruction may:
- define one or more SSA values;
- have no SSA result;
- consume values;
- carry or update memory/effect state under the memory model;
- produce diagnostics or validation failures during verification.

Instructions must not independently choose control-flow successors. Control transfer belongs to terminators.

## 9. Terminator model

Every well-formed basic block must end in exactly one terminator. A terminator defines the block's outgoing control-flow behavior.

The semantic categories required by the language and integration audit include:
- unconditional branch;
- conditional branch;
- multi-way branch or switch-like transfer, if supported by the control-flow contract;
- function return;
- unreachable/diverging termination;
- call-like control transfer only if the eventual IR contract explicitly distinguishes it;
- exceptional/unwind transfer only if the runtime and control-flow contracts define it.

This list describes required categories to evaluate, not a final opcode inventory.

Terminator invariants:
1. No ordinary instruction follows a terminator.
2. A terminator's successor list is explicit.
3. Every successor references a block in the valid function/region scope.
4. Successor argument lists satisfy the target block signature.
5. Return operands satisfy the function result contract.
6. A diverging path must not be represented as a normal-returning path.
7. Unreachable termination must not be used to conceal a missing required control-flow edge or invalid source behavior.

Exact terminator forms and exceptional control-flow semantics remain Open and are coordinated with CYR-DOC-0091.

## 10. Core operation families

The surviving registry summary identifies arithmetic, memory, aggregate, call, ownership, and runtime operations. The core IR should classify operations into families, while detailed semantics remain with their dedicated specifications.

| Family | Required semantic responsibility | Owning contract / boundary |
|---|---|---|
| Constants and value construction | Typed constants and construction of ordinary SSA values | This document + CYR-DOC-0094 |
| Arithmetic and comparison | Explicit typed arithmetic/comparison operations with source-compatible overflow and floating-point behavior | CYR-DOC-0025, CYR-DOC-0094; details Open |
| Cast and conversion | Explicitly represented conversions where required by source semantics | Type Semantics and CYR-DOC-0094 |
| Aggregate | Construct, extract, insert, or otherwise manipulate aggregate values | CYR-DOC-0094 |
| Memory | Loads, stores, address formation, memory object access | CYR-DOC-0090 |
| Calls and returns | Call target, operands, result, and control/ABI constraints | CYR-DOC-0095 and CYR-DOC-0088 |
| Ownership-related | Preserve Move/Copy/Borrow/Drop and ownership transfer evidence where represented in IR | CYR-DOC-0083 and CYR-DOC-0088 |
| Runtime interaction | Explicit runtime operations for allocation, checks, panic/error paths, task/runtime services, where defined | Runtime specifications |
| Control flow | Branching and exits | Terminators + CYR-DOC-0091 |

No operation family in this table authorizes a particular opcode spelling or semantic rule that is still Open in its owning specification.

## 11. Effects and observable behavior

An IR operation must expose enough effect information for the verifier and optimizer to avoid transformations that change observable program behavior.

At minimum, future effect classification must distinguish, where applicable:
- pure computation;
- memory read;
- memory write;
- allocation/deallocation;
- ownership or lifetime-affecting operation;
- call with declared or unknown effects;
- synchronization/atomic/volatile interaction;
- runtime interaction;
- control transfer or divergence.

The exact effect lattice, memory token model, effect inference, and ordering rules are Open and belong to CYR-DOC-0090, CYR-DOC-0092, and CYR-DOC-0093.

**Safety invariant:** absence of an effect annotation must not be interpreted as proof that an operation is pure. Unknown effects must be treated conservatively until the effect contract defines otherwise.

The optimizer may reorder, eliminate, duplicate, or speculate operations only when the relevant semantic and effect contracts prove the transformation legal.

## 12. Types, calls, ownership, and memory boundaries

### 12.1 Types

Every typed SSA result, block argument, and typed operand must reference a valid IR type entity. The type registry, IR type entity/reference model, type equivalence, aggregate layout and target data layout belong to CYR-DOC-0094. The source-to-logical-IR mapping relation and semantic-preservation obligations belong to CYR-DOC-0088. The stable LogicalIRTypeId accepted by D11 must not be conflated with this document's context/module-scoped Type ID handle; their exact resolution/reference relationship remains Open under TYPE-001/002.

This document does not define whether source types map one-to-one to IR types.

### 12.2 Calls

Call operations must preserve the already selected callee and semantic argument/return relationships. Physical argument classification, hidden parameters, return-value lowering, and ABI rules belong to CYR-DOC-0095.

A call must not silently redo overload or trait resolution. Indirect call target validation and dynamic dispatch representation remain coordinated with type/trait and ABI specifications.

### 12.3 Ownership and Drop

An SSA use is not itself a Move, Copy, or Borrow. Those semantic operations must be represented explicitly or by validated metadata/operations whose meaning is defined by the ownership and lowering contracts.

IR transformations must preserve the ownership and Drop obligations established by the frontend. The invariant **Drop Exactly Once** from the surviving integration audit remains a required cross-stage property; its concrete cleanup representation is Open.

CYR-DOC-0083 remains the authority for Place and borrow-checking semantics. CYR-DOC-0088 defines how those facts are preserved across lowering.

### 12.4 Memory and pointers

This document does not define addresses, pointer provenance, aliasing, alignment, address spaces, atomics, or volatile semantics. A pointer-like SSA value must not be assumed to have unrestricted dereference or aliasing permissions.

Those semantics belong to CYR-DOC-0090 and CYR-DOC-0093.

## 13. Source provenance and metadata

IR entities that participate in diagnostics, debugging, ownership validation, or semantic conformance must retain source provenance or an explicit synthetic-origin record.

Provenance may be one-to-many or many-to-one across transformations. A generated operation must not be presented as a direct source construct when it is synthetic.

Metadata must have an identified owner and validity scope. The presence of metadata does not transfer semantic authority to the IR container or optimizer.

At minimum, the IR must be able to associate relevant entities with:
- source origin/provenance;
- type identity;
- CFG/block identity;
- canonical Place or ownership-fact references where required;
- call/ABI metadata where required;
- analysis validity/version metadata where required.

The exact metadata schema, serialization, debug mapping, and retention policy are Open.

## 14. Structural verifier requirements

A future core IR verifier must reject at least:

1. Duplicate or invalid entity IDs within a required identity domain.
2. A value with zero or multiple definitions where exactly one is required.
3. An operand use that references an undefined or out-of-scope value.
4. A use that violates the applicable dominance rule.
5. A block without exactly one final terminator.
6. An instruction after a terminator.
7. A successor that references a missing or out-of-scope block.
8. A block edge with missing, extra, or type-incompatible arguments.
9. A return incompatible with the function result type.
10. A typed operand/result referencing an invalid or unresolved IR type.
11. Invalid instruction/terminator operand arity or result shape.
12. Metadata references to missing entities or incompatible identity domains.
13. Invalid or missing provenance where required by the diagnostic contract.
14. A target-specific or LLVM-only semantic assumption in backend-independent IR.
15. An ownership/Drop metadata inconsistency detectable under the applicable verifier contract.

This list is a minimum structural contract. Memory, alias, ABI, dominance, and ownership-specific verifiers may impose additional checks under their own specifications.

A verifier failure must prevent the affected IR unit from being marked successfully verified. Recovery behavior and diagnostic codes are owned by compiler diagnostics and validation infrastructure.

## 15. Conformance requirements

A future implementation must provide at least:

| Test group | Required assertion |
|---|---|
| Identity domains | Module/function/block/value/instruction identities are unique within their defined scope and not conflated. |
| SSA single definition | Each SSA value has exactly one valid definition. |
| Use-def integrity | Every operand use resolves to a valid definition. |
| Dominance | Uses satisfy the CFG dominance contract. |
| Block arguments | Every incoming edge supplies a correctly typed argument list. |
| Terminators | Every block has exactly one terminator and no instruction follows it. |
| CFG references | Successor blocks and return edges are valid. |
| Type references | Every typed entity references a valid IR type. |
| Operation shape | Operand/result counts and types match the operation definition. |
| Effect conservatism | Unknown-effect operations are not incorrectly treated as pure. |
| Provenance | Diagnostic-relevant IR entities retain source or synthetic provenance. |
| Lowering compatibility | CYR-DOC-0088 lowering outputs satisfy the core structural verifier. |
| Ownership preservation | Move/Copy/Borrow/Drop facts are not inferred from SSA identity alone and remain consistent with CYR-DOC-0083. |
| Backend independence | Core IR contains no target-specific register or LLVM-only semantic requirements. |
| Transformation validity | Rewriting a definition, edge, or block updates all affected uses, arguments, and metadata. |

These are future conformance requirements, not evidence that an implementation or tests currently exist.

## 16. Cross-specification review

### 16.1 Evidence reviewed

- Master archive registry summary for CYR-DOC-0089: SSA values, block arguments, instruction/terminator model, arithmetic, memory, aggregate, call, ownership, and runtime operations.
- Master archive §36: Core Semantics Integration Audit, including frontend/IR invariants, CFG/divergence, ownership/Drop, source provenance, and AST → IR integration test categories.
- Master archive §38: architecture audit identifying the Typed AST → Cyrastra IR boundary and verifier as unresolved cross-component work.
- CYR-DOC-0083 v0.2: Place, ownership facts, borrow, initialization, Drop obligations, and verifier boundary.
- CYR-DOC-0084 v0.2: Typed AST/Frontend IR identity, provenance, type metadata, and ownership-fact handoff.
- CYR-DOC-0088 v0.2: lowering preconditions, semantic preservation, CFG, ownership, Drop, source provenance, and verifier obligations.

### 16.2 Findings

| ID | Finding | Disposition |
|---|---|---|
| IR-CF-01 | SSA value identity vs source Place identity | Consistent: SSA values, Places, and addresses are distinct; exact cross-reference representation Open. |
| IR-CF-02 | Block arguments and CFG | Consistent with lowering's explicit control-flow preservation requirement; exact CFG contract deferred to CYR-DOC-0091. |
| IR-CF-03 | Ownership and Drop | Consistent at authority level: IR carries/encodes facts, while CYR-DOC-0083 and source ownership analyses own semantics. |
| IR-CF-04 | Type totality and typed values | Consistent with CYR-DOC-0084 and CYR-DOC-0088; concrete mapping relation owned by CYR-DOC-0088; IR type entities/references owned by CYR-DOC-0094 and consumed here. |
| IR-CF-05 | Effects and evaluation order | Consistent with lowering's preservation invariant; formal effect model remains Open. |
| IR-CF-06 | Calls and ABI | Consistent with lowering boundary; physical call representation deferred to CYR-DOC-0095. |
| IR-CF-07 | Backend independence | Consistent with Cyrastra's backend-independent IR architecture; concrete LLVM mapping deferred to backend specifications. |
| IR-CF-08 | Provenance | Consistent with CYR-DOC-0084 and CYR-DOC-0088; exact metadata encoding remains Open. |

**Review result:** no direct contradiction was identified in the available material. This is provisional consistency, not a full compatibility proof: the original v0.1 and several receiving IR specifications are unavailable, and the concrete IR semantics remain to be formalized.

### 16.3 Unresolved gaps

- Exact textual/binary IR representation and serialization.
- Exact operation/opcode inventory and per-op semantics.
- Region model and nested control-flow representation.
- Formal CFG, dominance, and exceptional control-flow contract.
- Effect system and memory ordering model.
- Memory/pointer/provenance semantics.
- IR type identity, layout, and source-type mapping.
- ABI/call/return representation.
- Ownership and Drop operation encoding and verifier integration.
- Analysis metadata preservation and invalidation under optimization.

## 17. Open decisions

| ID | Priority | Decision |
|---|---|---|
| IR-001 | P0 | Define the concrete IR module/function/region/block containment model. |
| IR-002 | P0 | Define the exact SSA value identity and definition model, including multi-result operations. |
| IR-003 | P0 | Define block argument syntax/encoding and edge-to-argument mapping. |
| IR-004 | P0 | Define the complete terminator inventory, including exceptional/unwind behavior if supported. |
| IR-005 | P0 | Define the core instruction inventory and per-operation operand/result/type rules. |
| IR-006 | P0 | Define the effect classification/lattice and how unknown effects are represented. |
| IR-007 | P0 | Define the relationship between SSA values, source Places, addresses, and memory objects. |
| IR-008 | P0 | Define ownership/Move/Copy/Borrow/Drop operation representation and verifier contract. |
| IR-009 | P0 | Define the core IR verifier's phase boundaries and extensibility for memory/CFG/type/ABI checks. |
| IR-010 | P1 | Define Region semantics and whether nested regions are required in the initial IR. |
| IR-011 | P1 | Define constant representation, interning, and exact numeric literal semantics. |
| IR-012 | P1 | Define source provenance and semantic metadata encoding/retention. |
| IR-013 | P1 | Define call operation shape and indirect-call representation with CYR-DOC-0095. |
| IR-014 | P1 | Define runtime operation families and their effect/exception contracts. |
| IR-015 | P1 | Define IR textual form, parser, printer, and stable serialization policy. |
| IR-016 | P1 | Define multi-result operations and aggregate extraction/insertion semantics. |
| IR-017 | P1 | Define exceptional control-flow and panic/unwind representation. |
| IR-018 | P1 | Define compatibility/versioning rules between IR producers, verifiers, optimizers, and backends. |

## 18. Required follow-up

1. **CYR-DOC-0090 v0.2** now drafts memory objects, addresses, pointer provenance, and memory operations; reconcile atomic/volatile authority with source memory/concurrency specifications.
2. **CYR-DOC-0091 v0.2** now drafts CFG, dominance, reachability, post-dominance, loops, and control dependence; close terminator/edge schema decisions.
3. **CYR-DOC-0094 v0.2** now drafts IR types and layout; reconcile source-to-IR mapping and target-aware validation.
4. **CYR-DOC-0095 v0.2** now drafts call/return ABI and parameter/result classification; validate against concrete target ABI profiles.
5. **CYR-DOC-0092 v0.2** now drafts optimization pass contracts and analysis preservation/invalidation; reconcile shared analysis interfaces.
6. **CYR-DOC-0088** remains the lowering contract; it must not be treated as an opcode or memory-semantics specification.
7. **CYR-DOC-0083** remains the single authority for Place and borrow-checking semantics.

## 19. Changelog and recovery record

### v0.2 — 2026-12-19

- Created as a new edition after the owner-declared loss of v0.1.
- Authored from the surviving registry summary for entry 89 and master archive integration material (§§36 and 38).
- Defined proposed IR module/function/block, SSA value, block argument, instruction, terminator, and effect boundaries.
- Added operation-family taxonomy without freezing opcode names or unresolved semantics.
- Added structural verifier and future conformance requirements.
- Cross-checked at contract level with CYR-DOC-0083, CYR-DOC-0084, and CYR-DOC-0088 v0.2.
- No direct contradiction found in available material; compatibility remains provisional.
- Lifecycle remains Draft / Proposed. No implementation or test completion is claimed.


## 22. D11 LogicalIRTypeId and IR Type ID handle boundary — 2026-12-25

The accepted D11 LogicalIRTypeId is a stable semantic/catalog identity, independent of CompilationSnapshotId. The Type ID in this specification is an identity handle for an IR type entity scoped to a documented IR module or compilation identity domain. They must not be treated as interchangeable.

Every typed SSA value, block argument and typed operand ultimately references a valid IR type entity under CYR-DOC-0094. That entity must preserve/resolve the exact LogicalIRTypeId established by the source-to-logical-IR mapping under CYR-DOC-0088. The exact handle schema, mapping/reference field, scope, table ownership, allocation and persistence remain Open under TYPE-001/002. Until closed, no implementation may guess that a stable LogicalIRTypeId can be used directly as a context-scoped Type ID or vice versa.

This clarification also reconciles the stale v0.2 statement assigning source-to-IR mapping to CYR-DOC-0094. Mapping relation ownership is CYR-DOC-0088; logical IR type entities and references are CYR-DOC-0094; this document consumes valid IR type references.

- **0.3 — 2026-12-25:** Reconciles mapping ownership with CYR-DEC-TYPE-MAP-001 and distinguishes D11 LogicalIRTypeId from the context/module-scoped IR Type ID handle. TYPE-001/002 remain Open; no concrete handle schema or implementation is selected.


## 23. ICP-1 module-local TypeId entity resolution — 2026-12-25

CYR-DEC-P1-01-IR-TYPE-ENTITY-001 accepts the bounded ICP-1 relationship between stable LogicalIRTypeId and the context/module-scoped TypeId handle:

- each live IRModule owns its own type entity table and TypeId namespace;
- TypeId is an opaque handle valid only within its owning live IRModule;
- the table is keyed by the full LogicalIRTypeId tuple and contains at most one immutable entity per logical identity;
- each ICP-1 entity descriptor carries the exact D11 LogicalIRTypeId and the matching SignedInteger{bit_width=64} kind/parameter descriptor;
- typed SSA values, block arguments and operands reference the module-local TypeId, not the stable LogicalIRTypeId directly;
- mapping result and module-local TypeId remain separate: 0088 maps source identity to logical identity; 0094 resolves logical identity to an entity handle.

Handle encoding, allocation, IRModule stable identity, serialization, table storage, reclamation and future type families remain Open. Foreign/destroyed-module handles must be rejected.

- **0.4 — 2026-12-25:** Records the bounded ICP-1 module-local TypeId decision and the separate stable LogicalIRTypeId resolution step.
