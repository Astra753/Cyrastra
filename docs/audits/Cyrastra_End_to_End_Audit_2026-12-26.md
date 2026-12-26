# Cyrastra End-to-End Repository Audit

**Audit date:** 2026-12-26  
**Audited branch:** \`develop\`  
**Audited HEAD:** \`ed0b1ab6bbbe30e7fa4b5c99af54117ac8bbdae0\`  
**Repository:** https://github.com/Astra753/Cyrastra  
**Audit type:** repository-wide inventory, implementation/architecture consistency, source dependency review, documentation authority and navigation audit.

## 1. Executive summary

The repository is active and contains substantial specification and decision work, but the compiler implementation remains at Stage 0 (1/10, 10%). The project has a strong separation between bounded language decisions and implementation evidence. The main operational risks are documentation discoverability, stale status summaries, dependency reproducibility, and a small number of Stage 0 API/include boundaries.

The repository tree contained **498 tracked files**, of which **440 are under \`docs/\`**. Documentation is concentrated in 175 files directly under \`docs/\`, 224 under \`docs/specifications/\`, 31 under \`docs/decisions/\`, and 10 under \`docs/audits/\`. This is not a reason to delete history: multiple specification versions and audits preserve provenance. A navigational index and mandatory agent entry point are safer than a mass relocation that would break relative links.

### Verified branch state

- \`develop\` HEAD: \`ed0b1ab6bbbe30e7fa4b5c99af54117ac8bbdae0\`.
- \`main\` HEAD: \`ddad7ff7db119be788a178318b68848ce66c38fa\`.
- \`develop\` is 2,255 commits ahead of \`main\`, and 0 behind.
- \`main\` is protected; \`develop\` is currently not protected.
- The latest documentation workflow for the audited HEAD passed: run [51844760490](https://github.com/Astra753/Cyrastra/actions/runs/51844760490).
- The latest commit is documentation-only; a successful documentation workflow does not revalidate the C++ build.

## 2. Implementation truth

### Implemented

- C++20/CMake bootstrap project.
- Stage 0 support library and skeleton CLI.
- Source file/manager/span identities and source storage.
- Exact-byte name interning and table-qualified IDs.
- Generic AST node header/context, arena allocation, child graph traversal and structural verification.
- Frontend invocation/session ownership foundations.
- Structured diagnostics and session-level source-span validation.
- Unit-test coverage for the above infrastructure.
- LLVM 23.1.7 C++ link smoke and separate hand-authored LLVM IR → Windows AMD64 COFF fixture checks.

### Not implemented

- Cyrastra Lexer or Parser.
- Cyrastra source AST schema, symbol resolution or typed semantic frontend.
- Place/ownership proof producer implementation, independent validators, proof issuance or executable conformance.
- Cyrastra IR construction/lowering/verifier.
- Cyrastra-to-LLVM lowering.
- COFF object emission from Cyrastra source.
- Runtime, process entry point, executable linking, user-facing project build CLI, incremental compiler cache, self-hosting.

The LLVM/COFF fixtures do not change this status: they compile hand-authored LLVM IR and inspect toolchain output.

## 3. Language and architecture authority

The current bounded source-language authority is [CYR-SPEC-P1-01 v0.40.0](../specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.40.0.md). It is an owner-authorized bounded authority for ICP-1, not a recovered full historical language specification.

Accepted within ICP-1 include:

- ASCII-byte lexical profile, BOM/non-ASCII rejection, LF/CRLF acceptance, bare CR rejection, exact identifier/keyword behavior and bounded punctuation inventory.
- Concrete ordinary-function grammar, non-empty parameter/argument lists, explicit Int64 annotations, one return, parameter-reference/direct-call operands, and fail-fast parse boundary.
- Bounded signed Int64 type identity and logical by-value transfer semantics.
- D09 Place/Cleanup proof subjects and logical evidence schema v0.3.0.
- D11 logical type identity / module-local TypeId relationship for the bounded profile.
- D12 Windows x64 ABI-only route for the bounded scalar profile.
- GA-16 ICP-1 public diagnostic code, source-byte coordinate and cycle grouping rules.

Still open or not implemented:

- Gate A and Gate B closure.
- Concrete 0085/0086/0088 producer, fact, identity, dependency, VLU and lowering-preservation interfaces.
- D09 proof issuance, independent validators and executable conformance.
- D11 registry/mapping implementation and handle allocation/lifetime details.
- D12 backend ABI validation and the general ABI schema.
- GA-16 message catalogue, renderer, excerpts, display columns, UTF-16/LSP conversion, independent-error precedence and duplicate-event identity.
- Full-language grammar and semantics beyond ICP-1.

The current P1-01 conformance matrix has 380 unique scenarios, all Blocked. They remain design coverage, not passing tests.

## 4. Critical-path dependency graph

\`\`\`text
Accepted ICP-1 decisions and Gate A closure
  -> Lexer / Parser
  -> AST schema + declaration/name resolution
  -> Typed frontend and semantic fact producers
  -> Gate B evidence lifecycle / proof issuance / validators
  -> Frontend-to-IR lowering (0088)
  -> IR entities/types and verifier (0089/0094 + related contracts)
  -> CFG/effects/memory/optimization contracts
  -> LLVM lowering
  -> Windows x64 COFF object emission (P1-01)
  -> Runtime/process entry (P1-02)
  -> Linker/executable artifact (P1-03)
  -> CLI/manifest/build layout (P1-04)
  -> Incremental cache and reproducibility (P1-05/P1-10)
  -> Self-hosting
  -> Late-stage Cyrastra-first standalone IDE
\`\`\`

Do not require the entire full-language architecture before the bounded slice. Do not skip the exact contracts required by the selected slice. P0-01B original-source provenance verification is a parallel workstream, not a blanket prerequisite for the bounded vertical slice.

## 5. Stage 0 code and test review

The tracked production source surface is deliberately small. The C++ include graph is acyclic and separated into source management, names, AST, diagnostics, session, and driver layers. No third-party dependency is linked into \`cyrastra_support\` or the skeleton driver.

Reviewed API boundaries:

- SourceManager and NameTable reserve index zero as an invalid sentinel and issue context/table-qualified IDs.
- SourceFile preserves immutable source bytes and records LF-based line starts; accepted CRLF is indexed through its LF byte. User-facing columns are a separate contract.
- SourceSpan is a half-open byte range and does not prove source membership or file-range containment on its own.
- FrontendInvocation validates source membership and span bounds before AST header creation.
- CompilationSession validates diagnostic spans through its session facade.
- Low-level DiagnosticEngine span reporting does not validate source membership/range; callers must use the validated session boundary.
- AstContext is a generic acyclic graph substrate, permits shared children, rejects cycles, and is single-thread confined. It is not a language-specific AST verifier.
- Arena uses the standard C++ PMR monotonic resource and only accepts trivially destructible values. It is not a runtime allocator or Drop implementation.
- Mutable SourceManager, NameTable, DiagnosticEngine and CompilationSession are not internally synchronized; their thread-confinement policy should be made as explicit as AstContext before concurrent use.

### Findings

| ID | Severity | Finding | Action |
|---|---|---|---|
| AUD-001 | Medium | Dependency reproducibility is incomplete: zlib/zstd and vcpkg tool/baseline are runner-controlled | Recorded in dependency audit; keep adoption open until independent-runner proof and owner acceptance |
| AUD-002 | Medium | Manifest experiment compares two builds on one runner with a dynamically observed baseline | Do not describe it as cross-runner reproducibility |
| AUD-003 | Low | \`src/source/source_file.cpp\` uses \`std::distance\` without direct \`<iterator>\` include | Fixed in this audit |
| AUD-004 | Low | Low-level DiagnosticEngine span overload accepts unvalidated spans | Keep as trusted low-level API or add a source-aware boundary before broad use |
| AUD-005 | Low | Direct AstContext header creation validates span shape, not SourceManager membership/range | Production frontend must use FrontendInvocation boundary; add negative boundary tests if API changes |
| AUD-006 | Low | Thread-confinement contract is explicit only on AstContext | Document session/source/name/diagnostic concurrency policy before parallel frontend work |
| AUD-007 | Medium | README/Roadmap/Progress/History contain differing snapshot dates and stale summaries | Updated top-level entry points and current status references |
| AUD-008 | Medium | 175 documents sit directly under docs root; older index has only a historical snapshot | Added a current navigation index; retained paths to avoid breaking links |
| AUD-009 | Low | CI action refs use mutable tags such as \`actions/checkout@v4\` | Track immutable SHA pinning as a supply-chain hardening task |
| AUD-010 | Low | MSVC/SDK/CMake/vcpkg versions are recorded but not all enforced | Keep observed versions separate from approved toolchain pins |
| AUD-011 | Low | Documentation workflow checks local file links, not external links, anchors or semantic consistency | Extend checks in a separate controlled task |

## 6. Repository organization result

A mass directory migration was not performed. With 440 documentation files, 175 root-level docs, many versioned specifications, and relative links across the corpus, moving files without a generated link/provenance migration would be a high-risk cosmetic change.

The safe organization layer is now:

- Root \`AGENTS.md\`: mandatory universal AI-agent onboarding and operating contract.
- \`docs/INDEX.md\`: main documentation navigation and current normative entry points.
- \`docs/dependencies/\`: dependency/toolchain audit.
- \`docs/audits/\`: end-to-end repository audit.
- README links to the agent entry point and documentation index.
- Existing canonical filenames and historical version paths preserved.

This makes the corpus discoverable without rewriting historical references.

## 7. Roadmap corrections and next work

### Immediate

1. Keep \`develop\` as the work branch; keep \`main\` untouched.
2. Use ICP-1 v0.40.0 and current accepted decisions, not stale v0.12-era status notes.
3. Finish the remaining Gate A/B implementation contracts and executable evidence before starting the lexer/parser.
4. Keep P0-01B provenance verification running in parallel.
5. Resolve vcpkg manifest/baseline adoption with a pinned tool and independent-runner experiment.
6. Make thread-confinement and source-span validation boundaries explicit before parallel frontend work.

### Implementation order

1. Close required bounded source/type/call/diagnostic contracts.
2. Close concrete semantic producer and evidence hosting interfaces.
3. Implement Lexer/Parser and language-specific AST validation.
4. Implement name resolution and typed frontend.
5. Implement Place/Cleanup evidence production and independent validation.
6. Implement typed IR mapping, module-local type identity resolution, VLU and verifier.
7. Implement LLVM lowering and COFF object emission.
8. Implement runtime and executable linking as separate milestones.
9. Implement CLI/manifest/artifact layout and incremental cache.
10. Expand language and runtime features by dependency order.
11. Self-host.
12. Build the standalone Cyrastra-first IDE only after self-hosting and toolchain maturity.

## 8. Audit limits

This audit inventories the full tracked Git tree and reviews the Stage 0 build/dependency surface, all current Stage 0 production headers/sources and unit-test translation units, key workflows/scripts, current bounded language authority, Registry, Roadmap, Progress and History. It does not claim an independent Windows build was executed in this session, does not validate every historical specification line against unavailable originals, and does not constitute a vulnerability/license/legal audit or performance benchmark.

The GitHub documentation check passed on the audited HEAD. The latest documentation-only change does not establish a fresh C++ build. CI evidence must be interpreted according to the exact workflow and commit it tested.
