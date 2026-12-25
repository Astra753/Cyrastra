# Cyrastra — Diagnostic Subsystem Implementation Audit — 2026-12-23

**Status:** Non-normative Stage 0 implementation audit. No source-language rule, diagnostic authority, owner decision, gate closure, or frontend implementation authorization.
**Branch:** `develop`
**Scope:** `Diagnostic`, `DiagnosticEngine`, `CompilationSession` diagnostic boundary and current unit tests.

## 1. Executive result

The current diagnostic storage layer is deliberately small and internally consistent for Stage 0. It owns diagnostic code/message strings, stores an optional manager-qualified primary `SourceSpan`, preserves report insertion order, and counts `error` plus `fatal` as errors. Session-level reporting validates source ownership and byte-range containment before storing a primary span.

The layer is not yet a compiler diagnostic protocol. It has no stable diagnostic-code registry, producer/phase identity, secondary labels/related locations, notes attached to a parent diagnostic, fix-its, deterministic cross-producer ordering, source snapshot identity, renderer, or recovery/fatal-stop policy. These absences are readiness gaps, not defects against the current Stage 0 API.

No C++ code change is justified by this audit. In particular, do not add fields or enums that silently decide GA-16 or source-language diagnostic policy.

## 2. Reviewed implementation

- `include/cyrastra/diagnostics/diagnostic.hpp`
- `include/cyrastra/diagnostics/diagnostic_engine.hpp`
- `src/diagnostics/diagnostic_engine.cpp`
- `tests/unit/diagnostic_engine_test.cpp`
- `include/cyrastra/compiler/compilation_session.hpp`
- `src/compiler/compilation_session.cpp`
- Source/session/coordinate audits and current progress/roadmap records.

## 3. Confirmed properties

1. **Owned payload:** `Diagnostic` owns `code` and `message` as `std::string`; caller temporaries do not dangle after reporting.
2. **Optional source anchor:** diagnostics may be source-less, or carry one optional primary `SourceSpan`.
3. **Validated session boundary:** `CompilationSession::report_diagnostic(..., SourceSpan)` resolves the manager-qualified source ID and checks `SourceFile::contains` before storing the diagnostic. A foreign, unknown or out-of-range span is rejected with `false`.
4. **Unvalidated low-level boundary:** `DiagnosticEngine::report(..., SourceSpan)` stores a span without validating it because the engine has no `SourceManager`. It is a generic storage API, not a provenance-safe frontend sink.
5. **Insertion order:** records are appended to a vector. The current observable order is report-call order within that engine.
6. **Error accounting:** `error` and `fatal` increment `error_count`; `note` and `warning` do not. `has_errors()` is exactly `error_count != 0`.
7. **Clear semantics:** `clear()` removes records and resets the count; it does not touch source, AST, name or invocation state.
8. **Borrowed collection view:** `diagnostics()` returns a const reference to internal storage. References/iterators may be invalidated by a later report or clear, as documented.
9. **Tested behavior:** current unit tests cover insertion order/payload, primary span presence, severity counting, clear, and source-less diagnostics.

## 4. Findings

### DIAG-01 — Severity is a storage classification, not a recovery policy

The enum has `note`, `warning`, `error`, and `fatal`. Only the error counter behavior is defined. There is no rule that `fatal` terminates a phase, prevents later diagnostics, suppresses code generation, or aborts the process. Nor is there a warning policy or configurable warning promotion.

**Disposition:** Do not infer parser recovery, phase termination or emission policy from the enum. GA-16 and the compiler-driver contract must define those separately.

### DIAG-02 — Diagnostic codes are unconstrained strings

The engine accepts any string, including empty or duplicate codes. There is no central registry, namespace, stable-code guarantee, parameter schema, localization key or compatibility policy.

**Disposition:** Keep the storage layer generic for now. A code registry and stable identifiers belong to the approved diagnostic authority/GA-16 closure; do not invent code families in Stage 0.

### DIAG-03 — No producer or phase provenance is retained

A stored record does not identify whether it came from source loading, lexical analysis, parsing, name resolution, type checking, IR verification, backend lowering or the driver. It also has no invocation, snapshot, producer version or dependency identity.

**Disposition:** This prevents the current record from proving deterministic cross-phase ordering or freshness. Define producer attribution and evidence lifecycle in GA-16/CYR-DOC-0085/0086 before expanding the record.

### DIAG-04 — One primary span is insufficient for complete compiler diagnostics

The current model has at most one optional primary span. It cannot represent secondary labels, related declarations/references, a note attached to another diagnostic, a multi-span explanation, or a structured fix-it. Some driver/configuration errors legitimately have no source span.

**Disposition:** Record the gap, but do not add speculative vectors or fix-it types. Their ownership, source-snapshot lifetime, ordering and rendering semantics must be specified first.

### DIAG-05 — Insertion order is local, not a deterministic global ordering contract

The engine preserves the order in which callers report. This does not establish a stable order across independent producers, parallel phases, different hash/container iteration orders, or repeated builds. Same-session concurrency is not supported by the current design.

**Disposition:** Keep current single-owner behavior. GA-16 must define deterministic ordering keys and tie-breaking before parallel reporting or stable-output claims.

### DIAG-06 — Error count is a derived counter with no overflow or severity extensibility contract

The counter is incremented for `error` and `fatal` only. The implementation is straightforward, but the API does not specify saturation/overflow behavior, maximum diagnostic count, warning count, or future severity additions. No practical defect was demonstrated for current tests or normal Stage 0 usage.

**Disposition:** No premature counter redesign. Revisit limits and accounting when diagnostic volume, warning policy and driver exit semantics are specified.

### DIAG-07 — No renderer or source presentation layer exists

The engine stores byte spans but does not map them to line/column display positions, render source excerpts/carets, expand tabs, validate UTF-8, handle terminal width, or serialize machine-readable diagnostics. Existing line indexing is LF-based and byte-oriented; it is not a user-facing coordinate policy.

**Disposition:** Keep coordinate authority separate. A renderer must consume an approved source-coordinate/display policy and must not reinterpret byte offsets as Unicode columns.

### DIAG-08 — Recovery, cascade suppression and emission gating are absent

There is no representation of “fatal to this phase”, “recovered”, “suppressed cascade”, “incomplete analysis”, or “do not emit artifact”. The engine is only a record store plus an error counter.

**Disposition:** GA-16 and the frontend/driver contracts must define recovery boundaries, cascade suppression, whether later phases may run, and artifact-emission conditions. Do not infer these from `has_errors()` alone.

## 5. Test coverage assessment

Current tests demonstrate:
- report insertion order and basic payload retention;
- primary span storage;
- note/warning/error/fatal counting;
- source-less diagnostic acceptance;
- clear/reset of records and error count.

Missing coverage for any future contract includes:
- session wrapper rejects foreign source IDs and end offsets beyond file length (already covered before this follow-up);
- reversed-span rejection at the session diagnostic boundary and empty-file EOF-span acceptance (new tests added in commit `7c927f0e33dd1ab64893488d45f17e2f02ade31e`; Stage 0 CI verification pending);
- empty/duplicate diagnostic code policy;
- deterministic ordering across producer phases;
- related spans and note grouping;
- stable code registry/parameter payload;
- source snapshot lifetime after session destruction;
- recovery and artifact suppression behavior;
- renderer behavior for UTF-8, tabs, CRLF/CR, EOF and terminal output.

These are not all immediate test requests: many require owner-approved semantics first. Existing tests do not establish the missing policies.

## 6. Safe Stage 0 conclusions

- The current diagnostic store is suitable as a minimal infrastructure container.
- Session-level span validation is the correct safe entry point for source-anchored diagnostics in the current architecture.
- Low-level direct reporting with spans must remain understood as unchecked storage.
- The diagnostic vector is not a detached snapshot and must not outlive its engine/session.
- `fatal` is currently only counted as an error; it is not an abort directive.
- Report order is call order, not a reproducible multi-producer ordering guarantee.
- No lexer/parser, semantic frontend or IR diagnostic producer exists yet.
- No source diagnostic code taxonomy or presentation contract is accepted.

## 7. Required closure sequence

1. Resolve AUTH-01 and the bounded source grammar/lexical authority.
2. Close GA-16 diagnostic identity, producer attribution, source provenance, ordering, severity/recovery, related locations and artifact-emission policy.
3. Align diagnostic lifetime with CYR-DOC-0086 source snapshot/session identity.
4. Align phase ownership and diagnostic production with CYR-DOC-0085.
5. Approve byte/line/display coordinate policy before implementing source excerpts or columns.
6. Add conformance tests for the accepted diagnostic contract.
7. Only then implement lexer/parser and semantic diagnostic producers.

## 8. Status

- Stage 0 diagnostic storage: implemented.
- Session-validated primary source spans: implemented.
- Stable diagnostic code registry: not implemented.
- Producer/phase/snapshot provenance: not implemented.
- Secondary labels, related notes and fix-its: not implemented.
- Deterministic multi-producer ordering: not implemented.
- Recovery/fatal-stop/emission policy: not implemented.
- Source renderer / machine-readable output: not implemented.
- AUTH-01, GA-16, Gate A and Gate B: remain Open.
- Compiler milestone progress: remains 1/10 (10%).
- C++ changes: none.

## 9. Changelog

- **2026-12-23:** Audited diagnostic storage, severity/error accounting, source-span validation boundary, ordering, provenance, presentation and test coverage. Recorded DIAG-01…DIAG-08. A follow-up added direct session-boundary tests for reversed diagnostic spans and a zero-length EOF span in an empty source; the tests are awaiting Stage 0 CI. No production C++ code, source-language authority, owner decision or gate status changed.

## 10. Current GA-16 contract reconciliation — 2026-12-25

The Stage 0 findings above remain valid implementation observations. CYR-DEC-GA16-DIAGNOSTIC-CODES-001 now supplies the bounded ICP-1 contract for stable public code strings, source line/byte-column presentation, SCC cycle grouping and fail-fast/no-recovery behavior. This acceptance does not change the Stage 0 implementation: the registry, producer/phase/snapshot provenance, related locations, deterministic global ordering and renderer are still not implemented by the audited storage layer.

Remaining Open design subcontracts include localized message catalogue/parameters, renderer/source excerpts, display columns/tab expansion, external UTF-16/LSP conversion, independent-error precedence, exact duplicate-event suppression identity and historical CYR-DOC-0008 recovery/replacement. No C++ implementation change is claimed by this audit addendum.