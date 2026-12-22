# Cyrastra GA-05 — Source Scalar Type and Windows ABI Investigation — 2026-12-22

**Status:** Evidence and decision investigation — Draft / Proposed; no type approved  
**Scope:** GA-05 for P1-01, Windows x86-64 COFF, Microsoft x64 ABI family  
**Branch:** develop  
**Owner decision authority:** Gate A canonical register GA-05. This document is not a decision.

## 1. Executive conclusion

The surviving source archive provides a plausible candidate for a first scalar: `Int64`, with `Int` described as its alias. It does **not** establish an accepted source-language type contract. The source type authority CYR-DOC-0025 remains Unverified, and the archive's numeric/type sections are overview or Draft / Proposed material.

The target ABI family is selected, and existing hand-authored LLVM IR → COFF fixtures demonstrate selected Microsoft x64 integer call mechanics. However, the current evidence does not establish a Cyrastra source-type-to-IR mapping or a compiler-owned ABI classifier.

**Recommendation for owner review:** evaluate a deliberately narrow one-type profile using canonical `Int64` only, with aliases excluded from P1-01, no literals or arithmetic, and parameter-to-parameter / direct-call-result forwarding only. This is a candidate because it minimizes semantic surface; it is not an approval and must not be implemented as normative before GA-05 and linked Gate B decisions close.

## 2. Source-level evidence

### 2.1 Master archive overview (§3)

The surviving archive lists:
- signed integer families: Int8, Int16, Int32, Int64, Int128;
- unsigned integer families: UInt8, UInt16, UInt32, UInt64, UInt128;
- floating-point families: Float16, Float32, Float64;
- aliases: Int = Int64, UInt = UInt64, Float = Float64, Byte = UInt8, Short = Int16, Long = Int64;
- Bool and Char among other types.

This is an overview summary, not a verified source-type specification.

### 2.2 Master archive Draft / Proposed material (§30.2)

The proposed integer semantics state:
- IntN has range −2^(N−1) through 2^(N−1)−1;
- UIntN has range 0 through 2^N−1;
- integer widths are fixed and target-independent;
- Int = Int64 and UInt = UInt64 are proposed aliases;
- Long = Int64 duplicates Int and is identified as an API decision;
- unsuffixed integer literal typing has context/default rules, but those rules are proposed.

These rules cannot be promoted to Accepted. The bounded P1-01 source proposal excludes literal return operands and arithmetic, so literal defaults and overflow semantics need not be included in the first positive slice if that exclusion is approved.

### 2.3 Historical authority status

CYR-DOC-0025 Type Semantics remains Unverified in the Source Verification Matrix. CYR-DOC-0094 v0.2 explicitly states that it does not finalize source-language type semantics or a complete primitive inventory. It is a new IR-level edition, not a recovered original.

Consequently, no exact source type can currently be claimed as approved for GA-05.

## 3. Candidate source type options

| Candidate | Evidence | Benefits | Unresolved / risk | Assessment |
|---|---|---|---|---|
| `Int64` only | Listed in archive §3; fixed-width integer family and range described in §30.2 Proposed | Clear width/signedness candidate; avoids target-sized integer ambiguity; sufficient to test scalar argument/result forwarding | Source identity and acceptance unverified; IR mapping and ABI classifier not approved; exact signed operation semantics still belong to source authority | Best candidate for owner review, not approved |
| `Int` alias to `Int64` | Alias proposed in §3 and §30.2 | Familiar short spelling | Alias canonicalization and source-visible identity unresolved; duplicates Long alias issue | Defer from first profile |
| `UInt64` / `UInt` | Listed / proposed alias | Could support unsigned value transfer | Unsigned source semantics, extension, comparison and conversion policy not needed for pure forwarding but still type contract/ABI boundary must be specified | Defer |
| `Bool` | Listed in archive overview | Small logical scalar | Source representation, canonical width, parameter/return rules and ABI extension are not established; must not equate to LLVM i1 by convenience | Defer |
| Floating point | Listed in archive overview | Scalar candidate | Float semantics and target classification are broader; no need for first slice | Defer |
| Multiple integer widths | Listed in archive overview | More useful coverage | Adds type equality, width conversion, ABI classification and diagnostics surface | Defer |

## 4. Recommended minimal profile for owner review

If the owner chooses a new bounded contract rather than waiting for the original CYR-DOC-0025 source, the narrowest useful candidate is:

1. One canonical source type: `Int64`.
2. No aliases in the first profile (`Int`, `Long` and other aliases excluded).
3. Type use is limited to explicit function parameter and result annotations.
4. Positive expressions are only parameter references and direct calls.
5. No integer literals, arithmetic, comparison, casts, implicit conversions or operators.
6. Type compatibility is exact canonical type identity for the admitted one-type profile.
7. No source-level claim about arithmetic overflow is required because arithmetic is excluded.
8. The logical source type remains distinct from its IR representation and ABI-lowered form.

This profile is intentionally restrictive. It would test typed signatures, calls, return forwarding and ABI integration without pretending the full integer semantics are complete.

## 5. Required source type contract before approval

Even for a single type, the owner-approved contract must state:

- exact source spelling: `Int64` or another chosen spelling;
- canonical identity and whether aliases exist in the profile;
- signedness and bit width;
- whether the type is a scalar value type and whether it is Copy-like or otherwise ownership-bearing;
- parameter and result legality;
- exact type equality / compatibility;
- source type metadata and diagnostic display identity;
- whether literals are excluded and how they are rejected;
- source-to-IR mapping and the authority that owns it;
- unsupported type diagnostics.

Do not infer ownership/Copy semantics solely from the word “scalar”. Gate B's Place/ownership non-applicability still requires a proof from the approved source type/construct inventory.

## 6. IR type boundary

CYR-DOC-0094 v0.2 separates:
- Source Type identity;
- IR Type identity;
- layout;
- ABI classification.

It explicitly says these are related but distinct. It does not choose a complete primitive inventory, nor does it define source-to-IR mapping.

If the owner approves `Int64`, Gate B must separately approve:
- an IR primitive type with an exact 64-bit signed integer semantic contract;
- type identity/equality and Type ID scope;
- source-to-IR mapping;
- whether signedness is encoded in the IR type or in operation semantics;
- verifier rules for function signatures, call operands and return values.

The exact LLVM spelling must be a backend mapping decision after the Cyrastra IR contract is defined. LLVM `i64` is not itself the source type definition.

## 7. Windows x64 ABI implications

The project has accepted the Windows x86-64 target profile and Microsoft x64 ABI family. The ABI family alone does not close the compiler's type/ABI mapping.

For a proposed 64-bit integer scalar, the relevant ABI profile must explicitly define:
- integer parameter classification for the admitted logical type;
- return classification;
- caller/callee agreement;
- register versus stack behavior by argument position;
- any required sign/zero extension or upper-bit guarantees;
- stack alignment and caller-provided shadow space as applicable;
- target triple, data-layout and ABI profile identity/version.

The existing COFF fixtures demonstrate selected low-level mechanics using hand-authored LLVM IR:
- 5- and 6-argument integer calls;
- register and stack argument forwarding;
- caller stack reservation and callee stack offsets;
- integer return through RAX;
- AMD64 COFF call relocations.

These tests do **not** prove that a Cyrastra `Int64` source type exists, that the frontend maps it to LLVM `i64`, or that the compiler generates those calls. They are backend/toolchain smoke tests only.

## 8. Relevant specification findings

### CYR-DOC-0094 v0.2 — IR Type System & Layout

- Draft / Proposed.
- Original v0.1 is marked Lost — Owner Declared; v0.2 is a new edition, not a reconstruction.
- Explicitly excludes final source-language type semantics, a complete primitive inventory and calling convention/register assignment.
- TYPE-003 (primitive inventory/width model), TYPE-004 (Boolean/character representation), TYPE-005 (integer signedness/overflow/conversion), TYPE-006 (equality) remain decision items.

### CYR-DOC-0095 v0.2 — IR Calling Convention & Function ABI

- Draft / Proposed.
- Original v0.1 is marked Lost — Owner Declared; v0.2 is a new edition, not a reconstruction.
- Explicitly does not select a platform ABI, register assignment, stack layout or symbol mangling.
- ABI-001/002 logical signature schema/identity, ABI-003/004 convention/profile identity, ABI-005 versioning, ABI-007/008 parameter/result classification, ABI-010 integer extension/truncation and ABI-015 register assignment remain decision items.

### CYR-DOC-0074 v0.2 — Smart Passing

- Draft / Proposed.
- Separates semantic passing from physical passing.
- Smart Passing may not redefine logical type, ownership, lifetime or observable behavior.
- It does not establish that the P1-01 scalar subset requires an explicit Physical Passing Plan (PPP); that remains open.

## 9. GA-05 closure checklist

GA-05 must not be marked Approved until all applicable items are complete:

- [ ] Historical CYR-DOC-0025 is recovered and verified, or a new versioned P1-01 source type specification is explicitly approved.
- [ ] The exact positive type inventory is stated (candidate: `Int64` only).
- [ ] Alias policy is explicit.
- [ ] Width, signedness and value/ownership semantics are explicit.
- [ ] Parameter/result legality and exact compatibility are explicit.
- [ ] Source-to-IR mapping is specified independently of LLVM spelling.
- [ ] Windows x64 ABI parameter and return classification is documented for every admitted type.
- [ ] Sign/zero extension and register/stack boundary rules are explicit where relevant.
- [ ] Gate B TYPE-003/004/005/006 and ABI-001/002/003/004/005/007/008/010 dependencies are reconciled.
- [ ] Positive and negative conformance fixtures are defined for the source frontend and ABI boundary.
- [ ] The compiler implementation—not just hand-authored LLVM fixtures—passes those tests.

## 10. Decision

**No type is approved by this investigation.** `Int64` is identified as the strongest minimal candidate for owner review because the archive explicitly names it and describes `Int` as its alias, but the evidence is Proposed/Unverified.

GA-05 remains Open. Gate A and Gate B remain Open. No source syntax, type identity, IR type schema, ABI classifier or compiler implementation status is changed by this document.


## 12. Receiver-specification reconciliation — 2026-12-22

A direct review of the current repository copies of CYR-DOC-0094 v0.2, CYR-DOC-0095 v0.2 and CYR-DOC-0074 v0.2 confirms that these documents do not close GA-05.

### 12.1 CYR-DOC-0094 — IR type/layout boundary

- §3 distinguishes Source Type, IR Type, Type ID, Layout and ABI Classification.
- §4 requires these identity/representation domains to remain distinct and forbids assuming unspecified properties.
- §17 assigns source type meaning/compatibility to CYR-DOC-0025 and source-to-IR mapping to CYR-DOC-0088; IR type entities belong to CYR-DOC-0089/0094; ABI classification belongs to CYR-DOC-0095.
- §19 records GAP-0094-01 for source-to-IR mapping and GAP-0094-07 for ABI classification.
- §20 leaves TYPE-001, TYPE-003, TYPE-005, TYPE-006 and other relevant decisions Open.
- The v0.2 changelog states that original v0.1 is Lost — Owner Declared and v0.2 is a new edition, not a reconstruction.

Consequence: CYR-DOC-0094 cannot be used to approve the source spelling `Int64`, choose `i64` as a source type, or silently settle source signedness/compatibility.

### 12.2 CYR-DOC-0095 — ABI boundary

- §§4–6 require logical signatures and ABI-lowered signatures to remain distinguishable; calls are checked against logical signatures before ABI lowering.
- §§7 and 12 describe possible classification and extension/coercion categories but do not select a target-specific algorithm.
- §18 assigns logical type identity to CYR-DOC-0094 plus source type specifications, layout to CYR-DOC-0094/0076, and Place/ownership facts to CYR-DOC-0083/source ownership authorities.
- §22 records GAP-0095-03: exact target-specific parameter/result classification algorithms are not selected.
- §23 leaves ABI-001/002/003/004/005/007/008/010/015/016 Open, among others.
- The v0.2 changelog states that original v0.1 is Lost — Owner Declared and v0.2 is a new edition, not a reconstruction.

Consequence: accepting the Windows ABI family is not the same as approving the Cyrastra logical signature schema, integer extension policy, register assignment, stack layout or ABI classifier.

### 12.3 CYR-DOC-0074 — Smart Passing boundary

- §11 defines PPP only as a conceptual artifact; no serialized schema or API is approved.
- §12 proposes ordering: resolve logical types/signatures, complete required semantic analyses, obtain layout/ABI constraints, propose PPP, then compiler-validate it.
- §13 leaves target profiles, classification algorithms, register/stack preferences and LLVM mapping Open.
- §18 leaves SP-008/009/010/013/014/020/021 and other decisions Open.

Consequence: do not claim that a scalar forwarding-only profile bypasses Smart Passing. Gate A may prove Place/ownership/Drop inapplicable for a specifically approved plain scalar inventory, but physical ABI classification remains required. Whether a separate PPP is required for every scalar call remains open.

## 13. Corrected GA-05 dependency statement

The dependency chain is:

`CYR-DOC-0025 source type meaning`
→ `CYR-DOC-0084 typed source identity`
→ `CYR-DOC-0088 source-to-IR mapping`
→ `CYR-DOC-0094 IR Type identity and layout`
→ `CYR-DOC-0095 target ABI classification`
→ `CYR-DOC-0074 Smart Passing validation where applicable`
→ `LLVM lowering and COFF integration`.

This is a conceptual authority chain, not necessarily a single linear pass order. Each boundary must preserve logical type identity and semantic facts.

## 14. Revised owner recommendation

Retain `Int64` as the best *candidate for review*, but do not recommend treating it as implementation-ready yet. The evidence supports only that the archive lists the spelling and proposes a fixed-width signed integer family. It does not settle:
- whether `Int64` is a primitive or alias in source identity;
- whether the source representation is two's complement as a normative language guarantee;
- exact source-to-IR type identity;
- exact Microsoft x64 classification and extension behavior;
- whether the scalar's semantic passing mode makes Place/ownership analysis inapplicable;
- whether Smart Passing requires an explicit validated PPP for this call.

The first useful owner decision may therefore be a **type-contract direction**, not immediate GA-05 closure: choose recovery of CYR-DOC-0025 or approve a new bounded source-type specification, then settle the exact type and ABI mapping in linked documents.

No GA-05 status changes by this addendum.


## 11. Microsoft x64 ABI source verification — 2026-12-22

A targeted check of Microsoft's current official documentation confirms the platform-side rules relevant to the candidate:
- integer arguments in the first four parameter positions use RCX, RDX, R8 and R9 respectively;
- fifth and later arguments are passed on the stack;
- a scalar result that fits in 64 bits is returned in RAX;
- the caller reserves the shadow store for the four register parameter positions;
- argument positions, not just the count of integer-only arguments, determine the register slot in mixed signatures.

Official references:
- Microsoft Learn, *x64 Calling Convention*: https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention
- Microsoft Learn, *x64 Software Conventions*: https://learn.microsoft.com/en-us/cpp/build/x64-software-conventions

This confirms that a signed 64-bit scalar is compatible with the broad integer argument/result class of the selected Microsoft x64 ABI. It does not settle Cyrastra's source type identity, IR type mapping, LLVM lowering attributes, or source-level signedness. The ABI contract must still specify any extension/upper-bit guarantees relevant to the exact source width and generated LLVM operations.

The current hand-authored LLVM fixtures provide useful corroboration for selected 5/6-argument stack layout and RAX return mechanics. They remain backend smoke tests only; no Cyrastra-generated source-to-object evidence exists.

**No status change:** GA-05, TYPE-003/005/006 and ABI-001/002/003/004/005/007/008/010/015 remain Open or otherwise unapproved under their owning registers.


## 14. Decision-ready bounded source type proposal — 2026-12-22

Created `Cyrastra_GA05_Bounded_Int64_Source_Type_Contract_Proposal_2026-12-22.md`. It translates the investigation into a concrete owner-review candidate: canonical signed fixed-width `Int64` only; no aliases in P1-01; parameter/result positions only; exact type identity; forwarding-only expressions; no literals, operators, conversions, locals or pointer/aggregate uses. It separately records the proposed plain-scalar/no-Drop/no-reference ownership category as an explicit owner decision rather than inferring it from “scalar”.

The proposal also separates source Type identity, Cyrastra IR Type ID, LLVM `i64`, and Windows ABI classification; maps the relevant Gate B TYPE/ABI/Smart Passing dependencies; and provides source/IR/ABI conformance test categories. No type is approved, no normative contract is created, and GA-05 remains Open.
