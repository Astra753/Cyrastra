# Cyrastra — CompilationSession / FrontendInvocation Boundary Audit — 2026-12-23

**Status:** Non-normative Stage 0 implementation audit. No source-language rule, owner decision, gate closure, or frontend implementation authorization.
**Branch:** `develop`
**Audited baseline:** `52dfd351c589cabf56d537df8fa5c2f6e4b266e3`

## 1. Scope

Rechecked the current `CompilationSession`, `FrontendInvocation`, source and diagnostic ownership APIs, integration tests, and prior session/source lifecycle audits. This pass focuses on what the session and invocation boundaries actually guarantee, where state is shared, and what is missing before a project/module/incremental model can safely be built.

## 2. Confirmed implementation

- A session owns one append-only `SourceManager`, one `DiagnosticEngine`, and zero or more heap-allocated `FrontendInvocation` objects.
- Each invocation owns its own generic `AstContext` and `NameTable`, but only borrows the session's live `SourceManager`.
- Invocation object addresses remain stable when the owning vector grows because the vector stores `unique_ptr`.
- Each invocation can create AST headers for any currently registered source in the shared manager. There is no invocation-specific source membership.
- Session diagnostics are shared by all invocations. The span-aware session method checks manager identity and byte-range containment, but it does not associate a diagnostic with the invocation that produced it.
- `clear_diagnostics()` clears the single session-wide diagnostic store; it does not reset any invocation AST/name state or source state.
- Session and invocation lifetime is currently synchronous and non-movable; same-session concurrent mutation is not supported by a defined contract.

## 3. Findings

### CSI2-01 — FrontendInvocation has no stable identity

The session exposes invocations by vector index and returns raw pointers, but no invocation ID, generation, lifecycle state, or explicit handle type exists. An index is only a current container position, not a durable identity suitable for future evidence, diagnostics, dependency records, or cache keys.

**Disposition:** Do not invent an InvocationId now. Decide whether the future semantic unit is a file, module, pass execution, or compilation attempt, then define identity and lifetime in the owning project/snapshot contract.

### CSI2-02 — Invocation source membership is not represented

An invocation stores a reference to the entire session SourceManager. `create_node_header` accepts any source known to that manager, regardless of which invocation originally caused the source to be registered. Two invocations can therefore construct AST headers over the same source, and either can access sources added after invocation creation.

**Disposition:** This is current Stage 0 behavior, not proof of multi-file or module compilation. Source membership must be represented by an approved immutable source-set/module snapshot before per-invocation source restrictions or tests are added.

### CSI2-03 — Invocation-local AST/name state is not linked to shared semantic state

AST and NameTable are isolated per invocation, but there is no declaration inventory, shared SymbolId authority, cross-invocation reference table, module graph, or explicit merge/ownership boundary. NameTable identity is local to each invocation and cannot by itself serve as a project-wide declaration identity.

**Disposition:** Preserve local storage isolation. Define project/module semantic ownership and the source declaration → SymbolId → lowered function identity chain through the existing Gate A/Gate B authorities; do not make NameId global by assumption.

### CSI2-04 — Diagnostics lose invocation attribution at the session boundary

The session report API receives severity, code, message and optional span only. It cannot identify the producing invocation or phase. Since the store is session-global, a consumer cannot reliably partition records by invocation, retry, or pass. Clearing diagnostics also clears records for every invocation.

**Disposition:** GA-16 / CYR-DOC-0008 must own producer identity, phase, snapshot provenance, deterministic ordering, retry/deduplication and recovery policy. Do not add a guessed invocation parameter or treat insertion order as a stable diagnostic key.

### CSI2-05 — Session API exposes mutation without a transaction/snapshot boundary

Callers can register sources and create invocations at any time. There is no explicit “input collection complete”, freeze, revision, or transaction boundary. A pass cannot state which exact source set it consumed, and there is no API-level mechanism to reject late mutation.

**Disposition:** Resolve source-set identity, snapshot compatibility and evidence freshness under CYR-DOC-0086/VLU and project/module authorities. Do not add a mutable boolean freeze switch or revision counter without an owner-defined lifecycle.

### CSI2-06 — Invocation storage lifetime is safe, but returned pointers have narrow validity

The session owns invocation objects until session destruction. The raw pointer returned by `frontend_invocation(index)` remains valid while the session and that invocation remain alive; there is no erase API today. This is not a durable external handle contract, and it does not imply thread-safe concurrent access to invocation internals.

**Disposition:** Keep raw access internal to current Stage 0 usage. If invocations become addressable from asynchronous jobs, diagnostics, or caches, introduce an owner-approved handle/generation and synchronization/lifetime model first.

### CSI2-07 — Reset, retry and incremental reuse cannot be expressed safely

There is no operation to reset an invocation's AST/NameTable, rebind it to a new source revision, or invalidate downstream facts. Clearing diagnostics alone leaves all other state intact. Reusing an invocation for changed inputs would therefore have no defined correctness boundary.

**Disposition:** Do not add reset/reuse or incremental cache behavior yet. Tie invalidation to the approved snapshot, pass dependency and evidence lifecycle; initially prefer rebuilding a fresh invocation when the future contract specifies a new attempt.

### CSI2-08 — The current session is a storage aggregate, not a project compilation context

No project root, target configuration, module/import graph, file loader, canonical path identity, package dependency graph, build configuration, or artifact namespace is owned by CompilationSession. Its current responsibilities are intentionally smaller than a future project driver.

**Disposition:** Keep project loading/build orchestration above the Stage 0 session. Do not overload CompilationSession with filesystem, module, target, or cache responsibilities before their architecture and contracts are decided.

## 4. Test coverage assessment

Current tests establish independent sessions, shared session sources/diagnostics, invocation-local AST/name ownership, stable invocation addresses, span validation, and diagnostic clearing. They do not establish or authorize:
- invocation identity or source membership;
- late-source visibility as a supported compilation guarantee;
- cross-invocation declaration resolution or semantic merging;
- diagnostic producer attribution or per-invocation clearing;
- snapshot freeze/revision or stale-evidence rejection;
- reset/retry/reuse/incremental invalidation;
- same-session concurrency or asynchronous invocation lifetime.

These gaps should not be filled with characterization tests that accidentally turn current incidental behavior into a language/project contract. Add tests only after the relevant owners approve the boundary.

## 5. Required follow-up order

1. Resolve AUTH-01 and the Gate A source grammar/type/semantic profile.
2. Decide project/module/source membership and the semantic compilation-unit granularity.
3. Close CYR-DOC-0086 snapshot identity, source-set membership, revision and compatibility.
4. Close GA-07/GA-14 declaration and SymbolId ownership before cross-unit resolution.
5. Close GA-16 diagnostic producer/provenance/order/recovery policy.
6. Define invocation lifecycle, retry and invalidation as part of the accepted pass/evidence model.
7. Only then add snapshot-bound invocation APIs, project context, parallelism or incremental reuse.

## 6. Status

- Current Stage 0 session/invocation object ownership: sound in inspected synchronous paths.
- Invocation identity and source membership: not modeled.
- Cross-invocation semantic context: not implemented.
- Invocation-attributed diagnostics: not implemented.
- Source-set transaction/snapshot: not implemented.
- Reset/retry/incremental invalidation: not implemented.
- Project/module/build context: not implemented in CompilationSession.
- No production C++ change justified by this audit.
- AUTH-01, Gate A and Gate B remain Open.
- Compiler milestone progress remains 1/10 (10%).

## 7. Changelog

- **2026-12-23:** Added CSI2-01…CSI2-08 after revalidating the session/invocation API and integration tests. No production code, language authority, owner decision or gate status changed.
