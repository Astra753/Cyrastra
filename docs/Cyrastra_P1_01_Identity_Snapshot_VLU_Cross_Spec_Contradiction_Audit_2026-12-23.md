# Cyrastra P1-01 — Identity, Snapshot and VLU Cross-Specification Contradiction Audit — 2026-12-23

**Status:** Non-normative audit; no owner decisions or implementation permissions  
**Branch:** develop  
**Reviewed:** CYR-DOC-0084, 0085, 0086, 0088, 0089, 0094, 0095 and the P1-01 VLU Contract Closure Review.  
**Purpose:** Identify direct contradictions, underspecified handoffs and ownership overlaps across frontend identity, snapshot, lowering, IR type and ABI contracts.

## 1. Executive result

No unconditional semantic contradiction was established in the reviewed text. The documents generally agree on the key architecture: source semantics are owned upstream; lowering translates without inventing meaning; logical IR types/signatures remain distinct from target-specific ABI representations; semantic facts are producer-owned and snapshot-sensitive.

However, the current set is **not closure-ready**. Seven cross-document seams need explicit reconciliation before the contracts can authorize implementation:

1. Snapshot identity versus target-independent VLU contents.
2. Source Symbol identity to IR Function identity to Logical Signature identity.
3. Per-function lowering units versus module-scoped semantic dependencies.
4. Type identity and source-to-IR mapping ownership.
5. Fact dependency closure, freshness and atomic VLU acceptance.
6. Verifier phase ownership and the meaning of “verified IR”.
7. Conditional Place/ownership/Drop obligations for the bounded source profile.

The issues below are classified as **clarification required**, **owner decision required**, or **upstream authority blocker**. They are not silently promoted to normative rules.

## 2. Cross-document findings

### F-01 — Snapshot identity can include target configuration while VLU is described as target-independent

**Evidence**
- 0086 §6 permits the session snapshot to include target triple, target features, ABI profile and toolchain identity.
- 0086 §5 distinguishes Snapshot ID from Configuration/Target Context ID.
- VLU review VLU-08 says the VLU must be target-independent and must not contain physical register/stack assignments, LLVM carrier assumptions or target-specific ABI classification.
- 0088 §5 requires a known target-independent lowering contract and selected IR version.

**Assessment:** Clarification required; not necessarily a contradiction. “Target-independent VLU” can mean its semantic payload and logical mapping contain no target-specific ABI decisions, while its acceptance is bound to a compilation snapshot whose identity may include target configuration. But if target is included in snapshot identity, two targets may yield distinct VLU acceptance identities even where source semantics are identical.

**Required owner clarification:** Separate (a) semantic/source snapshot identity, (b) target/configuration context identity, and (c) VLU acceptance compatibility. Specify whether a VLU can be reused across target contexts; default must be no reuse unless compatibility is explicitly proved. 0086 owns identity; 0085 owns frontend dependencies; 0088/VLU owns consumption rules.

**Classification:** Amend/clarify 0086 + 0085 + 0088/VLU; owner decision on reuse policy.

### F-02 — Source Symbol ID, IR Function ID and Logical Signature ID need an explicit binding relation

**Evidence**
- 0084 §§3, 5 and 8 distinguish Node ID and Symbol ID and require resolved references to declaration identities.
- 0089 §5 defines IR Module ID, Function ID, SSA Value ID and Type ID as distinct domains.
- 0094 §§3–6 defines IR Type ID and distinguishes identity, structural equivalence and ABI compatibility.
- 0095 §§5–6 defines logical signature identity separately from symbol name, function address, SSA Value ID and ABI-lowered signature ID.
- 0088 §6.2 requires the lowered reference to preserve the selected declaration.

**Assessment:** No direct contradiction; missing explicit cross-domain mapping. The current text prevents conflation but does not fully specify the binding chain for P1-01.

**Required owner clarification:** Define a traceable relation:
source declaration/Symbol ID → lowered IR Function ID → Logical Signature ID → ABI-lowered Signature ID.
State cardinality and validation rules (e.g. whether multiple IR functions can arise from one source declaration after specialization; P1-01 may exclude such cases). Preserve provenance and snapshot scope. Never equate the IDs.

**Classification:** Add a narrow P1-01 mapping clause in 0088; identity owners remain 0084/0089/0094/0095.

### F-03 — Function-level VLU does not itself prove module-wide properties

**Evidence**
- 0088 §3 leaves lowering-unit granularity Open.
- VLU review VLU-01 and VLU-11 explicitly note module-wide dependencies: forward references, uniqueness, call graph, recursion and error isolation.
- 0086 §§7 and 8 leave compilation-unit granularity and dependency behavior to language/build contracts.
- 0085 §7 requires declared pass dependencies and forbids arbitrary scheduling to resolve cycles.

**Assessment:** Existing VLU review correctly identifies this. A function VLU alone cannot certify module-wide facts merely because it references one function Symbol ID.

**Required owner decision:** Select one-function VLU plus immutable module-validation context, module-wide VLU, or another explicit unit. If the function-level option is selected, define the module context as a separately accepted dependency with complete declaration inventory, resolution, call graph and profile-wide checks.

**Classification:** Owner choice in 0088/VLU; 0086 owns unit/snapshot identity; 0085 owns frontend dependency lifecycle.

### F-04 — Type mapping ownership is consistent but the handoff contract is not closed

**Evidence**
- 0084 §9 says Typed AST records decisions from type/resolution authorities and must not independently reinterpret them.
- 0088 §6.1 assigns exact source-to-IR mapping to 0094.
- 0094 §§3–4 separates Source Type from IR Type and explicitly does not own source type semantics.
- 0095 §18 consumes logical type/layout facts and does not become their owner.

**Assessment:** Ownership direction is coherent. The gap is that 0094 cannot decide source type identity, while 0088 needs a mapping from an approved source type to an IR Type ID. A mapping table alone is insufficient unless it identifies the source authority/version and preserves value semantics.

**Required owner clarification:** The source type authority defines source identity and semantics; 0094 defines the target-independent IR type and its well-formedness; 0088 owns the translation relation and preservation proof; 0095 consumes IR type/layout for ABI classification. Record mapping identity/version and reject missing or ambiguous mappings.

**Classification:** Amend 0088 and 0094 after GA-05 approval; upstream authority blocker for source type inventory.

### F-05 — Fact dependency closure and VLU acceptance are directionally aligned but lack one operational contract

**Evidence**
- 0085 §9 requires producer, subject/scope, snapshot/revision, prerequisites, validity/invalidation, query interface and failure/unknown state.
- 0085 §§10/13 assigns metadata invalidation and cross-session coordination jointly with 0086/0092.
- 0086 §§11–12 requires complete dependency records and conservative invalidation.
- VLU review VLU-03/04/05/09 separates candidate, accepted capability, verdict, snapshot, transitive closure and lifetime.

**Assessment:** No contradiction. The same requirements are spread across three documents, and the precise atomic acceptance boundary is not owned in a single normative clause yet.

**Required owner clarification:** 0085 owns frontend fact lifecycle; 0086 owns canonical snapshot and compatibility identity; 0088 owns the lowering capability and its acceptance/rejection boundary. The validator must consume producer-owned fact handles and check producer, scope, schema/version, snapshot, dependency closure and freshness. Acceptance must be atomic against a pinned snapshot. Unknown, missing, stale, rejected or internal-failure facts fail closed.

**Classification:** Targeted amendments to 0085/0086/0088; VLU owner decisions VLU-03…09.

### F-06 — “Verified IR” currently risks collapsing distinct verifier stages

**Evidence**
- 0085 §12 defines frontend stage barriers and forbids a single frontend verifier from redefining domain semantics.
- 0088 §§5 and 11 requires validated inputs and a future lowering verifier.
- 0089 §9 distinguishes structural/type/terminator concerns but leaves exact verifier phases and exceptional semantics Open.
- 0094 §8 says verifier phase boundaries and error taxonomy are Open.
- 0095 §§4 and 19 requires ABI validation before code generation.

**Assessment:** No explicit contradiction, but the phrase “verified IR” is underspecified across these boundaries. A structurally valid IR module is not necessarily semantically preserved, effect-valid, ABI-classifiable or codegen-ready.

**Required owner clarification:** Define distinct outcomes/claims at minimum: frontend barrier passed; VLU accepted; structural IR verified; logical type/signature verified; semantic preservation obligations discharged; ABI validated for a target profile; backend legalizable. A stage may claim only the properties it checked. The exact schema and verifier APIs remain owner decisions.

**Classification:** Amend 0088/0089/0094/0095; align 0085 stage barriers.

### F-07 — Place/ownership/Drop preconditions are conditional, but the general lowering contract is broad

**Evidence**
- 0088 §5.6–7 requires ownership/borrow/init/lifetime/Drop and Place/alias evidence where relevant.
- 0084 §10 references canonical Place and ownership fact handles.
- 0089 §12.3 preserves ownership and Drop obligations.
- 0095 §§4 and 7 says ABI cannot invent/erase ownership or cleanup obligations.
- The P1-01 audits require typed, profile-scoped non-applicability evidence rather than assuming “scalar”, “SSA” or “one block” proves no Place/Drop relevance.

**Assessment:** These clauses can be reconciled by “where applicable”, but the first-slice proof route is not yet normative. A broad requirement for ownership analysis must not be interpreted as requiring the full Place model if the approved source profile proves it inapplicable; equally, omission cannot be assumed.

**Required owner clarification:** 0083 owns Place/ownership semantics; 0088 owns preservation/rejection at lowering; 0085 owns fact lifecycle; the approved source profile determines admitted constructs. Any non-applicability proof must name its scope, producer/validator, premises and invalidation dependencies. It cannot cover panic/unwind/runtime cleanup unless those are separately excluded or modeled.

**Classification:** Conditional hard blocker; close only after GA-05 and relevant GA decisions.

## 3. Contradiction matrix

| Pair / chain | Direct contradiction found? | Closure state |
|---|---|---|
| 0084 ↔ 0085 | No | Identity and invalidation API details open |
| 0085 ↔ 0086 | No | Shared dependency/snapshot responsibilities need a precise interface |
| 0086 ↔ VLU | No proven contradiction | Target-context binding and reuse semantics need clarification |
| 0084 → 0088 | No | Function/declaration identity binding and VLU unit unresolved |
| 0088 ↔ 0089 | No | “Verified” stage claims and exact semantic evidence mapping open |
| 0088 ↔ 0094 | No | Source-to-IR mapping blocked by GA-05 source authority |
| 0094 ↔ 0095 | No | Logical type/layout vs ABI classification separation is coherent; profile schema open |
| 0088 ↔ 0095 | No | Logical result vs physical result/PPP scope and target profile need closure |
| 0083 ↔ 0088 ↔ 0095 | No | Conditional ownership/Drop applicability and exceptional cleanup boundary open |

## 4. Required edit sequence

1. Close AUTH-01 and source grammar/type authority first; no IR document may invent source rules.
2. Close GA-05 D01–D12, then approve the bounded source type and call/return/effect profile.
3. Amend 0084 with only the approved P1-01 identity/lifecycle details.
4. Amend 0086 with canonical snapshot/target-context compatibility and invalidation identity.
5. Amend 0085 with the exact producer/consumer dependency interface and stage claims.
6. Amend 0088 with the Symbol→Function→LogicalSignature relation, VLU/module-context decision, source-to-IR mapping handoff and explicit verifier outcome boundary.
7. Amend 0089/0094/0095 with matching IR/type/signature/ABI identity and validation clauses.
8. Close Place applicability and PPP-vs-ABI-only/SP-031 owner decisions.
9. Add conformance fixtures only after owner approval and record exact document versions in the registry.

## 5. Status and non-claims

- This audit found no unconditional direct contradiction in the reviewed text; it did find material underspecification at cross-document seams.
- All reviewed v0.2 documents remain Draft / Proposed unless the canonical registry records otherwise.
- Historical v0.1 originals remain Lost — Owner Declared where recorded; this audit does not recover or replace them.
- AUTH-01 remains open; Path A/Path B remain unselected.
- ICP-1 Option A direction remains accepted, but detailed GA-05 remains open/blocking.
- Gate A and Gate B remain Open.
- No source Lexer/Parser, positive source fixtures, VLU, Cyrastra IR or source-to-object implementation is authorized by this audit.
- Compiler milestone progress remains 1/10 (10%).

## 6. Changelog

- **2026-12-23:** First cross-specification contradiction/ownership audit of 0084/0085/0086/0088/0089/0094/0095 and VLU closure review. No normative status or owner decision changed.
