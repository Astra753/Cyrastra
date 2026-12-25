# Cyrastra — SourceSpan & Byte-Coordinate Boundary Audit — 2026-12-23

**Status:** Non-normative Stage 0 implementation audit.
**Branch:** `develop`
**Audited baseline:** `7d7012d8239be0181d954011eb14538016341356`
**Scope:** `SourceSpan`, `SourceFile`, `SourceManager`, session span validation, diagnostic storage and the corresponding unit tests.

## 1. Executive result

No arithmetic defect was found in the inspected half-open span operations or LF-based line-index lookup. The implementation is consistently byte-oriented. It does not currently provide UTF-8 validation, Unicode scalar columns, display columns, tab expansion, source-line rendering or a diagnostic formatter.

One API ambiguity was confirmed: `SourceFile::slice()` returns an empty `string_view` both for a valid empty range and for an invalid/foreign range. Callers must use `contains()` to distinguish those cases. This is safe in the reviewed call paths but should not be mistaken for a validated-result API.

No C++ change was made. No source-language or diagnostic authority is inferred.

## 2. Confirmed coordinate contract

### 2.1 SourceSpan

- Represents a half-open byte range `[begin, end)`.
- `is_well_formed()` checks that SourceId is valid and `begin <= end`.
- It cannot establish the upper bound because it has no SourceFile.
- `size()` returns `end - begin` for ordered bounds and zero for a reversed range.
- Actual file membership and upper-bound validation are provided by `SourceFile::contains()`.

Therefore, `SourceSpan::is_well_formed()` is a structural check, not proof that the span belongs to a particular file or lies inside it.

### 2.2 SourceFile::contains and slice

- `contains()` requires matching SourceId, ordered bounds and `end <= text.size()`.
- Empty ranges are valid when their offset is within `[0, size]`, including EOF.
- `slice()` returns the corresponding bytes for a contained span.
- Invalid, foreign and valid empty spans can all yield an empty view from `slice()`; callers must check `contains()` when validity matters.

The session-aware AST and diagnostic entry points perform the required source lookup and containment check before accepting spans.

### 2.3 Line indexing

- The line-start table begins with byte offset zero.
- A new line start is added after every byte equal to LF (`'\n'`).
- `line_index(offset)` accepts offsets from zero through `text.size()`, inclusive.
- An offset greater than file size returns `size_t(-1)`.
- The returned line index is zero-based.
- A trailing LF creates a final empty line whose start is EOF.
- CRLF is effectively split at LF; the CR byte remains part of the preceding line's byte range.
- A lone CR does not create a new line in this implementation.

These are observations about current Stage 0 behavior, not an approved language-level newline policy.

## 3. Findings

### COORD-01 — Byte offsets are explicit; character/display columns are absent

SourceSpan and line_index use byte offsets. No UTF-8 decoding, malformed-sequence validation, Unicode scalar counting, grapheme segmentation, tab expansion or terminal/editor display-width calculation exists in this layer.

**Disposition:** Keep byte offsets as the internal storage coordinate. Do not silently reinterpret them as user-visible columns. A future diagnostic presentation layer needs an explicit conversion policy and source-encoding authority.

### COORD-02 — LF is the only line-index delimiter

The implementation recognizes LF. CRLF works by virtue of its LF byte; CR remains in the previous line. A lone CR is not recognized as a line break.

**Disposition:** Record as implementation behavior only. The accepted source text/lexical authority must choose newline normalization and accepted line-ending forms before the compiler promises cross-platform source-coordinate behavior.

### COORD-03 — EOF and trailing-newline behavior is internally consistent

Offsets at EOF are valid. If the file ends in LF, the line-start table contains an additional entry at EOF, representing the empty final line. Empty files have one line start at zero and accept offset zero.

**Disposition:** No correction identified. Preserve tests for these cases when the source-coordinate contract is expanded.

### COORD-04 — slice() result conflates invalid and valid-empty spans

Both a valid empty span and an invalid span return an empty string_view. The distinction remains available through `contains()`, and current session-aware entry points validate before storing spans.

**Disposition:** Not a demonstrated defect in current call paths. If future callers need a single-operation checked slice, consider an explicit optional/result return in a separately reviewed API change. Do not change the public API without a concrete consumer and tests.

### COORD-05 — SourceSpan structural validity is not file-bounds validity

`is_well_formed()` cannot check source ownership or the file's upper bound. Only `SourceFile::contains()` can do that.

**Disposition:** Keep the distinction explicit in API documentation and review. Consumers must not treat `is_well_formed()` alone as sufficient validation.

### COORD-06 — No diagnostic coordinate presentation contract exists

Diagnostic records preserve a SourceSpan but do not render line/column, source excerpts, carets, Unicode display width or related locations.

**Disposition:** GA-16 and the source encoding/lexical authorities must define the producer and presentation contracts. Do not add a renderer that guesses columns or newline normalization.

## 4. Test coverage assessment

Current tests cover:
- valid byte slicing;
- valid empty slicing;
- out-of-range and invalid-source slicing;
- basic LF line-index boundaries;
- EOF after a trailing LF;
- out-of-file line-index rejection;
- session rejection of foreign and out-of-range diagnostic spans.

Coverage gaps:
- empty-file line index and zero-length EOF span;
- a file without a trailing LF;
- explicit CRLF observation;
- multibyte UTF-8 byte offsets without claiming character-column semantics;
- reversed span bounds;
- valid empty span versus invalid span through `contains()`.

These are candidate Stage 0 unit tests. They do not authorize a source grammar, Unicode identifier policy or diagnostic display-column rule. No tests were added in this audit because the current task was contract review and the new cases should be grouped with a deliberate test-only change.

## 5. Required follow-up

1. Keep SourceSpan byte-based and half-open.
2. Resolve source encoding and newline acceptance through the source/lexical authority.
3. Define conversion from byte offset to user-facing line/column separately from storage coordinates.
4. Define diagnostic rendering and stable location presentation under GA-16.
5. If a checked slice API is needed, introduce it only with a real frontend/diagnostic consumer.
6. Do not introduce Unicode normalization, grapheme logic or display-width dependencies into SourceFile storage.

## 6. Status

- Span arithmetic: no defect found.
- File-bound validation: present in SourceFile/session boundaries.
- Line indexing: LF-based, byte-oriented.
- UTF-8 validation and display columns: not implemented.
- Diagnostic renderer: not implemented.
- C++ correction: none.
- AUTH-01, Gate A and Gate B: remain Open.
- Compiler milestone progress: remains 1/10 (10%).

## 7. Changelog

- **2026-12-23:** Completed SourceSpan/byte-coordinate boundary audit; recorded COORD-01…COORD-06. No code, language authority or gate status changed.


## 8. Current source-byte and newline authority reconciliation — 2026-12-25

CYR-DEC-P1-01-LEX-001 and CYR-SPEC-P1-01 v0.12.0 §5.6 now accept for ICP-1:
- ASCII-only source bytes; all bytes >= 0x80 (including BOM and non-ASCII UTF-8) are rejected, and original bytes are preserved;
- LF and CRLF accepted; CRLF is one logical line break; standalone CR rejected;
- SP, HT, LF and CRLF are accepted whitespace;
- canonical spans remain half-open byte ranges into the immutable original buffer.

This does not change the audited Stage 0 implementation observations: line indexing is LF-based, CRLF works through its LF byte, and CR remains in the preceding raw line range. The accepted language contract treats CRLF as one logical line break; future line/column presentation must honor that without rewriting bytes or changing canonical spans.

User-facing line/column conversion, tab expansion, editor/terminal display width, source excerpts, Unicode/full UTF-8 support and diagnostic rendering remain Open. No source-coordinate implementation change or Lexer/Parser authorization is claimed.

## 9. Current GA-16 source line/byte-column presentation reconciliation — 2026-12-25

The canonical SourceSpan remains a half-open byte range into the immutable original buffer. CYR-DEC-GA16-DIAGNOSTIC-CODES-001 now accepts derived 1-based logical line and 1-based source-byte column for ICP-1. LF and CRLF each advance one logical line; CRLF's next line begins after LF. Tabs count as one source byte column. EOF maps to the insertion position after the last source byte on the final logical line.

Terminal/editor display columns, tab-stop expansion, source excerpts/carets, Unicode columns and external UTF-16/LSP conversion remain Open. This is a presentation-coordinate contract only; the audited Stage 0 byte-span and LF-based line-index implementation has not thereby been extended or declared conforming to the new presentation policy. No renderer implementation is claimed.