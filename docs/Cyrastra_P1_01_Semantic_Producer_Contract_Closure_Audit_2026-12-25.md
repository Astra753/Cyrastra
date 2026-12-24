# Cyrastra P1-01 — Semantic Producer Contract Closure Audit

**Document ID:** CYR-P1-01-SEMANTIC-PRODUCER-CLOSURE-AUDIT  
**Version:** 0.1.0  
**Date:** 2026-12-25  
**Status:** Cross-specification engineering audit / Proposed — non-normative; no owner decisions recorded  
**Branch:** `develop`  
**Scope:** Close the analysis of six P1-01 semantic producer families: name/binding, source typing/operation selection, call graph/effects, source CFG, Place/ownership, and profile conformance. Reconcile producer authority with the frontend dependency, snapshot, publication and VLU contracts.

## 1. Executive conclusion

The repository already identifies the six producer families and their broad authorities. It does not yet define a closed, implementable producer contract for any of them. The largest blockers are upstream owner decisions, not missing C++ class names.

The key findings:

1. **Name/binding** has a recognizable producer boundary, but declaration inventory, lookup categories, forward-reference policy, stable Symbol identity and totality requirements remain tied to open Gate A decisions.
2. **Source typing and selected-operation resolution** are blocked by GA-05. A type checker cannot be specified correctly until source Type identity, value domain, equality, parameter/result transfer, conversion and address-observability rules are closed.
3. **Call graph and effects** are separate producer outputs. A complete call graph does not itself prove normal return, and acyclicity does not prove termination without an approved execution/effect contract.
4. **Source CFG** is distinct from the IR CFG. Its grammar, block/edge/exit identity and exceptional/diverging semantics depend on open source control-flow decisions.
5. **Place/ownership** cannot be silently omitted because the initial profile looks scalar. Actual Place/ownership facts and typed non-applicability proofs are different routes; PlaceNonApplicability and CleanupNonApplicability are separate proofs.
6. **Profile conformance** can establish that source constructs lie within an approved subset, but it cannot independently prove every semantic premise required to omit Place, Drop, borrow or cleanup analysis.

The next safe artifact is therefore a producer-contract closure audit and test plan, not a generic pass API. All proposed fixture additions remain Blocked.

## 2. Role and authority model

| Role | Authority / candidate component | What it may do | What it must not do |
|---|---|---|---|
| Source semantic authority | Approved Gate A clauses and source specifications (CYR-DOC-0002/0003/0025/0026/0027 lineage) | Define admissible syntax, binding, type, call, control-flow and ownership meaning | Delegate semantic meaning to the pass manager or VLU |
| Fact producer | One designated analysis under the relevant semantic authority | Produce typed facts for exact subjects and dependencies | Emit facts outside its family or silently turn absence into success |
| Representation owner | CYR-DOC-0084 and domain-specific identity contracts | Define artifact handles and identity references | Treat an ID/annotation as proof that the fact is correct |
| Lifecycle coordinator | CYR-DOC-0085 frontend; CYR-DOC-0086 snapshot/session | Schedule, version, invalidate and publish results under approved rules | Manufacture semantic facts or upgrade non-success states |
| Boundary validator | CYR-DOC-0088/VLU proposal and domain validators | Check completeness, authority, scope, dependency closure and freshness | Re-resolve names, infer types, choose operations, invent ownership proof |
| Post-IR lifecycle | CYR-DOC-0092 | Manage IR analysis freshness and preservation | Replace frontend fact production |
| Target ABI authority | CYR-DOC-0095 | Classify physical ABI transport and lower physical calls/results | Redefine source types or source argument/result semantics |

One implementation component may perform multiple roles, but its contract must preserve these authority distinctions. No separate process or binary is implied.

## 3. Producer contract minimum

Every producer family must eventually specify, before an implementation API is designed:

1. **Contract identity:** stable producer-contract ID/version and owning semantic authority.
2. **Subject domain:** exact subject identity and scope (occurrence, declaration, function, module, source unit, profile or snapshot).
3. **Input contract:** exact artifact/fact kinds, accepted states, identity domains, snapshot and revisions.
4. **Output contract:** typed fact family, completeness domain, provenance and direct dependency references.
5. **Coverage rule:** what must receive a result, including explicit unsupported/error outcomes.
6. **Semantic rule:** exact normative clauses and owner decisions applied.
7. **Validation:** structural invariants, semantic consistency, completeness and independent checks where required.
8. **Failure taxonomy:** distinguish Invalid, Error, Unknown, Unsupported, Stale, Conflict, Cancelled and InternalFailure as the owning contracts require.
9. **Freshness:** direct dependencies, transitive closure, producer/schema compatibility and invalidation triggers.
10. **Publication:** private candidate, validation, atomic publication and generation pinning.
11. **Determinism:** stable result and diagnostic ordering for identical inputs.
12. **Consumer boundary:** facts downstream may rely on and conclusions they are prohibited from drawing.

This is a closure checklist, not an approved universal EvidenceRecord schema.

## 4. Six producer-family closure reviews

### 4.1 Declaration inventory and name/binding

**Authority:** CYR-DOC-0003 lineage and approved Gate A declaration/name rules; orchestration by CYR-DOC-0085; representation requirements by CYR-DOC-0084.

**Producer decomposition (conceptual):**
- declaration inventory: identify admitted declarations and assign stable declaration identities;
- namespace/duplicate validation: check exact namespace and duplicate rules;
- occurrence resolver: bind each name occurrence to one declaration or explicit unresolved/ambiguous/unsupported outcome;
- call-target resolver: bind callee occurrences to function declarations using the approved callee namespace.

These are responsibilities, not approved pass IDs or mandatory separate passes.

**Required inputs:** parser output with explicit recovery state; source-unit/snapshot identity; approved declaration categories; identifier and namespace rules; module/unit visibility context.

**Required outputs:** declaration inventory; stable Symbol identity; occurrence-to-declaration binding; exact reference category; provenance; explicit non-success state for unresolved or ambiguous references; completeness result for the required occurrence set.

**Critical invariants:**
- downstream type/call/lowering consumers use the resolved identity, not a spelling lookup;
- parameter references and callee references resolve in their approved name categories;
- declaration order/forward references follow the owner-approved rule;
- duplicate and unresolved declarations are deterministic and diagnostic;
- a same-spelling declaration in a separate namespace is not accidentally conflated;
- all outputs are bound to the exact source revision and snapshot.

**Open blockers:** GA-03/06/07/14/15 and relevant GA-16 diagnostics; exact identifier normalization/coordinate contract; Symbol identity scope and allocation; forward-reference and whole-unit collection policy.

**Existing evidence:** P1-SEM-001…009, 011, 021; P1-VER-004/005; AUTH/FRONT/TAST dependencies. These remain blocked and do not prove an implementation.

**Closure judgment:** producer role identified; contract remains Open.

### 4.2 Source typing and selected-operation resolution

**Authority:** CYR-DOC-0025 lineage and approved source type/trait/overload authorities; GA-04/05; orchestration by CYR-DOC-0085; source Type representation by CYR-DOC-0084.

**Producer responsibilities:**
- resolve each source type annotation to the canonical SourceType identity;
- validate exact type equality and allowed type positions;
- type each admitted parameter reference, call argument, call result and return expression;
- select the exact callable/operation/trait implementation/conversion decision if the approved source profile admits such selection;
- produce explicit errors for unsupported or incompatible constructs.

**Required inputs:** total binding facts; approved source type inventory; exact Type identity and value domain; operation/call syntax; compatibility/conversion rules; profile constraints.

**Required outputs:** canonical SourceType identity; typed subject facts; selected declaration/operation identity; exact ordered argument-to-parameter correspondence; compatibility result; source provenance and dependencies.

**Critical invariants:**
- SourceTypeId, logical IR TypeId, LLVM carrier and ABI class are distinct identity domains;
- equality is determined by the approved source type authority, not by carrier equality;
- lowering consumes the selected operation and does not repeat overload resolution;
- absence of a type fact is not a default type;
- no inference, conversion, aliasing or literal rule may be invented from an implementation convenience.

**Open blockers:** GA-05 D01–D12, GA-04, selected GA-06 call envelope, CYR-DOC-0025 type identity, TYPE decisions and source-to-logical-IR mapping.

**Existing evidence:** P1-SEM-012/013/015/016/017/018/020/022; P1-IR-013/014; P1-VER-001/007. All blocked.

**Closure judgment:** hard-blocked by GA-05. Do not design concrete type-checker APIs or source-to-IR mapping before owner closure.

### 4.3 Call graph, effects and normal-return facts

**Authority:** approved declaration/call semantics (CYR-DOC-0003/0026 lineage), GA-06/07/08/09/13, source execution/effect contract; orchestration by CYR-DOC-0085.

**Producer responsibilities must remain distinct:**
- call-target resolution produces each exact caller/callee edge;
- module call-graph analysis establishes graph completeness and graph revision;
- cycle analysis classifies graph SCCs under the owner-approved recursion policy;
- effect analysis derives call/operation effect summaries;
- normal-return analysis establishes whether execution may continue normally for the exact function/call closure.

The latter results may share an implementation, but they are not logically interchangeable.

**Required inputs:** complete declaration inventory; resolved callee identities; typed selected operations; source CFG; approved external/foreign call contracts if any; call/recursion policy.

**Required outputs:** caller/callee edge facts; graph completeness and cycle verdict; per-call/per-function effect summary; normal/exceptional/diverging exit classification; explicit dependency set and summary revision; normal-return proof or non-success result.

**Critical invariants:**
- acyclic graph does not imply normal return;
- one syntactic return does not imply every path returns normally;
- call identity, call effects and normal-return proof are separate facts;
- no unknown callee/effect may authorize a normal continuation;
- an admitted recursive SCC requires an owner-defined convergence and failure protocol;
- if recursion is prohibited, graph completeness and cycle detection must be proven for the entire required unit.

**Open blockers:** GA-06/07/08/09/13; CFG-011/021; effect/termination and exceptional-exit contracts; exact SCC admission, convergence, resource and cancellation policy.

**Existing evidence:** P1-SEM-006…010; P1-CFG-004…007/010/011/012; P1-VER-006. All blocked.

**Closure judgment:** graph, effects and normal-return must be separately specified and validated. No generic “call graph pass succeeded” bit can stand in for all three.

### 4.4 Source CFG, reachability and exit classification

**Authority:** CYR-DOC-0026 source control-flow/execution semantics and approved Gate A grammar/control-flow clauses. CYR-DOC-0091 owns the later IR CFG; it is not the source CFG authority. CYR-DOC-0085 coordinates frontend lifecycle.

**Producer responsibilities:**
- construct a source-level control-flow representation from approved syntax and typed operations;
- assign source CFG/function/block/edge/program-point identities;
- classify entry, normal return, divergence, exceptional and other approved exits;
- derive reachability and required merge/control-flow facts;
- expose exact CFG revision and source provenance to effect and ownership analyses.

**Required inputs:** syntax and recovery status; binding and selected operation facts; approved control-flow grammar and semantics; source-unit snapshot.

**Required outputs:** complete source CFG for the admitted function body; typed edges/terminators; reachability; exit classification; source provenance; explicit completeness/error state.

**Critical invariants:**
- source CFG IDs are not IR CFG IDs;
- CFG completeness is defined by the approved source construct inventory, not merely by successful traversal;
- unsupported or recovery syntax cannot silently become an ordinary edge;
- normal-return continuation depends on call-effect proof, not only local terminator shape;
- CFG changes invalidate dependent effects, ownership, cleanup and VLU facts unless an owner-approved preservation proof applies.

**Open blockers:** GA-09/13 and CYR-DOC-0026 control-flow rules; CFG-001…021; source block/edge/program-point identity; exceptional/diverging exit model; cycle/normalization interaction.

**Existing evidence:** P1-CFG-001…013, P1-IR-010/011. All blocked.

**Closure judgment:** producer role identified, but source CFG schema and semantic exit model remain Open. Do not reuse the IR CFG contract as a substitute.

### 4.5 Place, initialization, Move, borrow and Drop

**Authority:** CYR-DOC-0027 source ownership/lifetime semantics; CYR-DOC-0083 shared Place/borrow/ownership-to-IR contract; CYR-DOC-0050 where pointer semantics apply. CYR-DOC-0085 coordinates frontend facts.

**Actual-analysis route responsibilities:**
- canonical Place construction and projection validation;
- initialization/Move state analysis at required CFG program points;
- borrow/reborrow/region and escape analysis where admitted;
- Drop/cleanup obligation tracking for each applicable exit;
- provenance and proof coverage for every fact consumed downstream.

**Required inputs:** resolved declarations; canonical SourceType facts; typed operations; source CFG; approved projection/layout, Copy/Move, borrow/lifetime, call-escape and Drop rules.

**Required outputs:** distinct PlaceId, MovePathId, BorrowId, Drop obligation identity and fact state; program-point/snapshot scope; provenance; exact dependency closure; completeness and non-success states.

**Alternative route:** if the owner-approved bounded profile excludes some or all of these mechanisms, a typed, snapshot-bound, complete non-applicability proof may be considered. It must not be encoded as absence of Place facts.

**Critical distinctions:**
- PlaceNonApplicability and CleanupNonApplicability are independent proof families;
- scalar LLVM carrier does not prove absence of Place, aliasing, borrow, Drop or cleanup;
- ProfileConformance may establish the source construct envelope but does not automatically prove ownership premises;
- a Place proof does not prove normal return or absence of panic/unwind/abort/cancellation/runtime cleanup;
- a proof cannot cover types/operations/exits omitted from its exact inventory.

**Open blockers:** GA-05 D06–D09; PLACE-001…025; CYR-DOC-0027/0083; unresolved PlaceNonApplicability producer choice (profile-conformance versus Place/ownership analysis); independent CleanupNonApplicability authority and proof route.

**Existing evidence:** P1-PLC-001…009; P1-CFG-009/012. All blocked.

**Closure judgment:** neither actual analysis nor non-applicability route is selected. This is a hard blocker for claiming the P1-01 profile has no ownership/cleanup obligations.

### 4.6 Source-profile conformance

**Authority:** CYR-SPEC-P1-01 and the approved grammar/semantic clauses for the bounded source profile. CYR-DOC-0085 coordinates the analysis lifecycle.

**Candidate producer responsibility:** inspect the exact source unit and validated artifacts and produce a typed verdict that every construct/declaration/type/operation/call/control-flow form belongs to the owner-approved allowlist or is explicitly rejected. The result must be exhaustive over the exact source unit, not a sample or syntax-only scan.

**Required inputs:** canonical snapshot; source-unit membership; approved profile version; complete parse/recovery output; declaration inventory; required semantic results needed to classify constructs.

**Required outputs:** profile identity/version; exact source-unit scope; complete construct inventory or coverage proof; accepted/rejected/unknown status per required category; provenance and dependencies; deterministic diagnostics.

**Critical invariants:**
- a profile verdict proves only conformance to the approved source envelope;
- it does not create Symbol, SourceType, call effect, CFG, Place, ownership or Drop facts;
- syntax-only recognition cannot certify semantic constraints such as exact type identity, call target resolution or normal return;
- unsupported/unknown categories fail closed;
- profile-conformance success does not by itself prove PlaceNonApplicability or CleanupNonApplicability.

**Open blockers:** Gate A owner decisions and grammar/semantic clause closure; exact allowlist/exclusion inventory; completeness/provenance schema; relationship to PlaceNonApplicability producer ownership.

**Existing evidence:** P1-SEM-019 and P1-PLC-007/009. All blocked.

**Closure judgment:** candidate producer role identified; profile rules and proof schema remain blocked. Keep its verdict separate from domain-specific semantic facts and exclusion proofs.

## 5. Cross-producer dependency and authority constraints

| Producer | Mandatory upstream facts | Facts it may produce | It must not produce |
|---|---|---|---|
| Declaration/binding | Parsed syntax, snapshot, approved declaration/scope rules | Declaration inventory, Symbol binding, call target identity | Source types, effects, ownership |
| Source typing/operation selection | Binding, source type inventory, approved operation rules | SourceType facts, typed subjects, selected operation | LLVM/ABI classes, normal-return proof |
| Call graph/effects | Binding/callee identity, selected operations, source CFG, call rules | Call edges, graph/cycle facts, effects and normal-return proofs as distinct families | Source Type identity, Place proof by implication |
| Source CFG | Parsed/typed constructs, approved control-flow rules | Source CFG, reachability and exit facts | IR CFG identity, ABI classification |
| Place/ownership | Binding, SourceType, typed operations, source CFG, ownership rules | Place/Move/Borrow/Drop facts or only the owner-approved proof family | Call normal-return proof, target ABI facts |
| Profile conformance | Snapshot, approved profile, complete syntax and required semantic results | Profile conformance verdict and coverage | Any upstream semantic fact or non-applicability proof not explicitly assigned to it |

Potential cycles remain subject to the previous Frontend Transactional Publication & Cyclic Analysis Safety Audit. The table is a dependency/authority boundary, not a total execution order. Each admitted SCC needs a separate owner-approved protocol.

## 6. Producer completeness and consumer rules

A consumer may rely on a fact only when all of the following hold:

- the designated producer authority is known and compatible;
- the exact subject and scope are identified;
- the fact is Published, current and snapshot-compatible;
- every required prerequisite is present and admissible;
- the transitive dependency closure is complete;
- the fact family is complete for the required subject set;
- no conflicting authoritative result exists;
- no required semantic decision remains unresolved for the construct being consumed;
- any non-applicability claim is a typed proof from the owner-selected producer, independently validated where required.

The VLU validates these conditions and rejects incomplete evidence. It does not repair or synthesize the missing fact.

## 7. Fixture coverage and residual gaps

Conformance Fixture Matrix v0.1.4 retains all 99 prior fixture IDs and adds five:
- **P1-SEM-021:** total binding output and exact Symbol/scope/provenance.
- **P1-SEM-022:** selected operation identity is authoritative; downstream does not re-resolve.
- **P1-CFG-013:** source CFG completeness and identity distinct from IR CFG.
- **P1-PLC-009:** profile non-applicability cannot substitute for required actual ownership facts.
- **P1-VER-014:** non-success producer states remain distinct and fail closed.

All 104 scenarios remain Blocked. They are test-design proposals, not executable tests.

Residual gaps for later owner review:
1. exact producer contract IDs and versions for all six families;
2. exact subject coverage set for each output family;
3. diagnostic ownership and stable IDs per producer failure;
4. independent-validator authority for each proof family;
5. exact relationship between profile-conformance coverage and typed non-applicability proofs;
6. exact publication unit across multi-family producer output;
7. per-family deterministic ordering and conflict behavior;
8. explicit source CFG and selected-operation identity schema.

No new fixture should be interpreted as closing an owner decision.

## 8. Required closure order

1. Close AUTH-01/Path B normative source profile clauses and Gate A grammar.
2. Resolve GA-14/GA-07 declaration namespace and binding rules.
3. Close GA-05 source Type/value/address identity and type mapping prerequisites.
4. Resolve coupled GA-06/07/08/09/13 call, recursion, body, CFG, effects and normal-return policy.
5. Select actual Place/ownership analysis versus exact profile-scoped non-applicability route; close separate cleanup proof.
6. Close frontend artifact/snapshot/dependency identity and producer publication contracts.
7. Close VLU acceptance and source-to-IR preservation against the now-closed producer contracts.
8. Approve conformance oracles and implementation authorization before creating concrete pass APIs.

This order is a dependency recommendation; coupled decisions may require coordinated review. No owner decision is accepted here.

## 9. Status and non-claims

- AUTH-01 Path B remains the selected authority path; CYR-SPEC-P1-01 v0.1.0 is a new authority, not a recovered historical specification.
- GA-05 remains Open/blocking; Gate A and Gate B remain Open.
- GA-06/07/08/09/13 remain Open; no call/effect/normal-return model is approved.
- PlaceNonApplicability producer ownership remains unresolved; CleanupNonApplicability remains separate and unresolved.
- CYR-DOC-0085/0086/0088/0092 remain Draft/Proposed new editions.
- No producer API, pass ID, serialized schema, fixed-point algorithm, compiler implementation or implementation authorization is created.
- Conformance Fixture Matrix v0.1.4 has 104 proposed scenarios; all remain Blocked.
- Compiler implementation progress remains **1/10 (10%)**.

## 10. Changelog

- **2026-12-25:** Audited six frontend semantic producer families and their authority, inputs, outputs, completeness, failure, freshness and consumer boundaries. Added five blocked conformance fixtures. No owner decision or implementation status changed.
