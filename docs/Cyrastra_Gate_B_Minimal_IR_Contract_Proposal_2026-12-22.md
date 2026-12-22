# Gate B — Minimal IR Contract Proposal

**Date:** 2026-12-22  
**Status:** Draft / Proposed — engineering proposal, not normative  
**Branch:** `develop`  
**Scope:** Candidate P1-01 compile-to-object slice from one source unit to Windows x86-64 COFF object.

## 1. Purpose and authority

This proposal identifies the smallest backend-independent Cyrastra IR contract that could receive the candidate Gate A subset after Gate A is approved.

Reviewed authorities:

- CYR-DOC-0089 v0.2 — IR module/function/block/value/instruction/terminator and structural verifier boundaries.
- CYR-DOC-0094 v0.2 — Type ID, type well-formedness, logical type versus layout and ABI classification.
- CYR-DOC-0095 v0.2 — logical function signature and call-site contract, separate from physical ABI lowering.
- CYR-DOC-0096 v0.2 — verified IR as backend input and target-specific code-generation boundary.
- CYR-DOC-0088 v0.2 — lowering preconditions, semantic preservation and verifier obligations.
- CYR-DOC-0084 v0.2 — symbol identity, typed frontend facts and source provenance.

All reviewed specifications are Draft / Proposed. Several originals (including the original v0.1 of 0089, 0094 and 0095) are owner-declared Lost. This proposal is a new bounded engineering proposal, not a reconstruction and not an approval of source semantics.

## 2. Candidate minimum IR shape

For the proposed one-function-body form, the receiving IR needs only these conceptual entities:

| Entity | Minimum role | Current authority | What remains Open |
|---|---|---|---|
| Compilation unit / module | Owns function definitions and module-scoped identities. | 0089 §4–5 | Exact containment, module identity, serialization. |
| Function entity | Owns one logical signature and one entry block for the candidate slice. | 0089, 0095 §5 | Exact record schema, function/signature identity. |
| Logical signature | Ordered parameter Type references plus result Type reference. | 0095 §5 | Exact encoding, no-result policy, calling-convention identity. |
| Basic block | Holds ordered non-terminator operations and exactly one terminator. | 0089 §9 | Concrete block/region encoding. |
| SSA value | Represents a typed value defined once by a parameter position or operation result. | 0089 §6 | Exact identity and parameter-definition encoding. |
| Direct callee reference | Identifies the already-resolved function entity, not a spelling to look up again. | 0084 §8, 0089 §12.2, 0095 §6 | Cross-module identity; exact reference representation. |
| Call operation | Ordered operands, selected callee, logical result type/result value, conservative effect contract. | 0089 §8/12.2, 0095 §6 | Opcode/schema, effects, argument mapping. |
| Return terminator | Exits the function and validates returned value against logical result type. | 0089 §9, 0095 §5 | Exact return opcode/schema and no-result behavior. |
| Provenance reference | Associates user-observable entities with source origin or explicit synthetic origin. | 0084 §6, 0089 §13, 0088 §9 | Span encoding, retention, identity. |

This table defines required concepts only. It does not define serialized fields, numeric IDs, textual syntax, opcode names, or an ABI-lowered signature.

## 3. Candidate positive subset mapping

Subject to Gate A approval, the initial subset can map as follows:

1. One source compilation unit maps to one IR module.
2. Each accepted source function maps to one IR function with a logical signature.
3. Each parameter becomes a typed SSA parameter value associated with its ordered logical signature position.
4. A parameter reference in the body reuses that parameter's SSA value; it does not create a load or storage Place.
5. A direct call references the resolved callee function identity and supplies operands in the source-defined order.
6. A call result, when the logical result is non-empty, defines one SSA value with the callee's logical result Type.
7. The function's single return terminator returns the selected existing parameter or call-result SSA value.
8. The initial function body uses one basic block. No block arguments are needed while there are no CFG edges between blocks.
9. The function/block still satisfies the core terminator invariant: exactly one final terminator, with no operation after it.

This is an abstract mapping, not a concrete IR grammar. The exact source grammar, source type set, call evaluation rules and result rules remain Gate A decisions.

## 4. Operations and control flow: permitted versus excluded

| Concept | Candidate status | Reason / dependency |
|---|---|---|
| Function declaration/signature | Required | Function and logical signature are core IR entities. |
| Parameter SSA values | Required | Needed to represent typed inputs without introducing local storage. |
| Direct call | Required | Needed for the proposed call subset; must preserve resolved callee and logical argument/result relationships. |
| Return terminator | Required | Every well-formed block has one terminator. |
| Generic constant operation | Not required | Gate A proposal excludes literals and constant expressions. |
| Arithmetic/comparison/boolean operations | Excluded | Not required by the proposed parameter/call/return slice; semantics not approved. |
| Local allocation/load/store | Excluded | Proposed slice has no local variables or address-taking. |
| Branch/switch/loop terminators | Excluded from the initial positive subset | One straight-line block; full CFG contract remains relevant to future extensions. |
| Block arguments | Not instantiated by the one-block slice | Keep the core model extensible; do not invent an alternative merge model. |
| Indirect calls/function values | Excluded | Direct calls only; no callable-value source feature approved. |
| Global data/pointers/FFI/runtime operations | Excluded | Outside the bounded source subset and dependent contracts. |
| Ownership/Move/Borrow/Drop operations | Conditional | Must be absent only if the approved source type/construct inventory proves no such facts or obligations can arise. |

Do not create a named opcode inventory from this table. The owning specification 0089 must define operation and terminator names and per-operation rules.

## 5. Type references and the type-system boundary

Every typed parameter, SSA value, call operand/result and function signature position must reference a valid IR Type entity, as required by 0089 and 0094.

For the bounded implementation, the type layer must provide at least:
- valid Type references in one documented identity domain;
- a well-formed logical function signature;
- a defined compatibility/equality check for the exact admitted types;
- validation that call operands match the selected callee's logical parameter types;
- validation that the returned SSA value matches the enclosing function result type.

**Not approved here:** any concrete primitive inventory, type spelling, integer width/signedness, source-to-IR mapping, type interning policy, layout, or ABI classification. Those decisions remain in Gate A and CYR-DOC-0094/0095.

Do not infer that a source type maps one-to-one to an LLVM type. The type mapping must be explicit and owned.

## 6. Logical calls before physical ABI lowering

The initial Cyrastra IR should represent a logical call, not pre-encode Microsoft x64 registers, stack offsets, shadow space, hidden parameters, or LLVM calling-convention details.

The minimum logical call contract is:
- selected direct callee identity;
- ordered logical argument values;
- argument count/type compatibility with the callee signature;
- logical result type and optional result SSA definition;
- explicit call effect classification or a conservative unknown-effect state;
- source provenance.

The target ABI lowering stage then derives physical parameter/result classification from the logical signature, Type/Layout facts and the selected Windows target ABI profile.

A call with no defined effect classification must not be assumed pure. Until the effect contract says otherwise, treat calls conservatively and preserve their order. The exact effect model is still Open in 0089/0090/0092.

The Windows x86-64 target ADR selects a platform/ABI family and COFF object target; it does not settle every logical-to-physical call rule. Existing five- and six-argument LLVM IR fixtures test backend ABI mechanics only and do not define Cyrastra source call semantics.

## 7. Minimum verifier obligations

A future verifier for the bounded subset must check at least:

### Module and function structure
- Module/function identities are valid and unique within their documented scope.
- Each function has a well-formed logical signature and a valid entry block.
- Every referenced function/type entity exists in the same allowed identity domain.
- No unsupported target-specific or LLVM-only semantics are embedded in backend-independent IR.

### SSA values and operations
- Every SSA value has exactly one valid definition.
- Every operand refers to a defined value in the valid scope.
- Every typed value/operand/result references a valid Type.
- Each parameter value corresponds to exactly one logical signature parameter position.
- Every direct call references the selected callee entity, not an unresolved name.
- Call operand count and types are compatible with the callee's logical signature.
- Call result shape and type match the callee's logical result contract.
- No unsupported operation family is present in the bounded subset.

### Block and return
- The function has the required entry block.
- Every block has exactly one final terminator.
- No operation follows the terminator.
- The return operand, if present, is valid and compatible with the function result type.
- The one-block restriction is enforced for this initial profile; no hidden branch or successor edge is accepted.

### Provenance and semantic facts
- Diagnostic-relevant entities have valid source provenance or an explicit synthetic-origin record.
- Any ownership/Drop metadata required by the admitted type set is present and consistent.
- Unknown call effects are not treated as purity.
- The IR unit is not marked verified if any required fact is missing, stale or contradictory.

This is a proposed subset of the broader verifier obligations in 0089 and 0088. It does not replace dedicated type, CFG, ownership, memory or ABI validators.

## 8. Proposed verifier phase boundary

A future implementation may use fused passes, but should expose these logical validation outcomes:

1. **Structural validity:** entity references, containment, IDs, SSA definitions/uses, block termination.
2. **Type validity:** all Type references resolve; signatures, operands, call results and returns are compatible.
3. **Semantic/lowering validity:** resolved callee identity, provenance, effect conservatism and any applicable ownership facts are valid.
4. **Target/ABI validity:** separately validate the logical-to-physical call plan against the selected target ABI and Smart Passing contract before backend emission.

The exact phase split and diagnostic ownership remain Open. Structural validity alone must not be presented as complete semantic or ABI validation.

## 9. Decisions that can be prepared now versus blocked

| Decision | Can be prepared from current drafts? | Required closure |
|---|---|---|
| One module/function/block containment concept | Yes, as a bounded proposal | Approve exact containment and identity model under IR-001. |
| One entry block and one return terminator for the subset | Yes, conditionally on Gate A | Approve terminator inventory and exact return contract under IR-004. |
| SSA parameter values and single-definition rule | Core invariant exists | Define parameter-value encoding and SSA identity under IR-002. |
| Direct callee reference, not textual re-lookup | Yes | Close call operation shape and symbol identity under IR-013 / ABI-006. |
| Typed call operands/results | Required by drafts | Close Type IDs/equality and source mapping under TYPE-001/003/005/022. |
| Exact scalar Type IDs | No | Gate A GA-05 plus TYPE-003/005 and source type authority. |
| Call effects | No | Close IR-006 and reconcile memory/effect owners. |
| Physical parameter/return placement | No | Concrete target ABI profile, ABI-007/008/024, Smart Passing interface. |
| Textual IR grammar/serialization | No | IR-015 and compatibility/versioning IR-018. |
| Ownership omission | No | Gate A exact type inventory plus 0083/0088 proof that no ownership/Drop obligations arise. |
| Full CFG/block-argument schema | No | CYR-DOC-0091 and IR-003/004; initial subset may not instantiate edges. |

## 10. Gate B exit criteria

Gate B is not complete until:

1. Gate A has approved the exact source subset and scalar type inventory.
2. IR-001/002/004/005/006/009/013 are resolved sufficiently for the subset.
3. TYPE-001/003/005/022 are resolved sufficiently to create and compare the admitted types and logical signatures.
4. ABI-001/006/024 and the selected target ABI profile define the logical-call to physical-call handoff.
5. The function, parameter, direct-call, result and return contracts are written as a stable IR schema or equivalent API contract.
6. The verifier's positive/negative rules and independent conformance fixtures are specified.
7. The contract is approved by the project owner; Draft / Proposed documents are not silently promoted.

## 11. Implementation status

No Cyrastra IR module representation, Type registry, SSA value implementation, call operation, return terminator, verifier, or source-to-IR lowering has been implemented by this proposal.

The existing LLVM IR → Windows AMD64 COFF harness remains hand-authored backend conformance evidence. It does not test the proposed Cyrastra IR contract or an end-to-end compiler.

## 12. Changelog

- **2026-12-22:** Initial Gate B minimal IR contract proposal. Abstract entities and verifier obligations only; no opcode names, serialized schema, scalar type inventory, or ABI physical layout approved.

## 13. Reconciliation addendum — CFG, Place and Smart Passing

A follow-up dependency review is recorded in `Cyrastra_Gate_B_CFG_Place_Smart_Passing_Reconciliation_2026-12-22.md`. The following clarifications apply to this proposal:

- A parameter SSA value and a source semantic Place are different identity domains. Every ownership/initialization/lifetime fact required by the approved source subset must be mapped into IR or explicitly proven not applicable; SSA identity is not a substitute for Place identity.
- The one-block function is a restricted profile over the general CFG model, not a redefinition of it. Inter-block dominance, block arguments, loops and dominance frontiers are not instantiated in this profile, but same-block SSA definition/use order and terminator validity remain mandatory.
- A one-block shape does not itself prove the absence of source divergence, non-returning calls, exceptional exits, cleanup or Drop obligations. Gate A and call-effect contracts must settle those cases.
- Ownership, borrow, initialization and Drop metadata may be omitted only after the approved source type/construct inventory proves the corresponding facts are not applicable. “Scalar” alone is not sufficient proof.
- Physical ABI classification is required for calls. A Physical Passing Plan is required only if the approved pipeline routes the call boundary through Smart Passing; whether a default scalar strategy requires an explicit plan remains Open under SP-010/SP-013/SP-014.
- No CFG analysis, Place/borrow checker, ownership verifier, Smart Passing package/API, PPP validator or Cyrastra IR implementation is claimed.


## 14. Closure dependency register — 2026-12-22

The consolidated dependency register is `docs/Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md`. It maps the Open decisions in CYR-DOC-0089/0094/0095/0091/0083/0074 to the bounded P1-01 slice, distinguishes hard prerequisites from feature-dependent deferrals, and records the Gate A dependencies. It does not close any specification decision or replace the owning decision tables. In particular, exact source types remain Gate A-blocked; CFG dominance algorithms and block arguments can be deferred for a one-block profile, while termination/divergence rules cannot; Place/ownership omission needs an explicit proof; ABI classification is required for physical calls, while PPP applicability remains conditional. Gate B remains Open.


## 15. Minimal structural contract proposal — 2026-12-22

Added `Cyrastra_Gate_B_Minimal_Structural_IR_Contract_Proposal_2026-12-22.md` for IR-001/002/004/005/009. It proposes a bounded Module → Function → one Region → one Block profile, parameter and direct-call-result SSA definitions, same-block use ordering, a normal-return positive profile with explicit unresolved divergence/exception/cleanup gating, a direct-call-only operation inventory, and four logical verifier outcomes (structural, type, semantic-preservation, target/ABI). No opcode spelling, serialized schema, source type, effect lattice or ABI layout is approved. Gate A remains a hard prerequisite and Gate B remains Open.


## 14. Conditional Int64 type-profile follow-up — 2026-12-22

See `Cyrastra_Gate_B_Int64_IR_Type_Profile_Proposal_2026-12-22.md` for the candidate logical type needed if Gate A approves the bounded Int64 source contract. The candidate is a signed 64-bit logical IR primitive with source identity kept separate from IR Type ID, LLVM `i64`, and ABI classification. It does not settle the Type entity schema, ID scope, opcode schema, layout or ABI lowering. Gate B remains Open.
