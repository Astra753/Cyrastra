# Cyrastra — Compilation Session & Frontend Infrastructure Audit — 2026-12-23

**Status:** Non-normative implementation/repository audit. No source-language rule, owner decision, gate closure or frontend implementation authorization.
**Branch:** develop

## 1. Scope

Reviewed the current implementations and tests for:
- `CompilationSession` and `FrontendInvocation`;
- `SourceManager` and immutable `SourceFile` storage;
- session-level and standalone diagnostic handling;
- Stage 0 driver behavior;
- CMake test configuration and the latest Stage 0 CI run.

This audit assesses infrastructure readiness only. It does not infer module, import, package, grammar, name-resolution or compilation semantics.

## 2. Current ownership model

`CompilationSession` owns one `SourceManager`, one `DiagnosticEngine`, and a vector of individually heap-allocated `FrontendInvocation` objects. Heap allocation behind `unique_ptr` preserves invocation object addresses when the owning vector grows. Each invocation owns its generic `AstContext` and `NameTable`, and stores a non-owning reference to the session's source manager.

The implementation is deliberately non-copyable/non-movable at the session and invocation boundaries. Source IDs include a manager identity, so equal local indices from different sessions are not interchangeable. `create_node_header` validates source-manager membership and byte-range containment before registering an AST header. The session's span-aware diagnostic entry point applies the same provenance/range check.

These are sound foundational safeguards for isolated compilation sessions. They do not yet define the lifetime, snapshot or invalidation contract of a real frontend pipeline.

## 3. Findings

### CSI-01 — Session/invocation lifetime boundary is sound for current ownership

**Evidence:** invocations are owned by `unique_ptr`; sessions and invocations cannot be moved; invocation stores a reference to the session SourceManager. Tests verify stable invocation addresses as the owner vector grows and isolation across sessions.

**Disposition:** No defect found in the current lifetime model. Preserve this boundary unless a later ownership design explicitly replaces it.

### CSI-02 — One invocation is not yet a defined module or project compilation unit

The current API permits multiple invocations sharing one session SourceManager and DiagnosticEngine, but it does not define what an invocation represents: one source file, one module, one frontend pass execution, or a retry. There is no module identity, source-to-module membership, import/dependency graph, declaration inventory, compilation-unit ordering or project-wide semantic context.

**Action:** Do not equate `FrontendInvocation` with a language module. First approve module/import semantics and decide the invocation granularity, module graph ownership and project-level context. Multiple source files can currently be stored, but no multi-file compilation behavior exists.

### CSI-03 — Shared SourceManager is mutable while invocations retain references to it

Sources can be added after an invocation is created. Existing SourceFile objects remain stable because the manager stores them behind `unique_ptr`, and files are immutable after insertion. However, the current API has no frozen source-set snapshot, revision token, content identity or explicit rule for whether a running invocation may observe later-added files.

**Action:** Before parallel or incremental frontend work, define an immutable source-set snapshot (or equivalent explicit revision contract), source content identity, and invocation-to-snapshot binding. Do not retrofit a guessed snapshot API now; this overlaps the open 0086/VLU and module-context contracts.

### CSI-04 — Diagnostics are session-global, with no phase/invocation attribution

The DiagnosticEngine preserves insertion order and counts error/fatal severities. Span-bearing reports through CompilationSession validate source provenance. Diagnostics themselves carry no producer phase, invocation identity, stable sequence key, snapshot identity or structured related locations in the inspected interface.

The raw DiagnosticEngine overload accepting SourceSpan does not validate provenance; this is a lower-level API and currently used directly in its standalone unit test. The session wrapper is the validated path.

**Action:** Keep the low-level engine generic, but define diagnostic ownership, producer attribution, deterministic ordering, deduplication/cascade policy and snapshot freshness under the diagnostic authority (GA-16 / CYR-DOC-0008). Do not assume vector insertion order is a final deterministic cross-phase ordering policy.

### CSI-05 — Clearing diagnostics is record deletion, not invocation reset

`clear_diagnostics()` clears only diagnostic records and the error count. It intentionally leaves sources and all invocation AST/name state intact. This is tested. Consequently it must not be used as a general “reset compilation” operation or to imply that semantic results have been invalidated/recomputed.

**Action:** Preserve the narrow documented behavior. Define explicit invocation/session lifecycle and reset semantics before adding retries, incremental rebuild or reusable pass state.

### CSI-06 — No explicit multi-file or parallel-compilation contract

Separate sessions are isolated, but no concurrency guarantees are documented for mutating one session, adding sources while passes run, reporting diagnostics concurrently, or sharing an invocation. The global SourceManager identity allocator is atomic; that does not make the owned session containers thread-safe.

**Action:** Treat one session as single-owner/single-threaded unless and until a concurrency contract is approved and implemented. Parallel compilations should use separate sessions at present. Any future parallel passes need explicit synchronization or immutable snapshot handoffs, deterministic diagnostics and race-focused tests.

### CSI-07 — Source identity and storage are stable, but source decoding/coordinates remain incomplete

SourceFile owns immutable byte text and precomputes LF-based line starts. Spans are byte ranges. The current model does not decode UTF-8, reject malformed encoding, map display columns, define tab width, or settle BOM and CR-only newline policy. CRLF line separation works through LF counting, but the preceding CR remains part of the preceding line's byte content.

**Action:** Do not change coordinate semantics until the source encoding/coordinate authority is accepted. Later diagnostics must distinguish byte offsets from user-visible columns.

### CSI-08 — CLI extra-argument diagnostic used escaped backslash-n text

The driver emitted literal `\\n` sequences in the extra-argument error branch, unlike the unknown-option branch which emitted real line endings.

**Correction:** Replaced the escaped text with actual newline escapes in `src/driver/main.cpp`. This is a presentation-only Stage 0 correction and does not change accepted arguments, exit status or language behavior. A Stage 0 CI run is required to verify the change.

## 4. Test coverage assessment

Existing tests cover:
- independent source and diagnostic state across sessions;
- cross-session SourceId rejection;
- out-of-range span rejection before AST registration;
- stable invocation addresses as the owner vector grows;
- per-invocation AST/name-table isolation;
- shared session source storage across invocations;
- source-span diagnostic validation;
- clearing diagnostics without destroying source/AST state.

Missing tests/contracts include:
- explicit behavior when a source is added after invocation creation;
- source-set snapshot/revision semantics;
- invocation identity and intended granularity;
- module/source membership and dependency ordering;
- deterministic diagnostics across multiple producers;
- concurrent access policy (including tests proving unsupported operations are not accidentally relied upon);
- source decoding, malformed UTF-8, BOM, CR-only newline and display-column behavior;
- explicit lifecycle/retry/reset semantics.

These are not all immediate test tasks: several depend on owner decisions and must not be implemented by guessing.

## 5. CI status

Stage 0 workflow #125 for code commit `cd0df10c08afa942e6a62c9f9a8ae7f66e9d941c` completed successfully. It validates the CMake test-option correction on the bootstrap code. The CLI newline correction in this audit is a later commit and is not covered by that run. A new Stage 0 run must validate the corrected driver.

## 6. Required boundaries and next sequence

1. Preserve current session ownership and cross-session identity checks.
2. Resolve AUTH-01 and the Gate A source grammar/type/semantic profile before frontend implementation.
3. Close module/import semantics and decide invocation granularity before treating invocations as modules.
4. Close source snapshot/revision and evidence freshness contracts with CYR-DOC-0086/VLU owners.
5. Close GA-16 diagnostic producer, provenance, ordering and recovery policy.
6. Define concurrency only when parallel compilation/pass execution is actually designed; current session mutation is not established as thread-safe.
7. Only after Gate A/Gate B closure, implement approved lexer/parser/frontend/IR stages and their conformance fixtures.

## 7. Status

- Session/source/diagnostic foundational infrastructure: implemented and covered by Stage 0 tests.
- Multi-file storage: possible at the SourceManager level.
- Multi-file/module compilation: not implemented.
- Parallel mutation of a session: not supported by an established contract.
- Snapshot-bound frontend/VLU: not implemented.
- Source decoding and display coordinates: not implemented.
- CLI newline defect: corrected; pending Stage 0 CI.
- Gate A / Gate B: remain Open.
- Compiler milestone progress: remains 1/10 (10%).

## 8. Changelog

- **2026-12-23:** Audited session/invocation/source/diagnostic ownership and tests; recorded CSI-01…CSI-08. Corrected the Stage 0 extra-argument diagnostic line endings. No language authority or gate decision changed.
