# Frontend lifetime and reset contract audit

**Date:** 2026-12-22  
**Branch:** `develop`  
**Scope:** `CompilationSession`, `FrontendInvocation`, `SourceManager`, `AstContext`, `DiagnosticEngine`, and the AST arena.

## Findings from current implementation

### 1. Session and invocation ownership

- `CompilationSession` owns its `SourceManager`, `DiagnosticEngine`, and frontend invocations.
- Each `FrontendInvocation` borrows the session's `SourceManager` by reference and owns its own `AstContext` and `NameTable`.
- Invocations are stored as `unique_ptr`, so growing the owning vector does not move the invocation objects; this is covered by `InvocationAddressesRemainStableAsSessionGrows`.
- `SourceManager` is non-copyable and non-movable. Consequently, `CompilationSession` is also non-copyable and non-movable through its member constraints. This prevents a move from silently invalidating the source-manager reference held by invocations.
- There is no public session reset or invocation removal API. The current lifetime model is therefore one session lifetime containing all created invocation lifetimes.

**Contract:** references and pointers to an invocation, its AST headers, and its name table must not be used after the owning session is destroyed. This is ordinary owner-bounded lifetime, not a separately enforced borrow type.

### 2. Source storage

`SourceManager` owns each `SourceFile` through a `unique_ptr`. Adding more files may reallocate the vector of owning pointers, but does not relocate already-created `SourceFile` objects. Source files are immutable after insertion.

**Result:** a `SourceFile*` obtained from the manager remains stable while the manager lives, including across later `add_source` calls. A pointer must not outlive the manager.

### 3. AST storage and reset

`AstContext` stores headers in a monotonic arena and stores IDs/edges in ordinary vectors. Header addresses remain stable while the context is unchanged, including when later headers are created. The context's `reset()` explicitly releases the arena and starts a new identity epoch.

Existing tests verify that reset invalidates old IDs and that traversal blocks mutation/reset while a visitor is running.

**Important distinction:** the old raw header pointers become invalid on reset or context destruction. The ID epoch protects lookups from accidentally resolving an old ID to a new node; it cannot make a previously returned raw pointer safe to dereference.

Current `FrontendInvocation` exposes its AST only as const, so callers cannot reset its context through the invocation API. There is no session-level reset that would invalidate AST pointers while the session remains alive.

### 4. Name-table views, child spans and diagnostic views

- `NameTable` stores interned spellings in a `std::deque<std::string>`. Appending more names preserves references to existing elements, so existing spelling views remain stable while the table lives. The unit test `ExistingSpellingViewsRemainStableWhenInterningMoreNames` covers this contract.
- The table identity allocator now uses a saturating compare/exchange loop. Once the 32-bit identity space is exhausted, it continues rejecting new tables instead of allowing the 64-bit counter to wrap and potentially reuse an old identity. Stage 0 CI #112 passed for this allocator change.
- `intern()` preserves exact byte sequences, including embedded NUL bytes, and safely accepts a `string_view` obtained from the same table. Dedicated unit tests cover both cases.
- The insertion sequence is exception-safe: if appending the owned spelling to the deque fails, the map is untouched; if map insertion fails after the deque append, the appended spelling is removed before propagating the exception.
- `AstContext::children()` returns a non-owning `std::span` over a node's child vector. The span is invalidated when that vector is modified (e.g. by a later `append_child` to the same parent), or when the context is reset/destroyed. Callers must not retain it across such operations.
- `DiagnosticEngine::diagnostics()` returns a const reference to its vector. References/iterators into it may be invalidated by later reports that reallocate the vector and are invalidated by `clear()` or engine destruction.
- `clear_diagnostics()` clears only diagnostic records and the error count. It does not modify source files, AST contexts, or name tables. The existing integration test verifies that source slicing and AST ownership still work after clearing diagnostics.
- Diagnostic primary spans are values, not pointers into source text. They remain meaningful while the owning session's source manager remains alive; the session-level reporting boundary rejects foreign and out-of-range spans.

### 5. Arena allocation and lifetime

- `Arena` delegates raw allocation to `std::pmr::monotonic_buffer_resource`. `allocate_bytes()` explicitly rejects zero or non-power-of-two alignment; it does not impose a separate zero-byte size policy and forwards the size to the PMR resource.
- `create<T>()` requires `T` to be trivially destructible. This is intentional: `reset()` releases storage without invoking individual destructors. Do not remove this restriction without introducing a destructor-tracking design or a separate storage domain.
- If a `T` constructor throws after storage has been allocated, the allocation remains consumed until arena reset/destruction. The exception propagates and the arena remains usable; this is consistent with monotonic allocation.
- `reset()` calls `monotonic_buffer_resource::release()`. All pointers into the arena are invalidated, and subsequent allocations use the resource again.
- The resource is not synchronized for concurrent access. The current AST context explicitly has a single-thread-confined contract; sharing an arena concurrently requires external synchronization.
- The initial buffer size is passed directly to the PMR resource. No separate project-level policy currently constrains zero or unusually large initial sizes.

No confirmed overflow or alignment defect was found in the current wrapper. Size/alignment overflow handling for upstream PMR allocation remains delegated to the standard-library implementation.

## Audit conclusion

No concrete dangling-reference bug was established in the current ownership path under its intended single-thread-confined usage. The reviewed `NameTable::intern()` and `SourceManager::add_source()` insertion paths preserve their container invariants when allocation throws. The AST header-registration path rolls back its index vectors if index growth or arena allocation fails. The ownership graph is coherent:

`CompilationSession -> SourceManager / DiagnosticEngine / FrontendInvocation -> AstContext / NameTable`

The main remaining risk is API misuse by retaining non-owning views (AST child spans, diagnostic vector references, raw AST header pointers) across their documented invalidation events. The AST and diagnostic API declarations state the relevant invalidation rules explicitly.

## Follow-up

1. Keep the invalidation comments synchronized with future changes to AST and diagnostic storage.
2. Keep session/invocation reset and removal unavailable unless a concrete incremental-compilation design defines how existing IDs, pointers, diagnostics and source spans are invalidated.
3. Preserve the current distinction between clearing diagnostics and resetting frontend state.
4. Do not infer language-level AST ownership or multi-threaded access guarantees from this infrastructure audit.

This audit does not close Gate A or Gate B and does not authorize Lexer/Parser implementation.
