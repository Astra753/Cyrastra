# Cyrastra IR Control Flow Graph & Dominance Analysis Specification v0.2

**Canonical ID:** CYR-DOC-0091  
**Legacy ID:** 94118  
**Version:** 0.2  
**Lifecycle:** Draft / Proposed  
**Source status:** Original v0.1 — Lost — Owner Declared. This v0.2 is a new edition, not a reconstruction.  
**Provenance:** Authored 2026-12-19 from the surviving registry summary, Source Verification Matrix, and control-flow integration requirements preserved in master archive v1.2 §§36 and 38 as recorded in repository documents. The independent original specification text is unavailable.  
**Related specifications:** CYR-DOC-0004 Cyrastra IR; CYR-DOC-0026 Control Flow & Execution; CYR-DOC-0027 Ownership & Lifetime; CYR-DOC-0083 Place Model & Borrow Checking IR Contract v0.2; CYR-DOC-0084 Typed AST & Frontend IR v0.2; CYR-DOC-0088 Frontend–IR Boundary & Lowering Contract v0.2; CYR-DOC-0089 IR Core Instruction Set & Value Model v0.2; CYR-DOC-0090 IR Memory, Addressing & Pointer Semantics v0.2; CYR-DOC-0092 IR Optimization Framework; CYR-DOC-0093 IR Alias Analysis; CYR-DOC-0094 IR Type System & Layout; CYR-DOC-0095 IR Calling Convention & Function ABI; CYR-DOC-0096 Instruction Selection & Machine Code Generation.  

> **Status notice:** This is a proposed IR-level CFG and analysis contract. It does not claim implementation, test coverage, or owner approval. Rules whose semantics are not supported by surviving evidence remain Open.

## 1. Purpose

This specification defines the control-flow graph (CFG) model and the analysis contracts required to reason about reachability, dominance, post-dominance, loops, control-flow merges, and CFG validity in Cyrastra IR.

The CFG is a semantic structure of the IR, not merely a rendering of source indentation or a backend-specific machine control-flow graph. It provides the control-flow facts consumed by SSA verification, ownership/borrow analysis, Drop/cleanup reasoning, optimization, and code generation.

## 2. Scope and non-goals

### 2.1 In scope

- CFG nodes, edges, entry and exit representation.
- Reachability and unreachable blocks.
- Dominance and immediate dominance.
- Dominance frontiers and SSA merge placement requirements.
- Post-dominance and control dependence.
- Back edges, natural loops, and loop nesting.
- Exceptional, diverging, and cleanup-related control-flow boundaries.
- Analysis validity, invalidation, verifier obligations, and conformance categories.

### 2.2 Non-goals

This document does not define:
- source-language control-flow syntax or evaluation order;
- the complete terminator opcode inventory;
- exact SSA syntax or block-argument encoding;
- ownership, borrow, initialization, or Drop semantics;
- pointer/memory semantics or alias analysis;
- async state-machine lowering, scheduler behavior, or cancellation semantics;
- target machine CFG, instruction selection, or machine-level branch layout;
- a concrete algorithm implementation or complexity guarantee.

Source control-flow semantics remain owned by CYR-DOC-0026. Core IR instruction/terminator structure remains owned by CYR-DOC-0089. This document defines the graph and analysis contract over that structure.

## 3. Terminology

| Term | Meaning |
|---|---|
| CFG | Directed graph describing possible control transfers within an IR function/region. |
| Basic Block | IR block containing instructions and exactly one terminator, per CYR-DOC-0089. |
| Entry Block | Designated initial block of a function/region CFG. |
| Exit | A modeled function/region completion boundary; may be represented by one or more synthetic exit nodes for analysis. |
| Successor / Predecessor | A block reachable by / reaching a direct CFG edge. |
| Reachable Block | A block reachable from the entry under the selected edge semantics. |
| Dominator | A node that lies on every entry-to-node path. |
| Immediate Dominator | The closest strict dominator of a node, if one exists. |
| Dominance Frontier | Set of nodes where a node's dominance ceases to be strict along incoming paths. |
| Post-Dominator | A node that lies on every modeled node-to-exit path under the chosen exit semantics. |
| Back Edge | An edge whose target dominates its source, under the selected CFG. |
| Natural Loop | A loop region associated with a back edge and its dominating header, when the required assumptions hold. |
| Control Dependence | A relation describing when execution of one node depends on a control decision at another node. |
| Edge Kind | Classification of a control-flow edge, such as normal, exceptional, cleanup, or suspension-related, where supported. |

## 4. CFG model

### 4.1 Graph structure

A function/region CFG is a directed graph:

`G = (V, E, entry)`

where:
- `V` is the set of basic blocks in the function/region;
- `E` is the set of directed control-flow edges;
- `entry` is the designated entry block.

Every edge has a source block and target block. An edge may additionally carry:
- an edge kind;
- successor operands/block arguments;
- a condition or case identity;
- cleanup/unwind metadata;
- source provenance;
- analysis annotations with explicit validity scope.

This is a conceptual model, not an approved serialized schema.

### 4.2 Function and region boundaries

Each function has one designated entry block in its top-level executable CFG. Nested regions, if supported, may have region-specific entry/exit boundaries and must not silently share block identity or dominance scope with their parent region.

Whether nested regions are part of the initial IR is Open and coordinated with CYR-DOC-0089.

### 4.3 Edge identity

Edges must be distinguishable when two or more control transfers connect the same source and target blocks but carry different conditions, arguments, or semantics. A pair of block IDs alone may therefore be insufficient as a stable edge identity.

The exact edge ID lifetime and serialization requirements are Open.

### 4.4 Terminator correspondence

CFG successors must be derived from the terminator semantics defined by CYR-DOC-0089. The CFG analysis must not invent a successor that the terminator does not permit, nor omit a semantically possible successor.

A terminator's successor argument list must match the target block's block-argument contract.

## 5. CFG well-formedness invariants

A structurally valid CFG must satisfy:

1. The entry block exists and belongs to the function/region.
2. Every edge source and target exists in the same permitted CFG scope.
3. Every non-entry block's predecessor set is consistent with all terminator edges targeting it.
4. Every terminator's successor list agrees with the CFG edge set.
5. Every edge supplies the target block's required block arguments with compatible types.
6. No ordinary instruction follows a terminator.
7. Every block has exactly one terminator, as required by CYR-DOC-0089.
8. Edge kinds and metadata are valid for the source terminator and destination.
9. CFG identity domains are not conflated with SSA Value, Place, Type, or Memory Object identities.
10. A CFG transformation updates all affected predecessor/successor and edge-argument relationships atomically.

The verifier must distinguish malformed graph structure from a well-formed but unreachable block.

## 6. Reachability

### 6.1 Definition

A block is reachable if there is a path from the designated entry block to that block using edges included in the selected reachability relation.

The reachability relation must identify which edge kinds are included. Normal-only reachability may differ from reachability that includes exceptional or cleanup edges. A single unqualified boolean must not conceal that distinction where it affects correctness.

### 6.2 Unreachable blocks

A block not reachable from entry is unreachable under the selected edge relation. Unreachable does not mean malformed, dead in every possible analysis, or safe to delete without checking metadata and diagnostic obligations.

The compiler may retain unreachable blocks for diagnostics, debugging, incremental construction, or explicit unreachable IR. Deletion requires proof that observable semantics and required diagnostic/source information are preserved.

### 6.3 Divergence and exits

A diverging path does not reach a normal function return. It may terminate in an unreachable/diverging terminator or continue indefinitely through a cycle.

The distinction among normal return, unwind, process termination, suspension, and non-termination is owned by source control-flow/runtime contracts and must be represented consistently in CFG edge and exit modeling.

## 7. Dominance

### 7.1 Definition

For a selected entry-reachable CFG, block `d` dominates block `n` if every path from the entry to `n` contains `d`. A block dominates itself.

Strict dominance excludes the node itself. The immediate dominator of `n` is its closest strict dominator, where defined.

### 7.2 Scope

Dominance is computed within a defined function/region and edge-kind scope. It must not cross function boundaries. Nested regions require their own explicitly defined dominance relation.

### 7.3 Unreachable nodes

Dominance for unreachable blocks is not uniquely useful under the ordinary entry-path definition. The implementation must choose and document a policy:
- omit unreachable blocks from dominance results;
- analyze unreachable components with synthetic roots; or
- use another explicitly defined convention.

No optimization or verifier may consume dominance facts for unreachable blocks without knowing which policy produced them.

### 7.4 SSA use validity

A definition must dominate each use where the SSA model requires dominance. For block arguments, the definition is at the block entry and uses must satisfy the same CFG validity contract.

For edge operands, use validity must be evaluated at the corresponding predecessor edge, not by treating the target block argument as already defined in the predecessor.

The exact instruction-level ordering rule within one block is owned by CYR-DOC-0089 and its verifier contract.

## 8. Dominance tree and frontiers

### 8.1 Dominator tree

The immediate-dominator relation forms a dominator tree over the analyzed reachable CFG, subject to the selected root and edge policy.

The tree must be internally consistent:
- each non-root analyzed node has one immediate dominator;
- the immediate dominator strictly dominates the node;
- ancestor relationships agree with the dominance relation.

### 8.2 Dominance frontier

The dominance frontier of a node is the set of blocks where that node dominates a predecessor but does not strictly dominate the block itself, under the chosen formal convention.

Dominance frontiers may be used for SSA merge placement and analysis. Their use does not mandate a particular SSA construction algorithm; Cyrastra's block-argument model may use a different but equivalent construction.

### 8.3 Incremental maintenance

A CFG edit may invalidate dominator tree and frontier results. Incremental update is permitted only when the implementation can prove the retained results remain correct for the changed graph. Otherwise the analysis must be recomputed.

## 9. Post-dominance and control dependence

### 9.1 Post-dominance

Post-dominance is defined relative to an explicitly modeled set of exits and an edge-kind policy. A node post-dominates another when every modeled path from the latter to a modeled exit passes through the former.

Functions with infinite loops, diverging paths, exceptional exits, or suspension may not have a single obvious exit model. The implementation must not silently treat every path as reaching normal return.

### 9.2 Synthetic exit nodes

An analysis may introduce synthetic exit nodes to unify multiple exits. Such nodes are analysis artifacts and must not be confused with source blocks or emitted IR blocks.

The synthetic-exit construction must document which exit kinds it includes and how non-terminating paths are treated.

### 9.3 Control dependence

Control-dependence facts must be derived from a documented post-dominance model. They may support diagnostics, control-sensitive analyses, and optimization, but must not be used when the underlying exit/exception policy is incompatible.

## 10. Loops and back edges

### 10.1 Back edges

An edge from block `latch` to block `header` is a back edge when `header` dominates `latch` under the selected CFG.

### 10.2 Natural loops

For a back edge `latch → header`, the natural loop consists of the header and the blocks that can reach the latch by predecessor traversal without crossing outside the loop's header-dominated region, subject to the formal algorithm selected by the implementation.

Multiple back edges may share a header. Loop nesting and irreducible control-flow graphs require explicit representation and must not be reduced to a tree if the graph does not support a tree structure.

### 10.3 Loop invariants

This specification defines graph facts only. It does not assert that a loop is finite, that an induction variable exists, or that a loop may be unrolled/vectorized. Those conclusions require additional semantic and optimization proofs.

## 11. Exceptional, cleanup, and suspension control flow

Exceptional/unwind edges, cleanup edges, cancellation edges, and suspension/resumption relations may affect reachability, dominance, post-dominance, ownership, and Drop obligations.

The CFG must preserve these relations when the source/runtime semantics require them. It must not encode an exceptional path as a normal branch merely for implementation convenience.

The following remain Open until the relevant source/runtime contracts are reconciled:
- whether exceptional edges are first-class CFG edges or encoded by dedicated terminators/regions;
- whether cleanup blocks are ordinary blocks with edge kinds or have a distinct representation;
- how panic/unwind and process-abort paths participate in post-dominance;
- how async suspension and resumption are represented before and after state-machine lowering;
- how cancellation paths participate in Drop and borrow validity.

CYR-DOC-0026 owns source-level control-flow meaning; runtime and async specifications own their respective behavior. CYR-DOC-0083 owns ownership/Drop obligations over the resulting graph.

## 12. CFG and dataflow integration

Analyses over the CFG must state:
- the graph and edge kinds they consume;
- whether unreachable nodes are included;
- their direction (forward/backward);
- their merge operator and boundary conditions;
- the facts they produce;
- the validity scope and dependencies;
- how CFG changes invalidate their results.

The ownership/borrow subsystem requires CFG edges, merges, exits, loops, and suspension relationships. It must receive these facts from the control-flow/IR subsystem rather than reconstructing an incompatible graph.

A dominance result is not a substitute for ownership, alias, initialization, or lifetime proof. It is a control-flow fact that those analyses may consume.

## 13. CFG transformations and analysis invalidation

Any transformation that adds, removes, redirects, splits, merges, duplicates, or reorders control-flow blocks/edges must preserve semantics and update dependent structures.

At minimum, it must consider:
- terminator successor lists;
- predecessor/successor indexes;
- block arguments and edge operands;
- reachability;
- dominator tree and dominance frontiers;
- post-dominators and control dependence;
- loop/back-edge information;
- ownership, initialization, borrow, and Drop dataflow;
- source provenance and diagnostic locations;
- memory/provenance/alias facts whose validity depends on control flow.

A transformation must either preserve and prove each affected analysis result valid, or invalidate it. Retaining stale dominance or dataflow facts is prohibited.

The exact pass-manager preservation protocol belongs to CYR-DOC-0092. Alias-specific dependencies belong to CYR-DOC-0093.

## 14. Verifier requirements

A CFG verifier should reject:
1. Missing or out-of-scope entry block.
2. Edges with missing/out-of-scope endpoints.
3. Mismatch between terminator successors and CFG edge records.
4. Missing, extra, or invalid edge arguments.
5. Blocks with missing or multiple terminators.
6. Ordinary instructions after a terminator.
7. Invalid region/function edge crossings.
8. Duplicate edge identities where uniqueness is required.
9. Stale or inconsistent predecessor/successor indexes.
10. SSA uses that violate the applicable dominance rules.
11. Invalid dominance-tree/frontier data when supplied as verified metadata.
12. Unsupported edge kinds or incompatible terminator/edge combinations.
13. Analysis metadata whose graph version does not match the current CFG.
14. Ownership/Drop dataflow inconsistencies detectable by the relevant verifier.

A well-formed unreachable block must not be rejected solely because it is unreachable. The verifier may emit a warning or classify it separately if the diagnostic policy defines that behavior.

## 15. Conformance requirements

A future implementation must include tests for:

| Test group | Required assertion |
|---|---|
| Entry and graph structure | Entry exists; all edge endpoints are valid. |
| Successor consistency | Terminator successors and graph edges agree. |
| Edge arguments | Block argument arity and types match on every incoming edge. |
| Reachability | Reachable/unreachable classification follows the declared edge policy. |
| Dominance | Dominators and immediate dominators match reference cases. |
| Same-block use order | SSA uses respect the core IR instruction ordering contract. |
| Dominance frontier | Frontier results match reference graphs. |
| Post-dominance | Multiple exits and selected exit policies are handled consistently. |
| Loops | Back edges, natural loops, multiple latches, and irreducible graphs are classified correctly. |
| Exceptional flow | Exceptional/cleanup edges are included or excluded exactly as declared. |
| CFG mutation | Every relevant mutation preserves or invalidates dependent analyses. |
| Unreachable blocks | Unreachable but structurally valid blocks are not mistaken for malformed blocks. |
| Ownership integration | Borrow, initialization, and Drop analyses receive consistent CFG facts. |
| Provenance | Synthetic/rewritten blocks retain valid source-origin metadata. |

No implementation or passing test suite is claimed.

## 16. Cross-specification authority map

| Concern | Normative owner | Boundary |
|---|---|---|
| Source control-flow, evaluation order, divergence, suspension meaning | CYR-DOC-0026 | Defines source semantics and required control-flow facts |
| Place, borrow, initialization, Move, Drop dataflow | CYR-DOC-0083 and Ownership/Lifetime | Consumes CFG facts; does not redefine graph structure |
| Typed frontend CFG references | CYR-DOC-0084 | Carries frontend control-flow identity and facts |
| Semantic preservation during lowering | CYR-DOC-0088 | Requires source control-flow obligations to survive lowering |
| Basic blocks, terminators, SSA values and edge operands | CYR-DOC-0089 | Defines core IR structure |
| CFG, reachability, dominance, post-dominance, loops | **CYR-DOC-0091** | This specification |
| Memory/pointer semantics | CYR-DOC-0090 | Defines memory facts; consumes CFG facts where needed |
| Analysis preservation/invalidation | CYR-DOC-0092 | Owns pass-manager and transformation protocol |
| Alias and memory dependence | CYR-DOC-0093 | Owns alias conclusions and their dependencies |
| Type/layout and ABI | CYR-DOC-0094/0095 | Supplies typed and call constraints |
| Machine CFG and code generation | CYR-DOC-0096 | Lowers verified IR control flow to target mechanisms |

## 17. Open decisions

| ID | Priority | Decision |
|---|---|---|
| CFG-001 | P0 | Define the exact CFG unit and whether nested regions have independent graphs. |
| CFG-002 | P0 | Define stable block and edge identity scopes and mutation rules. |
| CFG-003 | P0 | Define edge-kind taxonomy and which edge kinds participate in each analysis. |
| CFG-004 | P0 | Define the formal reachability policy for exceptional, cleanup, and suspension edges. |
| CFG-005 | P0 | Define treatment of unreachable components in dominance analysis. |
| CFG-006 | P0 | Select/define the dominance algorithm and reference semantics, without prematurely requiring one implementation. |
| CFG-007 | P0 | Define post-dominance exit modeling for normal, exceptional, abort, and diverging paths. |
| CFG-008 | P0 | Define control-dependence semantics over the selected post-dominance model. |
| CFG-009 | P0 | Define natural-loop and irreducible-CFG representation requirements. |
| CFG-010 | P0 | Define interaction between block arguments, edge identity, and dominance/use validation. |
| CFG-011 | P0 | Define cleanup/unwind edge representation and Drop integration. |
| CFG-012 | P1 | Define async suspension/resumption CFG representation before and after lowering. |
| CFG-013 | P0 | Define CFG versioning and analysis invalidation protocol with the pass manager. |
| CFG-014 | P1 | Define whether dominance frontiers are required as a materialized analysis or may be computed on demand. |
| CFG-015 | P1 | Define incremental dominance update guarantees and fallback-to-recompute behavior. |
| CFG-016 | P1 | Define control-dependence consumers and required precision. |
| CFG-017 | P0 | Define verifier phase ownership, diagnostics, and malformed-vs-unreachable classification. |
| CFG-018 | P1 | Define debug/source mapping for synthetic blocks and edges. |
| CFG-019 | P1 | Define interprocedural and call-graph boundaries; confirm that dominance remains intraprocedural. |
| CFG-020 | P1 | Define graph export/serialization requirements for diagnostics and tooling. |
| CFG-021 | P0 | Define exceptional termination and non-returning call treatment in exit analyses. |
| CFG-022 | P1 | Define whether profile-guided edge weights belong in CFG metadata and their invalidation rules. |

## 18. Cross-specification review — 2026-12-19

### 18.1 Reviewed material

- CYR-DOC-0083 v0.2 — Place Model & Borrow Checking IR Contract.
- CYR-DOC-0084 v0.2 — Typed AST & Frontend IR.
- CYR-DOC-0088 v0.2 — Frontend–IR Boundary & Lowering Contract.
- CYR-DOC-0089 v0.2 — IR Core Instruction Set & Value Model.
- CYR-DOC-0090 v0.2 — IR Memory, Addressing & Pointer Semantics.
- CYR-DOC-0026 and CYR-DOC-0091 source-disposition summaries in the Registry and Source Verification Matrix.
- Recovery-plan dependency statements and integration requirements preserved in the project archive records.

The full original CYR-DOC-0026 and original CYR-DOC-0091 are not available in the reviewed source set. The control-flow integration material is summary-level and cannot substitute for the complete original contracts.

### 18.2 Findings

| Finding | Result | Notes |
|---|---|---|
| CF-0091-01 | Consistent at contract level | CFG facts are supplied to ownership analysis; aligns with CYR-DOC-0083 §10. |
| CF-0091-02 | Consistent at contract level | Typed frontend CFG references remain distinct from core IR graph identities; aligns with CYR-DOC-0084. |
| CF-0091-03 | Consistent at contract level | Lowering preserves branches, loops, exits, reachability and suspension obligations; aligns with CYR-DOC-0088. |
| CF-0091-04 | Consistent at contract level | Terminator successors, block arguments, SSA use validity and dominance are separated consistently with CYR-DOC-0089. |
| CF-0091-05 | Consistent at contract level | Memory/provenance evidence may depend on control-flow facts but is not replaced by dominance; aligns with CYR-DOC-0090. |
| CF-0091-06 | Dependency unresolved | Exact exceptional/cleanup/async edge semantics require complete source/runtime contracts. |
| CF-0091-07 | Dependency unresolved | Analysis preservation protocol requires CYR-DOC-0092 and alias/dataflow integration. |

**Result:** no direct contradiction was found in the available materials. This is provisional consistency only, not a full compatibility proof or approval of all proposed rules.

### 18.3 Gaps requiring follow-up

- GAP-0091-01: full source control-flow semantics in CYR-DOC-0026 require authoritative review.
- GAP-0091-02: exceptional/unwind and cleanup edge semantics remain unresolved.
- GAP-0091-03: post-dominance semantics for infinite loops and multiple exit kinds remain unresolved.
- GAP-0091-04: async suspension/resumption graph model is not defined.
- GAP-0091-05: pass-manager analysis preservation and CFG versioning require CYR-DOC-0092.
- GAP-0091-06: precise ownership/Drop dataflow over cleanup edges requires reconciliation with CYR-DOC-0083 and runtime contracts.
- GAP-0091-07: implementation algorithms and executable reference tests are not present.

## 19. Required follow-up

Before this document can be considered stable:
1. Review CFG-001…CFG-022 and record explicit owner decisions.
2. Compare against the complete CYR-DOC-0026 source if available; otherwise recover or author its missing semantic contract under its own lifecycle.
3. Reconcile exceptional, cleanup, panic, cancellation, and suspension edges with runtime and async specifications.
4. Reconcile the concrete terminator/edge schema with the existing CYR-DOC-0089 v0.2 draft.
5. Reconcile analysis versioning, preservation, and invalidation with the existing CYR-DOC-0092 v0.2 draft.
6. Reconcile alias and memory-dataflow dependencies with CYR-DOC-0090 and CYR-DOC-0093.
7. Add reference CFGs and executable tests for reachability, dominance, post-dominance, loops, and graph mutation.
8. Verify that ownership, borrow, initialization, and Drop analyses consume the same CFG contract.

## 20. Changelog and recovery record

### v0.2 — 2026-12-19
- Created a new edition after the owner-declared loss of v0.1.
- Used surviving registry and integration summaries; did not reconstruct or claim recovery of the original.
- Defined a proposed CFG model and boundaries for reachability, dominance, post-dominance, loops, exceptional flow, and analysis invalidation.
- Added CFG-001…CFG-022 as Open decisions.
- Recorded provisional cross-specification review and explicit evidence limitations.
- Lifecycle remains Draft / Proposed; implementation and conformance are not established.
