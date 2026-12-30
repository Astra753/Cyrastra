# Cyrastra — AI Agent Onboarding and Operating Contract

**Last verified:** 2026-12-30  
**Repository:** https://github.com/Astra753/Cyrastra  
**Working branch:** `develop`  
**Current audited source baseline commit:** `a5faedb20ccac230cac86ed2a2399b46b96b4331`  
**Canonical bounded source specification:** `docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.40.0.md`

This file is the mandatory entry point for any AI coding agent, autonomous agent, reviewer, or human contributor. Read it before changing code or documentation. It is an operational guide, not a substitute for normative specifications or accepted owner decisions.

## 1. Project identity

Cyrastra is a performance-first, general-purpose compiled programming language.

**Core principle:** Performance without compromise.

The intended language combines native performance, predictable semantics, static typing with inference where approved, ownership-oriented safety, controlled low-level capabilities, and practical interoperability. Do not claim performance or safety superiority over existing languages without measured, reproducible evidence.

The current implementation is an early C++ bootstrap substrate. Cyrastra source compilation is not implemented.

## 2. Branch and change policy

- Work on `develop` only.
- Never commit, push, merge, or rewrite `main` unless the project owner explicitly asks.
- `main` is protected. The current `develop` branch is not protected; do not change branch protection as part of ordinary engineering work.
- `develop` is substantially ahead of `main`; exact ahead/behind counts are volatile and must be re-checked before relying on them.
- Preserve commit history. Do not force-push or rewrite history.
- Make focused commits with descriptive messages.
- Do not mass-move documentation or rename canonical files without first mapping and updating all links, registry entries, provenance references, and history.
- Do not delete historical specification versions. They are evidence and traceability records.
- Before a substantive change, inspect the current branch head and relevant files; memory or a previous chat is not a substitute for repository state.

## 3. Source-of-truth hierarchy

When sources disagree, use this order:

1. Explicit accepted owner decisions, within their stated scope.
2. Current owner-authorized normative specification and its accepted clauses.
3. Current canonical decision/register documents and the Document Registry.
4. Current Roadmap and Compiler Progress dashboard for sequencing/status.
5. Current implementation and executable tests for what is actually implemented.
6. Audits and proposals for analysis only.
7. Project Memory, History, old snapshots, archives, examples, and prior chat summaries as contextual/historical evidence.

A newer filename or version number does not automatically make every statement normative. Check each document's status and scope. Preserve the distinction between **Documented**, **Proposed**, **Accepted**, **Implemented**, **Tested**, **Verified**, and **Open**.

Never promote a proposal to Accepted, or a test design to executable conformance, without evidence and the required owner authority.

## 4. Current compiler status

- Compiler milestone progress: **1 / 10 (10%)**.
- Stage 0 C++ bootstrap infrastructure is implemented and CI-verified.
- No Cyrastra lexer, parser, typed frontend, Cyrastra IR lowering, source-to-COFF object generation, runtime, executable linker pipeline, package/build CLI, or self-hosting compiler is implemented.
- Existing LLVM/COFF CI fixtures are hand-authored LLVM IR. They validate toolchain/object-format behavior, not compilation of Cyrastra source.
- The Stage 0 driver is intentionally a skeleton and must continue to say so until source compilation exists.

Do not inflate compiler progress because specifications, audits, matrices, or infrastructure tests were added.

## 5. Current P1-01 / ICP-1 language profile

The first compiler slice is deliberately bounded. Its accepted profile is not the complete Cyrastra language.

### Accepted lexical profile

See `docs/decisions/CYR-DEC-P1-01-LEX-001_ICP1_Lexical_Profile_v0.1.0.md`.

- ASCII bytes only: `0x00–0x7F`, subject to the explicit lexical inventory and control-character rules.
- Bytes `0x80–0xFF`, including UTF-8 BOM and all non-ASCII UTF-8, are rejected; input is not normalized or silently rewritten.
- LF and CRLF are accepted; bare CR is rejected.
- Canonical spans are half-open byte ranges `[begin,end)` into the original immutable source buffer.
- Horizontal tab is accepted whitespace; it counts as one source-byte column in the accepted ICP-1 diagnostic coordinate model.
- Identifiers: `[A-Za-z_][A-Za-z0-9_]*`.
- Identifier matching is exact and case-sensitive.
- Reserved words: `function`, `returns`, `return`, `Int64`.
- Accepted punctuation: `(`, `)`, `{`, `}`, `,`, `:`.
- No comments, semicolons, literals, operators, assignment, member/index syntax, generic delimiters, attributes, or visibility modifiers in ICP-1.
- The first unsupported byte produces one lexical diagnostic and stops lexing.

### Accepted bounded grammar and source subset

The concrete ICP-1 grammar is in §3.4 of the canonical specification. Its shape is ordinary non-generic functions with non-empty parameter and argument lists, explicit `Int64` annotations, one return statement, and a return operand that is either a parameter reference or a direct same-unit function call whose arguments are parameter references.

Important restrictions:

- One or more functions per source file.
- No empty parameter/argument lists or trailing commas.
- No locals, literals, operators, branching, loops, semicolons, imports, modules, cross-file resolution, FFI, closures, methods, async, traits, generics, or dynamic dispatch.
- No source entry point, runtime startup, executable linking, or runtime-dependent facilities in P1-01.
- Direct calls are statically resolved within the same source unit; forward references are supported subject to the accepted call/cycle rules.
- Parsing is fail-fast: no recovery, no partial AST publication, and no downstream semantic pass after parser failure.

A bounded example consistent with the accepted grammar is:

```cyrastra
function identity(value: Int64) returns Int64 {
    return value
}
```

Do not infer full-language syntax from this subset. In particular, exclusions from ICP-1 do not decide whether a feature will exist in the full language.

### Type and transfer model

- `Int64` is an exact signed 64-bit source type for ICP-1.
- No implicit conversions.
- Logical parameter, argument, and result transfer is by value under the accepted bounded transfer decisions.
- The exact `Int64` profile has no ownership payload and no user-defined Drop behavior.
- Do not infer that ownership, Place, Borrow, Move, or Drop are globally inapplicable to all future Cyrastra types.

## 6. Important accepted semantic/evidence boundaries

These are accepted within ICP-1 only; their implementation remains incomplete.

- **PlaceNonApplicability** and **OwnershipCleanupNonApplicability** are separate proof families with separate producer authority. Neither substitutes for the other.
- The accepted D09 proof subjects cover all admitted typed source-unit roles and all applicable parameter/value/reference/argument/call-result/return transfers, transitive callees, and the single normal source exit per function.
- The D09 logical evidence schema v0.3.0 is accepted. It does not define concrete hosting interfaces, publication/reclamation implementation, independent validator algorithms, or proof issuance. The two proof families have distinct accepted producer authorities and complete accepted proof subjects.
- The VLU/lowering reconciliation recognizes function-level VLU and immutable module context, atomic acceptance, proof lifetime, and per-fact Preserve/Recompute/Invalidate obligations. Concrete hosting interfaces remain open.
- **D11 type identity:** concrete `SourceTypeId` and `LogicalIRTypeId` schemas and the sole ICP-1 Int64 mapping entry are accepted. Keep both distinct from module-local IR `TypeId`; mapping/registry implementation and cross-layer conformance remain open.
- **D12 ABI:** the Windows x64 ABI-only route and positional Int64 classification are accepted for the bounded ICP-1 scalar profile. The LLVM backend classifier/lowering, COFF frame/unwind handling and caller/callee conformance remain open.
- **GA-16 diagnostics:** accepted stable ICP-1 public codes, additive compatibility, 1-based logical line and 1-based source-byte column, LF/CRLF line behavior, deterministic one-diagnostic-per-cyclic-SCC grouping, and fail-fast behavior. `SourceFile::location()` now implements the accepted logical-line/source-byte-column mapping. Message localization/catalogue, rendering/source excerpts, visual tab expansion, UTF-16/LSP conversion, independent-error precedence, and duplicate-event identity remain open.
- The latest recorded conformance matrix has 380 unique scenarios, all **Blocked**. They are not executable test results.

Gate A and Gate B remain **Open**. For 0086, SESSION-001/002/007/008/009 conceptual identity/input decisions are Accepted; SESSION-006 now has an ICP-1-only project/package graph non-applicability decision, while general workspace/project/package graph semantics and concrete dependency compatibility remain Open. For 0085, FRONT-005 and both FRONT-018 transaction obligations remain Proposed/Open. The 2026-12-30 [FRONT-005/018 closure audit](docs/audits/Cyrastra_FRONT005_FRONT018_Producer_Result_and_Transactional_Closure_Audit_2026-12-30.md) separates producer-result/publication-generation identity and adds independent pass-mutation failure/cancellation fixtures; it does not authorize implementation. For 0088, VLU-OD-01…10 architecture and the conservative OD-11 partial-output default are Accepted, while concrete hosting schemas/API, pinning/publication algorithm, lifetime/reclamation and preservation records remain open. D09 proof issuance/independent validators, D11/D12 implementation/conformance and GA-16 presentation subcontracts also remain blocking. See [the 2026-12-30 Gate A/B closure-readiness audit](docs/audits/Cyrastra_Gate_A_B_Closure_Readiness_Audit_2026-12-30.md). Do not begin Lexer/Parser implementation until the canonical implementation gates close.

## 7. Target and toolchain

First target:

- Triple: `x86_64-pc-windows-msvc`
- Object format: AMD64 COFF
- ABI family: Microsoft x64
- LLVM: 23.1.7
- Bootstrap implementation language: C++20
- Build system: CMake (minimum 3.25)
- CI runner currently declared: `windows-2025`
- Current workflow generator string: `Visual Studio 18 2026`

The exact MSVC toolset, Windows SDK servicing version, deployment baseline, linker choice, data-layout evidence, and full reproducibility policy are not all pinned/closed. Do not treat runner observations as approved toolchain pins. `lld-link` is a candidate; the linker decision remains open pending P1-03 evidence.

## 8. Dependency policy and current dependency graph

Keep the compiler small and performance-oriented. Do not add a dependency merely for convenience.

### Current direct dependencies

| Dependency | Role | Current control |
|---|---|---|
| C++ standard library | Compiler support/runtime substrate | C++20 requirement |
| CMake | Configure/build/test orchestration | Minimum 3.25; exact runner version observed, not pinned |
| LLVM | Future backend; current C++/COFF smoke tests | 23.1.7 official archive, SHA-256 and GitHub attestation checked |
| GoogleTest | Unit tests only | 1.15.2 archive and SHA-256 pinned by CMake FetchContent |
| zlib | LLVM exported CMake dependency | Installed from runner-provided vcpkg in classic mode |
| zstd | LLVM exported CMake dependency | Installed from runner-provided vcpkg in classic mode |
| MSVC / Windows SDK | Host compiler, linker and target SDK | Detected/recorded by CI, not fully pinned |
| GitHub Actions | CI execution | Workflows currently use `actions/checkout@v4`; action refs are tags, not immutable commit SHAs |

Current repository state has no root `vcpkg.json`, `vcpkg-configuration.json`, `CMakePresets.json`, or vcpkg lock/baseline file. Do not claim manifest-mode dependency pinning has been adopted.

The optional LLVM link-smoke target uses `find_package(ZLIB)`, `find_package(zstd CONFIG)`, and exact `find_package(LLVM 23.1.7)`. A compatibility imported target bridges LLVM's `zstd::libzstd_static` expectation to vcpkg's `zstd::libzstd`. LLVM is not linked into the main `cyrastra_support` library or the skeleton driver.

GoogleTest is fetched only when both `CYRASTRA_BUILD_TESTS` and CTest's `BUILD_TESTING` are enabled. The LLVM C++ link smoke is separately controlled by `CYRASTRA_ENABLE_LLVM_LINK_SMOKE` and is OFF by default in CMake.

The manifest-mode workflow is an experiment: it creates a temporary manifest under `.cyrastra/dev-build/`, takes its baseline from the runner's current vcpkg checkout, runs twice on the same runner, and compares package inventories. It does not yet establish cross-runner reproducibility or an approved pinned baseline. See `docs/Cyrastra_vcpkg_Manifest_Baseline_Adoption_Assessment_2026-12-24.md`.

Do not add LLVM to vcpkg: current policy proposal acquires LLVM separately from its official release archive and verifies it independently.

## 9. Current C++ bootstrap architecture

The current support substrate is small and intentionally separate from language implementation:

- `SourceManager` owns immutable `SourceFile` objects and manager-qualified `SourceId` values.
- `SourceSpan` is a half-open byte range; it does not itself validate membership/range against a source file.
- `SourceFile::line_index()` exposes a zero-based line index; `SourceFile::location()` exposes one-based logical line and source-byte column for offsets through EOF. LF/CRLF are indexed as logical line breaks and tabs count as one source byte. This does not expand display tabs or validate lexical input.
- Stage 0 CI run #139 (GitHub run `52705495471`) passed on source commit `a5faedb20ccac230cac86ed2a2399b46b96b4331`, including CMake configuration, compiler/unit/LLVM smoke build, CTest and driver smoke. This verifies bootstrap infrastructure only; no Cyrastra source compilation is implemented.
- `NameTable` interns exact byte sequences; it is not an identifier lexer or Unicode policy implementation.
- `AstContext` owns generic node headers and child edges in an arena. It validates IDs, graph edges and cycles, but it is not a Cyrastra AST schema or semantic verifier.
- `FrontendInvocation` owns a separate AST context and name table and validates source membership/range before registering headers.
- `CompilationSession` owns source storage, diagnostics and frontend invocations.
- `DiagnosticEngine` stores structured diagnostics; the low-level span overload does not validate source membership/range. The session facade does.
- `Arena` uses `std::pmr::monotonic_buffer_resource` and only accepts trivially destructible objects. It is compilation-lifetime metadata storage, not a Cyrastra runtime allocator or Drop implementation.
- The driver supports only help/version and explicitly reports that source compilation is not implemented.

Current source-level dependency chain:

```text
support/Arena, StrongId, version
source/SourceId -> SourceSpan -> SourceFile -> SourceManager
names/NameId -> NameTable
ast/AstNodeId -> AstNodeHeader -> AstContext -> Arena
compiler/FrontendInvocation -> AstContext + NameTable + SourceManager
compiler/CompilationSession -> FrontendInvocation + DiagnosticEngine + SourceManager
driver/main -> support/version
```

The current AST substrate is a generic acyclic graph: shared children are permitted; cycles are rejected. A future language-specific AST schema must separately define legal node kinds and parent/child constraints.

## 10. Build and artifact layout

User-facing build UX should resemble `g++`: keep the main compiler executable easy to find and avoid polluting the project root with intermediate files.

Current Stage 0 layout:

- Main executable: `build/cyrastra.exe` on Windows.
- CMake build tree, downloaded test dependencies, generated metadata: `.cyrastra/dev-build/`.
- Additional option-matrix build trees: `.cyrastra/test-options/`.
- CI-only COFF objects and extracted LLVM: runner temporary directory.
- `.gitignore` excludes `/build/`, `/.cyrastra/`, and common generated files.

Future compiler build contract is `cyrastra`, `cyrastra.toml`, `cyrastra.lock`, one primary executable in `build/`, and private internals/cache in `.cyrastra/`. Do not implement the full build CLI before its dependencies and artifact/target identity contracts are accepted.

## 11. Required engineering workflow

Before any non-trivial task:

1. Read this file, `docs/INDEX.md`, the current Roadmap, Compiler Progress, and the relevant canonical decisions/specifications.
2. Check the current `develop` head and working tree; verify that paths and versions still exist.
3. Trace the dependency graph in both directions: producers, consumers, invalidation, ABI/target inputs, tests, and docs.
4. Separate normative authority from proposals, audits, historical snapshots, and implementation observations.
5. Make the smallest safe change that resolves the demonstrated issue.
6. Add/update tests for code changes. Do not turn blocked design scenarios into passing tests without implementing the required contracts.
7. Run the narrowest relevant tests, then the full applicable CI/build checks where possible.
8. Update the Document Registry when adding or superseding canonical documents.
9. Update Roadmap and History for significant accepted decisions, milestones, architecture changes, or audit outcomes.
10. Update README and this file when project entry points, build instructions, or the current implementation boundary changes.

For architecture decisions, the agent may make reversible technical choices when evidence, performance, compatibility, and testability support them. Strategic or hard-to-reverse changes to language syntax, semantics, type/memory model, compatibility, or product scope require owner review.

## 12. Documentation navigation

- Main navigation: [docs/INDEX.md](docs/INDEX.md)
- Roadmap: [docs/RoadmapCyrastra.md](docs/RoadmapCyrastra.md)
- Project history: [docs/CyrastraHistory.md](docs/CyrastraHistory.md)
- Compiler progress: [docs/Cyrastra_Compiler_Progress.md](docs/Cyrastra_Compiler_Progress.md)
- Canonical document registry: [docs/Cyrastra_Document_Registry.md](docs/Cyrastra_Document_Registry.md)
- Project memory: [docs/Cyrastra_Project_Memory.md](docs/Cyrastra_Project_Memory.md)
- Current bounded source specification: [ICP-1 v0.40.0](docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.40.0.md)
- Current full repository audit: [2026-12-26 audit](docs/audits/Cyrastra_End_to_End_Audit_2026-12-26.md)
- Dependency audit: [2026-12-26 dependency audit](docs/dependencies/Cyrastra_Dependency_Audit_2026-12-26.md)

## 13. Long-term roadmap

The ordered plan is maintained in the Roadmap. At a high level:

1. Close the bounded ICP-1 implementation gates and remaining proof/identity/ABI hosting contracts.
2. Implement lexer/parser, AST, name resolution and typed frontend for the accepted subset.
3. Implement Cyrastra IR, verifier and source-to-IR lowering.
4. Implement LLVM lowering and Windows x64 COFF object emission.
5. Add minimal runtime/entry point and one-target executable linking in their separate milestones.
6. Deliver the user-facing build CLI, manifest/lockfile and clean artifact layout.
7. Implement sound incremental compilation, caching and reproducibility.
8. Expand the full language, ownership/generics/async/runtime/standard library/FFI and platform support through dependency-ordered specifications.
9. Reach self-hosting (Stage 0 → Stage 1 → Stage 2).
10. Only after self-hosting and a mature toolchain, build a standalone Cyrastra-first IDE written in Cyrastra, with an extensible ecosystem comparable in concept to VS Code.

The IDE is a late-stage product goal, not a near-term compiler milestone.

## 14. Non-negotiable accuracy rules

- Never say Cyrastra source compilation works until a source program is compiled, linked where required, and run in verified tests.
- Never equate LLVM IR fixtures with Cyrastra source fixtures.
- Never equate a document, accepted decision, or blocked test scenario with implementation.
- Never infer full-language behavior from ICP-1 restrictions.
- Never silently alter accepted syntax, semantics, ownership, type identity, ABI, or compatibility.
- Never claim dependency reproducibility from version strings alone; record tool, registry baseline, triplet, compiler, SDK, flags, and artifact provenance.
- Preserve the user's artifact-layout requirement: one primary visible output and private intermediate build state.


For FRONT-005/018 work, consult the [Frontend Fact Lifecycle Owner Resolution Packet v0.1.4](docs/specifications/Cyrastra_Gate_B_Frontend_Fact_Lifecycle_Owner_Resolution_Packet_v0.1.4.md) and the latest [Conformance Matrix v0.2.55](docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.55.md). Treat generic contract labels as non-normative and preserve accepted D09/VLU state/identity/closure/lifetime semantics. Do not invent a generic state enum or duplicate D09 evidence schema. Do not implement API, registry or transaction choices until owner approval and reconciliation with 0085/0086/0088. Keep ProducerResultId, SnapshotId, subject identity and PublicationGenerationId distinct; validate complete transitive frontend fact closure even though ICP-1 has no project/package dependency graph. FRONT-018 pass-local mutation isolation and atomic result publication are independent guarantees.

For first-profile frontend work, consult the [ICP-1 Semantic Fact Producer Applicability Audit](docs/audits/Cyrastra_ICP1_Semantic_Fact_Producer_Applicability_Audit_2026-12-30.md) before treating the historical broad producer matrix as an implementation checklist. ICP-1 does not require independent general CFG/Move/Borrow/NLL/Place-projection/Drop/overload/trait/module-graph producers. It still requires declaration/type/call facts, complete acyclic call-graph validation, compositional GA-13 summaries, the accepted D11 Int64 mapping, and both separate D09 non-applicability proof families. The audit is non-normative and does not approve pass IDs or APIs.
