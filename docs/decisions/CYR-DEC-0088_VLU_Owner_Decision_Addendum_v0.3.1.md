# Cyrastra — VLU Owner Decision Addendum

**Document ID:** CYR-DEC-0088-VLU-001  
**Version:** 0.3.1  
**Decision date:** 2026-12-25  
**Authority:** Project technical decision, exercised under the project owner's explicit delegation to independently approve well-supported technical decisions  
**Canonical owner:** CYR-DOC-0088  
**Status:** Selected VLU architecture decisions Accepted; dependent semantic contracts and implementation remain blocked  
**Branch:** `develop`

## 1. Decision scope

This addendum resolves VLU-OD-01…10 in the P1-01 VLU closure review and establishes a conservative default for VLU-OD-11. The decisions are architectural and bounded to the first compiler profile. They do not approve full-language grammar/type extensions beyond the accepted ICP-1 profile, proof instances, general ABI/Smart Passing policy, a public API, serialized hosting schemas or implementation. Producer authorities for the two non-applicability proof families are selected separately by CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001.

The decisions were checked against:
- CYR-DOC-0084 v0.2 Typed AST / Frontend IR authority;
- CYR-DOC-0085 v0.2 frontend pass and fact lifecycle;
- CYR-DOC-0086 v0.2 session/snapshot identity;
- CYR-DOC-0088 v0.2 lowering boundary;
- CYR-DOC-0092 post-IR lifecycle;
- the VLU Contract Closure Review;
- the Snapshot Identity and Frontend Fact Lifecycle owner-resolution packets;
- the Evidence Producer Authority Matrix and cross-spec contradiction audit.

No direct contradiction was found. The decisions preserve the project's performance-first architecture by avoiding a duplicate frontend graph, preventing target ABI concerns from contaminating logical lowering, and making validation immutable and fail-closed.

## 2. Accepted decisions

### VLU-OD-01 — Lowering-unit granularity

**Accepted:** one VLU per source function, dependent on a separately validated immutable module-validation context.

The module context must cover every module-scoped premise required by the function, including declaration inventory, duplicate/namespace checks, name binding and call-graph/effect constraints admitted by the selected source profile. A function VLU cannot certify a module-wide property from a function-local view.

**Rationale:** function-level units provide useful isolation and incremental work; a shared module context prevents unsound independence assumptions. This is a dependency boundary, not a promise that all functions compile independently.

### VLU-OD-02 — VLU representation

**Accepted for P1-01:** a read-only Typed-AST-backed view. Do not materialize a separate Frontend IR solely to implement VLU.

Reopen this decision only if an approved source construct or lowering invariant demonstrably requires normalized operation-level identity, graph structure or transformation semantics that the Typed AST cannot represent without duplication or ambiguity. Such a future representation must be justified by an explicit contract and performance/maintenance evidence.

**Rationale:** avoids a second frontend representation, conversion cost, duplicated identity/provenance and synchronization burden in the first compiler. The wider architecture retains a Frontend IR extension point.

### VLU-OD-03 — Acceptance state model

**Accepted:** separate the candidate from the immutable accepted capability and its verdict. The required conceptual outcomes are:
- **Candidate:** assembled but not consumable by normal lowering;
- **Accepted:** all required checks passed for the exact pinned context;
- **Rejected:** required validation failed or evidence is absent/invalid;
- **Stale:** formerly accepted, but one or more compatibility premises no longer hold.

Unknown, Missing, Unsupported, Conflicting, Invalid and InternalFailure remain distinct rejection reasons/details; they must not be collapsed into acceptance or silently reclassified as ordinary source errors. Exact enum/API representation remains implementation-open.

### VLU-OD-04 — Snapshot binding

**Accepted:** VLU references the canonical snapshot identity owned by CYR-DOC-0086. It must not mint a competing compilation snapshot identity.

VLU additionally records exact artifact revisions, producer-result references and dependency closure. Those references refine the consumed evidence; they do not replace the canonical snapshot binding.

### VLU-OD-05 — Dependency closure

**Accepted:** VLU acceptance requires complete transitive dependency closure. Fact producers declare their direct dependencies; the frontend lifecycle coordinator validates/maintains frontend dependency edges; the VLU validator checks that the closure is complete, current and compatible.

The VLU validator may reject an incomplete or conflicting closure but may not manufacture facts or infer missing dependencies. Unknown dependency impact fails closed.

### VLU-OD-06 — Lifetime

**Accepted:** the VLU capability retains an immutable snapshot/artifact lifetime token or equivalent owning handle. A bare borrowed pointer/span is insufficient unless its lifetime is statically or dynamically guaranteed for the entire use.

The handle cannot outlive the storage it references. Acceptance and lowering must observe one pinned immutable generation. Concrete memory-management and reclamation mechanisms remain implementation-open.

### VLU-OD-07 — Validation publication

**Accepted:** VLU acceptance is atomic against one pinned snapshot and complete dependency closure. No consumer may observe a partially accepted capability. If validation fails, is cancelled, or loses snapshot compatibility before publication, no Accepted capability is published.

This is a logical atomicity requirement; no mutex, lock-free algorithm, database or transaction implementation is selected.

### VLU-OD-08 — Module-scoped semantic checks

**Accepted:** module-wide checks are represented by an explicit immutable module-validation context referenced by every dependent function VLU.

The context is produced from authoritative frontend analyses and carries its own subject, snapshot, dependency closure and verdict. It must include only checks required by the approved source profile, but may not omit a required module-wide premise. Invalidation of the context invalidates dependent function VLU capabilities.

### VLU-OD-09 — Target dependency

**Accepted:** VLU semantic payload and source-to-logical-IR mapping are target-independent. VLU must not contain target-specific ABI classification, physical register/stack assignments, LLVM carrier assumptions, data-layout decisions or PPP physical plans.

Target-specific work occurs after logical IR validation under the target/ABI authorities. A target-context change alone does not invalidate source-semantic facts whose dependency closure excludes target dimensions; it does invalidate target-dependent physical results. Reuse of an accepted VLU across target contexts still requires the explicit CYR-DOC-0086 compatibility verdict and must not be inferred.

### VLU-OD-10 — Evidence-to-IR preservation

**Accepted:** every consumed semantic fact receives an explicit per-fact lowering disposition under CYR-DOC-0088:
1. **Preserve** — carry an equivalent fact/provenance into logical IR;
2. **Recompute** — delegate to an approved receiving analysis that owns the fact;
3. **Invalidate** — mark unavailable only when no downstream consumer relies on it and the invalidation is explicit.

No silent dropping. Structural IR verification cannot substitute for semantic-preservation validation. The receiving analysis must not be treated as producer of the original source fact.

### VLU-OD-11 — Partial output

**Partially resolved with a conservative default; full compilation policy deferred.**

A rejected/stale VLU can never produce a function marked as successfully lowered or verified. An independent function may proceed only when the accepted module context and complete dependency graph prove that its required closure is unaffected. Diagnostic-only partial IR, module transaction policy and user-facing partial-build behavior remain deferred to the compilation/build contract.

No partial output may be reported as a successful complete build.

## 3. Explicitly not decided

The following remain open and are not implied by this addendum:
- full-language grammar, identifier and call/evaluation/termination extensions beyond the accepted bounded ICP-1 profile, plus parser implementation;
- source type families, aliases, inference, conversions and by-value semantics beyond the accepted canonical ICP-1 Int64/D06–D09 contract;
- logical IR entity/opcode/storage schemas and implementation beyond the accepted ICP-1 SourceTypeId-to-LogicalIRTypeId mapping entry and module-local TypeId relation;
- concrete PlaceNonApplicability wire/serialized schema, producer API, validator algorithm and proof issuance (logical schema and applicability subject accepted by CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001 and CYR-DEC-P1-01-D09-PROOF-SCOPE-001);
- concrete OwnershipCleanupNonApplicability wire/serialized schema, producer API, validator algorithm and proof issuance (logical schema and ICP-1 exit coverage accepted by CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001 and CYR-DEC-P1-01-D09-PROOF-SCOPE-001);
- general call effects, divergence, exception/unwind/cancellation and normal-return semantics beyond the accepted ICP-1 empty source-effect/compositional normal-return contract;
- general PPP mandatory versus ABI-classifier-only policy beyond the accepted ICP-1 Windows x64 ABI-only scalar call/result route;
- SP-031 result/return transfer;
- concrete VLU/pass/fact C++ API, storage layout, serialization and cache;
- exact diagnostic taxonomy and recovery-node schema;
- implementation authorization for parser, type checker, VLU validator or source-to-IR.

## 4. Conformance obligations

The following tests are required before VLU implementation can be declared conformant:
- function VLU without a valid module context is rejected;
- module-context invalidation stales every dependent VLU;
- a candidate cannot be consumed before Accepted publication;
- cross-snapshot and incomplete transitive dependencies are rejected;
- an expired snapshot/artifact lifetime token cannot be dereferenced;
- target-specific ABI data cannot enter the VLU semantic payload;
- target-only change preserves independent source facts but forces target-specific revalidation;
- every consumed fact has exactly one explicit preservation/recompute/invalidation disposition;
- failed/cancelled/stale acceptance publishes no partial capability;
- diagnostic-only partial output is never labelled a successful build.

The conformance fixture matrix records these as blocked scenarios. Passing requires executable producers and independent oracles.

## 5. Decision impact and review conditions

These decisions reduce first-slice representation duplication and clarify the lowering boundary without constraining later Cyrastra profiles. They are reversible at the architecture boundary if new language features demonstrate a concrete need, but changing them requires a documented contradiction or measurable cost—not preference alone.

Reopen only if:
- Typed AST cannot represent an admitted construct or required lowering invariant;
- function + module-context dependency causes a demonstrated correctness or unacceptable incremental-build problem;
- lifetime-token design cannot satisfy the project's memory/concurrency model;
- a target-independent logical contract proves impossible for an admitted source semantic;
- a per-fact preservation disposition cannot be validated soundly.

Any reopening must include a compatibility plan and new conformance fixtures. Until then, these decisions are binding for P1-01 design work.

## 6. Changelog

- **0.1.0 — 2026-12-25:** Accepted VLU-OD-01…10 and set conservative partial-output default for VLU-OD-11 under delegated technical decision authority. No language semantic decision or implementation permission was created.

## 19. Non-applicability producer authority reconciliation — 2026-12-25

CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001 now select the semantic producers consumed by VLU:

- PlaceNonApplicability is produced only by Frontend Profile Conformance Analysis under CYR-DOC-0085, for a complete typed subject and explicit approved applicability catalog.
- OwnershipCleanupNonApplicability is produced only by Source Ownership/Drop Cleanup Analysis in the CYR-DOC-0027/0083 ownership/Drop domain, coordinated by CYR-DOC-0085.
- Positive Place, initialization, Move, borrow/reborrow and Drop facts remain with their source semantic analyses.
- VLU validates producer authority, exact subject, profile, snapshot compatibility, dependency closure, completeness and freshness. It cannot produce, repair, widen or substitute either proof.

The producer-authority decisions and D09 proof-scope decision accept the exact ICP-1 applicability/exit coverage. CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001 now accepts the logical Place/Cleanup evidence schema and validation obligations. Concrete hosting/serialized schemas, producer APIs, independent validator algorithms, proof issuance and proof instances remain Open. VLU must reject missing, Unknown, Unsupported, Invalid, Stale, Conflicting, Cancelled, InternalFailure or partial evidence. No Place/ownership analysis is omitted merely by accepting producer authority or logical proof schema.



## 20. Accepted D09 logical evidence schema reconciliation — 2026-12-25

CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0 accepts the complete ICP-1 Place applicability and independent cleanup value/transfer/single-normal-exit subjects. CYR-DEC-GATEB-PLACE-NA-001 and CYR-DEC-GATEB-CLEANUP-NA-001 select their separate sole producers.

CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001 accepts CYR-P1-01-D09-EVIDENCE-SCHEMA v0.3.0 as the normative logical evidence envelope and validation contract. VLU must consume two independent, immutable, independently validated proof handles where required; it must not create, repair, widen, combine or reissue them. Function VLU validates exact membership in complete source-unit proof coverage and separately consumes the accepted immutable module-validation context.

The accepted schema does not define concrete serialized identity fields, 0085 producer-result/pass/fact APIs, 0086 identity/dependency encodings, 0088 VLU capability representation, atomic publication algorithm, proof-handle reclamation, validator algorithms or implementation. Those remain Open. No proof issuance, VLU implementation or lowering implementation is authorized by this addendum.

- **0.3.0 — 2026-12-25:** Reconciles current VLU open-items and producer authority text with accepted D09 proof scope and logical evidence schema. Concrete hosting schemas, algorithms and implementation remain Open.


## 21. Current bounded source-decision reconciliation — 2026-12-25

The Open items in §3 are now explicitly scoped to general-language extensions and implementation beyond the accepted ICP-1 profile. For ICP-1, the bounded lexical/concrete grammar, GA-05 canonical Int64 and D06–D09 semantics, D11 type mapping, GA-06…GA-13 call/return/effect rules, D12 Windows x64 ABI-only route and GA-14/15/16 bounded decisions have accepted owner dispositions. Their concrete implementation and executable conformance remain Open.

D09 proof scope and logical evidence schema are accepted by CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0 and CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001. Concrete 0085/0086/0088 hosting schemas, validator algorithms, proof issuance and VLU implementation remain Open.

- **0.3.1 — 2026-12-25:** Corrects stale scope wording and explicitly limits remaining VLU "not decided" items to full-language extensions/general policy and implementation beyond accepted ICP-1 decisions.
