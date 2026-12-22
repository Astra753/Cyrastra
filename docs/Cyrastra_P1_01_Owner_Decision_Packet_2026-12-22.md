# Cyrastra P1-01 — Owner Decision Packet for Gate A and Gate B

**Date:** 2026-12-22  
**Branch:** `develop`  
**Status:** Decision packet — Draft / Proposed; no owner decisions are recorded by this packet  
**Purpose:** Consolidate the existing P1-01 proposals into a single, reviewable set of decisions required before conforming frontend and source-to-IR implementation.

## 1. Decision boundary

This packet is not an approval record. It does not close Gate A or Gate B, recover missing historical specifications, or authorize lexer/parser implementation.

Two paths remain available:

- **Path A — historical recovery:** recover the original CYR-DOC-0001/0002/0003/0025/0026/0072 and CYR-DOC-0008 sources, preserve provenance, verify them, then derive P1-01.
- **Path B — new bounded authority:** explicitly approve new versioned P1-01 source and diagnostic contracts. Surviving archive fragments and current proposals may be reused, but every adopted rule must be labelled as a new decision rather than a recovered historical rule.

The owner must explicitly select the authority path. Silence, implementation convenience, or a passing infrastructure CI run is not approval.

## 2. Existing baseline that can be reused as proposal material

The following is already present in repository proposals and does not need to be recreated:

- P1-01 is a one-file, ordinary non-generic function slice.
- The candidate includes explicitly typed parameters and result, parameter references, direct calls, and returning an existing parameter or direct-call result.
- Arithmetic, literals as return operands, locals, branching, loops, generics, traits, pointers/references, ownership-bearing values, FFI and process entry are excluded from this first slice.
- P1-01 ends at Windows x86-64 COFF object emission; process entry, runtime startup and executable linking are later milestones.
- Windows x86-64, `x86_64-pc-windows-msvc`, COFF and the Microsoft x64 ABI family are the accepted target direction. Exact project ABI profile and full toolchain tuple remain open.
- `Int64` is the strongest candidate for the one admitted source scalar, but is not accepted. LLVM `i64` is only a representation candidate.
- The Frontend → IR boundary must consume validated, provenance-bearing semantic facts and must not invent missing facts.
- Existing LLVM-to-COFF fixtures are backend/toolchain evidence only, not Cyrastra source compilation.

Primary proposal sources:
- `Cyrastra_Bounded_Compiler_Vertical_Slice_Proposal.md`
- `Cyrastra_P1_01_Frontend_Readiness_Matrix_2026-12-22.md`
- `Cyrastra_P1_01_Frontend_to_IR_Implementation_Contract_Proposal_2026-12-22.md`
- `Cyrastra_GA05_Bounded_Int64_Source_Type_Contract_Proposal_2026-12-22.md`
- `Cyrastra_Gate_B_Windows_x64_Int64_ABI_Profile_Proposal_2026-12-22.md`
- `Cyrastra_First_IR_Slice_Specification_Reconciliation_2026-12-22.md`

## 3. Gate A — decisions required

### A1. Source authority path

| ID | Decision | Current status | Proposed resolution / evidence |
|---|---|---|---|
| A-01 | Recover historical authorities or create new bounded P1-01 authorities | Open | Owner must select Path A or Path B. Do not mix recovered text with newly authored rules. |
| A-02 | Versioning and provenance for new P1-01 documents | Open | If Path B, publish new versioned documents and explicitly state they do not replace or reconstruct the Unverified originals. |

### A2. Seven required grammar productions

No exact source examples are normative yet. The table records the grammar work that a new contract must settle.

| ID | Production area | Minimum content to approve | Current status |
|---|---|---|---|
| A-03 | Ordinary function declaration header | Keyword, identifier, visibility placement, parameter/result boundary, body delimiter and permitted modifiers | Blocked |
| A-04 | Parameter list and parameter declarations | Empty/non-empty list, separators, parameter identifier and type annotation syntax, duplicate parameter handling | Blocked |
| A-05 | Result type annotation | Exact placement and syntax; whether every function must state a result; representation of no-result functions | Blocked |
| A-06 | Function body and statement grammar | Braces, empty body, admitted statements, statement terminators and block-tail behavior | Blocked |
| A-07 | Return statement/expression | Exact return keyword/operand syntax, required/forbidden operand conditions, return completeness | Blocked |
| A-08 | Direct-call expression and argument list | Callee form, argument syntax, empty/non-empty list, separators, nesting and expression boundaries | Blocked |
| A-09 | Visibility and declaration ordering | Top-level visibility, declaration collection, forward references, duplicate function names and ordering constraints | Blocked |

The master archive's partial fragments and generic example may inform this work but do not complete these productions. GRR-001…GRR-010 remain Draft / Proposed / Open.

### A3. Type and semantic decisions

| ID | Decision | Candidate baseline in existing proposal | Unresolved owner decision |
|---|---|---|---|
| A-10 | P1-01 source type inventory | Exactly one signed fixed-width 64-bit `Int64`; no aliases in the slice | Approve or reject source spelling, canonical identity, width, signedness and value category |
| A-11 | Type compatibility | Exact canonical type identity; no conversions or promotions | Confirm equality and argument/result compatibility |
| A-12 | Admitted expression semantics | Parameter reference and direct-call result only | Confirm expression categories and evaluation order |
| A-13 | Function and parameter scope | One source file; ordinary function declarations; parameter references | Confirm namespaces, case/Unicode identifier policy, parameter scope and visibility |
| A-14 | Calls, ordering and recursion | Whole-file declaration collection is a proposal | Confirm forward calls, recursion, mutual recursion, duplicate names and cycle policy |
| A-15 | Return/control-flow guarantees | Straight-line body and explicit return only | Confirm fallthrough, divergence, panic/exception, cleanup and whether calls may fail to return |
| A-16 | Unsupported construct behavior | Reject features outside the bounded subset | Confirm diagnostic/rejection behavior and whether declarations with unsupported modifiers are rejected |

Important: the proposed single-type slice excludes integer literals and arithmetic. It therefore does not settle overflow, division, shifts, literal inference, conversion, or constant-folding semantics for the full language.

### A4. Source decoding and coordinates

The implementation currently preserves source bytes and uses byte offsets, while line indexing recognizes LF. That is an implementation observation, not an accepted source policy.

The owner-approved source contract must settle:
- accepted encoding and malformed-input handling;
- UTF-8 BOM treatment;
- LF, CRLF and standalone CR behavior;
- whether canonical spans remain byte-based;
- how displayed columns are calculated for UTF-8 and tabs;
- whether offsets are zero-based and spans half-open.

No public coordinate semantics should be frozen from current implementation behavior alone.

### A5. Diagnostics

CYR-DOC-0008 remains Unverified and its complete original text has not been recovered in the currently accessible repository/Library material.

If Path A is selected, recover and verify the original. If Path B is selected, create a new bounded diagnostic contract defining at least diagnostic identity/code ownership, severity, source span, phase, deterministic ordering, recovery/cascade policy and stable test expectations. Do not invent historical diagnostic codes.

## 4. Gate B — minimum decisions after Gate A

Gate B must not freeze source-to-IR mappings before the source subset and source types are accepted.

| ID | Decision area | Minimum P1-01 resolution | Current status |
|---|---|---|---|
| B-01 | IR type identity | One signed 64-bit primitive type entity, only if GA-05 is accepted | Proposed |
| B-02 | Function/signature model | Ordered parameter Type IDs and one result Type ID, distinct from physical ABI form | Proposed |
| B-03 | Function body/control flow | Minimal block/terminator model sufficient for straight-line functions and returns | Proposed |
| B-04 | Parameter references | Stable value identity and valid definition/use relation | Proposed |
| B-05 | Direct calls | Callee identity, ordered arguments, result typing and call effects | Proposed |
| B-06 | Return operation | Result compatibility and function-exit semantics | Proposed |
| B-07 | Effects/divergence | Define whether the bounded call can diverge, panic, unwind or require cleanup | Open |
| B-08 | Ownership/Place applicability | Prove admitted values/operations cannot require Place, borrow, move or Drop; otherwise specify required analysis | Open |
| B-09 | ABI profile | Versioned Windows x64 bounded profile and logical-to-physical classification | Proposed |
| B-10 | Smart Passing boundary | Choose validated identity PPP or a mechanically justified ABI-only path for trivial scalar calls | Open |
| B-11 | Verifier obligations | Structural, type, signature, call, return and target-profile validation; reject malformed IR | Proposed |
| B-12 | LLVM mapping | Approved IR type/op mapping and semantic-preservation evidence | Blocked on B-01…B-11 |

The Microsoft x64 platform ABI family is accepted, but this does not approve a project ABI profile, a concrete LLVM calling-convention setting, symbol mangling, linker selection or Smart Passing behavior.

## 5. Recommended bounded implementation profile — review only

The following is the narrowest coherent candidate already reflected across the proposals. It is not accepted until the owner explicitly approves it.

1. One source file.
2. Ordinary, non-generic top-level functions only.
3. Explicitly typed parameters and one explicit result type.
4. One source scalar candidate: signed `Int64`, no aliases.
5. Function bodies contain only the admitted return form.
6. Return operand is an existing parameter reference or a direct call result.
7. Calls target declared ordinary functions and pass arguments positionally.
8. No local bindings, literals, arithmetic, implicit conversions, branching, loops, indirect calls, exceptions, async, ownership-bearing values, FFI or process entry.
9. P1-01 emits COFF object files; linking an executable is later work.
10. Unsupported syntax/features are rejected deterministically.

This profile is intentionally restrictive. Its value is that each accepted source construct can be specified, checked, lowered and verified without importing unresolved semantics from the full language.

## 6. Closure evidence checklist

Gate A can close only when:
- [ ] Owner selects Path A or Path B.
- [ ] Seven grammar productions have exact, reviewable definitions.
- [ ] Identifier/token and source-coordinate policies are defined.
- [ ] Type inventory and compatibility rules are approved.
- [ ] Function declaration, visibility, ordering, recursion and duplicate rules are approved.
- [ ] Call, return, evaluation, divergence and control-flow behavior are approved.
- [ ] Diagnostics authority is recovered or replaced by an approved new version.
- [ ] Positive and negative fixtures are derived from the approved rules.

Gate B can close only when:
- [ ] Minimal IR type/signature/function/block/value/call/return model is approved.
- [ ] Effects, divergence and cleanup obligations are resolved.
- [ ] Place/ownership/Drop applicability is proven or required analysis is specified.
- [ ] ABI and Smart Passing boundary are approved.
- [ ] Verifier obligations and negative IR fixtures are approved.
- [ ] Frontend-to-IR preservation/provenance requirements are approved.

## 7. Implementation authorization boundary

Until both gates close, only independent infrastructure and clearly labelled disposable prototypes may proceed. A prototype parser must not be merged as the conforming frontend, and provisional grammar fixtures must not be used as evidence of Cyrastra language conformance.

After Gate A closes, lexer/parser work may begin against the exact approved grammar and coordinate policy. After Gate B closes, validated frontend-to-IR lowering and verifier implementation may begin against the approved IR profile.

## 8. Status

- Gate A: **Open**.
- Gate B: **Open**.
- Lexer/parser: **not implemented**.
- Typed source frontend: **not implemented**.
- Cyrastra IR builder/verifier: **not implemented**.
- Source-to-COFF pipeline: **not implemented**.
- Compiler milestone progress: remains **1/10 (10%)**; bootstrap infrastructure only.

This packet consolidates decisions. It does not make them.
