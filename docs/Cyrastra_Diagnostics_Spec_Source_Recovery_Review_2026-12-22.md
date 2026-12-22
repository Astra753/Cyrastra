# Cyrastra Diagnostics Specification Source Recovery Review — 2026-12-22

**Target:** Diagnostics & Error Handling Specification v0.2 (registry item #8; legacy document ID 68421)  
**Status:** Source verification review — no recovered normative text  
**Branch:** develop  
**Purpose:** Determine whether the full diagnostic specification can be used as an authority for P1-01.

## 1. Executive finding

The full standalone text of *Diagnostics & Error Handling Specification v0.2* was not recovered from the currently available Cyrastra repository or the user's available Library search results.

The master documentation archive contains a registry entry and scattered cross-subsystem diagnostic notes, but it explicitly warns that not all original WritingBlock texts are available as standalone files and that summaries do not replace missing originals. Therefore, the archive cannot be treated as the full CYR-DOC-0008 specification.

No diagnostic code namespace, severity taxonomy, localization contract, renderer format, or complete error-handling policy can be attributed to CYR-DOC-0008 based on the recovered evidence.

## 2. Search scope and evidence

### 2.1 Current repository (develop)

- Inspected the recursive develop tree for paths containing 0008, diagnostic, or error-handling.
- Only the recently created P1-01 diagnostics proposal matched those path terms.
- GitHub code search for CYR-DOC-0008 and the full title returned no results.
- The docs/specifications directory contains CYR-DOC-0084 and other frontend contracts, but no standalone CYR-DOC-0008 file.

This establishes absence from the inspected develop tree, not proof that no copy exists in any external backup or uninspected historical source.

### 2.2 Available Library

Library search returned Cyrastra_Final_Documents.md as the relevant source. No independent CYR-DOC-0008 file was returned.

The archive's registry line 149 lists:
- title: Diagnostics & Error Handling Specification v0.2;
- legacy document ID: 68421;
- short description: diagnostics, errors and error handling.

The archive's opening status note says that detailed architectural notes and a document registry are available, but not all original WritingBlock texts are available as standalone files; short descriptions do not replace missing originals.

A literal search for CYR-DOC-0008 in the archive returned no match. The registry uses the legacy numeric ID 68421; mapping that number to the newer CYR-DOC-0008 identifier is project context, not a string found in the archive.

### 2.3 Related surviving evidence in the master archive

The archive provides limited, cross-cutting notes:

- §27.4 says AST nodes needed for diagnostics carry SourceSpan.
- §27.4 summarizes parser recovery synchronization at declaration boundaries, }, ; and EOF.
- §36.4 records CSI-GAP-005: ErrorType/recovery nodes are not formalized as a contract between Parser, Type Checker and diagnostics.
- §36.7 records CSI-006 as Open: ErrorType and error recovery contract between frontend passes.
- §36.4 records CSI-GAP-014: provenance mapping after desugaring/monomorphization needs a stable chain.

These are archive-level summaries and proposed/integration notes. They are not sufficient to reconstruct the missing specification's complete rules, and the semicolon recovery boundary cannot be assumed for the bounded P1-01 grammar.

## 3. What can and cannot be carried forward

| Topic | Available evidence | Status |
|---|---|---|
| Source spans | CYR-DOC-0084 §6.1 and archive §27.4 | Partial; coordinate unit remains Open |
| Provenance | CYR-DOC-0084 §6.2 and §15 | Contractual requirements exist in CYR-DOC-0084 |
| Recovery nodes | CYR-DOC-0084 §14; CSI-GAP-005 / CSI-006 | Requirements and gaps known; concrete model Open |
| Parser synchronization | Archive §27.4 summary | Proposed summary only; not a verified P1-01 rule |
| Diagnostic codes | No full namespace recovered | Unknown |
| Severity taxonomy | No authoritative taxonomy recovered | Unknown |
| Localization and rendering | CYR-DOC-0084 delegates these to CYR-DOC-0008 | Authority missing |
| Error precedence and suppression | General cascade-control requirement in CYR-DOC-0084 §14 | Exact rules Open |
| Runtime errors / panic | Separate runtime diagnostics document is listed in registry | Must not be conflated with compile-time frontend diagnostics |
| Conformance format | Broad testing requirements exist elsewhere | Exact diagnostic fixture contract Open |

## 4. Implications for the P1-01 proposal

The existing Cyrastra_P1_01_Frontend_Diagnostics_Contract_Proposal_2026-12-22.md remains useful as a bounded proposal, but its diagnostic fields and category names are candidate design material only.

In particular:
- do not allocate final diagnostic codes;
- do not declare Error/Warning/Note as the normative severity set;
- do not freeze byte-based source coordinates;
- do not copy the archive's semicolon recovery point into the narrow grammar without confirming semicolon syntax;
- do not assume compile-time diagnostics and runtime panic/crash reporting share one code namespace;
- do not claim GA-16 is closed.

## 5. Recommended recovery path

1. Search the original source location where the v0.2 WritingBlock/document was authored or exported, using title and legacy ID 68421.
2. If the original is found, preserve it verbatim as a source artifact and record provenance, version, date and checksum before reconciling it.
3. If no original can be recovered, create a new versioned Diagnostics & Error Handling specification from explicit owner decisions. Mark it as a new authority; do not label a reconstruction as recovered v0.2.
4. Reconcile compiler diagnostics, runtime diagnostics, panic/crash reporting and IDE/LSP presentation as related but distinct domains.
5. Only after that reconciliation, update the P1-01 proposal and close GA-16.

## 6. Status

No normative diagnostic rule has been recovered from CYR-DOC-0008. The source remains **Needs Source Verification**. Gate A and GA-16 remain Open/Proposed. No parser or diagnostics implementation is authorized by this review.
