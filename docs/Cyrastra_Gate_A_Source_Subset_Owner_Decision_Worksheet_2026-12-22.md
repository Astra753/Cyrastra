# Gate A — Source Subset Owner Decision Worksheet

**Date:** 2026-12-22  
**Status:** Draft / Proposed — owner decisions required  
**Branch:** `develop`  
**Purpose:** Prepare a reviewable, bounded source-language profile for the first Cyrastra compile-to-object milestone (P1-01).

## 1. Decision context

This worksheet follows:

- `Cyrastra_First_IR_Slice_Specification_Reconciliation_2026-12-22.md`;
- `Cyrastra_First_Vertical_Slice_Reconciliation_Audit_2026-12-21.md`;
- the source-verification state recorded in `Cyrastra_Source_Verification_Matrix.md`;
- archive overview sections 3–4 in `Cyrastra_Final_Documents.md`;
- Draft / Proposed frontend and IR contracts CYR-DOC-0084 and CYR-DOC-0088–0089.

The historical source records CYR-DOC-0002 (Lexer & Parser), 0003 (Semantic Analysis), 0025 (Type Semantics), 0026 (Control Flow & Execution Semantics), and 0072 (Language Grammar Completion) remain **Unverified** in the repository's source-verification records. The master archive provides summaries and explicitly lists unresolved grammar/type questions; it is not a recovered complete grammar or a substitute for those originals.

This worksheet is not a normative specification. Its recommendations are proposed scope restrictions for a first compiler milestone, not claims about already accepted Cyrastra language behavior.

## 2. Recommended bounded profile

The recommendation is to approve a deliberately small **compile-to-object profile**, not a first executable language profile.

| Dimension | Recommended P1-01 restriction | Why | Decision status |
|---|---|---|---|
| Source unit | One source file / one compilation unit | Avoid imports, package and module-interface dependencies. | Proposed |
| Declarations | Ordinary, non-generic functions only | Exercises function signatures without generics, traits or monomorphization. | Proposed |
| Parameter and result typing | Explicit types on every parameter and explicit return type | Avoids inference and overload-resolution dependencies. | Proposed |
| Values | Parameters and direct-call results only | No locals, mutation, address-taking, aggregates or memory model. | Proposed |
| Expressions | A parameter reference or a direct call; no operators | Avoids overflow, conversion, evaluation-order and operator typing decisions. | Proposed |
| Function body | One return operation returning an existing parameter or direct-call result | Avoids branch, fallthrough, defer, panic and general expression semantics. | Proposed |
| Calls | Direct calls to functions in the same compilation unit | Avoids indirect calls, function values, imports and FFI. | Proposed |
| Generics / traits | Excluded | Avoids inference, coherence, specialization and monomorphization. | Proposed |
| Ownership-bearing constructs | Excluded: references, pointers, owned/managed wrappers, closures and aggregates | Avoids borrow, Drop, provenance, layout and runtime semantics. | Proposed |
| Entry/runtime | No process entry point and no runtime contract | P1-01 ends at an object file; executable startup is separate P1-02/P1-03 work. | Proposed |
| External linkage | Excluded from the first source subset | Prevents source-level visibility, external declaration and mangling decisions from being smuggled in via LLVM fixtures. | Proposed |
| Recursion | Defer unless explicitly selected | Keeps the first call graph and runtime assumptions minimal. | Proposed |

**Important:** The table does not define concrete source syntax. A parser fixture cannot be authored until the grammar is confirmed or a new bounded grammar contract is explicitly approved.

## 3. Decision register

### GATE-A-01 — Function declaration and body grammar

**Question:** What exact source productions define an ordinary function declaration, parameter list, return type, body and return statement?

- Evidence: archive section 4 lists `function`, braces and `returns Type`, but does not supply complete productions. It also records unresolved grammar questions.
- Recommendation: do not infer a production from examples in generic/archive sections. Recover and verify the authoritative grammar or author a clearly labelled new bounded grammar proposal.
- Required owner action: choose recovery-first or new-proposal path.
- Status: **Blocked — grammar source Unverified.**

### GATE-A-02 — Initial scalar type inventory

**Question:** Which exact source types may appear in parameters and return positions?

- Evidence: archive section 3 lists integer and floating families and says `Int = Int64`; integer literals default to `Int`. It also records `Long = Int64` as a duplicate requiring a decision. The standalone Type Semantics source (0025) is Unverified.
- Recommendation: consider a single signed 64-bit integer type as the narrowest candidate only if the owner confirms the source-level identity and spelling. Do not silently include all integer widths, unsigned types, floats, Bool, Char or aliases.
- Required owner action: select exact source type(s), names, signedness/width and whether aliases are admitted. This decision must be reconciled with 0025 and the type/layout/ABI contracts before implementation.
- Status: **Open — no type is approved by this worksheet.**

### GATE-A-03 — Literal support

**Question:** Are literals needed in the first slice?

- Evidence: archive section 3 summarizes default integer and floating literal types, but literal range and overflow semantics are not settled.
- Recommendation: exclude literals entirely from the first positive subset. A function can return a parameter or a call result, so literals are not necessary to exercise the initial frontend/call/backend path.
- Required owner action: approve exclusion or define literal typing and range rules.
- Status: **Proposed exclusion.**

### GATE-A-04 — Name resolution and declaration order

**Question:** Which functions are visible at each call site? Are forward references and recursion supported?

- Evidence: CYR-DOC-0003 is Unverified; CYR-DOC-0084 proposes resolved symbol identities but does not define the complete source name-resolution policy.
- Recommendation: initially require every call target to resolve to exactly one function declaration in the same compilation unit. Defer overloads, imports, forward-reference policy and recursion until their source rules are verified. If declaration order is not explicitly specified by an authoritative source, do not invent it; define a bounded rule in a new proposal.
- Required owner action: confirm lookup scope, declaration-order policy and recursion inclusion/exclusion.
- Status: **Open.**

### GATE-A-05 — Overloads

**Question:** Are overloaded function names part of P1-01?

- Evidence: archive section 4 says overloads are selected by parameter types/count, not return type; the full inference/semantic source remains Unverified.
- Recommendation: exclude overloads. Require one unambiguous declaration per function name in the initial compilation unit.
- Required owner action: approve this as a subset restriction, not as a change to the eventual language.
- Status: **Proposed exclusion.**

### GATE-A-06 — Return and control-flow semantics

**Question:** Does every initial function body consist of exactly one return statement, with no fallthrough or branches?

- Evidence: CYR-DOC-0026 is Unverified. The archive identifies return, defer, panic, loops, async and evaluation order as broad areas, not complete rules.
- Recommendation: restrict to one straight-line return; no if/match/loops/defer/panic/async. Do not define general return completeness or fallthrough semantics in this milestone.
- Required owner action: approve the subset restriction and identify the exact return grammar from verified source or a new proposal.
- Status: **Proposed restriction; grammar blocked.**

### GATE-A-07 — Call evaluation and effects

**Question:** What evaluation order and effect guarantees apply to direct calls?

- Evidence: CYR-DOC-0026 owns source execution/evaluation semantics; CYR-DOC-0088 requires semantic preservation; CYR-DOC-0089 proposes conservative effect handling.
- Recommendation: do not assume calls are pure. Preserve call order and argument order exactly as defined by the eventual source contract. Since the first body has no operators or multiple argument expressions in the recommended minimal fixture, keep the first call form as simple as possible; exact argument-evaluation rules still need authority.
- Required owner action: define or recover argument evaluation order and whether function calls may have observable effects.
- Status: **Open.**

### GATE-A-08 — External declarations and visibility

**Question:** Are public/exported or external functions required in P1-01?

- Evidence: archive section 4 lists `public`, while external symbol/FFI and mangling authorities are separate and unverified or draft-only. Existing COFF external-symbol fixtures are hand-authored LLVM IR.
- Recommendation: exclude public API/export and external declarations from the first source subset. Keep object-level external-symbol tests separate from source-language linkage claims.
- Required owner action: approve exclusion.
- Status: **Proposed exclusion.**

### GATE-A-09 — Source diagnostics

**Question:** Which diagnostic behavior is required for invalid source in the first subset?

- Evidence: source semantic and diagnostics originals are not established as accepted contracts; CYR-DOC-0084/0087 are Draft / Proposed downstream contracts.
- Recommendation: require deterministic rejection for malformed syntax, unresolved/ambiguous names, unsupported constructs, argument-count/type mismatch, and return-type mismatch. Exact diagnostic IDs, wording, spans and recovery behavior must be owned by the diagnostics contract, not invented in this worksheet.
- Required owner action: confirm error categories and diagnostic authority.
- Status: **Proposed categories; exact contract Open.**

## 4. Gate A exit criteria

Gate A is not complete until all of the following are true:

1. The source subset is explicitly approved by the owner, with each exclusion labelled as a P1-01 restriction rather than a permanent language limitation.
2. The exact source grammar for the included forms is supported by verified source material or a new owner-approved bounded grammar proposal.
3. The exact scalar type set and source-level identity are resolved against type semantics and the downstream IR/layout/ABI contracts.
4. Name lookup, call target resolution, recursion/declaration-order policy, and return behavior are unambiguous.
5. Positive and negative source fixture texts can be written without guessing syntax or semantics.
6. Each accepted decision has a traceable owner, source authority, and conformance evidence plan.

Until then, do not implement a source parser against guessed syntax and do not call the first source subset accepted.

## 5. Handoff to Gate B

After Gate A closes, Gate B can define only the IR entities needed to represent the approved source subset:

- compilation unit/module identity;
- function declaration and logical signature;
- typed parameter values;
- direct-call operation and result typing;
- return terminator;
- symbol references and source provenance;
- structural and type verifier obligations.

Gate B must not define LLVM spellings as Cyrastra opcodes. Physical register/stack placement remains in the ABI-lowering stage.

## 6. Changelog

- **2026-12-22:** Initial Gate A decision worksheet. Recommendations are Proposed; all owner decisions remain open unless separately approved. No source grammar or type semantics are promoted to Accepted.
