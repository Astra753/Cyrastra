# Cyrastra P1-01 — Gate A / Gate B Closure Readiness Audit

**Date:** 2026-12-30  
**Branch:** `develop`  
**Audited source-code baseline:** `a5faedb20ccac230cac86ed2a2399b46b96b4331`  
**Canonical bounded authority:** [CYR-SPEC-P1-01 v0.40.0](../specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.40.0.md)  
**Status:** Engineering audit; no owner-decision status changed by this document.

## 1. Executive conclusion

The accepted ICP-1 source profile is materially more complete than several older backlog paragraphs imply. The concrete grammar, lexical profile, bounded call/return/effect semantics, D05 type positions/value-node inventory, GA-14/15 source identity/linkage boundary, D11 identity/mapping entry and D12 Windows x64 ABI-only route are already accepted within ICP-1.

Gate A and Gate B nevertheless remain Open. The remaining blockers are no longer primarily missing source grammar or an undecided scalar/call profile. They are the cross-layer evidence lifecycle, proof issuance and independent validation, concrete identity/producer interfaces, implementation/conformance of the accepted D11/D12 contracts, and the still-open GA-16 presentation subcontracts.

No source Lexer/Parser implementation was started in this tranche. That remains gated by the canonical specification and the open Gate A/B obligations. The only code change is a bounded source-coordinate utility implementing already accepted byte-coordinate semantics.

## 2. Source-of-truth baseline checked

The audit cross-checked:

- CYR-SPEC-P1-01 v0.40.0;
- canonical Gate A register, `Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md`;
- accepted ICP-1 decisions for grammar, lexical profile, type core, D05, logical transfer, call/return/effects, identity/linkage/diagnostics, D09, D11 and D12;
- D09 producer-authority decisions for PlaceNonApplicability and OwnershipCleanupNonApplicability;
- current Gate B producer authority matrix and SESSION/FRONT identity-publication reconciliation;
- current owner-resolution packets for CYR-DOC-0085 and CYR-DOC-0086;
- Stage 0 source, headers, CMake test registration and source-manager unit tests.

Proposals and owner-resolution packets remain Proposed. They are not promoted to Accepted by this audit.

## 3. Accepted ICP-1 contract inventory

| Area | Accepted within ICP-1 | Remaining open work |
|---|---|---|
| GA-01…GA-04 | One source file per unit; ordinary free functions; explicit parameter/result annotations; object-only P1-01 boundary | Cross-layer readiness and implementation |
| Grammar | Concrete EBNF and fail-fast parse boundary | Lexer/parser implementation after gates close |
| Lexical profile | ASCII-byte input, BOM/non-ASCII rejection, LF/CRLF, bare-CR rejection, exact identifiers/keywords, punctuation inventory, first-invalid-byte failure | Lexer implementation; display/editor coordinate presentation |
| GA-05 D01–D05 | Exact Int64 source identity/domain/alias/equality; annotation positions; value-node allowlist | No stale proposal should reopen these decisions |
| GA-05 D06–D08 | Immutable logical parameter binding; logical by-value argument/result transfer and provenance | Concrete frontend/IR realization |
| GA-05 D09 | Exact type-level no-Drop property, complete proof subjects, separate Place/Cleanup producers and logical schema v0.3.0 | 0085/0086/0088 hosting contracts, proof issuance, independent validators and proof instances |
| GA-06/07/08/09/13 | Direct same-unit calls; exact ordered parameter-reference arguments; whole-unit declaration collection; forward calls; acyclic graph; one return; compositional normal-return/effect profile | Compiler-owned call graph/effect evidence and validation |
| GA-10/11/12 | Int64 result only; no source locals; closed expression domain | Frontend/type-checker implementation |
| GA-14/15 | Two namespaces, unique names, snapshot/unit-scoped opaque identities, internal-only source linkage | Concrete SymbolId schema/allocation; backend linkage/mangling policy |
| GA-16 | Minimum structured deterministic diagnostics, public code registry, byte coordinates, SCC cycle grouping and fail-fast behavior | Message catalogue/parameters, rendering/excerpts, visual columns, UTF-16/LSP mapping, independent-error precedence and duplicate-event identity |
| D11 | Distinct SourceTypeId and LogicalIRTypeId schemas plus the sole ICP-1 Int64 mapping entry; distinct module-local IR TypeId relation | Registry implementation, mapping implementation and cross-layer conformance |
| D12 | Microsoft x64 profile, positional Int64 ABI classification, LLVM i64 carrier and explicit ABI-only route | LLVM lowering, frame/stack alignment, COFF unwind metadata, caller/callee validation and executable conformance |

The full language remains broader than ICP-1. Exclusion from this first slice is not a decision to remove a feature from Cyrastra.

## 4. Gate B dependency blockers

### 4.1 Identity and snapshot authority — CYR-DOC-0086

Accepted conceptual decisions establish distinct compiler-context, compilation-session, snapshot, source-revision, compilation-unit and target-context identity domains. The current implementation's SourceManager/SourceId remains an in-memory ownership handle, not a durable snapshot/cache identity.

Still open: exact representation/allocation/collision policy where required; SESSION-006 dependency-graph revision; remaining SESSION-007/008/009 concrete schemas and admitted inputs; complete dependency-closure and compatibility implementation. The snapshot owner-resolution packet is Proposed, not a canonical schema.

### 4.2 Frontend fact lifecycle — CYR-DOC-0085

FRONT-005 and FRONT-018 remain Proposed/Open in the owner-resolution packet. Their closure must preserve separate identities for subject, producer result, publication generation and snapshot.

FRONT-018 has two independently testable obligations:
1. pass-local mutation isolation after failure/cancellation/rejection;
2. atomic publication of a complete immutable producer-result unit only after authority, subject, schema, prerequisite, dependency and snapshot checks.

Neither obligation can be inferred from the other. The exact publication unit and implementation primitive remain open.

### 4.3 Lowering-ready acceptance and preservation — CYR-DOC-0088

The accepted logical D09 schema requires atomic VLU acceptance, complete compatible source-unit proof coverage, immutable module-validation context and per-fact Preserve/Recompute/Invalidate dispositions. The concrete VLU schema/API, validator and preservation records remain open.

### 4.4 D09 proof production

PlaceNonApplicability and OwnershipCleanupNonApplicability have separate sole producer authorities. Their proofs cover complete source-unit subjects and are not interchangeable. The accepted logical schema does not itself produce a proof. Both proof families need concrete producer outputs, independent validators, exact snapshot/dependency binding, complete role manifests and fail-closed invalidation.

### 4.5 D11 and D12 implementation

D11 is no longer an undecided type-ID design: its typed identity schemas and one mapping entry are accepted. Remaining work is implementation and independent cross-layer conformance, without collapsing SourceTypeId, LogicalIRTypeId, module-local TypeId, LLVM carrier and ABI class.

D12 is no longer an undecided ABI route for ICP-1: the Windows x64 ABI-only route is accepted. Remaining work is a compiler-owned classifier/backend implementation and tests for positional arguments, shadow space, stack layout/alignment, result placement and required COFF unwind metadata. No PPP should be inserted into this trivial scalar call path; Smart Passing remains a separate internal package for future profiles that need a genuine strategy choice.

## 5. Safe implementation completed in this tranche

The existing `SourceFile` already stores immutable source bytes and indexes logical line starts. It previously exposed only a zero-based line index. This tranche adds:

- `SourceLocation` with one-based logical line and one-based source-byte column;
- `SourceFile::location(byte_offset)`, valid for offsets in `[0, size()]` including EOF;
- LF and CRLF line handling through the existing line-start index;
- one-byte column advancement for horizontal tabs, as required by the accepted ICP-1 coordinate model;
- `nullopt` for offsets beyond EOF.

Unit tests cover LF, CRLF, tab columns, EOF, empty input, trailing newline and out-of-range offsets. The API does not normalize source bytes, validate lexical admissibility, expand visual tabs, render diagnostics or convert to UTF-16/LSP coordinates. Canonical SourceSpan byte ranges remain authoritative.

This is source-coordinate infrastructure only. It is not a lexer, parser, semantic pass or compiler milestone completion.

## 6. Required closure order

1. Reconcile and accept the remaining concrete CYR-DOC-0086 identity/snapshot/dependency contracts needed by ICP-1; do not invent durable IDs from Stage 0 handles.
2. Resolve the 0085 FRONT-005 fact/result contract and both FRONT-018 transactional obligations, with separate executable fixtures.
3. Resolve the 0088 VLU atomic acceptance and per-fact preservation contract against the accepted D09 logical schema.
4. Implement and independently validate the two D09 proof producers and complete coverage manifests.
5. Implement D11's type registry and mapping adapter, preserving all identity domains and generation checks.
6. Implement D12's ABI classifier/backend path and COFF/unwind/caller-callee conformance.
7. Close the remaining GA-16 rendering/presentation/precedence subcontracts required by the first compiler's user-facing diagnostic contract.
8. Re-run the cross-contract audit, close Gate A/B only when their explicit exit criteria are evidenced, then begin the ICP-1 lexer/parser implementation.

This is an engineering sequence, not a new normative decision. Significant owner choices remain subject to the project decision protocol.

## 7. Progress and non-claims

- Compiler progress remains **1/10 (10%)**. Stage 0 is the only verified compiler milestone.
- No Lexer/Parser, typed frontend, Cyrastra IR lowering, source-to-COFF object generation, runtime or executable linking is claimed.
- The accepted D09/D11/D12 designs are not implementations.
- Conformance scenarios remain Blocked until executable producers, validators, compiler passes and oracles exist.
- Historical source originals CYR-DOC-0001/0002/0003/0025/0026/0072 remain Unverified. Path B is a bounded new authority, not recovered historical text.

## 8. Changelog

- **2026-12-30:** Reconciles accepted ICP-1 decisions with current Gate A/B blockers; records the Stage 0 source-coordinate implementation slice; keeps implementation progress and all open gate statuses evidence-based.
