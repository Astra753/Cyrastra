# Windows x86-64 COFF backend conformance plan

**Status:** Identity, five-argument, six-argument, undefined-external-symbol and global-data fixtures passed in CI  
**Date:** 2026-12-21  
**Target:** `x86_64-pc-windows-msvc`  
**Scope:** Validate LLVM object emission independently of the Cyrastra frontend and process runtime.

## 1. Purpose and milestone boundary

This plan defines the first backend smoke/conformance tests for P1-01. It starts from hand-authored LLVM IR so that target code generation and COFF inspection can be validated before the Cyrastra parser, source grammar and frontend are implemented.

The test does **not** prove Cyrastra source-language semantics, frontend correctness, executable linking, Runtime startup, or deployment compatibility.

## 2. Minimal LLVM IR fixture

Use an IR module with the target triple only. Do not hardcode a data layout copied from documentation or another LLVM build; allow the selected LLVM target machine to supply its canonical layout and capture the resulting object metadata as evidence.

Fixture:

```llvm
target triple = "x86_64-pc-windows-msvc"

define i64 @cyrastra_identity(i64 %value) {
entry:
  ret i64 %value
}
```

The fixture deliberately uses only an ordinary function, one 64-bit integer parameter, and a return of that parameter. It does not define a process entry point and does not require the Windows SDK or C Runtime.

## 3. Object emission procedure

Using the pinned LLVM distribution:

**Executable harness:** `tests/toolchain/windows-coff/identity.ll` is the input fixture, `tests/toolchain/windows-coff/verify-coff.ps1` performs the object assertions, and `.github/workflows/windows-coff-smoke.yml` provisions LLVM and runs the check on `windows-2025`. The first two runs passed on Windows Server 2025 x64; see [run #3](https://github.com/Astra753/Cyrastra/actions/runs/50897575309) and [run #4](https://github.com/Astra753/Cyrastra/actions/runs/50897826891).

**Candidate package:** `clang+llvm-23.1.7-x86_64-pc-windows-msvc.tar.zst`, SHA-256 `525654af41500b4ead89a02f1657d23fc1351ffb3950a936155fd19bf77c5322`. Verify the downloaded archive against this digest and its LLVM `.sig`/`.jsonl` provenance assets before extraction. The runner's preinstalled LLVM 20.1.8 is not an acceptable substitute for this pin.

1. Run `llc -mtriple=x86_64-pc-windows-msvc -filetype=obj fixture.ll -o fixture.obj` (or invoke the target machine API directly once the Cyrastra backend exists).
2. Inspect with `llvm-readobj --file-headers --sections --symbols fixture.obj`.
3. Inspect disassembly with `llvm-objdump -d fixture.obj`.
4. Record the exact LLVM version, archive SHA-256 and provenance-verification result in the test log; per-binary hashes remain a possible additional reproducibility check.

The target triple in the module and explicit command-line target must agree. A mismatch should fail the test rather than silently selecting the host target.

## 4. Required assertions

| Area | Expected result |
|---|---|
| File type | COFF relocatable object, not PE executable |
| Machine | AMD64 / x86-64 (`IMAGE_FILE_MACHINE_AMD64`, numeric value `0x8664`) |
| Sections | A code section is present; expected section naming is recorded from the pinned LLVM release |
| Symbol | External function symbol `cyrastra_identity` is present with the expected external/function characteristics |
| Function body | Disassembly represents a function that returns its incoming 64-bit integer argument unchanged |
| Target | Object inspection confirms AMD64; the host machine must not leak into target selection |
| Reproducibility | Repeated clean emission with identical inputs/toolchain produces equivalent object semantics; byte-for-byte identity is measured separately and not assumed |

Do not over-specify section ordering, padding, instruction selection or byte-for-byte output unless the exact LLVM build and codegen flags are pinned. The semantic and object-format assertions are the contract.

## 5. ABI call fixture

`tests/toolchain/windows-coff/abi-calls.ll` now defines two ordinary functions: a five-argument callee that returns its fifth scalar parameter, and a caller that directly invokes it. This exercises the Microsoft x64 integer argument boundary (four register arguments plus a fifth stack-passed argument) and requires a COFF relative-call relocation. The PowerShell harness checks both symbols, AMD64 machine type, `IMAGE_REL_AMD64_REL32`, and caller/callee disassembly. This remains a hand-authored LLVM IR backend test; it does not assert Cyrastra source-language semantics.

The ABI-call fixture passed in [CI run #6](https://github.com/Astra753/Cyrastra/actions/runs/50898138315): both symbols, AMD64 COFF, `IMAGE_REL_AMD64_REL32`, and caller/callee disassembly were confirmed. [Run #8](https://github.com/Astra753/Cyrastra/actions/runs/50898344112) then passed the explicit assertion that the fifth incoming argument is loaded from `0x50(%rsp)` and forwarded to `0x20(%rsp)`. [Run #10](https://github.com/Astra753/Cyrastra/actions/runs/50898723221) passed the stricter checks: caller reserves/restores `0x28` bytes (32-byte shadow space plus 8-byte alignment adjustment), callee loads the fifth argument at `0x28(%rsp)`, and the returned integer is carried through `RAX`.

Further fixtures, only after corresponding contracts are approved:
1. Boundary signatures, once Cyrastra's supported scalar type set is fixed.
2. External symbol references, using hand-authored LLVM IR to verify undefined external symbols and their COFF relocations; this does not decide Cyrastra source-level symbol mangling or visibility rules. The fixture and harness checks passed in [CI run #17](https://github.com/Astra753/Cyrastra/actions/runs/50899482038).
3. Link-and-run smoke test, only in P1-03 after linker, SDK, Runtime and process-entry contracts are selected.

## 5A. Global data, sections and data relocation

The hand-authored `tests/toolchain/windows-coff/global-data.ll` fixture defines a writable 64-bit global, a read-only 64-bit constant, a writable global pointer initialized to the address of the first global, a function that reads the writable global, and a zero-initialized writable global. The PowerShell harness checks AMD64 COFF identity, all five global/function symbols, writable `.data`, read-only `.rdata`, and zero-initialized `.bss`. It verifies section flags and 8-byte section alignment for all three data sections, and checks `IMAGE_REL_AMD64_ADDR64` for the pointer initializer plus `IMAGE_REL_AMD64_REL32` for the function's access to the writable global. This verifies section-level alignment and flags for this fixture, not an independent per-symbol alignment guarantee.

The fixture passed in [CI run #23](https://github.com/Astra753/Cyrastra/actions/runs/50900889125). This tests LLVM object emission and COFF representation only. It does not define Cyrastra global declaration syntax, mutability/constant semantics, data-layout rules, or source-level relocation semantics.

## 6. Toolchain dependencies by milestone

### P1-01 — compile to COFF object

Required:
- Pinned LLVM Windows x64 package containing `llc`, `llvm-readobj` and `llvm-objdump`.
- Windows x64 host/runner, or a separately validated cross-host setup.
- No Windows SDK, MSVC linker or C Runtime is required for this object-only fixture.

### P1-03 — link executable

Additional dependencies:
- Selected linker (`lld-link` or MSVC `link.exe`).

Comparative linker matrix (to execute once a process-entry/runtime fixture is approved):

| Test | `lld-link` | MSVC `link.exe` | Required evidence |
|---|---|---|---|
| Basic AMD64 COFF inputs | Candidate | Reference | Both accept the same compiler-produced objects |
| Direct-call relocations | Candidate | Reference | Correct resolution and relocation handling |
| Static `.lib` libraries | Documented support | Native support | Resolve selected runtime objects |
| Windows DLL import libraries | Documented support | Native support | Import symbols resolve and executable starts |
| Exports / `.def` files | Partial directive coverage documented | Reference behavior | Only required if Cyrastra adopts DLL output |
| Debug information / PDB | PDB support documented; `/DEBUG:FASTLINK` unsupported | Native support | Validate selected debug format and debugger workflow |
| Runtime + SDK integration | Must be tested | Must be tested | Startup, shutdown, exit status, SDK imports and runtime dependencies |
| Failure diagnostics | Must be tested | Must be tested | Stable project-level diagnostics independent of linker wording |

Do not treat LLD's broad command-line compatibility as proof of full MSVC equivalence. If the selected Runtime needs an LLD-unsupported feature, keep MSVC `link.exe` as the executable linker or narrow the Runtime contract before making the choice.
- Pinned Windows SDK headers/import libraries as required by the runtime.
- Selected MSVC runtime libraries/toolset if the chosen Runtime uses them.
- Explicit process entry, startup/shutdown and executable subsystem contracts.

This separation prevents P1-01 from being blocked by SDK/linker decisions that are only needed for executable linking.

## 7. Acceptance gate

P1-01 identity-fixture smoke test passed twice: [run #3](https://github.com/Astra753/Cyrastra/actions/runs/50897575309) and [run #4](https://github.com/Astra753/Cyrastra/actions/runs/50897826891). The five-argument direct-call/relocation fixture passed in [run #6](https://github.com/Astra753/Cyrastra/actions/runs/50898138315). The fifth-argument stack-lowering assertion passed in [run #8](https://github.com/Astra753/Cyrastra/actions/runs/50898344112); shadow space/alignment, callee stack offset and RAX return assertions passed in [run #10](https://github.com/Astra753/Cyrastra/actions/runs/50898723221). The six-argument fixture, which checks two stack-passed arguments and the corresponding caller frame/callee offset, passed in [run #14](https://github.com/Astra753/Cyrastra/actions/runs/50899100493). The new external-symbol fixture checks an undefined external COFF symbol (`IMAGE_SYM_UNDEFINED`, external storage class) and its `IMAGE_REL_AMD64_REL32` relocation. It passed in [CI run #17](https://github.com/Astra753/Cyrastra/actions/runs/50899482038). This confirms object-level external symbol preservation only; it does not select Cyrastra's source-level name mangling, visibility, or final linker policy. The global-data fixture additionally checks writable/read-only section characteristics, section-level 8-byte alignment, global symbol presence, and an AMD64 64-bit address relocation. It passed in [CI run #23](https://github.com/Astra753/Cyrastra/actions/runs/50900889125). The target smoke test acceptance criteria are:
- the pinned LLVM toolchain emits a valid AMD64 COFF object from the fixture;
- the inspection assertions above pass;
- the tool versions and object-inspection output are preserved in CI;
- a negative test with a deliberately mismatched target or unsupported object architecture is rejected by the harness;
- repeated clean runs produce the same passing object-format and architecture assertions on the selected Windows CI image.

This is backend evidence only. It must not be reported as a working Cyrastra compiler until the source frontend and IR verifier are connected.


**P1-01 update (2026-12-22):** The extended global-data fixture passed in [CI run #28](https://github.com/Astra753/Cyrastra/actions/runs/50901857786). Verified five symbols, `.data` initialized writable storage, `.rdata` initialized read-only storage, `.bss` zero-initialized writable storage, 8-byte section alignment, `IMAGE_REL_AMD64_ADDR64` pointer relocation, and code-to-data `IMAGE_REL_AMD64_REL32`. LLVM 23.1.7 SHA-256 and release provenance verification also passed. This remains hand-authored LLVM IR/COFF backend evidence, not Cyrastra frontend or compiler implementation.