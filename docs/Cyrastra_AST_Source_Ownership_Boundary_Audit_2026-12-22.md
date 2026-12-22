# Cyrastra AST / Source Ownership Boundary Audit

**Date:** 2026-12-22  
**Status:** Engineering audit / proposed integration boundary  
**Authority:** Non-normative implementation note. This document does not approve language grammar, AST node kinds, or source semantics.

## 1. Scope

This audit reviews the current E2 substrate in `support::Arena`, `ast::AstContext`, `source::SourceManager`, `source::SourceFile`, and `compiler::CompilationSession`. The goal is to establish safe ownership boundaries before grammar-dependent frontend nodes are introduced.

## 2. Current ownership model

- `CompilationSession` owns one `SourceManager` and one `DiagnosticEngine`.
- `SourceManager` owns immutable `SourceFile` instances through `unique_ptr`. Growth of its pointer vector does not move the pointed-to `SourceFile` objects.
- `SourceFile` owns its name, source text, and line-start index. Its `string_view` accessors and slices borrow storage from that file and are valid only while the file remains alive and unmodified. The current API has no source-text mutation operation.
- `SourceSpan` stores a `SourceId` and a half-open byte range `[begin, end)`; it does not store a raw pointer or `string_view`.
- `AstContext` owns AST header storage through `Arena` and separately owns node registry and child-edge vectors.
- `AstNodeHeader` stores only an `AstNodeId` and a `SourceSpan`. It does not own or borrow a `SourceFile`.
- `Arena` is monotonic compilation-lifetime storage. It accepts trivially destructible object types; individual destructors are not run. Pointers are invalidated by reset or Arena destruction.

## 3. Required boundary for frontend integration

The following is the recommended integration contract, not yet a language-level or public API decision:

1. A future frontend operation should execute within one explicit `CompilationSession` lifetime.
2. AST nodes should retain source provenance as `SourceSpan` / `SourceId`, never as raw `SourceFile*`, `std::string_view`, or pointers into source text.
3. Consumers resolve a span through the owning session's `SourceManager` when text is needed. They must validate that the source ID exists and that the file contains the span before slicing.
4. Any `string_view` obtained from a `SourceFile` is a temporary borrow bounded by the lifetime of that file/session; it must not be stored in AST nodes, diagnostics, symbol tables, or IR.
5. The AST context should be owned by the same compilation/session boundary or by a clearly nested frontend result whose lifetime is bounded by that session. It must not outlive the source manager if clients expect to resolve its spans.
6. No process-global source registry is required. `AstNodeId` context identity and `SourceId` are distinct identity domains and must not be conflated.
7. Resetting an `AstContext` invalidates every AST header pointer and old AST ID. Resetting or destroying a source manager invalidates source-file pointers and all borrowed text views. Cross-session AST/source references are invalid unless an explicit remapping/transfer contract is designed later.

## 4. Findings and gaps

### 4.1 Source-span validation is currently split

`AstContext::create_header` validates that a span has a nonzero source ID and `begin <= end`. It cannot currently prove that the source ID belongs to a particular `SourceManager`, or that `end` is within that file's byte length. This is acceptable for a low-level generic AST substrate, but the future frontend/session boundary must perform full source membership and range validation before creating trusted AST nodes.

### 4.2 AST ownership is not yet attached to CompilationSession

`CompilationSession` currently owns source and diagnostic state but has no AST context member or frontend result. Do not silently add an AST context to the session until the intended lifetime and API boundary are approved. A future integration must choose between session-owned AST storage and an explicitly owned frontend result, with clear invalidation rules.

### 4.3 Borrowed source views must not escape

The source API returns `string_view` for names, full text and slices. These are safe as read-only transient views while their `SourceFile` remains alive. They are not ownership handles and must not be cached in long-lived AST, diagnostic, symbol, or IR records.

### 4.4 Arena's destructor policy constrains future node types

The current Arena only supports trivially destructible types. Grammar-dependent AST nodes containing `std::string`, `std::vector`, owning smart pointers, or other non-trivial members cannot be placed directly into this Arena under the current contract. Future node design must either use trivially destructible handles/side tables, use a separate allocator with destructor tracking, or explicitly revise Arena's lifetime policy. Do not weaken the static assertion implicitly.

## 5. Recommended integration sequence

1. Keep the current generic `AstContext` as infrastructure; do not add source-manager coupling to it.
2. Define a frontend/session boundary that can validate source membership and span bounds before constructing AST records.
3. Decide whether grammar-dependent AST nodes are trivial arena records plus side tables, or require a destructor-aware storage strategy.
4. Define AST reset/result lifetime and diagnostics provenance together.
5. Add cross-component tests: valid same-session spans, unknown source IDs, out-of-range spans, and rejection of borrowed-view retention by API design.
6. Only then attach AST storage to `CompilationSession` or introduce a frontend result type.

## 6. Verification status

This is a source-level architecture audit. It does not add a parser, AST node kinds, source grammar, or end-to-end compilation behavior. The most recent Stage 0 CI #70 passed 40/40 tests on its own earlier commit. The Arena alignment/constructor-exception tests and the explicit test include cleanup were added after that run and require a new Stage 0 run on the exact final commit.

## 7. Conclusion

The current separation between source IDs/spans and AST headers is a sound low-level boundary. The unresolved risk is not a dangling pointer in the current AST header; it is future frontend code accidentally retaining borrowed source views or placing non-trivial node objects into the current Arena. Keep those constraints explicit and settle the frontend ownership boundary before adding grammar-dependent AST types.
