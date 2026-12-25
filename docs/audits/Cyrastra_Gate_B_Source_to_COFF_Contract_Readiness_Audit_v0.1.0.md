# Cyrastra Gate B — Source-to-COFF Contract Readiness Audit

**Document ID:** CYR-GATE-B-SOURCE-TO-COFF-READINESS  
**Version:** 0.1.0  
**Date:** 2026-12-25  
**Status:** Cross-contract engineering audit / Proposed — non-normative; no owner decisions approved  
**Branch:** `develop`  
**Scope:** P1-01 one-source-unit, ordinary-function, direct-call, return and Windows x86-64 COFF object candidate  
**Reviewed authorities:** CYR-DOC-0074, 0083, 0085, 0086, 0087, 0088, 0089, 0091, 0092, 0094, 0095; Gate B evidence producer authority matrix; evidence lifecycle proposal; frontend dependency graph; Gate B readiness audit; Conformance Fixture Matrix v0.2.1; Gate A Closure Simulation Audit v0.1.1.

## 1. Executive conclusion

The current Gate B documents describe the correct high-level separation of semantic authority, orchestration, snapshot identity, lowering, logical IR, post-IR analysis, Smart Passing and target ABI classification. They are not yet a closed operational contract for the P1-01 source-to-COFF vertical slice.

The remaining blockers are not primarily missing architecture diagrams. They are unresolved acceptance and interoperability rules at the boundaries between those authorities.

This audit identifies seven hard closure areas:

1. **Snapshot compatibility:** CYR-DOC-0086 names the identity domains and conservative reuse principle, but the canonical snapshot encoding, dependency record schema, compatibility relation and target-independent fact reuse proof remain Open.
2. **Frontend fact lifecycle:** CYR-DOC-0085 establishes producer authority and dependency-aware scheduling, but exact pass/fact descriptors, stage barriers, publication semantics and invalidation protocol remain Open.
3. **VLU acceptance:** CYR-DOC-0088 states strong lowering preconditions, but no concrete VLU acceptance object, completeness oracle, module-context rule, immutable lifetime or atomic publication contract is approved.
4. **Lowering preservation:** CYR-DOC-0088 requires preservation or invalidation of semantic facts, but the exact per-fact disposition and verification evidence are not closed for the narrow P1-01 profile.
5. **Logical IR and verifier acceptance:** CYR-DOC-0089/0091/0094 define proposed domains, while CYR-DOC-0092 separates post-IR analysis lifecycle. The exact P1-01 opcode/signature/type/terminator subset and the composition of verifier outcomes remain unapproved.
6. **Target ABI:** CYR-DOC-0095 requires explicit target classification and cache dependencies, but the concrete Windows x64 profile, schema/version, parameter/result rules and caller/callee contract remain proposals.
7. **Smart Passing route:** package architecture is accepted, but PPP versus ABI-only for the first slice, SP-031 scope, plan schema and validator contract remain Open. No physical plan may be inferred or fabricated.

Gate A remains Open and is upstream-blocking for source syntax and source call/effect semantics. Gate B remains Open. No source-to-IR, VLU, ABI lowering or source-to-COFF implementation is authorized by this audit.

## 2. Authority map and status

| Concern | Primary authority | Current contract state | Consequence for P1-01 |
|---|---|---|---|
| Frontend scheduling and source fact lifecycle | CYR-DOC-0085 | Draft / Proposed; FRONT-001…025 Open | No executable frontend stage/barrier contract |
| Compilation context, snapshot identity and compatibility | CYR-DOC-0086 | Draft / Proposed; SESSION-001…028 Open | No canonical snapshot/dependency schema |
| Frontend-to-IR handoff and preservation | CYR-DOC-0088 | Draft / Proposed; exact VLU and preservation details open | No approved lowering capability |
| Frontend conformance oracle | CYR-DOC-0087 | Draft / Proposed; FPC-001…025 Open | Fixture matrix is design-only, not an executable oracle |
| Logical IR structure and operation model | CYR-DOC-0089 | Draft / Proposed | No accepted P1-01 opcode/operand/terminator profile |
| IR CFG and analysis | CYR-DOC-0091 | Draft / Proposed | No accepted CFG identity/revision/verifier protocol |
| Post-IR analysis lifecycle | CYR-DOC-0092 | Draft / Proposed; OPT-001…030 Open | No approved preservation certificate or analysis cache API |
| Logical IR types and layout | CYR-DOC-0094 | Draft / Proposed; TYPE-001…030 Open | No accepted canonical IR type mapping/layout environment |
| ABI classification and physical calls | CYR-DOC-0095 | Draft / Proposed; ABI-001…034 Open | No approved concrete Windows x64 call lowering |
| Place/ownership/borrow/Drop | CYR-DOC-0083 and source ownership authorities | Draft / Proposed; Place/Cleanup proof route unresolved | No accepted non-applicability evidence |
| Smart Passing | CYR-DOC-0074 | Draft / Proposed; SP-001…032 Open | No approved P1-01 PPP route or ABI-only substitution |

The table is an authority map, not a transfer of authority. A coordinator or validator may check a fact's presence and compatibility but may not become its semantic producer.

## 3. Seven hard closure areas

### 3.1 Snapshot identity and dependency-scoped compatibility

CYR-DOC-0086 correctly separates Compiler Context ID, Compilation Session ID, Snapshot ID, Project ID, Compilation Unit ID, Source File ID/revision, Configuration/Target Context ID, Dependency Graph Revision, Artifact ID and Cache identity.

It also correctly states that a path is not a source identity, a cache hit is not proof of validity, and unknown dependency impact requires conservative invalidation.

Still Open:
- canonical allocation, representation and lifetime of snapshot/source/configuration identities;
- exact source revision and content identity model;
- dependency-record schema and dependency graph revision semantics;
- compatibility rules for facts that intentionally do not depend on target settings;
- the relation between whole-session identity and fact-level dependency fingerprints;
- cache reuse and cross-session compatibility rules.

**Required closure property:** every fact and artifact must be bound to a canonical source/session context, while its declared dependency closure determines which configuration dimensions actually affect validity. A target-only change must invalidate target-dependent ABI classification and physical plans, not automatically destroy target-independent source typing or source CFG facts. Conversely, an incomplete dependency declaration must never permit reuse.

Do not solve this by choosing a single global hash that includes every configuration field for every fact, nor by omitting target context from ABI-dependent results. The exact representation and hashing algorithm remain owner decisions.

### 3.2 Frontend producer lifecycle and stage barriers

CYR-DOC-0085 already requires each semantic fact to have an identifiable producer, subject/scope, snapshot/revision, prerequisites, validity/invalidation contract, query interface and failure/unknown state. It also correctly says that a stage list is not an unconditional total ordering and that cyclic analyses need explicit convergence and failure behavior.

Still Open:
- exact pass/fact descriptor schemas and stable IDs;
- exact producer registry and query interfaces;
- stage barrier verifier sets and acceptance modes;
- atomic publication and rejection of mixed-generation producer results;
- mutation-scope rules for concurrent passes;
- exact dependency graph and invalidation propagation;
- diagnostic identity/provenance and deterministic ordering.

**Required closure property:** no downstream consumer may observe a partially published fact set or combine facts from incompatible producer generations. A pass result must identify the exact inputs it consumed and the outputs it produced. If dependency impact is unknown, invalidate/recompute rather than preserve optimistically.

CYR-DOC-0085 owns frontend orchestration; it does not own semantic facts assigned to type, binding, CFG, Place or ownership authorities.

### 3.3 VLU acceptance is not yet operational

CYR-DOC-0088 gives a sound candidate precondition list: parse/recovery status, resolved names, types, conversions, CFG/exits, ownership/borrow/initialization/Drop, Place/provenance, validated Smart Passing plan where consumed, source provenance and known IR/lowering contract.

However, a list of preconditions does not define an accepted VLU object.

Still Open:
- VLU unit granularity and module validation context;
- complete required-fact inventory for the selected source profile;
- exact distinction between Missing, Unknown, Unsupported, Invalid, Stale and Contradictory;
- immutable accepted-state/capability model and lifetime;
- atomic publication and concurrent producer rejection;
- dependency closure and compatibility checks;
- whether a rejected unit blocks only itself or a larger module/unit transaction;
- exact read-only lowering capability and invalidation behavior.

**Required closure property:** VLU acceptance must be a single fail-closed verdict over a complete, snapshot-compatible fact closure. It must not be a mutable collection of booleans. Acceptance must not be inferred from the absence of diagnostics, absence of Place records, a scalar type, or a parser success flag.

PlaceNonApplicability and CleanupNonApplicability are distinct proof families. The authority matrix still leaves the Place proof producer unresolved, and the cleanup proof producer/route is independently unresolved. Neither may be silently substituted for the other.

### 3.4 Lowering preservation and evidence discharge

CYR-DOC-0088 requires semantic preservation across type, binding, evaluation order/effects, CFG, Place/memory, ownership/borrow and Drop. It also requires every source fact to be preserved, recomputed, discharged by an equivalent verifier fact, or invalidated.

Still Open:
- exact fact-by-fact preservation/discharge matrix for the P1-01 admitted constructs;
- source declaration/parameter identity to IR function/parameter identity mapping;
- source TypeId to logical IR TypeId mapping;
- call argument order and result provenance mapping;
- proof obligations for no-Place and no-Cleanup profiles;
- verifier evidence required when a source fact is no longer represented directly;
- exact lowering transaction failure and partial-artifact policy.

**Required closure property:** every required source fact has exactly one explicit disposition at the boundary. No fact may disappear by omission, and no lowering pass may invent an equivalent proof. The disposition itself must be verifiable and tied to the input/output representation revisions.

### 3.5 Logical IR and verifier acceptance must remain layered

CYR-DOC-0089 owns the logical IR structural model; CYR-DOC-0091 owns CFG/dominance; CYR-DOC-0094 owns logical IR type/layout; CYR-DOC-0092 owns post-IR analysis lifecycle and preservation.

Still Open:
- exact P1-01 instruction and terminator subset;
- canonical function, signature, block, value and type identity scopes;
- exact direct-call operand/result schema;
- CFG exit/normal-return representation and relation to source effect proofs;
- target-independent versus target-aware verifier phases;
- composition rules for structural, type/signature and semantic-preservation verdicts;
- verifier versioning, failure states and artifact gating.

**Required closure property:** “verified IR” must not collapse distinct checks into one unexplained boolean. Structural validity, type/signature validity, source-to-IR semantic preservation and target-aware ABI validity must retain separate results and provenance. Backend emission may proceed only when the exact required conjunction for that boundary is satisfied.

### 3.6 Windows x64 ABI profile is not closed

CYR-DOC-0095 establishes mandatory ABI classification and correctly separates logical signatures from ABI-lowered signatures. It also requires complete classification dependencies and invalidation when the target, ABI, layout, signature or toolchain inputs change.

Still Open:
- target ABI profile schema and version/compatibility rules (ABI-004/005);
- logical signature and signature identity schema (ABI-001/002);
- default calling-convention identity (ABI-003);
- parameter and result classification schemas (ABI-007/008);
- exact Windows x64 parameter/result classification and hidden parameter rules;
- register/stack/stack-alignment/call-preserved state contract;
- caller/callee consistency and target/toolchain fingerprint;
- ABI cache dependency key and invalidation;
- ABI-to-backend legalization receiver contract with CYR-DOC-0096.

The separate Windows x64 Int64 proposal is not an accepted profile. It cannot authorize physical call emission until its exact classification and caller/callee obligations are recorded in the canonical ABI owner document and covered by accepted fixtures.

### 3.7 Smart Passing remains a real decision, not an assumed optimization

The separate Smart Passing package architecture is accepted at project level. That does not establish a package codebase, API, plan schema, validator or conformance suite.

Still Open:
- PPP versus an independently approved ABI-only route for P1-01;
- whether P1-01 needs any Smart Passing transformation at all;
- SP-031 scope for non-call transfers;
- plan identity/schema/version and evidence references;
- compiler-owned semantic validation and ABI validation handshake;
- safe fallback behavior and preservation/invalidation rules.

**Required closure property:** if PPP is selected, it remains an untrusted proposal and the compiler validates it against source semantics, ownership/Place evidence, logical signature, layout, target ABI and backend capabilities. If an ABI-only path is selected, it must be approved as its own route, not treated as an implicit fallback. No physical passing strategy may be inferred from a logical scalar type.

## 4. Cross-contract invariants that must survive closure

| Invariant | Required interpretation | Invalid shortcut |
|---|---|---|
| Identity domains are distinct | Snapshot, source file/revision, source declaration, source type, IR function/value/type, ABI profile and physical signature have separate identities and explicit mappings | Reusing one ID across domains |
| Fact authority is singular | Every semantic fact has one owner/producer; validators check, coordinators schedule, consumers use | VLU or pass manager invents facts |
| Snapshot compatibility is dependency-scoped | Facts are reusable only when their complete dependencies remain compatible | Path equality or cache hit means valid |
| Unknown is not success | Missing, Unknown, Unsupported, Invalid, Stale and Contradictory remain non-success states | Treating absent proof as “not applicable” |
| VLU is atomic | Lowering receives a complete immutable acceptance capability for one compatible unit/context | Mutable booleans or partial fact bundles |
| Lowering is semantics-preserving | Every required fact is preserved, recomputed, discharged with equivalent evidence or invalidated | Silent metadata loss |
| IR verification is layered | Structural, type/signature, semantic preservation and target ABI checks have distinct outcomes | One global verified flag |
| Logical and physical calls are separate | Source/logical call semantics precede target ABI transport | Inferring ownership from register/stack form |
| ABI classification is mandatory | Every physical call has an approved target/profile classification | Generic LLVM default or silent fallback |
| Smart Passing cannot redefine semantics | PPP is validated against semantics and ABI; ABI-only is a separately approved route | Treating physical strategy as source ownership |
| Object publication is gated | No object from invalid or unverified required input | Partial object left as successful output |

## 5. Conformance coverage crosswalk

The current Conformance Fixture Matrix v0.2.1 has 137 unique scenarios, all Blocked. Existing fixture families provide useful planned coverage:

| Contract area | Existing planned fixture coverage | Remaining evidence limitation |
|---|---|---|
| Source identity, typing and profile conformance | P1-SEM-019…030; P1-LEX-001…009 | Proposed expected results only; no executable producer/oracle |
| Call binding, argument mapping and call graph | P1-CALL-001…003; P1-CFG-010…016 | Depends on unresolved GA-06/07/08/09/13 semantics |
| Place and cleanup applicability | P1-PLC-007…012 | Producer/authority and proof schemas unresolved |
| VLU and evidence validity | P1-VER-009…020 | No approved VLU schema, publication API or independent validator |
| Lowering preservation and result provenance | P1-IR-016…020 | No accepted opcode/identity/type mapping or disposition oracle |
| ABI classification and invalidation | P1-ABI-001…010 | No approved target ABI profile or backend receiver |
| Smart Passing candidate validation | P1-SP-001…007 | PPP-vs-ABI-only and SP-031 unresolved |
| Composition to COFF boundary | P1-E2E-001…004 | Scenario design only; no source compiler or object-generation evidence |

No new fixture is added by this audit. The current matrix already contains scenario IDs for the principal blockers; the problem is that the owner contracts and executable oracle do not yet exist. Adding duplicate scenario labels would not close the missing authorities.

## 6. Dependency-ordered Gate B closure sequence

This is a recommended review order, not an accepted decision:

1. **Upstream Gate A contract:** settle P1-01 source profile, type/return/call/effect/normal-return semantics, declaration identity and diagnostic boundary.
2. **Canonical identity and compatibility:** close CYR-DOC-0086 identity/dependency compatibility, including dependency-scoped target independence.
3. **Producer and invalidation contract:** close CYR-DOC-0085 fact descriptors, stage barriers, publication and invalidation, without taking over semantic ownership.
4. **Place/Cleanup evidence:** select separate proof producers and close proof applicability under the exact P1-01 profile.
5. **VLU acceptance:** close CYR-DOC-0088's complete fact inventory, module context, immutable acceptance, atomicity and lifetime.
6. **Logical IR profile:** close CYR-DOC-0089/0091/0094's P1-01 structural, CFG, type and call/return profile.
7. **Lowering preservation:** approve the per-fact source-to-IR mapping/disposition and verifier evidence.
8. **Post-IR verifier lifecycle:** close CYR-DOC-0092 analysis identity, preservation/invalidation and distinct verifier verdicts.
9. **ABI profile:** approve Windows x64 profile schema/version, exact Int64 classification, caller/callee rules and backend handoff.
10. **Smart Passing route:** explicitly select PPP or a separate ABI-only route, then close validation and SP-031 scope as applicable.
11. **Executable conformance:** implement independent oracles and run the blocked fixtures; only then claim Gate B closure for the slice.

Some specification drafting can proceed in parallel, but no later layer may assume an unresolved upstream semantic decision.

## 7. Safe work versus blocked work

### Safe without new owner decisions
- Maintain cross-document authority and decision registers.
- Audit consistency, identity-domain separation and dependency ordering.
- Improve traceability and fixture mapping without changing expected outcomes.
- Specify test harness architecture at a non-normative level.
- Continue Stage 0 infrastructure work that does not pretend to compile Cyrastra source.

### Blocked pending owner decisions
- Implementing VLU or semantic fact ledger APIs from proposed schemas.
- Implementing source semantic producers or frontend barriers as normative behavior.
- Building a typed Cyrastra frontend or source-to-IR lowering.
- Selecting a concrete IR opcode/terminator inventory for P1-01.
- Emitting physical calls or returns using the proposed ABI profile.
- Implementing PPP/Smart Passing plan execution or silently substituting ABI-only.
- Claiming source-to-COFF conformance.

## 8. Required owner decisions and exit criteria

Gate B should not be declared closed for P1-01 until all of the following are true:

- [ ] Gate A upstream source profile and call/effect semantics are Accepted.
- [ ] Canonical snapshot identity and dependency-scoped compatibility are Accepted.
- [ ] Required semantic facts have one authoritative producer, explicit result state and invalidation contract.
- [ ] PlaceNonApplicability and CleanupNonApplicability have separate accepted proof routes.
- [ ] VLU completeness, context, atomicity, immutability and lifetime are Accepted and testable.
- [ ] Logical IR function/signature/call/return/CFG/type profile is Accepted.
- [ ] Every required source fact has an explicit lowering preservation/recompute/discharge/invalidate disposition.
- [ ] Structural, type/signature, semantic-preservation and target-aware ABI verifiers have distinct results and accepted composition rules.
- [ ] Windows x64 ABI profile and caller/callee classification are Accepted and tested.
- [ ] Smart Passing route is explicitly selected or explicitly excluded for the slice; no implicit fallback remains.
- [ ] Conformance oracles and executable fixtures pass, including negative/stale/mixed-snapshot cases.
- [ ] COFF object publication is gated on all required accepted results and has no executable/runtime claim.

## 9. Status and non-claims

- This audit is non-normative and does not change any canonical owner decision.
- All CYR-DOC-0085/0086/0088/0092/0095 and related v0.2 specifications remain Draft / Proposed.
- Gate A and Gate B remain Open.
- The P1-01 Conformance Fixture Matrix v0.2.1 remains 137 unique scenarios, all Blocked.
- No source Lexer/Parser, typed frontend, VLU, source-to-IR, ABI lowering or source-to-COFF implementation is authorized by this audit.
- Stage 0 bootstrap infrastructure remains the only completed compiler implementation milestone.
- Compiler implementation progress remains **1/10 (10%)**.

## 10. Changelog

- **0.1.0 — 2026-12-25:** Initial cross-contract readiness audit following the Gate A source-to-COFF closure simulation. Reconciles snapshot/session, frontend producer lifecycle, VLU, lowering preservation, logical IR/verifier, Windows x64 ABI and Smart Passing. No owner decision or implementation authorization added.
