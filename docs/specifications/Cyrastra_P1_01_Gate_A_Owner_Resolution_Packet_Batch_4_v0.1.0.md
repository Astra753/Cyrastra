# Cyrastra Gate A — Owner Resolution Packet, Batch 4
## GA-14 Stable Name/Declaration Identity and GA-16 Minimum Diagnostic Protocol

**Document ID:** CYR-P1-01-GATE-A-OWNER-RESOLUTION-BATCH-4  
**Version:** 0.1.0  
**Date:** 2026-12-25  
**Status:** Owner review packet / Proposed — no decisions approved  
**Branch:** `develop`  
**Canonical authority:** `docs/Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md` remains the sole Gate A decision register. This packet is supporting analysis only.

## 1. Purpose and non-authorization

This packet makes the remaining GA-14 and GA-16 decisions reviewable as bounded choices. It separates semantic name binding from representation identity, and diagnostic facts from their rendering.

It does not approve identifier syntax, Unicode normalization, source coordinates, diagnostic codes/severity, message wording, parser recovery, symbol-ID persistence or any compiler API. It does not close GA-07, GA-15, GA-14 or GA-16, and it does not authorize Lexer/Parser or semantic implementation.

## 2. Current state and dependencies

| Decision | Current canonical state | Required dependency |
|---|---|---|
| GA-14 — name resolution | Proposed | GA-02 source-unit scope; GA-07 declaration inventory/order; GA-15 visibility; GA-16 diagnostic reporting; CYR-DOC-0084 representation; CYR-DOC-0086 snapshot identity |
| GA-16 — diagnostics | Proposed | CYR-DOC-0008 authority recovery/reconciliation; source coordinate contract; producer phases; recovery/pass barriers; deterministic ordering |
| GA-07 — declaration visibility/order | Open | Determines when the declaration set is complete and forward references can bind |
| GA-15 — visibility/linkage | Proposed | Eligibility filtering must precede successful binding; object linkage remains a separate layer |
| GA-05 — source type identity | Open / blocking | Type diagnostics and signature binding must consume approved source Type identity |

GA-14 is not a synonym for string lookup. GA-16 must report semantic failures without repairing or redefining semantic meaning.

## 3. Identity domains that must remain distinct

| Domain | Meaning | Must not be substituted by |
|---|---|---|
| Source spelling | Exact identifier token text under the approved lexical/equality policy | Stable declaration identity |
| Source occurrence | One identifier occurrence with source snapshot and span provenance | AST node identity |
| AST node identity | Identity of a node in one AST allocation/lifetime domain | Symbol identity |
| SymbolId | Resolved declaration identity in its specified owner/context | Name text, byte offset, AST node ID |
| FunctionId / ParameterId | Optional role-specific declaration identities, if owner contracts define them | LLVM/COFF symbol or physical parameter location |
| CompilationSnapshotId | Immutable compatibility context for source/configuration facts | Source file ID or content hash alone |
| Backend symbol | Target object/linkage representation | Source visibility or source declaration identity |

A design may use one general SymbolId with a declaration-kind tag, or role-specific FunctionId/ParameterId types. It must not silently mix both models. Whichever representation is selected, the source semantic identity contract must be stable and independently validated.

## 4. GA-14 owner choices

### 4.1 Namespace and lookup bundle

**Candidate recommendation, not approved:** adopt the bounded bundle already presented in Batch 2:

- one compilation-unit-wide namespace for ordinary function declarations;
- one independent parameter namespace per function;
- reject duplicate function names within the unit;
- reject duplicate parameter names within a function;
- allow a parameter and a function to share spelling because call-target and value-reference lookup occur in distinct syntactic/name categories;
- no overloads, shadowing, nested scopes or implicit name rewriting in P1-01;
- lookup is exact under an owner-approved identifier equality rule;
- visibility eligibility is checked before a successful binding is published.

This is conditional on GA-02, GA-07, GA-15 and the lexical identifier contract. It does not imply that ASCII or case sensitivity is already approved.

### 4.2 Declaration collection and identity allocation

Candidate phase order:

1. Bind the invocation to one immutable CompilationSnapshotId.
2. Parse source declarations and identifier occurrences, retaining exact source provenance.
3. Validate declaration syntax and profile eligibility.
4. Collect the complete declaration inventory permitted by GA-07.
5. Detect duplicate declarations before publishing callable candidates.
6. Assign declaration identities in the identity domain owned by the approved symbol authority.
7. Apply GA-15 source visibility/eligibility.
8. Resolve each occurrence exactly once to a declaration identity or an explicit failure state.
9. Publish binding facts with producer, schema version, snapshot, subject and dependency provenance.
10. Construct call edges only from resolved declaration identities.

The exact ordering of identity allocation versus duplicate filtering is an owner choice, but invalid/duplicate declarations must never become indistinguishable from valid callable declarations. Recovery identities, if any, must be explicitly marked and unusable by semantic consumers.

### 4.3 SymbolId lifetime and stability alternatives

| Option | Semantics | Benefits | Costs |
|---|---|---|---|
| A — snapshot-local IDs | IDs are valid only within one immutable compilation snapshot | Simple ownership, no false promise of cross-revision stability | Reparse creates new IDs; consumers must use snapshot compatibility and provenance |
| B — session-stable declaration handles | IDs may survive revisions when a declaration is proven unchanged | Supports incremental IDE workflows | Requires declaration matching, tombstones, generation/revision rules and collision-safe reuse |
| C — globally persistent IDs | IDs persist across sessions/projects | Strong external identity | Requires durable identity storage, migration, rename semantics, project identity and distributed uniqueness |

**Recommendation for P1-01:** Option A. P1-01 is one source unit and does not require persistent identity across edits or sessions. Future incremental compilation may introduce a separate stable external identity without changing the meaning of snapshot-local SymbolId.

A SymbolId must carry or resolve through an explicit owner/context. A bare integer is not globally meaningful. Equality, allocation scope, invalidation, stale-handle behavior and cross-snapshot rejection must be normative.

### 4.4 Binding result states

A reference must produce exactly one explicit outcome:

- Resolved — exactly one eligible declaration identity.
- Unresolved — no eligible declaration matches.
- Ambiguous — multiple eligible declarations remain after approved lookup.
- Invalid — source occurrence or declaration is malformed/recovery-only.
- Unsupported — the construct is outside the approved profile.
- Stale/Foreign — an identity or fact belongs to an incompatible snapshot/owner.

Do not collapse these into null, sentinel IDs or a best-effort textual fallback. Ambiguous may be unreachable in a no-overload profile, but its representation should be defined or explicitly excluded by a proof of uniqueness.

### 4.5 Name identity and equality remain separate

Case sensitivity, Unicode normalization, permitted code points, escapes, malformed UTF-8 and keyword matching belong to the lexical/source identity authority. A case-sensitive namespace decision does not specify Unicode normalization. A byte-exact NameTable implementation does not prove that byte equality is the language rule.

No normalization may silently alter source spelling or source spans. If normalization is approved, collision detection must operate under the specified canonical equivalence while diagnostics retain original source provenance.

## 5. GA-16 minimum diagnostic contract

### 5.1 Required conceptual fields

Every diagnostic event should be attributable to:

- stable machine-readable diagnostic code;
- severity/category under the approved diagnostic authority;
- producing phase and producer identity/version;
- primary source location and zero or more related locations;
- CompilationSnapshotId and relevant SourceUnitId/revision;
- related semantic identities, when valid;
- explicit synthetic/recovery provenance when no direct source span exists;
- stable ordering key or sufficient fields to derive one.

This is a conceptual contract, not a prescribed struct or wire format. Exact field names and serialization remain open.

### 5.2 Coordinate representation alternatives

| Option | Benefits | Costs |
|---|---|---|
| A — UTF-8 byte offsets internally | Natural for current UTF-8 byte storage/slicing; exact half-open ranges | Display columns and editor protocol positions require conversion |
| B — Unicode scalar offsets | Character-oriented positions | Requires mapping to bytes; scalar columns still differ from grapheme/display columns |
| C — UTF-16 code-unit offsets | Direct fit for common LSP/editor position units | Awkward for UTF-8 storage and supplementary characters |
| D — dual canonical byte ranges + derived positions | Stable storage coordinates plus explicit presentation conversion | Requires snapshot-bound line index and well-defined conversion policy |

**Recommendation for P1-01:** Option D. Keep source storage ranges in canonical half-open UTF-8 byte offsets, with a snapshot-bound line index and explicit conversion to display/editor coordinates. This aligns with current Stage 0 storage without pretending the implementation has already established the language authority.

Owner closure must still specify:
- accepted source encoding and invalid-sequence behavior;
- LF, CRLF and isolated CR treatment;
- BOM handling;
- line/column base for each external protocol;
- tab expansion/display-column policy;
- Unicode scalar and UTF-16 conversion;
- whether grapheme clusters affect presentation only;
- empty-file and EOF zero-length span rules.

Internal byte offsets must not be presented as user-visible character columns.

### 5.3 Stable diagnostic identity and severity

**Recommendation:** diagnostic codes are stable machine-readable identifiers independent of localized wording. The P1-01 minimum set should cover:

- lexical invalid input;
- syntax/missing-token failure;
- duplicate function declaration;
- duplicate parameter declaration;
- unresolved function reference;
- unresolved parameter reference;
- invalid/foreign/stale symbol reference;
- unsupported declaration or construct;
- call arity mismatch;
- argument type mismatch;
- return type mismatch;
- prohibited call-graph cycle, only if GA-08 excludes recursion;
- internal compiler/contract failure distinct from source errors.

Exact code spellings, numeric ranges, severity taxonomy, warning/note policy and versioning remain CYR-DOC-0008 owner decisions. Do not invent public codes in the implementation before reconciliation.

### 5.4 Deterministic ordering

Candidate ordering tuple:

1. source-unit order under the approved one-file profile;
2. primary start byte offset;
3. primary end byte offset;
4. phase rank from a fixed approved phase ordering;
5. stable diagnostic code;
6. stable semantic subject identity or a deterministic producer-local tie-breaker.

This is a proposal only. The final ordering must not depend on hash-map iteration, thread scheduling, allocation addresses, filesystem enumeration or localized message text.

For a cycle diagnostic, the contract must decide whether to emit one diagnostic per strongly connected component or another bounded grouping. If one primary edge is selected, the selection must be deterministic and related edges must be attached in a stable order. Do not emit an unbounded set of overlapping cycle reports.

### 5.5 Pass gating and recovery

- Lexical/parser recovery nodes must be marked invalid and retain recovery provenance.
- Invalid declarations cannot silently enter the valid callable declaration inventory.
- Unresolved/ambiguous names cannot be converted into guessed SymbolIds.
- A downstream phase may continue only if its contract proves that the invalid input is irrelevant and safe to inspect.
- Object emission must be blocked by source errors unless an explicit partial-output contract is approved.
- Diagnostic deduplication must use stable event identity/provenance, not message-string equality.
- Internal compiler errors must not be disguised as user syntax errors.

IDE fix-its, localization, rich multi-file aggregation, interactive recovery and long-term compatibility policy may be deferred. Stable codes, source-coordinate semantics, snapshot provenance, deterministic ordering and emission gating cannot be deferred from the minimum compiler contract.

## 6. Producer authority and ownership

| Concern | Owner / producer boundary |
|---|---|
| Snapshot identity and compatibility | CYR-DOC-0086 |
| Frontend phase orchestration and fact lifecycle | CYR-DOC-0085 |
| Declaration parsing/provenance | Lexer/parser under approved source grammar |
| Declaration inventory and duplicate detection | Declaration-collection analysis |
| Source lookup and binding facts | Name-resolution analysis; consumes approved GA-14/GA-15 rules |
| Call edges and cycle diagnostics | Call-graph analysis; consumes only resolved identities |
| Diagnostic code/severity authority | CYR-DOC-0008 once authenticated/reconciled |
| Diagnostic event storage/transport | Diagnostic subsystem |
| Coordinate conversion/rendering | Source map/diagnostic presentation layer |
| Lowering preservation of source identity/provenance | CYR-DOC-0088 |

DiagnosticEngine is not the semantic authority for name resolution. NameTable is not the language authority for identifier equality. CYR-DOC-0086 does not own source lookup semantics. CYR-DOC-0085 coordinates fact validity but does not invent producer facts.

## 7. Closure evidence required

| Decision | Required evidence |
|---|---|
| GA-14 namespaces | Positive and negative fixtures for unique names, duplicate functions, duplicate parameters and cross-kind spelling collision |
| GA-14 declaration identity | Binding resolves to one stable declaration identity; no textual re-resolution downstream |
| GA-14 context validity | Cross-snapshot, foreign-owner, stale and invalid/recovery identity rejection |
| GA-14 equality | Exact identifier equality/normalization and malformed-encoding fixtures after lexical approval |
| GA-16 coordinates | ASCII, multibyte UTF-8, supplementary scalar, CRLF/LF/CR, tabs, BOM, invalid encoding and EOF boundary fixtures |
| GA-16 stable codes | Same semantic failure maps to the same code independent of message wording/localization |
| GA-16 deterministic ordering | Repeated and reordered producer execution yields identical ordered diagnostic records |
| GA-16 provenance | Every diagnostic maps to the correct source snapshot and producer/phase |
| GA-16 recovery/gating | Invalid declaration/reference cannot leak into successful binding or object emission |
| GA-16 cycles | Bounded deterministic cycle grouping and primary-edge selection, conditional on GA-08 |

## 8. Required owner decisions

1. Approve/edit namespace bundle and cross-kind collision behavior.
2. Choose SymbolId lifetime: snapshot-local, session-stable or globally persistent.
3. Define identity owner, equality, allocation scope, generation and stale/foreign behavior.
4. Approve exact identifier equality/normalization in the lexical authority.
5. Authenticate/reconcile CYR-DOC-0008 or authorize a new versioned diagnostics authority.
6. Choose canonical coordinate model and all source-encoding/newline/display conversion rules.
7. Approve stable code/severity/versioning policy.
8. Approve deterministic ordering and cycle grouping/primary-edge policy.
9. Approve recovery states, phase barriers and object-emission gating.
10. Define which diagnostic presentation enhancements are deferred.

## 9. Status and non-claims

- Every recommendation in this packet is Proposed.
- GA-14 and GA-16 canonical statuses remain Proposed.
- GA-07 remains Open; GA-15 remains Proposed.
- GA-05 remains Open / blocking.
- Gate A and Gate B remain Open.
- CYR-DOC-0008 has not been recovered/authenticated by this packet.
- No grammar clause, public diagnostic code, identity API, parser, resolver or diagnostic implementation is authorized.
- Compiler implementation progress remains **1/10 (10%)**.

## 10. Changelog

- **2026-12-25:** Initial GA-14/GA-16 owner-resolution packet. Separates source spelling, occurrence, AST identity, SymbolId, snapshot identity and backend symbols; proposes snapshot-local SymbolId for P1-01; compares coordinate strategies; specifies minimum diagnostic provenance, ordering and gating obligations. No owner decision approved.
