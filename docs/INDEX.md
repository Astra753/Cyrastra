# Cyrastra Documentation Index

**Snapshot:** 2026-12-30  
**Repository branch:** `develop`  
**Purpose:** one navigation point for contributors and AI agents. The canonical registry remains authoritative for document identity, provenance, and status.

## Start here

1. [AI Agent Onboarding and Operating Contract](../AGENTS.md) — mandatory project context, accepted language profile, dependency rules, branch policy and workflow.
2. [Project Roadmap](RoadmapCyrastra.md) — architecture, dependency order, phases and exit criteria.
3. [Compiler Progress](Cyrastra_Compiler_Progress.md) — verified implementation milestones.
4. [Project History](CyrastraHistory.md) — chronological decisions and changes.
5. [Project Memory](Cyrastra_Project_Memory.md) — portable working context; non-normative.
6. [Canonical Document Registry](Cyrastra_Document_Registry.md) — 106 Canonical IDs, source provenance and status taxonomy.
7. [Source Verification Matrix](Cyrastra_Source_Verification_Matrix.md) — original-source completeness and provenance status.
8. [Full Project Audit](audits/Cyrastra_End_to_End_Audit_2026-12-26.md) — repository, architecture, implementation and documentation audit.
9. [Dependency Audit](dependencies/Cyrastra_Dependency_Audit_2026-12-26.md) — line-by-line build, toolchain and code dependency review.
10. [Gate A/B Closure Readiness Audit](audits/Cyrastra_Gate_A_B_Closure_Readiness_Audit_2026-12-30.md) — accepted ICP-1 decisions versus remaining implementation/evidence blockers.

## Current normative and decision authority

| Area | Canonical/current document | Boundary |
|---|---|---|
| Bounded ICP-1 source language | [Specification v0.40.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.40.0.md) | First source-to-object slice only; Gate A/B remain open |
| Lexical profile | [LEX-001](decisions/CYR-DEC-P1-01-LEX-001_ICP1_Lexical_Profile_v0.1.0.md) | ASCII bytes, identifiers, keywords, whitespace, token inventory and fail-fast behavior |
| Concrete grammar | [GRAMMAR-001](decisions/CYR-DEC-P1-01-GRAMMAR-001_ICP1_Concrete_Grammar_and_Parse_Boundary_v0.1.0.md) | Accepted ICP-1 grammar; not full Cyrastra grammar |
| D09 proof subjects | [D09 proof scope](decisions/CYR-DEC-P1-01-D09-PROOF-SCOPE-001_ICP1_Place_and_Cleanup_Proof_Scope_v0.2.0.md) | Separate Place and Cleanup proof families |
| D09 logical evidence | [D09 evidence schema v0.3.0](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.3.0.md) | Logical contract accepted; concrete APIs/encoding/issuance remain open |
| D11 type identity | [D11 type identity decision](decisions/CYR-DEC-P1-01-D11-TYPE-IDENTITY-001_ICP1_Type_Identity_and_Mapping_Entry_v0.1.0.md) and [IR type entity decision](decisions/CYR-DEC-P1-01-IR-TYPE-ENTITY-001_ICP1_IR_Type_Entity_Handle_and_Module_Local_Table_v0.1.0.md) | Stable logical identity is distinct from module-local TypeId |
| D12 target ABI | [Windows x64 ABI route](decisions/CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001_ICP1_Windows_x64_ABI_and_ABI_only_Route_v0.1.0.md) | Bounded ICP-1 ABI-only route; not full ABI closure |
| GA-16 diagnostics | [Diagnostic codes/coordinates decision](decisions/CYR-DEC-GA16-DIAGNOSTIC-CODES-001_ICP1_Public_Codes_Byte_Coordinates_and_Cycle_Grouping_v0.1.0.md) | ICP-1 public code and coordinate rules; presentation subcontracts remain open |
| Compiler session / graph scope | [CYR-DOC-0086 v0.8](specifications/CYR-DOC-0086_Compiler_Context_Compilation_Session_Multi_Project_Compilation_v0.8.md) and [SESSION-006 ICP-1 decision](decisions/CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001_P1-01_Graph_NonApplicability_v0.1.0.md) | Single-file ICP-1 needs no project/package graph; frontend fact dependency closure remains mandatory; general multi-project graph model remains open |
| Frontend fact lifecycle | [FRONT-005/018 closure audit](audits/Cyrastra_FRONT005_FRONT018_Producer_Result_and_Transactional_Closure_Audit_2026-12-30.md), [owner packet v0.1.4](specifications/Cyrastra_Gate_B_Frontend_Fact_Lifecycle_Owner_Resolution_Packet_v0.1.4.md) and [Conformance Matrix v0.2.55](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.55.md) | Accepted D09/VLU invariants reconciled; generic FRONT-005 hosting contract remains Proposed; 397 blocked fixtures; P1-VER-087 aligned with accepted D09 state model; FRONT-018 obligations remain separate |
| ICP-1 semantic producer applicability | [Producer applicability audit](audits/Cyrastra_ICP1_Semantic_Fact_Producer_Applicability_Audit_2026-12-30.md) and [Conformance Matrix v0.2.53](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.53.md) | Narrows required producers to accepted ICP-1 profile while retaining both independent D09 proofs; concrete FRONT-005 interfaces remain Open |

Always verify decision status and current cross-reconciliation in the canonical specification, Registry and latest History before implementation.

## Repository layout

| Path | Purpose |
|---|---|
| `include/cyrastra/` | C++ bootstrap interfaces |
| `src/` | Implemented Stage 0 support code and skeleton driver |
| `tests/unit/` | GoogleTest unit tests for bootstrap substrate |
| `tests/toolchain/` | LLVM C++ link smoke and hand-authored LLVM IR / COFF fixtures |
| `tests/cmake/` | CMake/Windows toolchain inventory and configuration checks |
| `.github/workflows/` | Stage 0, COFF, documentation and dependency experiment workflows |
| `docs/specifications/` | Versioned language, frontend, IR, ABI and other specifications |
| `docs/decisions/` | Accepted owner decisions and decision addenda |
| `docs/audits/` | Cross-spec and implementation audits |
| `docs/dependencies/` | Dependency and toolchain audits |
| `docs/archive/` | Reserved for explicitly historical material; do not move files here without provenance/link migration |

## Documentation corpus snapshot

The current verified Git tree contains 515 tracked files, including 456 under `docs/`:

- 176 documents directly under `docs/`;
- 233 under `docs/specifications/`;
- 32 under `docs/decisions/`;
- 14 under `docs/audits/`;
- 1 under `docs/dependencies/`.

The large root-level document collection is retained for now because mass relocation would risk breaking hundreds of relative links, registry references and provenance records. Use this index and the Registry rather than browsing filenames manually. A later move must be automated, link-checked and performed as a dedicated migration.

The older [Project Document Index (2026-12-22)](Cyrastra_Project_Document_Index_2026-12-22.md) is a historical navigation snapshot; it is not a complete current file inventory.

## Status rules

- **Documented** does not mean accepted.
- **Proposed / Draft** is not implementation authority.
- **Accepted** applies only to the stated scope.
- **Implemented** requires source code.
- **Tested / Verified** requires reproducible test evidence.
- **Blocked** scenarios are test designs, not passing tests.
- **Unverified / Partial / Missing / Lost** describe source provenance, not design or implementation status.

## Working order

Read [AGENTS.md](../AGENTS.md), then the current Roadmap and Progress dashboard. For a language change, inspect the relevant accepted decision and current ICP-1 specification. For a compiler implementation change, trace source, IR, ABI, target, dependency, test and invalidation contracts before editing code. Update the Registry, Roadmap and History when the change affects canonical authority or project status.


- [Frontend Fact Lifecycle Owner Resolution Packet v0.1.4](specifications/Cyrastra_Gate_B_Frontend_Fact_Lifecycle_Owner_Resolution_Packet_v0.1.4.md) — proposed registry identity and implementation-shape clarification.
