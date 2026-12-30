# Cyrastra

**Cyrastra** is a programming-language project focused on performance, safety, and modern language design.

> **Implementation status (2026-12-30):** the C++20/CMake/LLVM bootstrap infrastructure and foundational compiler-support components are implemented and pass Stage 0 CI. The bounded ICP-1 lexical profile and grammar are accepted within their scope, but Gate A/B remain open and Cyrastra source compilation is not implemented yet: the Stage 0 source manager now exposes accepted one-based source-byte coordinates, but there is still no Lexer/Parser, typed source frontend, Cyrastra IR lowering, or native executable pipeline.

## Start here

- [AI agent onboarding contract](AGENTS.md) — mandatory context and operating rules for any AI agent.
- [Documentation index](docs/INDEX.md) — current navigation for specifications, decisions, audits and project status.

## Compiler progress

**Verified compiler milestones: 1 / 10 (10%)**

`🟩⬜⬜⬜⬜⬜⬜⬜⬜⬜`

The completed milestone is bootstrap infrastructure only. It must not be interpreted as a working Cyrastra compiler.

- [Compiler progress dashboard](docs/Cyrastra_Compiler_Progress.md) — verified progress line, current baseline, full remaining task list and milestone exit criteria.
- [Project roadmap](docs/RoadmapCyrastra.md) — architecture, dependencies and long-term project phases.
- [Project history](docs/CyrastraHistory.md) — chronological decisions and changes.
- [End-to-end audit (2026-12-26)](docs/audits/Cyrastra_End_to_End_Audit_2026-12-26.md).
- [Dependency audit (2026-12-26)](docs/dependencies/Cyrastra_Dependency_Audit_2026-12-26.md).
- [Gate A/B closure-readiness audit (2026-12-30)](docs/audits/Cyrastra_Gate_A_B_Closure_Readiness_Audit_2026-12-30.md).

## Project goals

- High performance.
- Hybrid static and inferred typing.
- Ownership-based memory management with a hybrid garbage collection model.
- Clean and readable syntax.
- LLVM-based compiler backend.
- Static generics.
- Result-based error handling.
- Simplified references and memory management.
- Long-term goal: self-hosting compiler.

## Repository structure

```text
Cyrastra/
├── .github/                 # workflows and contribution templates
├── docs/
│   ├── specifications/      # standalone specification drafts
│   ├── Cyrastra_Compiler_Progress.md
│   ├── RoadmapCyrastra.md
│   ├── Cyrastra_End_to_End_Project_Audit_2026-12-21.md
│   ├── Cyrastra_Document_Registry.md
│   └── Cyrastra_Project_Memory.md
├── include/cyrastra/        # compiler infrastructure interfaces
├── src/                     # bootstrap/compiler infrastructure
├── tests/                   # unit and integration tests
├── CMakeLists.txt
├── CONTRIBUTING.md
├── README.md
└── SECURITY.md
```

## Current verified baseline

- C++20 and CMake bootstrap project.
- LLVM 23.1.7 integration and C++ link smoke test.
- Source manager, source identities, source-span validation and one-based source-byte coordinate lookup.
- Name interning and identity isolation.
- AST context, node identity epochs, child edges and graph verification.
- Frontend invocation/session ownership foundations.
- Structured diagnostics and source provenance validation.
- Unit and integration tests for these infrastructure components.

Stage 0 CI #116 passed, and run #118 revalidated the unchanged code: https://github.com/Astra753/Cyrastra/actions/runs/51065278888

## Not implemented yet

- Cyrastra Lexer and Parser.
- Source-to-AST and typed semantic pipeline.
- Cyrastra IR and verifier.
- Cyrastra-to-LLVM lowering and COFF object emission.
- Runtime, entry point and executable linking.
- Complete `cyrastra` build workflow and incremental cache.
- Self-hosting compiler.

## Documentation

- [Compiler Progress Dashboard](docs/Cyrastra_Compiler_Progress.md)
- [Gate A Source Grammar and Semantic Authority Audit](docs/Cyrastra_Gate_A_Source_Grammar_and_Semantic_Authority_Audit_2026-12-22.md) — why the first Lexer/Parser implementation remains blocked and what must be approved first.
- [Project Philosophy and Positioning](docs/Cyrastra_Philosophy_and_Positioning.md)
- [Short Language Overview](docs/Cyrastra_Language_Overview.md)
- [End-to-End Project Audit](docs/Cyrastra_End_to_End_Project_Audit_2026-12-21.md)
- [Full Project Audit (2026-12-22)](docs/Cyrastra_Full_Project_Audit_2026-12-22.md) — current repository, architecture, decisions, code and CI status.
- [Complete Project Document Index](docs/Cyrastra_Project_Document_Index_2026-12-22.md) — navigation for all Markdown files under `docs/`.
- [P1-01 Owner Decision Packet](docs/Cyrastra_P1_01_Owner_Decision_Packet_2026-12-22.md) — canonical Gate A/B decision navigation.
- [Gate B P1-01 Decision-ID Scope Audit](docs/Cyrastra_Gate_B_P1_01_Decision_ID_Scope_and_Readiness_Audit_2026-12-22.md) — applicability of Gate B decisions to the first slice.
- [Project Memory and Working Context](docs/Cyrastra_Project_Memory.md)
- [Canonical Document Registry](docs/Cyrastra_Document_Registry.md)
- [Project History](docs/CyrastraHistory.md)
- [Documentation Continuity Policy](docs/Cyrastra_Documentation_Continuity_Policy.md)
- [Project-Wide Audit](docs/Cyrastra_Project_Wide_Audit.md)
- [Technical Architecture Review](docs/Cyrastra_Technical_Architecture_Review_2026-12-19.md)
- [Specification Recovery Plan](docs/Cyrastra_Specification_Recovery_Plan.md)
- [Source Verification Matrix](docs/Cyrastra_Source_Verification_Matrix.md)
- [Specifications](docs/specifications/)
- [Final Documents](docs/Cyrastra_Final_Documents.md)
- [Smart Passing Architecture Audit](docs/Smart_Passing_Architecture_Audit.md)
- [Smart Passing Technical Register](docs/Smart_Passing_Technical_Register.md)

## Contributing and project policies

- [Contributing Guide](CONTRIBUTING.md)
- [Security Policy](SECURITY.md)
- [Open Source Project Readiness](docs/Cyrastra_Open_Source_Project_Readiness.md)

Documentation changes are checked by the GitHub Actions workflow in `.github/workflows/docs-check.yml`.

## License

A license has not yet been selected. Until a license is added, do not assume that the repository contents are available for reuse under an open-source license.
