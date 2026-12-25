# Cyrastra Gate B — Windows x64 Int64 ABI Profile Proposal — 2026-12-22

**Status:** Draft / Proposed — owner decision required; no ABI profile approved  
**Target decision:** Windows x86-64 / Microsoft x64 ABI family (platform family already accepted)  
**Bounded type dependency:** GA-05 candidate signed fixed-width `Int64`  
**Related:** `Cyrastra_GA05_Bounded_Int64_Source_Type_Contract_Proposal_2026-12-22.md`; `Cyrastra_Gate_B_Int64_IR_Type_Profile_Proposal_2026-12-22.md`

## 1. Purpose and status boundary

This proposal narrows CYR-DOC-0095's generic ABI boundary to the proposed P1-01 profile containing only signed 64-bit integer parameters and results.

It is not a new platform selection. Windows x86-64 and the Microsoft x64 ABI family have already been accepted as the first target direction. This proposal suggests a versioned *project ABI profile* that records exactly which parts of that platform ABI the first compiler slice implements.

It does not approve GA-05, any ABI-001…ABI-034 decision, a concrete LLVM calling-convention enum, a linker, symbol mangling, FFI compatibility, runtime ABI, or compiler implementation. The full original CYR-DOC-0075 remains subject to source verification; CYR-DOC-0095 v0.2 is a new Draft / Proposed edition, not a reconstruction.

## 2. Recommended bounded profile identity

Candidate stable project identifier:

`cyrastra.windows-x86_64.microsoft-x64.int64.v1`

Candidate profile descriptor:

| Field | Candidate value |
|---|---|
| Architecture | x86-64 / AMD64 |
| Operating environment | Windows |
| LLVM target triple | `x86_64-pc-windows-msvc` |
| Object format | COFF |
| Platform ABI family | Microsoft x64 |
| Profile scope | Fixed-prototype, non-variadic native functions |
| Admitted logical parameter/result type | Approved signed fixed-width `Int64` only |
| Parameter count | Any count supported by the frontend/IR profile; first four positions in registers, later positions on stack |
| Return | One scalar result of the admitted type |
| Aggregates / vectors / FP / variadic / FFI | Unsupported by this bounded profile |
| Profile version | Project-defined `v1`; changes to observable physical contract require a new version or explicit compatibility review |

The identifier is a candidate project key, not an external Microsoft version label. The profile must be selected explicitly by the target descriptor and must participate in ABI cache keys.

## 3. Logical signature remains target-independent

For an approved source/IR function such as a function with N `Int64` parameters and one `Int64` result, the logical signature remains an ordered list of logical parameter Type IDs plus one logical result Type ID.

The logical signature must not contain:
- RCX/RDX/R8/R9 assignments;
- stack offsets;
- shadow-space size;
- physical register-preservation decisions;
- LLVM calling-convention spelling;
- hidden ABI parameters unless a separately approved ABI rule introduces one.

ABI lowering derives a separate physical signature from the logical signature and the exact profile descriptor. This preserves CYR-DOC-0095's logical/physical separation.

## 4. Integer parameter classification

For this bounded profile, each logical `Int64` parameter is an 8-byte integer-class argument.

Microsoft's x64 calling-convention documentation specifies positional argument slots:
- position 1 → RCX;
- position 2 → RDX;
- position 3 → R8;
- position 4 → R9;
- position 5 and later → caller-provided stack argument area.

The register is selected by *argument position*, not by counting only integer arguments. This profile admits only integer parameters, so the first four positions map directly to the four integer registers.

Register arguments are right-justified. For the exact 64-bit candidate no width adaptation is needed merely to fit the 64-bit register. The logical signedness remains a Cyrastra type property; register selection does not encode or prove signedness.

Stack arguments are placed in the ABI-defined outgoing argument area, in the documented order, with the required 8-byte slot alignment. The exact stack offsets are derived from the caller's frame/call-site layout and must not be hard-coded as source-language semantics.

## 5. Shadow space and stack alignment

The caller reserves 32 bytes of shadow/home space for the four register parameter positions, even when fewer than four arguments are present. The caller also reserves space for stack-passed arguments.

The Microsoft x64 ABI requires the stack to be 16-byte aligned outside prolog/epilog regions, subject to the documented leaf-function exception and unwind rules. The backend must compute the complete outgoing frame size and alignment; it must not treat the 32-byte home area as the entire frame when stack arguments or other frame needs exist.

The callee may spill register parameters into their home slots when needed. This is a callee implementation responsibility, not an extra source-level parameter.

The current five-/six-argument hand-authored LLVM fixtures exercise selected shadow-space, stack-argument, alignment and forwarding layouts. They are useful backend evidence but do not validate a Cyrastra-generated ABI-lowered signature.

## 6. Return classification

The approved candidate is one scalar signed 64-bit result. Microsoft's x64 convention returns scalar values that fit in 64 bits through RAX.

For this exact-width profile, the logical 64-bit value maps to the 64-bit integer return register. No hidden result pointer is required by this scalar return rule.

The ABI contract must still distinguish:
- logical result Type ID;
- ABI return classification;
- LLVM function return type;
- machine-level RAX result.

The caller/callee pair must agree on the same profile. This does not define process entry, `main` startup, runtime return/exit semantics, exception/unwind behavior, or FFI.

## 7. Register preservation boundary

For the initial integer-only call profile, the relevant general-purpose register obligations are:

| Register class | Registers | Rule |
|---|---|---|
| Volatile / caller-saved | RAX, RCX, RDX, R8, R9, R10, R11 | Caller must treat values as clobbered across a call unless it saves/recomputes them; callee may use them without preserving incoming values. |
| Nonvolatile / callee-saved | RBX, RBP, RDI, RSI, RSP, R12–R15 | Callee must preserve required incoming values when it uses these registers, following the platform ABI. |

The full platform register set also includes XMM and feature-dependent vector/tile registers; those are outside the integer-only value classification but remain part of the backend's platform obligations if generated code uses them. The backend must not assume a register is preserved merely because the bounded source type is integer.

## 8. Unsupported boundary cases

The v1 bounded profile rejects or defers:
- floating-point and vector parameters/results;
- aggregates and user-defined types;
- 128-bit integers;
- variadic and unprototyped calls;
- indirect calls and function pointers;
- foreign calls / FFI;
- hidden context or result parameters;
- indirect result storage;
- callbacks;
- tail-call guarantees;
- unwind/panic/cancellation integration;
- cross-module ABI stability guarantees.

A request outside this profile must fail with an explicit unsupported-profile/classification diagnostic. It must not silently fall back to another calling convention or reinterpret the logical signature.

## 9. Smart Passing integration — decision alternatives

CYR-DOC-0095 requires ABI legality to constrain Smart Passing plans and states that the compiler validates any PPP against logical signature, layout, ownership evidence, ABI and backend capability. CYR-DOC-0074 describes PPP as a conceptual artifact and leaves its schema, package API, pipeline placement and validator interface Open. The project-level Smart Passing internal-package architecture is Accepted; an implementation/API is not.

Three bounded integration choices are identified:

### Option A — PPP for every call

Smart Passing emits a Physical Passing Plan for every call, including the trivial signed-64-bit by-value case. For this profile, the plan selects direct scalar passing; ABI classification supplies the register/stack placement. The compiler validator checks plan identity, signature/type, semantic-mode evidence, target profile and backend legality.

**Advantages:** one uniform pipeline; explicit provenance and validation; no special bypass path.

**Costs:** requires a minimal PPP schema/API and validator before even trivial calls; risks encoding empty/no-op semantic analysis as fabricated evidence if the source contract does not define the passing mode.

### Option B — ABI classifier only for trivial scalar calls

The compiler uses the target ABI classifier directly for the admitted plain scalar by-value type. Smart Passing is invoked only when semantic/physical strategy choice exists (ownership-bearing values, references, aggregates, temporaries, storage reuse, indirect passing, etc.).

**Advantages:** minimal first implementation; avoids a no-op plan artifact when no Smart Passing decision exists.

**Costs:** creates two call-lowering paths; the exact criterion for “trivial” must be formalized; future features must not bypass Smart Passing accidentally.

### Option C — uniform Smart Passing boundary with a canonical identity plan

Smart Passing is consulted for every logical call. For the bounded `Int64` profile it may return only a canonical identity/direct-value plan: no materialization, no address-taking, no ownership-mode change, no temporary, no storage reuse, no alias/provenance inference. The ABI classifier independently supplies physical register/stack classification. The compiler validates both outputs and ties them to one compilation snapshot.

**Advantages:** preserves a uniform package boundary while keeping the first strategy deliberately non-optimizing; avoids allowing Smart Passing to invent ABI facts.

**Costs:** still requires the smallest PPP schema and compiler validator; source semantic passing mode and “plain scalar” facts must be approved and supplied by authoritative analyses.

### Recommendation for owner review

Prefer **Option C** if the owner approves the GA-05 source contract's plain-scalar/by-value semantics and the minimum compiler can provide explicit evidence that ownership/Place/Drop transformations are not applicable. Otherwise, use Option B only after a written, mechanically checkable bypass criterion is approved. Do not select Option A or C by assuming a semantic mode that the source contract has not yet approved.

No option is selected by this document. The relevant SP-008/009/010/011/013/014/020/021 decisions remain Open.

## 10. Required compiler validation

Before machine-code emission, a future compiler must validate:
1. logical signature and all parameter/result Type IDs are valid under the selected bounded IR profile;
2. caller and callee use the exact same versioned ABI profile;
3. each parameter has a supported integer classification;
4. parameter positions 1–4 map to the required integer register slots;
5. later parameters occupy the correct stack argument area;
6. shadow space and stack alignment obligations are met;
7. return classification is the scalar RAX form;
8. volatile/nonvolatile register obligations are respected by generated code;
9. Smart Passing output, if used, is valid for the same signature, semantic evidence snapshot, ABI profile and backend capability;
10. no unsupported hidden parameter, aggregate, variadic, FFI or exceptional behavior has entered the bounded profile.

A package-generated “valid” flag is not sufficient. The compiler remains the final authority for plan acceptance.

## 11. Conformance plan

### Logical/ABI-lowering tests
- one through four `Int64` parameters;
- five and six parameters with stack arguments;
- caller/callee agreement on the profile identity;
- RAX return;
- rejection of a mismatched profile/version;
- rejection of unsupported parameter/result types and variadic/indirect calls;
- separation of logical and physical signatures.

### Machine-code/object tests
- AMD64 COFF object identity;
- expected call relocation and symbol references;
- caller register argument setup;
- caller shadow space and stack argument area;
- callee argument recovery;
- stack alignment and register preservation in generated functions;
- returned value observed by the caller.

Existing LLVM IR fixtures cover selected backend mechanics, including five/six argument calls and RAX return. New end-to-end tests must be generated from Cyrastra source after frontend, IR and ABI lowering exist. Manual LLVM fixtures do not satisfy compiler conformance.

### Smart Passing tests (conditional on selected option)
- identity plan for the exact Int64 semantic operation;
- no plan-generated address, temporary, ownership transfer or semantic mode rewrite;
- ABI classifier result is independent and agrees with the profile;
- stale/missing evidence is rejected;
- unsupported plan is rejected by compiler validator;
- any bypass path is accepted only when its explicit applicability predicate is proven.

## 12. Decision dependencies

| Decision | Required bounded resolution |
|---|---|
| ABI-001/002 | Logical signature shape/identity, distinct from physical form |
| ABI-003/004/005 | Exact project profile identity, target descriptor, version and compatibility |
| ABI-006 | Direct callee and ordered logical arguments |
| ABI-007/008 | Parameter and scalar return classification result schema |
| ABI-010 | Exact-width Int64 has no width adaptation in this profile; no general integer extension policy is implied |
| ABI-014/015/016 | Caller/callee duties, register preservation, shadow space, stack argument area and alignment |
| ABI-025 | Smart Passing plan/ABI validation interface |
| TYPE-003/005/006 | Approved signed-64-bit IR type and equality/width/signedness preservation |
| SP-008/009/010/011/013/014/020/021 | PPP schema, package API, pipeline, evidence, unknown handling, compiler validator, target profile and LLVM capability boundary |

The profile cannot close these decisions while GA-05 and the source type/IR type proposals remain unapproved.

## 13. Official platform evidence

Microsoft Learn, *x64 Calling Convention*:
https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention

Relevant documented facts:
- the default Windows x64 ABI uses four positional argument registers;
- integer argument positions use RCX, RDX, R8 and R9;
- fifth and later arguments are passed on the stack;
- caller reserves home/shadow space for four register parameters;
- stack argument slots are 8-byte aligned and the stack is 16-byte aligned outside prolog/epilog regions, subject to documented exceptions;
- scalar results fitting in 64 bits are returned in RAX;
- integer register arguments are right-justified;
- volatile and nonvolatile register sets are specified by the platform ABI.

Microsoft Learn, *x64 Software Conventions*:
https://learn.microsoft.com/en-us/cpp/build/x64-software-conventions

These sources establish the platform ABI behavior only. They do not define Cyrastra source semantics, logical IR types, Smart Passing policy, symbol mangling, LLVM lowering implementation, or the compiler's ABI profile schema.

## 14. Status

This is a bounded ABI profile proposal. It does not change the accepted Windows-first target decision, approve GA-05, close any ABI/SP decision, or claim ABI lowering implementation. Gate A and Gate B remain Open. The current backend evidence remains hand-authored LLVM IR to COFF, not Cyrastra source-to-object conformance.


## 15. Smart Passing minimal contract follow-up

The bounded PPP candidate is specified in `Cyrastra_Gate_B_Smart_Passing_Minimal_Int64_Contract_Proposal_2026-12-22.md`. Smart Passing may propose only the semantic-to-carrier identity mapping after approved by-value/plain-scalar semantics and authoritative non-applicability evidence. It does not select RCX/RDX/R8/R9, stack offsets, shadow space or RAX; the independent ABI classifier owns those physical classifications. The compiler validator owns acceptance. PPP use versus an ABI-only path, fallback policy, and result/return scope remain Open.


## 16. D12 owner decision reconciliation — 2026-12-25

The bounded profile and route alternatives in this proposal are resolved for ICP-1 by [CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001](decisions/CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001_ICP1_Windows_x64_ABI_and_ABI_only_Route_v0.1.0.md).

Accepted profile: cyrastra.windows-x86_64.microsoft-x64.int64.v1, target x86_64-pc-windows-msvc, COFF, fixed-prototype same-unit native functions with exact signed-64 logical parameters/results. The profile uses positional RCX/RDX/R8/R9 for arguments 1–4, stack arguments from position 5, 32-byte shadow space, 16-byte stack alignment, RAX scalar result, Microsoft x64 register preservation and required platform unwind metadata. LLVM i64 is the backend carrier while source/logical signedness identity remains separate.

**Option B — ABI-only — is selected for ICP-1.** No PPP is required for the plain Int64 argument/result boundary; ABI classification is mandatory. The no-call route is rejected because same-unit direct calls are part of the accepted profile. Smart Passing remains a separate shipped package for future profiles where a genuine physical strategy choice exists. This does not close SP-031 globally.

This proposal remains non-normative. ABI classifier/backend implementation, COFF frame/unwind emission, caller/callee validation and generated-source conformance remain Open. No ABI implementation is claimed.
