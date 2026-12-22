# Cyrastra P1-01 Pre-Gate Engineering Scaffolding Readiness Audit — 2026-12-22

**Status:** Historical pre-implementation snapshot — superseded in repository-state observations by E0/E2 work on `develop`; Gate A/B and language decisions remain unapproved  
**Branch:** `develop`  
**Scope:** Repository and engineering work that can safely precede Gate A/Gate B closure  
**Reviewed:** README, CONTRIBUTING, .gitignore, CI workflows, repository root/tests layout, P1-01 Frontend Readiness Matrix, CYR-DOC-0084–0088, Frontend-to-IR Implementation Contract.

## 1. Executive conclusion

The repository is ready for **engineering-skeleton preparation**, but not yet for a conforming Cyrastra frontend or IR implementation.

The current repository root contains documentation, GitHub workflows, and tests. The inspected root has no `src/`, `include/`, root build-system manifest, compiler executable, or compiler implementation target. The `tests/` tree currently contains only `tests/toolchain/windows-coff/`, whose fixtures are hand-authored LLVM IR consumed by LLVM tools. This is toolchain/backend evidence, not compiler implementation.

A new compiler source tree should not be created around an assumed host language, build generator, public CLI, or concrete source grammar. The checked-in project material reviewed here does not settle the compiler implementation language or build-system choice. These are engineering decisions distinct from Gate A and Gate B.

The correct next move is to decide the implementation host/toolchain and establish a minimal build/test skeleton. In parallel, only narrowly scoped prototypes that do not freeze source semantics may be explored.

## 2. Repository state observed

| Area | Observed state | Consequence |
|---|---|---|
| Root source tree | No `src/` directory | No compiler implementation source is present at the inspected root |
| Public headers | No `include/` directory | No compiler API/header surface exists |
| Build system | No root CMake/Meson/Bazel/etc. manifest observed | Host language and build generator must be selected before adding build files |
| Compiler executable | None observed | No CLI behavior can be tested |
| Test tree | Only `tests/toolchain/windows-coff/` | No frontend/unit/integration test harness exists |
| Windows COFF workflow | Installs pinned LLVM and runs hand-authored IR fixtures | Validates selected LLVM/COFF mechanics only |
| Documentation CI | Validates local Markdown links | Does not validate compilation or language behavior |
| Ignore policy | Already ignores `build/`, `target/`, `dist/`, and `.cyrastra/` | Compatible with the desired simple user-facing build output and hidden internal state |
| Contribution policy | Requires review of specs/dependencies before major implementation | Supports gated, evidence-based implementation |

The repository's `.gitignore` already reserves `build/` for outputs and `.cyrastra/` for internal files. This is consistent with the previously stated g++-like build UX direction, but it does not itself define CLI or artifact behavior.

## 3. Readiness classification

### 3.1 Safe to implement after host-language/build-system selection

These components do not require a concrete Cyrastra grammar or source type semantics:

1. **Repository build skeleton:** root build configuration, compiler library target, executable target, test targets, formatting/static-analysis hooks, and reproducible dependency acquisition.
2. **Test harness foundation:** test discovery, fixture directory conventions, deterministic test reporting, CI invocation, and separation of unit, integration, and toolchain tests.
3. **Internal source byte storage prototype:** immutable byte buffer, opaque source-file handle, content revision/hash, and lifetime ownership. Do not expose a public source coordinate unit or decoded character API yet.
4. **Internal compilation/session identity prototype:** opaque in-process IDs and explicit session ownership. Do not promise persistent IDs, cross-process identity encoding, incremental cache reuse, or stable public API.
5. **Generic diagnostic transport prototype:** severity/category as provisional internal enums, source attachment as opaque span handle, related locations and notes. Do not freeze public diagnostic codes, wording, sort order, coordinate units, or recovery policy.
6. **Test evidence/report metadata:** compiler build identity, test/fixture identity, target/configuration labels, expected outcome class, and artifact references.

These are scaffolding, not language conformance. Each prototype must be marked internal/provisional until its owning contract is accepted.

### 3.2 Prototype-only work; must not become normative

- Lexer experiments against explicitly provisional token fixtures.
- Parser experiments against a provisional grammar branch/fixture set.
- Source coordinate experiments comparing byte offsets, Unicode scalar indices, and UTF-16 offsets.
- Diagnostic rendering experiments without stable code or ordering guarantees.
- Synthetic IR model/verifier experiments that do not publish a stable schema or opcode set.
- VLU object-shape experiments over synthetic semantic facts.
- Generated LLVM IR integration experiments feeding the existing COFF harness.

Every prototype must record its assumptions and must be replaceable without compatibility promises. A passing prototype test does not approve the syntax or semantics it exercised.

### 3.3 Blocked as conforming implementation

| Component | Why blocked |
|---|---|
| Production source decoder and public SourceSpan | Encoding, BOM/newline handling and coordinate unit remain open |
| Cyrastra lexer | Token/identifier/keyword/escape/comment rules and lexical diagnostics are not approved |
| Cyrastra parser | Seven required grammar productions remain incomplete/unverified |
| Declaration/name resolver | Forward references, duplicate policy, recursion, namespaces and name normalization remain owner decisions |
| Source Type registry/type checker | Exact source type inventory, identity/equality, aliases, representation and value semantics are open |
| Control-flow/effect validation | Normal return, divergence, exception, panic and cleanup behavior are not closed |
| Ownership/Place analysis omission | Cannot be skipped until the approved type/construct inventory proves non-applicability |
| VLU as trusted compiler boundary | It must consume approved semantic facts; synthetic prototype records cannot authorize lowering |
| Cyrastra IR producer/verifier | Gate B structure, type identity, operation/effect and verifier contracts remain Proposed |
| ABI classifier / Smart Passing | Project-specific type mapping, ABI profile, PPP-vs-ABI-only and result/return ownership remain open |
| LLVM lowering/source-to-COFF | Requires approved IR and ABI contracts; hand-authored IR tests are not a substitute |

## 4. Decisions needed before creating the real compiler skeleton

These are engineering setup decisions and should not be confused with Gate A/Gate B language decisions:

1. **Host implementation language:** choose the language used to implement the compiler frontend, IR and driver. LLVM backend selection does not by itself settle the host language.
2. **Build generator:** select one primary build system and define supported host environments. Avoid introducing competing build systems at the outset.
3. **LLVM integration mode:** decide whether the first implementation links LLVM libraries directly, invokes LLVM command-line tools, or uses a staged boundary. The existing CI proves command-line tool availability for fixtures, not a production integration choice.
4. **Dependency policy:** pin versions, acquisition source, integrity verification and offline/cache behavior.
5. **Test framework:** select the native unit-test framework and define how tests are separated by layer.
6. **Minimum host support:** choose the development/CI host matrix independently of the first emitted target (Windows x86-64 COFF).

Do not silently choose C++/CMake, a CLI grammar, or an LLVM API strategy merely because they are common choices.

## 5. Recommended minimal repository layout

This is a candidate layout only; names may change after the host/build decisions.

```text
Cyrastra/
├── .github/workflows/
├── docs/
├── include/                 # only if the selected language/build architecture uses public headers
├── src/
│   ├── driver/              # command-line entry and orchestration
│   ├── support/             # IDs, errors, byte buffers, utilities
│   ├── frontend/            # added only after Gate A
│   ├── ir/                  # added only after Gate B
│   └── backend/             # LLVM/COFF integration
├── tests/
│   ├── unit/
│   ├── frontend/            # after Gate A
│   ├── ir/                  # after Gate B
│   ├── integration/
│   └── toolchain/windows-coff/
├── build/                   # ignored; primary user-facing executable/artifacts
└── .cyrastra/               # ignored; internal state/cache/intermediates
```

The layout intentionally does not create speculative frontend or IR modules before their gates. `include/` is conditional on the selected host language and API architecture.

## 6. Proposed implementation milestones

### E0 — Engineering choices
- Approve host implementation language.
- Approve one build generator and compiler target structure.
- Approve LLVM integration strategy and dependency pinning.
- Select test framework and CI host baseline.
- Record choices in a concise ADR.

### E1 — Repository/build/test skeleton
- Build a trivial compiler executable and a reusable compiler library/module.
- Add a test runner with one passing support-layer test.
- Add formatting/static-analysis checks appropriate to the chosen language.
- Add CI for the host build and unit tests.
- Preserve current Windows COFF smoke workflow as a separate backend/toolchain test.
- Verify ignored output locations and clean checkout reproducibility.

### E2 — Semantics-neutral support prototypes
- Opaque source/session identifiers.
- Immutable source-byte buffer and revision identity.
- Provisional diagnostic transport.
- Fixture/test metadata and deterministic reports.
- No public source coordinate, grammar, type or diagnostic compatibility promise.

### E3 — Gate A and Gate B closure
- Close the owner decisions and evidence prerequisites listed in the canonical registers.
- Promote only explicitly approved contracts to Accepted.
- Define source and IR conformance fixtures from those decisions.

### E4 — First conforming vertical slice
- Implement approved source acquisition/decoding, lexer and parser.
- Implement resolution/type/effect checks and VLU.
- Implement logical IR construction and verifier.
- Implement ABI classification and Smart Passing according to owner decisions.
- Add compiler-generated LLVM IR → COFF tests.
- Keep P1-02 runtime/process startup and P1-03 executable linking separate.

## 7. Definition of Done for E1

E1 is complete only when:

- a clean checkout configures and builds using the selected documented command;
- the compiler driver target links and runs a version/help smoke test without claiming source compilation;
- unit tests run deterministically from the documented command;
- CI runs the same build and test commands on the selected host baseline;
- dependency versions and integrity are recorded;
- build products stay under ignored output directories;
- existing COFF smoke tests remain independently green;
- documentation accurately labels the executable as a driver/skeleton, not a working Cyrastra compiler.

## 8. Risks and controls

| Risk | Control |
|---|---|
| Scaffolding hardens into accidental language semantics | Keep provisional modules private and label fixtures non-normative |
| Host/build choice is made implicitly | Require a small ADR before adding root build files |
| Prototype parser becomes de facto grammar | Do not merge it into the conforming frontend target before Gate A |
| Source offsets become an accidental public API | Store opaque/raw offsets internally; defer coordinate conversion |
| Generic diagnostics become frozen too early | No public stable codes or exact rendering contract |
| IR prototype is mistaken for accepted IR | Synthetic-only tests and explicit Proposed status |
| Backend smoke test is overstated | Keep hand-authored LLVM fixtures separately labelled |
| Build UX leaks intermediates | Preserve `build/` and `.cyrastra/` separation; decide exact output contract separately |

## 9. Recommended next action

The next decision is **E0: host implementation language and build generator**. It is the only immediate prerequisite to creating a real repository build/test skeleton. Gate A and Gate B can continue in parallel; no production parser or IR implementation should start until their relevant contracts are approved.

If the owner does not want to choose the host/build stack yet, continue only with documentation and disposable support-layer experiments, not committed production compiler code.

## 10. Status and non-claims

- This audit does not approve a host language, build system, source grammar, source type, diagnostic API or IR schema.
- Gate A and Gate B remain Open.
- No compiler source, parser, type checker, VLU, Cyrastra IR producer/verifier, ABI classifier, Smart Passing validator or source-to-object pipeline is claimed to exist.
- Existing Windows COFF tests remain hand-authored LLVM IR → COFF toolchain tests.
- All intended repository changes from this audit are for `develop`; `main` remains untouched.

## 11. Changelog

- **2026-12-22:** Initial repository/pre-gate readiness audit. Confirmed absence of compiler source/build/test infrastructure at repository root; classified safe scaffolding, disposable prototypes and blocked conforming components; proposed E0–E4 milestones.


## 8. Superseding implementation evidence — 2026-12-22

Sections 2 and 4 describe the repository before the subsequent E0/E2 implementation. They must not be read as the current repository inventory. Since that snapshot, the project selected and implemented a C++20/CMake bootstrap skeleton, added `src/`, `include/`, compiler and test targets, and introduced SourceManager, manager-qualified SourceId, CompilationSession, FrontendInvocation, generic AstContext/NameTable infrastructure, and integration tests. Stage 0 CI #102 passed the configure/build/CTest/driver-smoke workflow. The current implementation state is summarized in `Cyrastra_P1_01_Frontend_Readiness_Matrix_2026-12-22.md` §13 and `Cyrastra_AST_Source_Ownership_Boundary_Audit_2026-12-22.md`.

This supersession is strictly about engineering scaffolding and repository state. It does not approve the Cyrastra source grammar, source type inventory, diagnostics authority, IR contract, ABI classifier or Smart Passing rules. Gate A and Gate B remain Open; Lexer and Parser remain blocked as conforming implementations.
