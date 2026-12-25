# CYR-DEC-SESSION-002-UNIT-001 — P1-01 Compilation-Unit Granularity and Identity Semantics

**Decision ID:** CYR-DEC-SESSION-002-UNIT-001  
**Version:** 0.1.0  
**Date:** 2026-12-25  
**Status:** Accepted within ICP-1 for unit granularity and identity semantics; allocation/encoding remain Open  
**Authority:** Project-owner delegated technical decision authority  
**Scope:** CYR-DOC-0086 SESSION-002 and P1-01 ICP-1 only  
**Branch:** `develop`

## 1. Decision

### 1.1 ICP-1 compilation-unit granularity

For ICP-1, one physical source file is exactly one source compilation unit per compilation invocation.

- A compilation invocation admits exactly one physical source file and therefore exactly one CompilationUnit.
- Multiple physical source files in one compilation unit are excluded.
- Cross-unit references, imports, modules, packages and multi-file declaration collection are excluded.
- This is a first-slice boundary only; it does not define the eventual full-language module/package model.

### 1.2 CompilationUnitId semantics

The canonical 0086 identity domain is **CompilationUnitId**.

- It identifies one logical compilation unit within the relevant immutable snapshot.
- Under ICP-1, exactly one CompilationUnitId is bound to the single admitted physical source file for the invocation.
- CompilationUnitId is a distinct typed domain from SourceFile identity, SourceRevision, SnapshotId, CompilationSessionId, project identity and declaration/Symbol identity.
- It is opaque and snapshot-scoped for ICP-1. Equality outside the same validated snapshot/unit context is not promised.
- Cross-snapshot persistence or stability across path moves, content revisions or compiler invocations is not promised.
- A CompilationUnitId is not derived by reinterpreting a path, filename, SourceManager identity, SourceId or memory address.

The descriptive `SourceUnitId` terminology appearing in older P1-01 decisions is reconciled as referring to the compilation-unit identity concept owned by 0086. It does not introduce a second canonical identity domain or field. New schemas should use the owner-defined CompilationUnitId reference.

## 2. Source file and revision separation

A physical source file is an input locator/object; a source revision identifies the admitted immutable contents/revision of that input. CompilationUnitId identifies the compilation unit formed under the language/build contract. These concepts are related but not interchangeable.

- A path is not a SourceFile identity or SourceRevision by itself.
- SourceRevision and generated-input revision rules remain owned by SESSION-007 and the source/build authorities.
- Rename/move continuity and content-addressed identity are not decided here.
- SnapshotId binds the applicable source-file/revision and CompilationUnitId references; it does not replace them.

## 3. Explicitly Open

- CompilationUnitId width, representation, allocation algorithm, collision handling, serialization and persistence.
- SourceFileId and SourceRevision schemas, canonical path/URI policy, content digest and rename/move semantics (SESSION-007 and source/build authorities).
- Multi-file, module, package, generated-unit and cross-unit identity models for later language profiles.
- Project/workspace identity and cross-project namespace semantics (SESSION-005).
- Snapshot descriptor encoding and canonicalization (SESSION-007).
- Cache/incremental reuse and cross-snapshot unit mapping (SESSION-010…013).

## 4. Consequences

- SESSION-002 is partially disposed: ICP-1 granularity and conceptual CompilationUnitId semantics are Accepted; concrete allocation/encoding and future multi-file models remain Open.
- D09 `source_unit_identity_ref` must resolve to the 0086-owned CompilationUnitId domain, not a D09-local SourceUnitId or SourceFileId.
- The older P1-01 `SourceUnitId` label is not a separate canonical type.
- No compiler implementation, source manager redesign, cache schema or serialization is authorized.
- Gate A and Gate B remain Open; compiler implementation progress is unchanged.

## 5. Conformance obligations

Future tests must reject:
- admitting two physical source files into one ICP-1 compilation invocation;
- treating SourceFile identity or SourceRevision as CompilationUnitId;
- treating path/filename or process-local SourceId as CompilationUnitId;
- reusing a CompilationUnitId across snapshots without an explicit owner-defined mapping;
- inventing a second canonical SourceUnitId alongside CompilationUnitId;
- issuing D09 evidence when its source-unit reference does not resolve through the 0086-owned unit identity.

## 6. Changelog

- **0.1.0 — 2026-12-25:** Accepts ICP-1 one-physical-file/one-compilation-unit granularity and conceptual CompilationUnitId semantics. Concrete allocation/encoding, source revision and future multi-file identity remain Open.
