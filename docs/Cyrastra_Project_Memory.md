# Cyrastra — Project Memory and Working Context

**Purpose:** A compact, durable context file for project continuity across contributors and future work sessions.  
**Current source branch:** `develop`  
**Project stage:** Stage 0 C++20/CMake/LLVM bootstrap infrastructure is implemented and CI-verified on Windows x64. Stage 0 CI #116 and the later revalidation #118 passed 56/56 CTest cases, including LLVM C++ API link smoke and driver smoke checks. This is not Cyrastra source compilation: Lexer/Parser, semantic frontend, Cyrastra IR, source-to-COFF, Runtime and executable linking remain unimplemented.  
**Current bounded source authority:** CYR-SPEC-P1-01 v0.40.0 (ICP-1 only; Gate A/B remain open). Mandatory AI-agent entry point: [root AGENTS.md](../AGENTS.md). Current navigation: [docs/INDEX.md](INDEX.md).  
**Status:** Working project memory; it is not itself a normative language specification.

## 1. Project identity

- Project name: **Cyrastra**. Do not use the former working name Nexus.
- Cyrastra is a separate programming-language project. Do not mix it with the user's separate game project.
- Core direction: a general-purpose, performance-first programming language.
- Working tagline: **Performance without compromise.**
- Working principle: **A programmer should control the program, not fight the language.**
- The tagline and concise positioning statement are proposals until explicitly approved.

## 2. Why the project exists

Cyrastra aims to combine:

1. Efficient native execution.
2. Memory safety and explicit safety boundaries.
3. Readable, predictable syntax.
4. Low-level control when required.
5. Practical interoperability with existing libraries and platform APIs.

Do not claim that Cyrastra is faster, safer, or simpler than established languages until an implementation and reproducible evidence exist.

## 3. Core design direction

| Area | Current project direction | Important qualification |
|---|---|---|
| Typing | Static typing by default; inference where appropriate | Exact inference and conversion rules require formalization |
| Memory | Ownership/borrowing plus a planned hybrid managed-memory path | Interactions and safety contracts remain to be closed |
| Generics | Static generics with monomorphization | Coherence, specialization, and object-safety questions remain |
| Errors | Result/Option direction | Exact error and panic semantics require consistency audit |
| Compiler IR | Dedicated Cyrastra IR | Full IR specification/verifier not confirmed complete |
| Backend | LLVM as first backend | Backend interface should not make LLVM part of language semantics |
| Smart Passing | Accepted architecture: separate internal package, independently developed/tested and bundled with the compiler | Package code is not implemented; API, plan schema, strategy legality, pipeline, validator, compatibility and conformance remain Open |
| Concurrency | Task distinct from Thread; async task does not imply a new OS thread | Scheduler, cancellation, and FFI integration need formal contracts |
| Interoperability | FFI/ABI plus Cyrastra Bridge | Do not imply universal automatic library conversion |
| Syntax | Clean and readable; semicolons optional in documented direction | Canonical grammar is not yet closed |
| Build | `cyrastra`, `cyrastra.toml`, `cyrastra.lock`; incremental builds; clean output layout | Build system implementation not confirmed |
| GUI | GUI framework, `.cyui`, `.cystyle`, GUI Designer | Ecosystem direction, not a first compiler milestone |
| Self-hosting | Stage 0 → Stage 1 → Stage 2 bootstrap plan | Long-term goal, not implemented |

## 4. Distinctive mechanisms to preserve in discussions

### Smart Passing

- Semantic Passing defines language-level value, ownership, borrowing, and lifetime behavior.
- Physical Passing is selected by the compiler: registers, stack, indirect passing, temporary materialization, direct construction, and copy/move elision.
- Physical optimization must not change semantic guarantees.

**Accepted architecture decision (2026-12-19):** Smart Passing is an internal Cyrastra system package with its own codebase and API. It is developed and tested as a separate unit but shipped together with the compiler; end users do not install or manage it separately. The compiler remains the source of truth for language semantics and validates that the package's physical passing plan preserves the semantic contract.

**Accepted package architecture:** Smart Passing is a separate internal package with its own codebase/API, developed and tested independently but shipped with the compiler; users do not install or manage it separately. **Still Open:** concrete API schema, semantic inputs/outputs, pipeline placement, linking/loading model, compatibility/version policy, diagnostics, strategy legality, compiler validation, and conformance suite. No implementation is established.

### Hybrid Memory Management

The documented design vocabulary includes Owned, Reference, Mutable Reference, Shared, AtomicShared, Managed, and Pointer/Unsafe. Atomic reference counting does not make the referenced object thread-safe. Managed memory, cycles, async lifetimes, pinning, destruction, and FFI interactions require explicit rules.

### Cyrastra Bridge

The documented Bridge model names three mechanisms:

1. Native Binding.
2. Source Translation.
3. Compatibility Runtime.

Target languages listed in project material: C, C++, Python, Rust, Java, C#, JavaScript. Treat this as intended compatibility scope. It is not evidence that arbitrary foreign-language libraries can already be imported, translated, or run.

### Cyrastra IR

The project intends a dedicated intermediate representation between frontend semantics and code-generation backends. LLVM is the first planned backend, not the definition of the language itself.

### Task and Thread

Task is a logical unit of asynchronous work; Thread is an execution resource. An async task is not automatically a new operating-system thread.

## 5. Naming and developer workflow

- CLI: `cyrastra`
- Project manifest: `cyrastra.toml`
- Lockfile: `cyrastra.lock`
- Intermediate representation: **Cyrastra IR**
- Main executable output: `build/`
- Internal build artifacts: `.cyrastra/`
- Incremental compilation should be enabled by default.
- Ordinary builds should avoid exposing many intermediate artifacts.
- Full rebuild must remain available.

## 6. Interoperability boundaries

Keep these concepts distinct:

- **ABI:** binary calling and data-layout contract.
- **FFI:** language-level interface to foreign functions and data.
- **Native Binding:** explicit binding to an existing native interface.
- **Source Translation:** conversion of supported source constructs under defined constraints.
- **Compatibility Runtime:** runtime support needed by a selected foreign-language environment.
- **Plugin System:** extension/loading model; not synonymous with FFI or Bridge.

Do not describe Source Translation as a universal converter. Do not conflate compiler toolchain management with automatic translation of foreign-language libraries.

## 7. Repository and document authority

Repository: `https://github.com/Astra753/Cyrastra`

- `develop` is the current documentation source of truth.
- `main` is the protected stable branch.
- The canonical document registry currently has 106 unique entries.
- Canonical IDs are `CYR-DOC-0001` through `CYR-DOC-0106` (101 historical records + 3 archive-derived entries + 2 new editions).
- Legacy ID collisions identified in the registry: `58326`, `59382`, and `92741`. The ID `82741` is not a collision.
- Registry presence does not prove that the full original exists, that a design is accepted, or that a feature is implemented.
- The consolidated archive is a working snapshot; some source texts still require verification.
- Do not reconstruct missing WritingBlock originals as if they were recovered.

### Current documentation follow-up

- PR #1 is closed without merge; its useful registry-link change was integrated selectively. The current README links the registry and core project documents.
- P0-01B full-original source verification/provenance reconciliation remains open for the 106 Canonical IDs; the current disposition matrix is complete: 78 Unverified, 8 Partial / Missing, 17 Lost — Owner Declared originals, 3 Partial — archive text available. No status is promoted without evidence.
- The historical DOCX archive has a reported version mismatch (title v1.2, footer v1.1) and a stale count of 82 against 101 historical source records. The current Canonical Registry contains 106 records after five additional entries. Do not silently rewrite the original source file.
- The 2026-12-21 cross-document audit is a historical snapshot. The current repository-wide synthesis is `docs/Cyrastra_Full_Project_Audit_2026-12-22.md`.
- The complete 96-file documentation navigation index is `docs/Cyrastra_Project_Document_Index_2026-12-22.md`.

## 8. Required engineering workflow

Before starting any major architecture block:

1. Audit all relevant existing specifications and dependencies.
2. Identify contradictions, missing definitions, duplicated responsibilities, and terminology drift.
3. Build a prioritized task map with dependencies and measurable completion criteria.
4. Separate statuses: Documented, Proposed/Draft, Accepted, Implemented, Tested, Verified, Open.
5. Revise or draft specifications only when a specific unresolved contract requires it; audit dependencies and source provenance first.

Do not automatically start the next specification without the audit and task map. Maintain rough task checklists and explicit definitions of done.

### Current priority

Continue **P0-01B** as a parallel provenance workstream. It is not a blanket prerequisite for a bounded compiler vertical slice. The current planning artifacts are `Cyrastra_Bounded_Compiler_Vertical_Slice_Proposal.md`, `Cyrastra_First_Vertical_Slice_Reconciliation_Audit_2026-12-21.md`, `ADR_First_Compiler_Target_Windows_x86_64.md`, `Proposed_Windows_x86_64_Toolchain_Profile.md` and `Windows_x86_64_COFF_Conformance_Plan.md`; the P1-01 harness is in `tests/toolchain/windows-coff/` and its workflow is `.github/workflows/windows-coff-smoke.yml`. The reconciliation establishes that P1-01 ends at object emission; process entry/runtime belong to P1-02/P1-03; a scalar-only subset does not require a full borrow checker; arithmetic, branches and exact source fixtures remain blocked on accepted grammar/type/control-flow rules. The owner has selected Windows x86-64 as the first target; see `ADR_First_Compiler_Target_Windows_x86_64.md`. The platform/ABI family is accepted (`x86_64-pc-windows-msvc`, COFF, Microsoft x64 ABI). The initial language subset still needs owner approval. Toolchain proposal records the official LLVM 23.1.7 Windows x64 `clang+llvm` zstd archive candidate and SHA-256 `525654af41500b4ead89a02f1657d23fc1351ffb3950a936155fd19bf77c5322`, with matching signature/attestation assets; the CI workflow now verifies the archive hash and provenance before extraction. The P1-01 identity fixture, PowerShell object-inspection harness and Windows workflow have been committed; two consecutive CI runs #3 and #4 passed (LLVM 23.1.7, archive SHA-256 and provenance, AMD64 COFF assertions, ARM64 negative fixture). Evidence: https://github.com/Astra753/Cyrastra/actions/runs/50897575309 and https://github.com/Astra753/Cyrastra/actions/runs/50897826891. A five-argument direct-call fixture (`abi-calls.ll`) and relocation checks passed in CI run #6: https://github.com/Astra753/Cyrastra/actions/runs/50898138315. The explicit fifth-argument stack-offset assertion passed in run #8: https://github.com/Astra753/Cyrastra/actions/runs/50898344112. Caller 40-byte stack reservation/restoration, callee fifth-argument offset and RAX integer return passed in run #10: https://github.com/Astra753/Cyrastra/actions/runs/50898723221. The six-argument fixture (`abi-six-args.ll`) checks two stack-passed arguments, two outgoing slots, 56-byte caller frame and callee sixth-argument offset; it passed in run #14: https://github.com/Astra753/Cyrastra/actions/runs/50899100493. A new `external-symbol.ll` fixture and harness checks verify `IMAGE_SYM_UNDEFINED`, external storage class, and `IMAGE_REL_AMD64_REL32`; all passed in CI run #17: https://github.com/Astra753/Cyrastra/actions/runs/50899482038. The `global-data.ll` fixture now checks writable `.data`, read-only `.rdata`, zero-initialized writable `.bss`, five global/function symbols, section-level 8-byte alignment, `IMAGE_REL_AMD64_ADDR64` pointer-initializer relocation and code-to-data `IMAGE_REL_AMD64_REL32`; the extended harness passed in CI run #28: https://github.com/Astra753/Cyrastra/actions/runs/50901857786. This is object-level LLVM/COFF evidence only; it does not define Cyrastra source-level symbol mangling or visibility. The current `windows-2025` runner inventory has LLVM 20.1.8, MSVC 14.52.37029 and SDK 10.0.26100.0, so CI explicitly installs the LLVM pin. `lld-link` is the preliminary linker test candidate, with MSVC `link.exe` retained as reference; the linker decision remains Open until P1-03 tests. Exact SDK servicing pin, deployment baseline, exact data-layout evidence and CI image reproducibility remain Open.

For every registry entry, record:

- Canonical ID, source row, title, and legacy ID.
- Whether an independent original source exists.
- Exact source location and version/date.
- Completeness: full original, partial text, summary only, title/record only, or unavailable.
- Source verification status and unresolved notes.

After source checks for a selected subset, proceed with its bounded grammar/type/ownership/IR contract and conformance plan. Continue P0-01B in parallel; do not treat archive summaries as complete specifications.

## 9. Critical path (high level)

1. Canonical registry maintenance and P0-01B source verification (parallel provenance workstream).
2. Reconcile and approve the bounded source grammar/type profile; exact fixture syntax follows those decisions.
3. Frontend/name/type contracts for the selected subset; defer full ownership/borrow machinery unless the subset requires it.
4. Frontend-to-Cyrastra-IR contract, verifier and source provenance.
5. Windows x86-64 is the selected first target; evaluate the proposed LLVM 23.1.7 / MSVC 14.52 / Windows SDK 10.0.26100.9457 profile. The identity fixture passed twice (runs #3/#4); five-argument direct-call/relocation and stack-lowering checks passed (runs #6/#8); shadow-space/alignment and RAX return checks passed (run #10); six-argument/two-stack-argument checks passed (run #14). `lld-link` is the first P1-03 linker candidate to test against MSVC `link.exe`; select the linker/SDK/runtime only after conformance evidence. Approve exact pins and deployment baseline only after evidence.
6. LLVM COFF object emission and Windows x86-64 ABI conformance tests (P1-01).
7. Minimal Runtime/process entry and one-target executable linking (P1-02/P1-03).
8. CLI, manifest, lockfile and g++-style artifact UX; then sound incremental build/cache.
9. Expand ownership, traits/generics, concurrency, async, standard library, FFI/Bridge, GUI, platform support and tooling as their dependencies are accepted.
10. Self-hosting Stage 1 and Stage 2.

This is a dependency-oriented outline, not a claim that earlier items are implemented. The full P0-01B source-verification effort is not a blanket prerequisite for the bounded compiler slice; apply Roadmap §7.3. See the reconciliation audit for the distinction between compile-to-object and executable milestones.

## 10. Self-hosting plan

- **Stage 0:** initial compiler implemented in an external implementation language.
- **Stage 1:** compiler implementation written in Cyrastra and built by Stage 0.
- **Stage 2:** Cyrastra compiler rebuilds itself, with defined bootstrap reproducibility checks.

Self-hosting is a long-term milestone. Bootstrap trust, compiler equivalence, and reproducibility policies remain open.

## 11. Current audit checkpoint

The repository-wide cross-document audit pass was completed on 2026-12-21. See `docs/Cyrastra_End_to_End_Project_Audit_2026-12-21.md` and the current `docs/RoadmapCyrastra.md`. This closes the audit pass over the available Git repository corpus only; it does not close P0-01B, owner decisions, implementation, executable conformance, or release readiness.

## 12. Working rules for future sessions

- Continue from `develop` unless the project owner specifies another branch.
- Inspect current repository state before editing.
- Never assume an open PR is merged.
- Never claim a file or feature was updated unless the operation succeeded and was verified.
- Keep technical claims tied to source documents or implementation evidence.
- Mark proposals as proposals; do not silently convert them into accepted decisions.
- Keep Cyrastra separate from unrelated user projects.


P1-01 follow-up (2026-12-22): extended COFF global-data checks now cover zero-initialized `.bss` in addition to `.data`/`.rdata`, five global/function symbols, `ADDR64` pointer initialization and code-to-data `REL32`. CI run #28 passed the fixture/harness commit and run #30 passed the subsequent conformance-plan commit: https://github.com/Astra753/Cyrastra/actions/runs/50901857786 and https://github.com/Astra753/Cyrastra/actions/runs/50902151130. Docs CI run #110 passed the conformance-plan/profile/roadmap/memory update: https://github.com/Astra753/Cyrastra/actions/runs/50902183377. A new Draft / Proposed engineering note, `Cyrastra_IR_to_LLVM_Lowering_Boundary_Proposal_2026-12-22.md`, records a bounded lowering pipeline and explicitly separates LLVM/COFF smoke evidence from Cyrastra compiler implementation. Its language and IR contracts remain unapproved.

## First IR slice reconciliation — 2026-12-22

The six relevant Draft / Proposed contracts (CYR-DOC-0084, 0088, 0089, 0094, 0095 and 0096) were reconciled against the proposed first P1-01 function/parameter/direct-call/return slice. No direct contradiction was identified in the available material, but the result is provisional, not a proof of semantic completeness. The new audit is `docs/Cyrastra_First_IR_Slice_Specification_Reconciliation_2026-12-22.md`.

**Implementation gate order:** (A) confirm authoritative source grammar and exact type/function subset; (B) approve the minimal IR schema, scalar mapping, parameter/return representation, direct-call shape and verifier boundary; (C) define selected-subset lowering and target ABI contracts; (D) implement frontend, IR verifier, LLVM lowering and source-to-object tests. Do not invent syntax, scalar types, opcodes, serialization or ABI rules to get code started.

No compiler source tree, Cyrastra IR verifier, frontend-to-IR lowering, IR-to-LLVM lowering, or source-to-object pipeline has been added by this reconciliation. Existing hand-authored LLVM IR → Windows AMD64 COFF tests remain separate backend conformance evidence only. All six reviewed specifications remain Draft / Proposed; no owner decision was promoted.

## Gate A source-subset decision proposal — 2026-12-22

Created `docs/Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md`, a Draft / Proposed owner-decision register (GA-01…GA-16) for the first P1-01 source subset. The candidate semantic profile is one source file, ordinary non-generic functions with explicit parameter/result types, statically resolved direct calls, exact argument/result type agreement, and straight-line returns of an existing parameter or direct-call result. It excludes local declarations, operators, branches, generics, overloads, external linkage and process entry/runtime concerns.

The scalar type inventory is deliberately left Open: archive references to Int/Int64 are not accepted source semantics and do not establish ABI mapping. Exact grammar remains blocked because CYR-DOC-0002/0003/0025/0026/0072 are Unverified; CYR-DOC-0084 v0.2 does not define grammar or source type/name/control-flow rules. The proposal does not authorize parser implementation or change any language decision to Accepted.

## Gate A evidence findings — 2026-12-22

Added `docs/Cyrastra_Gate_A_Source_Grammar_Type_Evidence_Sheet_2026-12-22.md` and linked it from the Gate A owner-decision proposal. Archive §27 is Draft / Proposed and lacks complete ordinary function declaration, parameter-list and direct-call productions; §30 is Draft / Proposed and does not settle source type identity/alias policy or target ABI mapping. GA-05 (scalar inventory) remains Open. GA-07 (whole-file declaration collection and forward calls) is a proposed semantic rule with no source evidence and needs explicit owner approval. Do not write source fixtures or implement parser syntax from guesses.

## Gate A owner-decision worksheet — 2026-12-22

Added `docs/Cyrastra_Gate_A_Source_Subset_Owner_Decision_Worksheet_2026-12-22.md`. This is a Draft / Proposed decision worksheet, not an accepted language subset. It records nine owner-decision areas and recommends a narrow P1-01 compile-to-object profile. It explicitly preserves the Unverified status of historical source records 0002, 0003, 0025, 0026 and 0072, and prevents archive summaries from being treated as complete grammar/type authorities. Exact source syntax and scalar type inventory remain unresolved. No parser or compiler implementation was added.

### Gate A document authority clarification — 2026-12-22

The canonical Gate A decision register is `docs/Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md` (GA-01…GA-16). `docs/Cyrastra_Gate_A_Source_Grammar_Type_Evidence_Sheet_2026-12-22.md` is the evidence inventory. The Gate A worksheet has been reframed as a review checklist mapped to those canonical documents, avoiding competing decision registers. Gate A remains Open; grammar productions and exact scalar type inventory remain unresolved. No parser/compiler implementation was added.

### Gate A archive evidence refinement — 2026-12-22

The Gate A worksheet was extended after reviewing `Cyrastra_Final_Documents.md` §§27, 30 and 36. These contain useful Draft / Proposed grammar and type-resolution material (GRR-001…010, TSR-001…014) and a frontend stage responsibility table. They do not replace the unverified original source records or constitute Accepted decisions. In particular, the available grammar fragments do not fully define ordinary function declarations, parameter lists, or direct-call expressions. The `Int = Int64` proposal remains a candidate, not an approved source type. The updated worksheet records this evidence and the remaining blockers. No compiler implementation was added.

## P1-01 frontend stage applicability — 2026-12-22

Added `docs/Cyrastra_P1_01_Frontend_Stage_Applicability_Proposal_2026-12-22.md`. It reconciles the proposed bounded subset with master archive §36.2 and CYR-DOC-0084/0088 v0.2. Lexer, parser, name resolution, type checking, minimal control-flow validation, frontend normalization, IR lowering and verification remain required responsibilities. Trait/overload selection is conditional on excluding those features; ownership and Smart Passing cannot be omitted until source type semantics and ABI dependencies prove the admitted subset needs no such work. Responsibilities need not be separate passes. This is a Draft / Proposed engineering note; no compiler implementation was added.

## Gate B minimal IR contract proposal — 2026-12-22

Added `docs/Cyrastra_Gate_B_Minimal_IR_Contract_Proposal_2026-12-22.md`. This Draft / Proposed document defines abstract minimum IR entities and verifier obligations for the candidate function/parameter/direct-call/return slice. It explicitly avoids approving opcode names, serialized schema, scalar type inventory, source-to-IR mapping, effect lattice, or physical ABI layout. Gate B remains Open and depends on Gate A approval and closure of specified IR, type and ABI decisions. No Cyrastra IR implementation, verifier, frontend or source-to-object pipeline was added; hand-authored LLVM IR → COFF tests remain backend-only evidence.

## Gate B CFG / Place / Smart Passing reconciliation — 2026-12-22

Added `docs/Cyrastra_Gate_B_CFG_Place_Smart_Passing_Reconciliation_2026-12-22.md`. Reviewed CYR-DOC-0091 v0.2, 0083 v0.2 and 0074 v0.2 against the Gate B minimal IR proposal. Key constraints: parameter SSA values and source Place identities are distinct; one-block IR is only a restricted CFG profile; same-block SSA ordering remains required; source divergence/exception/cleanup cannot be excluded from shape alone; ownership/Drop omission requires proof from Gate A's exact type/construct inventory; ABI classification is required for physical calls while explicit Smart Passing PPP applicability remains Open. Gate A/Gate B and all reviewed specs remain Draft/Proposed/Open; no implementation claim is added.


## Gate B closure dependency register — 2026-12-22

Added `docs/Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md`. It consolidates the Open decision IDs from CYR-DOC-0089/0094/0095/0091/0083/0074 into a bounded Gate B dependency map. Hard prerequisites include Gate A approval, Type identity and exact admitted primitive types, logical function signatures, SSA/terminator/call/effect contracts, applicable Place/ownership proof, ABI classification and verifier conformance. Full CFG dominance/block arguments, constants, aggregates, indirect calls, FFI, async and persisted textual IR can be deferred only while excluded from the admitted subset. The one-block shape does not erase divergence/cleanup semantics; SSA identity does not replace Place identity. Explicit Smart Passing PPP remains conditional, while physical ABI classification is required for calls. All decisions remain Open; no compiler implementation was added.


## Gate B structural IR proposal — 2026-12-22

Added `docs/Cyrastra_Gate_B_Minimal_Structural_IR_Contract_Proposal_2026-12-22.md`. This is a Draft/Proposed bounded profile for IR-001/002/004/005/009: Module → Function → one Region → one Block; parameter and direct-call-result SSA definitions; same-block use ordering; direct calls as the only required non-terminator operation; normal return only if Gate A proves divergence/exception/cleanup behavior excluded; and separate structural, type, semantic-preservation and target/ABI verifier outcomes. No source type, opcode spelling, serialization, effect lattice or physical ABI layout is settled. Gate A and Gate B remain Open; no compiler implementation was added.


### Gate A closure readiness review — 2026-12-22

Added `docs/Cyrastra_Gate_A_Closure_Dependency_Evidence_Readiness_Review_2026-12-22.md`. This review preserves the canonical GA-01…GA-16 register and evidence sheet, distinguishes owner-controlled restrictions from evidence-blocked semantics and the GA-05 type/ABI blocker, and groups coupled decisions. It records two legitimate routes for missing source authority: recover and verify the historical records, or create a new explicitly approved bounded source contract. No owner decision was made; Gate A and Gate B remain Open. Parser/type-checker implementation is still blocked by missing approved grammar and source type semantics.


### P1-01 bounded source contract proposal — 2026-12-22

Added `docs/Cyrastra_P1_01_Bounded_Source_Language_Contract_Proposal_2026-12-22.md`. The proposal specifies the intended semantic subset independently from unresolved concrete syntax, lists archive-derived candidate vocabulary without freezing it, and identifies the source type/ABI evidence required by GA-05. It remains Draft / Proposed and non-normative; no source syntax, scalar type or owner decision is accepted, and no implementation status changes. Gate A and Gate B remain Open.


### Concrete syntax evidence refinement — 2026-12-22

The surviving archive's §24.2 contains `function identity<T>(value: T) returns T { return value }` and related generic declaration examples. This partially supports the proposed spelling of function introducer, parameter annotations, result clause and body/return form, but remains Draft / Proposed evidence and does not prove a complete non-generic production. No direct-call grammar/example was found in the reviewed material; call syntax such as `callee(argument)` remains an owner decision. Seven required grammar productions remain unclosed, and no parser implementation is authorized. Gate A remains Open.


### Direct-call grammar reconciliation — 2026-12-22

Reviewed the surviving archive and frontend/lowering contracts for direct-call evidence. No suitable ordinary call example or complete call production was found. The bounded source contract now compares candidate call forms and records a narrow candidate grammar plus unresolved owner choices for callee form, arguments, exact typing, resolution, declaration order, recursion, evaluation order and effects. `callee(args)` remains a candidate only. Gate A remains Open; no parser implementation or source syntax has been approved.


### Declaration collection and name-resolution update — 2026-12-22

Reviewed archive §36.2, Module System summary §44, and CYR-DOC-0084 §8. The general requirement to resolve names to stable declaration identities is supported, but forward references, recursion, duplicate declarations and parameter scopes remain unverified. Gate A GA-07 proposes whole-file declaration collection/forward calls (Open); GA-08 proposes deferring direct/mutual recursion. Forward calls plus recursion exclusion require call-graph cycle detection for direct, mutual and longer cycles. The bounded source contract §17 records alternatives and candidate phase order. All remain proposals; Gate A is Open and no parser implementation is authorized.


### P1-01 frontend diagnostics update — 2026-12-22

Created `docs/Cyrastra_P1_01_Frontend_Diagnostics_Contract_Proposal_2026-12-22.md` as Draft / Proposed. It proposes diagnostic fields/categories, source-span conventions, pass gating, cascade control, deterministic ordering, parser recovery constraints and conformance tests. CYR-DOC-0084 leaves coordinate units open and delegates severity/code taxonomy/localization/rendering to CYR-DOC-0008. The standalone CYR-DOC-0008 source was not found in `docs/specifications`; reconcile the full authority before adopting this proposal. GA-16 remains unclosed; no parser implementation or diagnostic code taxonomy has been approved.


### CYR-DOC-0008 source recovery — 2026-12-22

The full standalone Diagnostics & Error Handling Specification v0.2 was not recovered from the inspected develop tree or available Library search. The master archive lists the title and legacy numeric ID 68421 but contains only registry metadata and scattered cross-cutting notes; it explicitly warns that summaries do not replace missing original WritingBlock texts. The archive's §27.4 and CSI-GAP-005 / CSI-006 do not establish the full diagnostic contract. Do not invent diagnostic codes, severity taxonomy, localization/rendering or error policy. Recover the original source or create a new versioned authority with explicit owner approval. CYR-DOC-0008 remains Needs Source Verification; GA-16 remains Open.


### P1-01 Frontend Readiness Matrix — 2026-12-22

Created `docs/Cyrastra_P1_01_Frontend_Readiness_Matrix_2026-12-22.md`. It consolidates frontend/backend-boundary stage readiness and per-stage implementation entry criteria. Main blockers remain Gate A source grammar/type/call/control-flow decisions, missing full CYR-DOC-0008 diagnostic authority, and Gate B IR/type/effect/ABI/verifier closure. No compiler stages are implemented. Existing Windows COFF CI still tests hand-authored LLVM IR fixtures only. Non-normative scaffolding may proceed only if clearly labelled as prototype work and not claimed as Cyrastra conformance.

### Gate A owner decision consolidation — 2026-12-22

Created `docs/Cyrastra_Gate_A_Owner_Decision_Consolidation_Packet_2026-12-22.md` as a review aid, not a second register. Canonical GA-01…GA-16 remains in `Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md`. Recommended project-policy approvals are separated from contract-dependent decisions; GA-05 remains a hard source-type/ABI blocker. Coupled call/lookup/recursion/symbol decisions and body/return decisions must be reviewed together. No owner decision was recorded or status changed. Gate A and Gate B remain Open.


### GA-05 scalar type investigation — 2026-12-22

Created `docs/Cyrastra_GA05_Source_Scalar_Type_and_Windows_ABI_Investigation_2026-12-22.md`. Archive §3 lists Int64 and describes Int = Int64; §30.2 proposes fixed-width ranges and aliases, but both are overview/Draft material. CYR-DOC-0025 remains Unverified. Int64 is the strongest single-type candidate for owner review only; no source type is approved. Keep source type identity, Cyrastra IR type, layout, and Windows x64 ABI classification separate. Existing hand-authored LLVM IR → COFF fixtures do not establish source mapping or compiler ABI implementation. GA-05 remains Open.


### GA-05 type/ABI dependency refinement — 2026-12-22

Reviewed current repository editions CYR-DOC-0094/0095/0074 v0.2. They separate source type meaning (CYR-DOC-0025), source-to-IR mapping (CYR-DOC-0088), IR Type identity/layout (CYR-DOC-0094), target ABI classification (CYR-DOC-0095), and Smart Passing validation (CYR-DOC-0074). Original v0.1 editions of 0094/0095 are Lost — Owner Declared; v0.2 are new editions, not reconstructions. Relevant TYPE-003/005/006, ABI-001/002/003/004/005/007/008/010/015/016 and SP-008/010/013/014/020/021 remain Open. `Int64` is a candidate for owner review only; no type or source-to-IR mapping is approved. GA-05 remains Open.


### GA-05 bounded Int64 source contract proposal — 2026-12-22

Created `docs/Cyrastra_GA05_Bounded_Int64_Source_Type_Contract_Proposal_2026-12-22.md`. It is a decision-ready owner proposal, not an approval: one canonical signed fixed-width `Int64` for P1-01; no aliases; explicit parameter/result use only; exact type identity; forwarding-only expressions; no literals/operators/conversions/locals/pointers/aggregates. The plain-scalar/no-Drop/no-reference category is an explicit owner decision and must not be inferred. The proposal separates source identity, Cyrastra IR Type ID, LLVM `i64`, and Windows ABI classification, and maps the Gate B dependencies. GA-05, Gate A and Gate B remain Open.


### Conditional Gate B Int64 IR type profile — 2026-12-22

Created `Cyrastra_Gate_B_Int64_IR_Type_Profile_Proposal_2026-12-22.md`. It is conditional on Gate A approval and proposes one logical signed 64-bit IR primitive, exact bounded-profile equality, explicit source-to-IR mapping, function signature/call/return verifier obligations and tests. Source identity, IR Type ID, LLVM `i64`, and ABI classification remain distinct. It does not settle Type ID schema, opcodes, layout, LLVM attributes or ABI lowering. Gate B remains Open.


### Windows x64 Int64 ABI profile proposal — 2026-12-22

Created `Cyrastra_Gate_B_Windows_x64_Int64_ABI_Profile_Proposal_2026-12-22.md`. It proposes a versioned, bounded Windows x64 ABI profile for the candidate signed Int64-only P1-01 slice: positional integer registers RCX/RDX/R8/R9, stack arguments beyond position four, 32-byte shadow/home area, 16-byte stack alignment outside prolog/epilog regions subject to platform exceptions, RAX scalar return up to 64 bits, and relevant GPR volatile/nonvolatile sets. This remains a proposal and is separate from target-independent logical IR type identity. The document compares PPP-every-call, ABI-only trivial path, and uniform Smart Passing identity-plan options; none is approved. Gate A/B and ABI/SP decisions remain Open.


### Minimal Smart Passing Int64 contract proposal — 2026-12-22

Created `Cyrastra_Gate_B_Smart_Passing_Minimal_Int64_Contract_Proposal_2026-12-22.md`. Conditional proposal for a `DirectValueIdentity` plan at the bounded direct-call argument boundary. Requires explicit approval of plain by-value/no-Drop/no-reference Int64 semantics and authoritative operation/snapshot evidence. Smart Passing proposes semantic-to-carrier identity only; the ABI classifier independently chooses physical registers/stack; compiler validator owns acceptance. Unknown/stale evidence fails closed. No ABI-only fallback is authorized. Result/return scope remains open under SP-031. PPP schema/API/validator are not implemented; Gate A/B remain Open.


### Сквозной аудит Int64 Source / IR / ABI / Smart Passing — 2026-12-22

Создан `Cyrastra_P1_01_Int64_Source_IR_ABI_Smart_Passing_Cross_Contract_Audit_2026-12-22.md`. Прямых противоречий между четырьмя bounded proposals не найдено, но цепочка не закрыта. Семь открытых пунктов: (1) GA-05 должен явно решить by-value parameter/result semantics и наблюдаемость address/object identity; (2) требуется preservation proof для signed mathematical Int64 → LLVM `i64`; (3) нужен compiler-owned Place/ownership/Drop non-applicability proof; (4) SP-031 должен определить call-result/return boundary, если PPP остаётся argument-only; (5) owner должен выбрать mandatory PPP или формально ограниченный ABI-only path; (6) source/IR должны определить call effects, divergence, exceptions и cleanup для one-block slice; (7) ABI profile identity должна быть отделена от LLVM/toolchain/data-layout fingerprints. Gate A/B остаются Open, implementation не начата.


### Frontend-to-IR implementation boundary proposal — 2026-12-22

Created `Cyrastra_P1_01_Frontend_to_IR_Implementation_Contract_Proposal_2026-12-22.md`. Candidate first-slice architecture: keep Typed AST as the source-oriented semantic authority and expose a read-only, compilation-snapshot-bound Validated Lowering Unit (VLU) view over one function and authoritative dependencies; do not require a separate materialized/serialized Frontend IR until justified. VLU must carry resolved Symbol identities, total type results, source provenance, explicit call effects/termination, required Place/ownership facts or authoritative profile-scoped non-applicability evidence, and freshness dependencies. Lowering maps only approved source Types to logical IR Types, emits the bounded function/parameter/direct-call/result/return structure, and rejects unknown/stale facts. TAST-010/TAST-017/LOWER-001 remain Open; Gate A/B remain Open; no implementation status changes.


### P1-01 Pre-Gate engineering scaffolding readiness — 2026-12-22

Создан `Cyrastra_P1_01_PreGate_Engineering_Scaffolding_Readiness_Audit_2026-12-22.md`. Свежая проверка repository root: отсутствуют `src/`, `include/`, root build manifest, compiler executable и frontend/unit test harness; текущие tests ограничены hand-authored LLVM IR → Windows AMD64 COFF fixtures. Docs CI проверяет Markdown links.

Следующий шаг E0 — явное решение host implementation language, build generator, LLVM integration mode и test framework; проверенные project docs пока не фиксируют эти инженерные choices. После E0 можно создать build/test skeleton и CI (E1). До Gate A/B допускаются только provisional semantics-neutral prototypes: immutable raw-byte source buffer с opaque identity/revision, in-process session IDs, provisional diagnostic transport, fixture metadata. Lexer/parser, public source coordinates, semantic resolver/type checker, trusted VLU, Cyrastra IR builder/verifier, ABI/Smart Passing и source-to-COFF остаются blocked as conforming implementation. Gate A/B Open; implementation status не повышен.


### Stage 0 implementation language / build stack — 2026-12-22

Создан `ADR_Stage_0_Implementation_Language_and_Build_System_Proposal_2026-12-22.md`. Рекомендация для owner review: C++20 + CMake + LLVM C++ API behind a narrow backend adapter + CTest/GoogleTest. C++20 выбран как наименее сложный путь интеграции с LLVM C++ APIs и текущим Windows/MSVC x64 target/toolchain; Rust остаётся реальной альтернативой, но требует отдельной LLVM binding/FFI compatibility boundary; C API уже по охвату. Это recommendation only: SH-001/SH-004/SH-005 остаются Open, решение владельца не получено. Windows x86-64 COFF — emitted target; host platform отдельна. C++17/CMake/nlohmann_json эксперимент, упомянутый в другом project branch, не переносится автоматически в Cyrastra. Не создавать root CMake/source tree до явного approval.


### Stage 0 stack — owner-approved — 2026-12-22

Owner explicitly approved C++20, CMake, LLVM C++ API behind a narrow backend adapter, CTest + GoogleTest, and Windows x86-64 as the first verified host CI baseline. E1 build/test skeleton is authorized. SH-001 and SH-004 Accepted; SH-005 partially accepted only for initial CI baseline; SH-011 trust root remains Open. This does not close Gate A/B or approve source grammar, source types, IR schema, ABI/Smart Passing, runtime, or executable linking.


## 14. Stage 0 implementation status — 2026-12-22

Owner-approved Stage 0 stack: C++20, CMake, LLVM C++ API behind a narrow adapter, CTest + GoogleTest, first verified host CI baseline Windows x86-64. E1 skeleton now exists on `develop`: root `CMakeLists.txt`, `src/driver/main.cpp`, `src/support/version.cpp`, public version header, initial GoogleTest cases, and LLVM C++ API link/IR-verifier smoke source. The driver supports only `--help` and `--version` and explicitly says source compilation is not implemented. Build output is intended in `build/`; CMake intermediates in `.cyrastra/dev-build/`. CI has verified LLVM 23.1.7 archive SHA-256 and provenance and installed zlib/zstd, but the latest configure attempt failed because LLVM's exported LLVMSupport target expected `zstd::libzstd_static`; a compatibility imported-target bridge was added and requires another CI run. Until a run passes, do not claim that the C++ build, LLVM link, unit tests, or driver smoke test have passed.

## 15. E2 initial implementation snapshot — 2026-12-22

Implemented code on `develop`:
- `SourceId`: nonzero 32-bit identity with zero reserved as invalid.
- `SourceSpan`: half-open byte range `[begin, end)` tied to one SourceId. This is an internal storage coordinate, not a decision about user-facing diagnostic columns or Unicode display width.
- `SourceFile`: owns immutable name/text, validates spans, slices text and indexes zero-based lines by byte offset.
- `SourceManager`: assigns stable IDs and stores heap-owned immutable SourceFile objects so vector growth does not invalidate file addresses.
- `Diagnostic` / `DiagnosticEngine`: structured severity, code, message and optional primary span; preserves report order and counts error/fatal entries. Exact language diagnostic codes/text, formatting, recovery and precedence remain unspecified.
- `CompilationSession`: owns independent SourceManager and DiagnosticEngine state; no process-global compilation state.
- Unit tests cover identity, slicing, line indexing, source pointer stability, diagnostic ordering/count/clear, and session isolation.

This is implementation infrastructure only. It does not settle canonical source grammar, display-coordinate conventions, diagnostic wording/codes, parser recovery, error precedence, AST arena design or type/semantic rules. The expanded E2 code and tests passed Stage 0 Windows CI #27 on commit `3d98f7e05f0ad301db0f250371a14bf2c32661bd`: C++ build succeeded, CTest reported 13/13 passing, and the compiler driver smoke check passed. Evidence: https://github.com/Astra753/Cyrastra/actions/runs/51005780981. This is the first Tested status for the E2 infrastructure; it is not evidence of source compilation.

## 16. E2 arena and identity infrastructure update — 2026-12-22

Added after the initial E2 CI checkpoint:
- `support::Arena`: compilation-lifetime monotonic storage using `std::pmr::monotonic_buffer_resource`; supports object construction only for trivially destructible types and aligned raw byte allocation. `reset()` invalidates all allocations. Non-trivial object destruction is deliberately unsupported rather than silently skipped.
- `support::StrongId<Tag>`: distinct compile-time ID domains with zero invalid sentinel and 32-bit raw value.
- `names::NameId` and `symbols::SymbolId`: distinct strong-ID domains. SymbolId is only an identity type; no symbol resolution/table semantics are claimed.
- `names::NameTable`: exact-byte interning, stable IDs and stable spelling views. No case folding, Unicode normalization, identifier validation or namespace rules are applied.
- Added tests for arena construction/alignment/reset, name interning/UTF-8 byte preservation/stable views, and compile-time NameId/SymbolId separation.

These components are implementation scaffolding, not approved language semantics. The new tests await Windows CI verification.

## 17. AST context registry update — 2026-12-22

After CI #46 passed (27/27 tests), `AstContext` was extended with a context-local registry indexed by `AstNodeId`, checked mutable/const lookup, ownership queries, registered-node count and registry reset. New tests verify successful lookup, rejection of unknown/invalid IDs, cross-context isolation, count and reset behavior. This remains AST identity/provenance infrastructure only: no node-kind taxonomy, child-edge model, expression/declaration hierarchy, visitor API, parser, or concrete grammar-dependent AST shape has been introduced. The new tests await CI verification.

## 18. AST context-qualified identity and child-edge substrate — 2026-12-22

CI #48 passed for the preceding AST registry implementation. A subsequent review identified that the earlier local-only `AstNodeId` could collide across two live contexts (both could issue local ID 1), so its previous cross-context isolation claim was too broad. The ID has now been corrected to a pair of process-unique context identity and context-local 32-bit sequence. Context identity allocation uses an atomic counter; exhaustion is checked. Lookup/ownership now checks both components.

`AstContext` also now stores ordered child-ID edges and exposes checked append plus read-only span access. Edges require both endpoints to belong to the same context. The substrate intentionally does not yet enforce a single parent, acyclicity, uniqueness, node-kind-specific arity, or semantic edge labels; those are AST structural policy decisions that must be settled before a concrete tree contract. Reset clears node and edge registries and allocates a fresh process-unique context identity before reusing local sequence numbers. Thus IDs from earlier reset epochs cannot collide with or resolve to newly created nodes. Reset is not noexcept because obtaining a fresh context identity can report identity-space exhaustion.

New tests cover context-collision prevention, stale IDs after reset, ordered child edges, foreign/unknown edge rejection and edge reset. These changes are implemented but await CI verification.

## 19. AST structural graph verifier — 2026-12-22

Added `AstContext::verify_structure()` and `AstVerificationResult` / `AstVerificationError`. The verifier checks node header validity and ID/registry consistency, child-reference membership and graph acyclicity using iterative DFS (no recursive call-stack growth). Shared child nodes are currently allowed; the verifier does not impose a single-parent tree, edge labels, node-kind arity, span nesting or reachability policy. This is a generic structural substrate only, not a language-specific AST contract. Tests cover empty/acyclic graphs, direct and indirect cycles, and shared children. CI #51 had one failure in `ResetStartsANewLocalIdentitySequenceWithoutReusingContextIdentity`: reset reused the same context identity while restarting the local counter, so the first and second IDs were equal. This was a real stale-ID collision, not an Arena lifetime test issue. The fix allocates a fresh context identity on reset; reset is therefore potentially throwing on identity-space exhaustion. CI #56 is the first run containing this correction and the added malformed-header test; it must pass before this layer is marked verified.

## 20. AST deterministic traversal substrate — 2026-12-22

Added `AstContext::walk_preorder(root, visitor)`. Traversal is iterative, deterministic in child insertion order, and visits each reachable node once; shared children are visited at first encounter. Invalid roots, malformed node headers, invalid child references and cycles return typed traversal errors. Visitor exceptions propagate. Traversal is scoped to the reachable subgraph from the supplied root; it does not assert language-specific node arity, parent uniqueness, span nesting or declaration/expression semantics. Tests cover pre-order, shared-child deduplication, invalid roots and cycles. CI verification is pending.


## 19. AST preorder traversal substrate — 2026-12-22

Added an iterative depth-first preorder traversal to `AstContext`. It preserves child insertion order, visits shared DAG nodes once, detects a cycle in the reachable subgraph, rejects an invalid root or malformed child, and reports the number of visited nodes. The callback is invoked with a const node header; callback exceptions propagate. The implementation uses an explicit stack, avoiding recursion-depth dependence. This remains a generic graph traversal substrate, not a language-specific visitor or AST schema. New traversal tests cover order, shared-child deduplication, invalid roots and cycle reporting; CI verification is pending.

## 20. AST infrastructure consolidation and CI correction — 2026-12-22

The Stage 0 CI run #60 did not pass: it failed during compilation of the bootstrap/unit-test target. The failure was not a transient runner issue. Review of the current `develop` sources found duplicated AST traversal result/error declarations and duplicated `walk_preorder` definitions in `ast_context.hpp`, plus malformed and duplicated include lines in `ast_context_test.cpp`. Earlier progress notes that described this code as awaiting verification must not be read as evidence of a successful build.

The AST context header and its unit-test file have now been consolidated into one coherent definition each. The result type has a single visited-node count; traversal uses one iterative preorder implementation with const visitor input, stable child order, shared-node de-duplication, explicit cycle/invalid-reference errors, and propagated visitor exceptions. The structural verifier checks all registered components, including disconnected nodes, and rejects malformed headers, inconsistent registry/edge storage, invalid references and cycles. Reset allocates fresh identity and replacement registries before releasing arena storage, so allocation failure before reset leaves the old context intact; old IDs are invalidated across successful reset.

The test file was rewritten cleanly to remove malformed includes and duplicate cases. Tests cover identity, provenance, invalid spans, cross-context isolation, reset epochs, edge order and ownership, verifier behavior, traversal order/shared children/cycles, and visitor exception propagation. These corrective commits are not yet considered CI-verified until a Stage 0 run on the exact current head succeeds.

## 21. AST traversal mutation boundary and thread-confinement — 2026-12-22

The AST context API now prevents mutation through its own public methods while a preorder traversal callback is active. Traversal uses an RAII depth guard (nested read-only traversals remain possible); `append_child` rejects mutation, while `create_header` and `reset` throw `std::logic_error`. The guard is unwound when callbacks throw. Header access through `create_header` and `get` is now const, preventing ordinary callers from mutating identity/provenance fields behind the verifier. A regression test covers attempted edge insertion, node creation and reset from a callback.

This does not make `AstContext` thread-safe. It is explicitly single-thread-confined; concurrent reads/writes or traversal/mutation require external synchronization. The guard is a same-thread reentrancy/mutation contract, not a synchronization primitive. The Stage 0 workflow #62 was running on an earlier commit and cannot verify these later changes. A new run on the final code head is required before claiming build/test success.

## 22. AST registry exception safety and deep-graph coverage — 2026-12-22

The AST node-registration sequence was reordered so registry/child-slot capacity is prepared before the Arena object is created. If registry growth or Arena allocation throws, the registry vectors are rolled back to their previous size and no node is published; the local ID counter is advanced only after successful registration. This avoids publishing partially registered nodes and avoids consuming Arena storage before a possible registry-allocation failure.

Added a 4,096-node linear graph test that exercises iterative preorder traversal and whole-context structural verification without recursive call-stack growth. Removed a duplicate visitor-exception test while retaining the stronger guard-release test. The previous Stage 0 CI #65 passed 40/40 tests on its own commit; these newer exception-safety and deep-graph changes require a fresh CI run.

## 23. Arena contract audit — 2026-12-22

The Arena contract is now explicit: it accepts only trivially destructible object types; individual objects are not destroyed by Arena reset/destruction; all returned pointers are invalidated by reset or Arena destruction. Raw byte allocation validates alignment as a nonzero power of two before calling the PMR resource. Tests cover invalid alignment and successful subsequent allocation after a placement-constructor exception. A constructor exception can consume monotonic storage until reset, but does not poison the resource; this is inherent in the monotonic allocation model and is documented as such. Existing over-aligned object and reset/reuse tests remain.

## 24. AST / Source ownership boundary audit — 2026-12-22

Created `docs/Cyrastra_AST_Source_Ownership_Boundary_Audit_2026-12-22.md`. It records the current ownership split: CompilationSession owns SourceManager and DiagnosticEngine; SourceManager owns immutable SourceFile objects; SourceSpan carries SourceId plus half-open byte offsets; AstContext owns AST header storage/edges; AstNodeHeader stores only AstNodeId and SourceSpan; Arena is monotonic and currently limited to trivially destructible types.

The audit identifies the key integration constraints: low-level AstContext validates span shape but cannot validate SourceId membership/range against a SourceManager; the future frontend/session boundary must do that. AST context ownership is not yet attached to CompilationSession and should not be silently added before lifetime/API choice. SourceFile string_views are transient borrows and must not be stored in AST/diagnostic/symbol/IR records. Non-trivial AST node members cannot be placed directly in the current Arena without changing its destructor policy or using side storage. The note recommends keeping AstContext decoupled from SourceManager and deciding session-owned AST vs owned frontend result before grammar-dependent nodes.

Stage 0 CI #70 passed 40/40 tests on its own earlier commit. The subsequent Arena alignment and throwing-constructor tests plus explicit test include cleanup require a fresh CI run on the final head.

## 25. Frontend context composition proposal — 2026-12-22

Created `docs/Cyrastra_Frontend_Context_Composition_Proposal_2026-12-22.md`. It maps existing components and proposes a grammar-independent composition boundary: CompilationSession owns SourceManager/DiagnosticEngine; a future scoped FrontendInvocation may own AstContext/NameTable. This is intentionally not implemented because session-owned vs invocation-owned AST lifetime, multiple invocation behavior, NameTable lifetime, source snapshot ownership and partial-AST validity need an explicit API choice. The note establishes dependency direction (session/source resolution → lexing → parsing/AST → name interning/diagnostics) and invariants: validate source IDs and span bounds, never retain borrowed SourceFile views in long-lived records, keep AST and Source IDs distinct, and preserve the current Arena trivial-destruction restriction. No tokens, grammar, AST node kinds, or source diagnostics were defined; Gate A/B remain open.

## 26. Full repository audit and current baseline — 2026-12-22

The full repository audit is recorded in `docs/Cyrastra_Full_Project_Audit_2026-12-22.md`. The complete navigation inventory for all 98 Markdown files under `docs/` is `docs/Cyrastra_Project_Document_Index_2026-12-22.md`. These are supporting audit/navigation artifacts, not normative specifications or new owner decisions.

Current repository snapshot: `develop` is the source of truth; `main` remains protected and untouched; `ai/arena` is experimental and was aligned with `main` at the audited snapshot. Preserve the exact project context phrase **“Astra 6.3 in arena ai”**. The audited tree contained 150 tracked files, 96 Markdown files under `docs/`, 20 standalone specification documents, 17 public headers, 8 C++ implementation files and 17 test/toolchain files.

Stage 0 CI #116 passed on code commit `ee55e3004aac6020e5f4fef2a71bb3a8596bbb26`; Stage 0 CI #118 later revalidated the same unchanged code paths after a docs-only ADR update. Both passed official LLVM 23.1.7 hash/provenance, CMake configuration, compiler/test/LLVM C++ link smoke build, CTest 56/56 and driver smoke checks. A comparison from that code commit to the current audit head found documentation-only changes; the code paths are unchanged since the verified run. This remains bootstrap infrastructure only.

Accepted decisions: Stage 0 host stack C++20/CMake/LLVM C++ API/CTest/GoogleTest; initial target family Windows x86-64 COFF/Microsoft x64 ABI; Smart Passing separate internal package boundary. Smart Passing package implementation/API/conformance are not established. Exact target toolchain details remain open.

Gate A and Gate B remain Open. GA-05 source type inventory is unselected; Int64 remains a candidate, not an accepted source type. The [Gate B P1-01 Decision-ID Scope and Readiness Audit](Cyrastra_Gate_B_P1_01_Decision_ID_Scope_and_Readiness_Audit_2026-12-22.md) is a supporting applicability review and closes no decision IDs. No Lexer/Parser, typed frontend, Cyrastra IR/verifier, source-to-COFF path, Runtime or executable linker has been implemented. Overall compiler milestone progress remains 1/10 (10%).

The 2026-12-21 End-to-End Project Audit and older Project-Wide Audit/Recovery snapshots are historical and must not override this current status. Sections 14–25 of this Project Memory are chronological snapshots; earlier statements that LLVM C++ linking or the Stage 0 test suite were still pending are superseded by successful CI #116 and #118. The source compiler remains unimplemented. The Stage 0 ADR and Source Verification Matrix were reconciled with current CI/provenance evidence during the 2026-12-22 full audit.


## 27. Owner-selected initial compiler profile — ICP-1 (2026-12-22)

The project owner selected **Option A — narrow immutable by-value Int64** as the temporary initial compiler profile (**ICP-1**) for the first working compiler. This is a staged profile boundary, not a permanent language ceiling. The full Cyrastra language vision remains preserved for later profiles, including richer type families and aliases/conversions, generics, traits/interfaces, aggregates and user-defined types, references/pointers/addressable storage, ownership/borrowing/lifetimes, initialization/move/copy/Drop/cleanup, richer control flow/error handling, async/concurrency and I/O/event-loop capabilities.

The accepted direction does not mean every detailed type rule is already accepted. The exact source Type identity, value domain, alias policy, parameter/result transfer semantics, concrete grammar, lexical rules and conformance fixtures remain to be closed. AUTH-01 is still Open: historical source authorities remain Unverified, and a new bounded authority requires explicit owner approval. Gate A and Gate B remain Open. GA-05's detailed contract remains blocking even though the ICP-1 Option A direction is selected.

Before conforming source implementation, close: (1) AUTH-01 and the normative ICP-1 grammar/lexical authority; (2) detailed GA-05 source type/value/transfer contract; (3) call graph, recursion, effects, divergence, normal-return and exceptional/cleanup semantics; (4) compiler-checkable, typed, profile/snapshot-scoped Place/ownership/borrow/Drop non-applicability proof or implement applicable facts; (5) logical IR/type/signature/source mapping/provenance/verifier contracts; (6) Windows x64 ABI and Smart Passing boundary, including SP-031 result/return transfer; and (7) positive/negative conformance fixtures and independent verifier oracles.

Option B is deferred to later profiles if needed; Option C is not selected for the current P1-01 objective. No producer API, VLU, parser, typed frontend, IR builder/verifier, ABI classifier or source-to-COFF pipeline is authorized or implemented by this decision. Compiler progress remains 1/10 (10%), Stage 0 bootstrap infrastructure only.

Canonical decision: docs/Cyrastra_Initial_Compiler_Profile_A_Decision_2026-12-22.md. Canonical Gate A register: docs/Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md §24. This memory summary does not replace either authority.



## 28. Repository and CI continuation checkpoint — 2026-12-22

A fresh GitHub check confirmed `develop` at `2f74b9f8937e5b4d77b3ebaef376ec3476bf0e2e` and protected `main` unchanged at `ddad7ff7db119be788a178318b68848ce66c38fa`. The latest Documentation checks run `51091330621` completed successfully for the current develop HEAD. Branch inventory currently includes `ai/arena`, `arena/05ddf818-cyrastra`, `develop`, five documentation/workflow branches and `main`; this branch list alone does not establish historical authority provenance or prove source documents are absent from every historical commit. `develop` is 995 commits ahead of `main`; do not merge or alter `main` as part of this continuation. No Path B authorization was given. Continue AUTH-01 evidence work without creating normative replacement authority. Compiler progress remains 1/10 (10%).



## 29. AUTH-01 expanded Git reference evidence — 2026-12-22

The repository currently exposes nine branches. Tip trees for `develop` and all other listed branch tips were checked for standalone paths corresponding to CYR-DOC-0001/0002/0003/0025/0026/0072; none were found. Tag reference enumeration returned no tags. This is bounded evidence only: it does not inspect every historical commit object or prove that text is absent inside other archive files or external backups. Keep all six records Unverified, AUTH-01 Open, and Path B unselected absent explicit owner approval. Do not infer normative language rules from source-file absence.



## 30. AUTH-01 consolidated archive content traceability — 2026-12-22

A content-level audit of `Cyrastra_Final_Documents.md` now supplements the earlier branch-tip path scan. The archive contains registry descriptions for all six AUTH-01 records. §27 is a detailed but explicitly Draft/Proposed grammar resolution pass relevant to CYR-DOC-0002/0072; §30 is a detailed but explicitly Draft/Proposed Type Semantics resolution pass relevant to CYR-DOC-0025. CYR-DOC-0001/0003/0026 have broad foundational, registry and integration evidence, but no independently authenticated complete original was established in this pass. All six remain Unverified. Archive content is not proof of verbatim historical source identity. The audit is `Cyrastra_AUTH01_Master_Archive_Content_Traceability_Audit_2026-12-22.md`. Path B remains unselected; no frontend implementation authorized; progress 1/10 (10%).


## 31. Current Library inventory evidence — 2026-12-22

A recursive inventory of the currently visible Library returned 45 items. It includes the consolidated Markdown archive but not the referenced `Cyrastra_Full_Technical_Documentation_v1.2.docx` or its `(1)` duplicate, nor standalone source-specification DOCX files for the six AUTH-01 target records. The DOCX metadata stated by the Markdown archive was not independently revalidated from source bytes in this pass. This is bounded to the visible Library inventory and does not rule out external cloud copies/backups/exports. Keep all six records Unverified, AUTH-01 Open and Path B unselected.


## 32. AUTH-01 semantic/control-flow traceability refinement — 2026-12-22

Master archive §§36 and 38 were examined for CYR-DOC-0003 and CYR-DOC-0026. §36 contains a later Draft/Proposed frontend semantic-stage model, cross-pass invariants and open integration gaps; it also contains evaluation-order, divergence, suspension and CFG evidence relevant to control-flow semantics. §38 records additional architecture/lifecycle gaps. The archive explicitly limits §36 to an integration audit of available consolidated documentation, not line-by-line verification of original WritingBlock specifications. Matrix evidence notes were refined, but both historical records remain Unverified. See Cyrastra_AUTH01_Master_Archive_Content_Traceability_Audit_2026-12-22.md. AUTH-01 remains Open and Path B unselected.


## 33. AUTH-01 archive-wide heading sweep — 2026-12-22

The full heading inventory and §14 registry of `Cyrastra_Final_Documents.md` were reviewed. No dedicated complete source section for CYR-DOC-0003 or CYR-DOC-0026 was found. Sections 32/34 provide adjacent ownership proposals; §39 lists frontend/IR records 84–88 from summaries only and explicitly says full texts were not reconstructed. Sections 36/38/41 provide later semantic integration and runtime lifecycle evidence, not the full historical source-level control-flow contract. Keep both records Unverified and AUTH-01 Open; do not infer permanent loss or select Path B. See the traceability audit §9.


## 34. AUTH-01 clause-level provenance — 2026-12-22

Exact identifier/title search found the two historical IDs and titles only in the archive's §14 registry rows; literal CYR-DOC-0003/0026 identifiers do not occur in the archive body. No clause-level citation chain, original metadata, checksum or revision lineage links later sections 32/34/36/38/41 to either historical source. Their topical overlap is not proof of derivation. Preserve their Draft/Proposed status and both source records as Unverified; do not claim historical recovery. See traceability audit §10.


- **AUTH-01 foundational/grammar/type pass:** §§1–13 are only synopsis evidence for CYR-DOC-0001; CYR-DOC-0002's registry row points to an unidentified user-edited edition; §§27/30 are later Draft/Proposed grammar/type resolution passes, not authenticated originals for CYR-DOC-0002/0072 or 0025. Legacy ID 58326 collides between CYR-DOC-0012 and 0072; canonical IDs remain distinct. All four records remain Unverified. See traceability audit §11.


## 35. AUTH-01 foundational/grammar/type evidence — 2026-12-22

Archive §§1–13 are broad synopsis evidence for CYR-DOC-0001, not an authenticated full v1.0. CYR-DOC-0002's §14 row points to an unidentified user-edited edition; §27 is a later Draft/Proposed grammar resolution pass (v0.7), not recovered original text. CYR-DOC-0025's §30 is a later Draft/Proposed Type Semantics resolution pass (v0.8), not authenticated v0.1; its IntN/UIntN proposals do not supersede ICP-1. CYR-DOC-0072's §27 is later Draft/Proposed, not complete EBNF. Legacy ID 58326 is duplicated between CYR-DOC-0012 and CYR-DOC-0072; canonical IDs remain distinct. All four remain Unverified. Next recovery lead: locate the user-edited CYR-DOC-0002 edition. See traceability audit §11.


## 36. AUTH-01 prior-conversation recovery check — 2026-12-22

A targeted prior-conversation search for the user-edited CYR-DOC-0002 edition referenced in archive §14 found no filename, location, version, excerpt or provenance record. Earlier P0-01B work distinguished the surviving consolidated grammar content from an authenticated standalone original. General historical DOCX unavailability is not a specific owner declaration of loss for CYR-DOC-0002. Keep Unverified; the referenced edition remains an unresolved recovery lead. See traceability audit §12.


## 37. AUTH-01 registry integrity — legacy-ID collisions — 2026-12-22

A full scan of all 106 Document Registry rows confirms three duplicated Legacy ID groups: 58326 (CYR-DOC-0012/0072), 59382 (CYR-DOC-0052/0081), and 92741 (CYR-DOC-0024/0031). Canonical IDs remain unique and unchanged. Legacy IDs must not be silently reassigned. The 58326 collision means the ID cannot uniquely locate CYR-DOC-0072 until original-source evidence resolves it. Source Verification statuses remain unchanged. See traceability audit §13.

## 38. AUTH-01 Git-history and master-DOCX reconciliation — 2026-12-22

The master archive first entered Git as a complete Markdown upload in ddad7ff (18 December) and was renamed in 92dc09e. Sections 27 and 30 were already present in the initial upload; no pre-upload snapshots exist in the checked repository path history. Later commits inspected only amend registry/audit wording or append entries near the archive's end. Thus archive changelog v0.7/v0.8 cannot be independently authenticated by Git history. A recursive develop tree scan found no DOC/DOCX/PDF files. The older Matrix claim that DOCX v1.2 remained available as a Project attachment conflicts with the 22 December visible-Library inventory of 45 items, which did not include the DOCX or its (1) duplicate. Matrix/History now classify the older claim as historical and unverified; page/paragraph/table counts and duplicate hash are not independently revalidated. This is a bounded discrepancy, not proof of permanent loss. See AUTH-01 traceability audit §§14–15.
## 39. ICP-1 cross-check against archive grammar/type proposals — 2026-12-22

Accepted ICP-1 Option A was checked against archive §§27/30. Both remain Draft / Proposed; no grammar/type proposal becomes normative merely because ICP-1 direction was accepted. §27 is not an approved P1-01 grammar: references/owned, generics, await/spawn, match/pattern, for, tuple and Result constructs are not admitted absent a separate owner-approved grammar. §30's IntN/UIntN families and Int/UInt/Byte/Short/Long aliases are not accepted by implication; ICP-1 points to one canonical signed 64-bit source type, while exact identity/value/alias policy remains Open. Overflow, conversions, Float, dynamic, Tuple/Void/Never and SIMD remain Proposed/Open or outside the initial profile, but preserved for later language profiles. AUTH-01 and GA-05 remain blocking; no frontend implementation authorized. See traceability audit §16.
## 40. AUTH-01 archive changelog sequence — 2026-12-22

A complete changelog-style search found a contiguous internal sequence v0.1–v0.9. Entries v0.7 and v0.8 record the addition of §27 Core Grammar Resolution and §30 Type Semantics Resolution. This supports the consolidated archive's internal editorial consistency only. Because the complete archive entered Git in one initial upload, the sequence is not independently corroborated by earlier Git snapshots or source artifacts. It does not establish source lineage or recovery for CYR-DOC-0002/0025/0072. See traceability audit §17.

## P0 consistency sweep — 2026-12-22

A focused sweep of the Gate A canonical proposal, Gate A consolidation packet, P1-01 grammar approval draft, Gate B dependency register, GA-05 closure audit, Source Verification Matrix, Roadmap, History and Project Memory found no change to the controlling owner decisions. ICP-1 Option A direction remains Accepted for the first compiler only; detailed GA-05 remains Open / blocking; AUTH-01 Path A/Path B remains unselected; Gate A and Gate B remain Open. Master archive §§27 and 30 remain Draft / Proposed, not normative authority. Pre-ICP-1 status wording in the Gate A proposal was explicitly labelled historical; Roadmap already carried a supersession notice. No implementation was authorized and compiler progress remains 1/10 (10%). See `Cyrastra_P0_ICP1_Consistency_Sweep_2026-12-22.md`. This was a bounded review, not a line-by-line audit of every tracked Markdown file.


## P1-01 semantic dependency audit — 2026-12-22

A bounded cross-contract audit of the semantic fact producer matrix, minimum semantic fact/exclusion-proof audit, frontend dependency graph, Gate B dependency register and proposed CYR-DOC-0074/0083/0088/0091/0095 contracts found no direct authority-boundary contradiction. It confirmed missing producer schemas/implementations, no closed call-effect/termination model, Unknown Place/ownership/borrow/Drop applicability pending source authority and typed proof or required analyses, and Open SP-031 result/return transfer. B0–B7 remain proposed barriers, not implemented stages. No normative rule or implementation was added. AUTH-01 and detailed GA-05 remain open; Gate A/B remain open; progress remains 1/10 (10%). See `Cyrastra_P1_01_Semantic_Dependency_Authority_Audit_2026-12-22.md`.


## GA-06/07/08/09/13 source-authority audit — 2026-12-22

A bounded audit of the canonical Gate A register, P1-01 grammar/source proposals, Source Verification Matrix and master archive §§27/36 found no complete authenticated source authority closing direct-call argument semantics, declaration ordering/forward references, recursion, return/fallthrough or call/control-flow effects. §36.2–36.4 remain Draft / Proposed integration material. GA-07/08, GA-06/13 and GA-09/13 dependencies are recorded; no owner choices were inferred. The earlier Call Graph audit was reconciled with the later accepted ICP-1 Option A direction; detailed GA-05 remains Open / blocking. AUTH-01 and Gate A/B remain Open; no implementation was authorized. See `Cyrastra_GA06_GA07_GA08_GA09_GA13_Source_Authority_Evidence_Audit_2026-12-22.md`.


## Gate A owner-review package — 2026-12-22

The existing Gate A Owner Decision Consolidation Packet was expanded with explicit decision alternatives and acceptance criteria for GA-06/07/08/09/13. It now includes conformance cases, Gate B consequences, conditional dependency logic and a decision-record template. The P1-01 Gate A Owner Decision Sheet links to the expanded packet. No option or owner disposition was inferred; the canonical Gate A register remains authoritative. AUTH-01 Path A/Path B remains unselected; ICP-1 Option A direction is Accepted while detailed GA-05 remains Open / blocking; Gate A/B remain Open; no frontend implementation is authorized.


## Gate A / Gate B crosswalk — 2026-12-22

The Gate A owner packet §17 maps GA-06/07/08/09/13 to Gate B IR, TYPE, ABI, CFG, PLACE and SP dependencies. No dedicated recursion decision ID was found in the checked Gate B dependency register; recursion remains a Gate A call-graph policy with downstream IR/effect/termination consequences. SP-031, ABI and Smart Passing decisions remain open. No Gate B closure or implementation authorization follows.


## Gate B readiness by GA-06/07/08/09/13 options — 2026-12-22

A bounded review compared every GA-06/07/08/09/13 option with the current Gate B dependency register, P1-01 scope audit, result/return and Place/ownership audits, and CYR-DOC-0089/0091/0094/0095/0083/0074 v0.2 decision tables. Draft topic coverage exists, but no option is ready for implementation or Gate B closure. GA-06/07/09/13 are partially covered and option-dependent; no dedicated Gate B recursion decision ID was found for GA-08. Owner-level profile restrictions may narrow the admitted source subset but still require normative clauses, deterministic rejection and conformance. Technical IR/type/ABI/CFG/Place/Smart Passing contracts require exact schemas, verifier responsibilities and compiler-owned evidence. All five options remain unselected; ICP-1 Option A direction remains accepted, detailed GA-05 remains blocking, Gate A/B remain open, and implementation remains unauthorized. See `Cyrastra_Gate_B_Readiness_GA06_GA07_GA08_GA09_GA13_Options_Audit_2026-12-22.md`.


## Minimal Gate B normative change set — 2026-12-22

A decision-ID-level delta review of CYR-DOC-0089/0091/0094/0095/0083/0074 v0.2 recommends targeted amendments in existing owning specifications rather than rewrites or duplicate documents. Reuse/narrow the existing IR-006 conservative unknown-effect invariant and IR-009 structural verifier boundary. Detailed GA-05 and TYPE-001/003/005/006/022 remain upstream blockers. ABI requires a versioned target profile and concrete parameter/result classification. CFG-017/021 remain hard; CFG-007/011 can be deferred only with exact termination and Place/Drop proof. PLACE-013/014/017/018/025 require compiler-owned proof or preservation of applicable facts. SP-010/013/014/020/031 remain open/conditional. GA-08 requires a separate interprocedural call-graph contract. No owner options or Gate B IDs were closed; AUTH-01, Gate A/B remain open; implementation remains unauthorized. See `Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md`.


## ABI target-profile completeness refinement — 2026-12-22

The minimal Gate B change-set audit was corrected to state that physical P1-01 call emission requires more than Windows x64 profile identity and Int64 parameter/result classification. The exact admitted signature range also needs TYPE-016/017/018/019 (layout-environment identity, target-specific layout facts, Int64 size/alignment and query semantics) and ABI-014/015/016 (caller/callee frame responsibilities, register assignment and preserved/clobbered sets, stack alignment and outgoing argument area), plus ABI-024 phase ordering and ABI-034 executable target conformance. ABI-012/013 may be deferred only with explicit exclusion of hidden parameters/indirect results and negative fixtures; ABI-031 is conditional on target-feature dependence. No ABI profile or decision was selected/closed; Gate B remains Open and implementation unauthorized.


## Frontend identity and lowering-boundary closure refinement — 2026-12-22

The minimal Gate B change-set was extended after checking CYR-DOC-0084/0088 and the P1-01 Semantic Producer Closure Package. The original set omitted explicit ownership for frontend declaration/Symbol/Type identity, provenance/invalidation and the receiving lowering contract. §17 now maps applicable TAST-004/005/009/010/011/012/014/015/017/018 and LOWER-001/002/007/008/009/014/015/016, coordinated with CYR-DOC-0085/0086. This is a completeness correction only: no TAST/LOWER decision is closed, no VLU/producer API or implementation is authorized, and AUTH-01, detailed GA-05 and Gate A/B remain open.


## Source-to-IR mapping authority overlap — 2026-12-22

A cross-check identified an unresolved ownership overlap: CYR-DOC-0094 §17 assigns source-to-IR type mapping to 0094, while CYR-DOC-0088 LOWER-002 also requires the canonical mapping and ErrorType rejection behavior. The proposed but unapproved split is 0094 = logical IR Type semantics; 0088 = total source-boundary mapping/rejection/provenance; GA-05/AUTH-01 = source Type meaning. Both specifications must be reconciled explicitly, with one authoritative mapping table. No authority change or Gate B closure is inferred.


## Corrected source-to-IR mapping authority finding — 2026-12-22

The earlier audit wording was inaccurate. CYR-DOC-0094 §17 assigns source-to-IR mapping to CYR-DOC-0088, while CYR-DOC-0088 §6.1 and §13.2 LOWER-CF-02 defer exact/concrete mapping to CYR-DOC-0094; LOWER-002 separately requires canonical mapping and ErrorType rejection. Candidate owner-review reconciliation: 0094 owns one canonical mapping table; 0088 owns total consumption/rejection/provenance/version validation; 0084 owns frontend references and ErrorType lifecycle; GA-05/AUTH-01 own source meaning and admitted source inventory. This is not an accepted authority reassignment. Both documents need consistent edits before closure. The corrected analysis is in §17.1 of the minimal normative change-set audit.


## Clause-level mapping authority reconciliation proposal — 2026-12-22

The Gate B minimal change-set audit §17.2 now contains a concrete owner-review redline proposal for CYR-DOC-0094/0088/0084. Proposed split: 0094 owns one canonical mapping definition/table; 0088 owns total mapping consumption, revision validation, rejection, provenance and conformance; 0084 owns frontend reference-domain separation and ErrorType lifecycle. Source semantic Type identity must remain distinct from logical IR Type ID. Proposed clauses target 0094 §17 and TYPE decisions, 0088 §§4/6.1/13.2/LOWER-002, and 0084 TAST-005/007/018. No normative specifications were edited; no decisions closed; GA-05/AUTH-01 remain blocking and Gate A/B remain open.


## TYPE / ABI logical identity interaction audit — 2026-12-22

Gate B minimal change-set audit §18 reviews TYPE-001/003/005/006/007/022 against ABI-001/002. Keep distinct identity domains: SourceTypeId, logical IR Type ID, function declaration/Symbol ID, LogicalSignatureId, ABI-lowered signature identity and backend/LLVM function type. Unresolved boundary: TYPE-022 function-type constructor versus ABI-001 logical callable signature schema and ABI-002 signature identity. Proposed owner-review split: 0094 owns function-type IR constructor; 0095 owns logical signature record/identity and physical ABI derivation; 0089 IR-013 owns call operation structure; 0084 owns source declaration identity. All decisions remain Open; GA-05/AUTH-01 remain blocking; no normative spec or implementation was changed.


## End-to-end direct-call identity chain audit — 2026-12-23

Gate B minimal change-set audit §19 traces CYR-DOC-0084 → 0088 → 0089 → 0094 → 0095 and backend/linkage. Keep distinct Source Symbol ID, IR Function ID, IR Type ID, LogicalSignatureId, SSA Value ID, ABI-lowered signature identity and backend symbol/linkage identity. Unresolved: complete source Symbol-to-IR Function binding edge, Function-to-LogicalSignatureId reference/identity rule, and full direct-call verifier tuple/snapshot checks. TAST/LOWER/TYPE/IR/ABI decisions remain Open; GA-05/AUTH-01 remain blocking. No normative spec or implementation changed.


## Direct-call identity clause redline proposal — 2026-12-23

Gate B minimal change-set audit §20 contains an owner-review redline for SourceSymbolId → IR FunctionId → LogicalSignatureId → ABI-lowered signature. Proposed minimal model: 0088 validates source-declaration-to-IR-Function binding/provenance; 0089 owns IR Function/direct-call structure and verifier; 0094 owns Function TypeId as a reference to LogicalSignatureId; 0095 owns logical signature identity and ABI derivation. Each IR Function has exactly one LogicalSignatureId; multiple functions may share a signature; direct calls reference FunctionId plus ordered SSA operands/result. No normative specs changed; all relevant decisions remain Open.


## Correction to direct-call LOWER decision mapping — 2026-12-23

CYR-DOC-0088 §14 primary-text review corrected the direct-call redline: LOWER-001 is only lowering-unit granularity, not declaration binding. SourceSymbolId → IR FunctionId binding/provenance is proposed under 0088 §§5, 6.2, 7.2, 9–11 and LOWER-014/015/016, with LOWER-009 for call/return handoff as applicable. LOWER-002 remains source-to-IR Type mapping. See audit §20.9. No decision was closed.


## Direct-call snapshot/pass authority cross-check — 2026-12-23

Gate B audit §20.10 cross-checks CYR-DOC-0085/0086: 0086 owns canonical session/snapshot identity and artifact publication; 0085 owns frontend pass/fact lifecycle/invalidation coordination; name/scope resolution produces Symbol facts; 0084 represents Symbol references; 0088 consumes validated references/snapshot and creates IR binding/provenance; 0089 owns IR Function/call structure. Do not invent a parallel Snapshot ID or per-function transaction API. SESSION/FRONT decisions remain Open.


## Direct-call audit scope clarification — 2026-12-23

Gate B audit §19 heading and scope explicitly include CYR-DOC-0088 §§4–7, 9–11 and 14 between 0084 and 0089, matching the reviewed chain 0084 → 0088 → 0089 → 0094 → 0095. This is a scope-label correction only; no decision status changed.


## Call effects, termination and SP-031 boundary — 2026-12-23

Gate B audit §21 maps P1-01 obligations across IR-004/005/006/013/017, CFG-004/007/011/017/021, ABI-006/008/021/022/024 and SP-024/031. One block plus one syntactic return does not prove normal return. A candidate proof requires owner-approved profile restrictions, a complete direct-call graph, acyclicity if recursion is excluded, current compiler-owned callee effect/exit summaries and fail-closed handling of unknown/stale evidence.

Important scope correction from CYR-DOC-0074 §18: SP-031 concerns Smart Passing on non-call transfer boundaries (returns, aggregates, closure/task captures), not call-effect inference or all physical call-result extraction. Logical call-result creation is IR-owned; physical caller extraction/callee placement is ABI-008/CYR-DOC-0095-owned; source return semantics are Gate A-owned; SP-024 separately covers panic/unwind/abort cleanup. No decision closed.


## Semantic proof contract decomposition — 2026-12-23

Gate B audit §22 proposes six domain-owned contract families: SnapshotCompatibility (0086 validation, not a semantic producer), CallGraphCompleteness, conditional CallGraphAcyclicity (only if GA-08 excludes recursion), CallEffectSummary, NormalReturnProof and CleanupNonApplicabilityProof. ExceptionalExitClassification is part of source call-effect/normal-return facts. Source CFG before lowering is distinct from CYR-DOC-0091 IR CFG. PlaceNonApplicability and CleanupNonApplicability are separate proofs.

Ownership: 0085 frontend fact lifecycle; 0086 snapshot/session identity; 0087 conformance; 0088 lowering handoff; 0092 post-IR analysis lifecycle. No generic EvidenceRecord schema, parallel pass manager, new Snapshot ID, API, pass ID or implementation permission. All source and Gate B decisions remain Open; compiler progress remains 10%.


## ICP-1 Place/ownership applicability — 2026-12-23

Gate B Place/Ownership Non-Applicability Audit §14 maps the bounded Int64 profile. Aggregate projections, borrow/NLL, partial moves, user-defined Drop, async ownership, unsafe/raw-pointer and FFI machinery are potentially excludable only with owner-approved profile closure and compiler-enforced membership. Source declaration identity, exact Type identity, parameter binding, call/result transfer, call escape policy and complete direct-call resolution remain required or unresolved.

GA-05 remains Open on parameter mutability, storage/address observability, implicit borrow, Copy/Move observability and external-call boundaries. Candidate no-Drop is not accepted. The cleanup proof is scoped to source ownership/Drop cleanup only; it cannot prove normal return or absence of panic/unwind/abort/cancellation/runtime cleanup. Suggested working name OwnershipCleanupNonApplicabilityProof is not an approved API. CYR-DOC-0027 remains Unverified; 0083 v0.2 remains Draft/Proposed. No PLACE decision or implementation status changed.


## GA-05 detailed source Type decision packet — 2026-12-23

Created Cyrastra_GA05_Detailed_Source_Type_Contract_Decision_Packet_2026-12-23.md with twelve review cards D01–D12. ICP-1 Option A direction remains Accepted; the packet does not reopen it. Detailed GA-05 remains Open / blocking. It separates accepted premises from unresolved Type spelling/identity, signed width/domain, representation, aliases, legal positions/expressions, binding, argument/result transfer, ownership/Drop and compatibility clauses.

Owner-decidable profile restrictions are distinguished from normative clauses and compiler/Gate B proof requirements. AUTH-01 Path A/Path B remains unselected; CYR-DOC-0025 remains Unverified. D01–D12 are review labels, not canonical IDs; no owner dispositions or implementation authorization are recorded.


## Current compiler execution checkpoint — 2026-12-23

- ICP-1 Option A direction is Accepted for the first working compiler only.
- Detailed GA-05 remains Open / blocking. The GA-05 D01–D12 packet is a review aid, not normative authority; no detailed owner dispositions are recorded.
- AUTH-01 Path A/Path B remains unselected; six historical source authorities remain Unverified.
- GA-06/07/08/09/13 owner options remain unselected.
- Gate A and Gate B remain Open. Gate B v0.2 specifications remain Draft / Proposed.
- The next work sequence is AUTH-01 → detailed GA-05 → GA-06/07/08/09/13 → bounded source grammar/effects/coordinates → targeted edits to existing Gate B owning specifications → executable conformance → Gate closure → implementation authorization.
- Use Gate B Minimal Normative Change-Set Audit §§17–22 as the current existing edit ledger. Do not duplicate its cross-contract audits or create parallel normative authorities.
- The 12–18 estimate is a working budget for normative document revisions/closure edits, not a required count of new files.
- Compiler implementation progress remains 1/10 (10%). Stage 0 is verified; no Cyrastra source Lexer, Parser, typed frontend, IR, ABI classifier, source-to-COFF lowering or linked executable is implemented.


## 13. Current repository audit checkpoint — 2026-12-26

For current branch state, accepted ICP-1 profile, dependency policy and mandatory workflow, read [root AGENTS.md](../AGENTS.md). The latest repository navigation is [docs/INDEX.md](INDEX.md). The 2026-12-26 end-to-end audit is [here](audits/Cyrastra_End_to_End_Audit_2026-12-26.md); the line-by-line Stage 0 dependency/toolchain audit is [here](dependencies/Cyrastra_Dependency_Audit_2026-12-26.md). The compiler remains at Stage 0 / 1 of 10 milestones (10%); no source compiler implementation is claimed. The accepted bounded source authority is CYR-SPEC-P1-01 v0.40.0, while Gate A/B remain open.


## 14. Gate A/B closure and source-coordinate checkpoint — 2026-12-30

The accepted ICP-1 grammar/lexical, bounded source type/transfer/call/effect, D09 scope/schema/producer-authority, D11 identity/mapping-entry and D12 Windows x64 ABI-only decisions are accepted within their stated profile. Gate A/B remain Open due concrete 0085/0086/0088 hosting contracts, D09 proof issuance and independent validators, D11/D12 implementation/conformance and GA-16 presentation subcontracts. See [Gate A/B Closure Readiness Audit](audits/Cyrastra_Gate_A_B_Closure_Readiness_Audit_2026-12-30.md).

Stage 0 now includes `SourceLocation` and `SourceFile::location()` for one-based logical line/source-byte column through EOF, with LF/CRLF and one-byte tab-column behavior. Unit tests cover the accepted coordinate model. This does not implement lexical validation, Lexer/Parser, typed frontend or source-to-COFF compilation. Compiler milestone remains 1/10 (10%).


## 15. SESSION-006 ICP-1 graph scope checkpoint — 30 December 2026

Accepted CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001: ICP-1 admits one physical source file and one CompilationUnitId, excludes imports/modules/packages/cross-unit references and therefore does not require a project/package dependency graph or its revision. Same-unit direct calls remain source call-graph edges. Complete frontend semantic-fact dependency closure remains mandatory for VLU acceptance.

Current documents:
- CYR-DOC-0086 v0.8 — bounded SESSION-006 graph non-applicability recorded; general workspace/project/package graph semantics remain Open.
- SESSION-006 taxonomy audit v0.1.1 — graph-family separation and remaining CYR-DOC-0007/0063 source-verification blockers.
- Snapshot Identity Owner Packet v0.1.7 — reconciles prior recommendations with the accepted bounded decision; remains Proposed/non-normative.
- Conformance Matrix v0.2.51 — 384 unique scenarios, all Blocked; P1-VER-074…077 cover the new graph-scope boundary.

Gate A/B remain Open. No frontend or compiler implementation was added; progress remains 1/10 (10%). Work remains on `develop`; `main` is untouched.


## 16. FRONT-005 / FRONT-018 closure checkpoint — 30 December 2026

The non-normative [FRONT-005/018 Producer-Result and Transactional Closure Audit](audits/Cyrastra_FRONT005_FRONT018_Producer_Result_and_Transactional_Closure_Audit_2026-12-30.md) separates the remaining frontend lifecycle contracts:
- FRONT-005: typed fact handles/query, authoritative producer registry, result schema/version, subject/scope, producer-result identity, snapshot binding, complete dependency closure, outcome/completeness and publication generation.
- FRONT-018(a): pass-local mutation isolation after failure/cancellation/rejection.
- FRONT-018(b): atomic publication of a complete immutable producer-result unit.
The two FRONT-018 guarantees are independently testable and cannot substitute for one another.

Conformance Matrix v0.2.52 contains 386 unique scenarios, all Blocked; P1-VER-078/079 cover pass-local mutation isolation. The owner-resolution packet remains Proposed. No frontend pass manager, producer registry, transaction mechanism or VLU host is implemented. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 19. FRONT-005 cross-owner reconciliation — 30 December 2026

Current owner-review artifact: [Frontend Fact Lifecycle Owner Resolution Packet v0.1.3](specifications/Cyrastra_Gate_B_Frontend_Fact_Lifecycle_Owner_Resolution_Packet_v0.1.3.md). It reconciles the generic FRONT-005 proposal against accepted SESSION-001/002/007/008/009, D09 logical evidence schema v0.3.0 and VLU-OD decisions. D09 producer outcomes, independent validator verdicts, external freshness, separate proof families, CompilationUnitId/SnapshotId ownership, VLU dependency closure, retained immutable lifetime and atomic acceptance are already accepted; concrete hosting APIs remain open.

The remaining generic FRONT-005 questions concern registry key/revision, non-D09 typed subject handles, compatibility hosting, dependency records/closure view, producer publication unit, producer-result lifetime/reclamation, generic Preserve proof and deterministic failure precedence. Matrix v0.2.55 contains 397 unique fixtures, all Blocked; P1-VER-087 is aligned with the accepted D09 producer outcome, validator verdict and external freshness model. FRONT-005/018 remain Open; no frontend implementation is claimed, Gate A/B remain Open and compiler progress remains 1/10 (10%).


## 18. FRONT-005 producer contract candidate — 30 December 2026

Current owner-review artifact: [Frontend Fact Lifecycle Owner Resolution Packet v0.1.2](specifications/Cyrastra_Gate_B_Frontend_Fact_Lifecycle_Owner_Resolution_Packet_v0.1.2.md). It proposes typed producer registry/query/result boundaries, distinct fact/producer/subject/snapshot/result/publication identities, multidimensional result validity, complete dependency closure, invalidation and atomic D09 result publication. It is Proposed/non-normative; no implementation API or primitive is approved.

Conformance Matrix v0.2.54 contains 397 unique scenarios, all Blocked; P1-VER-084…090 cover registry conflicts, typed query identity, closure completeness, state validity, invalidation, atomic publication and D09 snapshot consistency. FRONT-005/018 remain Open, no frontend implementation is claimed, Gate A/B remain Open and compiler progress remains 1/10 (10%).


## 17. ICP-1 semantic producer applicability checkpoint — 30 December 2026

The [ICP-1 Semantic Fact Producer Applicability Audit](audits/Cyrastra_ICP1_Semantic_Fact_Producer_Applicability_Audit_2026-12-30.md) reconciles the 2026-12-22 broad producer matrix with CYR-SPEC-P1-01 v0.40.0. ICP-1 requires declaration/binding identity, exact Int64 type/signature validation, same-unit call resolution and ordered argument binding, complete acyclic call graph, compositional GA-13 effect/normal-return summaries, D11 mapping, source provenance/snapshot identity, and both independent D09 proofs.

General CFG/Move/Borrow/NLL/Place projection/Drop/overload/trait and project/package graph producers are not standalone ICP-1 prerequisites. D09 PlaceNonApplicability and OwnershipCleanupNonApplicability remain mandatory independent proof families. Concrete producer registry/API/pass IDs remain Open under FRONT-005.

Conformance Matrix v0.2.53 contains 390 unique fixtures, all Blocked; P1-VER-080…083 cover forward calls, unreachable cycles, compositional normal-return summaries and D09 proof-family independence. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 20. Producer registry clarification — 2026-12-30

Current owner packet: [Frontend Fact Lifecycle Owner Resolution Packet v0.1.4](specifications/Cyrastra_Gate_B_Frontend_Fact_Lifecycle_Owner_Resolution_Packet_v0.1.4.md). The proposed registry tuple is a conflict/lookup key, not a ProducerId. Semantic authority identity/version, ProducerId, producer implementation version, schema identity/version, subject/scope, ProducerResultId and PublicationGenerationId remain separate. D09 accepted producer fields and semantic_authority_refs control. Immutable built-in compiler-core registry is Proposed only; no API, plugin ABI or implementation is approved. Compiler remains 1/10 (10%); Gate A/B Open.
