# Cyrastra — Documentation Linkage & Authority Consistency Audit

**Audit date:** 2026-12-20  
**Branch:** `docs/progress-checkpoint-2026-12-20`  
**Scope:** Repository tree, Roadmap, Specification Recovery Plan, Document Registry, Source Verification Matrix, and specifications index.  
**Evidence limit:** This is a repository-linkage and documentation consistency check. It is not a full-original source verification, normative approval, compiler implementation audit, or executable conformance run.

## 1. Repository and specification inventory

At the audited branch snapshot:
- `docs/specifications/` contains 20 standalone specification files plus `README.md`.
- The standalone files cover CYR-DOC-0074, 0083–0096, and 0102–0106.
- Roadmap and Recovery Plan contain 14 distinct relative links to specification files; all 14 resolve to files present in the repository.
- The Registry's linked replacement-edition paths resolve to the corresponding specification files.
- All relative Markdown links checked in the Roadmap, Recovery Plan, Registry, Source Verification Matrix, and specifications README resolve to tracked repository paths. No broken local link was found in this scope.

This does not imply that every Registry entry has a standalone specification file. Historical records 0001–0101 include many document types, and the original source status remains independent of whether a new standalone edition exists. In particular, the presence of files 0074 and 0083–0096, 0105–0106 does not recover their v0.1 originals. The 0102–0104 files are archive-derived standalone editions whose independent original WritingBlock provenance is not confirmed.

## 2. Cross-document consistency findings

### 2.1 Source disposition vs. full-original verification

The current Source Verification Matrix has 106 rows and 106 unique Canonical IDs. Its normalized disposition snapshot is:
- 78 Unverified;
- 8 Partial / Missing;
- 17 Lost — Owner Declared for original versions;
- 3 Partial — archive text available.

The Registry now repeats this distribution and explicitly separates source status from design and implementation status. The Roadmap and Recovery Plan now distinguish completed disposition assignment from still-open full-original verification and provenance reconciliation.

### 2.2 Recovery denominator

The Recovery Plan's 17/17 figure means that all 17 planned core recovery drafts have been prepared. It does not mean that source verification, owner review, design approval, Open-decision closure, implementation, or conformance is complete. This distinction is also retained in the Roadmap and History.

### 2.3 Historical records

Dated progress entries in History and Roadmap contain earlier counts such as 101 records and intermediate 7/17–16/17 recovery states. These are historical snapshots, not current-state claims, and should remain dated rather than being silently rewritten. The current snapshot is defined by the Registry and Source Verification Matrix.

## 3. Authority-map status

The repository contains:
- an integrated dependency map;
- an Ownership source-to-draft traceability audit;
- GC / Ownership / Pin / Provenance integration audit;
- FFI / Platform / SDK integration audit;
- Testing / Security / Release Engineering audit.

These documents establish useful dependency and provisional authority boundaries, but they do not yet constitute a single accepted normative authority map. The following authority chain remains a proposed working decomposition and requires owner review:

| Concern | Current primary authority / boundary | Remaining reconciliation |
|---|---|---|
| Source ownership, Move/Copy/Borrow/Drop | CYR-DOC-0027; Place/borrow representation in 0083 | Full source verification, OLR and PLACE decisions |
| Memory objects, pointers, provenance | CYR-DOC-0050; IR boundary in 0090 | Object identity, derivation, bounds, invalidation, integer conversions |
| Unsafe obligations | CYR-DOC-0051 | Complete safety contract and executable validation |
| Alias and Mod/Ref evidence | CYR-DOC-0093 | Reconcile with source semantics and optimizer validity |
| Type layout and representation | CYR-DOC-0076; IR layout boundary in 0094 | Target layout, aggregate/ZST/DST, representation authority |
| Physical parameter/result passing | CYR-DOC-0074 | Resolve SP decisions and reconcile with ABI |
| IR calling convention and function ABI | CYR-DOC-0095 | Target-specific classification and FFI compatibility |
| Backend and machine lowering | CYR-DOC-0096 | Target profiles, object emission and conformance |
| Task / Thread / Scheduler / Event Loop | Runtime/concurrency source records; 0106 for Event Loop boundary | Full source reconciliation and cancellation/shutdown contracts |
| GC roots / Managed lifecycle / relocation | GC audit and proposals; source authority remains distributed | Root maps, relocation, Pin, FFI roots, Runtime Instance isolation |

No Draft / Proposed document is promoted to accepted authority by this table. It records the current working map and outstanding reconciliation.

## 4. Remaining documentation backlog

| ID | Priority | Work | Exit evidence |
|---|---|---|---|
| DOC-CONS-01 | P0 | Complete full-original verification for the 101 historical records and provenance reconciliation for five additional records | Source evidence and disposition rationale recorded per Canonical ID |
| DOC-CONS-02 | P0 | Approve a single normative authority map across Language, Ownership, Memory, Unsafe, IR, Layout, Smart Passing, ABI and Backend | Explicit owner decisions and updated Registry / specs |
| DOC-CONS-03 | P0 | Reconcile Ownership / Place / Memory / Provenance / Unsafe contracts | Closed cross-spec decisions plus positive and negative conformance cases |
| DOC-CONS-04 | P0 | Reconcile Runtime / GC / Task / Scheduler / Event Loop / FFI lifecycle | Explicit lifecycle, cancellation, roots, callback and shutdown contracts |
| DOC-CONS-05 | P1 | Complete target / layout / ABI / linker / artifact identity chain | One bounded target profile with reproducible metadata and conformance |
| DOC-CONS-06 | P1 | Turn frontend and IR draft requirements into executable conformance corpus | Versioned fixtures, expected outcomes, verifier checks and CI evidence |
| DOC-CONS-07 | P1 | Reconcile History, Registry, Roadmap and master archive export policy | One canonical generated/exported snapshot with provenance |
| DOC-CONS-08 | P1 | Verify independent backup and recovery procedure | Successful restore test from independent copy |

## 5. Recommended next implementation-readiness sequence

1. Close the minimum source authority decisions needed for a deliberately small language subset.
2. Define a safe memory/ownership subset and its negative conformance cases.
3. Freeze a first target profile and minimal ABI contract.
4. Define the smallest frontend → IR → backend vertical slice and verifier obligations.
5. Define the minimal runtime startup/shutdown contract required by that executable.
6. Build a reproducible test corpus before broad optimization or ecosystem work.

The full Roadmap gates G0–G9 remain the planning structure. This sequence is a recommended first-slice order, not an accepted implementation decision.

## 6. Conclusion

Repository linkage checks passed for the five primary planning/index documents in scope. The 17/17 recovery drafting milestone is accurately distinguished from approval and implementation. The largest remaining documentation risk is not broken links; it is unresolved normative authority and incomplete source evidence across semantic boundaries. The next meaningful milestone is a reviewed authority map plus a bounded, testable first-slice contract.
