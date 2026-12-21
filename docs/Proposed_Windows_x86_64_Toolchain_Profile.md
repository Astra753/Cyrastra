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

**Exact archive candidate:** `clang+llvm-23.1.7-x86_64-pc-windows-msvc.tar.zst` (262 MB; SHA-256 `525654af41500b4ead89a02f1657d23fc1351ffb3950a936155fd19bf77c5322`). The matching `.sig` and `.jsonl` assets are published alongside it. The xz equivalent is 860 MB with SHA-256 `3e54d03209f260e806a303304766ce1c8451b931f846fbfb94938416c632eac0`; it also has matching signature and attestation assets. Prefer zstd for CI transfer size, provided the runner's extraction tool is explicitly checked; otherwise use xz. The `clang+llvm` archive is the correct package family if Cyrastra links against LLVM libraries or needs development headers/tools; the Windows `LLVM-*.msi` is the lighter toolchain-installation path and is not the assumed developer-library distribution. These hashes are release metadata. The first successful Windows CI run (#3) independently verified the downloaded zstd archive against the pinned SHA-256 and validated the official LLVM provenance bundle with `gh attestation verify --repo llvm/llvm-project <archive> --bundle <bundle>`. The archive required Zstandard long-window decoding (`--long=30`); extraction and tool startup then succeeded. Evidence: [Windows COFF smoke run #3](https://github.com/Astra753/Cyrastra/actions/runs/50897575309), commit `caba367b734bb0a86deb4426b540e9636e3865c5`.

Evidence:
- [LLVM 23.1.8 release](https://github.com/llvm/llvm-project/releases/tag/llvmorg-23.1.8)
- [LLVM 23.1.7 release and exact Windows x64 assets, hashes, signatures and attestation bundles](https://github.com/llvm/llvm-project/releases/tag/llvmorg-23.1.7)
- [LLVM 23.1.8 announcement](https://discourse.llvm.org/t/llvm-23-1-8-released/93199)
- [LLVM package and signature guidance](https://github.com/llvm/llvm-project/releases)

## 3. MSVC toolset candidate

Microsoft documents MSVC Build Tools 14.52 as an LTS release shipped with Visual Studio 2026 18.12 / LTSC 18.11. The current GitHub Actions Windows Server 2025 image inventory lists MSVC 14.52.37029.

Candidate:
- Toolset feature band: 14.52 (LTS).
- Candidate exact compiler/linker build: 14.52.37029.
- CI must print and validate `cl.exe`, `link.exe`, and `lib.exe` versions rather than trusting the runner label.

Evidence:
- [Microsoft LINK command-line reference](https://learn.microsoft.com/en-us/cpp/build/reference/linking)
- [What's new for MSVC Build Tools 14.52](https://learn.microsoft.com/en-us/cpp/overview/what-s-new-for-msvc)
- [Install MSVC Build Tools](https://learn.microsoft.com/en-us/cpp/overview/acquire-msvc)
- [GitHub Actions Windows Server 2025 image inventory](https://github.com/actions/runner-images/blob/main/images/windows/Windows2025-Readme.md)

## 4. Windows SDK candidate

The Windows SDK documentation identifies the 26100 family as supported. The current servicing release observed in the official download page is 10.0.26100.9457. The current Windows Server 2025 Actions image inventory snapshot reviewed on 2026-12-21 lists MSVC 14.52.37029, SDK 10.0.26100.0, and LLVM 20.1.8. Therefore the hosted image does **not** supply the proposed LLVM 23.1.7: CI must install the pinned release explicitly and must not accidentally use the preinstalled LLVM. The runner inventory is mutable; record the actual image version and tool versions in each run.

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

**Evidence-based preliminary assessment (not a decision):** LLD's documented Windows COFF implementation accepts almost all MSVC linker command-line options; it supports static `.lib` archives, DLL import libraries, DLL creation, x64 SEH, and PDB generation broadly comparable to `link.exe`. Documented limitations include unsupported niche driver options (for example `/DRIVER`), partial `.def` directive coverage, and no `/DEBUG:FASTLINK`. This makes `lld-link` the natural first candidate to test for a Cyrastra/LLVM-led toolchain, but does not establish compatibility with Cyrastra's future Runtime or every Windows SDK/MSVC library. MSVC `link.exe` remains the reference implementation and may be preferable if a required MSVC-specific feature or library interaction fails under LLD. Microsoft documents `link.exe` as part of the Visual Studio toolchain and expects it to run in the Visual Studio developer environment.

Evidence:
- [LLD Windows support and documented limitations](https://releases.llvm.org/21.1.0/tools/lld/docs/windows_support.html) (versioned documentation; validate against the pinned 23.1.7 binaries)
- [Microsoft LINK command-line reference](https://learn.microsoft.com/en-us/cpp/build/reference/linking)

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

**P1-01 object-only job:** `.github/workflows/windows-coff-smoke.yml` now defines a Windows Server 2025 job. It downloads the official LLVM 23.1.7 x64 `clang+llvm` zstd archive, checks the pinned SHA-256, verifies the published attestation bundle, and runs `tests/toolchain/windows-coff/identity.ll` through `llc`. `verify-coff.ps1` checks AMD64 COFF headers, the function symbol, code section and disassembly, and emits an ARM64 negative fixture to exercise the architecture guard. The workflow and harness completed two consecutive successful CI runs (#3 and #4): archive digest and provenance verification passed, the pinned LLVM tools were extracted and started, and the AMD64 COFF plus ARM64 negative assertions passed in both. See [run #3](https://github.com/Astra753/Cyrastra/actions/runs/50897575309) and [run #4](https://github.com/Astra753/Cyrastra/actions/runs/50897826891). A five-argument direct-call/relocation fixture passed in [run #6](https://github.com/Astra753/Cyrastra/actions/runs/50898138315), including AMD64 COFF symbols and `IMAGE_REL_AMD64_REL32`. The fifth-argument stack-slot lowering assertion passed in [run #8](https://github.com/Astra753/Cyrastra/actions/runs/50898344112). Caller shadow-space/alignment reservation, callee stack offset and RAX return assertions passed in [run #10](https://github.com/Astra753/Cyrastra/actions/runs/50898723221). A six-argument fixture verified two stack-passed integer arguments, outgoing stack slots, the 56-byte caller frame, and the callee's sixth-argument offset in [run #14](https://github.com/Astra753/Cyrastra/actions/runs/50899100493). An additional hand-authored fixture checked undefined external COFF symbol preservation and the associated `IMAGE_REL_AMD64_REL32` relocation; it passed in [CI run #17](https://github.com/Astra753/Cyrastra/actions/runs/50899482038). The global-data fixture then verified writable `.data`, read-only `.rdata`, three external global symbols, section-level 8-byte alignment and `IMAGE_REL_AMD64_ADDR64`; it passed in [CI run #23](https://github.com/Astra753/Cyrastra/actions/runs/50900889125). MSVC and the Windows SDK are not prerequisites for this object-only fixture.

**P1-03 executable-link job:** initialize the selected MSVC environment, assert compiler/linker/SDK versions, link against the selected SDK/runtime libraries, and run executable startup/shutdown tests.

Hosted runner images are updated over time, so the label alone is not a complete reproducibility guarantee. The detailed P1-01 fixture and assertions are in [Windows x86-64 COFF conformance plan](Windows_x86_64_COFF_Conformance_Plan.md).

The current harness includes a global-data fixture that checks writable `.data`, read-only `.rdata`, zero-initialized writable `.bss`, five global/function symbols, section characteristics (including 8-byte alignment), an `IMAGE_REL_AMD64_ADDR64` pointer relocation and a code-to-data `IMAGE_REL_AMD64_REL32` relocation. The extended fixture passed in [CI run #28](https://github.com/Astra753/Cyrastra/actions/runs/50901857786), including LLVM archive SHA-256 and provenance verification. This P1-01 job is a backend/toolchain smoke test only. It does not compile Cyrastra source and must not be reported as a working Cyrastra compiler. The existing documentation workflow remains documentation-only.

## 7. Decisions still required

| ID | Decision | Current status |
|---|---|---|
| WTP-01 | LLVM 23.1.7 official Windows x64 package | Proposed; official zstd archive SHA-256 and provenance verified, package extracted and required LLVM tools started successfully in CI runs #3, #4 and #23 |
| WTP-02 | MSVC 14.52 / 14.52.37029 | Proposed; confirm exact installability and runtime compatibility |
| WTP-03 | Windows SDK 10.0.26100.9457 | Proposed; confirm exact installer and CI provisioning |
| WTP-04 | `lld-link` versus `link.exe` | Open; preliminary test preference is `lld-link`; retain `link.exe` as reference until comparative P1-03 tests pass |
| WTP-05 | Windows deployment baseline | Open; must not be inferred from SDK/runner |
| WTP-06 | CI runner image and pinning model | Proposed `windows-2025`; successful runs #3/#4 observed the Windows Server 2025 x64 hosted image; exact image pinning/reproducibility strategy remains Open |
| WTP-07 | LLVM package format and verified digest | Proposed `clang+llvm` zstd development archive; pinned SHA-256, provenance, extracted layout and required tools were verified in CI runs #3 and #4 |

## 8. Acceptance gate

This proposal becomes an accepted toolchain ADR only after:
- the owner approves the exact LLVM, MSVC and SDK candidates;
- official package URLs and signature/attestation verification are recorded;
- the linker is selected using conformance evidence;
- the deployment baseline is separately decided;
- a Windows CI proof emits and inspects a valid AMD64 COFF object;
- the exact tool versions are captured in CI evidence.

Until then, target platform selection is Accepted, but toolchain selection remains Draft / Proposed.
