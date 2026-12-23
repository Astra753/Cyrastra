# Cyrastra — Source Lifecycle & Diagnostics Revalidation Audit — 2026-12-23

**Status:** Non-normative Stage 0 implementation audit. No source-language rule, owner decision, gate closure, or frontend implementation authorization.
**Branch:** `develop`
**Audited baseline:** `93cbcc10a261435be2f0f63d3776f8b532912fbc`

## 1. Scope

Revalidated the source/session/diagnostic boundary after the earlier Compilation Session & Frontend Infrastructure audit. Reviewed:

- `SourceManager` declaration and implementation;
- `SourceFile` declaration and implementation;
- `CompilationSession` and `FrontendInvocation`;
- `Diagnostic` and `DiagnosticEngine`;
- source-manager, session, frontend-session integration and diagnostic unit tests.

This pass focuses on object lifetime, pointer/view stability, mutation visibility, invocation reuse, diagnostic lifetime and what the tests actually establish. It does not infer module, import, snapshot, incremental-build or diagnostic semantics.

## 2. Confirmed properties

1. **SourceFile object addresses survive SourceManager vector growth.** The manager stores `unique_ptr<SourceFile>`; vector reallocation moves the owning pointers, not the allocated SourceFile objects. The source-manager test verifies source text stability after additional files are inserted.
2. **Source text and names are immutable after insertion.** `SourceFile` exposes non-owning string views over owned strings and no mutation API. Those views remain valid while the SourceFile remains alive.
3. **FrontendInvocation lifetime is bounded by CompilationSession.** The session owns invocations through `unique_ptr`. Member declaration order is sources, diagnostics, invocations; normal reverse destruction destroys invocations before their referenced SourceManager.
4. **Invocation object addresses survive growth of the invocation vector.** The vector relocates `unique_ptr` objects, while each invocation remains separately allocated. Existing tests cover stable invocation addresses.
5. **SourceId is manager-qualified.** A foreign manager's identifier is rejected even if its local index matches.
6. **Session-level span validation is enforced at AST-header and diagnostic entry points.** Both check that the source belongs to the session and that the byte range is contained by the file.
7. **DiagnosticEngine's returned vector is explicitly a non-owning view.** Its references/iterators may be invalidated by a later report or clear; this is documented in the header.

## 3. Findings

### SLD-01 — Invocation observes a live SourceManager, not a frozen source set

`FrontendInvocation` stores a reference to the session's `SourceManager`. It does not capture the source count, revision, content digest or immutable source-set token at creation. Therefore, a source added after invocation creation is visible to that invocation's later `create_node_header` calls.

This is a confirmed implementation behavior, not a selected language or module rule. Existing integration tests add all sources before creating invocations and do not test late insertion.

**Disposition:** Keep the behavior undocumented as a compilation guarantee. Before multi-file, parallel or incremental frontend work, the owner contracts must define source-set snapshot/revision semantics and bind semantic evidence to the exact snapshot. Add tests only after the snapshot contract is selected.

### SLD-02 — Session diagnostics are lifetime-coupled to the session's source storage

A diagnostic stores a `SourceSpan` containing a manager-qualified `SourceId`, not an owning source reference. The span can be resolved through the session's SourceManager while the session is alive. The current API does not provide a detached diagnostic snapshot or a renderer that owns the source text.

**Disposition:** This is acceptable for the current session-owned Stage 0 model. Any future API that returns diagnostics beyond session lifetime must either retain the source snapshot or materialize the required source identity/location data. Do not add a detached representation before the diagnostic and snapshot authorities define it.

### SLD-03 — Invocation and session reset/reuse semantics remain absent

There is no API to remove an invocation, reset its AST/name state, or reuse an invocation for another source revision. `clear_diagnostics()` clears only diagnostic records and the error count. It does not invalidate source files, AST nodes, interned names or any future semantic facts.

**Disposition:** Preserve the narrow clear operation. Retry, reset and incremental-reuse semantics must be designed with snapshot/evidence invalidation; do not reinterpret diagnostic clearing as a compilation reset.

### SLD-04 — The current test suite does not establish late-source or repeated-pass safety

The tests establish source and invocation address stability, cross-session isolation, span validation and diagnostic clearing. They do not establish:
- visibility policy for sources added after invocation creation;
- behavior when one invocation is reused against changed source membership;
- diagnostic/source lifetime beyond the session;
- deterministic ordering across independent diagnostic producers;
- concurrent mutation or reporting.

**Disposition:** These are coverage gaps against future contracts, not regressions in the currently documented Stage 0 surface. Add focused tests when the relevant contract is approved.

### SLD-05 — Source span validation is a boundary responsibility, not a DiagnosticEngine invariant

The session wrapper validates source ownership and range. The lower-level `DiagnosticEngine::report(..., SourceSpan)` accepts a span without a SourceManager and therefore cannot validate it. This is consistent with the separation between a generic storage engine and a session-aware boundary, but callers must not mistake the low-level overload for a validated API.

**Disposition:** Keep the lower-level engine generic. Frontend producers should report through the session-aware API or a future explicitly validated diagnostic sink. GA-16 must define producer identity, provenance, ordering, recovery and freshness before expanding the diagnostic contract.

### SLD-06 — No immediate SourceManager/SourceFile lifetime defect found

The reviewed ownership model keeps SourceFile allocations stable across manager-vector growth and destroys invocation references before the manager. No use-after-free or invalidation defect was identified in the inspected synchronous Stage 0 paths.

This finding does not establish thread safety. The manager's vector and session containers remain mutable without synchronization; same-session concurrent mutation is not supported by an approved contract.

**Disposition:** No code change. Retain the single-owner/single-threaded assumption until a concurrency design and tests exist.

## 4. Corrected understanding of the infrastructure boundary

- Multiple files can be stored in one SourceManager; that is not module compilation.
- Multiple invocations can share one session's live source storage; that is not snapshot isolation.
- Stable SourceFile pointers across vector growth do not make SourceManager mutation thread-safe.
- A manager-qualified SourceId establishes manager provenance, not source revision identity.
- A stored SourceSpan is not a self-contained diagnostic location after the owning source storage is gone.
- Clearing diagnostics does not invalidate or rebuild AST/name/semantic state.
- The current implementation has no incremental compilation cache or invalidation model.

## 5. Required follow-up order

1. Resolve AUTH-01 and the Gate A source grammar/type/semantic profile.
2. Define compilation-unit/module ownership and invocation granularity.
3. Close CYR-DOC-0086 snapshot identity, source-set membership, revision and compatibility.
4. Close GA-16 diagnostic producer/provenance/order/recovery policy.
5. Define reset/retry and evidence invalidation as part of the accepted snapshot/pass lifecycle.
6. Only then add snapshot-bound APIs, late-source tests, repeated-pass tests or parallel execution support.

## 6. Status

- Current Stage 0 ownership and synchronous source lifetime: sound in inspected paths.
- Frozen source-set snapshot: not implemented.
- Invocation revision binding: not implemented.
- Detached diagnostic snapshot: not implemented.
- Reset/reuse/incremental invalidation: not implemented.
- Same-session concurrency: no supported contract.
- Immediate C++ code correction: none identified.
- AUTH-01, Gate A and Gate B: remain Open.
- Compiler milestone progress: remains 1/10 (10%).

## 7. Changelog

- **2026-12-23:** Revalidated source/session/diagnostic lifetime and test coverage; recorded SLD-01…SLD-06. No C++ code, language authority, owner decision or gate status changed.
