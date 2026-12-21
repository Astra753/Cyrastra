# Cyrastra

**Cyrastra** is a public programming-language project focused on performance, safety, and modern language design.

> The project is currently in the specification and planning stage. The compiler and runtime are not yet implemented.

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
│   ├── Cyrastra_Language_Overview.md
│   ├── Cyrastra_End_to_End_Project_Audit_2026-12-21.md
│   ├── Cyrastra_Document_Registry.md
│   ├── Cyrastra_Project_Memory.md
│   └── RoadmapCyrastra.md
├── CONTRIBUTING.md
├── README.md
└── SECURITY.md
```

## Development status

Cyrastra is under active design. Architecture, language specifications, and the development roadmap are being organized before implementation begins.

See the [project roadmap](docs/RoadmapCyrastra.md) for planned work and priorities.

## Documentation

- [Project Philosophy and Positioning](docs/Cyrastra_Philosophy_and_Positioning.md) — why Cyrastra exists, its design pillars, and intended differentiators.
- [Short Language Overview](docs/Cyrastra_Language_Overview.md) — concise description of the intended language and current implementation status.
- [End-to-End Project Audit](docs/Cyrastra_End_to_End_Project_Audit_2026-12-21.md) — repository-wide findings, dependencies, and remaining blockers.
- [Project Memory and Working Context](docs/Cyrastra_Project_Memory.md) — concise project context, design direction, status distinctions, and required workflow.
- [Canonical Document Registry](docs/Cyrastra_Document_Registry.md) — document IDs and separate source/design/implementation status.
- [Project History](docs/CyrastraHistory.md)
- [Documentation Continuity Policy](docs/Cyrastra_Documentation_Continuity_Policy.md)
- [Project-Wide Audit](docs/Cyrastra_Project_Wide_Audit.md)
- [Independent Repository Audit Checkpoint](docs/Cyrastra_Independent_Repository_Audit_2026-12-19.md) — historical repository-state audit with a current-state reconciliation.
- [Technical Architecture Review](docs/Cyrastra_Technical_Architecture_Review_2026-12-19.md) — cross-layer compiler architecture findings and implementation task map.
- [Specification Recovery Plan](docs/Cyrastra_Specification_Recovery_Plan.md)
- [Source Verification Matrix](docs/Cyrastra_Source_Verification_Matrix.md)
- [Specifications](docs/specifications/)
- [Final Documents](docs/Cyrastra_Final_Documents.md)
- [Development Roadmap](docs/RoadmapCyrastra.md)
- [Smart Passing Architecture Audit](docs/Smart_Passing_Architecture_Audit.md)
- [Smart Passing Technical Register](docs/Smart_Passing_Technical_Register.md)
- [Pull Request Integration Review](docs/Cyrastra_PR_Integration_Review_2026-12-21.md)

## Contributing and project policies

- [Contributing Guide](CONTRIBUTING.md)
- [Security Policy](SECURITY.md)
- [Open Source Project Readiness](docs/Cyrastra_Open_Source_Project_Readiness.md)

Documentation changes are checked by the GitHub Actions workflow in `.github/workflows/docs-check.yml`.

## License

A license has not yet been selected. Until a license is added, do not assume that the repository contents are available for reuse under an open-source license.
