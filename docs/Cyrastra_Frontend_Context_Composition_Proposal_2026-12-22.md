# Cyrastra Frontend Context Composition Proposal

**Date:** 2026-12-22  
**Status:** Owner-approved architecture; implementation and integration tests added on `develop`; Stage 0 CI verification pending for the latest source-identity changes  
**Depends on:** Gate A source subset approval; AST / Source ownership boundary audit

## 1. Purpose

Define a grammar-independent ownership and dependency boundary for future frontend components. This proposal does not define tokens, grammar, AST node kinds, diagnostics catalogue, or language semantics.

## 2. Existing components

| Component | Current responsibility | Current ownership |
|---|---|---|
| `CompilationSession` | Per-compilation source and diagnostic state | Owns `SourceManager`, `DiagnosticEngine` |
| `SourceManager` | Owns immutable source files and resolves `SourceId` | Owns `SourceFile` objects |
| `SourceFile` | Source bytes, name and line-start index | Owns strings and index |
| `DiagnosticEngine` | Collects diagnostics | Owns diagnostic vector |
| `NameTable` | Exact-byte name interning | Owns interned spellings |
| `AstContext` | AST-lifetime headers, IDs and child edges | Owns Arena and edge/registry storage |

No current component implements a Lexer, Parser, typed AST, semantic resolver, or source-to-IR pipeline.

## 3. Candidate frontend invocation boundary

Approved ownership model:

```text
CompilationSession
  ├── SourceManager
  ├── DiagnosticEngine
  └── FrontendInvocation (future, scoped to this session)
        ├── AstContext
        └── NameTable
```

`CompilationSession` owns zero or more `FrontendInvocation` objects. Each invocation owns exactly one `AstContext` and one `NameTable`. The session stores invocations through `unique_ptr`, so vector growth does not move invocation objects. An invocation borrows the session's `SourceManager`; therefore the session must outlive every invocation. Multiple invocations are supported, each with independent AST and name-ID domains.

## 4. Dependency direction

Candidate dependency direction:

1. Frontend entry receives a session and a source ID.
2. It resolves the source through `SourceManager`; unknown IDs are rejected before lexing.
3. Lexer reads an immutable source view for the duration of the invocation and emits source spans/compact token data. It must not retain borrowed source views beyond the source lifetime.
4. Parser consumes token data and creates AST records in the invocation's `AstContext`.
5. AST records carry `SourceSpan` and IDs, not source pointers or views.
6. Name interning uses `NameTable`; exact-byte interning does not itself settle identifier normalization, case sensitivity, or validity.
7. Diagnostics are reported to the session's `DiagnosticEngine` with spans. Any span used for rendering must resolve through the same session's source manager.
8. Later semantic phases consume typed/resolved frontend representations only after their contracts are approved.

The parser must not depend on diagnostic rendering, and AST storage must not depend on source text ownership. The session is the composition root; lower-level components should not acquire hidden global state.

## 5. Required invariants

- A source ID supplied to a frontend invocation must resolve in that invocation's session.
- A source span must identify the same source file and lie within its byte length before it is treated as validated provenance.
- A source view is borrowed; it cannot be retained in AST, NameTable, diagnostics, symbol records, or IR.
- AST IDs and Source IDs are distinct typed domains.
- `SourceId` is qualified by a process-unique `SourceManager` identity plus a manager-local index; a numerically matching ID from another session must not resolve.
- `SourceManager` is non-copyable and non-movable so its identity domain cannot be duplicated.
- AST context reset invalidates all AST pointers and IDs from its previous epoch.
- A frontend result must not outlive any owner required to resolve its spans unless it owns or retains an explicit source snapshot.
- NameTable lifetime must cover all NameIds produced by the invocation; NameIds must not be used across unrelated tables.
- Diagnostic spans must be tied to the same session source registry.
- The current Arena's trivial-destruction restriction remains in force unless explicitly redesigned.

## 6. Open design decisions

1. AST context lifetime: session-owned or frontend-invocation-owned.
2. Whether one CompilationSession supports one or multiple frontend invocations/source units.
3. Whether NameTable is invocation-scoped or session-scoped.
4. Whether frontend results own source snapshots or borrow from the session.
5. Error recovery and partial-AST validity after diagnostics.
6. How non-trivial AST payloads are represented under the current Arena restriction.
7. Whether the source manager needs explicit source identity validation helpers for AST creation. **Resolved:** `SourceId` itself carries manager identity, and `SourceManager::get` rejects foreign IDs.

These are API/lifetime decisions, not language grammar decisions. They can be reviewed without selecting concrete Cyrastra syntax.

## 7. Recommended next implementation slice

Before Lexer/Parser implementation, keep the grammar-independent frontend context under integration verification. Tests cover:
- valid source resolution through the session;
- unknown and foreign-session SourceId rejection;
- SourceSpan out-of-range rejection;
- same-session diagnostic provenance;
- NameId lifetime boundary;
- AST reset invalidation;
- no retained source views.

Do not add concrete token kinds, grammar productions, AST node kinds, or source diagnostics as part of this infrastructure slice.

## 8. Implementation and verification status

Implemented on `develop`:
- `CompilationSession` owns multiple stable `FrontendInvocation` objects.
- Each invocation owns one `AstContext` and one `NameTable`, and borrows the session `SourceManager`.
- `FrontendInvocation::create_node_header` validates source membership and span bounds.
- `NameId` carries NameTable identity; foreign IDs are rejected.
- `SourceId` carries SourceManager identity; `SourceManager::get` rejects IDs issued by another manager, including the same local numeric index.
- Integration tests cover source/diagnostic sharing within a session, isolation across sessions, invocation address stability, and diagnostic clearing without invalidating AST/source state.

The preceding Stage 0 CI run passed the compiler build, unit tests and driver smoke test before the SourceId identity correction. The latest SourceId correction and added integration tests require a new CI run. This infrastructure does not implement a lexer, parser, typed AST, grammar, or source-to-IR compilation. Gate A and Gate B remain Open.
