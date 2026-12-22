# Cyrastra P1-01 Frontend-to-IR Implementation Contract Proposal — 2026-12-22

**Status:** Draft / Proposed — conditional implementation contract; no Gate A/Gate B decision is approved  
**Scope:** Bounded one-file, ordinary-function, explicit-type, direct-call, parameter/call-result/return candidate profile  
**Reviewed authorities:** CYR-DOC-0084 v0.2, CYR-DOC-0088 v0.2, CYR-DOC-0085/0087 v0.2, CYR-DOC-0089/0091/0094/0095 v0.2, bounded source contract, Gate B minimal structural IR proposal and Int64 profile proposals.

## 1. Purpose

This document turns the existing frontend and IR proposals into one conditional implementation boundary for P1-01. It specifies what the frontend must prove before lowering, what lowering may consume, what the first IR module must contain, and which failures must stop the handoff.

It does not define concrete Cyrastra source syntax, a concrete AST/Typed AST schema, a serialized Frontend IR format, IR opcode spellings, Type ID encoding, diagnostic wording, or a compiler API. Those remain owned by the relevant specifications and Gate A/Gate B decisions.

The central contract is:

**Only a fully validated, provenance-bearing, semantically closed lowering unit may be translated into Cyrastra IR. Lowering may translate approved facts; it may not invent them.**

## 2. Architectural choice: Typed AST plus a validated lowering view

CYR-DOC-0084 §13 defines Frontend IR as a proposed normalized frontend-owned representation but leaves its exact shape and lifecycle open (TAST-010, TAST-017). CYR-DOC-0088 requires a validated input and authoritative semantic facts, but does not require a separate persistent tree or serialized intermediate format.

For this bounded first profile, this proposal recommends:

1. Typed AST remains the authoritative source-oriented representation for resolved declarations, expressions, types and source provenance.
2. Frontend analyses attach or reference their authoritative results using distinct identity domains.
3. A **Validated Lowering Unit (VLU)** is a read-only, compilation-snapshot-bound view/handle over one function and its required dependencies. It is a contract boundary, not necessarily a separately allocated tree, graph, file, or serialized IR.
4. The lowering adapter consumes the VLU and emits Cyrastra IR.
5. A standalone Frontend IR data structure may be introduced later if normalization, incremental compilation, optimization or tooling demonstrates a concrete need. It must not be invented merely to satisfy the name “Frontend IR”.

This is a bounded implementation strategy, not a decision to remove Frontend IR from the general architecture. It requires owner review because TAST-010/TAST-017 remain Open.

## 3. Admitted source profile dependency

The candidate positive profile is limited to the abstract semantic subset in `Cyrastra_P1_01_Bounded_Source_Language_Contract_Proposal_2026-12-22.md`:

- one compilation unit / source file;
- ordinary, non-generic function declarations;
- explicit parameter and result types;
- one straight-line function body with one return;
- return operand is an existing parameter reference or a direct-call result;
- direct, statically resolved calls with exact arity/type match;
- no implicit conversions, overloads, callable values or dynamic dispatch;
- no local storage, literals, arithmetic, casts, branching, loops, exceptions, panic, defer, async, traits, generics, pointers, references or aggregates in the positive profile.

This list remains Proposed. It does not become an implementation whitelist until Gate A approves the exact grammar, type inventory, name resolution, call/return semantics and effect/termination boundary.

In particular, one block of source syntax does not prove that a call returns normally. Gate A must either exclude non-returning/exceptional/cleanup behavior and require frontend rejection, or Gate B must represent the corresponding exits. A normal-return-only IR terminator is forbidden until this is settled.

## 4. Phase contract

| Phase | Input | Required output / proof | Failure consequence |
|---|---|---|---|
| Source manager / lexer | Source bytes and source identity | Token stream; exact source revision; spans in the selected coordinate system | Lexical diagnostic; no valid AST for affected construct |
| Parser | Tokens | AST with explicit recovery/error state and source provenance | Syntax diagnostic; recovery nodes cannot enter successful lowering |
| Declaration collection | Parsed compilation unit | Complete eligible function declaration set; duplicate detection; stable Symbol IDs | Reject ambiguous/duplicate declarations |
| Name resolution | AST + declaration registry | Every function/parameter reference resolves to exact Symbol ID or explicit error | Reject unresolved/invalid reference |
| Type checking | Resolved AST + approved type registry | Total type result for every consumed node; exact function/call/return compatibility | Reject type-invalid unit |
| Profile/effect validation | Typed representation + approved Gate A profile | Proof that all constructs fit the bounded profile; explicit call effect/termination classification | Reject unsupported or semantically unclosed construct |
| Place/ownership applicability | Typed operations + approved type/construct inventory | Required Place/ownership/borrow/init/Drop facts, or authoritative proof of non-applicability for this profile | Reject if evidence missing or unknown |
| VLU construction | All successful frontend results | Immutable snapshot-bound lowering view with complete dependency/provenance references | No VLU on stale/incomplete facts |
| IR lowering | VLU + approved type map + IR contract | Candidate logical IR module/function/block/call/return structure | Reject lowering unit on any mismatch |
| IR verification | Candidate IR + verifier contracts | Structural, type, semantic-preservation results; ABI validation separate | Do not mark unit verified if any required phase fails |

These phases describe responsibilities. They need not be separate processes or classes. Pass ordering and invalidation must remain consistent with CYR-DOC-0085.

## 5. Validated Lowering Unit (VLU) — minimum conceptual contents

VLU is a typed, read-only view over the exact compilation snapshot and lowering unit. This is a field inventory, not an approved struct, serialization format, public API, or global ID scheme.

### 5.1 Identity and provenance
- compilation/session identity and source revision;
- source-file/module identity;
- function declaration Symbol ID;
- source node identities for the function, parameters, body, return and each call;
- source spans or explicit synthetic provenance;
- frontend contract/version and approved source-profile identity.

### 5.2 Resolved declaration data
- function's stable declaration identity;
- ordered parameter declaration identities;
- parameter scope and resolved references;
- resolved direct callee Symbol ID for each call;
- call graph/cycle validation result if the approved forward-reference/recursion policy requires it.

### 5.3 Typed semantic data
- source Type identity for each parameter and function result;
- exact resolved Type identity for each call operand and call result;
- selected logical function signature identity;
- explicit type compatibility result for each argument and return;
- no ErrorType/recovery marker in any node required by this lowering unit.

### 5.4 Evaluation, control flow and effects
- source-defined argument evaluation order;
- function body/return structure and reachability result;
- explicit call effect/termination classification under the approved contract;
- evidence that the one-block/normal-return profile is valid, or a representation for any additional exit behavior;
- no inference of purity, non-divergence or no-throw from missing metadata.

### 5.5 Place, ownership and cleanup
- canonical Place references and ownership facts wherever required by the approved semantics;
- otherwise a compiler-owned, profile-scoped non-applicability proof that identifies the approved type/construct inventory and analysis version;
- explicit result for borrow, initialization, Drop and cleanup applicability;
- absence of unresolved or stale obligations.

### 5.6 Dependencies and freshness
- exact source/AST/Typed AST snapshot;
- identities/revisions of all semantic analysis results consumed;
- type registry and source-to-IR type-map version;
- frontend profile and IR contract version;
- target-independent lowering configuration;
- dependency fingerprints sufficient to reject stale results.

A prose note, absent field, package-provided boolean, or “scalar” label is not a proof. Every required fact must have an authoritative producer and scope.

## 6. Type identity and source-to-IR mapping

The implementation must preserve separate identity domains:

1. source Type identity, owned by the source type system;
2. logical Cyrastra IR Type identity, owned by CYR-DOC-0094;
3. LLVM backend type spelling/carrier, owned by backend lowering;
4. physical ABI classification, owned by the ABI classifier.

The bounded Int64 proposals are conditional only. This document does not approve the source spelling `Int64`, its mathematical/representation semantics, a Type ID, or LLVM `i64`.

Before lowering a typed source value, the compiler must find an approved mapping from its source Type identity to a valid logical IR Type identity. The mapping must state and test the semantic preservation obligation. No implicit cast, width change, signedness change, or alias normalization may be introduced by the lowering adapter.

If no approved mapping exists, lowering rejects the unit. It must not infer the mapping from a matching name or convenient LLVM carrier.

## 7. Candidate source-to-IR mapping

Subject to Gate A/Gate B approval, the initial straight-line profile maps as follows:

| Source semantic entity | Logical IR entity | Required preservation |
|---|---|---|
| Compilation unit | One IR Module | Module identity/provenance and allowed function set |
| Function declaration | One IR Function | Stable source Symbol ID association and logical signature |
| Ordered parameter | One entry parameter SSA Value | Position and exact logical Type mapping |
| Parameter reference | Existing parameter SSA Value use | Resolved Symbol ID and no invented load/address |
| Direct call | One direct-call operation | Resolved callee Function identity, ordered operands, effect and provenance |
| Non-empty call result | One call-result SSA Value | Exact callee logical result Type and one-definition rule |
| Return of parameter/call result | One normal-return terminator, only if semantically justified | Exact returned Value and enclosing logical result Type |
| Source construct without direct IR operation | Provenance on corresponding IR entity or explicit synthetic provenance | Traceability without invented semantics |

This mapping uses the existing proposed structural profile: Module → Function → one Region → one Block → ordered direct-call operation(s) → one terminator. It does not define opcode names or concrete record layouts.

A parameter reference does not create a new SSA definition. A call result is defined only when the logical callee has a result. The return terminator must not be emitted as normal if a prior call may diverge or exit exceptionally under the approved source semantics.

## 8. Lowering algorithm obligations

A future implementation should perform the following logical steps for each VLU:

1. Revalidate VLU snapshot and all dependency fingerprints.
2. Validate source-profile identity and function declaration eligibility.
3. Resolve the approved source-Type → logical-IR-Type mapping for every signature position and consumed value.
4. Create the IR function and logical signature without target-specific ABI fields.
5. Create one typed parameter SSA Value per ordered logical parameter.
6. Translate parameter references to those existing SSA Values.
7. For each direct call in source evaluation order:
   - verify exact callee identity and signature;
   - map each ordered argument to its existing SSA Value;
   - preserve effect/termination metadata;
   - create a logical call operation;
   - create a call-result SSA Value only when the logical signature defines one.
8. Translate the return operand to its already-defined SSA Value.
9. Emit a normal-return terminator only if the approved effect/termination profile proves that it is correct.
10. Attach source provenance and semantic evidence references.
11. Run structural, type and semantic-preservation verification.
12. Run target/ABI validation only in the separate target-dependent stage, before physical call emission.

No optimization, physical register assignment, stack layout, shadow-space allocation, LLVM type selection, symbol mangling or executable linking belongs in this initial frontend-to-logical-IR adapter.

## 9. Required rejection conditions

The lowering unit must be rejected, not partially treated as valid, if any of the following applies:

- parse recovery/error node occurs in a consumed declaration/expression;
- function/parameter/callee reference is unresolved, ambiguous or stale;
- duplicate declaration identity or invalid scope binding;
- missing, erroneous or unsupported source Type;
- no approved source-to-IR Type mapping;
- argument count/type or return type mismatch;
- unsupported syntax or semantic construct in the selected profile;
- call effect/termination status is unknown where normal-return lowering depends on it;
- required Place/ownership/borrow/init/Drop fact is missing, stale or contradictory;
- required non-applicability proof is missing or not scoped to the exact approved profile;
- source provenance is missing for a user-observable operation;
- VLU dependencies belong to different compilation snapshots;
- lowering would need to invent an operation, conversion, cleanup, ABI fact or semantic property;
- candidate IR violates structure, SSA definition/use, type/signature or terminator rules.

Recovery AST nodes may support continued diagnostics, but they must not be accepted as successfully lowered program entities.

## 10. Verification split

The contract deliberately separates verification outcomes:

| Verification layer | Checks | Does not establish |
|---|---|---|
| Frontend validation | Syntax, binding, types, source subset, effects, required Place/ownership facts, provenance | IR structural validity or target ABI |
| IR structural verification | Module/function/region/block shape, IDs, SSA definitions/uses, terminator | Source semantics not carried into IR |
| IR type/signature verification | Type references, parameter/call/result/return compatibility | Physical ABI correctness |
| Semantic-preservation verification | Provenance, effects, Place/ownership/Drop applicability and fact freshness | Target instruction legality |
| Target/ABI verification | Target profile, physical signature, ABI classifier and validated PPP if selected | Source parsing/type correctness |
| Backend verification | LLVM/COFF legality and object-level invariants | Full source-to-object semantics unless generated from Cyrastra source and tested end-to-end |

A unit is not “fully verified” merely because it passes structural IR checks. Each layer required for the intended compilation action must report success.

## 11. Diagnostics and error isolation

The frontend and lowering layers must use the diagnostic ownership model in CYR-DOC-0008 and provenance requirements in CYR-DOC-0084/0088.

For this bounded slice, future diagnostics must at least distinguish:
- lexical/syntax failure;
- recovery-only or malformed declaration;
- duplicate function/parameter;
- unresolved function/parameter reference;
- unsupported declaration/call/statement form;
- missing/unsupported source Type;
- argument arity/type mismatch;
- return type mismatch;
- unresolved or invalid call effects/termination;
- missing/stale Place/ownership/Drop evidence;
- missing/stale source-to-IR mapping;
- invalid lowering input or IR verifier rejection.

This is a category list, not a diagnostic code allocation or wording decision. Coordinate units, deterministic ordering, recovery synchronization, cascading-error suppression and partial-output policy remain Open under the diagnostic/source contracts.

A failed function must not be emitted as a verified IR function. Whether independent valid functions in the same source file may still produce diagnostic-only partial IR is a separate compilation-unit policy; such output must never be confused with a successful object-producing build.

## 12. Conformance plan

No executable frontend or lowering tests are claimed. After owner approval and concrete grammar selection, implement tests in these groups:

### Frontend input tests
1. Valid function declaration and parameter binding.
2. Valid parameter-reference return.
3. Valid direct call with exact arity/types.
4. Unknown function and unknown parameter.
5. Duplicate function and duplicate parameter.
6. Cross-function parameter reference rejection.
7. Argument count and type mismatch.
8. Return type mismatch.
9. Unsupported syntax/profile construct rejection.
10. Forward call and recursion behavior matching the approved policy.

### VLU integrity tests
1. Missing source span/provenance is rejected.
2. Error/recovery node cannot enter a successful VLU.
3. Stale source revision invalidates the VLU.
4. Stale type registry or type-map version invalidates the VLU.
5. Stale effect/ownership/Place evidence invalidates the VLU.
6. Unknown effect/termination is not treated as normal return.
7. Non-applicability proof is rejected if its profile/type/analysis version differs.

### Lowering and IR tests
1. Parameter declaration maps to exactly one ordered parameter SSA Value.
2. Parameter references reuse the existing Value.
3. Direct call uses the exact resolved callee identity.
4. Call operands preserve source order and logical types.
5. Call result exists only for a non-empty logical result.
6. Return uses an already-defined compatible Value.
7. Use-before-definition, duplicate Value definition and invalid terminator are rejected.
8. Provenance survives every source-to-IR mapping.
9. No ABI registers/stack slots/LLVM-specific details leak into logical IR.
10. Any mutation of a VLU dependency invalidates or forces recomputation.

### End-to-end tests
Only after a Cyrastra source parser, typed frontend, logical IR producer/verifier, ABI classifier and backend lowering exist, compile approved source fixtures to COFF and compare the emitted object against independent ABI/relocation expectations. Existing hand-authored LLVM IR → COFF fixtures do not satisfy these tests.

## 13. Implementation sequencing and prerequisites

The following order minimizes speculative implementation:

1. Owner approves Gate A's bounded source grammar, type inventory, declaration/call rules, by-value semantics and call effect/termination restrictions.
2. Owner approves Gate B's logical type/signature/call/return and structural verifier contract.
3. Close the minimum source-span/diagnostic/identity choices needed for the parser and VLU.
4. Implement lexer/parser and AST recovery representation.
5. Implement declaration collection, stable Symbol IDs and name resolution.
6. Implement source Type registry and explicit type checking.
7. Implement the effect/termination and Place/ownership applicability results required by the approved subset.
8. Implement the VLU as a read-only view/handle with dependency validation.
9. Implement the bounded logical IR producer and structural/type/semantic verifier.
10. Implement ABI classifier and Smart Passing according to separate owner decisions.
11. Implement LLVM lowering and compiler-generated COFF conformance.

The VLU contract can be prototyped after decisions 1–3, but must not be used to bypass them. No full ownership system, generic solver, async runtime, multi-block CFG, P1-02 process runtime or P1-03 executable linker is required unless the approved bounded source subset admits constructs that depend on them.

## 14. Decision mapping and open items

| Decision / contract | This proposal narrows | Still Open |
|---|---|---|
| TAST-010 / TAST-017 | Typed AST + read-only VLU view for first bounded slice | Whether to materialize a separate Frontend IR later; lifecycle and mutability |
| LOWER-001 | One function as lowering unit, grouped into one module output | Exact unit/partial-output policy |
| LOWER-002 | Explicit source Type → logical IR Type mapping required | Actual Type identity/equality and approved mappings |
| LOWER-008 | VLU binds all facts/snapshot; stale facts reject | Concrete Smart Passing handoff/version interface |
| LOWER-009 | Logical IR calls stay target-independent; ABI separate | Result/return boundary and ABI profile decisions |
| IR-001/002/004/005/009 | Uses bounded Module/Function/Region/Block/SSA/direct-call/return proposal | Exact schemas, IDs, opcodes, effects and terminator closure |
| GA-01…GA-16 | No owner decisions inferred | Exact grammar, types, visibility, declaration ordering, calls and effects |
| TYPE-001… / ABI-001… / SP-001… | Preserves authority split | Owner-approved type, ABI, PPP/fallback and validation choices |

## 15. Status and non-claims

Draft / Proposed only. This document is an implementation-boundary proposal, not owner approval.

- Gate A remains Open.
- Gate B remains Open.
- No concrete source syntax or source type is approved.
- No VLU implementation, AST/Typed AST, parser, type checker, Type registry, Cyrastra IR producer/verifier, ABI classifier, Smart Passing API/validator, LLVM lowering, or end-to-end source-to-object pipeline is claimed to exist.
- Existing LLVM IR → COFF fixtures remain backend/toolchain evidence only.
- `main` is outside the scope of this proposal; work is intended for `develop`.

## 16. Changelog

- **2026-12-22:** Initial bounded Frontend-to-IR implementation contract proposal. Recommends a Typed AST-backed read-only Validated Lowering Unit instead of prematurely requiring a separate Frontend IR data structure; defines phase inputs/outputs, VLU evidence, candidate mapping, rejection conditions, verification split and conformance plan.


## 15. Evidence lifecycle follow-up — 2026-12-22

The [Gate B Evidence Lifecycle and Invalidation Contract Proposal](Cyrastra_Gate_B_Evidence_Lifecycle_and_Invalidation_Contract_Proposal_2026-12-22.md) adds a candidate contract for immutable snapshot-bound evidence handles, VLU acceptance, IR semantic evidence preservation and pass invalidation. It does not approve the VLU API or change the current Proposed status of the frontend-to-IR contract. Typed frontend facts and all source/ownership semantics remain gated by AUTH-01, GA-05 and the relevant Gate B decisions.


## 17. VLU contract closure review — 2026-12-22

The [P1-01 VLU Contract Closure Review](Cyrastra_P1_01_VLU_Contract_Closure_Review_2026-12-22.md) identifies the additional closure conditions before this proposal can become an implementation contract: one-function versus module context, canonical CYR-DOC-0086 snapshot binding, separation of candidate/accepted verdict/handle, transitive producer-owned dependency closure, retained immutable lifetime, atomic acceptance, target independence and explicit per-fact IR preservation.

The review recommends (non-binding) a function-scoped VLU plus immutable module-validation context and a Typed AST-backed view for P1-01. It does not settle TAST-010/TAST-017, LOWER-001 or any owner decision. This proposal remains Draft / Proposed; no VLU API or implementation is approved.
