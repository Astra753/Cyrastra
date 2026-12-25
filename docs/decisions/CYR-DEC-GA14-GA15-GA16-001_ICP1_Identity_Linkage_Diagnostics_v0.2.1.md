# CYR-DEC-GA14-GA15-GA16-001 — ICP-1 Identity, Linkage and Minimum Diagnostics

**Date:** 2026-12-25  
**Version:** 0.2.1  
**Status:** Accepted within ICP-1/P1-01, with explicitly listed GA-16 subcontracts Open  
**Branch:** `develop`  
**Authority:** Delegated technical-decision authority. Cross-checked against the canonical Gate A register, CYR-SPEC-P1-01 v0.9.0, GA-14/15/16 integrated audit, Owner Decision Agenda v0.1.8, frontend diagnostic proposal, snapshot/identity audits, and Stage 0 source-span/diagnostic architecture.

## 1. Decision summary

This decision closes the source-semantic and bounded-profile portions of GA-14 and GA-15, and accepts a minimum fail-closed diagnostic contract for GA-16 within ICP-1. It does not approve concrete grammar or lexical productions, freeze C++ APIs or serialized identity schemas, define public ABI or COFF mangling, recover CYR-DOC-0008, or authorize Lexer/Parser implementation.

## 2. GA-14 — namespaces, lookup and declaration identity

### 2.1 Namespace model

ICP-1 has exactly two source declaration namespaces:

1. **Function namespace:** one namespace for all ordinary function declarations in the source unit.
2. **Parameter namespace:** one independent namespace per function, containing only that function's parameters.

The namespaces are distinct. A function and a parameter may have identical source spelling because their reference positions are syntactically distinct. Function-call references are resolved only in the function namespace; ParameterReference nodes are resolved only in the containing function's parameter namespace.

No local-variable, nested-block, type, module, label, overload or method namespace is admitted by ICP-1.

### 2.2 Uniqueness and equality

- Function names must be unique within the source unit.
- Parameter names must be unique within their containing function.
- Duplicate declarations are invalid; neither duplicate may be silently selected as the binding target.
- Lookup is exact and case-sensitive. No case folding, alias rewriting or Unicode normalization is performed by name resolution.
- Identifier repertoire, source decoding, token boundaries and the precise lexical representation remain owned by the lexical contract. This decision does not approve ASCII-only or Unicode identifier syntax.

### 2.3 Lookup and declaration collection

- The complete function declaration inventory is collected before any function body/reference resolution, consistent with GA-07.
- A function reference resolves only to one unique, valid function declaration in the same source unit.
- A parameter reference resolves only to one unique parameter of the current function.
- Forward function references are permitted within the same unit.
- Overload resolution, implicit rewriting, cross-unit lookup, imported declarations and external function declarations are excluded.
- Unresolved references, duplicate-name conflicts, references to invalid/recovery declarations and foreign/stale identities fail closed. No fallback binding is synthesized.

### 2.4 Declaration identity and lifetime

- A successful binding denotes an opaque declaration identity, not a spelling, source offset, AST node address, PlaceId, ValueId, LLVM value or backend symbol name.
- Identity is scoped to the owning immutable CompilationSnapshotId and SourceUnitId.
- Identity is stable for the lifetime of that exact snapshot; it is not promised to persist across edits, reparses, revisions or compiler sessions.
- Any new snapshot invalidates binding facts and dependent call/type/effect facts unless a separate approved cross-snapshot proof establishes compatibility.
- Invalid, unresolved, duplicate and recovery declarations do not receive a valid callable/bindable identity.
- Concrete SymbolId bit layout, allocation API, serialization and interning strategy remain implementation-contract work and are not fixed here.

## 3. GA-15 — source visibility and linkage

- Every ICP-1 source function has internal visibility limited to its one source compilation unit.
- Same-unit calls are permitted subject to GA-14 resolution and GA-06 call constraints.
- Public/exported declarations, external declarations, imports, cross-unit calls and externally callable source ABI are excluded from ICP-1.
- Source visibility is distinct from LLVM linkage, COFF storage class, object symbol spelling, mangling and physical ABI.
- The backend must preserve the source-level internal-only boundary. The exact LLVM linkage mode, COFF local-symbol representation, mangling, collision policy, dead-function emission and object symbol naming remain owned by the backend/toolchain contracts.
- This decision does not imply that every internal function must be emitted, nor does it choose an optimization or dead-stripping policy.

## 4. GA-16 — minimum deterministic, fail-closed diagnostics

### 4.1 Accepted minimum contract

Every detected ICP-1 source error must be represented as structured diagnostic data with:
- a stable machine-readable category (independent of localized message text);
- producing phase;
- primary source span;
- zero or more related source spans/labels where relevant;
- owning CompilationSnapshotId and SourceUnitId/revision provenance;
- related semantic identities only when those identities are valid;
- explicit synthetic/recovery provenance when applicable.

User-source diagnostics must remain distinct from internal compiler failures. Internal failures must not be disguised as user syntax/name/type errors.

The bounded diagnostic category inventory covers lexical/syntax failure, duplicate function/parameter, unresolved function/parameter, invalid or foreign binding identity, unsupported profile construct, call arity/type mismatch, return/result mismatch, rejected call-graph cycle, stale/missing/invalid semantic evidence, and frontend validation failure. Public ICP-1 code strings for the admitted source categories are fixed by CYR-DEC-GA16-DIAGNOSTIC-CODES-001; internal failures remain separate.

### 4.2 Coordinates and determinism

- Canonical internal source spans are half-open UTF-8 byte ranges `[start, end)`, bound to the exact source snapshot.
- Line/column and editor-protocol coordinates are derived presentation coordinates; they must never replace or mutate canonical byte spans.
- For identical source bytes, compilation snapshot/configuration, compiler/profile version and deterministic inputs, diagnostic output must be deterministic and independent of hash iteration, scheduling, allocation addresses or localized text.
- Minimum ordering key: primary span start, primary span end, producer phase rank, stable diagnostic category, then stable related declaration identity where one exists.
- Diagnostic ordering and grouping must not depend on message wording.

The source decoder's handling of invalid UTF-8, BOM, newline normalization, tabs, Unicode display columns and external UTF-16/LSP conversion remains in the lexical/source-coordinate contract.

### 4.3 Error propagation, recovery and artifact gating

- A declaration or AST node marked invalid/recovered must never be treated as a valid declaration or binding candidate.
- A downstream pass may inspect invalid/recovery data only if its own contract explicitly supports that state; otherwise it stops at the relevant semantic barrier.
- Unresolved, ambiguous, stale, foreign, incomplete or contradictory semantic evidence fails closed.
- Any frontend source error or failed required semantic proof blocks P1-01 COFF object emission. No partial object is emitted under this profile.
- No parser recovery is permitted in ICP-1: the first syntax error terminates parsing, no partial AST is published, and downstream semantic passes are not invoked. The lexer likewise stops at the first unsupported byte. Future-profile recovery algorithms are outside this bounded decision.
- P1-01 diagnostics use Error severity. A standalone warning/note severity taxonomy is not admitted by this bounded profile; related-location labels are metadata, not separate diagnostics.

### 4.4 Explicitly open GA-16 subcontracts

The following remain Open and must not be inferred from this decision:
- localized message catalogue, message parameter schemas and renderer formatting;
- terminal/editor display columns, tab-stop expansion, source excerpts/carets and external UTF-16/LSP coordinate conversion;
- precedence among independent diagnostics and any additional category-specific cascade rules;
- reconciliation/replacement of the unavailable historical CYR-DOC-0008 full authority.

## 5. Consistency and non-decisions

- GA-06/07/08/09/13 call semantics remain owned by CYR-DEC-GA-CALL-RETURN-001.
- GA-10/11/12 result/local/expression semantics remain owned by CYR-DEC-GA-EXPR-BOUNDARY-001.
- D09 PlaceNonApplicability and OwnershipCleanupNonApplicability remain independent required proofs.
- D11 ICP-1 SourceTypeId/LogicalIRTypeId and Int64 mapping are Accepted; CYR-DEC-P1-01-IR-TYPE-ENTITY-001 accepts module-local TypeId resolution for ICP-1. D12's bounded Windows x64 ABI-only route is Accepted; general ABI and SP-031 remain Open.
- Concrete grammar and the lexical contract are Accepted within ICP-1; full-language grammar and encoding policy remain outside this bounded profile.
- Gate A and Gate B remain Open. This decision does not authorize implementation.

## 6. Required conformance coverage

Add syntax-neutral blocked scenarios for:
- same spelling in function and parameter namespaces resolves by syntactic reference category;
- duplicate function names and duplicate parameters reject without arbitrary winner selection;
- parameter lookup is restricted to the containing function;
- forward function reference resolves after whole-unit declaration collection;
- unresolved, invalid, stale and foreign declaration identities fail closed;
- identity cannot be reused across a different compilation snapshot;
- public/exported/external/cross-unit declarations and references are rejected;
- internal source visibility remains distinct from backend symbol/linkage representation;
- structured diagnostics retain snapshot provenance and stable category/phase;
- deterministic diagnostic ordering across repeated runs and different scheduling/hash order;
- invalid/recovery declarations cannot leak into binding or call graph;
- frontend errors and failed required proofs suppress COFF object emission;
- internal compiler failures remain distinct from source diagnostics;
- recovery does not synthesize valid declarations, bindings or returns.

All new scenarios remain Blocked until concrete grammar, Gate B contracts, implementation authorization and executable tests exist.

## 7. Status effect

GA-14 and GA-15 are Accepted within ICP-1/P1-01. GA-16's minimum structured, deterministic, snapshot-bound and fail-closed contract is Accepted within ICP-1/P1-01. The code registry, byte line/column presentation, SCC cycle grouping and no-recovery alignment are additionally Accepted by CYR-DEC-GA16-DIAGNOSTIC-CODES-001. The remaining GA-16 subcontracts listed in §4.4 remain Open. Concrete grammar/lexical rules are Accepted within ICP-1. Gate A and Gate B remain Open. Compiler implementation progress remains 1/10 (10%).


## 8. Current GA-16 subcontract reconciliation — 2026-12-25

CYR-DEC-GA16-DIAGNOSTIC-CODES-001 accepts the bounded ICP-1 public code registry, source line/byte-column presentation, one-diagnostic-per-SCC cycle grouping and exact no-recovery alignment with the accepted lexer/parser decisions.

The remaining Open GA-16 items are localized message catalogue and parameter schema, renderer/source excerpt formatting, display columns/tab expansion, external UTF-16/LSP conversion, independent-error precedence, exact duplicate-event suppression identity, and recovery/replacement of historical CYR-DOC-0008. The public code identifiers and their additive compatibility policy are no longer Open for ICP-1.

- **0.2.0 — 2026-12-25:** Reconciles GA-16 with accepted lexical/grammar fail-fast decisions, accepts bounded public codes/byte coordinates/SCC grouping, and updates D11/D12 status. Remaining diagnostic presentation and precedence subcontracts remain Open.


## 9.1 Status and recovery wording correction — 2026-12-25

This edition removes stale wording inherited from v0.1.0: public ICP-1 codes and SCC grouping are accepted by the dedicated GA-16 decision, while parser recovery is prohibited by the accepted grammar. The only recovery-related Open scope is for future profiles and is not an ICP-1 implementation path. The historical CYR-DOC-0008 remains unavailable/unverified.
