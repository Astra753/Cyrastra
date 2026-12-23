# Cyrastra P1-01 — Gate B Owner Resolution Packet, Batch 1

**Document ID:** CYR-P1-01-GATE-B-OWNER-RESOLUTION-BATCH-1  
**Version:** 0.1.0  
**Status:** Owner review / Proposed — no owner decision is approved by this packet  
**Created:** 2026-12-24  
**Branch:** `develop`  
**Gate state:** Gate A Open; Gate B Open  
**Authority:** New decision-readiness packet. It is not a replacement for the canonical owning specifications and does not recover their lost v0.1 originals.

## 1. Purpose and method

This packet maps the smallest Gate B decision groups to their canonical owner documents, the existing draft question, upstream dependencies, a bounded recommendation, and evidence needed for closure. It was prepared by reading the current v0.2 owning specifications and the Gate B dependency register on `develop`.

The v0.2 specifications for CYR-DOC-0083, 0089, 0091, 0094, 0095 and 0074 are new editions; their original v0.1 sources remain Lost — Owner Declared. Their current lifecycle is Draft / Proposed. A decision appearing in a table or this packet is not Accepted merely because it has a recommendation.

**Status rule:** all dispositions below are Open unless the owner explicitly records Accepted in the canonical owning document and updates its decision register. This packet does not infer approval from descriptive prose, profile direction, or cross-document consistency.

## 2. Upstream gate and profile dependencies

| Dependency | Current authority/state | Gate B consequence |
|---|---|---|
| Gate A source grammar and semantics | CYR-SPEC-P1-01 v0.1.0 is a bounded new authority; Gate A remains Open | IR cannot freeze source-to-IR lowering until source constructs and semantics are approved. |
| GA-05 / ICP-1 | Option A direction accepted; exact source Type identity, spelling, domain, representation, aliases, legal positions and transfer remain Open | TYPE and ABI signature decisions remain blocked on the exact source contract. |
| GA-06/07/08/09/13 | Owner choices remain Open for call/argument domain, declaration visibility, recursion, return and control/effect semantics | IR call shape and CFG termination cannot manufacture source semantics. |
| Target | Windows x86-64 / Microsoft x64 family is the initial target direction | Exact project ABI profile and toolchain fingerprint still require owner/spec approval. |
| Authority provenance | Historical source originals remain Unverified where previously recorded; new P1-01 authority is explicitly new | No draft may be described as a recovered original. |

## 3. Decision-to-owner matrix

| Decision IDs | Canonical owner | Current state | Bounded recommendation (Proposed only) | Closure evidence |
|---|---|---|---|---|
| IR-001, IR-002 | CYR-DOC-0089 | Open | Define one compilation unit → functions → one entry block for P1-01; define function-local SSA identity, parameter definitions, unique operation results and same-function use rules. Keep general region/block-argument extensibility outside the instantiated subset. | Identity-scope table; positive minimal function fixture; duplicate, foreign, undefined and cross-function reference negatives. |
| IR-004, IR-005 | CYR-DOC-0089; source exit semantics in CYR-SPEC-P1-01 | Open | Specify only the normal-return terminator and direct-call operation actually admitted by Gate A. Explicitly exclude or represent non-normal exits; do not publish a speculative opcode catalogue. | Exact operation/terminator schema; missing/duplicate/following-terminator negatives; exceptional/divergent behavior tests or explicit source-level exclusion. |
| IR-006 | CYR-DOC-0089; source effects in CYR-SPEC-P1-01 | Open | Preserve the existing conservative invariant: unknown effects are not purity. Define a minimal effect summary and unknown state; prohibit call deletion/reordering/duplication absent proof. | Effect lattice/state table; unknown-effect propagation; optimization-preservation tests. |
| IR-009, IR-012, IR-013 | CYR-DOC-0089; provenance/lowering coordination with CYR-DOC-0084/0088 | Open | Split structural, SSA, logical-type, call/effect, conditional Place, ABI and backend-precondition verification. Resolve direct callee to stable function identity; retain source or explicit synthetic provenance. Indirect calls remain deferred. | Phase ownership/state-transition contract; invalid-IR rejection fixtures; resolved-callee/signature mismatch tests; provenance preservation tests. |
| TYPE-001, TYPE-006 | CYR-DOC-0094 | Open | Keep Type identity scoped to its owning IR context/module; define identity validity separately from semantic equality. For the one admitted primitive, require exact canonical equality and reject foreign/stale IDs. | Type identity/equality table; foreign/stale/duplicate identity fixtures. |
| TYPE-003, TYPE-005 | CYR-DOC-0094; source definition in GA-05 | Open; Gate A-blocked | Admit only the exact GA-05-approved signed 64-bit source type. Keep signedness, width, value domain and overflow/conversion rules target-independent. Do not equate LLVM i64 with source or logical IR Type identity. | Approved source→logical IR mapping; min/max and invalid-conversion fixtures; LLVM carrier mapping tested separately. |
| TYPE-022, TYPE-028 | CYR-DOC-0094; signature coordination with CYR-DOC-0095 | Open | Define function-type/signature relation only for the admitted direct-call subset; preserve logical type identity and source metadata across transformations. | Parameter/result compatibility tests; metadata preservation and invalidation tests. |
| TYPE-029, TYPE-030 | CYR-DOC-0094; verifier contract in CYR-DOC-0089 | Open | Separate target-independent type verification from target-aware layout/ABI validation. Define stable positive/negative fixture schema and target matrix. | Verifier phase contract; reproducible fixture corpus; target-independent results invariant under ABI profile selection. |
| CFG-001, CFG-002 | CYR-DOC-0091; containment/identity coordination with CYR-DOC-0089 | Open | Instantiate one CFG per function, one entry block and stable function-local block identity; defer graph algorithms not used by the one-block profile. | Graph identity/containment rules; malformed and foreign-block fixtures. |
| CFG-004, CFG-007, CFG-011, CFG-021 | CYR-DOC-0091; source termination/effects in CYR-SPEC-P1-01; cleanup in CYR-DOC-0083 | Open | Do not treat normal, exceptional, cleanup, abort or diverging exits as interchangeable. If P1-01 excludes non-normal behavior, prove source constructs/calls cannot express it; otherwise represent the relevant exits and cleanup obligations. | Exit-kind taxonomy; call divergence contract; cleanup/Drop interaction fixtures or explicit exclusion proof. |
| CFG-017 | CYR-DOC-0091 and CYR-DOC-0089 | Open | Define verifier phase ownership, diagnostics and distinction between malformed and unreachable entities. | Verifier responsibility matrix; malformed/unreachable fixtures; fail-closed state transitions. |
| PLACE-001, PLACE-006, PLACE-013, PLACE-014, PLACE-017, PLACE-018, PLACE-025 | CYR-DOC-0083 | Open | Do not remove Place/ownership analysis merely because the profile currently proposes one scalar type. Either retain the minimum required Place/init/Move/Borrow/Drop facts or provide a compiler-generated, independently validated non-applicability proof tied to the exact source inventory, type contract, exits and IR snapshot. | Proof schema and producer/validator ownership; normal/non-normal exit coverage; stale/incomplete proof rejection; transformation fact-preservation tests. |
| ABI-001, ABI-002 | CYR-DOC-0095; source signature in Gate A | Open | Define a target-independent logical signature with stable identity, ordered parameter Type identities and logical result identity. Keep it separate from physical ABI classification. | Signature identity/equality tests; logical signature unchanged across targets. |
| ABI-003, ABI-004 | CYR-DOC-0095; target ADR/toolchain profile | Open | Define an explicit versioned project ABI profile for Windows x86-64 / Microsoft x64; do not equate target family, project profile and LLVM calling-convention enum. | Profile schema/version; supported-profile fixture; mismatch rejection. |
| ABI-006 | CYR-DOC-0095 and CYR-DOC-0089 | Open | Represent direct call target identity and ordered logical arguments/results; indirect calls deferred unless Gate A admits them. | Callee identity, arity, argument order/type and caller/callee agreement tests. |
| ABI-007, ABI-008 | CYR-DOC-0095; TYPE-003/005/022 | Open | Require independent target classification for every physical parameter and result, limited to approved logical types. | Caller/callee classification fixtures; unsupported type/profile rejection; result extraction tests. |
| ABI-024 | CYR-DOC-0095; backend/lowering boundary in CYR-DOC-0088 | Open | Place ABI classification after logical IR/type validation and before physical call emission. Preserve a versioned classification result tied to its exact inputs. | Pipeline contract; phase-order test; stale/mismatched classification rejection. |
| ABI-025; SP-010/013/014/020 | CYR-DOC-0095 and CYR-DOC-0074 | Open | Mandatory ABI classification is independent of whether PPP is selected. Explicitly choose PPP or a separately approved ABI-only path; unknown/stale evidence must fail closed. No implicit fallback. | Owner-selected path; validator contract; missing/stale/contradictory evidence tests; ABI still mandatory on both paths. |
| SP-031 | CYR-DOC-0074; IR/ABI own logical result and physical result transport | Open | Keep call-result extraction and ordinary function-return ABI handling with logical IR/ABI unless owner explicitly expands Smart Passing to non-call transfer boundaries. Treat aggregate/closure/task-capture transfer as future conditional scope. | Explicit scope table by transfer boundary; tests proving PPP cannot rewrite logical result identity or bypass ABI classification. |

## 4. Cross-contract invariants that must survive closure

1. **Identity domains remain distinct:** source Type, logical IR Type, LLVM carrier and ABI class are not interchangeable identifiers.
2. **Call facts remain distinct:** resolved callee, valid arguments, call effects, possible result value and proven normal return are separate facts.
3. **CFG exit kinds remain explicit:** normal return does not imply absence of divergence, panic, unwind, abort, cancellation or cleanup.
4. **Place/ownership is evidence-driven:** scalar carrier selection is not a proof that Place, initialization, borrow, Move or Drop semantics do not apply.
5. **ABI classification is mandatory for physical calls:** PPP selection cannot replace or self-certify ABI classification.
6. **Toolchain and ABI profile are separate inputs:** physical artifacts/classifications must be fingerprinted against both the project ABI profile and the backend/toolchain configuration.
7. **SP-031 remains bounded:** optional Smart Passing on non-call transfer boundaries must not take ownership of normal ABI result extraction by implication.
8. **Verifier state is snapshot-bound:** a validation result must identify the exact IR and dependency versions; relevant mutation invalidates it unless a specified preservation rule applies.

## 5. Dependency and sequencing order

1. Close the required Gate A source decisions, especially GA-05 and call/effect/termination semantics.
2. Close logical Type and signature identity (TYPE-001/003/005/006/022; ABI-001/002).
3. Close minimal IR identity, operations, terminators, direct-call representation and provenance (IR-001/002/004/005/012/013).
4. Close one-block CFG and exit/termination contract (CFG-001/002/004/007/011/017/021; IR-006/009).
5. Close Place/ownership applicability or a compiler-checkable proof (CYR-DOC-0083).
6. Close target ABI profile, parameter/result classification and pipeline boundary (ABI-003/004/006/007/008/024).
7. Explicitly choose PPP or ABI-only path; resolve SP-031 scope (SP-010/013/014/020/031).
8. Approve verifier phase order and positive/negative conformance corpus (IR-009, TYPE-029/030, CFG-017, ABI-030/034 and applicable PLACE/SP fixtures).

No downstream source-to-IR or physical-call implementation is authorized merely by this packet.

## 6. Non-decisions and closure criteria

This packet does **not**:
- accept any IR/TYPE/CFG/PLACE/ABI/SP decision;
- close Gate A or Gate B;
- choose PPP versus ABI-only;
- decide SP-031;
- prove Place/ownership non-applicability;
- approve a concrete opcode inventory, serialized IR, ABI profile or toolchain tuple;
- authorize conforming Lexer/Parser, source-to-IR or physical call emission.

A decision is closed only when its canonical owner document records the exact decision ID, selected option/rationale, normative clause, dependencies, conformance evidence and explicit Accepted status. This packet should then be updated as a traceability index, not treated as the authority itself.
