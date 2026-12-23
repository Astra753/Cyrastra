# Cyrastra — AUTH-01 Master Archive Content Traceability Audit

**Date:** 2026-12-22  
**Branch:** `develop`  
**Status:** Evidence/provenance audit; non-normative; no historical source promoted to Verified  
**Scope:** Six AUTH-01 historical authorities: CYR-DOC-0001, 0002, 0003, 0025, 0026 and 0072.

## 1. Purpose and evidence rule

This pass examines the surviving consolidated archive `docs/Cyrastra_Final_Documents.md` at the level of its actual contents, not merely its file names or registry summaries. It distinguishes (a) a detailed section surviving in the consolidated archive, (b) a later resolution or integration pass, and (c) the independently authenticated original WritingBlock/file for the historical source record.

The archive's own provenance note (§§1–17) says it was transformed from `Cyrastra_Full_Technical_Documentation_v1.2.docx` (63 pages, 922 paragraphs, 20 tables), is a consolidated working snapshot, and that some original WritingBlock texts are not available as standalone files. It also records title/footer version discrepancies and registry count/duplicate-ID issues. Therefore, archive text is useful surviving evidence, but is not automatically a verbatim or complete original source.

No source status is upgraded in this audit. No proposed or Open item is promoted to Accepted. ICP-1 remains the separate owner decision already recorded elsewhere.

## 2. Record-level traceability

| Historical authority | Archive evidence located | What the evidence can establish | What it cannot establish |
|---|---|---|---|
| CYR-DOC-0001 — Technical Language Specification v1.0 (legacy ID 73184) | §14 registry entry and broad foundational material in §§1–15 | The archive preserves a registry description and broad language architecture context. | Full original v1.0 text, exact clause wording, completeness, or independent provenance. |
| CYR-DOC-0002 — Lexer & Parser Specification v0.1 (legacy ID 84621) | §14 registry entry; later grammar-resolution material in §27 | §27 contains concrete grammar conflicts, proposed resolutions GRR-001…010, partial grammar fragments, lexer/parser requirements and open questions. | That §27 is the original 0002, a complete grammar, or an approved normative grammar. §27 explicitly labels itself Draft / Proposed and incomplete. |
| CYR-DOC-0003 — Semantic Analysis Specification v0.1 (legacy ID 59317) | §14 registry entry; later cross-subsystem summaries and integration audit material, including §36 | The archive records the intended semantic-analysis scope (type checking/inference, trait resolution, ownership checking and semantic validation); later material describes stage boundaries and dependencies. | A complete original semantic-analysis specification or final accepted rules for the semantic pipeline. |
| CYR-DOC-0025 — Type Semantics Specification v0.1 (legacy ID 74629) | §14 registry entry; detailed Type Semantics Resolution Phase 1 in §30 | §30 preserves a substantive later resolution pass covering integer ranges, overflow, conversions, Float/IEEE 754, dynamic, Tuple/Void/Never, SIMD, LLVM lowering, diagnostics and TSR-001…014. | That §30 is the complete or verbatim original 0025. §30 is explicitly Draft / Proposed; multiple decisions remain Open. |
| CYR-DOC-0026 — Control Flow & Execution Semantics Specification v0.1 (legacy ID 81537) | §14 registry entry; cross-references in §§30, 34 and 36 and related integration summaries | The archive records the scope (evaluation order, scopes, if/match, loops, return, defer, panic, async/await, closures, CFG) and dependencies. | Complete original text or a complete authoritative control-flow contract. |
| CYR-DOC-0072 — Language Grammar Completion Specification v0.1 (legacy ID 58326) | §14 registry entry; detailed grammar resolution material in §27 | §27 is directly relevant surviving grammar evidence, including identified ambiguities and proposed normalizations. | That §27 is the original 0072 or a completed/approved grammar. The section itself says fragments are not full EBNF and lists unresolved grammar questions. |

## 3. Detailed findings

### 3.1 Grammar evidence — archive §27

§27 is titled “Core Grammar Resolution — Phase 1” and is explicitly Draft / Proposed. It lists ten decision areas (GRR-001…010), including multiword tokenization, block tail expressions, iterator/range loops, generic closing-token handling, await/spawn positions, Pattern grammar, break/continue values, tuple/function type distinction, `type` reservation and Result constructor naming.

Its normalized fragments are explicitly not a complete EBNF. The section lists unresolved statement termination, Pattern forms, precedence, ranges, loop expressions, generic syntax, aliases, tuple/destructuring and Result naming. §27.4 contains proposed Lexer/Parser requirements, not proof of implementation.

**Implication:** this is meaningful archive-derived grammar evidence for CYR-DOC-0002/0072. It can guide a clause-by-clause recovery comparison, but cannot be relabeled as either original or used as a normative approval. ICP-1 does not silently approve any GRR item.

### 3.2 Type evidence — archive §30

§30 is titled “Type Semantics Resolution — Phase 1” and is explicitly Draft / Proposed. It proposes a broad IntN/UIntN family, aliases, literal typing, arithmetic and conversion rules, Float behavior, dynamic, Tuple/Void/Never and SIMD. It retains Open questions TSR-001…014, including overflow behavior, division edge cases, implicit conversions, casts, floating-point environment, Void, dynamic, SIMD and aliases.

**Implication:** §30 is substantive archive-derived evidence for CYR-DOC-0025, but it is not the original 0025 and is not a closed type specification. ICP-1 selects a narrower direction for the first working compiler only: one canonical signed 64-bit source type and immutable logical by-value parameter/result semantics with no observable source address identity. The broader §30 proposals (IntN/UIntN family, aliases, dynamic, SIMD, etc.) must not be imported into ICP-1 by implication. Conversely, ICP-1 does not erase the long-term language vision or resolve the broader type system.

### 3.3 Semantic analysis and control-flow evidence

The archive's §14 registry gives concise scope descriptions for CYR-DOC-0003 and 0026. Later integration sections identify frontend stage boundaries and dependencies, but explicitly characterize themselves as audits of available consolidated documentation, not line-by-line verification of every original WritingBlock specification. The available content is therefore useful for dependency mapping, not enough to reconstruct exact historical normative rules.

### 3.4 Technical Language Specification evidence

CYR-DOC-0001 has a broad registry description and foundational language material in the archive. The archive's provenance warnings and the absence of a separately authenticated source artifact mean the exact v1.0 text and its decision status cannot be established from the consolidated snapshot alone.

## 4. Provenance and status conclusion

The six records remain **Unverified** in the Source Verification Matrix. This audit does not declare any of them lost. The evidence classification is:

- **Archive content present:** confirmed for registry descriptions and relevant later material described above.
- **Standalone historical original independently authenticated:** not established by this pass.
- **Complete, verbatim historical source:** not established.
- **Normative approval of archive resolution proposals:** not established.
- **Implementation evidence:** none implied by this audit.

The prior branch-tip scan remains a separate bounded finding: no standalone files with these six IDs were found in the checked branch-tip trees. This archive audit clarifies that relevant content does survive inside a differently named consolidated file. These two findings are compatible.

## 5. Next evidence actions

1. Preserve the consolidated archive as a working snapshot; do not rewrite it as a recovered original.
2. Locate and hash the source DOCX and any Library versions/exports, then compare version metadata and document structure. The archive records the source filename and exact-copy relationship for the duplicate DOCX, but independent provenance still needs confirmation.
3. Build clause-level traceability from §27 to the historical Lexer/Parser and Language Grammar Completion records, marking each row as archive-only, later proposal, unresolved or owner-accepted.
4. Build clause-level traceability from §30 to the historical Type Semantics record, explicitly separating broad long-term proposals from ICP-1's accepted narrow profile direction.
5. For CYR-DOC-0003 and 0026, identify whether other archive sections contain dedicated detailed resolution content before concluding that only registry/integration summaries survive.
6. Keep AUTH-01 Open. Path A remains a recovery route if authenticated originals/exports are found. Path B remains unselected and requires explicit owner approval.

## 6. Non-goals and implementation boundary

This audit does not select AUTH-01 Path B, approve a grammar, close GA-05, settle control-flow/effect/termination semantics, close Gate A or Gate B, or authorize Lexer/Parser, semantic analysis, typed frontend, VLU, IR, ABI or source-to-object implementation.

Compiler implementation progress remains 1/10 (10%).

## 7. Current Library inventory check — 2026-12-22

The visible personal Library inventory was enumerated recursively (45 items). It contains `Cyrastra_Final_Documents.md`, `Cyrastra_Document_Registry.md`, `CyrastraHistory.md` and `RoadmapCyrastra.md`, but no `.docx` file named `Cyrastra_Full_Technical_Documentation_v1.2.docx` or its `(1)` duplicate, and no separate source-specification `.docx` for the six target records. This establishes only that these files are not present in the currently visible Library inventory; it does not rule out an external Drive/OneDrive copy, an older Library location not in scope, an export, or an archive payload. The master DOCX is therefore still referenced by the Markdown archive's provenance note, but its bytes were not independently inspected in this pass. Do not claim its checksum, paragraph/table counts or original content were freshly verified here.


## 8. Additional semantic-analysis and control-flow traceability — 2026-12-22

A targeted second pass examined archive §§36 and 38 and the adjacent registry entries. This adds later integration evidence for CYR-DOC-0003 and CYR-DOC-0026; it does not recover either original.

### 8.1 CYR-DOC-0003 — Semantic Analysis Specification

The §14 registry entry describes the source record's intended scope as type checking/inference, trait resolution, ownership checking and semantic validation. Archive §36.2 later provides a frontend stage model:
- Type Inference / Checking consumes Resolved AST plus constraints and produces Typed AST.
- Trait / Overload Resolution produces resolved calls with deterministic resolution.
- Control Flow Analysis produces CFG and flow facts.
- Ownership Analysis consumes CFG and typed places and produces ownership-checked AST/IR.
- Smart Passing consumes checked semantic operations and must preserve ownership, aliasing, lifetime and observable Drop behavior.

Sections 36.3–36.8 add cross-pass invariants, integration gaps and a test matrix. Explicit open gaps include a unified Place/Projection model, conversion/overload ranking, Result propagation, ErrorType/recovery, async suspension, Drop/partial initialization, unsafe provenance, trait coherence and pass verification order. Section 38.2 acknowledges that architecture and semantic pipeline are documented across separate specifications, while §38.6 says they are only partially formalized and implementation is unconfirmed.

**Classification:** archive registry description plus later Draft/Proposed integration model. It is not a dedicated, complete Semantic Analysis specification and cannot establish the exact historical CYR-DOC-0003 rules. No pass order or invariant from §36 is promoted to Accepted by this audit.

### 8.2 CYR-DOC-0026 — Control Flow & Execution Semantics

The §14 registry describes evaluation order, scopes, if/match, loops, return, defer, panic, async/await, closures and CFG. Section 36 adds later integration-level evidence:
- evaluation order and side-effect preservation (CSI-INV-003);
- divergence and absence of a normal successor after a diverging point (CSI-INV-007);
- async suspension representation and ownership facts (CSI-INV-008);
- open grammar/CFG gaps for statement termination and block tail expressions, await/spawn precedence and suspension edges, loop expressions/break values/Never;
- proposed CFG-to-Never and Async-to-Ownership conformance tests.

Section 38 further records unresolved startup/shutdown interactions involving async main, task cancellation, panic and cleanup. It explicitly treats these as cross-document audit findings rather than accepted rules.

**Classification:** registry summary plus later cross-subsystem Draft/Proposed integration evidence. It does not contain a complete source-level control-flow contract, and it does not prove that the historical CYR-DOC-0026 original is preserved.

### 8.3 Authority boundary

The §36 introduction explicitly says the audit concerns available consolidated documentation and is not a line-by-line verification of every original WritingBlock specification. Its method distinguishes confirmed decisions, proposals and open questions; it does not treat Proposed as Accepted. This limitation is decisive: §§36 and 38 can be used to trace dependencies and locate unresolved questions, but not as replacements for CYR-DOC-0003 or CYR-DOC-0026.

The Source Verification Matrix evidence descriptions for 0003 and 0026 have been refined to mention these archive sections. Both statuses remain **Unverified**. This audit does not close AUTH-01, select Path B, approve frontend pass order, or authorize compiler implementation.


## 9. Archive-wide heading and registry sweep — 2026-12-22

A complete heading inventory of the 1,985-line `Cyrastra_Final_Documents.md` snapshot was reviewed, together with the full §14 registry and the relevant later sections. No standalone section titled or identified as the historical CYR-DOC-0003 Semantic Analysis Specification v0.1 or CYR-DOC-0026 Control Flow & Execution Semantics Specification v0.1 was found. The archive's §14 entries remain short registry descriptions, not the source specifications.

### 9.1 CYR-DOC-0003 — additional adjacent material

- §32 (Ownership & Lifetime Resolution — Phase 1) and §34 (Ownership & Lifetime Resolution — Phase 2) contain detailed ownership/borrow-checking proposals. They cover only a subset of the semantic-analysis scope and do not establish the full historical semantic-analysis contract.
- §36 contains the later frontend-stage integration model and explicitly identifies gaps; it remains Draft/Proposed integration-audit material.
- §39 says that registry entries for frontend/IR documents were added from available summaries and that full texts were not reconstructed. In particular, records 84–88 include Typed AST/Frontend IR, Frontend Pass Manager/Semantic Pipeline, Frontend Pipeline Conformance and Frontend–IR Boundary contracts, but the archive provides descriptions rather than their full text.

**Classification:** no dedicated complete semantic-analysis source was located in the archive. Adjacent ownership and frontend summaries are useful dependency evidence only. CYR-DOC-0003 remains Unverified.

### 9.2 CYR-DOC-0026 — additional adjacent material

- §36 contains later Draft/Proposed evaluation-order, divergence, suspension and CFG integration evidence, plus unresolved grammar-to-CFG questions.
- §38 records startup/shutdown and lifecycle gaps, including async main, cancellation, panic and cleanup. This is architecture-audit material, not a source-level control-flow semantics specification.
- §41 (Executable Format, Runtime Bootstrap & Program Startup) provides later runtime startup/shutdown material, but does not define the complete language-level semantics of scopes, conditionals, loops, return, defer, panic, closures and async/await.
- §14 contains the registry summary for CYR-DOC-0026; no dedicated full section for that historical record appears in the heading inventory.

**Classification:** no dedicated complete control-flow/execution source was located in the archive. The related sections are later integration/runtime evidence only. CYR-DOC-0026 remains Unverified.

### 9.3 Search boundary and conclusion

The pass covered the full visible heading inventory and registry of the consolidated Markdown archive, not every historical DOCX/WritingBlock byte or external backup. It therefore supports the bounded conclusion that no dedicated full source section for 0003 or 0026 is present in this archive snapshot; it does not prove permanent loss. No normative rules are inferred from absence. AUTH-01 remains Open; Path B remains unselected; no implementation gate is closed.


## 10. Clause-level provenance assessment — 2026-12-22

A targeted exact-identifier/title search of the full archive found the historical IDs 59317 and 81537 and the exact titles of CYR-DOC-0003 and CYR-DOC-0026 only in §14's registry rows. The strings `CYR-DOC-0003` and `CYR-DOC-0026` do not occur in the archive body. This means the archive itself does not provide an explicit clause-to-source-ID citation chain for either historical authority.

| Evidence area | Material actually present | What can be attributed | What cannot be attributed |
| --- | --- | --- | --- |
| CYR-DOC-0003 / semantic analysis | §14 registry row; §36 frontend pass model and gaps; §§32/34 ownership/borrow-checking proposals; §39 summarized records 84–88 | The archive author associates the registry record with type checking/inference, trait resolution, ownership checking and semantic validation. Later materials address overlapping topics. | No clause-level evidence that any particular rule in §§32/34/36 or records 84–88 was copied from or approved by the historical 59317 source. |
| CYR-DOC-0026 / control flow | §14 registry row; §36 evaluation order, divergence, suspension and CFG; §38 lifecycle gaps; §41 runtime startup/shutdown | The archive author associates the registry record with evaluation order, scopes, branches, loops, return, defer, panic, async/await, closures and CFG. Later material covers selected adjacent concerns. | No clause-level evidence that §§36/38/41 preserve the historical 81537 source text or its exact decisions. |

### 10.1 Provenance classification

- **Direct identity evidence:** only the §14 registry title/ID/summary rows.
- **Topical correspondence:** later sections address topics overlapping the registry summaries. This establishes subject-matter relevance, not source derivation.
- **Explicit source lineage:** not found. No original author/date/version metadata, source-file checksum, verbatim excerpt mapping, revision history or per-clause citation chain is present in the inspected archive material for these two records.
- **Normative status:** §32 and §34 are explicitly Draft/Proposed and contain Open decisions. §36 and §38 are explicitly Draft/Proposed audits. §41 is Draft/Proposed. None can be promoted to historical normative authority by topical similarity.

### 10.2 Consequence for recovery and specification work

Do not label any clause in §§32/34/36/38/41 as “recovered from CYR-DOC-0003/0026” without a source artifact or reliable provenance record. These sections may be used as candidate material for a future owner-authorized reconciliation, but they must retain their current proposal/audit status and be independently reviewed against ICP-1. The next recovery step is to seek original exports or metadata from the owner/external backups; absent that, Path B still requires explicit owner authorization. No source rule, clause, or implementation gate is changed by this assessment.


## 11. Foundational, grammar and type authority provenance — 2026-12-22

This pass reviewed archive §§1–15, §14's full registry, the v0.1/v0.2 changelog fragment in §17, and the full later resolution sections §§27 and 30 with their changelog entries.

### 11.1 CYR-DOC-0001 — Technical Language Specification v1.0 (legacy 73184)

- §§1–13 are a broad architecture/language synopsis: vision, compiler pipeline, types, syntax, ownership, traits, runtime, FFI, build, platforms, standard library, GUI and tooling.
- §14 contains only the registry summary for the historical v1.0 document.
- §17 records the consolidated archive's early v0.1/v0.2 editorial history, but does not identify a source artifact or map synopsis clauses to the original v1.0.

**Finding:** foundational content survives as a summary, but no authenticated complete CYR-DOC-0001 v1.0 source or clause-level provenance is established. Keep Unverified.

### 11.2 CYR-DOC-0002 — Lexer & Parser Specification v0.1 (legacy 84621)

- §14 describes lexer, tokens, grammar, parser and AST, with the note: “Использовать пользовательскую редакцию как исходную.”
- The note is a provenance lead, not the user-edited source itself. The inspected archive does not identify that edition by filename, date, revision, checksum or location.
- §27 is a later Core Grammar Resolution Phase 1, explicitly Draft/Proposed and explicitly not a complete EBNF or final grammar. Its changelog §29 records it as a later v0.7 addition.

**Finding:** a user-edition dependency is recorded but the referenced artifact is not identified or present in this archive. §27 is not proof of recovery of CYR-DOC-0002. Keep Unverified; next recovery lead is the owner's original user-edited lexer/parser edition and its history.

### 11.3 CYR-DOC-0025 — Type Semantics Specification v0.1 (legacy 74629)

- §14 provides a topic summary only.
- §30 is a substantive Type Semantics Resolution Phase 1, explicitly Draft/Proposed. Its 14 TSR decisions include multiple Open items; it is a later resolution pass, not an authenticated original v0.1.
- §31 records this material as a v0.8 addition. The changelog establishes later archive insertion, not derivation from legacy 74629.
- §30's broad IntN/UIntN family and alias proposals must not be imported wholesale into the accepted ICP-1 initial compiler profile.

**Finding:** useful later proposal material exists, but no source lineage or complete original is authenticated. Keep Unverified and preserve ICP-1's narrower accepted direction separately.

### 11.4 CYR-DOC-0072 — Language Grammar Completion Specification v0.1 (legacy 58326)

- §14 provides a registry summary; it describes a complete grammar model and lists unresolved await/spawn, block, generic and pattern issues.
- §27 is a later Core Grammar Resolution Phase 1, explicitly Draft/Proposed and explicitly not a complete EBNF. Its GRR decisions remain proposals/open items. §29 records it as a v0.7 addition.
- The legacy ID 58326 is also assigned to CYR-DOC-0012 (Security & Safety Specification) in the source registry. This is a confirmed legacy-ID collision in the archive registry, not a reason to merge the records or change either canonical ID. The registry already records duplicate legacy IDs as an issue.

**Finding:** §27 is relevant later grammar work, not an authenticated v0.1 source. Keep Unverified; preserve canonical identity and track the legacy-ID collision independently.

### 11.5 Cross-record provenance boundary

The evidence classes differ: 0001 has broad synopsis content; 0002 has an unresolved pointer to a user-edited source edition; 0025 and 0072 have detailed later Draft/Proposed resolution passes. None of these establishes the original full text or clause-level derivation. No source status is promoted. The exact user-edited edition referenced by §14 row 2 is the highest-value recovery lead in this group. No grammar/type implementation gate is closed by this pass.


## 12. Prior-conversation recovery check for the CYR-DOC-0002 user edition — 2026-12-22

A targeted search of prior Cyrastra conversations was performed for the exact “user-edited edition” pointer in archive §14 row 2. Earlier discussion on 2026-12-22 (P0-01B) had already established that grammar content survives in the consolidated archive but that standalone source provenance and completeness were not confirmed. The prior project conversations `Cyrastra main 3` and `Cyrastra main 4` were also reviewed in the context search; no filename, storage location, version, text excerpt or provenance record for the referenced user-edited CYR-DOC-0002 edition was found.

A general prior statement that historical DOCX snapshots v0.1–v1.1 were unavailable is not treated as an owner declaration that this specific CYR-DOC-0002 source is permanently lost. The current record remains **Unverified**, not Lost. This search does not rule out an external file or an artifact not represented in prior conversation context. The exact user-edited edition remains a recovery lead, but no new artifact identity is available from the conversation history.


## 13. Legacy-ID collision inventory — 2026-12-22

A complete duplicate scan of the current 106-record `Cyrastra_Document_Registry.md` found exactly three repeated non-empty Legacy IDs:

| Legacy ID | Canonical records | Interpretation / handling |
|---|---|---|
| 58326 | CYR-DOC-0012 Security & Safety Specification v0.1; CYR-DOC-0072 Language Grammar Completion Specification v0.1 | Distinct document identities; source collision must be resolved from original provenance, not by guessing. This directly affects the 0072 historical-source lead. |
| 59382 | CYR-DOC-0052 Memory Testing & Sanitizer Integration Specification v0.1; CYR-DOC-0081 Trait Composition & Supertrait Semantics Specification v0.1 | Distinct document identities; no automatic canonical-ID merge or reassignment. |
| 92741 | CYR-DOC-0024 Architecture Consistency Audit v0.1; CYR-DOC-0031 Architecture Consistency Audit v0.2 | Same title family across versions; still a duplicated Legacy ID in the source registry. Confirm intended version identity from original source records. |

Canonical IDs remain unique and unchanged. Legacy IDs are preserved verbatim as source metadata; do not silently rewrite them. The 0072 row cannot use 58326 as a unique historical locator until the collision is resolved against source evidence. This inventory does not change any Source Verification status or imply loss/recovery.

## 14. Git-history provenance boundary for the master archive — 2026-12-22

The repository history for docs/Cyrastra_Final_Documents.md was inspected through the GitHub commits-by-path endpoint, including the former root path Cyrastra_Final_Documents.md.

- The archive first entered the repository in commit ddad7ff7db119be788a178318b68848ce66c38fa on 2026-12-18 (Add files via upload). The initial commit added the archive as a whole; the API exposes no prior parent history for the archive content.
- Commit 92dc09ee69c29297013c308415b6b68061b9d2c5 on 2026-12-18 renamed it into docs/. The pre-rename path history contains only the initial upload and this rename.
- Subsequent archive-path commits inspected (including c64298e, 414adfa, and the 2026-12-22 P1-01 / Stage 0 index updates) changed registry counts, limited audit wording, or appended cross-document index entries near the end of the archive. They do not provide earlier revision snapshots or source diffs for §§27 and 30.
- Both §27 Core Grammar Resolution and §30 Type Semantics Resolution are already present in the archive at the initial upload snapshot. Their internal changelog labels v0.7 and v0.8 are therefore preserved as archive-authored historical statements, but cannot be independently corroborated by this repository's Git history.
- The archive's own header says it was transformed from Cyrastra_Full_Technical_Documentation_v1.2.docx and gives a 2026-12-16 build date. The Git upload on 2026-12-18 proves only when the Markdown snapshot entered this repository; it does not prove the DOCX's actual creation date, authorship, version lineage, completeness or that all sections were present in that DOCX.
- A recursive develop tree scan at the audited HEAD found no .doc, .docx or .pdf files. This is repository-tree evidence only; it does not cover external backups or attachments.

**Conclusion:** Git can authenticate the repository's initial Markdown snapshot and later append-only archive edits, but cannot reconstruct the pre-upload editorial history or establish clause-level provenance for §27/§30. Keep CYR-DOC-0002/0072 and CYR-DOC-0025 Unverified; do not promote GRR/TSR proposals to normative authority. Recovery requires the actual historical DOCX, user-edited lexer/parser edition, exports, or other independently dated source artifacts.

## 15. Reconciliation of the master-DOCX availability claim — 2026-12-22

An older Source Verification Matrix statement said DOCX v1.2 remained available as a Project attachment and that a duplicate matched its extracted text. The 2026-12-22 recursive visible-Library inventory returned 45 items but did not include either named DOCX. The repository tree likewise contains no DOC/DOCX/PDF file. This is a discrepancy between an earlier inventory report and the latest bounded inventory, not proof that the file never existed or that no external copy remains.

The Matrix and History have been corrected to label the v1.2 availability/duplicate claim as historical and not currently reverified. Until the source bytes are reattached or located, treat archive header metadata (63 pages, 922 paragraphs, 20 tables) and the duplicate SHA-256 claim as unverified source metadata, not independently checked facts. This does not change the Source Verification statuses of the six AUTH-01 records.
## 16. ICP-1 boundary cross-check against archive §§27 and 30 — 2026-12-22

The accepted ICP-1 decision was cross-checked against the actual text of §27 Core Grammar Resolution and §30 Type Semantics Resolution. Both sections were already present in the initial Git archive upload and explicitly identify themselves as Draft / Proposed. Their detailed proposals do not become normative merely because ICP-1 Option A was later accepted.

### 16.1 Grammar boundary — §27

- §27 proposes multiword type constructs `mutable reference` and `owned`, generic-aware parsing, `await`, `spawn`, `match`/Pattern, `for`, tuple/function types, `break`/`continue`, and `Result`/`Ok`/`Err` forms. GRR-009 remains Open; the section itself says its fragments are not complete EBNF and lists unresolved grammar questions.
- ICP-1 explicitly excludes borrowing/references and ownership-bearing payload, and admits only the exact function/call/return constructs that must be specified in a separately approved P1-01 grammar.
- Therefore no GRR rule or syntax fragment in §27 can be assumed to be part of ICP-1 without explicit owner approval and a conformance-ready grammar. In particular, §27's `reference`, `mutable reference`, `owned`, `for`, `match`, `await`, `spawn`, tuple and Result syntax are not admitted by this audit.

### 16.2 Type boundary — §30

- §30.2 proposes the broad IntN/UIntN families and aliases `Int=Int64`, `UInt=UInt64`, `Byte=UInt8`, `Short=Int16`, `Long=Int64`. ICP-1 selects only a direction toward one canonical signed 64-bit source type; the exact source identity, alias policy and value domain remain Open. None of those aliases or wider families is accepted by implication.
- §30.3–30.5 leave arithmetic overflow, division edge cases, conversions and Float/IEEE behavior Proposed/Open. ICP-1 does not close these semantics.
- §30.6–30.8 discuss dynamic, Tuple/Void/Never, SIMD and mathematical vector types. They are outside the one-source-type initial profile unless separately admitted; they remain part of the wider language design, not permanently discarded.
- TSR-001…TSR-014 remain Draft/Open as recorded in §30. They do not constitute a normative contract and cannot be used to fill GA-05 gaps by inference.

### 16.3 Current decision reconciliation

| Item | Current status |
|---|---|
| ICP-1 Option A direction | Accepted by owner |
| One canonical signed 64-bit source type | Direction accepted; detailed identity/value contract Open |
| Alias policy (`Int`, `UInt`, etc.) | Open; §30 proposals not accepted |
| Exact ICP-1 grammar and lexical contract | Open; §27 is not approved grammar |
| Overflow, conversion and Float rules | Open / outside initial profile unless separately admitted |
| References, borrowing, ownership payload, Drop/cleanup | Excluded from ICP-1; retained for later profiles |
| AUTH-01 | Open; historical authorities remain Unverified |
| Gate A / Gate B and implementation authorization | Open / not authorized |

**Conclusion:** ICP-1 is a narrow profile direction, not blanket ratification of the archive's later grammar/type proposals. Keep §27/§30 Draft / Proposed, keep GA-05 detailed contract Open, and do not start Lexer/Parser or typed frontend implementation on the strength of those sections.
## 17. Internal archive changelog sequence — 2026-12-22

A complete search for changelog-style version entries found a contiguous sequence v0.1 through v0.9 in the current archive:

| Archive version | Location | Recorded addition |
|---|---:|---|
| v0.1 | §17 | Initial consolidated edition / registry of 82 records |
| v0.2 | §17 | Generic Constraints & Where Clauses |
| v0.3 | §19 | Trait Implementation & Coherence Rules |
| v0.4 | §20 | Trait Composition & Supertrait Semantics |
| v0.5 | §23 | Generic Associated Types & Associated Type Semantics |
| v0.6 | §25 | Generic Functions & Monomorphization; Project Status Review |
| v0.7 | §29 | Core Grammar Resolution Phase 1 (§27) |
| v0.8 | §31 | Type Semantics Resolution Phase 1 (§30) |
| v0.9 | §33 | Ownership & Lifetime Resolution Phase 1 (§32) |

This is positive evidence of internal consistency in the consolidated archive's own changelog: the listed v0.1–v0.9 entries are contiguous and align with the cited section additions. It does **not** provide independent timestamps, source artifacts, authorship, checksums or clause-level provenance for any version. Since the entire archive entered Git in one initial upload, this sequence remains archive-authored history rather than externally corroborated revision history. Do not treat this as recovery of the original CYR-DOC-0002/0025/0072 sources.

## 18. Fresh connected-Library recovery check — 2026-12-23

A fresh recursive Library inventory was run during continuation of Cyrastra main 5. The visible `/Cyrastra` folder contains exactly the three project Markdown records `Cyrastra_Document_Registry.md`, `Cyrastra_Final_Documents.md`, `CyrastraHistory.md` and `RoadmapCyrastra.md`? **Correction:** the recursive result exposes four project records when the root-level `RoadmapCyrastra.md` is counted under `/Cyrastra`: the registry, consolidated archive, history and roadmap. No standalone DOCX/PDF/Markdown source files for CYR-DOC-0001/0002/0003/0025/0026/0072 were returned. The root inventory also contains no separately named master DOCX v1.2. This reconfirms only the current visible Library listing; it does not prove permanent loss or exclude other storage locations.

The consolidated archive was then searched and read at the relevant matches. §14 identifies CYR-DOC-0002 (Lexer & Parser Specification v0.1, legacy ID 84621) and explicitly says to use a **user-edited edition as the source**. The archive does not provide that edition's filename, version, date, location, content excerpt or stable artifact locator. This remains a concrete recovery lead, but not a retrievable source. The earlier targeted prior-conversation check found no locator; no new locator emerged in this Library pass.

§27 contains a detailed Core Grammar Resolution Phase 1 (v0.1) with GRR-001…GRR-010 and partial grammar fragments. Its own text labels it Draft / Proposed and says it is not complete EBNF. §30 contains Type Semantics Resolution Phase 1 (v0.1), with proposed numeric domains, arithmetic/conversion/Float/dynamic rules; it is also Draft / Proposed. These are useful archive-contained derivative proposals, not authenticated originals of CYR-DOC-0002/0072/0025 and not approved normative authority.

**Updated bounded conclusion:** the visible connected Library still does not expose the user-edited CYR-DOC-0002 edition or any of the six standalone original authorities. Path A remains not presently actionable from the checked corpus, while external/owner-supplied recovery remains possible. All six records stay Unverified; AUTH-01 remains Open / unselected; no Path B authorization is inferred. No grammar/type clause is promoted and no implementation gate changes.
