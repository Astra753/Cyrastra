# Cyrastra P1-01 — Frontend Transactional Publication & Cyclic Analysis Safety Audit

**Document ID:** CYR-P1-01-FRONTEND-PUBLICATION-CYCLE-AUDIT  
**Version:** 0.1.0  
**Date:** 2026-12-25  
**Status:** Cross-specification engineering audit / Proposed — non-normative; no owner decisions recorded  
**Branch:** `develop`  
**Scope:** Analyze frontend semantic dependency cycles, producer result lifecycle, transactional publication, concurrent snapshot generations and VLU visibility under CYR-DOC-0085/0086/0088, the existing dependency graph and evidence lifecycle proposals.

## 1. Executive conclusion

The existing dependency graph correctly rejects arbitrary total pass ordering and requires explicit cycle protocols. The evidence lifecycle proposal also requires atomic publication and fail-closed VLU acceptance. These principles are not yet a complete operational contract.

The missing contract has two connected parts:

1. **Cycle control:** distinguish an acyclic dependency DAG from an admitted strongly connected analysis component (SCC), and require an owner-approved iteration/convergence protocol before scheduling an SCC.
2. **Publication control:** distinguish a producer's private candidate results from validated, atomically published facts visible to consumers. A completed computation is not automatically a published or current fact.

This audit proposes lifecycle boundaries, concurrency invariants and test scenarios. It does not choose a lock, transaction manager, worklist, fixed-point lattice, iteration order, scheduler, memory model, API or serialized schema.

## 2. Authority boundaries

| Concern | Authority / owner | Boundary |
|---|---|---|
| Frontend dependency scheduling, SCC handling, frontend fact lifecycle and invalidation | CYR-DOC-0085 | Coordinates analyses; does not create semantic facts |
| Compilation snapshot/session identity and compatibility | CYR-DOC-0086 | Binds immutable input/configuration generations; does not schedule semantic passes |
| Semantic meaning and producer outputs | Each owning language/semantic specification and its designated producer | Producer alone creates its fact family |
| VLU acceptance and frontend-to-IR handoff | CYR-DOC-0088 | Validates complete, current, compatible evidence; does not repair it |
| Post-IR analysis lifecycle | CYR-DOC-0092 | Applies after IR creation; does not substitute for frontend publication |
| Target ABI classification | CYR-DOC-0095 | Owns target-dependent physical classification |

A coordinator may stage, reject, invalidate or publish producer output under an approved lifecycle contract. It may not upgrade Unknown to Valid, synthesize semantic proof, or issue a fact on behalf of another authority.

## 3. Distinguish dependency cycles from execution order

The dependency graph is a partial order, not a pass list. A directed acyclic portion may be scheduled in any topological order permitted by declared prerequisites. A cycle means no topological ordering exists for that component; repeatedly running passes until output appears stable is not a valid implicit solution.

Candidate analysis classes:

| Class | Meaning | Candidate handling |
|---|---|---|
| Acyclic dependency component | Directed dependency subgraph has no cycle | Schedule after prerequisites are current |
| Admitted cyclic component | Owning specifications explicitly permit mutual dependency and define a protocol | Execute only under that protocol |
| Unresolved cycle | Dependency cycle exists but no approved protocol is attached | Block scheduling and VLU acceptance |
| Unsupported cycle | The selected source profile/specification prohibits the construct or dependency | Reject under the owning semantic authority |
| Failed/non-converged cycle | Approved iteration reaches a defined failure/resource boundary without admissible convergence | Emit owning diagnostic; publish no candidate as complete |

The graph coordinator may discover SCCs and report graph structure, but discovering a cycle does not authorize or semantically resolve it.

## 4. Cycle families and required contracts

| Potential cycle | Why it can occur | Required owner-level closure |
|---|---|---|
| Type inference ↔ trait/overload resolution | Candidate selection depends on inferred types while inference depends on selected operations | Type/trait authorities define candidate set evolution, monotonicity or other convergence argument, stopping rule and ambiguity/failure semantics |
| Call graph ↔ effect/termination summaries | Recursive or mutually recursive functions make summaries depend on callee summaries within the same component | Call/effect authority decides whether recursion is admitted; if admitted, defines summary domain, transfer function, convergence and conservative failure |
| CFG ↔ ownership dataflow | Ownership facts depend on CFG; an approved transformation or elaboration may change CFG | Source control-flow and ownership authorities define the mutation boundary and mandatory recomputation/preservation |
| Normalization ↔ semantic facts | Rewriting may change node identity, source mapping and semantic subjects | Representation/normalization authority specifies identity mapping and per-fact preserve/recompute/invalidate disposition |
| Incremental invalidation ↔ cache reuse | A dependency mutation can race with a consumer attempting to reuse an earlier result | 0085/0086 define generation checks and freshness barriers; cache hit is not a validity proof |

For each admitted SCC, an owner-approved contract must identify:
- participating fact families and exact producers;
- semantic authority for each family;
- input/output domain and scope of each analysis;
- dependency edges internal and external to the SCC;
- initialization/seed rule;
- iteration or worklist semantics and deterministic requirements, if any;
- convergence criterion or other valid completion proof;
- finite resource/iteration boundary and cancellation behavior;
- diagnostic ownership and failure status;
- rule for discarding all candidate outputs on failure;
- publication condition for the entire component.

No single universal fixed-point algorithm should be imposed on analyses whose semantic domains differ.

## 5. Candidate producer-result lifecycle

The following states are conceptual lifecycle boundaries, not proposed enum names or an approved schema:

```text
NotStarted
   -> Running
   -> CandidateComplete
   -> Validated
   -> Published

Running / CandidateComplete / Validated
   -> Failed | Cancelled | Stale | Rejected
```

Interpretation:

- **Running:** producer is computing in an isolated work context. Consumers cannot treat partial writes as facts.
- **CandidateComplete:** producer finished its local computation, but dependencies, generation and output contract have not necessarily been validated.
- **Validated:** designated validation checks accepted the candidate's shape, producer authority, subject scope, dependency closure and generation compatibility. Validation does not itself publish it.
- **Published:** the candidate became visible as one complete immutable publication unit under the owner-approved commit protocol.
- **Failed/Cancelled/Stale/Rejected:** terminal non-admissible outcomes. They must not be coerced into Valid, ProvenNotApplicable or a successful empty result.

A candidate may be validated and still fail publication because its snapshot/dependency generation ceased to be current. A consumer must resolve only Published results that remain current for its requested snapshot/context.

Exact status taxonomy must be reconciled with the diagnostic and evidence authorities. In particular, Unknown, Unsupported, Invalid/Rejected, Stale, Cancelled and InternalFailure must not be conflated.

## 6. Atomic publication invariants

A publication unit may be one fact or a bundle of mutually dependent facts; the owner contract must identify its granularity. Whatever granularity is chosen, these invariants are required:

1. **No partial visibility:** a consumer sees either the prior admissible publication or the complete new publication, never a prefix of a multi-fact result bundle.
2. **One generation:** every fact and dependency edge in a published closure resolves against one compatible snapshot/dependency generation or an explicitly allowed immutable authority version.
3. **Validate before visibility:** producer identity, schema/authority versions, subject identity, required dependencies and output completeness are checked before publication.
4. **No stale overwrite:** a producer based on an older snapshot/dependency generation cannot replace a newer current publication.
5. **Failure is non-publication:** failed, cancelled, non-converged or rejected candidate output is not exposed as complete/current.
6. **Immutable after publication:** published evidence is not mutated in place. A later result is a new publication/revision with explicit dependency relations.
7. **Atomic invalidation visibility:** consumers cannot observe a state where an upstream dependency has been invalidated but a dependent result remains advertised as current.
8. **Read consistency:** one consumer operation, including VLU validation, observes a coherent publication view rather than a mixture assembled while publication/invalidation is in progress.
9. **No self-certification:** a producer cannot validate a preservation invariant outside its declared authority; independent validation remains required where the contract assigns it.
10. **Snapshot-bound VLU:** VLU acceptance pins the exact publication generation/dependency closure it validated. A later mutation makes that accepted VLU historical/stale for current lowering, not mutable in place.

These invariants do not mandate mutexes, reader-writer locks, MVCC, copy-on-write, immutable persistent maps, database transactions, atomic pointer swaps or any other implementation mechanism.

## 7. Concurrent producer and consumer scenarios

| Scenario | Required outcome |
|---|---|
| Producer A computes from snapshot S1 while source mutation creates S2 | A may finish as historical S1 output, but cannot publish it as current S2 evidence |
| Two producers compute the same fact family for same subject and same generation | Conflict/duplicate policy must be explicit; conflicting authoritative outputs cannot both silently win |
| Two producers compute related facts from different generations | No dependency closure may combine them unless exact compatibility is explicitly proven |
| Consumer begins VLU validation while a publication is being committed | Consumer observes a coherent pre-commit or post-commit view, never partial publication |
| Upstream fact invalidates while downstream producer is running | Downstream candidate must revalidate dependency generation before publication; otherwise it becomes Stale/discarded |
| Producer is cancelled or fails after writing some private candidate data | No partial candidate data becomes published evidence |
| Newer generation publishes before an older producer completes | Older producer cannot overwrite or downgrade the current generation |
| Independent analyses run in parallel | Their results may be combined only after subject, snapshot, dependency and publication compatibility checks |

The exact winner policy for same-generation duplicate producers, cancellation granularity and scheduling fairness remain open.

## 8. Invalidation and publication must share a consistency boundary

Invalidation is not merely deleting cache entries. It changes which evidence is admissible for a requested generation.

The eventual contract must ensure:
- dependency mutation creates or selects a new logical generation before consumers can treat dependent old facts as current;
- reverse-dependency invalidation is visible consistently with the generation transition;
- running producers capture the generation they read and re-check it at publication;
- invalidated evidence may remain as historical data but cannot be returned as current;
- recomputation does not make old evidence current merely because the same subject ID or path is reused;
- VLU validation and lowering consume one pinned accepted view;
- downstream IR analysis begins from the actual new IR revision and remains under CYR-DOC-0092.

The audit does not prescribe whether generation transitions are implemented through epochs, revision vectors, snapshot handles, transactional stores or another mechanism.

## 9. Cycle failure and publication behavior

An iterative SCC must not publish intermediate approximations as final semantic facts unless its owning authority explicitly defines a distinct approximation fact consumed by another approved analysis. The default contract is:

- candidate approximations remain private to the SCC execution;
- convergence is established only by the owner-approved criterion;
- resource exhaustion, cancellation, oscillation/non-convergence or invalid input yields a non-admissible result;
- dependent candidates are discarded or marked stale;
- no VLU acceptance can rely on an incomplete SCC output;
- diagnostic provenance points to the analysis that owns the failed semantic obligation.

This does not decide whether a future analysis uses monotone lattice iteration, widening, bounded enumeration, recursive decomposition or a non-iterative semantic rule.

## 10. Candidate stage barriers

| Barrier | Candidate guarantee | Failure consequence |
|---|---|---|
| D0 — Dependency graph frozen for run | Exact graph revision and snapshot context captured | No producer candidate can be labelled current |
| D1 — Cycle classification complete | Every SCC is acyclic, explicitly admitted with protocol, or rejected/blocked | Unresolved SCC blocks affected dependent analyses |
| D2 — Producer candidates complete | Required producers finished or have explicit non-success outcome | No complete result bundle |
| D3 — Candidate validation complete | Producer authority, subject, schema, dependencies and generation validated | Candidate rejected/stale |
| D4 — Atomic publication complete | Entire publication unit visible under one compatible generation | No consumer may use unpublished candidate |
| D5 — VLU read view pinned | VLU validator sees one coherent immutable publication closure | Mixed/partial/stale closure rejects |
| D6 — Lowering begins | Accepted VLU and pinned source evidence remain current under lowering boundary rules | Lowering must stop/reject stale capability |

These names are audit aids only, not pass IDs or implemented stages. They must be reconciled with the existing B0–B7 proposal rather than silently replacing it.

## 11. Conformance coverage

The v0.1.3 fixture matrix adds four blocked scenarios:
- **P1-VER-012:** partial producer failure/cancellation cannot expose a partial fact bundle.
- **P1-VER-013:** stale concurrent producer cannot overwrite or contaminate a newer generation.
- **P1-CFG-011:** unresolved cyclic dependency cannot be scheduled/published without an owner-approved protocol.
- **P1-CFG-012:** non-converged or resource-bounded iterative analysis cannot publish partial facts as complete.

These are proposed oracles, not executable tests. They do not decide the concurrency mechanism, SCC algorithm or fixed-point semantics.

## 12. Unresolved owner decisions

- FRONT-012/013/014: cycle detection, SCC representation, iterative analysis scheduling and convergence/failure semantics.
- FRONT-018/019/020: producer result lifecycle, atomic publication, invalidation consistency and concurrent pass behavior.
- SESSION-010/027: snapshot/dependency generation identity and compatibility under concurrent mutation.
- VLU-03/04/05/09 and LOWER decisions: pinned read view, acceptance/publication boundary and stale capability behavior.
- CYR-DOC-0025/0026/0027 and trait/overload authorities: semantic cycle domains and their convergence obligations.
- CYR-DOC-0092 OPT-010/013: post-IR publication and invalidation boundary.
- Exact state taxonomy, same-generation duplicate producer conflict policy, cancellation semantics and diagnostic IDs.
- Whether publication unit is per fact, per producer bundle, per SCC, per function, per module or another scope.

No scheduler, transaction primitive, lock, worklist, fixed-point domain, iteration count, storage format or C++ API is selected.

## 13. Status and non-claims

- CYR-DOC-0085/0086/0088/0092 remain Draft / Proposed new editions.
- Existing frontend dependency graph and evidence lifecycle documents remain non-normative proposals.
- Gate A and Gate B remain Open; GA-05 remains Open/blocking.
- No FRONT/SESSION/VLU/LOWER/OPT owner decision is accepted.
- No semantic analysis, dependency scheduler, SCC engine, transaction/publication store, VLU validator or concurrent invalidation mechanism is implemented.
- Conformance Fixture Matrix v0.1.3 contains 99 proposed scenarios; all remain Blocked.
- Compiler implementation progress remains **1/10 (10%)**.

## 14. Changelog

- **2026-12-25:** Added a cross-specification audit of cyclic frontend analysis, candidate result lifecycle, atomic publication and concurrent snapshot generations. Added four blocked conformance scenarios. No owner decision or implementation status changed.
