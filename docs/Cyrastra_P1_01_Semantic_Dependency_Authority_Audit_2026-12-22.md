# P1-01 Semantic Dependency and Authority Audit — 2026-12-22

**Branch:** `develop`  
**Baseline HEAD:** `f3e31509a0145a332a719cf310c3763845ddce3a`  
**Scope:** bounded cross-contract audit of the semantic fact producer matrix, minimum semantic fact/exclusion-proof audit, frontend dependency graph/stage barriers, Gate B dependency register, and the proposed CYR-DOC-0074/0083/0088/0091/0095 contracts.

## 1. Executive result

The checked documents are mutually consistent at the level of authority boundaries and unresolved status. They do not establish an implementation-ready semantic pipeline. The principal blocker is not a newly discovered contradiction; it is the explicit absence of closed source authority, producer schemas, proof producers and conformance oracles.

No source-language rule, analysis algorithm, pass ID, C++ API, or owner decision is created by this audit.

## 2. Authority and status findings

1. **Source semantics remain upstream.** CYR-DOC-0026 owns source control-flow/execution meaning; CYR-DOC-0027 and applicable source authorities own ownership/lifetime/Drop; CYR-DOC-0025 and related authorities own source type semantics. The new CYR-DOC-0083/0088/0091/0095 documents define shared or downstream proposed contracts and do not replace missing historical source authority.
2. **Place identity is not SSA identity.** CYR-DOC-0083 explicitly distinguishes semantic Place identity from raw addresses; Gate B correctly says choosing SSA does not bypass Place/ownership facts.
3. **A one-return body is not a normal-return proof.** The semantic minimum audit, producer matrix, CFG proposal and Gate B register all preserve divergence, exceptional/unwind and cleanup behavior as explicit obligations. A direct call cannot be assumed pure, finite or non-throwing.
4. **Call effects need a producer and current dependency evidence.** The producer matrix identifies the authority and intended responsibility, but records no closed effect model or producer schema. The dependency graph correctly notes that recursive/mutually recursive call graphs may require fixed-point effect analysis, unless an owner-approved restriction is defined and verified.
5. **Non-applicability is not established by syntax exclusions.** The semantic minimum audit and stage-barrier proposal require a typed, compiler-checkable proof scoped to the exact profile and snapshot. Until such proof exists, Place/ownership/borrow/initialization/Drop applicability remains Unknown; it must not be changed to NotApplicable by a Boolean shortcut or by the scalar/one-block label.
6. **Smart Passing does not close the return boundary.** CYR-DOC-0074 distinguishes argument passing from result/return transfer; SP-031 remains Open. ABI physical result placement cannot supply source-level ownership, initialization or Drop semantics.
7. **Lowering must preserve semantic facts.** CYR-DOC-0088 requires preserve/recompute/invalidate dispositions for consumed facts. A structural IR verifier or ABI classifier cannot substitute for source semantic validation.

## 3. Producer-closure gaps

The producer matrix identifies responsibility and closure state, but does not yet provide concrete normative producer contracts for:
- source Type identity and total expression typing;
- resolved declaration/callee identity and module call graph;
- source CFG, reachability and divergence;
- call effect/termination summaries;
- canonical Place/projection and ownership applicability;
- initialization/Move, borrow/reborrow and Drop/cleanup facts;
- source-to-logical-IR Type mapping;
- snapshot-bound fact freshness, invalidation and atomic VLU publication.

This is consistent with the matrix's own status: no semantic producer, pass ID, API, VLU validator or frontend pass manager is claimed to exist. Do not turn the responsibility map into an implementation claim.

## 4. Dependency ordering confirmed

The reviewed proposals support this dependency order as a planning model, not an accepted implementation plan:

1. AUTH-01 and normative source authority/grammar.
2. Detailed GA-05 source Type/value/transfer contract.
3. Declaration binding, call graph, CFG, evaluation/effects and termination.
4. Place/ownership/borrow/initialization/Drop facts or a typed profile-scoped non-applicability proof.
5. Logical IR type/signature mapping, provenance and verifier obligations.
6. ABI classification and Smart Passing boundary, including SP-031.
7. Conformance fixtures and independent verifier oracles.
8. Implementation only after the relevant owner decisions and gates close.

The dependency graph's B0–B7 barriers remain proposed labels, not implemented stages or pass IDs.

## 5. Decision-state reconciliation

- ICP-1 Option A direction: Accepted for the initial working compiler only.
- Detailed GA-05 source Type contract: Open / blocking.
- AUTH-01: Open; Path A/Path B unselected.
- Gate A and Gate B: Open.
- Call/effect/termination and recursion rules: Open.
- Place/ownership/borrow/initialization/Drop applicability: Unknown until source contract and proof/analysis are closed.
- SP-031 result/return transfer: Open.
- VLU, semantic producers, frontend pass manager and source-to-IR pipeline: not implemented.
- Compiler progress: 1/10 (10%).

## 6. Changes and non-changes

This audit is a new evidence record only. No source rule was approved, no proposal was promoted to normative authority, no gate was closed, no implementation was started, and no existing specification's status was changed. The reviewed contracts remain Draft / Proposed where previously marked so.

## 7. Limits

This is a bounded cross-contract audit of the named files and relevant sections. It is not a line-by-line audit of all tracked Markdown files, not a recovery of CYR-DOC-0002/0003/0025/0026/0027 originals, and not a proof that no additional contradiction exists elsewhere in the repository or external archives.

## 8. Next work

Continue with a dedicated call/declaration/CFG source-authority audit: reconcile GA-06/07/08/09/13 against the surviving master archive §§27/36, the Source Verification Matrix and the proposed CFG/effect contracts. Preserve the distinction between historical proposals and accepted owner decisions. Do not create source fixtures or implement frontend stages before Gate A closure.
