# Cyrastra — bounded compiler vertical slice proposal

**Status:** Draft / Proposed for language subset and remaining toolchain details; Windows x86-64 platform/ABI family accepted by ADR  
**Date:** 2026-12-21  
**Purpose:** Prepare the first verifiable source-to-object compiler milestone described by Roadmap §7.3.

## 1. Scope and non-goals

The first vertical slice should prove that Cyrastra can compile a deliberately small, precisely specified program through the complete frontend and IR pipeline into a target object file. It should minimize dependencies on unresolved language and runtime features.

This proposal does not claim that any compiler component exists. It does not approve syntax, semantics, target ABI, runtime layout, or release support. Those require explicit owner decisions and conformance evidence.

**Milestone boundary:** source file → lexer/parser → name/type validation for the selected subset → Cyrastra IR → IR verifier → LLVM lowering → object file. Full ownership analysis is conditional on the selected constructs. Linking an executable is a subsequent milestone with its own process-entry, runtime and linker contracts.

## 2. Candidate language subset

The first slice should include only constructs that can be specified and tested without requiring heap management, concurrency, async, FFI or advanced generic machinery.

| Area | Candidate inclusion | Explicit exclusions |
|---|---|---|
| Source units | One source file containing ordinary non-generic function declarations | Imports, modules, packages, process entry point |
| Types | One or more explicitly selected scalar types, only after type/layout and ABI review | Float, dynamic, SIMD, user-defined types until separately approved |
| Bindings | Initially none beyond function parameters; local bindings require separate scope/initialization/mutability decisions | Destructuring, pattern bindings |
| Expressions | Parameter references, direct function calls, return of an existing parameter or call result | Arithmetic, comparisons, boolean operators, conversions, overloads, user-defined operators |
| Control flow | Straight-line function body and return only | Branches, loops, match, exceptions, defer, async |
| Functions | A small set of ordinary non-generic, explicitly typed functions with direct calls | Process entry contract, generics, traits, closures, variadics, overloads |
| Memory | Scalar values only; no address-taking or heap allocation | References, pointers, ownership transfer, Drop, GC, unsafe |
| Errors | Compile-time diagnostics for malformed syntax, unresolved names and type mismatches | Runtime panic/unwind and arithmetic error behavior until specified |
| Interop | None | FFI, Bridge, plugins |

The exact source grammar must be reconciled with CYR-DOC-0001/0002 and the current grammar materials before it becomes normative. The archive's legacy descriptions are evidence, not automatically accepted rules.

### Why this subset

- It exercises tokenization, parsing, name resolution, function signature checking, call validation, return checking, lowering, IR verification and code generation.
- Scalar-only values avoid prematurely selecting heap, pointer-provenance, borrow, Drop or GC semantics.
- No implicit conversion or overload resolution keeps type checking and LLVM lowering deterministic.
- Keeping linking outside this milestone prevents process startup and platform runtime choices from being hidden inside a frontend success claim.

## 3. Candidate conformance programme

Every supported construct must have positive and negative fixtures before implementation is considered complete.

### Positive fixture categories

1. Ordinary function declaration with explicitly typed scalar parameters and a return value (exact source syntax remains blocked on grammar reconciliation).
2. Local bindings are deferred until scope, initialization, and mutability rules are approved.
3. Arithmetic fixtures are deferred until overflow, division, conversion and evaluation-order semantics are accepted.
4. Comparisons and boolean expressions are deferred until operator typing and short-circuit semantics are accepted.
5. Branching and early-return fixtures are deferred until source control-flow and fallthrough rules are accepted.
6. Calls between ordinary functions with exact parameter and return types.
7. Multiple source locations producing stable source maps in diagnostics.

### Negative fixture categories

1. Invalid token and malformed syntax.
2. Undefined name and duplicate local declaration.
3. Return completeness diagnostics only after branch/fallthrough rules are accepted.
4. Return type mismatch and argument count/type mismatch.
5. Invalid operator/type combinations.
6. Use of a feature deliberately excluded from the selected subset.
7. Integer literal range and arithmetic edge cases only after literal/overflow/division rules are accepted.
8. Invalid control-flow joins or malformed IR rejected by the verifier.

Tests must distinguish frontend rejection from backend/verifier rejection. Golden diagnostic text should be versioned only after a stable diagnostic contract is approved.

## 4. Decisions required before implementation

| Decision | Candidate / question | Status |
|---|---|---|
| Source syntax | Confirm ordinary function declaration, parameter, block and return syntax against authoritative grammar; process entry is deferred | Open |
| Integer semantics | Define literal typing, signedness, overflow, division and shift behavior; do not inherit host-language behavior implicitly | Open |
| Binding semantics | Define initialization, mutability, scope and definite-assignment rules | Open |
| Evaluation order | Define left-to-right or another explicit rule for operands and call arguments | Open |
| Entry contract | Defer process entry signature and result-to-exit mapping to the executable/runtime milestone (P1-02/P1-03) | Deferred |
| Target triple | `x86_64-pc-windows-msvc` | Accepted by ADR |
| Object format | COFF | Accepted by ADR |
| Calling convention | Microsoft x64 ABI family | Accepted by ADR; exact lowering/conformance Open |
| Data layout | Obtain from the selected LLVM target configuration and verify | Open |
| Toolchain | Pin supported LLVM version, linker, Windows SDK and toolchain identity | Open |
| Runtime boundary | Confirm that compile-to-object requires no language runtime symbols for this scalar-only slice | Open |

## 5. Selected initial target profile

The project owner selected **Windows x86-64**. The platform and ABI family are recorded in [ADR — First compiler target: Windows x86-64](ADR_First_Compiler_Target_Windows_x86_64.md).

| Property | Selected profile |
|---|---|
| Operating system | Windows |
| Architecture | x86-64 / AMD64 |
| LLVM target triple | `x86_64-pc-windows-msvc` |
| Object format | COFF |
| Calling convention / ABI family | Microsoft x64 ABI |
| First backend | LLVM |
| P1-01 output | Windows x86-64 COFF object file |

This is the first implementation target, not a claim of general Windows compatibility. The complete toolchain tuple is **not yet pinned**. Exact LLVM version, linker (MSVC linker or `lld-link`), Windows SDK version, deployment baseline, data-layout evidence, symbol policy and CI image remain Open. Do not treat a developer machine's installed toolchain as a project-wide version pin.

The existing documentation workflow on `ubuntu-latest` does not prove Windows compiler support. Add a Windows CI job when compiler implementation and reproducible toolchain installation exist. Executable linking and process startup remain P1-02/P1-03, not part of P1-01.

## 6. Required artifacts and exit criteria

The vertical slice is complete only when all of the following are true:

- The selected subset and target profile have explicit Accepted decisions and versioned normative contracts.
- Positive and negative fixtures cover every supported construct and relevant boundary case.
- Lexer, parser, typed frontend and IR verifier reject invalid programs deterministically.
- Lowering preserves the approved source semantics and source-location provenance.
- LLVM emits a valid object for the selected target; object inspection confirms expected format, symbols, relocations and target metadata.
- Clean builds are repeatable in the declared environment.
- Compiler tests run in CI and retain logs/artifacts sufficient to reproduce failures.
- Unsupported features fail with clear diagnostics rather than silently compiling with guessed semantics.

Executable linking, Runtime startup/shutdown, the `cyrastra` CLI, `cyrastra.toml`, `build/` output policy and `.cyrastra/` internal-artifact policy remain subsequent gates as defined in Roadmap P1-02…P1-05 and §7.4–7.6.

## 7. Immediate next actions

1. Reconcile the candidate constructs with the authoritative grammar/type/control-flow/ownership sources and their source-verification status.
2. Produce an owner-review decision table for the exact initial subset, especially integer overflow, evaluation order, local initialization and entry signature.
3. Platform selection is now recorded in the Windows x86-64 ADR; pin LLVM, linker, Windows SDK, deployment baseline and CI image before target conformance implementation.
4. Derive executable positive/negative fixtures from the accepted decisions.
5. Start implementation only after the subset contracts and target profile are sufficiently precise.

**Non-claim:** this proposal does not mean that the subset, target, compiler, object generation, linker or runtime has been approved or implemented.


## 8. Reconciliation update — 2026-12-21

The source-grounded review in [First Vertical Slice Reconciliation Audit](Cyrastra_First_Vertical_Slice_Reconciliation_Audit_2026-12-21.md) refines the candidate above. This section takes precedence over any conflicting earlier wording in this proposal.

- **P1-01 ends at object emission.** It does not define Cyrastra's process entry point, main signature, startup, shutdown or exit status. Those belong to the executable/Runtime stages P1-02 and P1-03.
- **No full borrow checker is required solely for a scalar-only subset.** Name resolution, type checking and any explicitly selected local initialization/mutability checks remain necessary. Place/borrow/Drop analysis becomes a gate only when the selected subset admits constructs that require it.
- **The first smoke test should avoid arithmetic and branching initially.** Typed function signatures, direct calls and return of an existing parameter/call result are a narrower candidate. Integer overflow/division/conversions, Bool operators, comparisons, branch semantics, fallthrough and evaluation order remain decision-gated.
- **No concrete Cyrastra source examples are normative yet.** The available archive provides syntax summaries, not complete productions. Exact fixture text must wait for grammar reconciliation.
- **Target selection is resolved at the platform/ABI-family level.** The owner selected Windows x86-64; see the target ADR. The repository's Ubuntu-only documentation workflow still does not establish Windows compiler support. Exact LLVM/linker/SDK versions and a Windows CI image remain open.

The revised stage model is:
1. **Slice A:** grammar-gated frontend/typed-function/IR smoke test.
2. **Slice B:** after target/ABI approval, LLVM object emission and object inspection.
3. **Slice C:** executable entry, minimal Runtime, linker and the existing g++-style artifact UX.

All Slice A/B/C items remain Draft / Proposed until the owner approves the relevant decisions. This update does not approve syntax, semantics, target, ABI or implementation.
