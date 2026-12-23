# Cyrastra Stage 0 Frontend Foundation — Code Audit

**Document ID:** CYR-AUDIT-STAGE0-FRONTEND-FOUNDATION  
**Version:** 0.1.0  
**Status:** Review audit; no source-language semantics approved  
**Branch:** `develop`  
**Audit date:** 2026-12-24  
**Scope:** Current C++20 bootstrap foundation and its unit-test surface

## 1. Scope and evidence

Reviewed the current `develop` versions of:

- `CMakeLists.txt`;
- `SourceFile`, `SourceManager`, `SourceSpan`, `SourceId`;
- `NameTable` and `NameId`;
- generic `AstContext`, `AstNodeHeader`, `AstNodeId`;
- `CompilationSession`, `FrontendInvocation`;
- `DiagnosticEngine`;
- Stage 0 driver;
- Arena;
- corresponding unit tests for source management, names, AST context, diagnostics, sessions and Arena;
- Stage 0 Windows workflow.

This is a code review of the present bootstrap substrate, not a proof of all repository files or a source-language implementation audit. No lexer, parser, type checker or Cyrastra-to-IR pipeline exists in the reviewed source inventory.

## 2. Executive result

**No release-blocking defect was identified in the intended Stage 0 usage paths reviewed.** The current foundation has useful isolation and lifetime properties:

- source IDs and AST/name IDs are context-qualified;
- source files are immutable after insertion;
- source spans are half-open byte ranges;
- frontend invocations own separate AST/name state while sharing session source storage;
- the AST substrate checks foreign IDs, cycles and malformed node headers;
- AST traversal is iterative and guarded against mutation through the context API;
- diagnostics are session-validated when reported through `CompilationSession`;
- Arena restricts stored objects to trivially destructible types;
- the driver explicitly identifies itself as a skeleton;
- compiler output is placed in `build/`, while the Stage 0 workflow uses `.cyrastra/dev-build/` for build/test artifacts.

The following contract gaps should be addressed before these primitives become the foundation of a real frontend.

## 3. Findings

### FND-01 — Low-level diagnostic reporting accepts unvalidated spans

**Severity:** Low; API-contract hardening

`CompilationSession::report_diagnostic(..., SourceSpan)` verifies source-manager membership and range containment before forwarding the record. The lower-level public `DiagnosticEngine::report(..., SourceSpan)` stores a span without validating it.

This is safe when callers use the session API, as the current integration path does. However, the low-level public API can store a foreign or out-of-range span.

**Recommendation:** before diagnostic producers proliferate, either make the unvalidated overload an explicitly trusted/internal API, or move span validation into a source-aware diagnostic facade. Keep the current session validation behavior.

### FND-02 — AST structural verification does not validate source membership/range

**Severity:** Low; boundary contract

`FrontendInvocation::create_node_header` validates that a span belongs to the session's SourceManager and lies within the corresponding file. Direct `AstContext::create_header` checks only that the SourceId is nonzero and the range is ordered. `AstContext::verify_structure` validates node IDs, headers and graph edges, but has no SourceManager from which to validate byte-range containment.

The supported `FrontendInvocation` path is protected. Direct use of `AstContext` can construct structurally valid nodes with foreign or out-of-range source spans.

**Recommendation:** keep direct AstContext construction as a low-level primitive and ensure production frontend code can only create nodes through the validated invocation boundary; alternatively inject a source-span validator when the AST context is constructed. Add a negative integration test at the chosen boundary.

### FND-03 — AST substrate permits shared children (DAG), not only a tree

**Severity:** Design decision required before typed AST schema

The AST context deliberately permits a child to have multiple parents; tests verify shared-child traversal visits it once. It rejects cycles but does not enforce single-parent ownership.

This is valid for a generic acyclic graph substrate. It is not automatically equivalent to a conventional syntax tree, where each syntax node usually has one structural parent.

**Recommendation:** retain the generic substrate, but require the future language-specific AST schema/verifier to define whether each node kind may be shared. Do not treat successful generic graph verification as proof of AST parent/child semantic validity.

### FND-04 — Source coordinates are byte-based; line/column and Unicode policy remain separate

**Severity:** Expected boundary; lexer/diagnostic prerequisite

`SourceSpan` uses half-open byte offsets and `SourceFile::line_index` returns a zero-based line index from byte offsets. It does not define Unicode scalar columns, UTF-16 columns, display columns, CRLF normalization, malformed UTF-8 policy or source-language identifier rules.

This is a sound low-level storage boundary, but a future lexer/diagnostic specification must explicitly define the coordinate model and conversions. Do not reinterpret byte offsets as character columns.

### FND-05 — NameTable interns exact byte sequences without normalization

**Severity:** Expected boundary; lexer prerequisite

`NameTable` preserves exact byte sequences, including embedded NUL, and performs no Unicode normalization or case folding. IDs are table-qualified and returned spelling views remain stable across container growth.

This is suitable as a low-level interner. It must not become the language's identifier validator. The lexer must validate encoding, identifier syntax and keyword treatment before interning names. The P1-01 ASCII candidate is not yet approved.

### FND-06 — Thread confinement is explicit only for AstContext

**Severity:** Low; concurrency contract

`AstContext` documents single-thread confinement. `SourceManager`, `NameTable`, `DiagnosticEngine` and `CompilationSession` also contain mutable containers and are not internally synchronized, but their public contracts do not state a concurrency policy as clearly.

**Recommendation:** document the Stage 0 rule that a compilation session and its frontend invocation state are single-thread-confined unless a future design introduces explicit synchronization or immutable snapshots. Do not infer thread safety from atomic ID allocators; those atomics protect only identity allocation.

### FND-07 — Arena lifetime contract is appropriately narrow, but allocation ownership must remain explicit

**Severity:** Informative

Arena accepts only trivially destructible objects and invalidates allocations on reset/destruction. This is appropriate for compilation-lifetime metadata and avoids hidden destructor ordering. It must not be reused as a Cyrastra runtime allocator or as storage for objects that require Drop/destruction.

### FND-08 — Generic AST verification is not language-specific semantic verification

**Severity:** Expected boundary; Gate A/Gate B prerequisite

The current verifier checks graph structure, node header integrity and cycles. It does not check node kinds, grammar productions, parent-kind constraints, declaration binding, type identity, expression categories, call signatures or return rules.

This is correct for the current generic substrate. Gate A must authorize a concrete AST schema; Gate B/frontend contracts must define language-specific verification separately.

### FND-09 — Driver and build output layout match the current bootstrap boundary

**Severity:** No defect identified

The CLI currently supports only help/version and rejects extra/unknown options. It explicitly states that source compilation is not implemented. CMake directs the compiler executable to `build/`; the Stage 0 workflow configures under `.cyrastra/dev-build/`. Unit tests and LLVM link smoke remain development artifacts. This preserves the requested user-facing output model without implying source compiler functionality.

## 4. Test coverage reviewed

The reviewed unit-test surface covers:

- context-qualified IDs and reset epochs;
- source provenance and malformed spans;
- foreign/unknown AST and name IDs;
- ordered children, shared children and cycle rejection;
- iterative preorder traversal and deep graphs;
- mutation rejection during traversal and guard release after exceptions;
- session isolation and source/diagnostic sharing across frontend invocations;
- invalid/foreign/out-of-range diagnostic spans through the session API;
- Arena alignment, raw allocation, reset and constructor exception behavior;
- exact-byte name interning, stable spelling views and embedded NUL.

Coverage gaps identified for future hardening:
- low-level DiagnosticEngine span misuse;
- direct AstContext out-of-range source spans;
- session/source/name/diagnostic thread-confinement documentation;
- language-specific AST parent-kind/one-parent rules;
- Unicode and coordinate conversion after the source grammar is approved.

## 5. Build and CI boundary

The Stage 0 Windows workflow builds the C++20 bootstrap, unit tests and LLVM C++ link smoke, runs CTest, and checks the skeleton driver. Its LLVM link smoke is not Cyrastra source compilation. The separate Windows COFF fixtures are hand-authored LLVM IR and likewise do not prove source-to-object compilation.

Documentation checks run independently and validate local Markdown links. Run **#1071 / 51443410405** completed successfully after the Path B/GA-05 documentation updates.

## 6. Required follow-up order

1. Keep the current Stage 0 substrate stable; do not start a conforming lexer/parser before Gate A closure.
2. Before parser work, settle P1-01 byte/line/column coordinate rules and malformed UTF-8 behavior.
3. Choose and document the AST parent/share contract at the language-specific schema layer.
4. Harden or explicitly scope low-level diagnostic span reporting.
5. Document session-level thread confinement.
6. Once Gate A closes, add language-specific AST verifier checks and source conformance fixtures.
7. Only then connect typed frontend facts to the Gate B IR/type verifier contracts.

## 7. Changelog

- **0.1.0 — 2026-12-24:** Initial line-by-line review of the Stage 0 frontend substrate and associated test/build files. No production code changed; no compiler milestone credit.
