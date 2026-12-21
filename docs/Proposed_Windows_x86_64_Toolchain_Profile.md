# Proposed Windows x86-64 toolchain profile

**Status:** Draft / Proposed — not owner-approved or implementation-pinned  
**Evidence checked:** 2026-12-21  
**Branch:** `develop`  
**Scope:** Build-host and native toolchain candidates for the first Windows x86-64 compiler target.

## 1. Executive recommendation

Use the following as the candidate baseline for a reproducible Windows compiler toolchain:

| Component | Proposed candidate | Status |
|---|---|---|
| LLVM toolchain | LLVM 23.1.7, official Windows x64 package | Proposed |
| MSVC toolset | MSVC Build Tools 14.52, candidate exact version 14.52.37029 | Proposed |
| Windows SDK | Windows SDK 10.0.26100.9457; target SDK family 26100 | Proposed |
| GitHub Actions host | `windows-2025` | Proposed; hosted image is mutable |
| Linker | Compare `lld-link` and MSVC `link.exe`; do not choose before object/link tests | Open |
| Deployment baseline | Separate decision; not implied by SDK or CI host | Open |

This is a candidate, not an accepted toolchain contract. The target platform/ABI family remains accepted by [ADR — First compiler target: Windows x86-64](ADR_First_Compiler_Target_Windows_x86_64.md). The dependencies must be staged: P1-01 object emission needs LLVM only; MSVC/SDK/linker are later P1-03 executable-link dependencies. See [Windows x86-64 COFF conformance plan](Windows_x86_64_COFF_Conformance_Plan.md).

## 2. LLVM release selection: use 23.1.7 for the first Windows x64 package

LLVM 23.1.8 is the newest stable release observed on the evidence date, but its GitHub release page lists Windows ARM64 packages and does not list a Windows x64 installer/archive. The LLVM 23.1.7 release page does list Windows x64 installer and archive packages. Therefore, **23.1.7 is the latest verified official Windows x64 binary candidate in this review**.

Do not silently substitute LLVM 23.1.8 source or an unofficial third-party Windows build. Re-evaluate the pin when the LLVM project publishes an official 23.1.8 Windows x64 package, or when Cyrastra deliberately adopts a project-built LLVM distribution.

Use the official signed release package and verify its publisher signature/attestation before accepting it into CI. Prefer the `clang+llvm` archive if the compiler links against LLVM libraries or needs development tools; the `LLVM-*.msi` package is intended as a toolchain installation. Confirm the exact package contents before selecting the artifact.

Evidence:
- [LLVM 23.1.8 release](https://github.com/llvm/llvm-project/releases/tag/llvmorg-23.1.8)
- [LLVM 23.1.7 release](https://github.com/llvm/llvm-project/releases/tag/llvmorg-23.1.7)
- [LLVM 23.1.8 announcement](https://discourse.llvm.org/t/llvm-23-1-8-released/93199)
- [LLVM package and signature guidance](https://github.com/llvm/llvm-project/releases)

## 3. MSVC toolset candidate

Microsoft documents MSVC Build Tools 14.52 as an LTS release shipped with Visual Studio 2026 18.12 / LTSC 18.11. The current GitHub Actions Windows Server 2025 image inventory lists MSVC 14.52.37029.

Candidate:
- Toolset feature band: 14.52 (LTS).
- Candidate exact compiler/linker build: 14.52.37029.
- CI must print and validate `cl.exe`, `link.exe`, and `lib.exe` versions rather than trusting the runner label.

Evidence:
- [What's new for MSVC Build Tools 14.52](https://learn.microsoft.com/en-us/cpp/overview/what-s-new-for-msvc)
- [Install MSVC Build Tools](https://learn.microsoft.com/en-us/cpp/overview/acquire-msvc)
- [GitHub Actions Windows Server 2025 image inventory](https://github.com/actions/runner-images/blob/main/images/windows/Windows2025-Readme.md)

## 4. Windows SDK candidate

The Windows SDK documentation identifies the 26100 family as supported. The current servicing release observed in the official download page is 10.0.26100.9457. The Windows Server 2025 Actions image inventory lists SDK 10.0.26100.0 as installed.

Candidate:
- SDK family / API baseline: 10.0.26100.
- Servicing package candidate: 10.0.26100.9457.
- CI should assert the selected SDK directory and version. If the exact servicing package cannot be provisioned reproducibly, record the actual SDK package and installer digest; do not silently use whichever SDK happens to be preinstalled.

The Windows SDK version does **not** by itself set Cyrastra's minimum supported Windows version. That deployment baseline remains Open.

Evidence:
- [Windows SDK overview and support status](https://learn.microsoft.com/en-us/windows/apps/windows-sdk)
- [Windows SDK version-specific downloads](https://learn.microsoft.com/en-us/windows/apps/windows-sdk/downloads)
- [GitHub Actions Windows Server 2025 image inventory](https://github.com/actions/runner-images/blob/main/images/windows/Windows2025-Readme.md)

## 5. Linker decision remains open

Evaluate both candidates against the same minimal COFF fixtures:

1. LLVM `lld-link`.
2. Microsoft `link.exe`.

Required evidence before choosing:
- COFF machine type is AMD64.
- Correct symbol decoration and external linkage.
- Correct import/export behavior where relevant.
- Relocation handling for every relocation kind emitted by the supported LLVM lowering.
- Deterministic diagnostics for unresolved symbols and incompatible objects.
- Ability to consume the selected Windows SDK and MSVC runtime/import libraries for the later executable milestone.
- Reproducible clean build and CI installation.

Do not introduce a dependency on MSVC's linker merely because MSVC libraries are required; conversely, do not assume `lld-link` is a drop-in replacement for every future runtime/link scenario without tests.

## 6. CI strategy

The Windows CI plan is split by milestone:

**P1-01 object-only job:** use a Windows Server 2025 hosted runner candidate; install the exact LLVM Windows x64 package, verify its signature/attestation, emit COFF from a minimal LLVM IR fixture, inspect machine type/sections/symbols and preserve tool-version output. MSVC and the Windows SDK are not prerequisites for this object-only fixture.

**P1-03 executable-link job:** initialize the selected MSVC environment, assert compiler/linker/SDK versions, link against the selected SDK/runtime libraries, and run executable startup/shutdown tests.

Hosted runner images are updated over time, so the label alone is not a complete reproducibility guarantee. The detailed P1-01 fixture and assertions are in [Windows x86-64 COFF conformance plan](Windows_x86_64_COFF_Conformance_Plan.md).

Do not add a nominal Windows compiler job before there is an actual compiler/object fixture to test. The existing documentation workflow remains documentation-only.

## 7. Decisions still required

| ID | Decision | Current status |
|---|---|---|
| WTP-01 | LLVM 23.1.7 official Windows x64 package | Proposed; verify exact asset, signature and package contents |
| WTP-02 | MSVC 14.52 / 14.52.37029 | Proposed; confirm exact installability and runtime compatibility |
| WTP-03 | Windows SDK 10.0.26100.9457 | Proposed; confirm exact installer and CI provisioning |
| WTP-04 | `lld-link` versus `link.exe` | Open; require comparative object/link tests |
| WTP-05 | Windows deployment baseline | Open; must not be inferred from SDK/runner |
| WTP-06 | CI runner image and pinning model | Proposed `windows-2025`; exact reproducibility strategy Open |
| WTP-07 | LLVM package format and verified digest | Open; decide MSI versus development archive after confirming contents |

## 8. Acceptance gate

This proposal becomes an accepted toolchain ADR only after:
- the owner approves the exact LLVM, MSVC and SDK candidates;
- official package URLs and signature/attestation verification are recorded;
- the linker is selected using conformance evidence;
- the deployment baseline is separately decided;
- a Windows CI proof emits and inspects a valid AMD64 COFF object;
- the exact tool versions are captured in CI evidence.

Until then, target platform selection is Accepted, but toolchain selection remains Draft / Proposed.
