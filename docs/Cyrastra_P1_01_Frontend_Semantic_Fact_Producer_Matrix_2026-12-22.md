# Cyrastra P1-01 — Frontend Semantic Fact Producer Matrix — 2026-12-22

**Status:** Cross-specification producer/authority audit — Proposed; no owner decisions recorded  
**Branch:** develop  
**Purpose:** Identify the authoritative producer, representation, identity domain, prerequisites, validity boundary and downstream consumer for each fact required by the P1-01 VLU. This matrix is an architecture and evidence audit, not a pass implementation plan or a claim that the listed producers exist in code.

## 1. Executive conclusion

The current specifications provide a useful authority map, but they do **not** yet define a closed producer contract for every fact required by VLU. CYR-DOC-0085 §9 requires every downstream semantic fact to have an identifiable producer, subject/scope, snapshot/revision context, prerequisites, validity/invalidation contract, representation/query interface and failure/unknown state. The specifications do not yet provide those details consistently.

The key distinction is:

- **Semantic authority** defines what a fact means and which rules determine it.
- **Producer** is the analysis/pass that computes a fact under that authority.
- **Representation owner** determines how a fact is referenced by AST/Typed AST/Frontend IR.
- **Coordinator** orders passes and invalidates dependent results.
- **Validator** checks completeness and compatibility at a boundary such as VLU.
- **Consumer** uses the fact without redefining it.

These roles may be implemented by the same component, but their contracts must remain distinct. In particular:
- CYR-DOC-0085 is the frontend orchestration and fact-lifecycle authority, not the owner of every language-semantic rule.
- CYR-DOC-0086 owns session/snapshot identity and compatibility, not semantic facts.
- CYR-DOC-0084 owns frontend representation contracts, not type, Place or ownership semantics.
- CYR-DOC-0083 defines the shared Place/borrow/ownership-to-IR contract, while source ownership/lifetime rules remain under CYR-DOC-0027 and other applicable language authorities.
- CYR-DOC-0088 owns the lowering boundary and preservation obligations, not the upstream facts.
- CYR-DOC-0092 owns post-IR analysis lifecycle, not frontend semantic fact production.

**Result:** the VLU must reject missing or unknown facts, but the project first needs explicit producer interfaces and decision closure for the source/type/CFG/Place/effect domains. GA-05 remains blocking.

## 2. Source authority and status

Reviewed:
- CYR-DOC-0083 v0.2 — Place Model & Borrow Checking IR Contract.
- CYR-DOC-0084 v0.2 — Typed AST & Frontend IR.
- CYR-DOC-0085 v0.2 — Frontend Pass Manager & Semantic Pipeline.
- CYR-DOC-0086 v0.2 — Compiler Context & Compilation Session.
- CYR-DOC-0088 v0.2 — Frontend–IR Boundary & Lowering.
- CYR-DOC-0092 v0.2 — IR Optimization Framework & Pass Manager.
- Current P1-01 VLU closure review and frontend-to-IR proposal.

The v0.2 documents are Draft / Proposed new editions. The original v0.1 texts of CYR-DOC-0083/0085/0086/0088/0092 are recorded as owner-declared lost; v0.2 documents are not recovered originals. Their open decision IDs remain open. No authority status is upgraded by this matrix.

## 3. Fact-role taxonomy

| Role | Meaning | Example |
|---|---|---|
| Semantic authority | Specification that defines the rule/meaning | CYR-DOC-0025 for source type semantics; CYR-DOC-0027 and 0083 for ownership/Place boundary |
| Producer | Analysis/pass that computes a fact for a particular subject and snapshot | Name resolver, type checker, CFG analysis, ownership analysis |
| Representation owner | Defines how a fact is referenced from a representation | CYR-DOC-0084 for Typed AST metadata/handles |
| Lifecycle coordinator | Schedules dependencies and preserves/recomputes/invalidates facts | CYR-DOC-0085 for frontend; CYR-DOC-0086 for session/snapshot coordination |
| Boundary validator | Checks required facts, versions, scope and completeness before handoff | Proposed VLU validator; not yet implemented |
| Consumer | Uses a fact without independently redefining it | Lowering under CYR-DOC-0088; IR verifier under owning IR specs |

A document naming an authority does not prove that a concrete producer, API, pass ID or executable implementation exists.

## 4. Semantic fact producer matrix

| Fact family | Semantic authority / rule owner | Producer responsibility | Representation / identity domain | Required prerequisites | VLU acceptance requirement | Closure status |
|---|---|---|---|---|---|---|
| Source/configuration snapshot | CYR-DOC-0086 | Session binds source, project/dependency graph, compiler/language, configuration and target inputs | Canonical Snapshot ID, Source File ID/revision, project/unit and configuration identities | Declared input set and compatible compiler context | All consumed artifacts/facts resolve to one compatible canonical snapshot | Contract proposed; exact ID allocation/encoding Open |
| Parsed syntax and recovery status | CYR-DOC-0002 / approved grammar | Lexer/parser produce syntax nodes and explicit recovery/error state | AST Node ID, source file/revision and SourceSpan/provenance | Approved lexical/grammar contract and source snapshot | No recovery/error node in accepted lowering closure unless explicitly supported by the approved profile | Grammar and source coordinate policy remain open |
| Declaration identity and name binding | CYR-DOC-0003 / approved name-resolution authority; orchestration in CYR-DOC-0085 | Resolver maps each name occurrence to one declaration/Symbol ID or explicit unresolved/ambiguous state | Symbol ID plus module/unit/snapshot scope; AST reference | Parsed declarations, scope/module context, imports/visibility rules | Every consumed reference has one valid resolved declaration identity; no textual re-lookup | Producer role identified; exact normative contract and Symbol ID scope Open |
| Source type identity and expression typing | CYR-DOC-0025 and related source type authorities; orchestration in CYR-DOC-0085 | Type analysis assigns source Type identity and expression/type facts | Type ID distinct from IR Type, LLVM carrier and ABI identity; typed node reference | Resolved bindings, source type inventory, operation/type rules | Total non-error type facts for every consumed typed expression/place/call | GA-05 blocking; Type ID and type rules not closed |
| Selected operation / overload / conversion | CYR-DOC-0025 and applicable overload/trait specifications | Resolver/type analysis records selected callee, overload, trait impl and conversion decision | Stable selected declaration/operation identity and decision reference | Resolved names, source types, candidate set and language selection rules | Lowering consumes the selected operation; it must not repeat or alter selection | Semantic authority and exact producer interface Open |
| Call graph and recursion facts | CYR-DOC-0003/0026 and approved declaration/call semantics; CYR-DOC-0085 orchestration | Module/function semantic graph analysis resolves direct-call edges and proves required recursion/effect constraints | Function/Symbol identity, graph revision and snapshot | Complete declaration set, resolved call targets, approved call syntax/semantics | Module-scoped proof valid for the exact snapshot; unresolved/unknown edges reject | GA-06/07/08 open; no producer schema |
| CFG, reachability and divergence | CYR-DOC-0026 source control-flow semantics; CYR-DOC-0091 owns IR CFG structure | Frontend control-flow analysis builds source CFG and computes reachability, exits, divergence and merge facts | CFG/function/block/edge identities, source provenance and revision | Typed operations and approved control-flow grammar/semantics | Complete CFG facts required by the selected IR profile; diverging paths cannot be treated as normal return | Producer responsibility identified; source CFG schema and identity Open |
| Effects and termination | CYR-DOC-0026 and approved effect/call contracts; CYR-DOC-0085 orchestrates | Effect analysis derives call/operation effects and normal-return/exceptional/diverging behavior | Effect summary ID/version, function/call identity and dependency graph revision | Resolved calls, operation semantics, CFG and external/foreign contracts | Every call's required effect/termination facts are explicit and current; Unknown is rejection | Call/effect closure audit says insufficient proof; no closed effect model |
| Canonical Place and projections | CYR-DOC-0083 shared Place model; source ownership authority CYR-DOC-0027; type/layout authorities | Place analysis creates canonical Place identities and validates projection/type/access well-formedness | Place ID, root identity, projection path, type and provenance; distinct from Node/Symbol/Type/address IDs | Resolved binding, source types, supported projection/type/layout rules | Required Place references must be canonical and current; never infer Place from address or AST ID | PLACE-001…019 open; GA-05 blocking |
| Initialization and Move state | CYR-DOC-0027 source ownership rules and CYR-DOC-0083 shared model | Ownership dataflow computes initialized/uninitialized/maybe-initialized and Move transitions | MovePath/Place identity, CFG point/revision, fact identity | Canonical Places, typed operations, CFG and Move/Copy rules | Every required read/move/drop has a valid state proof on all relevant paths | Granularity and propagation Open (PLACE-006/007) |
| Borrow and reborrow facts | CYR-DOC-0027 and CYR-DOC-0083; pointer rules also CYR-DOC-0050 | Borrow analysis computes borrow identity, access mode, region, parent/reborrow relation, escape and suspension constraints | Borrow ID, Place ID, CFG program-point/region identity and provenance | Canonical Places, CFG, call escape summaries, lifetime and pointer rules | Required borrow proofs complete; missing/unknown evidence cannot be treated as permission | Schema/region algorithm Open (PLACE-009…012/015/016) |
| Drop and cleanup obligations | CYR-DOC-0027 / CYR-DOC-0083; runtime cleanup authority where applicable | Drop analysis tracks exactly-once obligations, transfer, partial destruction and exit cleanup facts | Drop obligation ID linked to Place/MovePath, CFG exits and cleanup path | Initialization/Move facts, type Drop behavior, CFG and runtime panic/cancel rules | Every obligation is accounted for and preserved/transferred/discharged exactly once | Representation/cleanup and unwind/cancellation Open (PLACE-013/014) |
| Source provenance | CYR-DOC-0084 representation requirements; lexer/source coordinate contract; CYR-DOC-0088 preservation | Frontend source map records direct, transformed, multi-origin and synthetic provenance | Source File ID/revision, SourceSpan and provenance graph identity | Source coordinate policy and node/transform identity | Every diagnostic-relevant consumed node/fact has valid source or explicit synthetic origin | Invariants proposed; coordinate units/schema Open (TAST-002/009/015) |
| Frontend artifact identity | CYR-DOC-0084; snapshot ownership CYR-DOC-0086 | Representation builder assigns AST/Resolved AST/Typed AST/Frontend IR identities and cross-references | Node ID, Symbol ID, Type ID, Place ID, CFG ID; all distinct | Identity-domain and lifetime contracts | Every fact handle points to the exact artifact and snapshot revision | Identity rules partially specified; TAST-003/004/018 open |
| Source-to-logical-IR type mapping | CYR-DOC-0094 receiving IR type authority plus approved source type semantics | Mapping contract/validator maps approved source Type to logical IR Type | Source Type ID → IR Type ID with mapping schema/version | GA-05 source type inventory, IR type contract and conversion semantics | Total approved mapping for all consumed source types; no LLVM carrier shortcut | Blocking; no approved mapping |
| Lowering preservation disposition | CYR-DOC-0088 | Lowering adapter declares preserve/recompute/invalidate for every consumed fact | Source fact handle to IR entity/evidence mapping | Valid VLU and receiving IR contracts | No relied-upon fact silently dropped; each has equivalent IR form, evidence reference or approved proof | LOWER-014 and evidence schema Open |
| VLU acceptance verdict | P1-01 VLU validator proposal; semantic authorities remain upstream | Compiler-owned validator checks exact profile, facts, producers, dependencies, scope and freshness | VLU capability/verdict ID bound to canonical Snapshot ID and contract versions | All required upstream facts and complete dependency closure | Accepted only after atomic validation; Unknown/Missing/Stale/Conflict rejects | Proposed only; no validator exists |

## 5. Critical distinction: authority does not equal implementation

The matrix deliberately uses role language rather than claiming concrete pass names or APIs.

Examples:
- CYR-DOC-0083 is the shared Place/borrow representation contract; it does not mean a Place analysis pass exists.
- CYR-DOC-0085 defines frontend orchestration and fact lifecycle; it does not itself become the type checker, borrow checker or CFG semantic authority.
- CYR-DOC-0086 supplies snapshot/session identity; it does not compute semantic facts.
- CYR-DOC-0084 defines representation requirements; a Type ID or Place ID field in Typed AST does not prove the fact was correctly produced.
- CYR-DOC-0088 requires semantic preservation; it does not authorize lowering to invent missing facts.
- CYR-DOC-0092 governs post-IR analysis validity; it does not own frontend fact production.

No code-level producer or implementation is claimed by this document.

## 6. Cross-domain identity constraints

The following identities must remain distinct:

- Snapshot ID / source revision — CYR-DOC-0086.
- Source File ID / SourceSpan — source manager and frontend source contract.
- AST Node ID — CYR-DOC-0084.
- Symbol ID — name-resolution authority and CYR-DOC-0084 representation.
- Source Type ID — source type authority.
- Place ID / MovePath ID / Borrow ID / Drop obligation ID — ownership/Place domain.
- CFG / block / edge / program-point identity — control-flow domain.
- IR Type / IR value / IR block identity — receiving IR contracts.
- VLU capability/verdict identity — lowering-boundary validation domain.
- ABI/PPP plan identity — later target/physical passing domains.

A stable Node ID is not a semantic fact. A Symbol ID is not a Place ID. A Place ID is not a pointer/address. An LLVM i64 is not a source Type ID. A VLU acceptance verdict is not a producer result.

## 7. Validity and invalidation model

The minimum per-fact record contract should include:

1. Fact family and schema/version.
2. Authoritative producer identity and implementation version.
3. Semantic authority/specification version.
4. Subject identity and scope (node, declaration, function, module, project, etc.).
5. Canonical Snapshot ID and relevant source/artifact revisions.
6. Explicit prerequisite fact/artifact/configuration references.
7. Result state: valid, error, unknown/unavailable, invalidated, or stale as appropriate.
8. Provenance and diagnostic origin where applicable.
9. Query/representation interface for consumers.
10. Preservation, recomputation and invalidation rules.

This is a proposed minimum record contract, not an approved serialized schema. CYR-DOC-0085 owns frontend fact lifecycle; CYR-DOC-0086 coordinates snapshot compatibility; CYR-DOC-0092 owns post-IR analysis validity. Each domain retains its own authority and result schema.

## 8. Required VLU acceptance rules

A VLU validator should fail closed when any of the following occurs:

- a required fact has no declared producer;
- the producer or schema version is incompatible;
- the fact belongs to another snapshot or scope;
- a prerequisite is missing, stale, invalidated or unknown;
- two authoritative results conflict;
- the transitive dependency closure is incomplete;
- a semantic fact is represented only by a display annotation or unvalidated cache entry;
- a required Place/ownership proof is absent;
- a source Type lacks an approved logical IR mapping;
- a module-wide call/recursion/effect premise has not been validated;
- a lowering preservation disposition is missing.

The VLU validator may verify the completeness and compatibility of facts. It may not repair a missing type, choose an overload, infer a Place, grant a borrow, invent a Drop obligation, or assert non-applicability without an approved authority and proof route.

## 9. Priority closure dependencies

| Priority | Dependency | Why it blocks producer closure |
|---|---|---|
| P0 | AUTH-01 / Path A vs Path B | Establishes which source authority is being implemented |
| P0 | GA-05 source type inventory and mapping | No valid source Type IDs or total source-to-IR mapping without it |
| P0 | GA-06/07/08/09/13 call, order, recursion, body/control flow | Determines call graph, CFG, effects and termination producer obligations |
| P0 | CYR-DOC-0025/0027 type and ownership semantics | Defines the facts type and ownership producers must compute |
| P0 | PLACE-001/006/009/010/013/017/018 | Place identity, MovePath, BorrowFact, NLL, Drop and IR evidence representation |
| P0 | TAST-002/003/004/011/012/018 | Source coordinate, Node/Symbol/Type/Place cross-reference and fact representation |
| P0 | FRONT-001…025 | Pass descriptors, fact production, dependency graph, invalidation, barriers and recovery |
| P0 | SESSION-001…028 | Snapshot identity, dependency graph, lifetime, cache and reuse validity |
| P0 | LOWER-001/002/003/004/005/006/007/014/017 | Lowering-unit scope, type/Place/ownership/CFG/effect mapping and preservation schema |
| P1 | CYR-DOC-0087 conformance | Producer/verifier conformance fixture model and independent oracles |
| P1 | CYR-DOC-0092 OPT-009/010/011/013/021/029 | Post-IR analysis identity, preservation, invalidation and interprocedural cache rules |

The dependency list is a prioritization aid, not a new decision register.

## 10. Required next artifacts

Before code-level producer APIs are specified:

1. Create a canonical fact-family catalogue with stable names and typed result states.
2. For each P0 family, identify the normative semantic authority and exact decision IDs.
3. Define producer input/output and subject scope; explicitly mark facts not needed by the first bounded profile.
4. Define cross-domain identity and lifetime rules without merging identity domains.
5. Define fact dependency edges and invalidation triggers under CYR-DOC-0085/0086.
6. Define stage barriers and verifier responsibilities under CYR-DOC-0085/0087.
7. Define VLU evidence references and acceptance checks under CYR-DOC-0088.
8. Only after owner decisions, derive concrete C++ types, pass descriptors, tests and APIs.

## 11. Status and non-claims

- This is an audit matrix, not an owner-approved producer registry.
- No semantic analysis producer, pass ID, API or implementation is claimed to exist.
- No source type inventory or source-to-IR mapping is approved; GA-05 remains blocking.
- Place/ownership semantics and proof producers remain open.
- No VLU validator or frontend pass manager is implemented by this document.
- Gate A and Gate B remain open.
- No Lexer/Parser/type-checker/CFG/ownership implementation is authorized by this audit.
- Compiler implementation progress remains 1/10 (10%).

## 12. Changelog

- **2026-12-22:** Audited semantic fact producer and authority responsibilities across CYR-DOC-0083/0084/0085/0086/0088/0092. Separated semantic authority, producer, representation owner, coordinator, validator and consumer; identified incomplete producer interfaces and closure dependencies. No owner decision or implementation status changed.


## 13. Dependency graph follow-up — 2026-12-22

The [Frontend Fact Dependency Graph and Stage Barriers Proposal](Cyrastra_P1_01_Frontend_Fact_Dependency_Graph_and_Stage_Barriers_Proposal_2026-12-22.md) turns the producer families in this matrix into a candidate dependency graph and stage-barrier sequence. It identifies module call graph, effects/termination and CFG/ownership as dependent domains, and requires explicit cycle protocols rather than arbitrary pass ordering. The graph is non-normative; it does not define concrete producer APIs or pass IDs.


## 14. Semantic producer closure package — 2026-12-22

The [Semantic Producer Closure Package](Cyrastra_P1_01_Semantic_Producer_Closure_Package_2026-12-22.md) converts this matrix into a closure order and minimum producer contract template. It requires each producer to define authority, artifact identity, fact identity/scope, prerequisites, output schema, completeness, failure states, validation, invalidation, determinism and publication. It also specifies that non-applicability must be represented by an explicit typed proof rather than absence of facts.

This does not create pass IDs or APIs. GA-05 remains blocking; all producer families remain proposals pending their owning decisions.


## 15. Minimal compiler-owned proof contract decomposition — 2026-12-23

Gate B Minimal Normative Change-Set Audit §22 decomposes the candidate P1-01 proof requirements into six typed contract families without creating a universal evidence authority:

- SnapshotCompatibility — session/snapshot compatibility check owned by CYR-DOC-0086; it is not a semantic producer.
- CallGraphCompleteness — frontend call/declaration analysis under approved source rules, coordinated by CYR-DOC-0085.
- CallGraphAcyclicity — derived graph property, required only if GA-08 selects recursion prohibition; otherwise an explicit fixed-point/effect protocol is needed.
- CallEffectSummary — source operation/call effects under approved source/control-flow authority, coordinated by CYR-DOC-0085.
- NormalReturnProof — derived function + transitive-callee proof; one syntactic return is not sufficient.
- CleanupNonApplicabilityProof — still unavailable pending GA-05 and source ownership/Drop/runtime closure.

ExceptionalExitClassification is a required dimension of the source CallEffectSummary/NormalReturnProof, not a seventh independent semantic authority. Source CFG facts before lowering are distinct from the IR CFG owned by CYR-DOC-0091. CYR-DOC-0085 owns frontend fact lifecycle; 0086 snapshot identity; 0087 conformance oracles; 0088 lowering handoff; 0092 post-IR analysis lifecycle.

PlaceNonApplicability and CleanupNonApplicability are distinct proofs. A proof for one cannot discharge the other. The contracts require category-specific typed outputs, exact subject/snapshot scope, dependency closure, provenance, validity states and invalidation; no generic EvidenceRecord schema or C++ API is approved.

All source/Gate A, FRONT, SESSION, FPC, LOWER, VLU and applicable Gate B decisions remain Open. No producer API or implementation is authorized.


## 16. ICP-1 Place/ownership proof applicability — 2026-12-23

The focused Place/Ownership Non-Applicability Audit §14 refines the candidate producer boundary:

- A profile-level proof may exclude projections, borrow/NLL, partial moves, user-defined Drop, async ownership, unsafe/raw-pointer and FFI machinery only after the owner approves the exact feature/type/operation envelope and the typed frontend rejects every out-of-profile construct.
- Source declaration identity/provenance, exact canonical Int64 identity, parameter binding, argument/result transfer and closed direct-call resolution remain required.
- GA-05 does not yet close binding mutability, source storage/address observability, implicit borrow, Copy/Move observability or external-call boundaries. Therefore no Place/ownership non-applicability result is currently valid.
- CleanupNonApplicabilityProof must be scoped to source ownership/Drop cleanup only (candidate name OwnershipCleanupNonApplicabilityProof). It cannot prove normal return or absence of panic/unwind/abort/cancellation/runtime cleanup; those remain CallEffectSummary / NormalReturnProof and runtime/IR obligations.

No proof producer or validator is implemented or authorized. GA-05 and applicable PLACE decisions remain Open.


## 10. Current ICP-1 D09 producer and evidence schema reconciliation — 2026-12-25

The earlier open status of EA-10/EA-11 producer selection in this matrix is superseded within ICP-1 by accepted decisions:

| Fact family | Current sole producer | Independent validation / consumer | Current status |
|---|---|---|---|
| PlaceNonApplicability | Frontend Profile Conformance Analysis under CYR-DEC-GATEB-PLACE-NA-001 | Separate Place-proof validator; VLU consumes the accepted verdict | Producer authority and ICP-1 subject/applicability Accepted; evidence schema proposal v0.1.1 Proposed; validation and issuance Open |
| OwnershipCleanupNonApplicability | Source Ownership/Drop Cleanup Analysis under CYR-DEC-GATEB-CLEANUP-NA-001 | Separate cleanup-proof validator; VLU consumes the accepted verdict | Producer authority and ICP-1 subject/exit coverage Accepted; evidence schema proposal v0.1.1 Proposed; validation and issuance Open |

The two proofs are independent. PlaceConformance cannot produce cleanup facts; cleanup analysis cannot establish that Place facts are unnecessary. CYR-DEC-P1-01-D09-PROOF-SCOPE-001 fixes the complete typed source-unit subject and role inventory. The proposal CYR-P1-01-D09-EVIDENCE-SCHEMA v0.1.2 supplies candidate typed payloads, explicit producer outcomes, separate validator verdicts, external freshness and exact snapshot/dependency closure.

CYR-DOC-0085 remains owner of frontend producer lifecycle/dependency coordination; CYR-DOC-0086 owns canonical snapshot/source-unit/dependency identities; CYR-DOC-0088 owns VLU atomic acceptance and lowering preservation. This matrix does not define or supersede those schemas. No proof instance, validator, VLU implementation or executable conformance is claimed.


## 17. ICP-1 applicability reconciliation — 2026-12-30

The broad producer families in §§4/9 predate the accepted ICP-1 bounded grammar and semantic profile. They remain useful as a general-language domain inventory, but must not be interpreted as requiring a full CFG, Move, Borrow/NLL, Place projection, Drop, overload, trait, conversion or module-graph analysis before the first compiler.

For current ICP-1 applicability, authority, minimum subject/prerequisites and remaining closure gaps, use the [ICP-1 Semantic Fact Producer Applicability Audit](audits/Cyrastra_ICP1_Semantic_Fact_Producer_Applicability_Audit_2026-12-30.md). The accepted profile still requires declaration/binding identity, exact Int64 type/signature checks, same-unit direct-call resolution, complete acyclic call-graph validation, compositional GA-13 effect/normal-return summaries, the D11 Int64 mapping, and **both independent D09 non-applicability proof families**.

This reconciliation narrows first-profile applicability only. It does not remove general-language semantic requirements or create a producer registry/pass API. The two D09 sole producer authorities are accepted; their evidence issuance, schemas, validators and executable conformance remain open. Other concrete producer interfaces remain open under FRONT-005. Gate A/B remain Open.
