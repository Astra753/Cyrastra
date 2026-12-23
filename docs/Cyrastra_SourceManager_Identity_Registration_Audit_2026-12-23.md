# Cyrastra — SourceManager Identity & Source Registration Audit — 2026-12-23

**Status:** Non-normative Stage 0 implementation audit.
**Branch:** `develop`
**Scope:** SourceManager registration, SourceId identity, SourceFile ownership and the current tests.
**Authority impact:** None. No source-language path, module, import, duplicate-file or filesystem semantics are approved here.

## 1. Executive result

The Stage 0 SourceManager is an in-memory owner of immutable SourceFile objects. Each manager receives a process-unique 64-bit identity; each registered file receives a nonzero 32-bit local index. The resulting SourceId is qualified by its issuing manager, preventing collisions between sessions/managers that happen to assign the same local index.

The implementation does not load files from disk, canonicalize paths, deduplicate names, model modules/imports, remove or replace sources, or freeze a source-set revision. A source name is currently an opaque owned string, not a validated filesystem path. Repeated names are allowed and create distinct SourceFile objects/IDs. These are implementation facts, not approved language or project semantics.

No production code change is justified by this audit.

## 2. Reviewed files

- `include/cyrastra/source/source_manager.hpp`
- `src/source/source_manager.cpp`
- `include/cyrastra/source/source_file.hpp`
- `src/source/source_file.cpp`
- `include/cyrastra/source/source_id.hpp`
- `include/cyrastra/source/source_span.hpp`
- `tests/unit/source_manager_test.cpp`
- `include/cyrastra/compiler/compilation_session.hpp`
- `src/compiler/compilation_session.cpp`

## 3. Confirmed implementation properties

1. **Manager identity:** a process-global atomic counter allocates nonzero 64-bit manager identities. Allocation uses a relaxed atomic compare/exchange loop and throws on exhaustion rather than wrapping.
2. **File identity:** each SourceManager reserves local index zero as invalid. New files receive the current vector size as their local index; the 32-bit ID space is checked before conversion.
3. **Qualified IDs:** SourceId equality/order includes both manager identity and local index. `SourceManager::get` rejects invalid IDs, foreign manager IDs and out-of-range local indices.
4. **Stable object addresses:** the manager stores `unique_ptr<SourceFile>` in a vector. Vector growth moves owning pointers, not the SourceFile allocations; pointers/references to existing files remain stable until manager destruction.
5. **Immutable registered contents:** SourceFile exposes read-only string views and no mutating API. Once registered, its name and source bytes remain unchanged through the public interface.
6. **Registration is in-memory:** `add_source(name, text)` receives already available strings. There is no filesystem read, encoding conversion, path resolution or content hash.
7. **Names are opaque:** the name is moved into SourceFile unchanged. Empty names, duplicate names, path separators, relative components and embedded bytes are not normalized or rejected by this layer.
8. **No deduplication:** every successful `add_source` call allocates a new ID and SourceFile, even if name and text match a previously registered entry.
9. **Append-only lifetime:** there is no remove, replace, clear or per-file revision API. IDs remain resolvable until the owning SourceManager is destroyed.
10. **Session integration:** CompilationSession owns one SourceManager and FrontendInvocation objects refer to it. Session-validated diagnostic spans resolve against this manager.

## 4. Findings

### SRCM-01 — Source name is not a canonical path identity

The `name` string is stored verbatim. It may be a display label, virtual path, filesystem path or arbitrary caller-provided identifier; the implementation does not distinguish these meanings.

**Risk:** future import/module/cache logic must not treat string equality as canonical file identity or assume that two syntactically different names refer to different physical files.

**Disposition:** keep SourceManager semantics unchanged. A future source-loader/project layer must own path interpretation, canonicalization, filesystem case behavior, symlink policy, virtual source naming and duplicate physical-file handling.

### SRCM-02 — Duplicate registration is allowed

Calling `add_source` twice with the same name/content yields two distinct IDs and two owned SourceFile objects. This is consistent with the current API but leaves duplicate-file policy to a higher layer.

**Disposition:** do not add implicit deduplication. Deduplication could change source provenance and diagnostic ownership; it requires an explicit source-loader/module policy.

### SRCM-03 — Source set is append-only but not frozen

A FrontendInvocation can observe a SourceManager that later receives more files. Existing SourceFile objects stay stable, but there is no source-set revision, immutable snapshot token or declaration that an invocation sees only files present at creation.

**Disposition:** align with the existing Source Lifecycle audit and CYR-DOC-0086. Define semantic snapshot membership before adding imports, project compilation units or cross-file resolution.

### SRCM-04 — Mutation is not thread-safe

The manager identity allocator is atomic, but the per-manager vector is not synchronized. Concurrent `add_source` and `get`/iteration-like access are not supported by an explicit contract and can race.

**Disposition:** retain the current single-owner/single-threaded Stage 0 assumption. Do not infer thread safety from the atomic identity counter. Define concurrency at the session/project level before parallel frontend work.

### SRCM-05 — SourceManager lifetime bounds SourceFile and SourceId usability

A SourceId is a value and may be copied, but its meaning depends on the lifetime of the issuing manager. After manager destruction there is no registry or detached source object that can resolve it. A later manager receives a new process identity, so normal subsequent allocations do not reuse the old qualified identity.

**Disposition:** keep IDs scoped to their manager/session. Any future detached diagnostics, caches or incremental compilation database must retain a suitable source snapshot/owner or use an explicitly versioned persistent identity.

### SRCM-06 — Public SourceFile construction is broader than manager registration

SourceFile has a public constructor and can be created outside a SourceManager, including with an invalid or foreign SourceId. The manager itself only creates files with its own qualified IDs, and `get` returns only manager-owned entries.

**Disposition:** no defect demonstrated in current use. If future APIs accept arbitrary SourceFile objects, they must validate identity/provenance; do not assume that construction alone proves manager ownership.

### SRCM-07 — Registration failure and ID assignment

The local ID is computed before allocating and inserting the SourceFile. If allocation or vector insertion throws, no successful registration is returned and the vector remains unchanged; a later successful registration can use that still-free local index. No partially registered object is exposed by the current API.

**Disposition:** current behavior is appropriate; no change required.

### SRCM-08 — Source text encoding and file loading are outside this layer

SourceManager stores bytes exactly as supplied. It does not validate UTF-8, decode BOMs, normalize line endings, reject NUL bytes, preserve filesystem metadata or report I/O errors.

**Disposition:** keep byte storage separate from approved lexical/encoding policy. A future loader and source authority must define encoding, malformed-input diagnostics and newline policy.

## 5. Existing test coverage

Current SourceManager tests establish:
- nonzero, distinct IDs for registered sources;
- rejection of IDs issued by another manager even when local indices match;
- span ownership/bounds checks through SourceFile slicing;
- LF-based byte-offset line indexing;
- stable source text storage after adding more files.

They do not establish:
- duplicate-name registration policy as an explicit regression test;
- empty/arbitrary source-name policy;
- behavior for embedded NUL or malformed UTF-8 in source bytes;
- manager destruction/detached SourceId behavior;
- source-set snapshot/revision semantics;
- concurrent access;
- filesystem canonicalization or physical-file deduplication.

These omissions are intentional contract gaps unless and until the corresponding higher-level policies are approved.

## 6. Safe Stage 0 conclusions

- SourceManager is an in-memory append-only owner, not a filesystem loader or project database.
- SourceId is manager-qualified and safe against ordinary cross-manager local-index collisions.
- SourceFile object storage remains stable as the manager grows.
- Source bytes and names are immutable through the current public API after registration.
- Names are not canonical paths; duplicate registration is allowed.
- Per-manager mutation is not thread-safe.
- No source-set snapshot/revision contract exists.
- No source-language or module/import policy should be inferred.

## 7. Required closure sequence

1. Resolve AUTH-01 and the approved source/module model.
2. Define source loading, canonical path and duplicate physical-file policy in the appropriate project/source authority.
3. Define source-set membership, snapshot identity and freshness with CYR-DOC-0086.
4. Define encoding and malformed-source behavior in the source/lexical authority.
5. Define project/session concurrency before parallel source registration or frontend analysis.
6. Add tests only for approved policies; preserve manager-qualified provenance through diagnostics and downstream IR.

## 8. Status

- In-memory SourceManager: implemented.
- Manager-qualified SourceId: implemented.
- Stable SourceFile allocation across manager growth: implemented.
- Filesystem loader/path canonicalization: not implemented.
- Duplicate physical-file policy: not defined.
- Source-set snapshot/revision: not implemented.
- Per-manager concurrency contract: not defined.
- AUTH-01, Gate A and Gate B: remain Open.
- Compiler milestone progress: remains 1/10 (10%).
- Production C++ changes: none.

## 9. Changelog

- **2026-12-23:** Audited SourceManager registration, ID allocation, name handling, object lifetime, source-set mutability, concurrency and tests. Recorded SRCM-01…SRCM-08. No C++ change, source authority or gate status changed.
