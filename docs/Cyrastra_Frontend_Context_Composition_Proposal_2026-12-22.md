# Cyrastra Frontend Context Composition Proposal

**Date:** 2026-12-22  
**Status:** Owner-approved architecture; implementation added on `develop`, pending CI verification  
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
7. Whether the source manager needs explicit source identity validation helpers for AST creation.

These are API/lifetime decisions, not language grammar decisions. They can be reviewed without selecting concrete Cyrastra syntax.

## 7. Recommended next implementation slice

Before Lexer/Parser implementation, add a small grammar-independent frontend context only after the owner chooses the lifetime model. Its initial tests should cover:
- valid source resolution through the session;
- unknown SourceId rejection;
- SourceSpan out-of-range rejection;
- same-session diagnostic provenance;
- NameId lifetime boundary;
- AST reset invalidation;
- no retained source views.

Do not add concrete token kinds, grammar productions, AST node kinds, or source diagnostics as part of this infrastructure slice.

## 8. Status

This composition decision does not close Gate A or Gate B and does not authorize parser implementation. The Stage 0 bootstrap compiler remains a skeleton; the new tests verify infrastructure only, not source compilation.
