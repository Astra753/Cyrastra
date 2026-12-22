# Gate B — Minimal Structural IR Contract Proposal

**Date:** 2026-12-22  
**Status:** Draft / Proposed — bounded structural proposal, not normative  
**Branch:** `develop`  
**Scope:** Structural profile for one module, ordinary functions, one region and one basic block per function, typed parameter values, direct calls, and normal returns.

## 1. Purpose and decision boundary

This document narrows the structural portion of Gate B to the decisions that can be prepared without inventing source-language semantics:

- IR-001 — module/function/region/block containment;
- IR-002 — SSA identity and definition model;
- IR-004 — terminator contract for the bounded profile;
- IR-005 — operation inventory and shape rules for the bounded profile;
- IR-009 — verifier phase boundaries.

It supplements, but does not replace:
- `Cyrastra_Gate_B_Minimal_IR_Contract_Proposal_2026-12-22.md`;
- `Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md`;
- CYR-DOC-0089, 0091, 0094, 0095 and 0088.

All owning specifications remain Draft / Proposed. This document proposes no accepted language rule, opcode spelling, serialized field schema, numeric ID format, primitive type inventory, effect lattice, or physical ABI layout.

## 2. Bounded containment profile (IR-001)

### 2.1 Proposed containment

For the initial profile, use the existing general containment vocabulary with exactly one region and one block per function:

`IR Module → Function → Region → Basic Block → Instruction(s) + Terminator`

- A module owns its function entities and the identity domains used by this profile.
- A function owns one logical signature and exactly one region.
- The region owns exactly one entry block.
- The block contains an ordered sequence of zero or more non-terminator instructions followed by exactly one terminator.
- No nested region, successor edge, block argument, global entity, or multi-block construct is instantiated by this profile.

Retaining the Region layer avoids making the initial representation incompatible with the general model in CYR-DOC-0089. It does not settle nested-region semantics.

### 2.2 Identity scope

Use distinct identity domains for at least Module, Function, Region, Block, Value, Instruction and Type. IDs must not be conflated across entity kinds. The concrete representation and allocator are intentionally unspecified.

For this bounded profile:
- module-owned entity references must resolve within the documented module identity domain;
- a direct callee reference must resolve to a valid Function entity in an allowed module scope;
- Type references must resolve in the Type identity domain defined by CYR-DOC-0094;
- source provenance references must resolve through the frontend/provenance contract, not be treated as ordinary entity IDs.

Whether calls may cross module boundaries is not settled here. The first implementation profile may require same-module direct callees until ABI and symbol identity contracts explicitly support otherwise.

### 2.3 Cardinality and structural invariants

A valid function in this profile has:
- exactly one logical signature;
- exactly one region;
- exactly one entry block in that region;
- exactly one final terminator in that block;
- no other blocks or regions.

An empty instruction sequence is valid if the terminator itself satisfies the function result contract. Whether a source function with no body or an external declaration can enter this profile is a separate Gate A / declaration-kind decision; do not silently model declarations as empty bodies.

## 3. SSA identity and definition model (IR-002)

### 3.1 Definition classes

The bounded profile has only two possible SSA definition origins:
1. a logical function parameter position, represented as a parameter value definition at function entry;
2. the single result of a direct-call instruction.

Block arguments are not instantiated because this profile has no CFG edges between blocks. Constants and other value-producing operations are also excluded.

### 3.2 Single-definition rule

Each Value identity has exactly one definition. A parameter position defines exactly one parameter Value. A call that has a logical result defines exactly one result Value. A call with no logical result defines no result Value.

A Value cannot be redefined. Every operand use must resolve to a definition in the same function and be valid at that use. In the one-block profile, the required order is:
- parameter definitions are available at block entry;
- call result definitions become available after their defining call;
- an instruction may use only parameter values and earlier call results;
- the terminator may use only values defined before it.

This is the bounded same-block form of the broader SSA/dominance rule. It does not redefine general dominance semantics in CYR-DOC-0091.

### 3.3 Parameter correspondence

The ordered parameter Value list must have the same cardinality and order as the logical function signature's parameter list. Each parameter Value's Type must match the corresponding signature Type under the equality/compatibility relation owned by CYR-DOC-0094.

No implicit parameter load, storage Place, address, copy, move, or borrow is introduced by this correspondence. If the approved source semantics require any such fact, the Place/ownership boundary must be represented separately under CYR-DOC-0083 and CYR-DOC-0088.

### 3.4 Call-result correspondence

A direct-call result Value exists if and only if the logical callee signature has a result in the admitted profile. Its Type must match the callee's logical result Type. A no-result call must not manufacture a dummy Value.

The exact no-result representation and whether no-result functions are admitted remain subject to Gate A and ABI-001/002.

## 4. Terminator contract (IR-004)

### 4.1 Positive profile

The positive profile needs one normal function-return terminator. It ends the only block and has:
- no successor blocks;
- either one returned Value compatible with the function result Type, or no returned Value if the approved logical signature is no-result.

No other terminator family is required for the positive profile if Gate A proves that admitted function bodies and calls cannot express divergence, exceptional exits, cleanup edges, or other non-normal termination.

### 4.2 Divergence and exceptional behavior are not silently erased

The one-block shape does not establish that every call returns normally. Before this profile can be frozen, Gate A and the call-effect contract must classify whether the admitted source subset can contain:
- a call that never returns;
- a panic/abort or exceptional exit;
- cleanup or Drop obligations on exit;
- cancellation or other non-local termination.

If any such behavior is expressible, one of the following must be explicitly specified before lowering:
1. represent the behavior with a defined terminator/control-flow form; or
2. prove it is excluded from the admitted source subset and reject it during frontend validation.

The IR must not append a normal return after a call that is semantically guaranteed not to return. Nor may an unreachable terminator be used as a placeholder for unspecified behavior.

### 4.3 General CFG compatibility

This profile instantiates no branch, switch, loop, successor edge, or block argument. The general IR must remain extensible to those features. This proposal does not close CFG-001…CFG-021 or IR-003.

## 5. Minimal operation inventory (IR-005)

### 5.1 Operations instantiated

Only one non-terminating operation family is required by the proposed source subset:

**Direct call**
- identifies an already-resolved callee Function;
- carries ordered logical argument Values;
- defines zero or one result Value according to the logical signature;
- references the relevant logical signature and Type entities;
- carries required provenance and effect information;
- does not encode physical registers, stack offsets, shadow space, hidden parameters, or LLVM-specific calling-convention details.

The exact operation kind name, record layout, attributes and call-effect encoding remain Open.

### 5.2 Terminator instantiated

Only normal return is required by the positive profile. It is a terminator, not an ordinary instruction. Its exact opcode name and serialization remain Open.

### 5.3 Excluded operations

No constant, arithmetic, comparison, cast, allocation, load, store, address, aggregate, pointer, ownership, runtime, indirect-call, branch or switch operation is admitted by this bounded profile.

This exclusion is a profile restriction, not a deletion of those families from Cyrastra IR. If Gate A admits a source construct that requires one of them, this contract must be revised before implementation.

### 5.4 Operation shape validation

For every direct call, a verifier must establish:
- the callee reference resolves to a valid Function;
- the call is direct, not an unresolved name or indirect callable value;
- argument count equals the logical parameter count;
- each argument Type is compatible with the corresponding parameter Type;
- result presence and Type match the logical callee result;
- all operands are defined and valid at the call position;
- the call's effect state is explicit and conservative.

The last item depends on IR-006 and the memory/effect specifications. Missing effect information must not be interpreted as purity.

## 6. Verifier phase boundary (IR-009)

The verifier may be implemented as one or more passes, but the result must distinguish the following logical outcomes.

### Phase S — structural validity

Checks:
- containment and cardinality;
- identity uniqueness and reference resolution;
- function/region/block ownership;
- exactly one final terminator;
- no instruction after terminator;
- allowed operation/terminator families for this profile;
- SSA single-definition and same-block use-before-definition;
- direct callee entity reference integrity.

### Phase T — type and signature validity

Checks:
- Type references resolve;
- parameter Value count/order/types match the logical signature;
- direct-call argument count/types match the callee signature;
- call result presence/type matches the callee result;
- return operand presence/type matches the enclosing function result.

This phase depends on TYPE-001/003/005/006/022 and ABI-001/002. It must not choose primitive types or define source type conversions.

### Phase M — semantic preservation validity

Checks:
- source provenance exists where required;
- call effects are explicit and unknown effects remain conservative;
- ownership/Place/Drop facts required by the admitted source subset are preserved;
- no semantic fact is marked valid when its evidence is missing, stale or contradictory.

This phase depends on IR-006/007/008/012, CYR-DOC-0083 and CYR-DOC-0088. If Gate A proves a fact family inapplicable, the contract must record that exclusion rather than fabricate metadata.

### Phase A — target and ABI validity

Checks:
- logical signatures and calls have a valid target ABI classification before physical call emission;
- ABI profile identity matches the selected target;
- any selected Smart Passing/PPP contract has been validated.

This phase is distinct from backend-independent structural validity. A structurally and logically valid IR module must not be described as ABI-validated until Phase A succeeds.

### Verification result

An IR unit is not marked fully verified if any mandatory phase for its intended use has failed or has not run. The API shape and diagnostic taxonomy are not defined here.

## 7. Negative conformance cases

A future test suite for this profile must reject at least:

1. Function with no region or more than one region.
2. Region with no entry block or more than one block.
3. Block with no terminator or multiple terminators.
4. Any instruction after the terminator.
5. Unsupported operation or terminator family.
6. Duplicate entity identity in a required identity domain.
7. Parameter Value count/order/type mismatch.
8. SSA Value with multiple definitions.
9. Use of an undefined Value or a call result before its definition.
10. Callee reference that is missing, invalid, or not a Function.
11. Direct call with incorrect argument count or incompatible argument Type.
12. Call result presence or Type inconsistent with the callee signature.
13. Return operand presence or Type inconsistent with the enclosing signature.
14. Missing required provenance.
15. Missing/unknown call effect incorrectly accepted as proof of purity.
16. Required Place/ownership/Drop facts omitted without an approved non-applicability proof.
17. IR marked fully verified when a required type, semantic or ABI phase has not completed.

These are proposed conformance categories. No executable verifier or fixtures are claimed to exist.

## 8. Open decisions and prerequisites

| Owning decision | What this proposal can narrow | What remains blocking |
|---|---|---|
| IR-001 | One module/function/region/block profile and cardinalities | Exact schema, identity allocation/scope, cross-module references |
| IR-002 | Parameter and call-result definition classes; same-block use ordering | Concrete Value identity representation, type/equality dependency |
| IR-004 | Normal return as the positive-profile terminator | Gate A divergence, non-returning call, exceptional and cleanup semantics |
| IR-005 | Direct call as the only required non-terminator operation | Opcode/schema, argument/result semantics, effect contract |
| IR-009 | Four logical verification outcomes | Diagnostic ownership, phase API, dependency validators |
| TYPE-001/003/005/006/022 | Required type/signature checks | Exact admitted source types and IR type mapping |
| ABI-001/002/006/007/008/024 | Logical call and physical classification boundary | Concrete profile decisions and ABI classification contract |
| IR-006/007/008/012 | Required semantic fact preservation | Effect model, Place/ownership applicability, provenance encoding |
| Gate A GA-01…GA-16 | No source syntax or type choices are made | Owner-approved grammar, types, call and return semantics |

## 9. Recommended owner review order

1. Confirm whether the initial IR profile should retain one Region per Function.
2. Confirm whether same-module direct calls are sufficient for the first profile.
3. Confirm whether no-result functions/calls are in the admitted Gate A subset.
4. Resolve Gate A's non-returning/exception/cleanup boundary before approving normal-return-only bodies.
5. Approve the parameter and call-result SSA definition rules after exact Type identity and compatibility are resolved.
6. Approve the four verifier outcome categories and assign diagnostic ownership.
7. Only then convert the proposal into the owning CYR-DOC-0089 decision entries and conformance fixtures.

## 10. Implementation status

This is a documentation proposal only. No Cyrastra IR data structures, operation definitions, SSA builder, verifier, type registry, ABI classifier, or source-to-IR lowering have been implemented.

The hand-authored LLVM IR → Windows AMD64 COFF tests remain separate backend conformance evidence and do not validate this contract.

## 11. Changelog

- **2026-12-22:** Initial bounded structural IR proposal for IR-001/002/004/005/009. Preserves open source, type, effect, ownership, and ABI decisions.


## 12. Frontend handoff follow-up — 2026-12-22

The bounded frontend-to-IR handoff is proposed in `Cyrastra_P1_01_Frontend_to_IR_Implementation_Contract_Proposal_2026-12-22.md`. Its candidate VLU feeds this structural profile with one function's resolved logical signature, ordered parameter values, direct-call callee identities/operands, result values, return operand and provenance. The VLU does not itself define IR schemas or Type IDs. The source-to-logical-IR Type mapping, call effect/termination contract, and Gate A approvals remain hard prerequisites. No lowering implementation is claimed.


## 13. Evidence lifecycle follow-up — 2026-12-22

The [Gate B Evidence Lifecycle and Invalidation Contract Proposal](Cyrastra_Gate_B_Evidence_Lifecycle_and_Invalidation_Contract_Proposal_2026-12-22.md) proposes typed evidence references, snapshot/dependency identity, explicit verifier phase outcomes and invalidation/preservation rules for semantic facts crossing the VLU-to-IR boundary. This is a review proposal only. The IR contract does not adopt its record schema or API, and semantic evidence preservation remains subject to CYR-DOC-0083/0088 authority and owner approval.
