# Cyrastra P1-01 — Conformance Fixture Matrix

**Document ID:** CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX  
**Version:** 0.2.55  
**Status:** Test-design proposal / Proposed — not an executable conformance suite  
**Created:** 2026-12-24; reconciled and extended through 2026-12-30  
**Branch:** `develop`  
**Authority:** CYR-SPEC-P1-01 v0.33.0 and canonical Gate A/Gate B owner registers  
**Gate state:** Gate A Open; Gate B Open

## 1. Purpose

This matrix translates unresolved P1-01 language and compiler contracts into traceable positive, negative, boundary and cross-layer test scenarios. It is a test-design artifact, not a normative source grammar, IR schema, ABI specification or implementation report.

The matrix deliberately separates:
- **expected semantic outcome** — what a future approved contract should require;
- **decision dependency** — which owner decision must first establish that outcome;
- **execution status** — whether a real compiler/test harness exists.

No fixture in this document is currently an implemented or passing Cyrastra conformance test. The current Stage 0 CI validates bootstrap infrastructure only.

## 2. Status and fixture conventions

### 2.1 Fixture lifecycle

| Status | Meaning |
|---|---|
| Proposed | Scenario and expected outcome are clear enough to review, but its normative contract is not approved. |
| Blocked | Scenario depends on an Open owner decision or unresolved grammar/semantic rule. |
| Ready-for-implementation | Owner-approved contract and stable fixture format exist; implementation may be scheduled after gate authorization. |
| Implemented | Test exists in the repository and is wired into the intended test target. |
| Passing | The named test ran against the identified commit/configuration and passed. |
| Retired | Superseded with a replacement fixture and retained for traceability. |

A document row marked Proposed or Blocked must never be reported as a passing test.

### 2.2 Stable IDs and files

Use stable IDs with the form `P1-{LAYER}-{NNN}`:
- `LEX`: lexical analysis;
- `PAR`: grammar/parser;
- `SEM`: name/type/call semantics;
- `IR`: logical IR and SSA;
- `CFG`: control-flow and termination;
- `PLC`: Place/ownership/Drop;
- `ABI`: target ABI;
- `SP`: Smart Passing;
- `VER`: verifier and cross-layer consistency.

Recommended future source fixture path: `tests/conformance/p1_01/<layer>/<fixture-id>/`, with a source input, expected result manifest and optional expected diagnostic. This path is a proposal, not a claim that the directory or harness currently exists.

Each manifest should identify: fixture ID, spec version, decision IDs, expected accept/reject, diagnostic category (when approved), target/profile, compiler build ID, and any IR/ABI snapshot needed for the test. Avoid brittle full diagnostic-string comparisons unless the diagnostics specification requires them.

## 3. Source-language fixtures

All source examples below are conceptual test shapes. They must be rewritten to the final approved grammar before they become executable source fixtures.

### 3.1 Lexical and parser boundary

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-LEX-001 | Minimal valid function declaration with one parameter and parameter-reference return | Accept after grammar approval | GA-01…GA-05, GA-09, GA-13 | Blocked |
| P1-LEX-002 | Canonical keyword spellings and punctuation in approved positions | Tokenize deterministically | GA-01, GA-16 | Blocked |
| P1-LEX-003 | Keyword case variation | Accept/reject according to approved keyword case rule; never silently normalize without authority | GA-16 | Blocked |
| P1-LEX-004 | Identifier boundary: underscore, ASCII letters/digits, leading digit | Match approved identifier production | GA-16 | Blocked |
| P1-LEX-005 | Unknown character and unsupported punctuation | Deterministic lexical rejection | GA-16 | Blocked |
| P1-LEX-006 | Empty source file | Deterministic empty-unit outcome | GA-01, GA-16 | Blocked |
| P1-LEX-007 | CRLF, LF and isolated CR input | Apply approved newline/coordinate policy consistently | GA-16 | Blocked |
| P1-LEX-008 | Non-ASCII identifier bytes and malformed UTF-8 | Apply approved Unicode/invalid-encoding policy; no accidental byte/codepoint ambiguity | GA-16 | Blocked |
| P1-PAR-001 | Missing function name, delimiter, type annotation or body delimiter | Reject malformed declaration | GA-01…GA-04, GA-16 | Blocked |
| P1-PAR-002 | Missing return or extra statement in a function body | Reject if single-return profile is approved | GA-09, GA-13 | Blocked |
| P1-PAR-003 | Duplicate/trailing commas and malformed parameter/argument lists | Reject or accept only as explicitly specified | GA-06, GA-16 | Blocked |
| P1-PAR-004 | Zero-parameter function and zero-argument call | Reject within ICP-1; non-empty function parameter lists and exact non-empty call arity are required | GA-09/13; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-PAR-005 | Comment introducers and comment body | Reject if comments remain excluded; otherwise parse according to approved comment grammar | GA-16 | Blocked |
| P1-PAR-006 | Nested calls, literals, operators, locals, branches and loops | Reject within ICP-1 under the accepted D05 and call/return profile | D05; GA-06/09/13; CYR-DEC-GA-CALL-RETURN-001 | Blocked |

### 3.2 Names, types and direct calls

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-SEM-001 | Unique function and parameter names | Accept | GA-14 | Blocked |
| P1-SEM-002 | Duplicate function name in one source unit | Reject with stable duplicate-declaration category | GA-07, GA-14, GA-16 | Blocked |
| P1-SEM-003 | Duplicate parameter name within one function | Reject | GA-14, GA-16 | Blocked |
| P1-SEM-004 | Parameter name and function name collide | Follow approved namespace/lookup rule | GA-14 | Blocked |
| P1-SEM-005 | Unknown parameter reference | Reject unresolved name | GA-09, GA-14 | Blocked |
| P1-SEM-006 | Unknown direct-call target | Reject unresolved callee | GA-06, GA-07, GA-14 | Blocked |
| P1-SEM-007 | Forward direct call to a later declaration | Accept after complete same-unit declaration collection and exact target resolution | GA-07/14; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-SEM-008 | Direct self-recursion | Reject as a cycle in the complete resolved graph | GA-08; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-SEM-009 | Mutual recursion and longer call-graph cycle | Reject every cycle in the complete graph, including unreachable cycles | GA-07/08; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-SEM-010 | Acyclic chain of direct calls | Accept only with complete ordered argument mappings and compositional current normal-return evidence | GA-06…GA-09/13; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-SEM-011 | Wrong call arity | Reject; exact arity is required | GA-06; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-SEM-012 | Argument type differs from parameter type | Reject exact source Type identity mismatch; no conversion or carrier-based equivalence | GA-05/06; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-SEM-013 | Argument is a parameter reference | Accept when it resolves to a caller parameter and matches the exact positional formal type | GA-05/06/14; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-SEM-014 | Argument is a nested direct call | Reject as outside the accepted ParameterReference-only argument domain | GA-06; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-SEM-015 | Return parameter type differs from declared result | Reject exact source Type identity mismatch | GA-05/09; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-SEM-016 | Return direct-call result type differs from declared result | Reject exact source Type identity mismatch; do not infer from ABI return carrier | GA-05/06/09; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-SEM-017 | Alias spelling, unsupported primitive, Unit/Void/Never | Reject according to approved closed type inventory | GA-05, GA-10 | Blocked |
| P1-SEM-018 | Implicit conversion, cast or reinterpretation attempt | Reject if exact identity/no-conversion contract is approved | GA-05 | Blocked |

## 4. Logical IR and verifier fixtures

These are abstract IR fixtures. They must use the final CYR-DOC-0089/0094 schema and canonical IDs once those decisions are accepted; do not invent a textual IR syntax now.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-IR-001 | Minimal function with ordered parameter definitions and one normal return | Verify | IR-001/002/004/005; TYPE-001/003; GA-05/09 | Blocked |
| P1-IR-002 | Duplicate FunctionId, BlockId, OperationId or ValueId within its identity scope | Reject | IR-001/002 | Blocked |
| P1-IR-003 | Use of undefined SSA value | Reject | IR-002, IR-009 | Blocked |
| P1-IR-004 | Cross-function SSA value reference | Reject | IR-002, IR-009 | Blocked |
| P1-IR-005 | Duplicate SSA definition | Reject | IR-002, IR-009 | Blocked |
| P1-IR-006 | Use-before-definition in the one-block profile | Reject | IR-002, IR-009 | Blocked |
| P1-IR-007 | Call with valid direct callee, ordered arguments and matching logical signature | Verify | IR-013; ABI-001/006; TYPE-022 | Blocked |
| P1-IR-008 | Call target missing or identity belongs to another unit | Reject | IR-013; ABI-002/006 | Blocked |
| P1-IR-009 | Call arity or argument logical Type mismatch | Reject | IR-005/013; TYPE-001/022; ABI-006 | Blocked |
| P1-IR-010 | Unsupported operation or terminator in the bounded profile | Reject | IR-004/005 | Blocked |
| P1-IR-011 | Operation after terminator, missing terminator or multiple terminators | Reject | IR-004/009 | Blocked |
| P1-IR-012 | Unknown effect summary | Preserve as unknown; prohibit unsafe purity-based rewrite | IR-006 | Blocked |
| P1-IR-013 | Stale or foreign TypeId | Reject | TYPE-001/006/029 | Blocked |
| P1-IR-014 | Source Type, logical IR Type and LLVM carrier accidentally treated as same identity | Reject invalid mapping/metadata | GA-05 D11; TYPE-001/028 | Blocked |
| P1-IR-015 | Source provenance lost during an IR transformation | Reject if provenance is required for the affected entity | IR-012; TYPE-028 | Blocked |

## 5. CFG, effects and termination fixtures

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-CFG-001 | One entry block with one normal return | Verify under minimal graph model | CFG-001/002/017 | Blocked |
| P1-CFG-002 | Missing entry block or invalid block identity | Reject | CFG-001/002 | Blocked |
| P1-CFG-003 | Multiple blocks or edge kinds outside approved P1-01 subset | Reject or defer according to approved profile | CFG-001/003/004 | Blocked |
| P1-CFG-004 | Direct call with proven normal return | Permit continuation only with explicit proof/contract | GA-06/08/09/13; IR-006; CFG-021 | Blocked |
| P1-CFG-005 | Direct call may diverge | Do not assert normal continuation | GA-08/09/13; IR-006; CFG-021 | Blocked |
| P1-CFG-006 | A call target may panic/throw/unwind or expose a non-normal source exit | Reject from ICP-1; no such source operation/target is admitted and the accepted profile requires validated normal-return evidence | GA-06/09/13; CYR-DEC-GA-CALL-RETURN-001; IR/CFG effect contracts | Blocked |
| P1-CFG-007 | Call graph is acyclic but callee has no normal-return guarantee | Must not infer normal return from acyclicity | GA-08/09/13; IR-006; CFG-021 | Blocked |
| P1-CFG-008 | Unreachable operation/block | Distinguish unreachable from malformed; follow verifier policy | CFG-005/017 | Blocked |
| P1-CFG-009 | Cleanup/Drop required on an exit path | Verify cleanup obligation is represented and discharged | CFG-011; PLACE-013/014 | Blocked |

## 6. Place, ownership and Drop fixtures

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-PLC-001 | Compiler proof says Place/ownership/Drop are non-applicable for exact closed P1-01 inventory | Accept proof only after independent validation | GA-05 D06–D09; PLACE-001/017/018/025 | Blocked |
| P1-PLC-002 | Proof omits a source construct, type or operation in the compilation snapshot | Reject proof as incomplete | PLACE-017/018/025 | Blocked |
| P1-PLC-003 | Proof references stale IR/source snapshot | Reject stale proof | PLACE-018/020/025 | Blocked |
| P1-PLC-004 | Backend scalar carrier is offered as sole proof of no Place/ownership | Reject insufficient evidence | GA-05 D09/D11; PLACE-017/025 | Blocked |
| P1-PLC-005 | Move/borrow/Drop obligation appears despite claimed non-applicability | Reject contradictory proof or route through full Place analysis | PLACE-006/009/013/017/025 | Blocked |
| P1-PLC-006 | Normal exit and non-normal exit cleanup obligations differ | Preserve and verify each exit class | PLACE-013/014; CFG-007/011/021 | Blocked |

## 7. ABI and Smart Passing fixtures

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-ABI-001 | Logical signature is identical under two target profiles | Logical signature identity remains target-independent | ABI-001/002; TYPE-022 | Blocked |
| P1-ABI-002 | Same logical signature classified under selected Windows x64 project profile | Produce versioned physical parameter/result classifications | ABI-003/004/007/008 | Blocked |
| P1-ABI-003 | Unsupported or unknown target ABI profile | Reject physical call emission | ABI-004/007/008 | Blocked |
| P1-ABI-004 | Caller and callee use inconsistent parameter classification | Reject call lowering | ABI-006/007 | Blocked |
| P1-ABI-005 | Return classification disagrees with logical result type | Reject call/return lowering | ABI-001/008; TYPE-022 | Blocked |
| P1-ABI-006 | Classification artifact has stale target/profile/toolchain fingerprint | Reject stale classification | ABI-004/024/025 | Blocked |
| P1-ABI-007 | LLVM calling-convention enum is mistaken for complete project ABI profile | Reject incomplete profile evidence | ABI-003/004 | Blocked |
| P1-ABI-008 | ABI result extraction is assigned to Smart Passing rather than ABI/backend layer | Reject responsibility violation | ABI-008/024/025; SP-031 | Blocked |
| P1-SP-001 | PPP plan contains complete current evidence and passes compiler validator | Accept only if PPP path is owner-approved | SP-010/013/014 | Blocked |
| P1-SP-002 | PPP plan contains unknown, missing, contradictory or stale evidence | Fail closed; do not silently fall back | SP-013/014 | Blocked |
| P1-SP-003 | ABI-only path selected explicitly | Perform mandatory ABI classification without claiming PPP acceptance | ABI-025; SP-010/020 | Blocked |
| P1-SP-004 | PPP attempts to alter logical Type/signature identity | Reject | SP-010/014; TYPE-001/022; ABI-025 | Blocked |
| P1-SP-005 | PPP attempts to own ordinary call-result extraction | Reject unless SP-031 explicitly expands scope | SP-031; ABI-008/024 | Blocked |
| P1-SP-006 | Non-call return/aggregate/closure/task-capture transfer | Defer unless SP-031 explicitly admits the boundary | SP-031 | Blocked |

## 8. Cross-layer invariants and metamorphic tests

These tests validate that independently owned layers do not silently redefine each other's facts.

| Fixture ID | Transformation / comparison | Required invariant | Dependency | Status |
|---|---|---|---|---|
| P1-VER-001 | Change LLVM carrier while preserving logical source/IR signature where target permits | Source and logical IR identity remain unchanged | TYPE-001/028; ABI-001/004 | Blocked |
| P1-VER-002 | Change ABI profile | Logical signature and source typing remain unchanged; physical classification is recomputed | ABI-004/024 | Blocked |
| P1-VER-003 | Mutate IR after Place/ABI/PPP validation | Dependent validation evidence becomes stale unless a specified preservation rule applies | IR-009; PLACE-018/025; ABI-025; SP-014 | Blocked |
| P1-VER-004 | Reorder independent declarations where source rules permit | Name/call semantics remain deterministic | GA-07/14 | Blocked |
| P1-VER-005 | Replace direct callee with another function of same signature | Callee identity changes even if signature remains equal | IR-013; ABI-002/006 | Blocked |
| P1-VER-006 | Replace a proven normal-return callee with an unknown-effect callee | Normal-return proof must be invalidated | IR-006; CFG-021 | Blocked |
| P1-VER-007 | Run target-independent type verifier under multiple target profiles | Target-independent verdict remains invariant | TYPE-029/030 | Blocked |
| P1-VER-008 | Remove source provenance or semantic metadata during optimization | Reject or invalidate downstream evidence that depends on it | IR-012; TYPE-028; PLACE-025 | Blocked |

## 8.1 Evidence producer, validation and lifecycle fixtures — v0.1.1

The following fixtures extend the original 84 scenarios to cover the producer-authority boundaries identified by the Gate B Evidence Producer Authority Matrix (2026-12-25). They remain design proposals. Their expected outcomes are conditional on the cited owner contracts; all are Blocked until those contracts close.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-SEM-019 | Profile-conformance analysis proves complete coverage of the exact source unit and admitted construct inventory | Accept only a typed, snapshot-bound, complete profile verdict; missing construct coverage rejects | AUTH-01; GA-01…GA-16; CYR-DOC-0085 | Blocked |
| P1-SEM-020 | Source Type fact is produced for an exact declaration/expression and references canonical SourceTypeId | Accept only the source type authority's exact identity; LLVM carrier equality cannot substitute | GA-05 D01–D12; CYR-DOC-0025; TYPE-001/006/028/029 | Blocked |
| P1-CFG-010 | Effect/normal-return summary has an explicit producer, callee dependency set and current CFG/call-graph revision | Unknown, missing or stale summary cannot authorize normal continuation | GA-06/08/09/13; CFG-011/021; CYR-DOC-0085 | Blocked |
| P1-PLC-007 | Frontend Profile Conformance Analysis produces PlaceNonApplicability for the complete typed source unit and every role in the accepted ICP-1 applicability catalog | Accept only from the selected producer; reject unknown/unsupported roles, omitted or extra coverage, stale provenance and any Place-dependent construct | CYR-DEC-GATEB-PLACE-NA-001; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0; CYR-DOC-0085/0086 | Blocked |
| P1-PLC-008 | Source Ownership/Drop Cleanup Analysis independently proves no source cleanup obligation across every admitted value, transfer, transitive callee and the single normal source exit | Reject missing value/exit/callee coverage, missing required GA-13 evidence, or any unknown/extra exit; a Place proof cannot satisfy cleanup | CYR-DEC-GATEB-CLEANUP-NA-001; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0; GA-13; CYR-DOC-0027/0083 | Blocked |
| P1-VER-009 | Function VLU validates complete source-unit D09 proof coverage, canonical snapshot compatibility and the separately accepted immutable module-validation context | Reject missing/unknown/conflicting/stale facts atomically; function VLU cannot narrow/reissue D09 proofs or synthesize module context | VLU-OD-01/04/05/06/07/08; CYR-DOC-0088; CYR-DOC-0085/0086; D09 schema v0.3.0 | Blocked |
| P1-IR-016 | Source-to-IR lowering records preserve, approved recompute or explicit invalidate disposition for each consumed source fact | Reject silent fact loss or an unapproved recomputation; verify source/IR mapping and provenance | CYR-DOC-0088; IR-012; TYPE-028 | Blocked |
| P1-VER-010 | Logical IR mutation changes dependencies of a previously accepted IR analysis | Invalidate dependent analysis and preservation claims unless a declared, verified preservation rule applies | OPT decisions; CYR-DOC-0092; IR-009 | Blocked |
| P1-SP-007 | PPP validator receives complete current source/IR/Place/effect/ABI evidence for an explicitly selected route | Accept only the approved PPP route; reject missing, stale or contradictory inputs; no implicit ABI-only fallback | SP-010/013/014/020/031; ABI-025; CYR-DOC-0074 | Blocked |
| P1-ABI-009 | Target ABI profile or data-layout fingerprint changes after call classification | Invalidate target-dependent ABI classification and PPP verdict while preserving target-independent source/logical type identity | ABI-004/024/025; TYPE-029/030; CYR-DOC-0086/0095 | Blocked |

| P1-VER-011 | Edit one source/configuration dependency and rebuild frontend facts under a new snapshot | Invalidate all transitive frontend/VLU facts whose declared dependencies changed; preserve only facts proven independent; reject mixed-snapshot dependency closure; target-only changes must not invalidate source-semantic facts unless a declared semantic dependency says otherwise | SESSION-001/007/008/010/027; FRONT-008/009; VLU-03/04/05/09; CYR-DOC-0085/0086/0088 | Blocked |

Historical note for the v0.1.1 additions: at that time those fixtures did not decide producer authority. Current D09 producer authorities and proof subjects are Accepted by CYR-DEC-GATEB-PLACE-NA-001, CYR-DEC-GATEB-CLEANUP-NA-001 and CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0. The evidence schema remains Proposed, VLU implementation remains Open, and PPP-vs-ABI-only/ABI profile questions remain governed by their separate decisions.

## 9. Required suite layers and future CI jobs

The future suite should be split so a failure identifies the contract boundary:

1. **Lex/Parse:** lexical tokenization, grammar acceptance and deterministic rejection.
2. **Semantic:** declaration collection, name resolution, type identity, call graph and return semantics.
3. **IR Verify:** identity, SSA, operation, terminator, provenance and logical-type validation.
4. **CFG/Effects:** reachability, normal return, divergence, exceptional exits and cleanup.
5. **Place:** Place/ownership facts or proof of non-applicability, including stale-proof rejection.
6. **ABI:** logical signature, profile selection, parameter/result classification and caller/callee agreement.
7. **Smart Passing:** plan validation, evidence invalidation and explicit path selection.
8. **Cross-layer:** mutation, profile-change and identity-separation invariants.
9. **End-to-end source-to-object:** only after Gate A and the necessary Gate B contracts close and implementation is authorized.

Stage 0 bootstrap CI must remain separately labelled. It is not a substitute for any suite above and must not be used to claim that Cyrastra source compiles.

## 10. Gate closure evidence checklist

A layer is ready for implementation only when:
- its canonical decision IDs are Accepted;
- normative clauses exist in the correct owner document;
- fixture expected outcomes are unambiguous and versioned;
- positive, negative and boundary cases exist;
- cross-layer dependencies and invalidation rules are explicit;
- fixture manifests can identify compiler, spec, target and ABI profile versions.

A layer is conformant only after its implemented suite is executed and the run evidence is recorded. Gate closure requires the canonical owner register and gate checklist to say so; this matrix cannot close a gate.

## 11. Current implementation state

- No conformance fixture in this matrix is claimed implemented or passing.
- No source Lexer/Parser, typed source frontend, source-to-IR lowering or source-to-object path is authorized by this document.
- Stage 0 bootstrap infrastructure remains the only completed implementation milestone.
- Compiler implementation progress remains **1/10 (10%)**.

## 8.2 Frontend transactional publication and cycle-safety fixtures — 2026-12-25

| P1-VER-012 | Frontend producer attempts to publish a multi-fact result bundle and fails or is cancelled before completion | Consumers observe either the prior complete publication or no new publication; no partial bundle or mixed-generation dependency closure is visible | FRONT-018/019/020; SESSION-010/027; VLU-03/04/05/09; CYR-DOC-0085/0086/0088 | Blocked |
| P1-VER-013 | Two frontend analyses race to publish results for different snapshot/dependency generations | A stale producer cannot replace or contaminate the current generation; publication and dependency closure remain generation-consistent | FRONT-018/019/020; SESSION-010/027; CYR-DOC-0085/0086 | Blocked |
| P1-CFG-011 | A declared cyclic semantic-analysis dependency is admitted without an approved cycle protocol | Reject scheduling/publication until participating analyses, convergence condition, resource bound and failure behavior are specified by their authorities | FRONT-012/013/014; CYR-DOC-0085; CFG-011/021 | Blocked |
| P1-CFG-012 | An owner-approved iterative analysis reaches its convergence/resource boundary without a valid fixed point | Report the owning analysis failure; do not publish partial or non-converged facts as complete/current, and invalidate dependent candidates | FRONT-012/013/014/018; CYR-DOC-0085; SESSION-010 | Blocked |

This addition is a blocked test-design proposal only; it does not select a transaction mechanism, pass scheduler, fixed-point algorithm, or owner decision.

## 8.3 Semantic producer contract fixtures — 2026-12-25

| P1-SEM-021 | Binding producer emits one result for every required name occurrence with exact SymbolId, declaration scope and source provenance | Accept only total, unambiguous binding results; unresolved/ambiguous states remain explicit and cannot be re-resolved by downstream consumers | GA-06/07/14; AUTH-01; CYR-DOC-0003/0084/0085 | Blocked |
| P1-SEM-022 | Type/operation analysis selects a concrete operation identity for each admitted typed call/expression | Downstream consumers use the exact selected operation and cannot repeat overload/trait/conversion selection or substitute by spelling/signature | GA-04/05/06; TYPE decisions; CYR-DOC-0025/0085 | Blocked |
| P1-CFG-013 | Source CFG producer emits complete source-level blocks, edges, program points and exit classifications for the admitted function body | Verify source CFG identity and semantics independently of IR CFG identities; missing or unsupported exits block dependent effect/ownership facts | GA-09/13; CFG-001…021; CYR-DOC-0026/0085/0091 | Blocked |
| P1-PLC-009 | Ownership analysis is required for an admitted construct but only a profile-level PlaceNonApplicability claim is supplied | Reject the substitution; require actual Place/ownership facts or a separately owner-approved, exact-scope proof route | GA-05 D06–D09; PLACE-001…025; CYR-DOC-0027/0083 | Blocked |
| P1-VER-014 | A producer returns Unknown, Unsupported, Invalid, Stale, Cancelled or InternalFailure for a required fact | Preserve distinct non-success states; none may be normalized to Valid, empty-success or NotApplicable by coordinator/VLU | FRONT-018/019/020; SESSION-010/027; VLU-OD-01…11; CYR-DOC-0085/0086/0088 | Blocked |

These fixtures test producer authority, subject coverage and explicit result states. They do not select producer APIs, pass IDs, schemas or owner decisions.

## 8.4 GA-05 source identity and value-preservation fixtures — 2026-12-25

| P1-SEM-023 | Repeated canonical source type annotations occur under the same approved profile/specification contract | Resolve to the same canonical SourceType identity; spelling is lookup input, not the identity itself | GA-05 D01; CYR-SPEC-P1-01; CYR-DOC-0025/0084 | Blocked |
| P1-SEM-024 | A SourceType identity/fact from an incompatible profile or source-specification generation is supplied to the current compilation | Reject incompatible identity; do not alias or silently reinterpret it across profile generations | GA-05 D01/D11; SESSION-010/027; CYR-DOC-0084/0086 | Blocked |
| P1-IR-017 | An admitted source type maps to a logical IR type and then to different legal backend carriers | Verify source value-domain/operation preservation independently of carrier identity; reject a carrier-only mapping without logical IR semantics | GA-05 D02/D03/D11; TYPE-003/005/028/029; LOWER-002 | Blocked |
| P1-IR-018 | Two source/IR types share layout or ABI compatibility but have distinct semantic identities/equality relations | Reject identity/equality substitution based on layout or ABI compatibility; preserve each relation as a distinct contract | GA-05 D01/D10/D11; TYPE-001/006/007/028; ABI-001/006 | Blocked |
| P1-ABI-010 | The same source/logical signature is classified under a changed target ABI profile | Recompute target-dependent ABI classification only; source type identity and source value domain remain unchanged | GA-05 D02/D11/D12; ABI-004/024/025; SESSION-010/027; TYPE-029 | Blocked |
| P1-PLC-010 | A scalar LLVM carrier is offered as the only evidence for Place/ownership/Drop non-applicability | Reject the inference; require actual Place/ownership facts or a separately owner-approved typed proof for Place and cleanup | GA-05 D09; PLACE-001…025; CYR-DOC-0083/0088/0094 | Blocked |

These scenarios separate source identity, logical IR semantics, physical representation, ABI compatibility and ownership proof. All remain blocked pending owner decisions and executable implementation.

## 8.5 GA-05 parameter, argument, result and ownership fixtures — 2026-12-25

| P1-SEM-025 | A parameter is referenced in the bounded profile; source attempts rebinding, assignment, address-taking, address comparison or implicit borrow | Accept only the owner-approved immutable value-binding form; reject excluded mutations/address/borrow forms; ParameterId remains declaration identity, not physical storage identity | GA-05 D06; GA-14; CYR-DOC-0003/0084/0085 | Blocked |
| P1-IR-019 | A resolved direct call supplies ordered argument values to a callee's parameter list | Verify exact callee identity, arity, ordered argument-to-parameter mapping and logical source type compatibility; physical ABI transport is checked separately | GA-05 D07; GA-06/07/08; IR-004/005; ABI-001/006; CYR-DOC-0088/0095 | Blocked |
| P1-IR-020 | A function returns an admitted parameter reference or direct-call result and backend chooses a target-specific return location | Preserve logical result type and source-expression provenance independently of physical ABI result location/extraction | GA-05 D08; GA-09/13; IR-005/006/012; ABI-004/024; SP-031 | Blocked |
| P1-PLC-011 | A result would expose a source-level borrowed/reference/Place capability, while backend may internally share or materialize storage for an unobservable value | Reject excluded source-visible borrow/reference results; do not reject or reinterpret unobservable backend storage sharing as a source alias contract | GA-05 D08; PLACE-001…025; LOWER-002; ABI-004/024 | Blocked |
| P1-PLC-012 | A consumer receives PlaceNonApplicability evidence but lacks independent CleanupNonApplicability evidence, or vice versa | Reject substitution; require separate proof subjects, authority, completeness and freshness for Place and cleanup applicability | GA-05 D09; PLACE-001…025; FRONT-018/019/020; CYR-DOC-0083/0085/0086 | Blocked |
| P1-VER-015 | Ownership/Drop/cleanup producer analysis is partial, Unknown, Unsupported, Invalid, Stale or InternalFailure, or covers only a subset of admitted operations/exits | Fail closed; do not publish or widen a complete no-ownership/no-cleanup claim from partial or non-success evidence | GA-05 D09; SESSION-010/027; FRONT-018/019/020; VLU-OD-01…11; CYR-DOC-0083/0085/0086/0088 | Blocked |

These scenarios distinguish source-level value semantics, declaration/result provenance, physical ABI transport, Place applicability and cleanup proof. All remain blocked pending owner decisions and executable implementation.

## 8.6 Integrated call, recursion, return and effect fixtures — 2026-12-25

| P1-CALL-001 | A function performs a direct in-unit call with one or more parameter-reference arguments and no nested call expression | Accept under the selected ICP-1 profile only when callee identity, exact arity/type and ordered mapping are validated | GA-05 D07; GA-06/14; CYR-DEC-GA-CALL-RETURN-001; IR-005/013; ABI-006 | Blocked |
| P1-CALL-002 | A direct call contains nested direct-call results as argument expressions | Reject within ICP-1; nested call arguments remain possible only under a separately designed future profile | GA-06/09/13; CYR-DEC-GA-CALL-RETURN-001; IR-005/006; CFG-004/011 | Blocked |
| P1-SEM-026 | A call references a function declared later in the same source unit | Resolve after complete same-unit declaration collection; bind to exact stable declaration identity before graph construction | GA-07/14; CYR-DEC-GA-CALL-RETURN-001; CYR-DOC-0003/0084/0085/0086 | Blocked |
| P1-CALL-003 | Resolved call graph contains a self-cycle, mutual cycle or longer cycle, or graph completeness is unknown | Reject every cycle and refuse acyclicity claims on incomplete, unresolved or stale graphs | GA-07/08/14; CYR-DEC-GA-CALL-RETURN-001; FRONT-018/019/020; SESSION-010/027 | Blocked |
| P1-CFG-014 | A function contains one return whose call callee lacks a valid normal-return summary or may exit exceptionally | Reject/fail closed; neither return count nor acyclicity substitutes for the exact current callee summary | GA-09/13; CYR-DEC-GA-CALL-RETURN-001; IR-004/006; CFG-004/007/011/017 | Blocked |
| P1-CFG-015 | A closed-profile leaf returns a parameter and callers form a complete acyclic graph with only approved single-call return bodies | Accept a profile-scoped structural NormalReturnProof only when every premise is validated, snapshot-bound and current; do not generalize to full Cyrastra | GA-05 D06–D09; GA-06/07/08/09/13; PLACE/CLEANUP; SESSION-010/027 | Blocked |
| P1-CFG-016 | A future profile proposes divergence, exception, unwind, cancellation or cleanup behavior | Reject those constructs in ICP-1; any future profile that admits them requires a separate source/IR/CFG effect and exit contract | GA-13; CYR-DEC-GA-CALL-RETURN-001; IR-004/006/009/014/017; CFG-004/007/011/021 | Blocked |
| P1-VER-016 | A callee body, call edge, source profile, type contract or relevant producer version changes after graph/effect/normal-return evidence was published | Invalidate dependent call graph, cycle, effect and normal-return facts; reject stale evidence and recompute from the compatible snapshot | GA-07/08/13; FRONT-018/019/020; SESSION-010/027; CYR-DOC-0085/0086/0092 | Blocked |

These scenarios trace the accepted ICP-1 GA-06/07/08/09/13 profile. Their execution remains Blocked pending concrete grammar, Gate B effect/CFG evidence contracts, implementation authorization and executable tests.

## 8.7 Stable name identity and diagnostic protocol fixtures — 2026-12-25

| P1-SEM-027 | Two source identifier occurrences resolve to the same declaration under the approved namespace and equality rules | Both bindings reference the same context-valid SymbolId; no downstream textual re-lookup occurs | GA-14; GA-07/15; CYR-DOC-0084/0085/0086 | Blocked |
| P1-SEM-028 | A binding fact or SymbolId from another compilation snapshot, owner context or invalidated revision is consumed | Reject as Foreign/Stale/Invalid; never reinterpret the bare ID in the current snapshot | GA-14; SESSION-010/027; FRONT-018/019/020 | Blocked |
| P1-SEM-029 | Function and parameter declarations share spelling while their references occur in distinct approved lookup categories | Resolve independently only if the owner approves separate namespaces and cross-kind collision; otherwise reject exactly as specified | GA-14; GA-07; GA-15 | Blocked |
| P1-SEM-030 | Source declaration or annotation requests public/exported/external visibility or linkage in the P1-01 source unit | Reject only if GA-15 internal-only source linkage is approved; keep source visibility distinct from backend-generated object symbol names and target linkage | GA-15; GA-01; CYR-DOC-0095 | Blocked |
| P1-LEX-009 | Source contains multibyte UTF-8, supplementary Unicode scalars, tabs, BOM, LF/CRLF/CR or malformed encoding near a diagnostic span | Preserve canonical source byte ranges and convert to display/editor coordinates exactly under the approved encoding/newline/column policy | GA-16; CYR-DOC-0008; CYR-DOC-0084; SourceSpan authority | Blocked |
| P1-VER-017 | A diagnostic is emitted by a producer for a source occurrence in a particular compilation snapshot | Require stable code, phase/producer version, snapshot identity, primary/related provenance and valid source spans | GA-16; CYR-DOC-0008; CYR-DOC-0085/0086 | Blocked |
| P1-VER-018 | Multiple producers emit diagnostics in varying execution/hash/scheduling order for the same compilation | Final diagnostic sequence must be byte-for-byte deterministic under the approved stable ordering tuple and bounded grouping rules | GA-16; CYR-DOC-0008; CYR-DOC-0085 | Blocked |
| P1-VER-019 | Invalid/recovery declaration or unresolved binding reaches call graph, type checking or object emission | Enforce explicit invalid states and phase barriers; no guessed SymbolId or object output from invalid source absent an approved partial-output contract | GA-14/16; CYR-DOC-0084/0085/0088 | Blocked |
| P1-VER-020 | The same semantic failure is produced more than once or rendered in different locales | Deduplicate by stable event/provenance identity and preserve machine code/severity independently of message wording/localization | GA-16; CYR-DOC-0008; CYR-DOC-0085 | Blocked |

These eight scenarios test identity validity, namespace behavior, source-coordinate conversion, diagnostic provenance/order, phase gating and localization-independent identity. They remain proposals and do not select owner options.

## 8.8 End-to-end source-to-COFF vertical-slice simulation fixtures — 2026-12-25

These fixtures compose the existing lexical, semantic, evidence, logical-IR, CFG, ownership, ABI and object-boundary contracts into complete source-to-object scenarios. They are **not executable tests** and do not authorize implementation. They become runnable only after the referenced owner decisions and Gate A/B contracts close.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-E2E-001 | One admitted function has one explicitly typed parameter and returns that parameter; all required source facts are complete and current | Accept source semantics, produce a verified logical function/return, classify the physical ABI under the selected Windows x64 profile, and emit one valid COFF object; no executable or runtime startup artifact is required | GA-01…GA-05; GA-09/13/14/15/16; IR-001/002/004/005; TYPE-001/022/028; CFG-001/002/021; ABI-001/003/004/008; CYR-DOC-0085/0086/0088/0089/0091/0094/0095 | Blocked |
| P1-E2E-002 | Two or more same-unit functions form an acyclic direct-call chain; each call has exact arity/type and parameter-reference arguments; the terminal function returns one of its parameters | Accept only if declaration collection, callee identity, ordered argument mapping, cycle policy, effect/normal-return proof, result provenance and ABI classification all agree; the caller's logical result must trace to the terminal parameter without confusing source value provenance with physical ABI transport | GA-05…GA-09; GA-13/14/15; P1-CALL-001…003; P1-CFG-010/014…016; P1-IR-017…020; P1-VER-006/011/016; ABI-001…009 | Blocked |
| P1-E2E-003 | The call graph is acyclic, but one callee has missing, Unknown, stale or incomplete effect/normal-return evidence | Reject the source-to-object transaction or preserve a non-normal/unknown exit according to the owner-approved effect model; never infer normal return from acyclicity, syntactic return presence or no-Drop evidence alone; emit no object under the fail-closed P1-01 candidate | GA-06…GA-09; GA-13; CFG-010/014…016; P1-VER-009/011/012/013; CYR-DOC-0085/0086/0088/0092 | Blocked |
| P1-E2E-004 | A source unit contains a zero-parameter function and/or zero-argument call | Reject within ICP-1; the accepted non-empty parameter/argument rule ensures every finite acyclic call graph has a parameter-returning leaf | GA-06/07/08/09/13; CYR-DEC-GA-CALL-RETURN-001; GR-AUD-001; P1-PAR-004; P1-CFG-007 | Blocked |

The end-to-end scenarios do not assert that a COFF object has been generated. They define expected future evidence boundaries only. In particular, P1-E2E-001 is the smallest positive vertical slice; P1-E2E-002 exercises transitive result provenance; P1-E2E-003 is a negative safety case; and P1-E2E-004 forces explicit resolution of the known empty-list/terminal-producer contradiction.


## 8.9 Snapshot identity and dependency-scoped compatibility fixtures — 2026-12-25

These fixtures exercise the identity and reuse distinctions proposed for CYR-DOC-0086. They remain Blocked pending owner decisions and an executable compatibility oracle.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-021 | The same source-semantic inputs are compiled under two distinct target contexts; source facts have complete dependency closures that exclude target dimensions | Reuse or recompute target-independent facts only under an explicit compatibility verdict; independently invalidate and recompute ABI/physical results; do not treat target-independent VLU payload as automatic permission to reuse a target-bound acceptance capability | SESSION-001/007/008/010/027; VLU-03/04/05/09; ABI-004/024/025; CYR-DOC-0085/0086/0088/0095 | Blocked |
| P1-VER-022 | Two different sessions/CompilationSnapshotIds request the same fact for a compatible subject and exact complete dependency closure | Permit reuse only when producer/schema version, subject, all transitive dependencies and compatibility relation are independently validated; reject reliance on snapshot-ID equality or path equality alone | SESSION-001/010/012/013/023/027; FRONT-018/019/020; CYR-DOC-0085/0086 | Blocked |
| P1-VER-023 | A declared environment input or backend toolchain identity changes; separately, an undeclared environment input is discovered to affect a reusable result | Invalidate only declared dependents and their transitive consumers; mark results influenced by undeclared inputs non-reusable or reject them; preserve source-semantic facts independent of toolchain/environment | SESSION-007/009/010/012/027; ABI-004/024/025; CYR-DOC-0086/0095 | Blocked |
| P1-VER-024 | A serialized producer result is loaded after its producer schema/semantic version changes or its dependency manifest is incomplete | Reject or explicitly revalidate/migrate only under an approved compatibility contract; missing dependency closure or unsupported producer version must never be treated as a valid cache hit | SESSION-010/012/013/023; FRONT-018/019/020; CYR-DOC-0085/0086/0092 | Blocked |

These fixtures do not choose a hash algorithm, cache scope, serialization format, cross-target VLU capability policy or migration mechanism.


## 8.10 Frontend pass descriptor, access isolation and barrier fixtures — 2026-12-25

These fixtures cover the frontend lifecycle contract proposed for CYR-DOC-0085. They remain Blocked pending owner decisions and executable independent oracles.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-025 | A pass descriptor omits semantic authority, prerequisite, dependency, subject scope or mutation capability required by its declared outputs | Reject registration/scheduling before execution; do not infer permissive defaults or run a pass whose ownership and dependency closure are unknown | FRONT-002/003/005/008; CYR-DOC-0085/0092 | Blocked |
| P1-VER-026 | Two passes execute concurrently with overlapping write scopes or an undeclared read/write dependency | Reject or serialize the conflicting execution; result must match the approved deterministic dependency order and no candidate may publish from a conflicting generation | FRONT-012/018; SESSION-010/027; CYR-DOC-0085/0086 | Blocked |
| P1-VER-027 | A stage barrier is presented with a missing required subject/fact, stale producer generation or mixed-snapshot dependency closure | Reject the barrier and publish no downstream-valid capability; preserve the precise missing/stale/foreign failure state | FRONT-007/017; VLU-OD-01…11; CYR-DOC-0085/0088 | Blocked |
| P1-VER-028 | A producer is cancelled or fails after creating candidate outputs but before publication, while a previous generation may exist | No partial candidate becomes visible; prior generation is retained only if still compatible/current, otherwise consumers see unavailable/stale state | FRONT-018/019; SESSION-010/027; CYR-DOC-0085/0086 | Blocked |

These scenarios do not select a descriptor schema, transaction primitive, concurrency algorithm, stage-barrier API or cache implementation.


## 8.11 Accepted VLU architecture conformance fixtures — 2026-12-25

The following scenarios directly test decisions recorded in CYR-DEC-0088-VLU-001. Their architecture is Accepted, but all fixtures remain Blocked until executable producers and independent oracles exist.

| Fixture ID | Scenario | Expected outcome | Decision | Status |
|---|---|---|---|---|
| P1-VER-029 | A function VLU is assembled without an accepted module-validation context, or its referenced module context becomes stale | Reject/stale the VLU; invalidate every dependent function capability when the shared module context is invalidated | VLU-OD-01/08/11 | Blocked |
| P1-VER-030 | An accepted VLU attempts to access an artifact after its retained snapshot/lifetime token is no longer valid | Access is impossible or rejected safely; no dangling borrowed pointer/span is consumed | VLU-OD-06 | Blocked |
| P1-VER-031 | A P1-01 VLU request would require a separately materialized Frontend IR despite the admitted Typed AST being sufficient | Use the Typed-AST-backed read-only view; reject accidental duplicate representation; require explicit architecture review if a future admitted construct cannot be represented | VLU-OD-02 | Blocked |
| P1-VER-032 | A VLU candidate is consumed before complete acceptance, or validation is cancelled/fails/loses pinned-snapshot compatibility during publication | No Accepted capability is visible; only a complete immutable Accepted verdict may be consumed | VLU-OD-03/07 | Blocked |
| P1-VER-033 | Target ABI classification, physical locations, LLVM carriers or target layout are injected into the target-independent VLU payload | Reject the target-specific contamination; route physical decisions to target/ABI stages; preserve source facts only under explicit snapshot compatibility | VLU-OD-04/09; SESSION-008/027 | Blocked |
| P1-VER-034 | A consumed semantic fact reaches lowering without an explicit Preserve, Recompute or Invalidate disposition | Reject lowering; require a validated per-fact disposition and prohibit silent evidence loss | VLU-OD-10 | Blocked |
| P1-VER-035 | A module-wide declaration/call/effect prerequisite changes while a function VLU remains cached | Invalidate all dependent VLU capabilities according to the explicit module dependency closure; preserve only proven-independent units | VLU-OD-01/08/11; FRONT-008/009/019 | Blocked |

These fixtures do not authorize a concrete VLU API, Typed AST schema, lifetime implementation, partial-build policy or lowering implementation.


## 8.11 Source-to-logical-IR type mapping fixtures — 2026-12-25

These fixtures exercise the bounded mapping architecture accepted by CYR-DEC-TYPE-MAP-001. Concrete source/IR type inventory and mapping entries remain Open; all scenarios are therefore Blocked.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-IR-021 | A lowering request consumes a source type without an explicit mapping applicable to its exact source identity, source-profile authority version and substitution context | Reject the affected VLU/lowering unit; do not infer a mapping from spelling, width, layout, LLVM carrier or ABI class | TM-01/07/08; GA-05; LOWER-002; TYPE-001/003; CYR-DOC-0084/0088/0094 | Blocked |
| P1-IR-022 | Two distinct nominal source types have equal current size/layout or share a candidate logical representation | Preserve source-visible identity/equality distinctions; allow shared logical representation only with an explicit preservation proof and verifier-visible evidence, otherwise keep distinct logical types | TM-02/03/05; TYPE-006/007; CYR-DOC-0025/0088/0089/0094 | Blocked |
| P1-IR-023 | A mapping candidate changes signedness, value domain, overflow/conversion behavior, or silently inserts a conversion while selecting a logical IR type | Reject the mapping; conversions must be source-semantically selected and explicitly represented, never hidden inside type mapping | TM-03/04; GA-05; TYPE-003/005; CYR-DOC-0025/0088/0094 | Blocked |
| P1-IR-024 | The same accepted source/profile/mapping/IR-contract inputs are processed under different target ABI or data-layout contexts | Preserve the target-independent source-to-logical-IR mapping; invalidate/recompute only target-dependent layout, ABI and physical results | TM-06/08; SESSION-008/027; VLU-OD-09; ABI-004/024/025; CYR-DOC-0086/0088/0094/0095 | Blocked |

These fixtures do not choose a concrete primitive mapping, Type ID allocation/interning model, LLVM carrier, target layout, ABI class or source conversion semantics.


## 8.12 Accepted ICP-1 source type core fixtures — 2026-12-25

These abstract, syntax-neutral fixtures test CYR-DEC-GA05-TYPE-CORE-001 and CYR-SPEC-P1-01 v0.2.0 §4.2. They are Blocked because the grammar, semantic frontend and executable conformance harness are not yet authorized/implemented.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-SEM-031 | A type annotation uses exact canonical spelling Int64 under the compatible ICP-1 profile authority generation; another occurrence appears in a parameter/result position | Resolve both to the same semantic source-type identity; identity is not defined by the spelling token or an ephemeral compiler handle | D01; CYR-DEC-GA05-TYPE-CORE-001; CYR-SPEC-P1-01 §4.2; CYR-DOC-0084/0086 | Blocked |
| P1-SEM-032 | A source-type fact reports width, signedness and mathematical domain for ICP-1 Int64 under differing host widths, pointer widths or target triples | Preserve signed fixed-width 64-bit domain −2^63…2^63−1 independently of host/target; reject unsigned, different-width or incomplete metadata | D02; P1-SEM-019/020; CYR-DOC-0025/0084/0088/0094 | Blocked |
| P1-SEM-033 | A frontend/backend path attempts to expose or depend on endianness, two's-complement layout, padding, register/stack/spill location, raw bits or LLVM carrier spelling as source-visible Int64 semantics | Reject the representation-dependent source operation or contaminated semantic fact; source value identity and meaning remain representation-independent | D03; CYR-DEC-TYPE-MAP-001 TM-03/06; CYR-DOC-0088/0094/0095 | Blocked |
| P1-SEM-034 | A type annotation uses Int, Long, a case variant or an unlisted alias spelling in ICP-1 | Reject the spelling before typed IR; no alias is introduced by imports, metadata or internal type interning | D04; GA-14 lexical identity dependencies; CYR-SPEC-P1-01 §4.2 | Blocked |
| P1-SEM-035 | A type checker or lowering path attempts to accept a conversion/promotion/cast/reinterpretation, or treats equal width/value domain/LLVM carrier/ABI class as type compatibility | Accept only exact canonical source-type identity; reject the conversion and never infer source equality from representation or layout | D10; P1-IR-021…024; CYR-DOC-0088/0094 | Blocked |

These fixtures do not authorize a concrete grammar spelling beyond the already accepted type token, arithmetic/overflow semantics, literal typing, conversion semantics, LLVM carrier, ABI class, or executable frontend tests.


## 8.13 Accepted ICP-1 logical transfer semantics fixtures — 2026-12-25

These syntax-neutral fixtures test CYR-DEC-GA05-TRANSFER-001 and CYR-SPEC-P1-01 v0.3.0 §4.5. They remain Blocked until the grammar, semantic frontend, producer evidence and executable conformance harness are approved and implemented.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-SEM-036 | An admitted parameter binding is assigned/rebound, or a source operation attempts to obtain, compare, mutate, retain or export its storage identity | Reject the source operation; parameter references denote immutable logical values only. Backend spills/materialization remain legal when unobservable | D06; CYR-DEC-GA05-TRANSFER-001; CYR-DOC-0083/0084 | Blocked |
| P1-SEM-037 | A call boundary attempts to transfer an argument as a borrow/reference/Place/caller-storage capability, or backend transport chooses registers/stack/indirect materialization without exposing those capabilities | Reject source-level borrow/reference/Place transfer; accept only logical by-value semantics independently of physical transport. Do not infer purity or normal return | D07; GA-06/07/08; CYR-DOC-0088/0089/0095 | Blocked |
| P1-SEM-038 | A return path produces a logical result while physical ABI result extraction/placement or unobservable backend storage sharing differs | Preserve exact source expression/type provenance and logical by-value result; keep ABI transport under CYR-DOC-0095 and outside SP-031; reject source-visible borrow/reference/Place result | D08; GA-09/13; CYR-DOC-0088/0089/0091/0095; SP-031 | Blocked |

These fixtures do not choose concrete syntax, evaluation order, eligible call targets, return-expression inventory, LLVM carrier, ABI class, or D09 proof producer. No source compiler test is implemented or claimed.


## 8.14 Accepted ICP-1 Int64 type-level ownership/Drop fixtures — 2026-12-25

These fixtures test CYR-DEC-GA05-DROP-001 and CYR-SPEC-P1-01 v0.4.0 §4.6. They validate only the exact built-in Int64 type property; they do not prove function-level Place or cleanup non-applicability.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-PLC-013 | The exact canonical ICP-1 Int64 SourceTypeId is used in admitted parameter/value/result roles; verify its source-semantic payload and destruction properties | Accept only the exact built-in Int64 identity/profile generation as containing no embedded reference/ownership payload and no user Drop/per-value source ownership destruction obligation; reject applying the property to wrappers or other types | CYR-DEC-GA05-DROP-001; D01/D02/D06/D07/D08; CYR-DOC-0083/0084 | Blocked |
| P1-PLC-014 | A producer attempts to infer no-ownership/Drop from an LLVM i64 carrier, machine width, scalar category or ABI class without exact source Type identity provenance | Reject the inference; backend representation is not a semantic type authority. Require exact source identity and profile-bound type-property evidence | CYR-DEC-GA05-DROP-001; P1-IR-021…024; CYR-DOC-0088/0094/0095 | Blocked |

These fixtures do not establish PlaceNonApplicability, function-level OwnershipCleanupNonApplicability, complete call-set closure, exceptional cleanup absence, purity or normal return. They do not authorize omitting Place/ownership analysis.


## 8.15 Accepted Place and ownership-cleanup proof producer authorities — 2026-12-25

These fixtures test CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001. They validate producer-authority boundaries only. They do not claim that Gate A's profile inventory or the function-level proofs are complete.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-PLC-015 | Frontend Profile Conformance Analysis attempts to issue PlaceNonApplicability for a complete typed P1-01 subject | Accept only if every declaration, binding, typed operation, call, argument and result is covered by the approved profile/applicability catalog and compatible snapshot; reject syntax-only, partial, unresolved, unsupported or unknown coverage | CYR-DEC-GATEB-PLACE-NA-001; GA-05 D05–D08; GA-06/07/08/09/13; CYR-DOC-0083/0085/0086 | Blocked |
| P1-PLC-016 | A profile subject contains a Place-dependent or storage-observing operation, or the operation's Place applicability is unknown | Do not issue PlaceNonApplicability; reject the construct under the bounded profile or require ordinary Place/ownership facts under a separately approved profile; never let profile conformance manufacture positive Place facts | CYR-DEC-GATEB-PLACE-NA-001; CYR-DOC-0027/0083; PLACE-001…025 | Blocked |
| P1-PLC-017 | Source Ownership/Drop Cleanup Analysis attempts to issue OwnershipCleanupNonApplicability independently of PlaceNonApplicability | Accept only with complete typed value/type/operation/call/exit coverage and exact source type/profile provenance; reject missing callees, unknown ownership effects, partial CFG/exit coverage, or contradictory positive Drop obligations | CYR-DEC-GATEB-CLEANUP-NA-001; CYR-DEC-GA05-DROP-001; CYR-DOC-0027/0083/0085/0086 | Blocked |
| P1-PLC-018 | A consumer attempts to use OwnershipCleanupNonApplicability as proof of no panic, unwind, cancellation, runtime cleanup, effects, divergence or normal return | Reject the inference; source ownership/Drop cleanup proof remains independent from runtime exceptional cleanup, CallEffectSummary and NormalReturnProof | CYR-DEC-GATEB-CLEANUP-NA-001; GA-08/09/13; CYR-DOC-0026/0083/0091 | Blocked |

All four fixtures remain Blocked until the relevant Gate A source inventory, Gate B proof contracts and executable conformance infrastructure are closed and implemented. No Place/ownership analysis is omitted by these test plans.

## 8.16 Accepted ICP-1 D05 type-position and value-expression inventory fixtures — 2026-12-25

These syntax-neutral scenarios trace CYR-DEC-GA05-D05-001 and CYR-SPEC-P1-01 v0.6.0 §4.7. They are design-only and remain Blocked until concrete grammar, dependent call/return decisions and executable frontend tests exist.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-SEM-039 | An ordinary function parameter carries the exact canonical Int64 type annotation | Accept the parameter annotation only when it resolves to the current compatible profile's canonical Int64 SourceType identity | D01/D05; CYR-DEC-GA05-D05-001; CYR-SPEC-P1-01 §4.7 | Blocked |
| P1-SEM-040 | An ordinary function result carries the exact canonical Int64 type annotation | Accept the result annotation only when it resolves to the same exact canonical Int64 identity; ABI representation is not inferred here | D01/D05/D11/D12; CYR-DEC-GA05-D05-001 | Blocked |
| P1-SEM-041 | A type annotation appears on a local, expression, cast, generic argument, aggregate member, field, pattern, pointer/reference or other non-parameter/non-result position | Reject as outside the ICP-1 type-position allowlist; do not normalize it into an admitted annotation | D05; CYR-DEC-GA05-D05-001 | Blocked |
| P1-SEM-042 | A value node is a resolved reference to a parameter in its declaring function | Accept only as an immutable logical value reference; reject address/Place/storage identity semantics | D05/D06/GA-14; CYR-DEC-GA05-D05-001; CYR-DEC-GA05-TRANSFER-001 | Blocked |
| P1-SEM-043 | A value node is the result of one statically resolved direct call | Accept the node kind only after GA-06 and GA-09/13 establish its legal context, call target, result type and effect/normal-return evidence; preserve logical provenance separately from ABI transport | D05/D08; GA-06/07/08/09/13; CYR-DEC-GA05-D05-001 | Blocked |
| P1-SEM-044 | A value node is a literal, operator result, cast, local read, aggregate, field/index, address/reference, control-flow expression, closure, function value, indirect call or nested call result in an argument position | Reject within ICP-1; do not infer admission from the DirectCallResult node kind | D05/D06/D07; GA-06/09/13; CYR-DEC-GA05-D05-001 | Blocked |

These fixtures do not authorize syntax, implementation, parser behavior, call argument evaluation order, normal-return inference, ABI classification or Place/Cleanup proof omission.

## 8.17 Accepted ICP-1 call, return and effect profile fixtures — 2026-12-25

These syntax-neutral scenarios trace CYR-DEC-GA-CALL-RETURN-001 and CYR-SPEC-P1-01 v0.7.0 §5.1. They remain Blocked because concrete grammar, Gate B evidence schemas, implementation authorization and executable tests are not yet available.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-CALL-004 | A direct call supplies one resolved ParameterReference for each target parameter, in declaration order, with exact canonical Int64 identity | Accept and preserve exact positional mapping; reject any arity or source Type identity mismatch | GA-05/06; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-CALL-005 | A call argument is a DirectCallResult or any expression other than a caller ParameterReference | Reject as outside the ICP-1 argument domain; DirectCallResult remains return-position-only | D05; GA-06; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-CALL-006 | A caller targets a function declared later in the same source unit | Accept only after complete declaration collection and exact target resolution | GA-07/14; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-CALL-007 | A function directly calls itself | Reject as a cycle in the complete resolved call graph | GA-08; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-CALL-008 | Two or more functions form a mutual or longer call cycle, including a cycle unreachable from any presumed entry | Reject every cycle in the complete graph; do not restrict validation to reachable functions | GA-07/08; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-CALL-009 | A later-declared callee chain is acyclic and every call uses ordered ParameterReferences | Accept the call graph; preserve declaration identity, ordered argument mapping and compositional result provenance | GA-06/07/08/09; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-CALL-010 | A function has zero parameters or a call supplies zero arguments | Reject within ICP-1; all functions have at least one parameter and exact call arity | GA-09; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-CALL-011 | A function has no return, multiple returns, an additional executable statement or an implicit fallthrough path | Reject; exactly one return is the only executable body operation | GA-09/13; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-CALL-012 | A return operand's exact source Type identity differs from the declared result type | Reject; no conversion, promotion or carrier-based equivalence is permitted | D01/D05/D08/D10; GA-09; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-CALL-013 | A parameter-returning leaf has a complete current declaration/type/body proof | Produce the inductive base normal-return summary with an empty source-effect set | GA-13; CYR-DEC-GA-CALL-RETURN-001; Gate B effect producer contract | Blocked |
| P1-CALL-014 | A function returns a direct-call result and its exact callee has a complete current normal-return summary in the same acyclic snapshot | Accept compositional normal-return/provenance only after validating the exact callee dependency and ordered mapping | GA-06/07/08/09/13; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-CALL-015 | A callee effect/normal-return summary is missing, Unknown, Unsupported, Invalid, Stale, foreign or contradictory | Fail closed; do not infer normal return from one syntactic return or acyclicity alone | GA-13; CYR-DEC-GA-CALL-RETURN-001; CYR-DOC-0085/0086 | Blocked |

These fixtures do not authorize source grammar, effect-summary schema, Place/Cleanup proof omission, CFG/IR representation, ABI classification, Smart Passing or compiler implementation.

## 8.18 Accepted ICP-1 result, local and expression boundary fixtures — 2026-12-25

These syntax-neutral scenarios trace CYR-DEC-GA-EXPR-BOUNDARY-001 and CYR-SPEC-P1-01 v0.9.0 §5.2. They remain Blocked pending concrete grammar, Gate B proof contracts, implementation authorization and executable tests.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-SEM-045 | A function declares Unit, Void, Never, an omitted result type or an inferred result instead of exact canonical Int64 | Reject within ICP-1; every function requires an explicit exact Int64 result annotation | GA-05/10; CYR-DEC-GA-EXPR-BOUNDARY-001 | Blocked |
| P1-SEM-046 | A function body contains a source local declaration, mutable/immutable binding, initialization, assignment or destructuring | Reject; ICP-1 admits no source local declaration or local storage | GA-09/11/13; CYR-DEC-GA-EXPR-BOUNDARY-001 | Blocked |
| P1-SEM-047 | A value expression reads a source local or source temporary | Reject; only current-function ParameterReference and return-position DirectCallResult are admitted | GA-11/12; CYR-DEC-GA-EXPR-BOUNDARY-001 | Blocked |
| P1-SEM-048 | A resolved ParameterReference occurs as a direct-call argument or as the sole return operand | Accept only in those contexts, with immutable logical value semantics and exact source Type identity | D05/D06/D07; GA-06/09/12; CYR-DEC-GA-EXPR-BOUNDARY-001 | Blocked |
| P1-SEM-049 | A resolved DirectCallResult occurs as the sole return operand of its containing function | Accept only after call target, ordered arguments, result type and current normal-return evidence are validated | D05/D08; GA-06/09/12/13; CYR-DEC-GA-CALL-RETURN-001; CYR-DEC-GA-EXPR-BOUNDARY-001 | Blocked |
| P1-SEM-050 | A DirectCallResult appears in a call argument, nested expression or any context other than the sole return operand | Reject within ICP-1; DirectCallResult is return-position-only | D05; GA-06/12; both accepted ICP-1 decisions | Blocked |
| P1-SEM-051 | A literal, operator, cast/conversion, aggregate, field/index, pointer/reference/address operation, dereference, conditional/match/loop, closure, function value or indirect call is used as a value expression | Reject within ICP-1; no expression node kinds outside the closed context map are admitted | D05; GA-12; CYR-DEC-GA-EXPR-BOUNDARY-001 | Blocked |
| P1-SEM-052 | Backend lowering introduces an unobservable temporary, spill or rematerialized machine value without a source local declaration | Permit if semantics-preserving; do not confuse backend storage with source local-variable semantics | GA-11; D06; CYR-DEC-GA-EXPR-BOUNDARY-001; CYR-DOC-0088/0095 | Blocked |

These fixtures do not authorize grammar, source local storage, Place/Cleanup proof omission, backend representation choices, or compiler implementation.

## 8.19 Accepted ICP-1 identity, linkage and minimum diagnostic fixtures — 2026-12-25

These syntax-neutral scenarios trace CYR-DEC-GA14-GA15-GA16-001 and CYR-SPEC-P1-01 v0.10.0 §§5.3–5.4. They remain Blocked pending concrete grammar/lexical contracts, Gate B proof contracts, implementation authorization and executable tests.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-SEM-053 | A function and a parameter have identical spelling, and a call-site function reference and body ParameterReference use that spelling in their respective syntactic categories | Resolve independently in the function and containing-function parameter namespaces; no cross-namespace ambiguity | GA-14; CYR-DEC-GA14-GA15-GA16-001 | Blocked |
| P1-SEM-054 | Two functions in one source unit have identical names | Reject duplicate function declaration; never choose an arbitrary winner or publish a valid binding for the conflict | GA-14; GA-07; GA-16 | Blocked |
| P1-SEM-055 | Two parameters in one function have identical names | Reject duplicate parameter declaration; do not bind references to either duplicate as if unique | GA-14; GA-16 | Blocked |
| P1-SEM-056 | A ParameterReference names a parameter belonging to another function | Reject; parameter lookup is restricted to the containing function | GA-14; D06; CYR-DEC-GA14-GA15-GA16-001 | Blocked |
| P1-SEM-057 | A same-unit call references a function declared later in the source unit | Resolve after whole-unit declaration collection; forward call is eligible if all other call constraints hold | GA-07/14; CYR-DEC-GA-CALL-RETURN-001 | Blocked |
| P1-SEM-058 | A binding fact or declaration identity from another CompilationSnapshotId/SourceUnitId is supplied to current analysis | Reject as stale/foreign; do not reuse or silently rebind the identity | GA-14; CYR-DOC-0086; CYR-DEC-GA14-GA15-GA16-001 | Blocked |
| P1-SEM-059 | A source function requests public/exported/external visibility or an import/cross-unit reference | Reject within ICP-1; all source functions are internal to one source compilation unit | GA-02/15; CYR-DEC-GA14-GA15-GA16-001 | Blocked |
| P1-SEM-060 | A backend maps an internal source function to an object symbol without exposing a public source ABI | Permit only if backend mapping preserves internal-only source visibility; source visibility must not be inferred from COFF spelling/storage class | GA-15; ABI/COFF contracts remain dependencies | Blocked |
| P1-SEM-061 | A source diagnostic is emitted for a specific immutable source snapshot | Diagnostic includes stable category, producer phase, primary span, snapshot/unit provenance and valid related identities only | GA-16; CYR-DEC-GA14-GA15-GA16-001 | Blocked |
| P1-SEM-062 | Identical source/configuration/compiler inputs are analyzed repeatedly with different scheduling or hash iteration order | Produce identical diagnostic categories, spans and ordering; localized wording does not participate in sort identity | GA-16; deterministic diagnostic contract | Blocked |
| P1-SEM-063 | A declaration/AST recovery node is marked invalid but is encountered by binding or call-graph construction | It must not enter valid declaration/binding/call-edge sets; dependent passes stop unless explicitly recovery-aware | GA-14/16; transactional publication and evidence lifecycle contracts | Blocked |
| P1-SEM-064 | A frontend source error or required semantic proof failure exists when COFF output is requested | Suppress object emission; internal compiler failures remain distinct from user source diagnostics | GA-16; Gate B proof validation; CYR-DEC-GA14-GA15-GA16-001 | Blocked |

The fixture set does not approve concrete identifier grammar, SymbolId implementation layout, COFF symbol naming, parser recovery algorithms, diagnostic public code allocation or Gate B proof schemas.

## 8.20 Accepted ICP-1 milestone, source-unit, function and annotation fixtures — 2026-12-25

These syntax-neutral scenarios trace CYR-DEC-GA01-GA04-001 and CYR-SPEC-P1-01 v0.11.0 §5.5. They remain Blocked pending concrete grammar/lexical contracts, Gate B contracts, implementation authorization and executable tests.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-SEM-065 | A successful ICP-1 compilation requests its promised artifact | Emit a Windows x86-64 MSVC/COFF object only; do not imply or emit an executable, process entry, startup or runtime package | GA-01; CYR-DEC-GA01-GA04-001 | Blocked |
| P1-SEM-066 | One compilation invocation contains more than one physical source file in the same source unit | Reject within ICP-1; one physical file is exactly one source compilation unit | GA-02; CYR-DEC-GA01-GA04-001 | Blocked |
| P1-SEM-067 | Source imports, modules, packages, dependency graphs or cross-unit references | Reject/defer within ICP-1; no cross-unit declaration aggregation or resolution | GA-02/14/15; CYR-DEC-GA01-GA04-001 | Blocked |
| P1-SEM-068 | A declaration is not an ordinary free function | Reject within ICP-1; only ordinary free functions are admitted | GA-03; CYR-DEC-GA01-GA04-001 | Blocked |
| P1-SEM-069 | A source unit contains generic, method/receiver, closure/capture, function-value, indirect, overload, async/coroutine, variadic, trait/operator-overload or nested-function forms | Reject within ICP-1; these callable categories are explicit profile exclusions | GA-03/06/12; CYR-DEC-GA01-GA04-001 | Blocked |
| P1-SEM-070 | A function parameter omits its explicit type annotation | Reject within ICP-1; every parameter requires an explicit annotation | GA-04; GA-05 D05; CYR-DEC-GA01-GA04-001 | Blocked |
| P1-SEM-071 | A function result annotation is omitted or inferred | Reject within ICP-1; every function requires an explicit result annotation | GA-04/10; CYR-DEC-GA01-GA04-001; CYR-DEC-GA-EXPR-BOUNDARY-001 | Blocked |
| P1-SEM-072 | A parameter/result/call/return relies on inference, promotion, implicit conversion, cast, reinterpretation or conversion ranking | Reject within ICP-1; exact canonical source Type identity is required | GA-04/05/06/09/10/12; CYR-DEC-GA01-GA04-001 | Blocked |

These fixtures do not authorize a concrete grammar, full-language feature exclusion, executable/runtime pipeline or frontend implementation.

## 8.21 Accepted ICP-1 bounded lexical profile fixtures — 2026-12-25

These syntax/token scenarios trace CYR-DEC-P1-01-LEX-001 and CYR-SPEC-P1-01 v0.12.0 §5.6. They remain Blocked as executable tests because no conforming Lexer/Parser implementation is authorized; the expected lexical contract itself is accepted within ICP-1.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-LEX-010 | Source contains a byte outside ASCII, including a UTF-8 multibyte sequence, malformed UTF-8 or BOM | Reject at the first unsupported byte with a one-byte half-open span; do not normalize or strip | LEX-01/02; CYR-DEC-P1-01-LEX-001 | Blocked |
| P1-LEX-011 | Identifier boundary cases: ASCII letter/underscore start, digit continuation, leading digit, non-ASCII byte | Accept only `[A-Za-z_][A-Za-z0-9_]*`; leading digit/non-ASCII rejected | LEX-06; GA-14; CYR-DEC-P1-01-LEX-001 | Blocked |
| P1-LEX-012 | Exact reserved words, keyword prefixes/suffixes and case variants | Exact full-token matches for `function`, `returns`, `return`, `Int64`; maximal identifier scan; variants remain identifiers | LEX-07; GA-14; CYR-DEC-P1-01-LEX-001 | Blocked |
| P1-LEX-013 | Whitespace bytes: SP, HT, LF, CRLF, standalone CR, NUL, VT and FF | Accept SP/HT/LF/CRLF; reject standalone CR and other controls | LEX-03/08; CYR-DEC-P1-01-LEX-001 | Blocked |
| P1-LEX-014 | Line-ending combinations LF, CRLF and isolated CR | LF/CRLF accepted; CRLF is one logical line break; isolated CR rejected; original bytes unchanged | LEX-03; GA-16; CYR-DEC-P1-01-LEX-001 | Blocked |
| P1-LEX-015 | Admitted and unlisted punctuation | Accept only `(){},:`; reject semicolon and every other punctuation family | LEX-09; CYR-DEC-P1-01-LEX-001 | Blocked |
| P1-LEX-016 | Line, block, nested or documentation comment introducers and bodies | Reject at first introducer byte; no comment is skipped or treated as trivia | LEX-08; CYR-DEC-P1-01-LEX-001 | Blocked |
| P1-LEX-017 | Numeric/string/character literals, operators, assignment, member/index, generic and attribute tokens | Reject as unsupported lexical input; no permissive catch-all token is produced | LEX-10; GA-03/12/15; CYR-DEC-P1-01-LEX-001 | Blocked |
| P1-LEX-018 | First unsupported byte occurs before otherwise valid later source | Emit one lexical error at first offending byte, stop lexing, suppress parser invocation and COFF output | LEX-11; GA-16; CYR-DEC-P1-01-LEX-001 | Blocked |
| P1-LEX-019 | EOF after a final identifier/punctuation token and EOF on empty input | Flush final token; emit implicit zero-width EOF span `[N,N)`; empty-unit parse validity remains undecided | LEX-11; GR-AUD-007; CYR-DEC-P1-01-LEX-001 | Blocked |
| P1-LEX-020 | Token/error spans around accepted LF/CRLF and rejected input | Preserve original source bytes and exact half-open byte offsets; no newline normalization or direct display-column inference | LEX-03/04/05; GA-16; CYR-DEC-P1-01-LEX-001 | Blocked |

All fixtures remain design-only. This decision does not approve parser productions, parser recovery, empty-source validity, user-facing columns or a Lexer/Parser implementation.

## 8.22 Accepted ICP-1 concrete grammar and parser-boundary fixtures — 2026-12-25

These scenarios trace CYR-DEC-P1-01-GRAMMAR-001 and CYR-SPEC-P1-01 v0.13.0 §§3.4–3.5. The expected grammar outcome is accepted; every fixture remains Blocked as an executable test because Lexer/Parser implementation is not authorized.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-PAR-010 | One ordinary function with one Int64 parameter and parameter-reference return | Parse successfully through EOF | GA-01…GA-04/09/10; CYR-DEC-P1-01-GRAMMAR-001 | Blocked |
| P1-PAR-011 | Function returns a same-unit direct call to a function declared later | Parse successfully; semantic resolution permits the forward call, subject to exact GA-06…GA-14 constraints | GA-06/07/08/09/14; CYR-DEC-P1-01-GRAMMAR-001 | Blocked |
| P1-PAR-012 | Empty source file | Reject at EOF because SourceFile requires one or more FunctionDeclarations | GR-AUD-007; CYR-DEC-P1-01-GRAMMAR-001 | Blocked |
| P1-PAR-013 | Empty parameter/argument list or trailing comma | Reject; ParameterList and ArgumentList are non-empty and have no trailing comma | GA-06/09; CYR-DEC-P1-01-GRAMMAR-001 | Blocked |
| P1-PAR-014 | Required token is missing at EOF | Emit one syntax error with zero-width primary span `[N,N)`; stop parsing | GA-16; CYR-DEC-P1-01-GRAMMAR-001 | Blocked |
| P1-PAR-015 | Unexpected token remains after the final complete function | Reject because parser must consume EOF; span the unexpected token | CYR-DEC-P1-01-GRAMMAR-001 | Blocked |
| P1-PAR-016 | First syntax error followed by additional malformed source | Stop at the first syntax error; do not recover, publish partial AST or invoke semantic passes | GA-16; CYR-DEC-P1-01-GRAMMAR-001 | Blocked |
| P1-PAR-017 | Multiple function declarations are adjacent with no semicolon/newline separator | Parse each function by its closing brace and continue with the next `function` token | GA-02/07/15; CYR-DEC-P1-01-GRAMMAR-001 | Blocked |
| P1-PAR-018 | Semicolon or comment introducer appears in source | Lexical failure under LEX-08/09; parser is not invoked | CYR-DEC-P1-01-LEX-001; CYR-DEC-P1-01-GRAMMAR-001 | Blocked |

Accepted positive source examples (parse-level only):

```cyrastra
function identity(value: Int64) returns Int64 { return value }
```

```cyrastra
function relay(value: Int64) returns Int64 { return pass(value) }
function pass(value: Int64) returns Int64 { return value }
```

The second example exercises a forward call and is acyclic. These examples do not prove semantic/IR/ABI conformance or authorize implementation. All scenarios remain design-only.

## 12. Changelog

- **0.2.18 — 2026-12-25:** Adds P1-PAR-010…018 for the accepted concrete ICP-1 grammar and fail-fast parser boundary; updates authority to v0.13.0. Retains all 227 prior IDs; total 236 unique scenarios, all Blocked. Previous v0.2.17 retained unchanged.
- **0.2.17 — 2026-12-25:** Adds P1-LEX-010…020 for the accepted bounded ICP-1 lexical profile and updates authority to v0.12.0. Retains all 216 prior IDs; total 227 unique scenarios, all Blocked. Previous v0.2.16 retained unchanged.
- **0.2.16 — 2026-12-25:** Adds P1-SEM-065…072 for accepted ICP-1 GA-01/02/03/04 milestone, source-unit, function and annotation boundaries; updates authority to v0.11.0. Retains all 208 prior IDs; total 216 unique scenarios, all Blocked. Previous v0.2.15 retained unchanged.
- **0.2.15 — 2026-12-25:** Adds P1-SEM-053…064 for accepted ICP-1 GA-14/15 and the minimum GA-16 diagnostic contract; updates authority to v0.10.0. Retains all 196 prior IDs; total 208 unique scenarios, all Blocked. Previous v0.2.14 retained unchanged.
- **0.2.14 — 2026-12-25:** Adds P1-SEM-045…052 for the accepted ICP-1 GA-10/11/12 result, local and expression boundaries; updates authority to v0.9.0. Retains all 188 prior IDs; total 196 unique scenarios, all Blocked. Previous v0.2.13 retained unchanged.
- **0.2.13 — 2026-12-25:** Reconciles legacy call/semantic/CFG fixtures with the accepted ICP-1 call/return/effect profile and updates the authority baseline to v0.8.1. Adds no fixture IDs; retains 188 unique scenarios, all Blocked pending grammar, Gate B evidence contracts, authorization and executable tests. Previous v0.2.12 retained unchanged.
- **0.2.12 — 2026-12-25:** Reconciles legacy scope/semantic/call fixtures with the accepted GA-06/07/08/09/13 profile and updates the authority baseline to v0.8.0. Adds no fixture IDs; retains 188 unique scenarios, all Blocked pending grammar, Gate B evidence contracts, authorization and executable tests. Previous v0.2.11 retained unchanged.
- **0.2.11 — 2026-12-25:** Added P1-CALL-004…015 for the accepted bounded ICP-1 call/return/effect profile, including ordered parameter-only arguments, forward calls, full-graph cycle rejection, non-empty parameter lists, one-return bodies and fail-closed normal-return evidence. Retained all 176 prior IDs; total 188 unique scenarios. All 188 remain Blocked; no executable tests or implementation are claimed.
- **0.2.10 — 2026-12-25:** Added P1-SEM-039…044 for the accepted bounded ICP-1 D05 type-position and value-expression inventory. Retained all 170 prior IDs; total 176 unique scenarios. All 176 remain Blocked; no executable tests or implementation are claimed.
- **0.2.9 — 2026-12-25:** Added P1-PLC-015…018 for the accepted PlaceNonApplicability and OwnershipCleanupNonApplicability producer-authority decisions, complete typed subject coverage, rejection of Place-dependent constructs, and separation from runtime exceptional cleanup/effect/normal-return proofs. Retained all 166 prior IDs; total 170 unique scenarios. All 170 remain Blocked; no executable tests or implementation are claimed.
- **0.2.8 — 2026-12-25:** Added P1-PLC-013/014 for the accepted exact ICP-1 Int64 no-ownership-payload/no-user-Drop type property and rejection of backend-carrier heuristics. Retained all 164 prior IDs; total 166 unique scenarios. All 166 remain Blocked; no function-level Place/cleanup proof or implementation is claimed.
- **0.2.7 — 2026-12-25:** Added P1-SEM-036…038 for accepted bounded D06/D07/D08 logical parameter binding, argument transfer and result/provenance semantics. Retained all 161 prior IDs; total 164 unique scenarios. All 164 remain Blocked; no executable tests or implementation are claimed.
- **0.2.6 — 2026-12-25:** Added P1-SEM-031…035 for accepted ICP-1 D01/D02/D03/D04/D10 type-core decisions: canonical identity, signed mathematical domain, representation opacity, empty alias set and exact-identity/no-conversion policy. Retained all 156 prior IDs; total 161 unique scenarios. All 161 remain Blocked; no executable tests or implementation are claimed.
- **0.2.5 — 2026-12-25:** Added P1-IR-021…024 for explicit source-type mapping coverage, preservation of nominal distinctions, prohibition of implicit conversion in mapping, and target-independent mapping across ABI/layout contexts. Retained all 152 prior IDs; total 156. All 156 scenarios remain Blocked; accepted architecture does not establish concrete type semantics, executable tests or implementation.
- **0.2.4 — 2026-12-25:** Added P1-VER-029…035 for function/module-context binding, retained snapshot lifetime, Typed-AST-backed representation, atomic VLU acceptance, target-independent payload, per-fact lowering disposition and module-context invalidation. Retained all 145 prior IDs; total 152. All 152 scenarios remain Blocked; architecture decisions do not constitute implementation or passing evidence.
- **0.2.3 — 2026-12-25:** Added P1-VER-025…028 for incomplete pass descriptors, conflicting concurrent access, incomplete/stale stage-barrier inputs and cancelled/failed producer candidate publication. Retained all 141 prior IDs; total 145. All 145 scenarios remain Blocked; no test implementation, owner decision or implementation authorization added.
- **0.2.2 — 2026-12-25:** Added P1-VER-021…024 for target-independent fact reuse across target contexts, cross-session compatibility, environment/toolchain dependency changes and producer/schema/dependency-manifest compatibility. Retained all 137 prior IDs; total 141. All 141 scenarios remain Blocked; no test implementation, owner decision or implementation authorization added.
- **0.2.1 — 2026-12-25:** Corrected the version history after the 0.2.0 vertical-slice addition. Records P1-E2E-001…004 and the 137-scenario total explicitly; retains all prior fixture IDs and statuses. All 137 scenarios remain Blocked; no test implementation, owner decision or implementation authorization added.
- **0.2.0 — 2026-12-25:** Added P1-E2E-001…004 to compose the minimal source-to-COFF vertical slice, acyclic call-chain result provenance, unknown/stale normal-return evidence and empty-list/terminal-producer contradiction. Retained all 133 prior IDs; total 137. All 137 scenarios remain Blocked; no test implementation, owner decision or implementation authorization added.

- **0.1.8 — 2026-12-25:** Added P1-SEM-027/028/029, P1-LEX-009 and P1-VER-017/018/019/020 for resolved declaration identity, cross-snapshot/stale identity rejection, namespace collisions, source-coordinate conversion, diagnostic provenance/determinism, invalid-state barriers and stable event identity. Retained all 124 prior IDs; total 132. All remain Blocked.
- **0.1.7 — 2026-12-25:** Added P1-CALL-001/002, P1-SEM-026, P1-CALL-003, P1-CFG-014/015/016 and P1-VER-016 for parameter-only versus nested-call arguments, forward declaration resolution, complete cycle rejection, normal-return proof boundaries, explicit effect/exit representation and evidence invalidation. Retained all prior IDs; total 124. All remain Blocked.
- **0.1.6 — 2026-12-25:** Added P1-SEM-025, P1-IR-019/020, P1-PLC-011/012 and P1-VER-015 for parameter binding/storage identity, ordered logical argument mapping, result provenance vs ABI transport, source-visible result aliasing, independent Place/Cleanup applicability and fail-closed ownership/cleanup evidence. Retained all prior IDs; total 116. All remain Blocked.
- **0.1.5 — 2026-12-25:** Added P1-SEM-023/024, P1-IR-017/018, P1-ABI-010 and P1-PLC-010 for source type identity scope, profile compatibility, value-domain preservation, identity/equality separation, target-only ABI invalidation and rejection of scalar-carrier ownership heuristics. Retained all prior IDs; total 110. All remain Blocked.
- **0.1.4 — 2026-12-25:** Added P1-SEM-021/022 for total binding and selected-operation producer contracts, P1-CFG-013 for source CFG identity/completeness, P1-PLC-009 to prevent substituting profile non-applicability for required ownership facts, and P1-VER-014 for distinct non-success producer states. Retained all prior IDs; total 104. All remain Blocked.
- **0.1.3 — 2026-12-25:** Added P1-VER-012/013 for atomic frontend publication and stale concurrent producer rejection, plus P1-CFG-011/012 for explicit cycle admission and fail-closed convergence/resource boundaries. Retained all prior fixture IDs; total 99. All remain Blocked; no implementation or owner decision added.
- **0.1.2 — 2026-12-25:** Added P1-VER-011 for frontend dependency invalidation, mixed-snapshot rejection and preservation of target-independent semantic facts. Retained all 94 prior IDs; total 95 scenarios. All remain Blocked; no implementation or owner decision added.
- **0.1.1 — 2026-12-25:** Added ten blocked scenarios for profile/type fact completeness, effect proof provenance, independent Place/Cleanup non-applicability, atomic VLU rejection, lowering dispositions, post-IR invalidation, PPP input validation and ABI-profile invalidation. Original fixture IDs retained. No test code or normative decisions added.
- **0.1.0 — 2026-12-24:** Initial traceable fixture plan for P1-01 source, IR, CFG, Place, ABI, Smart Passing and cross-layer contracts. No test code or normative decisions added.


## 10. D09 proof-scope conformance families — design-only

The following scenarios trace CYR-DEC-P1-01-D09-PROOF-SCOPE-001. They are test-design obligations, not executable tests. Every scenario remains Blocked until Gate B schemas, validators and implementation are approved.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-PLC-019 | Place proof includes every function declaration/signature and every immutable parameter binding identity | Accept proof only with complete subject and preserved Symbol/Parameter/SourceType provenance | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 | Blocked |
| P1-PLC-020 | Place proof covers every ParameterReference and its value-read role | Reject missing reference occurrence or substitution of SSA identity for source binding identity | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 | Blocked |
| P1-PLC-021 | Place proof covers every direct callee, call edge and ordered argument/formal mapping | Reject unresolved, foreign, stale or incomplete callee/argument dependency | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 | Blocked |
| P1-PLC-022 | Place proof covers every DirectCallResult and return operand | Reject missing result provenance or source-type mismatch | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 | Blocked |
| P1-PLC-023 | Place proof rejects an unclassified or Place-dependent typed operation | Reject proof when any member lacks an explicit catalog disposition | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 | Blocked |
| P1-PLC-024 | Place proof binds exact profile generation and immutable source snapshot | Reject cross-snapshot, stale-profile or changed-source evidence | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 | Blocked |
| P1-PLC-025 | Cleanup proof covers every parameter value at function entry and every reference occurrence | Reject omitted value occurrence or type-level-only proof | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 | Blocked |
| P1-PLC-026 | Cleanup proof covers every ordered argument transfer and transitive callee | Reject omitted call edge, formal position or callee cleanup dependency | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 | Blocked |
| P1-PLC-027 | Cleanup proof covers every DirectCallResult and returned value transfer | Reject missing call-result/return value coverage | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 | Blocked |
| P1-PLC-028 | Cleanup proof covers the single normal source exit for every function | Reject missing function exit or incomplete source execution coverage | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 | Blocked |
| P1-PLC-029 | Cleanup proof consumes exact Int64 no-Drop property plus complete operation inventory | Reject same-carrier non-Int64 type, hidden ownership payload or unsupported operation | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 | Blocked |
| P1-PLC-030 | Place and cleanup proof results remain independent | Reject use of Place proof as cleanup proof or cleanup proof as Place proof | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 | Blocked |
| P1-PLC-031 | Runtime exceptional cleanup remains outside D09 source cleanup result | Reject claim that no-Drop proves absence of panic/unwind/cancellation/runtime cleanup | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 | Blocked |
| P1-PLC-032 | Any relevant source/type/call/exit/profile mutation invalidates both affected proofs | Reject stale evidence after mutation or unknown-impact transformation | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001 | Blocked |


## 11. D09 scope decision update

The applicability inventory and proof subjects are accepted by CYR-DEC-P1-01-D09-PROOF-SCOPE-001. The two proof families remain independent; evidence schemas, validator contracts, proof issuance and implementation are still open. No fixture has been executed.


- **0.2.19 — 2026-12-25:** Adds 14 D09 Place/Cleanup proof-scope scenarios (P1-PLC-019…P1-PLC-032), all Blocked. Records the accepted applicability/coverage boundary without claiming proof implementation or issuance. Total unique fixture IDs: 250.


## 12. D11 type identity and mapping conformance families — design-only

These scenarios trace CYR-DEC-P1-01-D11-TYPE-IDENTITY-001. All remain Blocked until registry, mapping, VLU and IR verifier implementations exist.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-SEM-073 | Canonical Int64 annotation resolves to the exact SourceTypeId tuple | Accept only (CYR-SPEC-P1-01, ICP-1, generation 1, BuiltinInt64) | D01/D10/D11; CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 | Blocked |
| P1-SEM-074 | SourceTypeId remains stable across compatible snapshots while semantic generation is unchanged | Accept equal type identity but require independent snapshot-bound mapping/evidence | D01/D10/D11; CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 | Blocked |
| P1-SEM-075 | Changed source type authority generation does not reuse the prior SourceTypeId implicitly | Reject stale/incompatible generation without an explicit compatibility relation | D01/D10/D11; CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 | Blocked |
| P1-SEM-076 | Logical Int64 lowering uses the exact P1-01 signed-64 LogicalIRTypeId | Accept only the registered CYR-DOC-0094 catalog generation/key | D01/D10/D11; CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 | Blocked |
| P1-SEM-077 | SourceTypeId and LogicalIRTypeId are not interchangeable | Reject cross-domain IDs even if represented by equal-width integers | D01/D10/D11; CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 | Blocked |
| P1-SEM-078 | Duplicate type key is registered with a conflicting descriptor | Reject registry conflict; never create a second meaning for one key | D01/D10/D11; CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 | Blocked |
| P1-SEM-079 | Int64 mapping rule is versioned independently from source and logical type generations | Reject missing, stale or mismatched mapping rule version | D01/D10/D11; CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 | Blocked |
| P1-SEM-080 | Target triple or ABI profile changes while source and logical type generations remain unchanged | Preserve target-independent mapping result; invalidate target-dependent ABI/layout/PPP results | D01/D10/D11; CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 | Blocked |
| P1-SEM-081 | Mapping preserves the exact signed mathematical Int64 domain and source provenance | Reject changed signedness/domain or lost source identity provenance | D01/D10/D11; CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 | Blocked |
| P1-SEM-082 | Mapping is inferred only from LLVM i64 carrier or ABI class without the explicit rule | Reject carrier/ABI heuristic; require the exact approved mapping entry | D01/D10/D11; CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 | Blocked |


## 13. D11 decision update

The exact ICP-1 SourceTypeId and LogicalIRTypeId tuple schemas and the Int64-to-signed-64 logical IR mapping entry are accepted. These fixtures remain design-only; no registry, mapping implementation or test execution is claimed.

- **0.2.20 — 2026-12-25:** Adds 10 D11 identity/mapping scenarios P1-SEM-073…082; all Blocked. Updates authority baseline to CYR-SPEC-P1-01 v0.15.0. Total unique fixture IDs: 260.


## 14. D12 Windows x64 ABI and route conformance families — design-only

These scenarios trace CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001. They remain Blocked until source-to-IR call lowering, ABI classification, frame/unwind emission and independent caller/callee validation are implemented.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-ABI-011 | Exact ICP-1 target descriptor selects the versioned Windows x64 Microsoft x64 ABI profile | Accept only x86_64-pc-windows-msvc, COFF and the exact project ABI profile ID/version | D12; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 | Blocked |
| P1-ABI-012 | One Int64 argument is classified by position into RCX | Accept position 1 in RCX | D12; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 | Blocked |
| P1-ABI-013 | Two through four Int64 arguments preserve positional RCX/RDX/R8/R9 mapping | Accept exact one-based positional register mapping | D12; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 | Blocked |
| P1-ABI-014 | Five or more Int64 arguments place positions 5+ in the outgoing stack argument area | Accept stack classification with 8-byte argument-slot alignment | D12; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 | Blocked |
| P1-ABI-015 | Every call reserves the required 32-byte shadow/home area | Reject missing or undersized home space | D12; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 | Blocked |
| P1-ABI-016 | Outgoing call frame satisfies the Microsoft x64 stack-alignment rule | Reject misaligned call boundary or invalid prolog/epilog stack state | D12; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 | Blocked |
| P1-ABI-017 | Signed-64 logical result uses the scalar RAX return form | Accept direct RAX result; reject hidden result pointer for this profile | D12; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 | Blocked |
| P1-ABI-018 | Caller and callee use the same exact ABI profile identity and version | Reject profile mismatch across one call boundary | D12; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 | Blocked |
| P1-ABI-019 | Logical signed-64 type lowers through LLVM i64 without erasing source/logical signedness identity | Reject use of LLVM i64 as a SourceTypeId or LogicalIRTypeId | D12; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 | Blocked |
| P1-ABI-020 | The ABI-only route handles ICP-1 direct calls without a PPP artifact | Accept only explicit ABI-only route with independent ABI validation | D12; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 | Blocked |
| P1-ABI-021 | A no-call route is proposed despite accepted same-unit direct-call syntax | Reject the no-call route for ICP-1 | D12; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 | Blocked |
| P1-ABI-022 | A failed ABI classification silently falls back to PPP or another convention | Reject implicit route switching; fail closed | D12; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 | Blocked |
| P1-ABI-023 | Generated functions respect volatile/nonvolatile register obligations | Reject caller/callee code that violates platform register preservation | D12; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 | Blocked |
| P1-ABI-024 | Non-leaf/frame-adjusting COFF functions omit required platform unwind metadata | Reject object emission when required pdata/xdata is missing or invalid | D12; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 | Blocked |
| P1-ABI-025 | Variadic, indirect, foreign, aggregate or floating-point calls enter the bounded profile | Reject as unsupported by the exact ICP-1 ABI profile | D12; CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 | Blocked |


## 15. D12 decision update

The Microsoft x64 Int64 ABI profile and explicit ABI-only route are accepted for ICP-1. Smart Passing is not required for this trivial scalar boundary; its package architecture remains available for future profiles with genuine physical strategy choices. No-call is rejected because direct calls are part of ICP-1. All ABI fixtures remain design-only.

- **0.2.21 — 2026-12-25:** Adds 15 D12 Windows x64 ABI/route scenarios P1-ABI-011…025; all Blocked. Updates authority baseline to CYR-SPEC-P1-01 v0.16.0. Total unique fixture IDs: 275.


## 16. D09 proof schema and validation contract scenarios — design-only

These fixtures trace the proposed [D09 Proof Evidence Schema and Validation Contract](Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.0.md). They remain Blocked until CYR-DOC-0085/0086/0088 close the hosting contracts and compiler producers/validators are implemented.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-D09-SCH-001 | Place evidence envelope identifies exact schema, producer authority, snapshot and source unit | Accept only the authorized Place producer and exact compatible subject | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; D09 evidence schema proposal v0.1.6 | Blocked |
| P1-D09-SCH-002 | Cleanup evidence envelope is independent and identifies its own producer/schema | Reject reuse of Place schema or producer identity for cleanup | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; D09 evidence schema proposal v0.1.0 | Blocked |
| P1-D09-SCH-003 | Place coverage manifest enumerates every required declaration and operation role | Accept exact one-to-one coverage derived from the complete typed source unit | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; D09 evidence schema proposal v0.1.0 | Blocked |
| P1-D09-SCH-004 | Place coverage omits, duplicates or adds a role not in the typed subject | Reject proof as Partial, Invalid or Conflicting; never Established | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; D09 evidence schema proposal v0.1.0 | Blocked |
| P1-D09-SCH-005 | Place producer reports an unknown applicability role or an excluded Place-dependent construct | Reject the non-applicability route | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; D09 evidence schema proposal v0.1.0 | Blocked |
| P1-D09-SCH-006 | Cleanup coverage enumerates parameter-entry, reads, ordered arguments, call results, returns and exits | Accept only complete value/transfer/exit coverage | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; D09 evidence schema proposal v0.1.0 | Blocked |
| P1-D09-SCH-007 | Cleanup proof relies only on the Int64 no-Drop type property without operation/transfer analysis | Reject as insufficient evidence | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; D09 evidence schema proposal v0.1.0 | Blocked |
| P1-D09-SCH-008 | Call-returning function lacks required GA-13 compositional normal-return evidence | Reject cleanup proof as Missing/Unknown dependency | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; D09 evidence schema proposal v0.1.0 | Blocked |
| P1-D09-SCH-009 | Cleanup proof omits a transitive same-unit callee or ordered formal mapping | Reject as incomplete coverage | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; D09 evidence schema proposal v0.1.0 | Blocked |
| P1-D09-SCH-010 | A second, exceptional or unknown source ownership exit appears in ICP-1 | Reject cleanup proof; accepted single-normal-exit scope no longer applies | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; D09 evidence schema proposal v0.1.0 | Blocked |
| P1-D09-SCH-011 | Place proof is supplied where OwnershipCleanupNonApplicability is required, or conversely | Reject proof-family substitution | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; D09 evidence schema proposal v0.1.0 | Blocked |
| P1-D09-SCH-012 | Evidence uses stale schema, producer version, profile, source snapshot or dependency closure | Reject as Stale or incompatible; recompute under current authority | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; D09 evidence schema proposal v0.1.0 | Blocked |
| P1-D09-SCH-013 | Partial, Unknown, Unsupported, Cancelled, InternalFailure or Conflicting evidence is marked Established | Reject invalid positive status | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; D09 evidence schema proposal v0.1.0 | Blocked |
| P1-D09-SCH-014 | Target-only ABI profile change invalidates a D09 source-semantic proof without a declared target dependency | Reject gratuitous invalidation; preserve D09 while invalidating target-dependent ABI results | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; D09 evidence schema proposal v0.1.0 | Blocked |
| P1-D09-SCH-015 | VLU receives D09 proofs from different snapshots or incomplete source-unit subjects | Reject lowering readiness atomically | D09; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; D09 evidence schema proposal v0.1.0 | Blocked |


## 17. D09 schema proposal update

The accepted D09 proof subject is now accompanied by a non-normative evidence schema/validation proposal. Place and cleanup remain independent producer results; the proposal defines common snapshot/provenance envelope, family-specific role coverage, explicit failure states, independent VLU validation and conservative invalidation. It does not approve serialization, ID encodings, cache keys, APIs, implementation or proof issuance.

- **0.2.22 — 2026-12-25:** Adds 15 D09 schema/coverage/VLU scenarios P1-D09-SCH-001…015; all Blocked. Updates authority baseline to CYR-SPEC-P1-01 v0.17.0. Total unique fixture IDs: 291.


## 18. D09 producer/validator state separation

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-D09-SCH-016 | Immutable producer outcome is mutated to Stale after a dependency changes, rather than external validator freshness being updated | Reject mutation of the proof record; issue a separate Stale validation verdict and invalidate dependent VLU acceptance | D09 evidence schema proposal v0.1.1; CYR-DOC-0085/0086/0088 | Blocked |

- **0.2.23 — 2026-12-25:** Refines D09 schema references to v0.1.1, adds P1-D09-SCH-016 for immutable proof versus external freshness state, and updates source authority baseline to v0.18.0. Total unique fixture IDs: 298, all Blocked.


## 19. D09 source-unit proof scope under function-scoped VLU

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-D09-SCH-017 | A function-scoped VLU narrows or reissues a complete source-unit D09 proof as a function-local proof | Reject narrowing/reissuance; retain parent SourceUnitId/module context and validate exact function membership in full source-unit coverage | D09 evidence schema proposal v0.1.2; VLU-01; CYR-DOC-0085/0086/0088 | Blocked |

- **0.2.24 — 2026-12-25:** Adds P1-D09-SCH-017 for source-unit proof scope under function-scoped VLU; updates D09 proposal reference to v0.1.2 and source authority baseline to v0.19.0. Total unique fixture IDs: 292, all Blocked.


## 20. D09 function VLU, module context and canonical unit identity

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-D09-SCH-018 | Function VLU is presented without the separately Accepted module-validation context required by VLU-OD-01/08 | Reject VLU acceptance; D09 unit-level proofs cannot substitute for module-wide declaration/binding/call premises | CYR-DEC-0088-VLU-001 v0.2.0; D09 schema v0.1.6; CYR-DOC-0085/0088 | Blocked |
| P1-D09-SCH-019 | Function VLU combines D09 Place, D09 Cleanup and module-context results from different publication generations or incompatible snapshot/dependency closures | Reject atomically; publish no Accepted VLU capability | VLU-OD-04/05/06/07/08; D09 schema v0.1.6; CYR-DOC-0085/0086/0088 | Blocked |
| P1-D09-SCH-020 | D09 proof invents a SourceUnitId not defined by the canonical CYR-DOC-0086 identity contract | Reject the competing identity; require an opaque reference resolving through the 0086-owned canonical unit identity | D09 schema v0.1.3; SESSION-001; CYR-DOC-0086 | Blocked |

- **0.2.25 — 2026-12-25:** Adds P1-D09-SCH-018…020 for the accepted function-VLU/module-context dependency, atomic generation consistency and 0086-owned unit identity. Updates source baseline to v0.20.0 and D09 proposal to v0.1.3. Total unique fixture IDs: 295, all Blocked.


## 21. D09 canonical unit identity ownership wording correction

No new fixture is added in this revision. Existing P1-D09-SCH-020 continues to test that the D09 proof does not invent an identity absent from the CYR-DOC-0086 canonical contract. D09 schema v0.1.4 clarifies that 0086 owns the mapping while SESSION-001 leaves exact identity representation open.

- **0.2.26 — 2026-12-25:** Reconciles D09 schema v0.1.4 and source authority v0.21.0; corrects the historical v0.2.23 fixture-count entry to 291. Total unique fixture IDs remain 295, all Blocked.


## 22. D09 canonical snapshot, producer-result and publication-generation identity

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-D09-SCH-021 | D09 introduces a locally named/encoded CompilationSnapshotId instead of referencing the canonical CYR-DOC-0086 snapshot identity | Reject competing identity; require opaque reference resolved by 0086 until SESSION-001 selects the canonical schema | D09 schema v0.1.6; CYR-DOC-0086; SESSION-001 | Blocked |
| P1-D09-SCH-022 | D09 assumes an EvidenceId identity domain that has not been approved by 0085/0086 | Reject invented ID domain; use an opaque producer-result identity reference under the 0085 fact lifecycle | D09 schema v0.1.5; frontend lifecycle packet FL-02; FRONT-005 | Blocked |
| P1-D09-SCH-023 | D09 conflates source revision, snapshot identity and producer publication generation | Reject identity conflation; require separate source revision, canonical snapshot reference and 0085-owned publication-generation reference | D09 schema v0.1.5; CYR-DOC-0085/0086; FRONT-018; SESSION-001 | Blocked |

- **0.2.27 — 2026-12-25:** Adds P1-D09-SCH-021…023 for 0085/0086-owned snapshot, producer-result and publication-generation identity references. Updates source baseline to v0.22.0 and D09 proposal to v0.1.5. Total unique fixture IDs: 298, all Blocked.


## 23. Final canonical identity reference reconciliation

No new fixtures are added. P1-D09-SCH-020…023 already cover source-unit, snapshot, producer-result and publication-generation identity non-invention and separation. This revision makes the D09 schema references consistently owner-resolved and retains the 298 existing scenarios.

- **0.2.28 — 2026-12-25:** Reconciles D09 schema v0.1.6 and source authority v0.23.0. No fixture IDs added; total unique fixture IDs remain 298, all Blocked.


## 24. SESSION identity and FRONT transactional boundary reconciliation

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-036 | Candidate `SourceSnapshotId` / `CompilationSnapshotId` names from the owner packet are consumed as if already canonical fields in CYR-DOC-0086 | Reject silent promotion; require explicit SESSION-001/007/008 owner resolution and typed mapping from the current 0086 Snapshot ID vocabulary | CYR-DOC-0086 v0.7; Snapshot Identity Owner Packet v0.1.1; SESSION-001/007/008 | Blocked |
| P1-VER-037 | A D09 `source_unit_identity_ref` is treated as resolvable solely because SESSION-001 snapshot identity has been selected, while SESSION-002 unit granularity/mapping remains open | Reject proof issuance; source-unit reference must resolve through the 0086-owned compilation-unit identity contract after SESSION-002 | D09 schema v0.1.6; SESSION-001/002; CYR-DOC-0086 | Blocked |
| P1-VER-038 | A pass-local mutation rollback test is used as the only evidence for atomic producer-result publication, or vice versa | Reject substitution; require independent evidence for pass-local mutation isolation and immutable result-publication atomicity | CYR-DOC-0085 FRONT-018; Frontend Fact Lifecycle Owner Packet v0.1.1 | Blocked |
| P1-VER-039 | Producer-result identity is reused as publication-generation identity, or generation is reused as source revision/snapshot identity | Reject identity conflation; keep producer result, publication generation, source revision and snapshot identity distinct | FRONT-005/018; CYR-DOC-0085/0086; D09 v0.1.6 | Blocked |

- **0.2.29 — 2026-12-25:** Adds P1-VER-036…039 for canonical snapshot vocabulary, SESSION-001/002 unit identity separation and independent FRONT-018 mutation/publication plus result/generation identity obligations. Updates source baseline to v0.24.0. Total unique fixture IDs: 302, all Blocked.


## 25. Stage 0 process-local identity boundary

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-040 | A process-local SourceManager identity or SourceId (manager counter + local file index) is serialized or reused as a durable session, snapshot, source-file, compilation-unit or cache identity | Reject identity-domain substitution; preserve SourceId as an in-memory ownership handle and require an explicit 0086-owned durable identity binding | SourceManager/SourceId implementation; SESSION-001/002/007; CYR-DOC-0086 | Blocked |

- **0.2.30 — 2026-12-25:** Adds P1-VER-040 for the Stage 0 process-local SourceManager/SourceId identity boundary. Updates source baseline to v0.25.0. Total unique fixture IDs: 303, all Blocked.


## 26. SESSION-001 accepted identity semantics

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-041 | Two different CompilerContextId values are treated as compatible solely because their identities or display labels are compared | Reject implicit compatibility; require explicit validation of the relevant immutable/versioned context services and configuration | CYR-DEC-SESSION-001-IDENTITY-001; CYR-DOC-0086 v0.3 | Blocked |
| P1-VER-042 | CompilationSessionId is used as source-content identity or a reusable cache key | Reject substitution; session identity provides request/lifecycle attribution only | CYR-DEC-SESSION-001-IDENTITY-001; CYR-DOC-0086 v0.3 | Blocked |
| P1-VER-043 | An admitted SnapshotId descriptor is mutated after snapshot-dependent work begins, or changed admitted inputs retain the same snapshot identity | Reject mutation/reuse; changed input view requires a new immutable snapshot identity | CYR-DEC-SESSION-001-IDENTITY-001; SESSION-007/008 | Blocked |
| P1-VER-044 | Equal SnapshotId is treated as sufficient evidence to reuse a producer result without validating its schema, subject and complete dependency closure | Reject cache/fact reuse; require consumer-side dependency and compatibility validation | CYR-DEC-SESSION-001-IDENTITY-001; CYR-DOC-0085/0086 | Blocked |

- **0.2.31 — 2026-12-25:** Adds P1-VER-041…044 for the accepted SESSION-001 conceptual identity semantics. Updates source baseline to v0.26.0 and 0086 baseline to v0.3. Total unique fixture IDs: 307, all Blocked.


## 27. SESSION-002 ICP-1 compilation-unit identity semantics

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-045 | An ICP-1 invocation admits two physical source files into one compilation unit | Reject; exactly one physical source file forms exactly one ICP-1 compilation unit per invocation | CYR-DEC-SESSION-002-UNIT-001; GA-02; CYR-DOC-0086 v0.4 | Blocked |
| P1-VER-046 | SourceFile identity or SourceRevision is used as CompilationUnitId, or vice versa | Reject identity-domain substitution; each remains a distinct typed identity reference | SESSION-002/007; CYR-DOC-0086 v0.4 | Blocked |
| P1-VER-047 | A path, filename or process-local SourceId is used as a durable CompilationUnitId | Reject; require an 0086-owned typed unit identity and explicit mapping to runtime handles | SESSION-002; Stage 0 SourceManager/SourceId boundary | Blocked |
| P1-VER-048 | A P1-01 `SourceUnitId` field is created alongside CompilationUnitId as a second canonical unit identity | Reject duplicate identity domain; older SourceUnitId wording is descriptive and resolves through the 0086 CompilationUnitId contract | CYR-DEC-SESSION-002-UNIT-001; D09 v0.1.6 | Blocked |

- **0.2.32 — 2026-12-25:** Adds P1-VER-045…048 for ICP-1 unit granularity and CompilationUnitId separation. Updates source baseline to v0.27.0 and 0086 baseline to v0.4. Total unique fixture IDs: 311, all Blocked.


## 28. SESSION-007 source revision and SESSION-008 target-context semantics

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-049 | A source path remains unchanged while admitted source bytes change, but SourceRevision is retained | Reject; exact admitted byte change requires a different SourceRevision | CYR-DEC-SESSION-007-SOURCE-SNAPSHOT-001; CYR-DOC-0086 v0.5 | Blocked |
| P1-VER-050 | Two different SourceFileIds with identical bytes are treated as the same logical source resource | Reject identity substitution; content equality does not merge source-resource identity | SESSION-007; CYR-DOC-0086 v0.5 | Blocked |
| P1-VER-051 | Generated source is admitted without generator identity/version and declared input provenance | Reject reusable generated-source admission; retain exact bytes and generator/input provenance | SESSION-007; CYR-DOC-0086 v0.5 | Blocked |
| P1-VER-052 | Target triple matches but ABI profile, data layout, target features or relevant backend/toolchain context differs while TargetContextId is retained | Reject; relevant target-context change requires a different TargetContextId | CYR-DEC-SESSION-008-TARGET-CONTEXT-001; CYR-DOC-0086 v0.5 | Blocked |
| P1-VER-053 | TargetContextId changes and ABI/physical results are reused without validation | Reject; invalidate/revalidate target-dependent ABI, PPP, lowering and artifact results | SESSION-008; CYR-DOC-0095 | Blocked |
| P1-VER-054 | TargetContextId changes and target-independent source facts are invalidated solely due to session/snapshot identity, despite complete dependency closure excluding target dimensions | Reject blanket invalidation; preserve only after explicit dependency-closure compatibility validation | SESSION-008; CYR-DOC-0085/0086 | Blocked |
| P1-VER-055 | Target-independent VLU payload is used to infer cross-target VLU acceptance-capability reuse | Reject inference; VLU acceptance reuse remains CYR-DOC-0088 authority | SESSION-008; CYR-DOC-0088 | Blocked |

- **0.2.33 — 2026-12-25:** Adds P1-VER-049…055 for SESSION-007 source revision/generated provenance and SESSION-008 target-context identity/invalidation. Updates source baseline to v0.28.0 and 0086 baseline to v0.5. Total unique fixture IDs: 318, all Blocked.


## 29. SESSION-009 environment and external-tool input semantics

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-056 | A producer consumes an environment variable that can affect output but does not declare it as a dependency | Reject reusable result; undeclared environment influence makes affected result non-reusable | CYR-DEC-SESSION-009-ENV-INPUT-001; CYR-DOC-0086 v0.6 | Blocked |
| P1-VER-057 | A producer declares only an environment variable name but not the effective value/revision consumed | Reject dependency manifest as incomplete | SESSION-009; CYR-DOC-0086 v0.6 | Blocked |
| P1-VER-058 | An unused environment variable changes and unrelated result is invalidated despite its dependency closure excluding that variable | Reject blanket invalidation; preserve only after complete dependency closure validation | SESSION-009; CYR-DOC-0085/0086 | Blocked |
| P1-VER-059 | A secret value is copied into an ordinary snapshot descriptor, diagnostic, log or cache manifest | Reject disclosure; sensitive values are excluded from ordinary metadata | SESSION-009; CYR-DOC-0086 v0.6 | Blocked |
| P1-VER-060 | A result depending on a secret is reused across sessions/processes without an approved secure dependency protocol | Reject reuse | SESSION-009; CYR-DOC-0086 v0.6 | Blocked |
| P1-VER-061 | External-tool output is reused without exact tool/version, invocation/configuration, declared inputs and consumed-output provenance | Reject reuse; require complete external-tool dependency provenance | SESSION-009; CYR-DOC-0086 v0.6 | Blocked |
| P1-VER-062 | An undeclared filesystem/clock/locale/process-global observation may affect a result but the result is still marked reusable | Reject reusable status; untracked influence disables reuse | SESSION-009; CYR-DOC-0086 v0.6 | Blocked |

- **0.2.34 — 2026-12-25:** Adds P1-VER-056…062 for SESSION-009 environment admission, secret handling and external-tool provenance. Updates source baseline to v0.29.0 and 0086 baseline to v0.6. Total unique fixture IDs: 325, all Blocked.


## 30. SESSION-006 graph-family separation (design-level safeguards)

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-063 | A package/project dependency graph revision is used as proof that the frontend semantic-fact dependency graph is complete/current | Reject cross-family revision substitution | SESSION-006; CYR-DOC-0085/0086; SESSION-006 taxonomy audit | Blocked |
| P1-VER-064 | A build task graph's acyclicity/completion is treated as proof that source call graph or semantic analysis graph is acyclic/valid | Reject; cycle and validity policies are graph-family-specific | SESSION-006; CYR-DOC-0064/0085/0092 | Blocked |
| P1-VER-065 | A project/package graph schema or cycle policy is inferred from CYR-DOC-0086 while CYR-DOC-0007/0063 source verification is Unverified | Reject normative inference; require authenticated owner authority or approved replacement edition | SESSION-006; CYR-DOC-0007/0063; CYR-DOC-0086 v0.7 | Blocked |
| P1-VER-066 | A universal untyped DependencyGraphRevision is used interchangeably across workspace, package, build, frontend-fact and IR graphs | Reject; graph revision references must be typed and owner-defined | SESSION-006; CYR-DOC-0086 v0.7 | Blocked |

- **0.2.35 — 2026-12-25:** Adds P1-VER-063…066 as design safeguards for graph-family separation and missing package/workspace authority. Updates 0086 baseline to v0.7. Total unique fixture IDs: 329, all Blocked.


## 31. D09 source snapshot, target context and admitted environment inputs

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-067 | D09 proof binds a complete snapshot but omits or mismatches the source-semantic snapshot identity or source revision | Reject proof as incomplete or incompatible; source revision, source snapshot and complete snapshot remain distinct | SESSION-007; CYR-DOC-0086 v0.7; D09 schema v0.2.0 | Blocked |
| P1-VER-068 | A target-only TargetContextId change occurs while the D09 source-semantic dependency closure is unchanged | Preserve D09 validity only after 0086 independently validates source-snapshot and dependency compatibility; invalidate target-dependent ABI/lowering results separately | SESSION-008; CYR-DOC-0086 v0.7; D09 schema v0.1.8 | Blocked |
| P1-VER-069 | A D09 producer consumes an environment or external-tool input that affects its result but omits it from the admitted dependency references | Reject reuse; undeclared influencing input makes the affected proof non-reusable | SESSION-009; D09 schema v0.1.8 | Blocked |
| P1-VER-070 | A D09 proof depends on a secret value and is reused across sessions/processes without an approved secure dependency protocol | Reject cross-session/process reuse and reject secret disclosure in ordinary proof metadata | SESSION-009; D09 schema v0.1.8 | Blocked |
| P1-VER-071 | A generated source unit changes generator identity/version or any consumed generator input while its source-semantic snapshot identity remains unchanged | Reject snapshot compatibility; generated-source provenance is part of source-semantic input identity | SESSION-007; CYR-DOC-0086 v0.7; D09 schema v0.1.8 | Blocked |

- **0.2.36 — 2026-12-25:** Adds P1-VER-067…071 for SESSION-007/008/009 reconciliation with D09 evidence. Updates source baseline to v0.30.0 and D09 schema reference to v0.1.8. Total unique fixture IDs: 334, all Blocked.


## 32. Immutable D09 proof reuse under target-only snapshot change

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-072 | A target-only compatible snapshot change causes the D09 proof record itself to be rewritten, reissued or rebound to the new snapshot | Reject mutation/reissuance; retain original immutable proof and require a separate 0086 compatibility/freshness verdict for consumption | SESSION-008; CYR-DOC-0086 v0.7; D09 schema v0.1.9 | Blocked |

- **0.2.37 — 2026-12-25:** Refines P1-VER-068 to require explicit 0086 compatibility validation and adds P1-VER-072 for immutable proof-record reuse. Updates source baseline to v0.31.0 and D09 schema reference to v0.1.9. Total unique fixture IDs: 335, all Blocked.


## 33. D09 issuing snapshot and VLU consuming snapshot separation

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-073 | D09 Place/Cleanup proofs were issued under an earlier complete snapshot, while the VLU uses a later target-only-compatible snapshot | Accept only if both proofs retain immutable issuing identities and 0086 independently validates same source-semantic subject and complete dependency compatibility against the current VLU snapshot; reject proof mutation or unvalidated rebinding | SESSION-007/008; CYR-DOC-0086 v0.7; D09 schema v0.2.0 | Blocked |

- **0.2.38 — 2026-12-25:** Adds P1-VER-073 for immutable D09 issuing-snapshot versus current VLU consuming-snapshot compatibility. Updates source baseline to v0.32.0 and D09 schema reference to v0.2.0. Total unique fixture IDs: 336, all Blocked.


## 8.20 D11 LogicalIRTypeId / IR Type entity / ABI integration fixtures — 2026-12-25

These fixtures cover the boundary between the accepted D11 semantic identity, the still-open CYR-DOC-0094 IR Type entity handle, the mapping authority and D12's bounded physical ABI route. All remain Blocked until the owner schemas, validators and compiler-generated conformance exist.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-SEM-083 | A consumer supplies a stable D11 LogicalIRTypeId where a CYR-DOC-0094 context/module-scoped IR Type ID handle is required, or supplies the handle where the semantic identity is required | Reject domain substitution; require the approved explicit logical-identity-to-entity resolution contract and retain both identities distinctly | D11; TYPE-001/002; CYR-DOC-0088/0089/0094 | Blocked |
| P1-SEM-084 | A LogicalIRTypeId cannot be resolved to exactly one valid IR type entity/reference in the current IR context, or resolution is stale, foreign or ambiguous | Reject IR construction/verification; do not infer an entity from width, spelling, LLVM carrier or ABI class | D11; TYPE-001/002/007; CYR-DOC-0089/0094 | Blocked |
| P1-SEM-085 | A source-to-logical-IR mapping consumer attempts to obtain mapping authority from CYR-DOC-0094 rather than the CYR-DOC-0088 mapping rule contract | Reject stale/competing authority reference; use 0088 for mapping relation and 0094 for logical IR entity/type semantics | CYR-DEC-TYPE-MAP-001; D11; CYR-DOC-0088/0094 | Blocked |
| P1-ABI-026 | The exact D11 LogicalIRTypeId is classified under D12's Windows x64 profile, while a different target/profile is selected | Preserve SourceTypeId/LogicalIRTypeId and target-independent mapping; invalidate/recompute the ABI classification and physical lowering under the new target context | D11; D12; ABI-004/024/025; SESSION-008; CYR-DOC-0094/0095 | Blocked |
| P1-ABI-027 | An ABI-only call route is requested without a valid target ABI classification/validator result | Reject physical call lowering; ABI-only means no PPP for the bounded profile, not bypass of mandatory ABI classification | D12 §§7–9; CYR-DOC-0095 | Blocked |

- **0.2.39 — 2026-12-25:** Adds P1-SEM-083…085 and P1-ABI-026…027 for D11 logical identity versus IR entity handles, mapping authority, and D12 ABI-only validation. Updates source baseline to v0.33.0. Total unique fixture IDs: 341, all Blocked.


## 8.21 D11 / 0089 IR type-reference resolution fixtures — 2026-12-25

These fixtures exercise the reconciled SourceTypeId → LogicalIRTypeId → IR Type entity/reference pipeline. They remain Blocked pending TYPE-001/002 owner schemas, independent validators and implementation.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-SEM-086 | A stable LogicalIRTypeId is used directly as a context/module-scoped Type ID handle without an approved resolution relation | Reject implicit substitution; require the explicit 0089/0094 entity-reference contract | D11; TYPE-001/002; CYR-DOC-0088/0089/0094 | Blocked |
| P1-SEM-087 | A typed SSA value, block argument or operand references an IR type entity whose resolved LogicalIRTypeId differs from the D11 mapping result | Reject IR construction/verification; type entity must preserve the exact mapped logical identity | D11; IR-001/002; TYPE-001/028; CYR-DOC-0088/0089/0094 | Blocked |
| P1-SEM-088 | An IR Type ID handle is reused outside its owning compilation/module scope or after its entity/table lifetime ends | Reject as foreign/stale; never treat context-scoped handles as persistent semantic IDs | IR-001/002; TYPE-001/002; SESSION-001/002; CYR-DOC-0086/0089/0094 | Blocked |
| P1-IR-025 | A source-to-logical-IR mapping is correct, but the corresponding IR type entity/reference is absent, ambiguous or malformed | Reject IR production and VLU acceptance; successful mapping alone does not establish a valid IR entity reference | D11; TM-07/08; IR-001/002; TYPE-001/002; CYR-DOC-0088/0089/0094 | Blocked |

- **0.2.43 — 2026-12-25:** Adds P1-SEM-086…088 and P1-IR-025 for stable logical identity versus context-scoped IR type handles, typed SSA reference consistency and handle lifetime. Updates source baseline to v0.37.0. Total unique fixture IDs: 345, all Blocked.


## 8.22 Bounded ICP-1 module-local IR TypeId entity contract fixtures — 2026-12-25

These fixtures trace CYR-DEC-P1-01-IR-TYPE-ENTITY-001 and the bounded TYPE-001/002 disposition. They remain Blocked until IR type-table, handle lifetime and verifier implementations exist.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-SEM-089 | The same LogicalIRTypeId is resolved in two distinct live IRModule instances | Each module resolves it to its own local TypeId handle; handles are not interchangeable, while the stable logical identity remains equal | CYR-DEC-P1-01-IR-TYPE-ENTITY-001; TYPE-001/002; CYR-DOC-0089/0094 | Blocked |
| P1-SEM-090 | The same LogicalIRTypeId is resolved repeatedly within one live IRModule with the same descriptor | Return the same module-local TypeId handle; do not allocate duplicate entities for one logical identity | CYR-DEC-P1-01-IR-TYPE-ENTITY-001; TYPE-001/002/007; CYR-DOC-0094 | Blocked |
| P1-SEM-091 | A descriptor conflicts with the canonical SignedInteger{bit_width=64} descriptor for the ICP-1 LogicalIRTypeId | Reject registration as a hard type-table consistency error; never create a second meaning for one logical identity | D11; IR-TYPE-ENTITY-001; TYPE-001/003/005/007; CYR-DOC-0094 | Blocked |
| P1-SEM-092 | An IRModule is destroyed and a consumer later uses one of its TypeId handles | Reject the handle as stale; reconstructing a module must resolve the stable LogicalIRTypeId to a new local handle | IR-TYPE-ENTITY-001; TYPE-001/002; CYR-DOC-0086/0089/0094 | Blocked |
| P1-IR-026 | A mapping result from CYR-DOC-0088 is passed directly into a typed SSA value without resolution by the destination IRModule's type table | Reject; mapping produces LogicalIRTypeId, while typed SSA values reference a valid module-local TypeId | D11; IR-TYPE-ENTITY-001; IR-001/002; CYR-DOC-0088/0089/0094 | Blocked |
| P1-IR-027 | A module-local TypeId is persisted as a cross-session cache key or reused in another IRModule | Reject; only stable logical identity may participate in approved cross-context resolution, while TypeId remains module-lifetime scoped | IR-TYPE-ENTITY-001; SESSION-001/002/010/012; CYR-DOC-0086/0089/0094 | Blocked |

- **0.2.44 — 2026-12-25:** Adds P1-SEM-089…092 and P1-IR-026…027 for module-local TypeId resolution, canonicalization, descriptor conflict, lifetime and non-persistence. Updates source baseline to v0.38.0. Total unique fixture IDs: 351, all Blocked.


## 8.23 Accepted ICP-1 GA-16 code, coordinate and SCC policy fixtures — 2026-12-25

These fixtures trace CYR-DEC-GA16-DIAGNOSTIC-CODES-001. They remain Blocked until executable diagnostic producers, source-coordinate presentation and compiler-generated conformance exist.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-DIAG-001 | The same semantic failure is rendered under different locales or message catalogues | Stable public code, producer phase, spans and structured parameters remain identical; localized wording does not participate in identity/order | GA-16; CYR-DEC-GA16-DIAGNOSTIC-CODES-001 | Blocked |
| P1-DIAG-002 | A diagnostic producer attempts to rename, reuse or change the meaning of a published ICP-1 code | Reject the registry change; additions are allowed, semantic reuse requires a new code | GA-16; CYR-DEC-GA16-DIAGNOSTIC-CODES-001 | Blocked |
| P1-DIAG-003 | A source span is converted to presentation location across LF and CRLF boundaries | Preserve canonical byte span; derive 1-based logical line and 1-based byte column with CRLF counted as one newline | GA-16; LEX-001; CYR-DEC-GA16-DIAGNOSTIC-CODES-001 | Blocked |
| P1-DIAG-004 | A diagnostic location follows a horizontal tab | Count one source byte column; do not claim a display column or apply an unapproved tab-stop width | GA-16; LEX-001; CYR-DEC-GA16-DIAGNOSTIC-CODES-001 | Blocked |
| P1-DIAG-005 | A complete call graph contains one SCC with multiple elementary cycles | Emit exactly one CYR-P1-CALL-002 per SCC; do not enumerate elementary cycles | GA-08; CYR-DEC-GA-CALL-RETURN-001; CYR-DEC-GA16-DIAGNOSTIC-CODES-001 | Blocked |
| P1-DIAG-006 | The same SCC is traversed under different node/edge iteration orders | Select the same primary edge and related-edge order from the specified source-span/declaration-span tuple | GA-08/16; CYR-DEC-GA16-DIAGNOSTIC-CODES-001 | Blocked |
| P1-DIAG-007 | The lexer encounters an unsupported source byte | Emit one CYR-P1-LEX-001 for the first unsupported byte and stop; parser is not invoked | LEX-001; CYR-DEC-GA16-DIAGNOSTIC-CODES-001 | Blocked |
| P1-DIAG-008 | The parser encounters its first syntax error | Emit one CYR-P1-PAR-001 or CYR-P1-PAR-002 and stop; no recovery, partial AST or downstream semantic execution | GRAMMAR-001; CYR-DEC-GA16-DIAGNOSTIC-CODES-001 | Blocked |
| P1-DIAG-009 | A stale/foreign proof handle or producer invariant failure occurs | Report through the internal-failure channel; never disguise it as a user-source diagnostic code | FRONT-005/018; SESSION-001/009; CYR-DEC-GA16-DIAGNOSTIC-CODES-001 | Blocked |
| P1-DIAG-010 | Any user-source diagnostic or required semantic proof failure exists when COFF output is requested | Suppress object emission for the affected P1-01 compilation; no partial object is published | GA-01/16; D09; CYR-DEC-GA16-DIAGNOSTIC-CODES-001 | Blocked |
| P1-DIAG-011 | A call graph is incomplete, stale, unresolved or foreign when cycle validation is requested | Do not emit a cycle diagnostic or claim acyclicity; report the owning earlier failure and fail closed | GA-07/08/14/16; CYR-DEC-GA16-DIAGNOSTIC-CODES-001 | Blocked |

- **0.2.45 — 2026-12-25:** Adds P1-DIAG-001…011 for accepted public codes, byte coordinate presentation, SCC grouping, no-recovery boundaries, internal-failure separation and object suppression. Updates source baseline to v0.39.0. Total unique fixture IDs: 362, all Blocked.


- **0.2.46 — 2026-12-25:** Clarifies the accepted 1-based logical line and 1-based source-byte column presentation under CYR-DEC-GA16-DIAGNOSTIC-CODES-001; no fixture IDs added or removed. Updates source baseline to v0.40.0. Total unique fixture IDs: 362, all Blocked.



## 8.24 D09 proof subject, independent evidence and VLU integration fixtures — 2026-12-25

These fixtures trace the accepted D09 applicability/subject decision and producer-authority decisions plus the Proposed evidence schema v0.2.1. They are still Blocked because no proof producer, independent validator, VLU implementation or executable conformance exists.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-D09-001 | Place proof covers every function/signature, parameter binding/annotation, parameter read, direct-call target/edge, ordered argument/formal position, call result, return operand and provenance item in the complete typed source unit | Accept only exact complete role coverage for one accepted source unit/profile/snapshot; omitted, duplicated, extra or foreign roles reject | CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0; PLACE-NA-001 | Blocked |
| P1-D09-002 | Place proof encounters an unknown typed role or a construct outside the closed ICP-1 inventory | Reject/Unsupported; never infer NoSourcePlaceRequired from syntax absence or LLVM representation | D09-PROOF-SCOPE-001; PLACE-NA-001; GRAMMAR-001 | Blocked |
| P1-D09-003 | Place proof covers a parameter binding and ParameterReference | Preserve exact ParameterId/Symbol identity, SourceTypeId and provenance; do not fabricate or substitute Place identity or SSA identity | GA-05 D06; D09-PROOF-SCOPE-001; CYR-DOC-0083 | Blocked |
| P1-D09-004 | Place/cleanup producer sees the canonical Int64 source type and its exact profile generation | Require exact SourceTypeId and accepted no-reference/no-capability/no-ownership-payload/no-user-Drop property; LLVM i64, width or ABI class cannot substitute | GA-05 D09; GA05-DROP-001; D09 schema v0.2.1 | Blocked |
| P1-D09-005 | Cleanup proof covers parameter-entry values, every reference occurrence, every ordered argument transfer, every call result, every returned value and all transitive callees | Accept only complete independent ownership/Drop analysis coverage; type-level no-Drop property alone is insufficient | CYR-DEC-GATEB-CLEANUP-NA-001; D09-PROOF-SCOPE-001; CYR-DOC-0027/0083 | Blocked |
| P1-D09-006 | Cleanup proof sees a second, exceptional, unknown or otherwise unapproved source exit | Reject/Unsupported; accepted ICP-1 coverage is one normal source exit per function and cannot silently omit additional exits | D09-PROOF-SCOPE-001 §4.1; GA-13; CLEANUP-NA-001 | Blocked |
| P1-D09-007 | A Place proof is supplied where cleanup proof is required, or a cleanup proof is supplied where Place proof is required | Reject substitution; both proof families have distinct producers, schemas, validators, dependencies and invalidation | PLACE-NA-001; CLEANUP-NA-001; D09 schema v0.2.1 | Blocked |
| P1-D09-008 | A call-returning function lacks current compositional GA-13 normal-return evidence | Cleanup proof cannot become Established; missing call/normal-return dependency fails closed | GA-13; CLEANUP-NA-001; D09 schema v0.2.1 | Blocked |
| P1-D09-009 | D09 proof issuing complete snapshot differs from the current VLU consuming snapshot | Permit consumption only after CYR-DOC-0086 independently validates source-semantic snapshot, exact CompilationUnitId and complete D09 dependency compatibility; proof remains immutable and is not reissued | SESSION-001/002/007/008; VLU-OD-04/05/06/07; D09 schema v0.2.1 | Blocked |
| P1-D09-010 | Only TargetContextId changes between proof issuance and consumption | Preserve D09 only after 0086 validates that source-semantic snapshot and all D09 dependencies are unchanged; invalidate target-dependent ABI/lowering results separately | SESSION-008; D09 schema v0.2.1; CYR-DOC-0095 | Blocked |
| P1-D09-011 | A D09 producer is influenced by undeclared environment, filesystem, clock, locale, process-global or external-tool state | Mark result non-reusable/fail closed; admit only explicitly declared dependencies with provenance; secret-dependent proof is not cross-session reusable absent approved protocol | SESSION-009; D09 schema v0.2.1 | Blocked |
| P1-D09-012 | One function VLU consumes a D09 proof for a source unit containing multiple functions | Validate exact function/operation membership in complete source-unit proof coverage and consume separately Accepted immutable module context; never narrow, clone or reissue the D09 proof | VLU-OD-01/08; D09 schema v0.2.1; CYR-DOC-0088 | Blocked |
| P1-D09-013 | Source bytes, source-semantic profile/grammar, typed roles, call graph, ownership rules, producer schema or transitive dependency changes | Invalidate affected immutable proof or require an explicit owner-approved validated preservation rule; unknown mutation impact invalidates | FRONT-008/009; SESSION-007/009; D09 schema v0.2.1 | Blocked |
| P1-D09-014 | Producer or validator is cancelled/fails while constructing or publishing a proof; a consumer races publication | No partial result is visible; only a complete immutable producer result plus independent Accepted validator verdict may be consumed | FRONT-005/018; VLU-OD-06/07; D09 schema v0.2.1 | Blocked |

- **0.2.47 — 2026-12-25:** Reconciles P1-PLC-007/008 and P1-VER-009 with accepted D09 scope/producer/VLU decisions; adds P1-D09-001…014. Total unique fixture IDs: 376, all Blocked. Source baseline: CYR-SPEC-P1-01 v0.40.0.


- **0.2.48 — 2026-12-25:** Updates D09 schema references to v0.2.3 after the current compilation_unit_identity_ref cross-reference correction. No fixture IDs or expected outcomes changed. Total unique fixture IDs: 376, all Blocked.


- **0.2.49 — 2026-12-25:** Clarifies that the v0.1.1 historical statement about undecided D09 producer authority is superseded by accepted producer and proof-scope decisions. Current D09 schema remains Proposed and all 376 fixture IDs remain Blocked.


## 8.25 Accepted D09 logical schema and validation contract fixtures — 2026-12-25

These fixtures trace CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001 and normative logical schema v0.3.0. They remain Blocked until concrete 0085/0086/0088 hosting interfaces, producers, independent validators and executable conformance are implemented.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-D09-015 | A Place or cleanup evidence record is checked against its exact proof-family schema ID/version | Accept only the matching family schema and producer authority; reject family substitution, incompatible required schema version or unknown required semantics | CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001; D09 schema v0.3.0 | Blocked |
| P1-D09-016 | Producer publishes outcome Established but independent validator verdict is Missing, Stale, Invalid, Conflicting or NotValidated | Do not satisfy VLU; only Established plus independent Accepted validation may be consumed | CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001; VLU-OD-03/07 | Blocked |
| P1-D09-017 | Producer changes source-unit, snapshot, producer-result or publication-generation identity references, or supplies unresolvable/foreign opaque references | Reject invalid or foreign references; resolve each reference only through its owning 0085/0086 identity domain; no inferred alias or cross-domain substitution | CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001; SESSION-001/002/007; FRONT-005/018 | Blocked |
| P1-D09-018 | Lowering consumes D09 proof evidence and transforms source facts into logical IR | Require explicit Preserve/Recompute/Invalidate disposition for every consumed fact; reject silent loss or reconstruction from LLVM/ABI carrier | CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001; VLU-OD-10; CYR-DOC-0088 | Blocked |

- **0.2.50 — 2026-12-25:** Adds P1-D09-015…018 for the accepted logical schema's proof-family versioning, independent producer/validator state, owner-resolved identity references and lowering-preservation obligations. Updates D09 schema references to v0.3.0. Total unique fixture IDs: 380, all Blocked.


## 8.26 ICP-1 project/package graph non-applicability fixtures — 2026-12-30

These fixtures trace CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001. They remain Blocked because no session/snapshot hosting implementation, independent dependency-closure oracle or executable frontend exists.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-074 | An ICP-1 invocation admits its single physical source file but is rejected because no project/package dependency graph revision is present | Accept the graph non-applicability boundary; exactly one CompilationUnitId is bound and no project/package graph is required | CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001; SESSION-002; CYR-DOC-0086 v0.8 | Blocked |
| P1-VER-075 | A same-unit direct-call edge is serialized or consumed as a package/project dependency edge | Reject graph-family substitution; source call edges and package/project dependency edges have distinct owners and semantics | CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001; GA-08; CYR-DOC-0086 v0.8 | Blocked |
| P1-VER-076 | A function VLU is accepted without complete frontend semantic-fact dependency closure because the ICP-1 profile has no project/package graph | Reject VLU acceptance; project/package graph non-applicability does not waive frontend fact dependency closure | CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001; VLU-OD-05; CYR-DOC-0085/0088 | Blocked |
| P1-VER-077 | A broader profile admits project/package dependency inputs but reuses an untyped, missing or foreign graph revision reference | Reject reuse; require owner-defined typed graph identity, complete dependency closure and compatibility validation | CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001; SESSION-006; CYR-DOC-0007/0063/0086 | Blocked |

- **0.2.51 — 2026-12-30:** Adds P1-VER-074…077 for ICP-1 project/package graph non-applicability and the continued requirement for frontend fact dependency closure. Updates the 0086 baseline to v0.8. Total unique fixture IDs: 384, all Blocked.


## 8.27 FRONT-018 pass-local mutation isolation fixtures — 2026-12-30

These fixtures trace the pass-local mutation obligation independently from producer-result publication atomicity. They remain Blocked because no frontend pass executor, candidate-state/rollback implementation or independent executable oracle exists.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-078 | A frontend pass mutates shared AST, Typed AST or Frontend IR state and then fails before commit | No partial candidate mutation is observable as accepted representation state; the previous state remains visible only if still valid for the pinned snapshot; diagnostics may be retained separately | FRONT-018; CYR-DOC-0084/0085; P1-VER-012 | Blocked |
| P1-VER-079 | A frontend pass mutates its declared candidate state and is cancelled before commit while a concurrent reader exists | The reader observes no partial mutation; candidate changes are discarded or rolled back; cancellation cannot publish a producer result or make the previous state current if its dependencies are stale | FRONT-012/018; CYR-DOC-0085/0086; P1-VER-026/028 | Blocked |

- **0.2.52 — 2026-12-30:** Adds P1-VER-078/079 to test pass-local mutation isolation on failure and cancellation independently from atomic producer-result publication. Total unique fixture IDs: 386, all Blocked.


## 8.28 ICP-1 semantic producer applicability fixtures — 2026-12-30

These fixtures exercise the accepted bounded call/return profile and independent D09 proof authorities. They do not define producer APIs or assert that an executable frontend exists.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-080 | A function body calls a later declaration in the same source unit | The complete declaration inventory is collected before body/call resolution; the later same-unit function resolves by exact declaration identity and signature | GA-07; CYR-SPEC-P1-01 §3.4/§5.1; FRONT-005 | Blocked |
| P1-VER-081 | The complete same-unit call graph contains a cycle that is unreachable from any selected root | The compilation unit is rejected because cycle exclusion applies to the complete declaration/call graph, not only reachable functions | GA-08; CYR-SPEC-P1-01 §5.1; FRONT-005 | Blocked |
| P1-VER-082 | A finite acyclic call chain contains a ParameterReference-returning leaf and callers that return their exact callee result | GA-13 normal-return/effect summaries are composed from the leaf through exact current callee summaries; missing, stale or unknown summary rejects | GA-13; CYR-SPEC-P1-01 §5.1; FRONT-005 | Blocked |
| P1-VER-083 | A candidate D09 result attempts to use PlaceNonApplicability as cleanup evidence, or cleanup evidence as Place evidence | Both independent proof families are required; each producer and validator covers its own complete typed source-unit subject; substitution is rejected | D09 proof scope; CYR-DEC-GATEB-PLACE-NA-001; CYR-DEC-GATEB-CLEANUP-NA-001; FRONT-005 | Blocked |

- **0.2.53 — 2026-12-30:** Adds P1-VER-080…083 for ICP-1 declaration/call-graph/normal-return producer obligations and independent D09 proof-family coverage. Total unique fixture IDs: 390, all Blocked.


## 8.29 FRONT-005 typed producer registry, query and result lifecycle — 2026-12-30

These seven blocked scenarios trace the non-normative FRONT-005 contract candidate in the [Frontend Fact Lifecycle Owner Resolution Packet v0.1.3](Cyrastra_Gate_B_Frontend_Fact_Lifecycle_Owner_Resolution_Packet_v0.1.3.md). They do not approve its conceptual labels as concrete APIs, serialized fields or normative enums.

| Fixture ID | Scenario | Expected outcome | Dependency | Status |
|---|---|---|---|---|
| P1-VER-084 | Two active producers claim the same fact family/schema/scope/authority tuple | Reject the conflicting registry state; do not resolve by registration order or last-writer-wins | FRONT-005; owner packet v0.1.2 §16.2 | Blocked |
| P1-VER-085 | A typed query requests a fact with a foreign subject, mismatched schema/authority version or incompatible pinned SnapshotId | Reject the handle/query; do not coerce identities or infer compatibility | FRONT-005; SESSION-001/002/007; owner packet §16.3 | Blocked |
| P1-VER-086 | A producer result omits a direct prerequisite or its transitive closure contains an unresolved/foreign result reference | Reject as incomplete/unverifiable; no VLU-valid capability is published | FRONT-005; VLU-OD-05/06; owner packet §16.5 | Blocked |
| P1-VER-087 | A D09 producer result has Partial outcome, or has Established outcome with a validator verdict other than Accepted or stale/incompatible freshness | Reject consumption; only immutable Established plus independent Accepted validation against current compatible dependencies can satisfy a required proof | FRONT-005; D09 schema v0.3.0 §§4, 8; VLU-OD-03/07 | Blocked |
| P1-VER-088 | A source/profile/producer-schema/prerequisite revision changes after publication | Invalidate dependent results transitively unless an explicit owner-approved Preserve proof validates the exact closure | FRONT-005/008/009; SESSION-007/009; VLU-OD-10 | Blocked |
| P1-VER-089 | A producer emits multiple required facts but one member or cross-reference fails validation before commit | Publish none of the declared atomic result unit; no partial PublicationGenerationId becomes visible | FRONT-005/018; VLU-OD-06/07; P1-VER-012/028 | Blocked |
| P1-VER-090 | D09 Place and cleanup results are published under different incompatible snapshots or publication views | Reject VLU acceptance; each proof remains separately validated and both must bind to one compatible pinned view | FRONT-005/018; PLACE-NA-001; CLEANUP-NA-001; VLU-OD-04/05/06/07 | Blocked |

- **0.2.54 — 2026-12-30:** Adds P1-VER-084…090 for producer registry conflicts, typed query identity, complete dependency closure, owner-defined D09 producer outcome, validator verdict and freshness validity, invalidation, atomic publication and independent D09 snapshot binding. Total unique fixture IDs: 397, all Blocked.
