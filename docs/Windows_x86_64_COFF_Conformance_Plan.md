# Windows x86-64 COFF backend conformance plan

**Status:** Test fixture and harness implemented; Windows CI workflow added; execution result pending  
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

**Executable harness:** `tests/toolchain/windows-coff/identity.ll` is the input fixture, `tests/toolchain/windows-coff/verify-coff.ps1` performs the object assertions, and `.github/workflows/windows-coff-smoke.yml` provisions LLVM and runs the check on `windows-2025`. The workflow is not yet verified by a completed successful run; until then the assertions are implemented but unproven.

**Candidate package:** `clang+llvm-23.1.7-x86_64-pc-windows-msvc.tar.zst`, SHA-256 `525654af41500b4ead89a02f1657d23fc1351ffb3950a936155fd19bf77c5322`. Verify the downloaded archive against this digest and its LLVM `.sig`/`.jsonl` provenance assets before extraction. The runner's preinstalled LLVM 20.1.8 is not an acceptable substitute for this pin.

1. Run `llc -mtriple=x86_64-pc-windows-msvc -filetype=obj fixture.ll -o fixture.obj` (or invoke the target machine API directly once the Cyrastra backend exists).
2. Inspect with `llvm-readobj --file-headers --sections --symbols fixture.obj`.
3. Inspect disassembly with `llvm-objdump -d fixture.obj`.
4. Record the exact LLVM version and tool hashes in the test log.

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

## 5. Follow-up fixtures

Add these only when the corresponding IR and ABI contracts are approved:

1. Two ordinary functions with a direct call, to inspect call lowering and COFF relocation records.
2. Multiple integer arguments and integer return values, to cover Microsoft x64 argument/return lowering.
3. Boundary signatures, once Cyrastra's supported scalar type set is fixed.
4. External symbol reference, only after symbol visibility and linkage rules are defined.
5. Link-and-run smoke test, only in P1-03 after linker, SDK, Runtime and process-entry contracts are selected.

The first fixture intentionally avoids calling-convention edge cases beyond the basic scalar identity function.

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

P1-01 target smoke test passes when:
- the pinned LLVM toolchain emits a valid AMD64 COFF object from the fixture;
- the inspection assertions above pass;
- the tool versions and object-inspection output are preserved in CI;
- a negative test with a deliberately mismatched target or unsupported object architecture is rejected by the harness;
- the result is repeatable on the selected Windows CI image.

This is backend evidence only. It must not be reported as a working Cyrastra compiler until the source frontend and IR verifier are connected.
