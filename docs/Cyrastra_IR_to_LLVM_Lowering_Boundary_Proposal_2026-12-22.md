# Cyrastra IR → LLVM lowering boundary proposal

**Date:** 2026-12-22  
**Branch:** develop  
**Status:** Draft / Proposed — engineering boundary only  
**Authority:** CYR-DOC-0084, 0088, 0089, 0094, 0095 and 0096; Windows x86-64 target ADR  
**Non-claim:** this document does not approve Cyrastra source syntax, source types, opcode names, ABI details beyond the accepted platform family, or an implementation.

## 1. Purpose

Define a deliberately narrow engineering boundary for a future P1-01 implementation that lowers verified Cyrastra IR to LLVM IR and emits a Windows x86-64 COFF object.

The existing Windows CI job is a backend/toolchain smoke test over hand-authored LLVM IR. It is not a Cyrastra frontend, Cyrastra IR implementation, or source-to-object compiler. This proposal describes the missing integration boundary without treating that smoke test as implementation progress.

## 2. Authority and non-invention rules

The receiving contracts remain Draft / Proposed:

- CYR-DOC-0084 owns frontend representation boundaries and source provenance.
- CYR-DOC-0088 owns semantics-preserving frontend-to-Cyrastra-IR lowering.
- CYR-DOC-0089 owns the core IR value/instruction/terminator/effect model.
- CYR-DOC-0094 owns IR type identity and layout boundaries.
- CYR-DOC-0095 owns logical calls and the separation between logical signatures and target ABI lowering.
- CYR-DOC-0096 owns backend selection/legalization and the object-emission boundary.

The implementation must not infer missing source semantics from LLVM defaults, LLVM IR syntax, the Windows ABI, or the current test fixtures. It must not publish guessed Cyrastra source examples or freeze proposed IR opcode spellings.

## 3. Candidate P1-01 pipeline

`Source → Frontend → Typed/validated representation → Cyrastra IR → IR verifier → LLVM lowering → LLVM target backend → COFF object`

Responsibilities:

1. **Frontend:** parse only grammar that has been recovered and approved; resolve names and types under accepted source contracts.
2. **Frontend-to-IR lowering:** preserve resolved symbols, types, call relationships, control-flow meaning and source provenance. Reject missing or inconsistent semantic facts.
3. **Cyrastra IR verifier:** validate module/function structure, SSA definitions and uses, operand/result typing, call signatures, terminators and required metadata before backend entry.
4. **LLVM lowering:** translate verified Cyrastra IR to equivalent LLVM IR. It is a translator, not a second type checker or source-semantics authority.
5. **LLVM backend:** use the accepted target triple and target configuration to emit COFF.
6. **Object inspection:** validate machine type, symbols, relocations and target object properties in CI.

The exact LLVM integration mechanism (LLVM libraries/API versus a textual IR boundary) remains Open. The first implementation should choose one mechanism and test it; the choice must not become a Cyrastra IR semantic requirement.

## 4. Smallest candidate lowering surface

Subject to owner approval of the source subset and completion of the relevant IR contracts, the initial lowering surface may be limited to:

- ordinary non-generic function definitions and declarations;
- explicitly typed scalar function parameters and scalar results, once the exact scalar set and representations are accepted;
- SSA values corresponding to function parameters;
- direct calls with exact, already-validated logical signatures;
- return of an existing parameter or direct-call result;
- straight-line basic blocks with a single normal return.

Explicitly out of scope for this first surface:

- arithmetic, comparisons, boolean operators and conversions;
- local storage, address-taking, pointers and global variables;
- branches, loops, exceptions, panic/unwind and cleanup;
- aggregates, vectors, generics, traits, closures and async;
- runtime helpers, process entry and executable linking.

The current COFF global-data fixture remains valuable backend conformance evidence, but it does not expand the proposed first Cyrastra source subset. It tests LLVM's object emission independently.

## 5. Required translation invariants

### 5.1 Functions and values

- Every lowered function has a validated logical signature and a unique IR identity.
- Every LLVM function parameter corresponds to the correct Cyrastra IR parameter in order and type.
- Every LLVM SSA value corresponds to a valid Cyrastra IR definition; no use may be invented or left unresolved.
- Function result lowering must preserve the logical result contract.
- No implicit conversion, integer extension/truncation, or ABI coercion may be inserted without an explicit owning rule.

### 5.2 Direct calls

- The callee identity and argument-to-parameter mapping must already be resolved and type-checked.
- The lowering must preserve call order and argument evaluation order established by the frontend.
- Logical call signatures remain separate from target-specific ABI classification.
- The accepted Windows x64 ABI family is an input to target lowering; the current five-/six-argument tests are backend evidence, not the complete ABI contract.
- Calls to unresolved or undeclared symbols must be rejected or represented through a separately approved declaration contract; they must not be silently synthesized.

### 5.3 Return and control flow

- Each normal return must satisfy the logical function result type.
- A function with a non-void result cannot receive a fabricated default return.
- The initial straight-line profile has no branch or merge lowering; those require the accepted CFG and source control-flow contracts.
- LLVM verifier success is necessary but does not prove source-semantic equivalence.

### 5.4 Provenance and diagnostics

- Source provenance must survive frontend-to-IR and IR-to-LLVM translation as far as the selected debug/diagnostic mechanism supports.
- A lowering failure should identify the IR entity and source origin where available.
- Invalid input must fail at a defined boundary rather than being converted into plausible LLVM IR.

## 6. Target configuration

The accepted first target family is recorded in the Windows x86-64 ADR:

- triple: `x86_64-pc-windows-msvc`;
- object format: COFF;
- architecture: AMD64;
- ABI family: Microsoft x64;
- backend: LLVM.

The exact data-layout source and validation, LLVM API integration, symbol policy, target-feature policy, and final toolchain tuple remain separate decisions. The current LLVM 23.1.7 CI pin is a tested toolchain candidate, not an accepted permanent compiler dependency.

## 7. Minimum conformance layers

Keep these test layers separate so a pass at one layer cannot be mistaken for proof of another:

| Layer | Evidence required | Current state |
|---|---|---|
| LLVM/COFF backend smoke | LLVM IR → AMD64 COFF, symbols and relocations | Partially exercised by Windows CI fixtures |
| Cyrastra IR verifier | Valid and invalid Cyrastra IR fixtures | Not implemented |
| Cyrastra IR → LLVM lowering | Differential/structural checks for each supported IR construct | Not implemented |
| Frontend → Cyrastra IR | Approved source fixtures and semantic equivalence checks | Blocked on grammar/semantic decisions |
| Source → object vertical slice | End-to-end positive and negative source tests in CI | Not implemented |

The current Windows CI covers only the first row.

## 8. Open implementation decisions

| ID | Decision | Status |
|---|---|---|
| LLVM-LOWER-01 | LLVM library/API versus textual LLVM IR boundary | Open |
| LLVM-LOWER-02 | Cyrastra IR module/function in-memory schema and ownership | Open |
| LLVM-LOWER-03 | Exact accepted scalar source and IR type set | Blocked on owner-approved type contracts |
| LLVM-LOWER-04 | Canonical IR-to-LLVM type mapping | Open |
| LLVM-LOWER-05 | Function/call ABI lowering stage and metadata schema | Open |
| LLVM-LOWER-06 | Symbol naming/linkage policy | Open |
| LLVM-LOWER-07 | Source/debug provenance representation | Open |
| LLVM-LOWER-08 | LLVM verifier and Cyrastra verifier integration order | Open |
| LLVM-LOWER-09 | Target data-layout acquisition and validation | Open |
| LLVM-LOWER-10 | Error and unsupported-construct diagnostic contract | Open |
| LLVM-LOWER-11 | LLVM version/API compatibility policy | Open |
| LLVM-LOWER-12 | Object emission and artifact handoff to later linker stage | Open |

## 9. Recommended implementation order

1. Approve the bounded source subset and its scalar types; reconcile exact syntax with authoritative grammar records.
2. Resolve the minimum Cyrastra IR schema needed for function signatures, SSA parameters, direct calls and returns.
3. Specify verifier invariants for that subset.
4. Choose the LLVM integration mechanism and define a small target configuration object.
5. Implement a single-function lowering path, then direct calls, then multiple functions in one module.
6. Add Cyrastra IR → LLVM tests before connecting the frontend.
7. Connect the approved frontend subset and run source-to-object positive/negative fixtures.
8. Keep linking, process entry, Runtime and the g++-style CLI/artifact UX in their later P1 stages.

No step in this proposal changes a Draft / Proposed specification to Accepted.
