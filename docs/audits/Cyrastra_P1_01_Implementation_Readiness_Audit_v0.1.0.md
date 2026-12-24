# Cyrastra P1-01 Implementation Readiness Audit — 2026-12-24

**Document ID:** CYR-P1-01-IMPLEMENTATION-READINESS-AUDIT  
**Version:** 0.1.0  
**Status:** Engineering audit / Proposed findings; not a language specification and not implementation authorization  
**Branch reviewed:** `develop`  
**Repository state reviewed:** current `develop` tree at the time of inspection; exact source files and test targets listed below  
**Decision gates:** Gate A Open; Gate B Open

## 1. Executive conclusion

The repository has a usable C++20 bootstrap and a meaningful set of frontend-support primitives. It is no longer an empty compiler skeleton. However, the current executable is explicitly a Stage 0 command-line skeleton and does not compile Cyrastra source. No conforming lexer, parser, language-specific AST, declaration resolver, source type checker, Cyrastra IR producer, Cyrastra IR verifier, ABI lowering pipeline, or source-to-executable path was found in the inspected build graph.

The existing foundation can be reused for a bounded frontend, subject to the constraints in this report. It is not sufficient to start normative Lexer/Parser implementation: lexical and grammar decisions remain open, and the current source-coordinate representation is byte-based while the language-facing coordinate contract remains unresolved.

**Recommendation:** continue with engineering readiness and contract closure. Do not mark the frontend implemented and do not award compiler milestone credit for this audit. After the owner closes the minimal Gate A and Gate B decision set, implement one vertical slice in layers, retaining the existing Stage 0 support library.

## 2. Scope and evidence

### 2.1 Build graph

Reviewed `CMakeLists.txt` and the executable entry point `src/driver/main.cpp`.

The build currently defines:
- `cyrastra_support` static library from version, source, diagnostics, compilation session, frontend invocation, and name-table sources;
- `cyrastra` executable linked to that support library;
- unit tests for source manager, diagnostics, compilation session, frontend invocation, integration, arena, name table, strong IDs, and generic AST context;
- optional LLVM C++ link smoke test, gated by `CYRASTRA_ENABLE_LLVM_LINK_SMOKE`;
- user-facing executable output under `build/`, with development build artifacts kept under `.cyrastra/dev-build/`.

The driver accepts only help/version behavior and explicitly prints that source compilation is not implemented. No source-file compilation command is currently wired into the driver.

### 2.2 Existing reusable components

| Component | Current capability | Readiness judgement |
|---|---|---|
| `SourceFile` | Immutable owned byte string, byte size, half-open byte spans, precomputed line-start byte offsets, slicing | Reusable internally; public coordinate semantics remain provisional |
| `SourceManager` | Session-qualified source IDs, immutable source registration, lookup and foreign-ID rejection | Reusable |
| `SourceSpan` | Half-open byte range and well-formedness check | Reusable as an internal byte span; do not expose as final user coordinate contract |
| `CompilationSession` | Owns sources, diagnostics and frontend invocations | Reusable |
| `FrontendInvocation` | Owns generic AST context and name table; validates source membership/range before registering node headers | Reusable as invocation-local substrate |
| `DiagnosticEngine` | Severity, code, message, optional primary span, error count and clear | Reusable as storage/transport; stable codes, rendering, ordering and recovery policy remain open |
| `NameTable` | Exact byte-sequence interning, case-preserving, stable table-qualified IDs | Reusable as an interning primitive; not a lexer, Unicode normalizer or symbol resolver |
| `AstContext` | Context-qualified node IDs, generic node headers, ordered child edges, traversal and structural verification | Reusable as graph/storage substrate; not a Cyrastra AST schema |
| `Arena` | Monotonic storage for trivially destructible objects | Reusable for suitable metadata; not for arbitrary AST nodes requiring destruction |
| Test harness | GoogleTest-based unit and integration targets registered with CTest | Reusable |

### 2.3 Tests inspected

Inspected source-manager, frontend-session integration, AST-context and name-table tests. They cover identity isolation, span containment/slicing, byte-based line indexing, immutable source storage stability, session diagnostics, foreign-source rejection, generic AST identity/edges/traversal/verification, and exact-byte name interning.

These tests establish behavior of the support substrate only. They do not establish tokenization, parsing, language AST shape, name-resolution rules, type checking, lowering, ABI conformance or executable correctness.

## 3. Findings and constraints

### IR-READY-001 — No source compilation pipeline is connected

**Severity:** Blocking for compiler implementation claims.  
**Evidence:** CMake builds the Stage 0 support library and driver; `main.cpp` handles only help/version/unknown options and states source compilation is not implemented.  
**Consequence:** Current CI can prove bootstrap and support-component behavior, not acceptance or compilation of Cyrastra programs.  
**Required action:** Add pipeline stages only after their owning contracts are approved. Do not relabel existing smoke tests as source compiler tests.

### IR-READY-002 — Source coordinates are explicitly byte-based

**Severity:** Contract dependency.  
**Evidence:** `SourceSpan` stores byte offsets; `SourceFile::line_index` maps byte offsets to line indices; tests assert byte-offset behavior.  
**Consequence:** The implementation is internally coherent as a byte-span substrate, but it does not settle whether diagnostics and tooling expose bytes, Unicode scalar values, UTF-16 code units, or a negotiated combination.  
**Required action:** Preserve byte offsets internally if desired, but define a conversion/indexing layer after the source encoding, invalid UTF-8, BOM, newline and editor-coordinate contract is approved. Do not silently reinterpret current offsets as user-facing columns.

### IR-READY-003 — Name interning is not name semantics

**Severity:** Contract dependency.  
**Evidence:** `NameTable` interns exact byte sequences and preserves case; tests include UTF-8 byte sequences and embedded NUL bytes.  
**Consequence:** It does not validate identifiers, normalize Unicode, enforce case policy, define keyword handling, establish namespaces, or resolve declarations. Embedded NUL acceptance is a storage property, not permission for NUL in source identifiers.  
**Required action:** Keep lexical validation and canonical name policy in lexer/name-resolution layers. Do not put language policy into the interning table.

### IR-READY-004 — AST context is deliberately language-neutral

**Severity:** Contract dependency.  
**Evidence:** `AstContext` documents itself as a generic acyclic graph substrate, not a language-specific AST schema. It owns generic headers and ordered child edges.  
**Consequence:** The current AST substrate does not define FunctionDeclaration, Parameter, TypeSyntax, ReturnStatement, CallExpression, or semantic node invariants.  
**Required action:** Add a language AST schema only after Gate A grammar decisions. Keep generic graph identity/storage separate from node-kind and parent/child shape contracts.

### IR-READY-005 — Arena lifetime is restricted

**Severity:** Engineering constraint.  
**Evidence:** `Arena::create<T>` statically requires trivially destructible types.  
**Consequence:** AST payloads that own strings, vectors, variants or other non-trivial resources cannot be allocated through this API without a separate destruction strategy.  
**Required action:** Use arena allocation only for trivially destructible node metadata/payloads, or design a destructor-aware arena/side-storage model before allocating non-trivial AST objects. Do not weaken the static assertion casually.

### IR-READY-006 — Diagnostics are transport, not a stable diagnostic UX

**Severity:** Contract dependency.  
**Evidence:** Diagnostic records store severity/code/message/optional primary span; the session validates span ownership, while the engine itself is a simple record container.  
**Consequence:** There is no established stable diagnostic code registry, renderer, source excerpt policy, sorting policy, secondary labels, fix-it model or recovery contract in this component.  
**Required action:** Reuse the record transport but define presentation and recovery independently. Preserve session-level span validation.

### IR-READY-007 — Session and AST ownership boundaries are explicit

**Severity:** Positive readiness evidence with constraints.  
**Evidence:** `CompilationSession` owns frontend invocations; each invocation references the session source manager; AST contexts are single-thread-confined; source files are immutable after insertion.  
**Consequence:** The current model is suitable for a single-threaded frontend invocation baseline. It is not a concurrency guarantee and does not establish incremental compilation/cache identity.  
**Required action:** Preserve lifetime ordering and single-thread confinement in the initial frontend. Add parallelism only with explicit synchronization/ownership contracts.

### IR-READY-008 — LLVM smoke test is not a Cyrastra backend

**Severity:** Blocking for backend claims.  
**Evidence:** The optional LLVM target is a C++ API link smoke test; existing Windows COFF LLVM IR fixtures are hand-authored toolchain fixtures.  
**Consequence:** These prove selected toolchain/linker mechanics only. They do not prove Cyrastra IR lowering, ABI classification from Cyrastra types, or source-to-object generation.  
**Required action:** Retain them as toolchain tests and later add compiler-generated IR/object tests with traceable source/IR/ABI fixtures.

## 4. Minimal vertical slice — proposed boundary

The smallest useful end-to-end slice should be intentionally narrower than the language roadmap:

1. One source file per compilation invocation.
2. One file-level function declaration with a non-empty parameter list.
3. One canonical signed 64-bit source type, only after the owner closes exact type identity, value domain, representation and legal positions.
4. Immutable logical by-value parameter semantics.
5. A function body containing exactly one return of a parameter reference or a direct same-unit function-call result, if and only if the corresponding owner decisions are accepted.
6. No local variables, literals, operators, casts, branches, loops, exceptions, panic, cleanup or async in this slice unless separately approved.
7. Static same-unit call resolution and exact arity/type checking only if approved.
8. A typed semantic representation and minimal Cyrastra IR contract before LLVM lowering.
9. An explicit test harness entry/caller contract. The current proposed source subset does not by itself settle how a standalone executable obtains its initial argument or which function is the process entry point.

This is a candidate implementation boundary, not an accepted language definition. In particular, the empty-parameter/empty-argument restriction, entry-point model, call graph policy and exact return semantics remain owner decisions.

## 5. Minimum decision closure before conforming implementation

### Gate A — required for the source frontend
- lexical encoding and byte/character coordinate contract, including invalid UTF-8/BOM/newlines;
- identifiers, keywords, comments, whitespace and token boundaries;
- exact productions for function declarations, parameter lists, type syntax, function bodies, return and direct-call expressions;
- statement termination and delimiter rules;
- empty parameter/argument policy;
- namespace, duplicate declaration, forward declaration and recursion policy;
- name case/normalization and lexical diagnostics/recovery.

### Gate B — required for typed lowering and backend emission
- logical source/IR type identity and the approved Int64 profile;
- function signature and parameter/result value contracts;
- call identity, evaluation order, call effects and normal-return facts;
- CFG terminators and function exit contract;
- Place/ownership/Drop applicability proof or explicit required analysis;
- Cyrastra IR value/instruction/function/module structure and verifier obligations;
- Windows x86-64 target profile, data layout and mandatory ABI classification;
- Smart Passing scope and explicit separation from physical ABI lowering.

The existing owner-resolution packets and conformance fixture matrix remain the source of decision tracking. This audit does not approve any proposed recommendation.

## 6. Implementation sequence after closure

| Step | Work | Reusable foundation | Acceptance evidence |
|---|---|---|---|
| E1 | Source loading and coordinate mapping contract | SourceFile, SourceManager, SourceSpan | UTF-8/newline/BOM/invalid-input and coordinate tests |
| E2 | Lexer | SourceFile, SourceSpan, diagnostics, NameTable | Positive/negative token fixtures, boundary and recovery tests |
| E3 | Parser and language AST | FrontendInvocation, AstContext, Arena where legal | Grammar-derived fixtures, malformed-input recovery, AST verifier |
| E4 | Declaration collection and semantic checks | NameTable, CompilationSession, diagnostics | Duplicate/unknown/forward-call/type/arity fixtures |
| E5 | Typed semantic representation and Place applicability | AST, session | Required semantic facts and exclusion proofs |
| E6 | Cyrastra IR construction and verifier | AST/session plus new IR module | IR structural, type, CFG and verifier fixtures |
| E7 | ABI classification and LLVM lowering | LLVM toolchain smoke only as prerequisite | Compiler-generated LLVM IR, ABI tests, object inspection |
| E8 | Link/run harness and CLI integration | Driver and build layout | Source-to-object/executable tests and deterministic diagnostics |

## 7. Risks and explicit non-goals

- Do not use the generic AST graph as an excuse to freeze node shape before grammar closure.
- Do not treat byte offsets as final diagnostic columns.
- Do not infer ownership/Place/Drop irrelevance from the current scalar-oriented profile without an approved compiler-checkable proof.
- Do not merge a provisional lexer/parser prototype into the conforming frontend path.
- Do not treat handwritten LLVM fixtures as compiler-generated evidence.
- Do not claim a working compiler or increase the 1/10 milestone score based on documentation or scaffolding.
- Do not change `main`; all project work remains on `develop`.

## 8. Audit disposition

**Repository readiness:** reusable bootstrap/frontend-support foundation exists.  
**Conforming Lexer/Parser readiness:** blocked by Gate A.  
**Typed frontend / source-to-IR readiness:** blocked by Gate A and Gate B.  
**LLVM source backend readiness:** blocked by Gate B and missing compiler-generated IR path.  
**Compiler milestone progress:** unchanged at 1/10 (10%).  
**Implementation authorization:** none granted by this audit.

## 9. Files inspected

- `CMakeLists.txt`
- `src/driver/main.cpp`
- `src/source/source_file.cpp`
- `src/source/source_manager.cpp`
- `src/compiler/compilation_session.cpp`
- `src/compiler/frontend_invocation.cpp`
- `src/diagnostics/diagnostic_engine.cpp`
- `include/cyrastra/source/source_file.hpp`
- `include/cyrastra/source/source_manager.hpp`
- `include/cyrastra/source/source_span.hpp`
- `include/cyrastra/compiler/compilation_session.hpp`
- `include/cyrastra/compiler/frontend_invocation.hpp`
- `include/cyrastra/diagnostics/diagnostic_engine.hpp`
- `include/cyrastra/ast/ast_context.hpp`
- `include/cyrastra/support/arena.hpp`
- `tests/unit/source_manager_test.cpp`
- `tests/unit/frontend_session_integration_test.cpp`
- `tests/unit/ast_context_test.cpp`
- `tests/unit/name_table_test.cpp`
