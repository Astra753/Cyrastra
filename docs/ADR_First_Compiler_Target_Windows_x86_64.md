# ADR — First compiler target: Windows x86-64

**Status:** Accepted for the first target platform and ABI family; toolchain details remain Open  
**Date:** 2026-12-21  
**Decision owner:** Project owner  
**Branch:** `develop`

## Context

The first compiler vertical slice requires one concrete target profile before LLVM object emission and ABI conformance can be implemented. The project owner selected **Windows** from the previously presented Windows x86-64 and Linux x86-64 alternatives. The alternatives were both x86-64, so this decision selects Windows x86-64 as the initial target.

This decision is intentionally narrower than a claim of general Windows support. It establishes the initial architecture, object format and ABI family. It does not settle the linker, Windows SDK version, LLVM release, deployment baseline, runtime, executable entry point or distribution model.

## Decision

The first Cyrastra compiler target is:

| Property | Decision |
|---|---|
| Operating system | Windows |
| Architecture | x86-64 (AMD64) |
| LLVM target triple | `x86_64-pc-windows-msvc` |
| Object format | COFF |
| Calling convention / ABI family | Microsoft x64 ABI |
| LLVM backend | LLVM, using its Windows x86-64 target |
| First milestone output | Windows x86-64 COFF object file |

The target profile is the initial implementation and conformance target. It is not a promise that every Windows version, architecture, ABI, or toolchain is supported.

## Explicitly unresolved

The following must be selected and tested before the target profile is considered fully pinned:

1. Exact LLVM version and distribution.
2. Linker choice and supported version (for example, MSVC linker or LLVM `lld-link`).
3. Windows SDK version and required components.
4. Supported Windows deployment baseline.
5. Exact LLVM data layout, obtained from the selected LLVM target configuration and checked into target conformance evidence rather than copied from an unverified source.
6. Symbol naming/linkage policy and any language-specific ABI restrictions.
7. CI runner image and reproducible installation/pinning strategy.

Do not silently treat an installed Visual Studio, Build Tools, SDK or LLVM version as the project's pinned toolchain.

## Consequences

- Target-specific object emission and ABI tests should be designed for Windows x86-64 first.
- The CI plan must add a Windows runner for compiler tests; the existing documentation-only Ubuntu workflow is not evidence of Windows compiler support.
- The compile-to-object milestone remains separate from executable linking and the Cyrastra process-entry/Runtime contract.
- Other targets, including Linux x86-64, remain future targets and require their own explicit profiles and conformance suites.
- Source-language semantics and grammar decisions remain independent; this ADR does not approve syntax, integer arithmetic, control flow, ownership rules or runtime behavior.

## Acceptance evidence

This ADR's platform decision is accepted by the project owner. The target profile is implementation-ready only after the unresolved toolchain items above are pinned and CI can emit and inspect a valid COFF object with the expected ABI metadata.

## Toolchain follow-up

The candidate toolchain is tracked separately in [Proposed Windows x86-64 toolchain profile](Proposed_Windows_x86_64_Toolchain_Profile.md). That document is Draft / Proposed and does not change this ADR's accepted platform decision. LLVM/MSVC/SDK versions, linker, deployment baseline and CI provisioning remain unaccepted until their evidence gates pass.

## References

- [Bounded Compiler Vertical Slice Proposal](Cyrastra_Bounded_Compiler_Vertical_Slice_Proposal.md)
- [First Vertical Slice Reconciliation Audit](Cyrastra_First_Vertical_Slice_Reconciliation_Audit_2026-12-21.md)
- [Roadmap](RoadmapCyrastra.md)
