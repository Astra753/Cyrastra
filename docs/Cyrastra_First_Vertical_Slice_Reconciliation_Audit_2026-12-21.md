# Cyrastra — first vertical slice reconciliation audit

**Date:** 2026-12-21  
**Branch:** develop  
**Status:** Source-grounded planning audit; recommendations are not owner-approved language or target decisions.  
**Scope:** Reconcile the bounded compiler vertical-slice proposal against the available archive, Registry/Source Verification Matrix, and frontend/IR integration drafts.

## 1. Executive result

The initial vertical-slice proposal is a useful boundary-setting document, but it is **not yet ready to become a normative subset or implementation ticket set**.

The repository does not currently contain a verified complete source grammar or accepted source-level contracts for integer arithmetic, binding initialization, control-flow typing, evaluation order, or function entry. The master archive provides a compact overview, while the intended primary records 0002, 0003, 0025, 0026 and 0072 remain Unverified. The frontend/IR documents 0084–0096 are new Draft / Proposed representation contracts and explicitly do not define those source semantics.

The safest next move is to narrow the first milestone further: establish a small compile-to-object semantic profile first, keep executable entry/runtime concerns separate, and add arithmetic/control-flow only when their source rules are approved. This audit does not select a target triple or approve syntax.

## 2. Evidence and authority

| Concern | Intended authority | Evidence currently available | Consequence |
|---|---|---|---|
| Lexing, tokens, grammar | CYR-DOC-0002; CYR-DOC-0072 | Archive §4 is only a syntax summary; unresolved grammar issues are listed | Do not write normative source fixtures using guessed syntax |
| Semantic/name resolution | CYR-DOC-0003 | Registry summary and proposed frontend pipeline | Name/scope rules and diagnostics need a bounded contract |
| Source type rules | CYR-DOC-0025 | Archive §3 summary; numeric overflow/conversions remain explicitly open | Do not assume host/LLVM arithmetic semantics |
| Control flow/evaluation | CYR-DOC-0026 | Archive §4 and frontend/CFG integration drafts | if, return, fallthrough and evaluation rules need explicit decisions |
| Grammar completion | CYR-DOC-0072 | Registry summary; source Unverified | Grammar authority is not currently recoverable from a verified standalone source |
| Typed AST/frontend representation | CYR-DOC-0084 v0.2 | New Draft / Proposed; explicitly does not define grammar/type/ownership rules | Useful downstream contract, not a substitute for source semantics |
| Frontend pass ordering | CYR-DOC-0085 v0.2 | New Draft / Proposed | Can structure implementation after semantic rules exist |
| Frontend conformance | CYR-DOC-0087 v0.2 | New Draft / Proposed | Can inform test architecture; does not decide source behavior |
| Frontend→IR lowering | CYR-DOC-0088 v0.2 | New Draft / Proposed | Lowering must preserve semantics; cannot invent them |
| Core IR and CFG | CYR-DOC-0089/0091 v0.2 | New Draft / Proposed | IR structure can be prepared, but source constructs still need contracts |
| Place/borrow model | CYR-DOC-0083 v0.2 | New Draft / Proposed; original 0027 remains Unverified | Full ownership/borrow checking is not a justified prerequisite for a scalar-only subset |

The source matrix classifies the relevant historical records as Unverified. A new draft or an archive summary must not be treated as recovered primary-source text.

## 3. Reconciliation findings

### VSL-01 — Compile-to-object and executable entry are mixed

The proposal's milestone boundary ends at an object file, but its candidate subset includes an entry function and its decision table asks how the entry result maps to process exit status.

**Correction:** P1-01 should compile ordinary functions to an object file and validate object symbols/relocations. A process entry point, main signature, startup, exit status and Runtime ABI belong to the subsequent executable/runtime milestone (P1-02/P1-03). The compile-to-object test harness may use a test-only host driver, but that is not Cyrastra's language entry contract.

### VSL-02 — Full ownership checking is overstated for the candidate subset

The proposal excludes references, pointers, heap allocation, ownership transfer, Drop, GC and unsafe. For such a scalar-only subset, a full borrow checker is not needed to validate the first program.

**Correction:** P1-01 needs name resolution, type checking, mutability/initialization checks only to the extent their source rules are selected, plus IR verification. Place/borrow/Drop analysis should be absent or a no-op for constructs that cannot express those semantics. Do not claim ownership checking is complete merely because no ownership-bearing syntax is admitted.

### VSL-03 — Integer operations are not yet specified

The archive states that integer literals default to Int (an alias for Int64), but overflow and checked/wrapping arithmetic remain open. Conversion rules also remain open. Division-by-zero behavior is not established.

**Correction:** Separate integer values and function signatures from integer arithmetic. The earliest object slice can initially support typed integer parameters, returns and calls without arithmetic operators. Add arithmetic only after the subset's overflow, division, literal range, conversion and evaluation-order rules are accepted and tested.

### VSL-04 — Candidate syntax is not sufficiently grounded

The archive lists function, let, var, public, implement and returns Type as key forms, but does not provide complete productions or parameter syntax. It explicitly lists unresolved grammar questions.

**Correction:** The proposal may name semantic constructs, but must not publish guessed Cyrastra source examples or claim the concrete grammar is known. The grammar reconciliation task must produce the exact productions and parser fixtures before source-level golden tests are written.

### VSL-05 — Control-flow constructs need a source contract

The archive lists if/match/loops/return/defer/panic as broad concepts, but the control-flow audit says source semantics and evaluation order are owned by 0026 and are not defined by the IR CFG draft. The CFG draft explicitly excludes source syntax and evaluation semantics.

**Correction:** Keep if/else and early returns outside the first compile-to-object profile until condition typing, branch semantics, block result/fallthrough, return completeness and evaluation order are accepted. A straight-line function body is a safer first source subset.

### VSL-06 — Boolean operators and comparison behavior need a type contract

The archive lists Bool but does not establish operator typing, short-circuit behavior, comparison result typing, or whether boolean operators are eager or short-circuiting.

**Correction:** Do not include boolean operators or comparisons in the first profile until these are defined. A Bool constant/parameter/return can be considered separately if its literal spelling and ABI representation are specified.

### VSL-07 — Function calls still depend on ABI decisions

Calls between ordinary functions are a useful vertical-slice feature, but the target calling convention, parameter/result lowering and symbol model are not selected. CYR-DOC-0095 is a proposed IR-level call boundary; it is not the selected platform ABI.

**Correction:** The initial target profile must define the target triple, data layout, object format, calling convention, symbol/linkage policy and LLVM version. Until then, a target-neutral frontend/IR prototype can be developed, but target-specific object output cannot be claimed.

### VSL-08 — Test source fixtures cannot be finalized before syntax and semantics

The positive/negative fixture categories are directionally useful, but several oracles depend on open semantics (overflow, evaluation order, missing return, initialization and division by zero).

**Correction:** Create fixture specifications now, with each expected result marked blocked by a decision ID. Freeze source text and golden diagnostics only after the owning source contract is approved.

## 4. Recommended staged slice

### Slice A — Frontend-to-IR semantic smoke test

Goal: validate parsing, name resolution, typed function signatures, calls, returns, source provenance and IR verification without committing to unresolved arithmetic/control-flow rules.

Candidate capabilities, all subject to owner approval and grammar reconciliation:
- one source file;
- ordinary non-generic functions;
- explicitly typed scalar parameters and return types;
- local name references only if binding/scope rules are approved;
- direct calls between functions;
- return of an existing parameter or call result;
- no arithmetic, comparisons, boolean operators, branches, loops, references, pointers, heap values, generics, traits, async, FFI or runtime services.

This is a candidate, not an accepted subset. The exact syntax and type set remain open.

### Slice B — Targeted object emission

Once a target profile is accepted:
- lower the validated IR subset to LLVM;
- emit a target object;
- inspect object format, symbols, relocations and target metadata;
- validate the selected calling convention for the supported function signatures;
- run positive/negative compiler tests in CI.

No Cyrastra process entry or Runtime is implied by this slice.

### Slice C — Executable and minimal Runtime

Only after Slice B and the runtime contract:
- define platform entry and Cyrastra main;
- define Runtime Context (or explicitly no context for the selected subset);
- define startup, shutdown, exit status and failure cleanup;
- link one executable for the selected target;
- apply the existing output UX: one main executable in build/, internal artifacts in .cyrastra/.

## 5. Decision register for the owner

| Decision ID | Decision needed | Recommended treatment | Status |
|---|---|---|---|
| VSD-01 | First milestone boundary | Compile ordinary functions to object; defer process entry to executable milestone | Proposed |
| VSD-02 | Initial source-unit scope | One source file, no modules/imports | Proposed |
| VSD-03 | Initial function feature set | Non-generic, explicitly typed functions; direct calls only | Proposed |
| VSD-04 | Initial value types | Select a narrow subset only after checking type/layout and ABI contracts | Open |
| VSD-05 | Integer arithmetic | Exclude until overflow/division/conversion rules are accepted | Proposed |
| VSD-06 | Local bindings | Exclude initially or include only after initialization/scope/mutability rules are accepted | Open |
| VSD-07 | Branching and loops | Defer until 0026 source semantics and parser productions are approved | Proposed |
| VSD-08 | Ownership analysis | No full borrow checker in a subset with no ownership-bearing constructs; reject excluded syntax | Proposed |
| VSD-09 | Target/ABI profile | Compare actual CI/toolchain availability and intended first deployment environment; owner selects | Open |
| VSD-10 | Runtime entry contract | Move to P1-02/P1-03; do not make it a P1-01 object-emission requirement | Proposed |

## 6. Required follow-up work

1. **Grammar tranche:** inspect the available archive and all source evidence for 0002/0072; produce a clause-level list of confirmed forms versus unknown productions. Do not invent missing grammar.
2. **Type tranche:** extract only the source type facts relevant to the candidate signatures; mark integer aliasing, widths, literal rules, Bool representation and conversions with provenance and open status.
3. **Control-flow tranche:** separate what is known about straight-line function bodies and return from unresolved branches, fallthrough and evaluation order.
4. **Target tranche:** inspect repository CI workflows and available toolchains; compare candidate target profiles without treating CI convenience as owner approval.
5. **Decision review:** present the compact VSD-01…10 register to the owner before changing any Draft / Proposed item to Accepted.
6. **Fixture tranche:** prepare test intent tables now; generate exact source fixtures only after grammar and semantic decisions are approved.

## 7. Explicit non-claims

- This audit does not recover the lost or unverified original sources.
- This audit does not approve any syntax, type rule, arithmetic rule, target triple, ABI, Runtime contract or compiler implementation.
- No compiler source, object file, executable, conformance harness or build pipeline is established by this planning document.
- The 100% documentation audit completion reported elsewhere is not compiler implementation progress.


## 7. Owner decision update — Windows x86-64

After this audit, the project owner selected **Windows x86-64** from the two initial platform alternatives. The decision is recorded in [ADR — First compiler target: Windows x86-64](ADR_First_Compiler_Target_Windows_x86_64.md).

The selected platform/ABI family is:

- LLVM target triple: `x86_64-pc-windows-msvc`
- Object format: COFF
- Calling convention / ABI family: Microsoft x64 ABI
- Initial backend: LLVM
- P1-01 target artifact: Windows x86-64 COFF object file

This resolves the platform choice described in VSL-07, but does **not** close the entire target/toolchain tuple. LLVM version, linker, Windows SDK, deployment baseline, exact data-layout evidence, symbol policy and Windows CI image remain Open. The existing Ubuntu documentation workflow is not evidence of Windows compiler conformance.

The decision does not change the audit's language-semantic findings: grammar, integer semantics, evaluation order, control flow, exact source fixtures and the selected bounded subset still require their own contracts and owner decisions.
