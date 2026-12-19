# Cyrastra

**Cyrastra** is an open-source programming-language project focused on performance, safety, and a clean, readable design.

> **Implementation status:** the checked-out repository contains documentation only. No compiler, runtime, executable test suite, or reproducible build is established. Architectural directions below are not all accepted language contracts.

## Project directions

- Performance is the primary goal.
- Hybrid static/inferred typing is a direction; its normative rules remain to be reconciled.
- Ownership and borrowing are intended memory-safety directions. Hybrid GC is a project direction, but its roots, safepoints, barriers, movement, and ownership interaction are not specified sufficiently for implementation.
- LLVM is the selected first-backend direction; no LLVM toolchain/profile is pinned in this repository snapshot.
- Static generics, Result-based errors, and self-hosting are longer-term directions, not implemented features.

## Repository structure (checked-out snapshot)

```text
Cyrastra/
├── .github/                         # Pull request template; no CI workflows
├── docs/
│   ├── CyrastraHistory.md            # Project context and history
│   ├── Cyrastra_Document_Registry.md # Registry in this checkout
│   ├── Cyrastra_Final_Documents.md   # Archived/summarized documentation corpus
│   ├── Cyrastra_Independent_Repository_Audit_2026-12-19.md
│   ├── Cyrastra_Technical_Architecture_Review_2026-12-19.md
│   └── RoadmapCyrastra.md
├── CONTRIBUTING.md
└── README.md
```

Standalone v0.2 drafts and source-verification/recovery documents are present on open PR #4, not in this checked-out tree. The registry here has 101 records; do not describe the 106-record expanded state as current until the relevant changes are reviewed and integrated.

## Current status

Cyrastra remains in design and audit. No source-to-executable vertical slice or automated compiler tests have been verified. The next engineering milestone is a deliberately small synchronous scalar compiler, after selecting a minimal language subset, IR verifier profile, and one target/toolchain configuration.

- [Independent repository audit](docs/Cyrastra_Independent_Repository_Audit_2026-12-19.md)
- [Technical architecture review and implementation task map](docs/Cyrastra_Technical_Architecture_Review_2026-12-19.md)
- [Project history](docs/CyrastraHistory.md)
- [Document registry](docs/Cyrastra_Document_Registry.md)
- [Archived documentation corpus](docs/Cyrastra_Final_Documents.md)
- [Development roadmap](docs/RoadmapCyrastra.md)

## License

A license has not yet been selected.
