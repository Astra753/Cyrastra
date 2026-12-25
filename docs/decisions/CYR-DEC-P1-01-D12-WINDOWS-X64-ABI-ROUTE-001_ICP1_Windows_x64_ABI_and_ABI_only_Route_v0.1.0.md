# Cyrastra — ICP-1 D12 Windows x64 ABI Profile and ABI-Only Route

**Decision ID:** CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001  
**Date:** 2026-12-25  
**Authority:** Project technical decision under the owner's explicit delegation to accept verified, bounded engineering decisions  
**Scope:** GA-05 D12; ICP-1/P1-01 only  
**Status:** Accepted bounded Windows x64 ABI profile and explicit ABI-only route; implementation, LLVM backend validation and executable conformance remain Open  
**Branch:** develop

## 1. Decision

Accepted for ICP-1/P1-01:

1. the versioned project ABI profile identity and target descriptor below;
2. the Microsoft x64 physical classification for the exact LogicalIRTypeId accepted by CYR-DEC-P1-01-D11-TYPE-IDENTITY-001;
3. LLVM i64 as the backend carrier for that logical signed-64 type, while retaining source/logical signedness identity outside the signless carrier;
4. an explicit **ABI-only route** for every admitted ICP-1 direct-call argument and ordinary call result;
5. rejection of the no-call route, because direct same-unit calls are an accepted part of the ICP-1 grammar and semantics.

The ABI-only route is an explicit bounded decision, not an implicit fallback. Smart Passing is not invoked for ICP-1's plain Int64 argument/result boundaries because no additional semantic-to-physical strategy choice exists after the source/logical value contract and ABI classifier are fixed.

## 2. Versioned project ABI profile

| Field | Accepted value |
|---|---|
| Project ABI Profile ID | cyrastra.windows-x86_64.microsoft-x64.int64.v1 |
| Profile version | 1 |
| Target triple | x86_64-pc-windows-msvc |
| Object format | Windows COFF |
| Platform ABI family | Microsoft x64 calling convention |
| Applicability | Fixed-prototype, non-variadic, same-unit native functions |
| Logical parameter type | Exact ICP-1 SignedInteger{bit_width=64} LogicalIRTypeId |
| Logical result type | Exact ICP-1 SignedInteger{bit_width=64} LogicalIRTypeId |
| Parameter count | Any count supported by the frontend/IR/backend implementation; classification follows positional rules |
| Unsupported | Floating point, vectors, aggregates, user-defined types, 128-bit integers, variadic/unprototyped calls, indirect/function-pointer calls, FFI, callbacks, hidden source context parameters, indirect result storage and tail-call guarantees |

This is a Cyrastra internal ABI profile based on the Microsoft x64 physical calling convention. It does not promise C or C++ source/ABI interoperability, FFI compatibility, external symbol naming, process entry, executable linking or runtime startup.

The profile identity must be explicit in the target/session context and in every ABI classification/cache dependency. Caller and callee must use the exact same profile ID/version. A target/profile mismatch rejects physical lowering; no alternate convention is inferred.

## 3. Logical type and LLVM carrier boundary

The exact ICP-1 LogicalIRTypeId remains the backend-independent signed 64-bit mathematical integer type defined by CYR-DEC-P1-01-D11-TYPE-IDENTITY-001.

The LLVM backend carrier is **LLVM i64** for this logical type. LLVM integer types are signless carriers; source signedness and mathematical-domain identity remain in SourceTypeId, LogicalIRTypeId and the verified source-to-IR mapping metadata. The carrier does not become a source TypeId, logical TypeId, or ABI class.

The source contract remains representation-independent and does not promise two's-complement representation, endianness or raw bit observability. Choosing i64 is a backend implementation representation for the bounded profile, not a new source-language guarantee. ICP-1 admits no arithmetic, bitwise, conversion, raw-memory or representation-dependent operation. Every value transfer must preserve the abstract signed-64 logical value and exact source provenance.

No other LLVM carrier or target-specific type is admitted by this profile. A future carrier change requires a new validated mapping/preservation decision and ABI compatibility review.

## 4. Parameter classification

Every ICP-1 parameter is an 8-byte integer-class argument. Classification uses the argument's **one-based positional index**, not a separate count of integer arguments:

| Position | Physical location |
|---|---|
| 1 | RCX |
| 2 | RDX |
| 3 | R8 |
| 4 | R9 |
| 5 and later | Caller-provided stack argument area |

The caller reserves 32 bytes of shadow/home space for the four register parameter positions even when fewer than four arguments are present. Stack-passed arguments use the Microsoft x64 stack argument convention with 8-byte slot alignment. Exact offsets are derived from the caller's complete outgoing frame/call-site layout; they are not source semantics and must not be hard-coded in a target-independent logical signature.

The stack pointer must satisfy the Microsoft x64 16-byte alignment rule outside permitted prolog/epilog regions. The backend computes the complete outgoing frame size, including shadow space, stack arguments, saved registers and any other frame requirements. The callee may spill register parameters into home slots when needed; this is not a source-level local or Place.

## 5. Result classification

The exact ICP-1 signed-64 logical result is returned directly in RAX. No hidden result pointer, source-visible extra parameter or indirect result-storage protocol is introduced for this type.

Caller-side extraction and callee-side placement of the ordinary call result are owned by the ABI lowering/classifier. They are not transferred to Smart Passing or SP-031. The caller reconstructs the exact LogicalIRTypeId value and preserves source result provenance.

## 6. Register preservation and platform frame obligations

The backend must obey the Microsoft x64 register-preservation contract, including at minimum:

- volatile general-purpose registers: RAX, RCX, RDX, R8–R11;
- nonvolatile general-purpose registers: RBX, RBP, RDI, RSI, RSP, R12–R15.

If generated code uses additional platform register classes, their full Microsoft x64 preservation rules also apply; the integer-only value profile does not waive platform obligations.

Non-leaf functions and functions whose prologues modify stack/nonvolatile state must emit the platform unwind metadata required by the Microsoft x64 ABI/COFF environment (pdata/xdata as applicable). This is platform stack-unwind metadata, not a Cyrastra language exception, panic, Drop-cleanup or cancellation guarantee.

ICP-1 does not define source exceptions, panic handlers, cancellation, FFI unwinding or cross-language exception propagation. The backend must still emit ABI-required frame/unwind metadata for the code it generates. If the backend cannot satisfy the required frame, register or unwind metadata contract, it must reject the affected object emission rather than publish a non-conforming COFF object.

## 7. Explicit ABI-only route; Smart Passing boundary

### 7.1 Selected route

For every admitted ICP-1 direct call:

1. source/type/call/effect/normal-return and D09 facts are validated under their owning contracts;
2. the logical signature and ordered logical arguments/results are validated;
3. the target ABI classifier consumes the exact LogicalIRTypeId, signature, target profile and backend capability context;
4. the compiler-owned ABI validator accepts or rejects the physical classification;
5. ABI lowering emits the physical call/return form.

No PPP is required or produced for this bounded Int64 route. The ABI classifier remains mandatory for every physical call. If classification is unsupported, stale, inconsistent or fails validation, compilation fails closed.

### 7.2 Why PPP is not required for ICP-1

The accepted D06–D08 semantics establish immutable logical by-value parameter/result behavior. The accepted D09 decision fixes the bounded Place/cleanup proof subjects; actual proof instances still require issuance and validation. D11 fixes one source-to-logical-IR mapping. For this profile, the remaining physical choice is fully determined by the selected target ABI: direct integer-class transport in the ABI-defined register/stack positions and direct RAX result.

A DirectValueIdentity PPP would add a no-op strategy artifact and a second acceptance layer without selecting a distinct legal physical strategy or improving the ABI result. Requiring it would add package/API/validator dependencies before trivial scalar calls while duplicating the mandatory ABI boundary. The ABI-only route is therefore the narrower and more direct implementation for ICP-1.

This does not reject or remove the accepted Smart Passing package architecture. The package remains a separate internal system package shipped with the compiler and is reserved for later profiles/operations where there is a genuine strategy choice (for example, ownership-bearing values, references, aggregates, temporaries, indirect passing or storage reuse). Such future use still requires authoritative semantic facts and independent compiler validation.

### 7.3 No implicit fallback

ABI-only is the selected route for the exact ICP-1 profile, not a fallback from a failed PPP. The compiler must not silently switch between PPP and ABI-only. If a future profile requires Smart Passing, that profile must explicitly declare its PPP applicability predicate, schema, validator and fallback rules. Unknown or invalid evidence never grants permission to bypass required analysis.

### 7.4 SP-031

Ordinary call argument classification and ordinary call-result extraction/placement are ABI responsibilities under this decision. SP-031 remains Open for the general Smart Passing scope at non-call transfer boundaries and future profiles. This decision does not close SP-031 globally.

## 8. Snapshot, cache and invalidation

Every ABI classification result binds to:

- exact CompilationSnapshotId and SourceUnitId;
- exact logical function signature and ordered parameter/result LogicalIRTypeIds;
- exact project ABI profile ID/version;
- target triple, object format, target features and backend capability context;
- ABI classifier and rule version;
- complete dependency closure.

A change to logical signature/type, call target, argument order, target/profile version, data layout, backend capability or ABI rule invalidates the affected classification and all dependent lowering results. SourceTypeId/LogicalIRTypeId remain target-independent; the ABI result is target-dependent. A target-only change does not mutate source or logical type identity.

## 9. Conformance obligations

The P1-01 fixture matrix must cover:
- positions 1–4 mapped to RCX/RDX/R8/R9;
- positions 5+ placed in the stack argument area;
- 32-byte shadow/home space for every call;
- required stack alignment with and without stack arguments;
- exact 64-bit logical result returned in RAX;
- caller/callee agreement on ABI profile ID/version;
- register preservation and required COFF unwind metadata;
- LLVM i64 carrier kept distinct from signed logical/source type identity;
- target/profile mismatch and unsupported target rejected;
- ABI-only route selected explicitly with no PPP artifact;
- no-call route rejected for the accepted direct-call source profile;
- no implicit PPP/ABI-only route switch;
- source/logical type identities unchanged by target ABI changes.

All fixtures remain Blocked until compiler-generated source-to-IR-to-COFF calls and independent ABI conformance checks exist. Existing hand-authored LLVM IR-to-COFF tests remain backend smoke evidence only.

## 10. Explicitly open boundaries

This decision does not define:
- the complete CYR-DOC-0095 ABI schema, all target profiles or cross-platform ABI;
- COFF symbol mangling/collision policy and external C/C++ interoperability;
- process entry, executable linking, startup/runtime, FFI or exception propagation;
- LLVM calling-convention enum selection, LLVM attributes or full LLVM lowering implementation;
- full backend prologue/epilogue/unwind implementation;
- Smart Passing package API, PPP schema or future-profile route;
- SP-031 general/non-call transfer semantics;
- compiler implementation or passing source-to-object conformance.

GA-05 remains Open until D09 proof issuance, D11 implementation/conformance and all remaining source/diagnostic contracts are evidenced. Gate A and Gate B remain Open. No compiler implementation is claimed or authorized by this decision alone.

## 11. Reopening criteria

Reopen if ICP-1 admits another type, changes the Int64 source/logical contract, adds variadic/indirect/foreign calls, changes the target ABI family, requires a different LLVM carrier, changes caller/callee classification, or introduces a semantic-to-physical strategy choice that requires Smart Passing. Any change must preserve source/logical/LLVM/ABI identity separation and add conformance evidence.

## 12. References

- Microsoft Learn, [x64 Calling Convention](https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention): positional integer registers, stack arguments, shadow space, alignment, scalar RAX returns and unwind metadata.
- Microsoft Learn, [x64 ABI conventions](https://learn.microsoft.com/en-us/cpp/build/x64-software-conventions): register use and preservation.
- CYR-DOC-0074 v0.2; CYR-DOC-0095 v0.2; CYR-DEC-TYPE-MAP-001; CYR-DEC-P1-01-D09-PROOF-SCOPE-001; CYR-DEC-P1-01-D11-TYPE-IDENTITY-001.

## 13. Changelog

- **0.1.0 — 2026-12-25:** Accepts the bounded Microsoft x64 Int64 ABI profile, LLVM i64 carrier, positional register/stack classification, RAX result and explicit ABI-only route for ICP-1. Smart Passing remains a separate shipped package for future nontrivial strategy choices; SP-031 remains open globally. Implementation and conformance remain open.
