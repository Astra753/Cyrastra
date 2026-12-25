# CYR-DEC-P1-01-LEX-001 — ICP-1 Bounded Lexical Profile

**Date:** 2026-12-25  
**Version:** 0.1.0  
**Status:** Accepted within ICP-1/P1-01; explicitly deferred presentation and parser-recovery subcontracts remain Open  
**Branch:** `develop`  
**Authority:** Delegated technical-decision authority. Reconciled against CYR-SPEC-P1-01 v0.11.0, Grammar Candidate v0.1.4, the bounded grammar approval draft, the seven-production closure audit, the Gate A sequencing matrix, the SourceSpan byte-coordinate audit, GA-14 and GA-16 decisions.

## 1. Decision summary

This decision accepts a deliberately small, deterministic lexical profile for ICP-1. It does not define the full Cyrastra lexer, Unicode identifier policy, editor presentation conventions, parser recovery, or concrete parser grammar. The token inventory below is normative only after it is incorporated into the next CYR-SPEC-P1-01 version; it does not itself close Gate A or authorize Lexer/Parser implementation.

## 2. LEX-01 — source-byte repertoire

- The admitted ICP-1 source-byte repertoire is ASCII, bytes `0x00–0x7F`, subject to the explicit control-character and token rules below.
- Bytes `0x80–0xFF` are outside the profile and are rejected. This includes valid non-ASCII UTF-8 sequences, malformed UTF-8 byte sequences and the UTF-8 BOM byte sequence. The lexer does not normalize, strip, decode or silently skip them.
- This is a first-profile restriction, not a decision against UTF-8 or Unicode support in the full language.
- The original source byte buffer is preserved unchanged; no newline normalization or byte rewriting occurs.

## 3. LEX-02 — BOM

No byte-order mark is admitted. A UTF-8 BOM at offset zero is rejected as out-of-profile source bytes; it is not stripped. A BOM-like non-ASCII sequence elsewhere is rejected by the same rule. The diagnostic span identifies the first unsupported byte; lexical processing stops at that point.

## 4. LEX-03 — line endings

- LF (`0x0A`) is an accepted line break.
- CRLF (`0x0D 0x0A`) is accepted and represents one logical line break.
- A CR (`0x0D`) not immediately followed by LF is rejected.
- No newline normalization is performed. Canonical source spans remain byte offsets into the original buffer.
- The current Stage 0 line-index implementation's LF-based behavior is an implementation observation, not authority to reinterpret CR as a standalone line break. A future source-location presentation layer must account for the accepted CRLF pair without changing stored byte spans.

## 5. LEX-04/05 — canonical coordinates and tabs

- Canonical token and diagnostic spans are half-open byte ranges `[start,end)` into the immutable original source buffer, consistent with GA-16.
- Because the admitted source repertoire is ASCII, byte offsets also count admitted source characters; this does not establish a general Unicode column model.
- Horizontal tab (`0x09`) is accepted as whitespace. Tab expansion, visual columns, terminal/editor display width and line/column rendering remain Open.
- No user-facing column number may be inferred directly from a byte offset or tab count without a separately approved presentation contract.

## 6. LEX-06/07 — identifiers and keywords

- Identifier start: ASCII letters `A–Z`, `a–z`, or underscore `_`.
- Identifier continuation: ASCII letters, digits `0–9`, or underscore `_`.
- No leading digit is permitted.
- Identifier comparison is exact byte equality and case-sensitive. No case folding or Unicode normalization is performed.
- Reserved words are exactly: `function`, `returns`, `return`, `Int64`.
- Keyword recognition occurs after consuming the maximal identifier token. Only an exact full-token match becomes a keyword; keyword prefixes/suffixes remain identifiers (for example, `function2` is one identifier).
- Case variants such as `Function` and `int64` are identifiers, not keywords. Whether such identifiers are legal in a particular declaration/reference position is governed by the grammar and GA-14.
- No contextual keywords or escaped identifiers are admitted.

## 7. LEX-08 — whitespace and comments

Accepted insignificant whitespace is limited to:
- ASCII space (`0x20`);
- horizontal tab (`0x09`);
- LF (`0x0A`);
- CRLF (`0x0D 0x0A`).

No other control byte is whitespace. In particular, NUL, vertical tab, form feed and standalone CR are rejected.

Comments are not admitted in ICP-1. No line-comment, block-comment, nested-comment or documentation-comment introducer is recognized. Their introducer bytes are ordinary unsupported lexical input and cause rejection; they are never silently discarded.

## 8. LEX-09/10 — punctuation, separators and excluded token families

The complete admitted punctuation inventory is:
- left/right parenthesis: `(`, `)`;
- left/right brace: `{`, `}`;
- comma: `,`;
- colon: `:`.

There is no semicolon token. The one-return function-body profile uses the closing brace as the boundary after its sole return statement; this does not establish a full-language statement-termination rule.

Integer/float literals, string/character literals, operators, assignment tokens, member/index punctuation, generic delimiters, attributes, visibility modifiers and every other punctuation/token family are excluded from ICP-1. Their bytes are rejected rather than tokenized as permissive catch-all tokens. The exact semantic exclusions continue to be governed by GA-03/GA-12/GA-15.

## 9. LEX-11 — invalid input and EOF

- On the first byte outside the admitted lexical inventory, the lexer emits one structured lexical error with a half-open byte span identifying the first offending byte, then stops the lexical phase.
- No token is fabricated for unsupported input. No parser invocation or parser recovery follows a lexical failure. No COFF object may be emitted.
- This fail-fast rule is deterministic and deliberately avoids an unapproved lexical recovery strategy. It does not define parser recovery after syntactically invalid but lexically valid tokens.
- EOF is an implicit terminal event, not a source-spelled token. At byte offset `N`, EOF has the zero-width span `[N,N)`. The final identifier/punctuation token is completed before EOF is reported.
- An empty byte buffer reaches EOF normally at `[0,0)`; whether an empty compilation unit is a valid P1-01 source unit remains Open under GR-AUD-007 and is not decided here.
- Public diagnostic code allocation, localization, rendering, independent-error precedence and parser recovery remain governed by the open GA-16 subcontracts.

## 10. Explicitly deferred

This decision does not close:
- the seven complete parser productions, concrete EBNF integration, grammar ambiguity or parser recovery;
- empty-source-unit validity;
- user-facing line/column and display-coordinate conversion, tab expansion and source excerpt rendering;
- Unicode identifiers, non-ASCII whitespace, normalization, escaped identifiers and full UTF-8 source support;
- stable public diagnostic codes, localization, multi-error recovery and cascade policy;
- GA-05 D09 Place/Cleanup proof issuance and concrete D11/D12 contracts;
- Gate B CFG/effect/IR/VLU/ABI/Smart Passing contracts.

## 11. Conformance coverage required

Add blocked lexical scenarios for:
- ASCII identifier boundaries, leading digits, underscore and maximal munch;
- exact reserved words and case variants;
- accepted punctuation and rejection of semicolons/other punctuation;
- accepted SP/HT/LF/CRLF and rejection of bare CR/other controls;
- comment introducer rejection;
- non-ASCII bytes, malformed byte sequences and BOM rejection at source start and elsewhere;
- first-invalid-byte fail-fast behavior and parser suppression;
- implicit EOF and zero-width EOF span, including empty input without deciding parse validity;
- no newline normalization and preservation of original byte offsets.

All scenarios remain design-only until concrete grammar approval, Gate A closure, implementation authorization and executable tests.

## 12. Status effect

LEX-01, LEX-02, LEX-03, the internal-coordinate part of LEX-04, lexical tab acceptance under LEX-05, LEX-06, LEX-07, LEX-08, LEX-09, LEX-10 and the minimum fail-fast/EOF portion of LEX-11 are Accepted within ICP-1. User-facing coordinate presentation, tab display width, parser recovery and the GA-16 subcontracts listed above remain Open. Gate A and Gate B remain Open. No Lexer/Parser implementation is authorized.

