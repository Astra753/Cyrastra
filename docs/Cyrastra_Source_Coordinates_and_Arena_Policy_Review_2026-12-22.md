# Source coordinate and Arena policy review

**Date:** 2026-12-22  
**Branch:** `develop`  
**Status:** Review findings; policy decisions remain open. No source-coordinate or Arena behavior changed by this note.

## 1. SourceFile behavior observed

The current `SourceFile` stores source text unchanged and indexes line starts only after byte value LF (`'\\n'`). `SourceSpan` ranges and `line_index` are byte-based. `line_index(offset)` accepts offsets from zero through `size()` and returns a zero-based line index; it does not calculate a character or display column.

Consequences of the current implementation:

- LF is recognized as a line separator.
- CRLF is effectively treated as one line break because the index advances after LF; the preceding CR remains part of the preceding line's byte range.
- A standalone CR is not recognized as a line break.
- UTF-8 BOM bytes, if present, remain in source text and count toward byte offsets.
- UTF-8 multibyte sequences count as multiple byte offsets; no Unicode scalar or display-column mapping exists.

These are observations of current behavior, not an accepted language/tooling policy.

## 2. Decisions required before stable diagnostics

Do not silently normalize source text: doing so would change byte offsets and invalidate the direct relationship between spans and the original source buffer. Before defining diagnostic columns or lexer positions, the project should explicitly decide:

1. Whether accepted source encoding is UTF-8 only, and whether malformed UTF-8 is rejected or preserved for diagnostics.
2. Whether an initial UTF-8 BOM is accepted, ignored semantically while retained in the buffer, or rejected.
3. Whether line endings LF, CRLF and standalone CR are all recognized, or whether the source format is constrained.
4. Whether internal coordinates remain byte offsets (recommended for stable slicing) and how user-facing columns are computed: bytes, Unicode scalar values, or display cells.
5. Whether tabs affect display columns and, if so, which tab-stop policy applies.

A robust separation is to preserve original bytes and byte-based spans, while maintaining a separate line/column presentation mapping. This is a design option, not an accepted decision.

## 3. Arena contract review

The current Arena is intentionally monotonic and accepts only trivially destructible types. It rejects invalid alignment for raw allocations; object construction exceptions can consume monotonic capacity until reset. This is internally consistent for compilation-lifetime records, but it does not support direct storage of future AST payloads that require destruction.

Before introducing non-trivial grammar-dependent nodes, choose explicitly among:
- trivial arena records plus separately owned side tables;
- a destructor-aware arena with a defined destruction order;
- a separate allocator/storage domain for non-trivial payloads.

Do not weaken the current static assertion as an incidental implementation detail. The choice must account for references between nodes, exception safety, reset behavior and diagnostic/source lifetime.

## 4. Verification relationship

The diagnostic provenance implementation is recorded separately in `Cyrastra_Stage0_Diagnostic_Provenance_Verification_2026-12-22.md`. Its Stage 0 workflow passed for code commit `24d09acd390cf44a487ff3886ff62518bf1515f5`. This review note makes no claim that the source encoding, newline, column, or non-trivial payload policies have been resolved or tested.

Gate A and Gate B remain open. No Lexer or Parser implementation is authorized by this review.
