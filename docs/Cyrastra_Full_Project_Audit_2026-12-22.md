# Cyrastra — Full Project Audit

**Audit date:** 2026-12-22  
**Audited branch:** `develop`  
**Baseline source-tree commit:** `0e0ac55e2172c987470fe200ea3b260485065efd`  
**Audit artifacts:** full audit and index added after the baseline; current tree now includes both.  
**Protected branch:** `main` — not modified  
**Audit type:** repository-wide inventory, decision/provenance reconciliation, architecture, implementation, tests, CI and documentation consistency  
**Status:** Findings recorded; targeted documentation corrections applied. This report does not approve any open language or architecture decision.

---

## 1. Executive conclusion

Cyrastra is a substantial design/documentation project with a small but real Stage 0 C++ bootstrap infrastructure. It is **not yet a Cyrastra source compiler**.

The repository has reached a stable baseline for source ownership, byte spans, diagnostics transport, names, AST identity/graph infrastructure, compilation sessions, the driver skeleton and LLVM C++ library linkage. The latest verified Stage 0 code commit passed 56/56 CTest cases and the LLVM C++ link smoke test. No source-to-IR or source-to-object path exists.

The main systemic issue is not missing files from GitHub: the current tree is complete as a Git snapshot and all existing local Markdown links checked by CI resolve. The issue is **discoverability and authority tracking**. There are many parallel audits, proposals, snapshots and specification drafts, while the central registry mainly tracks the 106 canonical historical/specification records and only a small subset of supporting engineering documents. Several current-state files also retain stale statements from earlier checkpoints.

### Highest-priority findings

| ID | Priority | Finding | Status |
|---|---|---|---|
| AUD-01 | P1 | Project Document Registry does not index most supporting engineering documents; 60 Markdown documents are not individually named there. | Mitigated by a new complete document index, linked from Registry and README; index now lists all 98 docs Markdown files. |
| AUD-02 | P1 | Project Memory top-level status and Smart Passing wording are stale/ambiguous; latest P1-01 Gate B scope audit is not yet reflected. | Correction required. |
| AUD-03 | P1 | The 2026-12-21 End-to-End Audit and older Project-Wide Audit contain stale target/toolchain and repository snapshots. | Historical snapshots must be explicitly superseded. |
| AUD-04 | P1 | Registry and Source Verification Matrix had different provenance wording for 12 Lost-original records. | Aligned in commit `0347ba9bd31c51bfd24df75c6c0419ec47d15d7d`; normalized categories unchanged. |
| AUD-05 | P1 | Stage 0 ADR understated current LLVM C++ link evidence. | Corrected in commit `537b97387e493c58d41b1b4f565c0ecbd690f232`. |
| AUD-06 | P1 | Windows COFF fixture workflow exists, but no run for that workflow was found in the current `develop` Actions history. | Open evidence gap. |
| AUD-07 | P1 | Accepted Smart Passing package-boundary decision is distributed across Project Memory, History and integration review rather than one compact canonical ADR/decision record. | Governance follow-up; no new decision made. |
| AUD-08 | P1 | Roadmap, Project-Wide Audit, Recovery Plan and Project Memory contain append-only sections with repeated section numbers and historical status text. | Needs controlled cleanup; do not renumber blindly because existing references may depend on headings. |

The most important implementation rule remains unchanged: **do not implement a conforming Lexer/Parser or source-to-IR pipeline until Gate A and the applicable Gate B contracts are closed.** The current progress line remains 1/10 milestones (10%).

---

## 2. Scope and method

This audit checked the live GitHub repository tree on `develop`, branch/PR state, recent commit history, registry and source matrix, standalone specification index, project memory, history, roadmap, current progress dashboard, existing project-wide and domain audits, CMake, workflows, implementation headers/sources, unit tests and toolchain fixtures.

Evidence categories are kept separate:

- **Exists** — a file or code artifact is present.
- **Proposed / Draft** — a design is documented but not accepted.
- **Accepted** — an explicit owner decision exists.
- **Implemented** — code exists.
- **Tested / Verified** — the exact code or document commit has successful evidence.
- **Unverified / Lost / Partial** — source provenance/completeness classification, not a design or implementation status.

This is a repository audit. It does not prove that no additional source exists in inaccessible historical chats, external backups or other storage.

### 2.1 Current authority and navigation map

| Need | Current source of truth | Boundary |
|---|---|---|
| Project orientation | `README.md` | High-level status; links to detailed sources. |
| Active implementation order | `docs/RoadmapCyrastra.md` §7.3 | The old §9 sequence is historical; do not treat it as the active order. |
| Compiler milestone/progress | `docs/Cyrastra_Compiler_Progress.md` | Verified milestone count, evidence and implementation backlog. |
| Durable working context | `docs/Cyrastra_Project_Memory.md` | Continuity summary, not normative language authority. |
| 106 canonical document identities | `docs/Cyrastra_Document_Registry.md` | Provenance, design and implementation statuses are separate. |
| Source completeness/provenance | `docs/Cyrastra_Source_Verification_Matrix.md` | Does not approve design or implementation. |
| Gate A decisions GA-01…GA-16 | `docs/Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md` | Canonical Gate A register. |
| Gate B dependency IDs | `docs/Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md` | Canonical Gate B dependency register. |
| P1-01 cross-register navigation | `docs/Cyrastra_P1_01_Owner_Decision_Packet_2026-12-22.md` | Index only; not a second decision register. |
| Gate B P1-01 applicability | `docs/Cyrastra_Gate_B_P1_01_Decision_ID_Scope_and_Readiness_Audit_2026-12-22.md` | Scope audit only; closes no IDs. |
| Complete document navigation | `docs/Cyrastra_Project_Document_Index_2026-12-22.md` | Lists files; does not determine authority. |
| Current repository-wide synthesis | This document | Findings and risks; not a normative language specification. |

When two supporting documents appear to disagree, use the canonical register/ADR and latest explicit owner decision. Do not infer acceptance from a proposal, a cross-audit, a test fixture or a file's presence.

---

## 3. Repository and governance state

### 3.1 Branches

Snapshot observed during the audit:

| Branch | Observed head | State / role |
|---|---|---|
| `develop` | `0e0ac55e2172c987470fe200ea3b260485065efd` before audit corrections | Current integration/source-of-truth branch. |
| `main` | `ddad7ff7db119be788a178318b68848ce66c38fa` | Protected; untouched. |
| `ai/arena` | `ddad7ff7db119be788a178318b68848ce66c38fa` | Experimental branch, aligned with `main` at this snapshot. Preserve the exact project context phrase **“Astra 6.3 in arena ai”**. |
| `arena/05ddf818-cyrastra` | `cfd3633f79771c58865fd9db07b99cc9ab0fc89f` | Stale/diverged review branch; do not merge wholesale. |
| `docs/add-document-registry-to-readme` | `c713a5d04269c35352422132fe17386412d97306` | Historical PR branch. |
| `docs/cyrastra-vision-and-project-memory` | `f4c1b6d88963787741eb6a5c37126c6cb88b340f` | Historical merged PR branch. |
| `docs/progress-checkpoint-2026-12-20` | `679362c825d2a769d35d99a8410064f7c9b73c9e` | Historical checkpoint branch. |
| `docs/project-wide-documentation-audit` | `679362c825d2a769d35d99a8410064f7c9b73c9e` | Historical audit branch; stale relative to current develop. |
| `docs/smart-passing-internal-package-audit` | `78355df4440c4d9363e26733ccb18a73bca5d928` | Historical Smart Passing branch; content was selectively ported. |

At the comparison snapshot, `develop` was 730 commits ahead of `main` and not behind it. `develop` itself was not reported as protected, while `main` was protected. This leaves the active integration branch with less repository-level protection than the stable branch; consider adding required checks/PR protection to `develop` once the workflow set is stable.

### 3.2 Pull requests

- PR #2 and PR #4 were merged.
- PR #1, #3 and #5 were closed without merge.
- PR #1's useful registry/README link was integrated separately.
- PR #3's Smart Passing documents and package-boundary decision were selectively ported.
- PR #5's useful repository/architecture audits were selectively ported; its stale branch must not be merged wholesale.
- PR #5's source branch was substantially behind and diverged from current `develop`; this is consistent with the integration review's explicit supersession decision.

Closed-unmerged PR status must not be interpreted as “content absent”. The current `develop` tree contains several selectively ported artifacts. No GitHub issues were returned by the repository issue-list query at the audit snapshot.

### 3.3 Repository protection and licensing

- `main` is protected; `develop` was not reported as protected in the branch listing.
- The repository is public.
- No `LICENSE` file exists in the audited tree. The README correctly avoids claiming an open-source license. License selection remains an owner decision.
- `CONTRIBUTING.md`, `SECURITY.md`, issue forms and a PR template exist.

---

## 4. File inventory and document discoverability

### 4.1 Exact tracked-file counts

At the audited tree snapshot:

| Area | Count |
|---|---:|
| Tracked files (blobs) at original baseline | 150 |
| Markdown files across repository at original baseline | 100 |
| Markdown files under `docs/` at original baseline | 96 |
| Standalone specification documents under `docs/specifications/` | 20 |
| Public headers under `include/` | 17 |
| C++ implementation files under `src/` | 8 |
| Files under `tests/` | 17 |
| Unit-test translation units | 10 |
| GitHub Actions workflows | 3 |

The two audit artifacts added after the original source-tree baseline increase the current repository to 152 tracked files, 102 Markdown files overall and 98 Markdown files under `docs/`. The 20 standalone specification documents are all represented in `docs/specifications/README.md`. The repository also contains the 208 KB consolidated `Cyrastra_Final_Documents.md` archive, `CyrastraHistory.md`, Roadmap, Project Memory, source matrix, registry and numerous dated audits/proposals/checkpoints.

### 4.2 Registry gap

The canonical registry has 106 unique Canonical IDs, and every local Markdown link currently present in it resolves. However, the registry is not a complete navigation index for the wider documentation corpus: **60 supporting Markdown documents under `docs/` are not individually named in the registry**. The complete [Project Document Index](Cyrastra_Project_Document_Index_2026-12-22.md) is now linked from both the Registry and README and lists all 98 Markdown documents currently under `docs/`. This includes current Gate A/Gate B support artifacts, dated audits, implementation readiness reviews, source-coordinate reviews and historical checkpoints.

This is not evidence that those files are absent or untracked. It is a discoverability/ownership problem: future work can overlook an existing decision or repeat an audit because the document is not easy to find from the central index.

**Correction created:** [Cyrastra Project Document Index](Cyrastra_Project_Document_Index_2026-12-22.md). It lists all 98 Markdown files currently under `docs/`. It is a navigation inventory, not a second authority register.

### 4.3 Specification inventory

The standalone specification directory contains 20 documents:

- CYR-DOC-0074 v0.2 — Smart Passing.
- CYR-DOC-0083–0096 v0.2 — Place/Borrow, Typed AST, frontend pipeline/session/conformance, lowering, core IR, memory/pointers, CFG, optimizer, alias analysis, types/layout, ABI and code generation.
- CYR-DOC-0102–0104 — archive-derived generic constraints, associated types and monomorphization material.
- CYR-DOC-0105–0106 v0.2 — self-hosting/bootstrap and async I/O/Event Loop.

The 0074 and 0083–0096 and 0105–0106 v0.2 documents are new editions associated with owner-declared lost v0.1 originals. They are not recovered originals. CYR-DOC-0102–0104 preserve available master-archive sections 16, 22 and 24 with provenance; their independent original WritingBlock status is not established.

All these specification documents remain Draft / Proposed unless a separate explicit owner decision says otherwise. Their decision sets remain open. No specification's existence proves implementation.

### 4.4 Source matrix and registry reconciliation

The 106 unique Canonical IDs are present in both the registry and Source Verification Matrix. The normalized source-disposition totals remain:

| Source status | Count |
|---|---:|
| Unverified | 78 |
| Partial / Missing | 8 |
| Lost — Owner Declared (original versions) | 17 |
| Partial — archive text available | 3 |
| **Total** | **106** |

The 17 Lost count refers to original versions, not to the existence of new v0.2 editions. The registry and matrix had differing provenance wording for 12 Lost-original entries. The Matrix descriptions were aligned to the Registry in commit `0347ba9bd31c51bfd24df75c6c0419ec47d15d7d`. The normalized category totals did not change.

The three Legacy ID collision groups remain 58326, 59382 and 92741. 82741 is not a collision. Canonical IDs provide the unique identity; historical Legacy IDs must not be rewritten merely to make them unique.

---

## 5. Accepted decisions and their boundaries

The following decisions are accepted and should not be reopened merely because an older document still contains a recommendation.

### 5.1 Stage 0 host implementation stack

Accepted by the project owner on 2026-12-22:

- C++20 as the Stage 0 host implementation language.
- CMake as the primary build system.
- LLVM C++ API behind a narrow backend adapter.
- CTest + GoogleTest.
- Windows x86-64 as the initial verified host CI baseline, without claiming that the eventual supported host matrix is Windows-only.

The Stage 0 ADR was corrected to reflect current LLVM C++ linking evidence. Stage 0 CI #116 verified LLVM 23.1.7 archive hash/provenance, CMake package discovery, build/link of the LLVMCore/LLVMSupport smoke target and its test execution.

### 5.2 First emitted target family

The first target family is accepted:

- Windows x86-64 / AMD64.
- LLVM triple `x86_64-pc-windows-msvc`.
- COFF object format.
- Microsoft x64 ABI family.
- LLVM as the initial backend.

This does **not** close the full toolchain profile. Linker choice/version, Windows SDK, deployment baseline, exact target data layout, symbol/linkage policy and complete target conformance evidence remain open.

### 5.3 Smart Passing package boundary

Accepted at the project architecture level:

- Smart Passing is a separate internal Cyrastra package/system.
- It has its own codebase/API and is developed/tested as a separate unit.
- It ships bundled with the compiler; end users do not install or manage it separately.
- The compiler remains the semantic authority and validates physical passing plans.

Not accepted/implemented by that decision: package API, plan schema, strategy legality, pipeline placement, evidence model, ABI interface, versioning, diagnostics, conformance or actual package code.

The Project Memory row currently uses wording equivalent to “implemented as a package”, which is ambiguous and should be changed to “accepted package architecture; implementation not established”. A compact formal decision record would improve traceability; do not create one by silently expanding the accepted scope.

### 5.4 Parallel source verification

P0-01B source verification continues as a parallel workstream. It is not a blanket prerequisite to all bounded compiler work. The bounded slice still requires authoritative or explicitly owner-approved subset-specific grammar, type, semantic, IR and ABI contracts.

---

## 6. Open decisions and hard gates

### 6.1 Gate A — source language authority

Gate A remains **Open**.

The source grammar and semantic authorities are not fully verified. The master archive contains useful overviews and partial Draft / Proposed grammar fragments, but not a complete accepted grammar for the first compiler slice.

The canonical GA-01…GA-16 register is `Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md`. The consolidation packet, worksheet, evidence sheet and closure-readiness review are supporting materials, not competing decision registers.

Important open areas include:

- exact ordinary function declaration, parameter-list, result-annotation, body, return and direct-call productions;
- declaration ordering, forward references, recursion and symbol identity;
- expression/argument evaluation order and call effects;
- exact source type inventory, type identity, literal typing, conversions and overflow;
- Unit/Void/Never and non-returning/exceptional behavior;
- source encoding, BOM and newline policy, byte offsets vs displayed columns and tab stops;
- diagnostic authority, code namespace, severity, rendering, recovery and precedence.

**GA-05 remains unselected and blocking.** Int64 is a candidate discussed in proposals, not an accepted Cyrastra source type. Do not infer source-language type identity from LLVM `i64`.

### 6.2 Gate B — IR, types, ownership, ABI and lowering

Gate B remains **Open**.

The canonical dependency register is `Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md`. The P1-01 scope audit classifies the existing decision IDs by first-slice applicability; it does not close any of them.

Hard or conditional first-slice obligations include:

- logical module/function/block containment and identity;
- SSA definition identity and same-block use ordering;
- direct-call callee identity, ordered logical arguments/results and effects;
- one final terminator plus explicit divergence/exception/cleanup boundary;
- exact admitted source-to-IR type mapping;
- source provenance through AST/lowering/IR;
- applicable Place/ownership/Drop facts, or a proof that they cannot apply to the approved subset;
- Windows x64 parameter and return classification, register/stack responsibilities and alignment;
- verifier ownership and positive/negative conformance fixtures;
- explicit owner choice of PPP vs a constrained ABI-only path.

Full dominance algorithms, aggregate layout, full borrow checking, async CFG, FFI and persisted textual IR can be deferred only when the approved source subset excludes the relevant constructs and negative tests enforce those exclusions.

### 6.3 Other project-wide open domains

| Domain | Current status |
|---|---|
| Runtime / startup / shutdown | Broad proposals exist; no Cyrastra runtime implementation. First executable runtime boundary remains open. |
| GC / managed memory / root maps | Audits and proposals exist; collector algorithm, roots, relocation, reclamation and interaction with ownership remain open. |
| Concurrency / Task / Thread / Scheduler | Design direction exists; complete contracts and implementation remain open. |
| Async / Event Loop | CYR-DOC-0106 v0.2 Draft / Proposed; AIO-001…032 open; no implementation. |
| FFI / Bridge / callbacks | Architecture documented; ABI, ownership transfer, callback lifetime, error translation and conformance remain open. |
| Plugin system / dynamic modules | Design material exists; trust, isolation, loading/unloading and compatibility remain open. |
| Build / linker / artifacts / cache | Build UX direction exists; user-facing CLI, manifest, linker pipeline, artifact metadata and incremental cache are not implemented. |
| Standard Library / platform SDK / HAL | Broad project scope only; no implementation. |
| GUI / UI markup / Designer | Long-term design scope; no implementation. |
| IDE / LSP / debugger / profiler | Long-term direction; not a current compiler milestone. |
| Security / release / licensing | Security policy exists; no license selected, no release pipeline or signed artifact policy established. |

The long-term Cyrastra-first standalone IDE with downloadable extensions remains a late-stage goal, not a current blocker.

---

## 7. Implementation audit

### 7.1 What exists

The current codebase is a Stage 0 support layer:

- Source identity and immutable source-file storage.
- Half-open byte-based source spans and LF-based line indexing.
- Session-owned SourceManager and DiagnosticEngine.
- Session-level validation of diagnostic SourceId and byte-span containment.
- NameTable exact-byte interning, table-qualified NameId and stable spelling storage.
- Strong ID domains for NameId, SymbolId and AstNodeId. SymbolId is currently an identity type only; there is no symbol table or name-resolution implementation.
- Monotonic Arena limited to trivially destructible object types.
- Header-only AstContext with context-qualified node identity, reset epochs, child edges, graph verification and deterministic preorder traversal.
- FrontendInvocation owns AstContext and NameTable and borrows the session SourceManager.
- CompilationSession owns multiple stable FrontendInvocation objects.
- Driver skeleton supports `--help` and `--version`; it explicitly says source compilation is not implemented.

### 7.2 What does not exist

No conforming implementation exists for:

- lexer/tokenizer;
- parser or grammar-driven AST node taxonomy;
- declaration collection/name resolution;
- semantic analysis or type checking;
- typed source frontend / Validated Lowering Unit;
- Cyrastra IR builder or verifier;
- Smart Passing package;
- Cyrastra-to-LLVM lowering;
- compiler-generated COFF object emission;
- Cyrastra runtime, linker or executable pipeline;
- user-facing project manifest/build CLI;
- incremental build/cache;
- source-level conformance corpus.

The `AstContext` currently provides generic identity/graph substrate only. It does not define Cyrastra expression, statement, declaration, type or pattern node kinds. Its implementation is in the public header; there is no separate `src/ast/ast_context.cpp` file in the current tree.

The existing Windows COFF fixtures are hand-authored LLVM IR, not output from the Cyrastra compiler. They are toolchain experiments and must not be described as source compiler conformance.

### 7.3 Code/test inventory

- 17 public headers.
- 8 C++ implementation files under `src/`.
- 10 unit-test translation units.
- 1 LLVM C++ link smoke source.
- 5 hand-authored LLVM IR COFF fixtures and one PowerShell verifier.
- 17 files total under `tests/`.

The current support layer is intentionally small. Do not create placeholder Lexer/Parser/IR directories simply to make the tree look complete; implement only after the relevant contracts close.

### 7.4 Code-review observations and explicit lifetime constraints

- SourceManager and NameTable IDs are qualified by owner identity; their global identity allocators use checked compare/exchange loops and reject exhaustion rather than wrapping/reusing identities.
- AstNodeId is context-qualified; AstContext reset starts a new identity epoch. AST traversal and whole-context graph verification are iterative and covered by a 4,096-node test. Shared children are currently allowed; language-specific tree/edge/arity policy is not defined.
- CompilationSession owns SourceManager, DiagnosticEngine and stable FrontendInvocation objects. Each FrontendInvocation owns AstContext and NameTable and borrows the session SourceManager. The session boundary validates SourceId membership and byte-span containment before registering AST headers.
- DiagnosticEngine remains source-manager-agnostic by design. Only the CompilationSession span-bearing report path establishes session provenance; the public session diagnostic view is const.
- Arena intentionally supports only trivially destructible objects. Non-trivial AST payloads need side storage or a separately approved destruction strategy; do not remove the restriction as a convenience fix.
- SourceSpan is a half-open byte range. SourceFile preserves source bytes and currently indexes line starts only at LF. CRLF works as a single line transition through LF; standalone CR is not recognized. BOM bytes and UTF-8 multibyte bytes remain part of offsets. User-facing display columns, encoding validation, BOM and newline policy remain open.
- AstContext is single-thread-confined, not thread-safe. Traversal blocks mutation through its own API while callbacks are active; this is a reentrancy guard, not synchronization.

No new functional defect was confirmed in the inspected Stage 0 support paths during this audit. This is a focused code review, not a sanitizer/static-analysis proof or a claim that the future compiler pipeline is correct.

---

## 8. CI and test evidence

### 8.1 Stage 0 build

[Stage 0 CI #116](https://github.com/Astra753/Cyrastra/actions/runs/51057312894) passed on code commit `ee55e3004aac6020e5f4fef2a71bb3a8596bbb26`.

Verified steps include:

- official LLVM 23.1.7 archive download;
- SHA-256 verification and provenance attestation verification;
- zlib/zstd setup;
- CMake configure with exact LLVM 23.1.7 package;
- MSVC x64 C++20 build of compiler skeleton, unit tests and LLVM C++ link smoke;
- CTest: **56/56 passed**;
- driver `--version` and `--help` smoke checks.

A comparison from that code commit to the audited `develop` head showed only documentation changes; no source/header/test/CMake/workflow code paths changed after the verified code commit. Thus the current source tree is the same code tested by #116, although #116 is not a run on the latest documentation-only commit. A later Stage 0 run #118 also passed on commit `40d654486d7f7b33975f68c9cb006150e90939ad` after an ADR-only documentation change. It revalidated the same unchanged code paths: LLVM 23.1.7 setup, C++ build/link smoke, CTest 56/56 and driver smoke.

### 8.2 Documentation CI

[Documentation checks #363](https://github.com/Astra753/Cyrastra/actions/runs/51066232392) passed on the audit commit `eb39430962dbbc1ce30162ad5d253eb00f8b950f`, after the complete document index, Registry/README links, Project Memory/History updates and authority map were present. It validates local Markdown links. It does not validate external URLs, specification semantics, code, source provenance or compiler behavior.

### 8.3 Windows COFF workflow gap

`.github/workflows/windows-coff-smoke.yml` exists and invokes `tests/toolchain/windows-coff/verify-coff.ps1` using LLVM 23.1.7 tools. No run with workflow name “Windows COFF toolchain smoke” was found in the current `develop` Actions run history. The workflow's presence is not execution evidence.

The Stage 0 workflow does build the LLVM C++ link smoke target, but does not execute the separate COFF fixture verifier. These are distinct checks.

### 8.4 Missing CI coverage

Not established in current workflows:

- Linux host build/test;
- Clang build/test or multiple compiler toolchains;
- sanitizer builds;
- fuzz/property testing;
- source compiler end-to-end fixtures;
- generated-object ABI tests from Cyrastra source;
- runtime/executable tests;
- release packaging/provenance.

---

## 9. Cross-document inconsistencies and stale snapshots

### 9.1 Corrected during this audit

1. **Source Matrix provenance wording:** 12 Lost-original descriptions were aligned with Registry source descriptions in commit `0347ba9bd31c51bfd24df75c6c0419ec47d15d7d`. Counts and status categories did not change.
2. **Stage 0 ADR:** stale wording that said the current workflow did not prove LLVM C++ library linking was replaced with the actual #116 evidence. The ADR now distinguishes bootstrap C++ linking from an unimplemented Cyrastra backend. Commit `537b97387e493c58d41b1b4f565c0ecbd690f232`.
3. **Project Document Index:** all 96 Markdown files under `docs/` are now discoverable in one file. Commit `e2d8f15b2955d82b61896ce536e0a37630facbdb`.

### 9.2 Still requiring correction

- **Project Memory:** its top-level stage summary references older CI #10/#27 counts; it does not include the latest P1-01 Gate B decision-ID audit; and the Smart Passing row can be misread as saying the package is implemented. Update the top summary, accepted-decision wording and latest audit pointers. Preserve “Astra 6.3 in arena ai”.
- **End-to-End Project Audit (2026-12-21):** its snapshot says the initial target/ABI is not selected and describes an earlier repository tree/branch state. The accepted Windows x86-64 COFF/Microsoft x64 ABI family decision and Stage 0 code/CI evidence postdate or supersede that snapshot. Add a dated current-state correction; do not silently rewrite the historical evidence.
- **Project-Wide Audit:** its 2026-12-21 closeout snapshot contains old tree counts and stale “no implementation/build files” statements. Add a current-state appendix and point readers to this audit.
- **Roadmap:** current header and progress section correctly state Stage 0 is implemented and source compilation is not. However, appended historical sections repeat section numbers. Use section titles and the current §7.3 sequence rather than relying on ambiguous numeric references.
- **Recovery Plan / Project Memory:** repeated section numbering and old CI snapshots make it easy to quote obsolete state. Maintain an explicit “current status” block at the top and label historical snapshots.
- **Smart Passing decision:** accepted package boundary should be referenced from one compact decision record or a clearly marked accepted-decision section. Do not reopen the boundary; only its API and implementation remain open.

### 9.3 No evidence of broken existing local links

The Registry's existing local Markdown links resolved at the audit snapshot. Documentation CI passed its link-validation job. The problem is missing navigation entries, not broken paths.

---

## 10. Consolidated risk register

| ID | Priority | Risk | Required treatment |
|---|---|---|---|
| R-01 | P0 | Grammar/type/call semantics are not approved; parser implementation could freeze invented language behavior. | Close Gate A or explicitly approve a new bounded source contract. |
| R-02 | P0 | GA-05 scalar inventory is unselected; Int64 remains a candidate only. | Owner decision plus source/IR/ABI preservation proof. |
| R-03 | P0 | Gate B IR/effect/termination/type/ABI/verifier contracts remain Open. | Close applicable Gate B IDs before conforming source-to-object work. |
| R-04 | P0 | Source provenance and diagnostic authority are not complete for a real parser/frontend. | Close source-coordinate, diagnostic and recovery contracts. |
| R-05 | P1 | Project files and decisions are not centrally discoverable. | Keep the 96-file index current; link it from Registry/README/Project Memory. |
| R-06 | P1 | Historical snapshots can be mistaken for current status. | Date and supersede snapshots; maintain one current-state block. |
| R-07 | P1 | Target family accepted but full toolchain profile incomplete. | Pin linker, SDK, deployment baseline, data layout and symbol policy; execute COFF workflow. |
| R-08 | P1 | Smart Passing accepted architecture may be mistaken for implemented package. | Correct wording and record decision provenance; keep API/implementation Open. |
| R-09 | P1 | `develop` has weaker protection than `main`. | Consider required CI and PR policy on `develop`. |
| R-10 | P1 | No license selected. | Owner selects a license before claiming open-source distribution. |
| R-11 | P2 | Full GC/async/FFI/plugin/GUI/IDE design scope can distract from the first executable. | Stage by dependency; keep late-stage goals visible but out of P1-01 critical path. |

---

## 11. Recommended execution order

1. **Finish documentation governance corrections:** update Project Memory, add the current-state appendix to the 2026-12-21 audit snapshots, link the Project Document Index from Registry and README, and make the Smart Passing accepted/not-implemented distinction explicit.
2. **Reconcile canonical decision sources:** Gate A canonical register, Gate B dependency register, Owner Decision Packet, source matrix and this audit. Supporting documents must point to the canonical register rather than create competing decisions.
3. **Close Gate A:** source authority route (recover historical originals or approve a new bounded source contract), grammar, type inventory, calls/returns, declaration/recursion policy, effects/termination, coordinates and diagnostics.
4. **Close applicable Gate B:** logical IR, source-to-IR mapping, SSA/call/return/effects, provenance, applicable Place/ownership proof, Windows x64 ABI, verifier and conformance fixtures; owner chooses PPP vs ABI-only path.
5. **Run the separate Windows COFF fixture workflow** and record its evidence; pin the remaining toolchain profile.
6. **Only then implement the conforming frontend and IR path:** lexer → parser → name resolution → typed representation → lowering → verifier.
7. **Implement LLVM lowering and compiler-generated COFF tests.**
8. **Implement the minimal runtime/linker path** only after runtime/entry/ABI decisions needed for the first executable are accepted.
9. **Add broader CI and hardening:** Linux host, sanitizer, fuzz/property tests, source-level negative corpus and reproducibility.
10. **Keep later ecosystem work staged:** GC, concurrency, async, FFI, Bridge, plugins, SDK/HAL, GUI and IDE according to their dependency gates.

---

## 12. Current project status

Compiler milestone progress: **1/10 = 10%** — Stage 0 bootstrap infrastructure only.

- Stage 0 host stack: **Accepted**.
- Stage 0 bootstrap code and tests: **Implemented and CI-verified**.
- First target family Windows x86-64 COFF / Microsoft x64 ABI: **Accepted**.
- Exact full target/toolchain profile: **Open**.
- Smart Passing package architecture: **Accepted**.
- Smart Passing package API/implementation/conformance: **Open / not implemented**.
- Gate A: **Open**.
- Gate B: **Open**.
- GA-05 source type inventory: **Unselected / blocking**.
- Lexer/Parser: **Not implemented**.
- Typed frontend / semantic analysis: **Not implemented**.
- Cyrastra IR / verifier: **Not implemented**.
- Cyrastra-to-LLVM lowering / compiler-generated COFF: **Not implemented**.
- Runtime / linker / executable: **Not implemented**.
- License: **Not selected**.
- `main`: **untouched**.

The current working source of truth remains `develop`. The next work should reduce ambiguity and close the bounded contracts, not add another broad architecture document or start speculative parser code.


---

## 13. Post-audit owner decision and repository-head reconciliation — 2026-12-22

This addendum supersedes the earlier §12 statement that the GA-05 source type inventory is wholly unselected. The project owner subsequently selected **ICP-1 / Option A** for the first working compiler. The canonical record is [Initial Compiler Profile A Decision](Cyrastra_Initial_Compiler_Profile_A_Decision_2026-12-22.md), and the disposition is recorded in the canonical Gate A register §24.

### 13.1 Accepted decision and its limits

ICP-1 is a temporary initial compiler profile: narrow immutable by-value Int64, with no observable source storage/address identity, borrowing/references, ownership-bearing payload, Drop or hidden cleanup. This does not permanently restrict Cyrastra. The broader language feature vision remains in scope for later profiles and must be preserved in the roadmap.

The accepted profile direction does **not** close the detailed GA-05 source Type identity/value/alias/transfer contract. AUTH-01 remains Open; the original source authorities remain Unverified; Gate A and Gate B remain Open. Concrete grammar/lexical rules, call/effect/termination semantics, compiler-checkable Place/ownership non-applicability proof, logical IR mapping/verifier, ABI/Smart Passing boundary and SP-031 result/return transfer remain prerequisites. No Lexer/Parser or source-to-IR implementation is authorized by ICP-1 selection.

### 13.2 Live repository snapshot

- develop HEAD at the original audit checkpoint: 0fe3c0048cae84d3be02803265a1efa98dfe0746 — docs: index ICP-1 owner decision. Subsequent documentation-only reconciliation commits are recorded below.
- main: ddad7ff7db119be788a178318b68848ce66c38fa, protected and untouched.
- The latest ICP-1 decision sequence is recorded in commits 81db043, 1ac19d4, fa4a0d2, 2e76828, d7c3c2d, eb7fae0, 21c5577, 2baa4c2 and 0fe3c00.
- The latest Documentation checks run for 0fe3c00 completed successfully (run 51086811171).
- The repository tree contains 116 Markdown files under docs/. The latest commit only updates the document index and does not change compiler implementation.
- Compiler milestone progress remains 1/10 (10%). Stage 0 is verified; source compilation, typed frontend, Cyrastra IR, LLVM lowering, COFF emission from Cyrastra source, runtime and executable linking remain unimplemented.

### 13.3 Audit reconciliation required

The original audit snapshot and its §12 status table are historical evidence. Read them together with this addendum and the later canonical owner decision. The older end-to-end/project-wide audits and older roadmap checkpoints are not current status authorities where they conflict with the latest explicit decision. The current roadmap ICP-1 section, progress dashboard, canonical Gate A register and this addendum form the updated navigation path.


### 13.4 Stage 0 implementation and CI source review

A focused line-by-line review was performed on the current Stage 0 source/header/test substrate and build workflows: driver, SourceFile/SourceManager/SourceId/SourceSpan, diagnostics, NameTable/NameId, AstContext/AstNodeId/AstNodeHeader, Arena, CompilationSession, FrontendInvocation, CMakeLists, Stage 0 workflow, documentation workflow and Windows COFF smoke workflow. The review found no confirmed correctness defect in the reviewed ownership, identity, span-validation, AST graph/traversal or diagnostic paths. Existing tests cover foreign-session IDs, range rejection, reset epochs, graph cycles/shared children, traversal mutation guards, allocation alignment and exception behavior, exact-byte name interning, and diagnostic clearing/provenance.

The following are explicit limitations/gaps rather than proven defects:

- SourceFile line-start indexing currently recognizes LF bytes. CRLF works by indexing the LF boundary; standalone CR line endings are not recognized. The source encoding/newline/coordinate policy is still open, so this must be resolved and tested before the implementation is treated as the normative source-coordinate model.
- SourceSpan is a half-open byte range; user-facing columns, tabs, Unicode display width, BOM and malformed encoding behavior are not defined by the infrastructure layer.
- AstContext is a generic acyclic graph substrate, not a language-specific AST schema. Its header only checks SourceSpan shape; SourceId membership/range is validated at FrontendInvocation, as intended.
- Arena intentionally supports trivially destructible objects only. Non-trivial AST payloads need side storage or an explicitly designed destructor-aware allocator; the current static restriction must not be bypassed.
- The Stage 0 driver only handles the first argument and is explicitly a skeleton. Multi-argument CLI behavior is not a current language-compiler contract and should be specified before expanding CLI functionality.
- Windows COFF fixtures validate LLVM/object-level behavior, not Cyrastra source grammar, source-to-LLVM mapping, compiler-generated COFF or the project's complete linker policy.

No source Lexer/Parser, typed frontend, VLU, Cyrastra IR builder/verifier, ABI classifier, Smart Passing integration or source-to-object implementation was found in the repository tree. The Stage 0 workflow remains the relevant compiler-code CI; the documentation workflow validates local Markdown links only. ICP-1 does not remove any of these implementation gates.


### 13.5 Documentation reconciliation head — 2026-12-22

After the ICP-1 reconciliation, the following current-state sources were corrected on develop: RoadmapCyrastra, Project Memory, Full Project Audit, canonical Gate A register, Gate B dependency register, Compiler Progress, CONTRIBUTING and Project History. The document index snapshot metadata was refreshed. The current head before this index-only update was 80835edac494b56ee223d860e82e95ba5fd5b3f1; all changes were confined to documentation and did not modify compiler code or main. The documentation checks for the preceding reconciliation passed; the index refresh triggers another link-validation run.



### 13.6 Full decision-artifact reconciliation — 2026-12-22

A further cross-document pass identified stale pre-ICP-1 status language in owner review artifacts, the historical authority recovery check, GA-05 closure audit, grammar approval draft and Document Registry. These artifacts were updated to preserve the original historical analysis while explicitly applying the later owner decision: ICP-1 Option A direction Accepted; AUTH-01 Path A/Path B unselected; detailed GA-05 Open / blocking; Gate A/B Open. The recovery audit's result is unchanged: no standalone originals for CYR-DOC-0001/0002/0003/0025/0026/0072 were located in connected Library/repository sources, but they are not declared permanently lost. No compiler code was changed and no source frontend implementation was authorized. The compiler progress remains 1/10 (10%).
