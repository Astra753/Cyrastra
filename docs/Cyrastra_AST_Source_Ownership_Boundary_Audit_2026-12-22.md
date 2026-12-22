# Cyrastra AST / Source Ownership Boundary Audit

**Date:** 2026-12-22  
**Status:** Engineering audit — original gaps resolved by the FrontendInvocation integration on `develop`; implementation verification passed in Stage 0 CI #102  
**Authority:** Non-normative implementation note. This document does not approve language grammar, AST node kinds, or source semantics.

## 1. Scope

This audit reviews the current E2 substrate in `support::Arena`, `ast::AstContext`, `source::SourceManager`, `source::SourceFile`, and `compiler::CompilationSession`. The goal is to establish safe ownership boundaries before grammar-dependent frontend nodes are introduced.

## 2. Current ownership model

- `CompilationSession` owns one `SourceManager`, one `DiagnosticEngine`, and zero or more heap-stable `FrontendInvocation` objects.
- Each `FrontendInvocation` owns one `AstContext` and one `NameTable`, and borrows the session's `SourceManager`.
- `SourceManager` owns immutable `SourceFile` instances through `unique_ptr`. Growth of its pointer vector does not move the pointed-to `SourceFile` objects.
- `SourceFile` owns its name, source text, and line-start index. Its `string_view` accessors and slices borrow storage from that file and are valid only while the file remains alive and unmodified. The current API has no source-text mutation operation.
- `SourceSpan` stores a manager-qualified `SourceId` and a half-open byte range `[begin, end)`; it does not store a raw pointer or `string_view`.
- `SourceId` contains a process-unique `SourceManager` identity plus a manager-local index. `SourceManager::get` rejects foreign-manager IDs, and `SourceManager` is non-copyable/non-movable.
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

### 4.1 Source-span validation boundary — implemented

`AstContext::create_header` remains a generic low-level API and checks span shape only. `FrontendInvocation::create_node_header` performs full validation first: it resolves the manager-qualified source ID through the borrowed session `SourceManager`, checks the half-open byte range against the immutable source file, and only then creates the AST header. A foreign-session source ID is rejected even when its manager-local index matches a local source.

### 4.2 AST ownership boundary — implemented

`CompilationSession` owns multiple `FrontendInvocation` instances through `unique_ptr`, keeping invocation addresses stable as the owner vector grows. Each invocation owns its AST context and NameTable. The AST accessor is const-only; child-edge mutation is routed through `FrontendInvocation::append_child`, preventing callers from bypassing the source-validation gateway for node creation. The session outlives all its invocations by ownership construction.

### 4.3 Borrowed source views must not escape

The source API returns `string_view` for names, full text and slices. These are safe as read-only transient views while their `SourceFile` remains alive. They are not ownership handles and must not be cached in long-lived AST, diagnostic, symbol, or IR records.

### 4.4 Arena's destructor policy constrains future node types

The current Arena only supports trivially destructible types. Grammar-dependent AST nodes containing `std::string`, `std::vector`, owning smart pointers, or other non-trivial members cannot be placed directly into this Arena under the current contract. Future node design must either use trivially destructible handles/side tables, use a separate allocator with destructor tracking, or explicitly revise Arena's lifetime policy. Do not weaken the static assertion implicitly.

## 5. Integration result and remaining work

Completed:
1. Kept `AstContext` generic and independent of `SourceManager`.
2. Added `FrontendInvocation` as the validated AST/source boundary.
3. Attached invocation ownership to `CompilationSession` with stable object addresses.
4. Added integration coverage for same-session multi-file use, cross-session rejection, shared diagnostics, and diagnostics clearing without invalidating AST/source state.
5. Kept borrowed source views out of AST headers and diagnostic records; AST headers retain only IDs and spans.

Remaining before grammar-dependent AST nodes are designed:
- Decide whether future non-trivial node payloads use trivial arena records plus side tables or a destructor-aware storage strategy. The current `Arena` contract remains unchanged.
- Specify the frontend result/reset policy at the language pipeline level. `AstContext::reset` invalidates all header pointers and IDs; `FrontendInvocation` currently does not expose mutable AST/reset access.
- Define any future source revision, encoding and coordinate contract separately; current spans are byte offsets over immutable source snapshots.

## 6. Verification status

Stage 0 CI #102 passed on the commit containing manager-qualified `SourceId`, cross-session span rejection, multi-invocation integration tests, and the AST/source ownership implementation. The workflow completed CMake configuration, compiler and unit-test build, CTest, and compiler-driver smoke test successfully. See [Stage 0 CI #102](https://github.com/Astra753/Cyrastra/actions/runs/51031510832).

This verifies the infrastructure contracts and tests only. It does not add a lexer, parser, grammar, language-specific AST node kinds, or source-to-IR compilation behavior.

## 7. Conclusion

The session/frontend ownership boundary is now implemented and CI-verified: source provenance is manager-qualified, spans are validated at the invocation boundary, AST/NameTable ownership is per invocation, and source/diagnostic state is session-owned. The generic AST and Arena contracts remain intentionally narrow. The next design work is the representation and destruction policy for future non-trivial AST payloads, plus source encoding/coordinate semantics. These are separate from Gate A grammar/type decisions and Gate B IR decisions, which remain open.


### 4.5 Diagnostic source provenance — remaining integration boundary

`DiagnosticEngine` is intentionally source-manager-agnostic and accepts an optional `SourceSpan` without validating it. `CompilationSession::diagnostics()` currently exposes the mutable engine, so a caller can append a foreign-session or out-of-range span even though `FrontendInvocation::create_node_header` rejects the same span. This is not a dangling-pointer defect: diagnostics store the value-type span, not a borrowed source pointer. It is, however, an unresolved provenance-validation boundary for future frontend producers.

Before diagnostics become a trusted cross-phase input, choose and implement one explicit policy: route session diagnostics through a validating `CompilationSession` reporting API; validate every diagnostic span at the producer boundary and verify it before rendering; or keep the engine explicitly provisional and prohibit downstream consumers from assuming its spans are valid. Add negative tests for foreign SourceId and out-of-range spans under the selected policy. Do not silently treat the generic `DiagnosticEngine::report` overload as a validated session API.
