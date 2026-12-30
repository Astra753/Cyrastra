# Cyrastra ICP-1 Semantic Fact Producer Applicability Audit — 2026-12-30

**Document ID:** CYR-AUDIT-ICP1-PRODUCER-APPLICABILITY-2026-12-30  
**Version:** 0.1.0  
**Status:** Non-normative profile applicability audit; no producer API or pass ID approved  
**Branch:** `develop`  
**Primary authority:** CYR-SPEC-P1-01 v0.40.0  
**Lifecycle owner:** CYR-DOC-0085  
**Related owners:** CYR-DOC-0084, CYR-DOC-0086, CYR-DOC-0087, CYR-DOC-0088, CYR-DOC-0092

## 1. Purpose

The historical Frontend Semantic Fact Producer Matrix (2026-12-22) correctly identified broad semantic domains for the eventual language, but it predates the accepted bounded ICP-1 grammar and semantic profile. Its broad rows must not be interpreted as a requirement to implement every general-language analysis before the first compiler.

This audit narrows **applicability**, not semantic authority. It does not create an owner-approved producer registry, pass IDs, APIs, serialized schemas or implementation authorization.

## 2. Normative ICP-1 envelope used for this audit

CYR-SPEC-P1-01 v0.40.0 and its accepted decisions define the following relevant envelope:

- One physical source file and one CompilationUnitId; one or more ordinary non-generic free functions.
- Every function has one or more explicitly typed Int64 parameters and an explicit Int64 result.
- A body contains exactly one return statement.
- The return operand is either a ParameterReference or one same-unit DirectCallResult.
- Direct-call arguments are ordered ParameterReferences from the caller; exact arity and exact canonical Int64 identity are required.
- The complete declaration inventory is collected before body/call resolution, so forward calls are admitted.
- The complete same-unit call graph must be acyclic; unreachable cycles are still rejected.
- The admitted source operation set has an empty source-effect set. A parameter-returning leaf is the base case; a call-returning function inherits the validated effect and normal-return summary of its exact callee.
- No locals, assignment, operators, literals, branches, loops, nested calls in argument positions, modules, imports, packages, cross-unit references, FFI, closures, methods, generics or dynamic dispatch.
- The exact source type identity is the accepted ICP-1 BuiltinInt64 tuple; the exact logical IR type identity and sole mapping entry are accepted by D11.
- D09 PlaceNonApplicability and OwnershipCleanupNonApplicability remain two independent required source-unit proof families. Their issuance, schemas/validators and executable evidence remain open.

These restrictions are ICP-1-specific. They must not be generalized into permanent restrictions on Cyrastra.

## 3. ICP-1 producer/fact applicability matrix

The entries below describe semantic responsibilities and minimum result boundaries, not approved concrete class or pass names. Except for the two D09 producer authorities, exact producer interfaces and schemas remain open.

| Required fact/artifact family | Semantic authority / producer responsibility | Exact subject and minimum result | Required prerequisites | Consumer / status |
|---|---|---|---|---|
| Source validity, token stream and parsed declarations | Accepted P1-01 lexical/grammar authority; lexer/parser responsibility | Exact source snapshot; complete accepted token/grammar result or explicit failure; declaration inventory and source spans | Canonical 0086 snapshot/source identity; accepted ICP-1 lexical and grammar rules | Name/binding and all downstream frontend stages. Rules accepted; implementation and concrete result API open |
| Function declaration and parameter identity | GA-14/15 and accepted source identity rules; declaration/binding resolution responsibility | Each function, parameter, signature position and source reference resolves to one stable typed declaration identity within the unit/snapshot | Complete parsed declaration inventory; canonical unit/snapshot | Type/call validation, D09 subject coverage, VLU. SymbolId representation/allocation remains open |
| Source type identity and exact signature checking | GA-05 D01–D05/D10 and D11; source type checking responsibility | Every admitted parameter, result, ParameterReference, call argument and DirectCallResult is exactly the accepted SourceTypeId; no inferred or converted type | Resolved declaration/parameter identities; exact D11 SourceTypeId descriptor and profile generation | D09, VLU and mapping validation. Int64 identity/mapping entry accepted; registry and checking implementation open |
| Direct-call target and ordered argument binding | GA-06/07/09/10/11/12/14/15; call-resolution responsibility | Each call resolves to one same-unit function; exact arity; argument i binds to formal i; every argument is a caller ParameterReference | Complete declaration inventory; resolved names; exact source type facts | Call graph, normal-return summaries, D09 and VLU. Semantics accepted; concrete call-result schema/API open |
| Complete same-unit call graph and acyclicity | GA-07/08; graph-analysis responsibility | Complete set of resolved function nodes and direct-call edges for the source unit; deterministic cycle verdict covering all declarations, including unreachable functions | All declarations and call targets resolved; no partial/unknown edges | Normal-return summaries and D09 transitive callee coverage. Acyclicity accepted; graph/result schema and algorithm remain open |
| Source effect and normal-return summary | GA-13; compositional call/effect analysis responsibility | Per function: empty admitted source-effect set plus a current normal-return verdict; leaf case is a valid ParameterReference return; call case depends on exact callee summary | Exact body/return form; resolved call; complete acyclic call graph; current callee summaries | D09 cleanup proof and VLU. Semantic rule accepted; summary schema/producer implementation open |
| PlaceNonApplicability | CYR-DEC-GATEB-PLACE-NA-001 | One complete typed source-unit proof subject covering all ICP-1 declarations, signatures, parameters, references, calls, argument transfers, return operands, provenance and snapshot dependencies; each admitted role has explicit disposition | Complete typed source unit; exact type/binding/call facts; accepted applicability inventory; complete dependency closure | Separate Place-proof validator, then VLU. Sole producer authority accepted; issuance/schema/validator open |
| OwnershipCleanupNonApplicability | CYR-DEC-GATEB-CLEANUP-NA-001 | Independent complete typed source-unit proof covering all parameter values, references, call argument/formal transfers, call results, returned values, every transitive callee and required source ownership exit | Complete typed source unit; exact D06–D08 value-transfer facts; Int64 no-Drop property; complete acyclic call graph; GA-13 normal-return summaries | Separate cleanup-proof validator, then VLU. Sole producer authority accepted; issuance/schema/validator open |
| Source-to-logical-IR type mapping | D11 owner contract | Exact accepted SourceTypeId to LogicalIRTypeId mapping result, with mapping version and snapshot/dependency binding | Accepted D11 descriptors; exact source type facts; compatible profile generation | VLU/lowering. One Int64 mapping entry accepted; registry/implementation/conformance open |
| Frontend provenance and representation identity | CYR-DOC-0084 plus source-coordinate contract; snapshot identity owned by 0086 | Source spans and representation identity for every required declaration/reference/call/result and D09 proof subject; identity domains remain distinct | Valid source coordinates; canonical source/unit/snapshot identity | Diagnostics, D09 and VLU. Some coordinate behavior implemented; complete representation identity and provenance APIs open |
| VLU fact closure and lowering disposition | CYR-DOC-0088 | Read-only function VLU backed by exact Typed AST and accepted module context; complete transitive frontend fact closure; per-fact Preserve/Recompute/Invalidate | All required facts above; independent D09 validator verdicts; one pinned compatible snapshot/publication view | Lowering boundary. VLU-OD-01…10 accepted; concrete host/API/atomic pinning and validators open |

### 3.1 Producer authority is not the same as a pass ID

Only the two D09 proof producer authorities are currently selected as sole producers by accepted decisions. For parsing, declaration resolution, type validation, call graph analysis and GA-13 summaries, this audit identifies responsibilities from accepted semantics. It does **not** invent named production passes or claim that a concrete producer implementation exists.

A later FRONT-005 contract must register exact producers and typed outputs only after the relevant owners define the result schema, authority/version, subject, prerequisites, failure states, dependency closure and invalidation behavior.

## 4. General-language families not required as independent ICP-1 producers

The following broad producer families from the historical matrix are not independent required analyses for ICP-1:

| General family | ICP-1 disposition | Reason / retained obligation |
|---|---|---|
| Overload, trait and conversion selection | Not applicable | No overloads, traits, implicit conversions or casts are admitted; unsupported forms must be rejected |
| General CFG reachability, branch merge and divergence analysis | Not required as an independent frontend CFG producer | Exactly one return and no branches/loops/fallthrough are admitted. The accepted structural return rule and GA-13 summary remain required. This does not remove IR CFG requirements of later phases where applicable |
| Initialization and Move dataflow | Not applicable | No locals, mutable storage, partial initialization or observable move operations; D09 cleanup coverage still must account for every admitted value transfer |
| Borrow/reborrow, regions and NLL | Not applicable | No references, borrows, reborrows, pointer/capability forms or address-observable storage; PlaceNonApplicability proof remains mandatory |
| General Place projection analysis | Not applicable as a positive Place producer | ICP-1 has no Place-dependent construct; the separate PlaceNonApplicability proof is mandatory and must not manufacture positive Place facts |
| General Drop/cleanup dataflow | Not applicable as a positive obligation-analysis producer | Exact Int64 has accepted no-Drop property and admitted operations create no source ownership/Drop obligation; independent OwnershipCleanupNonApplicability proof remains mandatory |
| Aggregate/layout/field/index analysis | Not applicable | Aggregates, fields, indexing and layout-sensitive source constructs are excluded |
| Module/package dependency graph | Not applicable | Accepted SESSION-006 decision: one source file/unit, no imports/modules/packages/cross-unit references |
| Post-IR optimization/effect analysis | Not a frontend producer | CYR-DOC-0092 owns post-IR lifecycle; must not be confused with source semantic facts |

**Critical distinction:** “No general Place/Move/Borrow/Drop producer is required” does not mean “no D09 proof is required.” The two D09 non-applicability proof families are explicit positive proof obligations and cannot be replaced by an empty producer registry, a profile flag, Int64's type property, an empty effect set or each other.

## 5. Minimal dependency ordering

The minimum logical dependency shape for ICP-1 is:

1. Canonical source/snapshot identity and accepted source validation.
2. Parse the complete function declaration inventory.
3. Establish declaration, parameter and source-type identities.
4. Resolve all same-unit direct-call targets and ordered argument/formal bindings.
5. Validate exact signature/argument/result types and the single-return body shape.
6. Build the complete same-unit call graph and reject every cycle.
7. Compute compositional GA-13 effect/normal-return summaries over the acyclic graph.
8. Produce the two independent D09 source-unit proofs from the complete typed source inventory and their exact prerequisite closures.
9. Validate the accepted D11 Int64 mapping and all VLU prerequisites.
10. Atomically accept a function VLU against one pinned snapshot and complete module context.

This is a logical prerequisite order, not a mandated pass schedule. Independent work may be parallelized only when FRONT-005/018 descriptors and read/write/dependency contracts make that safe. D09 proof producers must not run on incomplete or mutable typed-source candidates and must not publish partial proof families.

## 6. FRONT-005 closure questions left open

The following questions still require owner decisions or concrete contracts:

- Exact producer registry key and conflict/replacement policy.
- Stable typed identity and serialization for SymbolId, function/parameter subject handles and call-edge references.
- Typed fact-family/result-state enum and version compatibility rules.
- Whether parsing, binding, type validation, call graph and GA-13 outputs are separate results or a validated bundle; this audit deliberately does not choose.
- Direct prerequisite representation and independent verification of complete transitive closure.
- Exact producer result identity, snapshot binding, publication generation and retention/lifetime semantics.
- D09 evidence/result schema, producer issuance API, separate independent validators and VLU consumption handles.
- Deterministic diagnostics and precedence for missing, ambiguous, stale, unsupported, cyclic, conflicting and internal-failure states.

## 7. FRONT-018 / implementation constraints

The accepted ICP-1 producer set must preserve the two separate FRONT-018 guarantees:

- A failed/cancelled pass cannot leak partially mutated AST/Typed AST/Frontend IR state.
- A producer cannot publish a partial or mixed-generation fact/proof bundle.

The implementation may fuse components or use optimized storage, but it must preserve the semantic boundaries, independent D09 proof authorities, complete dependency closure and immutable publication visibility. No storage, rollback, locking, RCU, MVCC or copy-on-write primitive is selected here.

## 8. Required conformance additions

The current Conformance Matrix v0.2.52 has 386 unique fixture rows, all Blocked. Four ICP-1 applicability/producer fixtures are added in v0.2.53:

- **P1-VER-080:** forward-call resolution occurs only after the complete same-unit declaration inventory is available.
- **P1-VER-081:** all same-unit call-graph cycles are rejected, including cycles unreachable from any chosen entry.
- **P1-VER-082:** GA-13 normal-return summaries are compositional over the complete acyclic graph, with a ParameterReference-returning leaf as the base case.
- **P1-VER-083:** PlaceNonApplicability and OwnershipCleanupNonApplicability are separately produced/validated against their complete typed source-unit subjects; neither proof can substitute for the other.

All remain Blocked until executable frontend producers, independent validators and test oracles exist.

## 9. Non-claims

- This is a non-normative ICP-1 applicability audit, not an accepted producer registry.
- No new semantic authority or producer pass ID is approved.
- No D09 proof issuance, independent validator, VLU host or frontend implementation exists by virtue of this document.
- General-language Place, ownership, CFG, effects and type-system requirements remain for later profiles under their owning specifications.
- Gate A and Gate B remain Open.
- Compiler implementation progress remains 1/10 (10%).

## 10. Changelog

- **0.1.0 — 2026-12-30:** Narrows the historical producer matrix to accepted ICP-1 applicability; separates accepted semantic rules from concrete producer interfaces; retains both independent D09 proof obligations; adds four blocked conformance scenarios. No owner decision or implementation status changed.
