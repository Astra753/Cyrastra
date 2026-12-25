# Cyrastra P1-01 Frontend Diagnostics Contract Proposal — 2026-12-22

**Status:** Draft / Proposed — non-normative; owner approval required  
**Scope:** Diagnostics for the bounded P1-01 source-to-object frontend slice  
**Depends on:** Gate A; CYR-DOC-0008 diagnostics authority; CYR-DOC-0084 Typed AST / Frontend IR v0.2; bounded source language contract  
**Does not authorize:** concrete source syntax, parser implementation, exact user-facing wording, or promotion of unresolved language rules to Accepted.

## 1. Purpose

This proposal narrows the frontend diagnostics contract for the first source subset without replacing the general diagnostics specification. It separates:
- diagnostic identity and phase ownership;
- source-location representation;
- error recovery and pass gating;
- deterministic ordering;
- candidate error categories;
- conformance expectations.

The surviving master archive lists CYR-DOC-0008 Diagnostics & Error Handling Specification v0.2, but the corresponding standalone source document was not found in the current repository's `docs/specifications` directory. CYR-DOC-0084 explicitly delegates diagnostic code allocation, severity taxonomy, localization and rendering to CYR-DOC-0008. This proposal therefore must be reconciled with the authoritative full CYR-DOC-0008 before adoption.

## 2. Evidence and constraints

CYR-DOC-0084 v0.2 establishes the following relevant constraints:
- source locations identify a source file/revision and a documented coordinate system; exact coordinate unit remains Open (§6.1);
- provenance must survive parsing, resolution, typing and lowering (§6.2);
- recovery nodes must be marked erroneous and not mistaken for valid nodes (§14);
- missing tokens, malformed subtrees, unresolved names and type errors must remain distinguishable where downstream behavior depends on the distinction (§14);
- recovery must avoid inventing ownership/initialization/Drop facts and should avoid uncontrolled diagnostic cascades (§14);
- a diagnostic can identify primary and secondary source ranges, responsible semantic entities, producing phase/code, and synthetic/recovered status (§15).

Gate A GA-16 proposes deterministic categories for syntax, unresolved/ambiguous function, arity mismatch, argument type mismatch and return type mismatch, while leaving wording and coordinate units open. The bounded profile adds duplicate declaration, invalid parameter reference, unsupported construct/type, and recursion-cycle cases if those features are excluded/approved as proposed.

## 3. Diagnostic data model — conceptual only

A P1-01 diagnostic should carry:

| Field | Requirement |
|---|---|
| Code | Stable machine-readable identifier, independent of wording/localization. |
| Severity | Error / Warning / Note, subject to CYR-DOC-0008 taxonomy. |
| Phase | Lexer, Parser, Declaration, Resolution, Call-Graph, Type-Check, or Frontend-Validation. |
| Message key | Stable localization key; exact English/Russian wording is not part of the semantic contract. |
| Primary span | User-facing source range identifying the principal fault. |
| Secondary labels | Zero or more related source ranges, e.g. previous declaration or expected parameter. |
| Related identity | Optional declaration/symbol/type identity where available. |
| Provenance | Source-origin chain or explicit synthetic/recovery marker. |
| Snapshot identity | Source file and revision/compilation snapshot to which ranges belong. |

This is a conceptual contract, not a prescribed struct or serialization format. A diagnostic must not use a generated node's arbitrary coordinates when provenance can identify the source construct.

## 4. Source coordinate options

CYR-DOC-0084 §6.1 leaves the coordinate unit open. The owner should choose one canonical internal coordinate representation and specify conversion rules for display/editor protocols.

| Option | Benefits | Costs |
|---|---|---|
| UTF-8 byte offsets | Efficient, unambiguous against UTF-8 source buffers, simple slicing and lexer implementation. | User-visible columns need conversion; byte columns are not editor character columns. |
| Unicode scalar offsets | Character-oriented and independent of UTF-8 encoding details. | More expensive mapping to byte offsets; grapheme clusters still differ from scalar count. |
| UTF-16 code-unit offsets | Direct compatibility with common editor/LSP position conventions. | Not a natural indexing unit for UTF-8 source buffers; supplementary characters occupy two units. |
| Dual representation | Canonical byte offsets plus derived line/column and protocol coordinates. | Requires explicit mapping tables and careful revision consistency. |

**Candidate recommendation:** store canonical half-open UTF-8 byte ranges `[start, end)` internally, with a line-start index and explicit conversion to user/editor coordinate systems. This is a recommendation only. It must not be adopted until CYR-DOC-0008 and editor/LSP requirements are reconciled. Line and column bases (0/1), newline normalization, tabs, invalid UTF-8 handling, BOM behavior and Unicode normalization must be specified.

## 5. Candidate P1-01 diagnostic categories

The following stable category names are proposed for owner review. They are not final code identifiers.

### 5.1 Lexing and parsing
- invalid character or malformed token;
- unterminated token/comment/string, only if such lexical forms are admitted;
- unexpected token / missing required token;
- malformed function declaration or parameter clause;
- malformed result type clause;
- malformed body or return statement;
- trailing or unsupported syntax.

No concrete syntax-specific diagnostics should be finalized before Gate A approves the grammar.

### 5.2 Declaration and name resolution
- duplicate function declaration;
- duplicate parameter declaration;
- unresolved function name;
- unresolved parameter name;
- callee resolves to a non-function declaration;
- ambiguous reference (should be unreachable in a no-overload, one-file profile unless namespace rules introduce ambiguity);
- unsupported visibility/declaration form.

### 5.3 Call graph
- recursive call cycle, only if GA-08 excludes recursion;
- call to a function outside the eligible P1-01 declaration set.

A cycle diagnostic should identify a primary edge/call site and provide secondary labels for other edges/declarations in the cycle where practical. The exact policy for one diagnostic per strongly connected component versus one per cycle is Open; avoid emitting an unbounded number of overlapping cycle diagnostics.

### 5.4 Type and signature checking
- unsupported or unapproved source type;
- argument count mismatch;
- argument type mismatch, with argument position and expected parameter type;
- return type mismatch;
- invalid parameter/return type placement or malformed annotation.

Do not emit both a broad call-type mismatch and a redundant per-argument mismatch for the same underlying fault unless CYR-DOC-0008 explicitly requires both.

### 5.5 Profile validation
- excluded language construct (generic, method, closure, local declaration, operator, control flow, etc.);
- unsupported call form (qualified, indirect, member, generic) if encountered;
- unsupported result category (unit/void/never) if excluded by the approved profile.

## 6. Pass gating and cascade control

Candidate rule: a pass must not treat a recovery/error node as valid input unless it explicitly supports that node kind.

Suggested gating:
1. Lexer errors may still allow tokenization to continue when token boundaries can be recovered safely.
2. Parser may produce marked recovery nodes; those nodes must retain source spans and diagnostic identity.
3. Declaration collection may register only structurally valid declarations. A malformed declaration must not create a partially valid callable symbol.
4. Name resolution skips invalid declaration entries and does not invent a fallback binding.
5. Type checking does not emit secondary argument/return mismatches when the relevant callee, argument or declared type is already erroneous/unknown.
6. Call-graph analysis operates only on successfully resolved eligible call edges.
7. Lowering is blocked for any compilation unit with errors in this initial profile. No ErrorType or recovery node may reach Cyrastra IR unless a separately approved error-tolerant IR contract exists.

This is a proposed conservative policy. Whether compilation can continue to produce partial artifacts in the presence of errors is outside this initial contract; recommended default is no object emission if any frontend error exists.

## 7. Parser recovery

The archive contains a proposed recovery summary that synchronizes at declaration boundaries, `}`, `;` and EOF. This is not a verified grammar authority, and semicolon availability in the P1-01 syntax has not been decided.

Candidate P1-01 recovery strategy:
- synchronize at the next recognizable top-level function introducer or EOF;
- while inside a body, use balanced-brace tracking and stop at the matching closing brace or EOF;
- do not assume semicolon is a statement terminator unless Gate A approves it;
- cap recovery work and suppress repeated diagnostics for the same malformed region;
- never synthesize a valid return, parameter, function or call merely to continue analysis.

Recovery behavior for missing braces, nested delimiters, comments and malformed tokens requires concrete grammar and lexer rules. This proposal does not settle those algorithms.

## 8. Deterministic ordering and suppression

Candidate output ordering:
1. primary source start offset;
2. primary source end offset;
3. phase rank (Lexer → Parser → Declaration → Resolution → Call-Graph → Type-Check → Frontend-Validation);
4. stable diagnostic code;
5. stable related-declaration identity as final tie-breaker.

This ordering must not depend on hash-map iteration, thread scheduling or filesystem enumeration. If parallel diagnostics are later introduced, results must be normalized before presentation.

Suppression should be evidence-based:
- suppress only a diagnostic whose required input is already invalid;
- preserve the earliest/root-cause diagnostic;
- avoid global suppression that hides independent errors;
- do not rely on message text to deduplicate diagnostics.

Exact precedence between independent errors and whether one or multiple diagnostics are emitted for a cycle remain owner decisions.

## 9. Candidate source-span rules

- Token spans are half-open and refer to the original source snapshot.
- A missing token uses a zero-width insertion span at the parser's best insertion point, with a related span for the unexpected token when useful.
- Duplicate declaration: primary span on the later declaration; secondary span on the earlier declaration.
- Unresolved reference: primary span on the unresolved identifier.
- Argument mismatch: primary span on the argument expression; secondary span on the corresponding parameter declaration/type.
- Arity mismatch: primary span on the call argument clause; secondary span on the callee declaration/signature.
- Return mismatch: primary span on the return operand; secondary span on the declared result type.
- Cycle: primary span on a selected call edge; secondary spans on additional edges/declarations in the cycle.

These are proposed presentation conventions, not a fixed UI design.

## 10. Conformance test plan

After grammar and source types are approved, tests should assert structured diagnostic facts, not localized full message strings:
- stable diagnostic code/category;
- producing phase;
- severity;
- primary span;
- expected secondary labels;
- deterministic ordering;
- absence of prohibited cascades;
- no object emitted after frontend errors.

Test families:
1. malformed token and syntax;
2. duplicate function and parameter;
3. unresolved parameter/function and non-function callee;
4. arity and per-argument type mismatch;
5. return mismatch;
6. unsupported profile construct/type;
7. direct/mutual/long recursion when excluded;
8. multiple independent errors in one file;
9. Unicode before and inside an error span;
10. CRLF/LF, tabs, BOM and invalid encoding behavior once specified;
11. parser recovery at declaration/body boundaries;
12. repeat-run determinism.

No source fixture should be considered valid Cyrastra syntax until Gate A approves concrete syntax.

## 11. Owner decisions required

1. Locate and reconcile the full CYR-DOC-0008 authority; the standalone source was not present in the current repository directory.
2. Choose canonical source coordinate unit and line/column conventions.
3. Approve diagnostic severity taxonomy and stable code namespace through CYR-DOC-0008.
4. Decide diagnostic ordering and independent-error precedence.
5. Decide parser recovery behavior after the concrete grammar is approved.
6. Decide whether a compilation unit with any frontend error can produce any artifact (recommended: no).
7. Decide cycle diagnostic grouping and primary-edge selection.
8. Decide whether warning/note diagnostics are needed in P1-01 at all.

## 12. Status

This document is Draft / Proposed and non-normative. It does not close GA-16, define concrete grammar, select source types, or authorize implementation. Gate A remains Open. The exact coordinate unit and error-recovery model remain unresolved. The full CYR-DOC-0008 authority must be reconciled before adoption.


## 13. CYR-DOC-0008 source recovery review — 2026-12-22

The source-recovery review is recorded in `Cyrastra_Diagnostics_Spec_Source_Recovery_Review_2026-12-22.md`. The available master archive lists the legacy title *Diagnostics & Error Handling Specification v0.2* with numeric document ID 68421, but contains no literal CYR-DOC-0008 identifier and no full diagnostic specification text. Its opening note explicitly warns that summaries do not replace unavailable original WritingBlock texts.

The archive's §27.4 parser/source-span summary and CSI-GAP-005 / CSI-006 are useful cross-cutting evidence, not the missing specification. In particular, its semicolon recovery point is not adopted for P1-01 because semicolon syntax remains unapproved. No diagnostic code namespace, severity taxonomy, localization/rendering contract, or full error policy was recovered. All fields/categories in this document remain proposals pending either recovery of the original source or owner approval of a newly versioned authority.

## 14. Call-graph diagnostic dependency reconciliation — 2026-12-22

The [P1-01 Call Graph, Effects and Termination Closure Audit](Cyrastra_P1_01_Call_Graph_Effects_and_Termination_Closure_Audit_2026-12-22.md) confirms that a recursion-cycle diagnostic is conditional on the owner selecting GA-08 recursion exclusion. If GA-07 forward calls are also allowed, the frontend must first resolve direct-call edges to stable declaration identities and then reject every cycle in the resulting graph.

The diagnostic contract remains open on:
- one diagnostic per strongly connected component versus another bounded grouping policy;
- deterministic primary call-edge selection;
- ordering of secondary call-edge/declaration labels;
- precedence relative to unresolved-call and type diagnostics;
- behavior when a malformed declaration prevents a reliable graph edge.

No cycle diagnostic code, severity, wording or grouping policy is accepted here. CYR-DOC-0008 recovery or a new owner-approved diagnostic authority remains required. Do not invent stable codes from the category names in this proposal.


## 15. Current GA-16 decision reconciliation — 2026-12-25

CYR-DEC-GA14-GA15-GA16-001 and CYR-SPEC-P1-01 v0.10.0 accept the minimum P1-01 diagnostics contract within ICP-1: structured stable category, producer phase, primary/related spans, snapshot/unit provenance, deterministic ordering, half-open UTF-8 byte spans, Error-only severity, invalid/recovery isolation, internal-failure separation and no COFF object after frontend errors or failed required proofs.

This acceptance does not promote the full proposal. The following remain Open: public code allocation/compatibility, localization/message catalogue/rendering, invalid-encoding/BOM/newline/tab behavior, external coordinate conversion, grammar-dependent recovery synchronization/budgets, cycle grouping/primary-edge policy, independent-error precedence/cascade rules and reconciliation/replacement of historical CYR-DOC-0008. This document remains non-normative for those subcontracts; no Lexer/Parser implementation is authorized.

## 16. Current accepted GA-16 code and coordinate policy — 2026-12-25

CYR-DEC-GA16-DIAGNOSTIC-CODES-001 supersedes the earlier candidate-only status for ICP-1 public code strings, additive code compatibility, 1-based source line/byte-column presentation and deterministic one-per-SCC call-cycle grouping. The accepted lexer/parser contracts also settle the ICP-1 no-recovery boundary: one lexical error at the first unsupported byte stops lexing; one parser error stops parsing without partial AST or downstream semantic execution.

This proposal remains non-normative for message catalogue/localization/renderer, source excerpts, display columns/tab expansion, external UTF-16/LSP conversion, independent-error precedence, exact duplicate-event suppression identity and full CYR-DOC-0008 recovery/replacement. No diagnostic renderer or compiler producer implementation is claimed.