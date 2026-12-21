# First Cyrastra IR Slice — Specification Reconciliation

**Date:** 2026-12-22  
**Status:** Engineering audit / Draft — not a normative specification  
**Branch:** `develop`  
**Scope:** Candidate P1-01 source-to-object slice: ordinary functions, typed parameters/results, direct calls, and returns.

## 1. Purpose

This audit reconciles the proposed first Cyrastra IR-to-LLVM slice against:

- CYR-DOC-0084 — Typed AST & Frontend IR;
- CYR-DOC-0088 — Frontend–IR Boundary & Lowering;
- CYR-DOC-0089 — IR Core Instruction Set & Value Model;
- CYR-DOC-0094 — IR Type System & Layout Semantics;
- CYR-DOC-0095 — IR Calling Convention & Function ABI;
- CYR-DOC-0096 — IR Instruction Selection & Machine Code Generation;
- `Cyrastra_IR_to_LLVM_Lowering_Boundary_Proposal_2026-12-22.md`.

All six specifications are Draft / Proposed. This document records engineering dependencies; it does not promote any proposal to Accepted and does not approve source syntax, types, opcodes, or ABI rules.

## 2. Executive result

The six documents are directionally compatible at the authority-boundary level. No direct contradiction was identified in the reviewed material. This is not a proof of semantic completeness: the relevant contracts contain unresolved P0 decisions, and several source-language authorities still require verification.

**The proposed first slice is not yet implementable as a Cyrastra compiler.** The current repository has no compiler source tree, no concrete Cyrastra IR schema, no executable IR verifier, and no frontend-to-IR or IR-to-LLVM lowering implementation.

The Windows CI fixtures remain valid evidence for LLVM IR → AMD64 COFF behavior. They are not evidence that Cyrastra source can be compiled.

## 3. Reconciliation matrix

| Boundary | Current authority and supported contract | Unresolved dependency | First-slice disposition |
|---|---|---|---|
| Source declarations and function syntax | CYR-DOC-0084 separates AST, Resolved AST, Typed AST, and Frontend IR; grammar remains owned elsewhere. | Exact grammar and declaration rules in CYR-DOC-0002 and related source specifications are not established as Accepted here. | Block source parser fixtures and source examples until the authoritative grammar subset is confirmed. |
| Name resolution | CYR-DOC-0084 requires resolved symbol identities and rejects unresolved/ambiguous bindings. | Concrete symbol identity and module rules; source resolution authority. | Required frontend output; do not resolve names again during lowering. |
| Function and parameter types | CYR-DOC-0084 requires typed facts; CYR-DOC-0094 owns IR type entities and source-to-IR mapping boundary. | TYPE-001, TYPE-003, TYPE-005, TYPE-022; exact source scalar set and mappings. | Do not assume that i32/i64/f32/f64/bool or LLVM types are Cyrastra-approved types. |
| Function/module IR structure | CYR-DOC-0089 proposes module/function/block/value identity and an SSA model. | IR-001, IR-002, IR-009; exact containment, identity and verifier phase contracts. | Structural design can be reviewed, but a concrete schema must not be invented by implementation. |
| SSA parameters and returns | CYR-DOC-0089 requires single-definition SSA values, typed operands, and return compatibility. | Exact function-entry parameter encoding and return operation/terminator schema; IR-005. | Candidate requirement only; no opcode spelling or serialization is approved. |
| Straight-line control flow | CYR-DOC-0089 requires exactly one final terminator per block; CYR-DOC-0091 owns detailed CFG/dominance rules. | Exact terminator and function-exit schema; exceptional/unwind semantics. | A single-block profile may avoid branches, but still needs an approved return/terminator contract. |
| Direct calls | CYR-DOC-0089 delegates call shape to IR core and CYR-DOC-0095; CYR-DOC-0095 distinguishes logical signature from physical ABI signature. | IR-013; ABI-001, ABI-003…009, ABI-024; direct-call schema and default convention identity. | Logical call and physical call must be separate. No physical ABI layout may be inferred from the LLVM fixture. |
| Type layout | CYR-DOC-0094 makes layout environment-dependent and distinct from type identity and ABI classification. | TYPE-016…020; target layout identity and validation. | Avoid aggregates and layout-sensitive types in the initial slice; scalar mappings still require explicit approval. |
| ABI lowering | CYR-DOC-0095 owns parameter/result classification, hidden parameters, and caller/callee agreement. CYR-DOC-0096 consumes that contract. | ABI-004…016 and ABI-024; concrete target profile and lowering stage. | The accepted Windows x64 ABI family is not a complete Cyrastra ABI classification policy. |
| Effects and evaluation order | CYR-DOC-0088 requires semantic preservation; CYR-DOC-0089 requires conservative treatment of unknown effects. | IR-006 and LOWER-007; exact effect representation. | Straight-line pure-looking calls cannot be assumed pure. Call ordering must be preserved conservatively. |
| Ownership and Drop | CYR-DOC-0084/0088 preserve ownership facts; CYR-DOC-0089 says SSA use is not itself Move/Copy/Borrow. | LOWER-004/005; IR-008; source ownership authority. | Scalar subset may reduce exposure, but no ownership rule may be inferred from LLVM representation. |
| Backend and object emission | CYR-DOC-0096 defines verified IR as backend input and ends at validated backend output/object-emission boundary. | Target configuration schema, exact data-layout evidence, backend verifier and output handoff. | Existing LLVM/COFF harness remains a separate backend conformance layer. |

## 4. Minimum decisions required before implementation

The following is the shortest dependency-ordered decision set. It intentionally excludes features not required by the candidate slice.

### Gate A — Define the source subset

1. Confirm the authoritative grammar and semantic documents for ordinary function declarations, typed parameters, return types, direct calls, and return expressions.
2. Select the exact initial scalar type inventory and source-level rules. This must come from the language type authorities, not from LLVM convenience.
3. Define the allowed function declaration forms and restrictions (for example, whether external declarations are in scope).

**Exit evidence:** owner-approved source subset and positive/negative source fixtures with independently justified expected results.

### Gate B — Define a minimal IR contract

1. Resolve the necessary portion of IR-001, IR-002, IR-005 and IR-009: module/function/block/value structure, parameter definitions, instruction/result typing, return form, and verifier boundary.
2. Resolve the minimum portion of TYPE-001, TYPE-003 and TYPE-022: type identity, exact scalar types, and logical function signatures.
3. Resolve the minimum portion of IR-013 and ABI-001: direct-call representation and logical call signature.
4. Define the minimum effect behavior needed to preserve call ordering and reject unsupported effect assumptions.

**Exit evidence:** a versioned, reviewable IR schema and valid/invalid IR fixtures. Do not write an implementation-specific schema first and retroactively call it normative.

### Gate C — Define lowering and ABI boundary

1. Resolve LOWER-001, LOWER-002, LOWER-007 and LOWER-009 for the selected subset.
2. Resolve ABI-003, ABI-004, ABI-005, ABI-007, ABI-008 and ABI-024 for the selected target and subset.
3. Specify how the Windows target profile is supplied to ABI lowering and LLVM; do not derive it implicitly from the host.
4. Specify unsupported-construct and verifier diagnostics sufficiently to make rejection deterministic.

**Exit evidence:** reviewed lowering contract, target-profile identity, and tests for caller/callee agreement.

### Gate D — Implement and verify the vertical slice

Only after Gates A–C:

1. Implement source parsing/resolution/type checking for the approved subset.
2. Produce the approved Cyrastra IR.
3. Implement and run the Cyrastra IR verifier before backend entry.
4. Implement IR-to-LLVM lowering with explicit type and call mappings.
5. Run LLVM verification and emit Windows x86-64 COFF.
6. Add end-to-end source-to-object positive and negative tests; retain existing hand-authored LLVM IR fixtures as separate backend tests.

**Exit evidence:** source-to-object CI tests whose inputs are Cyrastra source, not hand-authored LLVM IR.

## 5. What can be done without inventing semantics

The following work is safe now:

- Keep the existing LLVM/COFF harness independent and extend it only for backend properties that are objectively observable in the object file.
- Prepare test harness infrastructure and CI structure for future source-to-object fixtures, without asserting unapproved expected language behavior.
- Add a machine-readable traceability table linking each eventual implementation test to its owning specification and decision.
- Continue provenance review of source-language authorities and resolve the narrow set of decisions above.
- Review the existing proposal against this matrix when any owning decision is accepted.

The following work is **not** safe yet:

- choosing source syntax or publishing it as valid Cyrastra;
- freezing a scalar type list or mapping source types to LLVM types by intuition;
- inventing Cyrastra IR opcodes, textual syntax, or a serialization format;
- treating Microsoft x64 stack/register rules observed in fixtures as the complete Cyrastra ABI;
- implementing a verifier against an undocumented in-memory schema;
- treating LLVM verifier success as proof of Cyrastra semantic correctness.

## 6. Status separation

| Layer | Status on 2026-12-22 |
|---|---|
| LLVM IR → Windows AMD64 COFF smoke tests | Implemented as hand-authored fixtures; current CI checks pass. |
| Cyrastra source grammar/type semantics for this slice | Not confirmed as an accepted bounded subset. |
| Frontend → Cyrastra IR | Not implemented. |
| Cyrastra IR schema and verifier | Draft contracts only; not implemented. |
| Cyrastra IR → LLVM lowering | Proposal only; not implemented. |
| Cyrastra source → COFF object | Not implemented or end-to-end verified. |
| Executable linking/startup/runtime | Separate P1-02/P1-03 work; not part of P1-01 object-emission claim. |

## 7. Conclusion

The next critical action is not to write LLVM lowering code. It is to close the minimum source/type/IR/call decisions in Gates A–C, in that order. This prevents LLVM's type system, syntax, or target ABI defaults from silently becoming Cyrastra language rules.

The current Windows COFF evidence is retained as a useful backend foundation, but it does not reduce the need for a Cyrastra IR contract or an actual frontend.

## 8. Changelog

- **2026-12-22:** Initial reconciliation of CYR-DOC-0084, 0088, 0089, 0094, 0095 and 0096 against the proposed first IR-to-LLVM slice. Draft engineering audit only; no normative decision or implementation status changed.
