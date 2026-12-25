# Cyrastra — ICP-1 Public Diagnostic Codes, Byte Coordinates and Cycle Grouping Decision

**Decision ID:** CYR-DEC-GA16-DIAGNOSTIC-CODES-001  
**Date:** 2026-12-25  
**Authority:** Project technical decision under the owner's explicit delegation to accept verified, bounded engineering decisions  
**Scope:** GA-16; ICP-1/P1-01 only  
**Status:** Accepted bounded diagnostic code registry, source-byte location presentation and call-cycle grouping; message localization/rendering and independent-error precedence remain Open  
**Branch:** develop

## 1. Decision summary

Accept for ICP-1:
1. stable public diagnostic code strings listed in §2;
2. code immutability and additive compatibility policy;
3. derived 1-based source line and 1-based source-byte column alongside canonical byte spans;
4. one cycle diagnostic per strongly connected component (SCC), with deterministic primary/related edge selection;
5. exact alignment with the accepted lexer and parser fail-fast boundaries: no lexical recovery and no parser recovery;
6. continued separation between user-source diagnostics and internal compiler failures.

This decision does not recover or replace the full historical CYR-DOC-0008. It is a bounded ICP-1 subcontract supplement to CYR-DEC-GA14-GA15-GA16-001.

## 2. Stable ICP-1 diagnostic code registry

Codes are stable machine-readable identifiers, independent of message text, locale, renderer or numeric severity. Codes are case-sensitive ASCII strings and are never reused for a different meaning.

| Code | Producing phase | Meaning |
|---|---|---|
| CYR-P1-LEX-001 | Lexer | First unsupported source byte in the ICP-1 ASCII-only lexical profile |
| CYR-P1-PAR-001 | Parser | Unexpected present token where a different grammar token/production is required |
| CYR-P1-PAR-002 | Parser | Required token/production is missing at EOF |
| CYR-P1-DECL-001 | Declaration collection | Duplicate function declaration in the one source-unit function namespace |
| CYR-P1-DECL-002 | Declaration collection | Duplicate parameter declaration in one function's parameter namespace |
| CYR-P1-RES-001 | Name resolution | Unresolved same-unit function reference |
| CYR-P1-RES-002 | Name resolution | Unresolved parameter reference in the containing function |
| CYR-P1-PROF-001 | Profile validation | Source construct or declaration form is outside the accepted ICP-1 profile |
| CYR-P1-PROF-002 | Profile validation | Unsupported visibility/linkage/import/cross-unit source form |
| CYR-P1-CALL-001 | Call validation | Direct-call arity mismatch |
| CYR-P1-CALL-002 | Call-graph validation | Recursive call cycle; exactly one diagnostic per rejected SCC |
| CYR-P1-TYPE-001 | Type checking | Unsupported or non-canonical source type |
| CYR-P1-TYPE-002 | Type checking | Direct-call argument source type mismatch |
| CYR-P1-TYPE-003 | Type checking | Return operand source type mismatch |

The registry is closed for the currently accepted ICP-1 failure categories. A newly admitted source construct or distinct failure category requires an additive code decision before implementation. Internal compiler invariant failures, stale/foreign proof handles, invalid producer results and infrastructure/tool failures are not assigned user-source codes by this registry; they remain separately classified internal failures.

### 2.1 Compatibility

- A published code string is never renamed, renumbered, deleted or reused for a different semantic category.
- New codes are additive.
- A materially changed diagnostic meaning receives a new code; the old code remains historical.
- Localized wording is not part of code identity or compatibility.
- Message parameters are structured values; producers do not construct localized prose or use message text for deduplication.
- No numeric code allocation is required for ICP-1.

## 3. Source location presentation

Canonical spans remain half-open byte ranges [start,end) into the immutable original ASCII source buffer and remain bound to the exact source snapshot.

For the bounded ICP-1 presentation location:
- line is 1-based;
- byte_column is 1-based within the logical source line;
- LF and CRLF each advance exactly one logical line;
- CRLF is treated as one newline; the next line begins after the LF byte;
- tabs count as one source byte column, not an expanded display column;
- EOF at byte offset N maps to the final logical line and the insertion byte-column after the last source byte on that line;
- byte spans remain authoritative; line/byte-column values are derived and never replace them.

This decision does not define terminal/editor display columns, tab-stop expansion, source excerpts/carets, Unicode columns or UTF-16/LSP conversion. Non-ASCII source bytes are already rejected by the accepted ICP-1 lexical profile; no Unicode display-width behavior is promised.

## 4. Call-cycle diagnostic grouping

For the complete resolved same-unit call graph:
- emit exactly one CYR-P1-CALL-002 diagnostic per cyclic strongly connected component;
- a component is cyclic if it contains more than one function or a self-edge;
- choose the primary call edge as the internal SCC edge with the lexicographically smallest tuple (primary_span.start, primary_span.end, caller_declaration_span.start, callee_declaration_span.start);
- attach every other internal SCC call edge as a related location, ordered by the same tuple;
- attach participating function declaration spans as related locations after call-edge locations, ordered by declaration span (start,end);
- do not enumerate elementary cycles; this prevents exponential/unbounded diagnostic output for one SCC;
- if the graph is incomplete, unresolved, stale or foreign, do not claim a cycle result; report the owning earlier failure and fail closed.

All selected locations are source spans from the same exact snapshot. No message wording, hash iteration or traversal order participates in primary-edge or related-location selection.

## 5. Recovery, barriers and artifact gating

The accepted ICP-1 lexer and grammar decisions take precedence over generic recovery language in earlier diagnostic proposals:
- the first unsupported source byte produces one CYR-P1-LEX-001 and terminates lexing; parser is not invoked;
- the first parser syntax error produces one CYR-P1-PAR-001 or CYR-P1-PAR-002 and terminates parsing;
- parser recovery, token insertion/deletion, synchronization, partial AST publication and downstream semantic passes after a parser error are not permitted in ICP-1;
- semantic phases may continue only over independent, valid subjects when their contracts explicitly permit it; invalid declarations/bindings never become valid candidates;
- dependent diagnostics are suppressed when their required input is already invalid or unknown;
- any source diagnostic or failed required semantic proof suppresses P1-01 COFF object emission;
- internal compiler failures remain distinct from user-source diagnostics and must not be disguised as source errors.

This section does not settle a global precedence policy among independent source errors produced by different valid semantic subjects.

## 6. Deterministic output ordering

Retain the accepted minimum key:
1. primary span start;
2. primary span end;
3. producer phase rank;
4. stable diagnostic code;
5. stable related semantic identity where one exists.

Related locations are internally ordered by the owning diagnostic rule. Message text, locale, allocation address, hash order, thread scheduling and filesystem enumeration never participate.

Independent-error precedence, exact duplicate-event suppression key and message parameter schemas remain Open. No diagnostic may be deduplicated by localized or rendered text.

## 7. Still Open

- message catalogue, localization and renderer formatting;
- source excerpt/caret rendering;
- display-column and tab-stop policy;
- external UTF-16/LSP coordinate conversion;
- independent-error precedence across valid semantic subjects/phases;
- exact duplicate-event suppression identity;
- full CYR-DOC-0008 recovery/replacement and general-language diagnostic taxonomy;
- future-profile warning/note severities and code families.

## 8. Required conformance coverage

Add blocked fixtures for:
- stable code independent of locale/message;
- additive code registry compatibility and no code reuse;
- first unsupported byte emits one lexical diagnostic and stops;
- parser emits one syntax diagnostic and stops without recovery;
- 1-based line/byte-column mapping for LF, CRLF, tabs and EOF;
- non-ASCII byte rejected without Unicode-column assumptions;
- one cycle diagnostic per SCC;
- deterministic primary edge and related edge ordering independent of graph traversal;
- incomplete/stale call graph cannot produce a cycle diagnostic;
- internal proof/producer failures never use user-source diagnostic codes;
- any source diagnostic or failed required proof prevents COFF object emission.

All fixtures remain Blocked until executable diagnostic producers/renderers and compiler-generated conformance exist.

## 9. Status

- Minimum structured deterministic fail-closed GA-16 contract: Accepted by CYR-DEC-GA14-GA15-GA16-001.
- Public ICP-1 code registry, byte line/column presentation, SCC grouping and no-recovery alignment: Accepted by this decision.
- Message localization/rendering, display columns/external coordinates and independent-error precedence: Open.
- Historical CYR-DOC-0008: source unavailable/unverified; not silently reconstructed.
- Gate A and Gate B: Open.
- Compiler implementation progress: 1/10 (10%).

## 10. Changelog

- **0.1.0 — 2026-12-25:** Accepts stable ICP-1 public diagnostic codes, derived source line/byte-column presentation, one-per-SCC cycle grouping and exact no-recovery alignment with accepted lexical/grammar boundaries. Localization/rendering and independent-error precedence remain Open.
