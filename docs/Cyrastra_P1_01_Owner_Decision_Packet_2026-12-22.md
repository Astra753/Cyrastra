# Cyrastra P1-01 — Owner Decision Packet and Cross-Register Index

**Date:** 2026-12-22  
**Branch:** `develop`  
**Status:** Draft / Proposed — navigation and consistency aid only  
**Authority:** This file is not a decision register and records no owner approval.

## 1. Canonical sources of truth

The repository already has canonical Gate A and Gate B registers. This packet must not duplicate them or silently override their decision IDs.

| Scope | Canonical document | Authority |
|---|---|---|
| Gate A decisions GA-01…GA-16 | [Gate A Source Subset Owner Decision Proposal](Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md) | Sole Gate A decision register |
| Gate A evidence | [Source Grammar and Type Evidence Sheet](Cyrastra_Gate_A_Source_Grammar_Type_Evidence_Sheet_2026-12-22.md) | Evidence inventory; does not approve rules |
| Gate A owner review | [Gate A Owner Decision Consolidation Packet](Cyrastra_Gate_A_Owner_Decision_Consolidation_Packet_2026-12-22.md) | Review order and dispositions; not a register |
| Gate A closure readiness | [Gate A Closure Dependency Evidence Readiness Review](Cyrastra_Gate_A_Closure_Dependency_Evidence_Readiness_Review_2026-12-22.md) | Evidence blockers and closure dependencies |
| Gate A compact checklist | [Gate A Source Subset Owner Decision Worksheet](Cyrastra_Gate_A_Source_Subset_Owner_Decision_Worksheet_2026-12-22.md) | Review aid only |
| Gate B dependencies | [Gate B Closure Decision Dependency Register](Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md) | Canonical Gate B dependency register |
| Gate B scope audit | [Gate B P1-01 Decision-ID Scope and Readiness Audit](Cyrastra_Gate_B_P1_01_Decision_ID_Scope_and_Readiness_Audit_2026-12-22.md) | P1-01 relevance classification for IR/CFG/TYPE/ABI/PLACE/SP/LOWER IDs; no decisions closed |
| Core IR v0.2 | [CYR-DOC-0089 v0.2](specifications/CYR-DOC-0089_IR_Core_Instruction_Set_Value_Model_v0.2.md) | Draft / Proposed new edition; original v0.1 status unchanged |
| CFG v0.2 | [CYR-DOC-0091 v0.2](specifications/CYR-DOC-0091_IR_CFG_Dominance_Analysis_v0.2.md) | Draft / Proposed new edition; original v0.1 status unchanged |
| Type/layout v0.2 | [CYR-DOC-0094 v0.2](specifications/CYR-DOC-0094_IR_Type_System_Layout_Semantics_v0.2.md) | Draft / Proposed new edition; original v0.1 lost |
| ABI v0.2 | [CYR-DOC-0095 v0.2](specifications/CYR-DOC-0095_IR_Calling_Convention_Function_ABI_v0.2.md) | Draft / Proposed new edition; original v0.1 lost |
| Place/Borrow v0.2 | [CYR-DOC-0083 v0.2](specifications/CYR-DOC-0083_Place_Model_Borrow_Checking_IR_Contract_v0.2.md) | Draft / Proposed new edition; original v0.1 lost |
| Smart Passing v0.2 | [CYR-DOC-0074 v0.2](specifications/CYR-DOC-0074_Smart_Passing_Formal_Semantics_v0.2.md) | Draft / Proposed new edition; original v0.1 lost |
| Typed frontend v0.2 | [CYR-DOC-0084 v0.2](specifications/CYR-DOC-0084_Typed_AST_Frontend_IR_v0.2.md) | Draft / Proposed new edition; original v0.1 lost |
| Lowering boundary v0.2 | [CYR-DOC-0088 v0.2](specifications/CYR-DOC-0088_Frontend_IR_Boundary_Lowering_Contract_v0.2.md) | Draft / Proposed new edition; original v0.1 lost |
| Gate B reconciliation | [CFG, Place and Smart Passing Reconciliation](Cyrastra_Gate_B_CFG_Place_Smart_Passing_Reconciliation_2026-12-22.md) | Cross-contract constraints |
| Source/IR/ABI/PPP consistency | [P1-01 Int64 Cross-Contract Audit](Cyrastra_P1_01_Int64_Source_IR_ABI_Smart_Passing_Cross_Contract_Audit_2026-12-22.md) | Consistency findings; no decisions closed |
| Source subset | [P1-01 Bounded Source Language Contract Proposal](Cyrastra_P1_01_Bounded_Source_Language_Contract_Proposal_2026-12-22.md) | Proposed source contract |
| Diagnostics | [P1-01 Frontend Diagnostics Contract Proposal](Cyrastra_P1_01_Frontend_Diagnostics_Contract_Proposal_2026-12-22.md) | Proposed diagnostics contract |
| ABI profile | [Gate B Windows x64 Int64 ABI Profile Proposal](Cyrastra_Gate_B_Windows_x64_Int64_ABI_Profile_Proposal_2026-12-22.md) | Proposed physical ABI profile |
| IR contract | [Gate B Minimal IR Contract Proposal](Cyrastra_Gate_B_Minimal_IR_Contract_Proposal_2026-12-22.md) | Proposed logical IR contract |

If this index conflicts with a canonical register, the canonical register controls. If a proposal conflicts with verified historical source text, the verified source controls unless the owner explicitly approves a new scoped P1-01 rule.

## 2. Historical status note: source scalar detail remains open after ICP-1 direction selection

The earlier version of this packet described signed `Int64` as the candidate baseline in a way that could be read as a selected P1-01 type. That was too strong.

**Current canonical status:** the owner has accepted ICP-1 Option A as the initial profile direction, including one canonical signed 64-bit type and immutable logical by-value parameter/result semantics. This does not close GA-05's detailed contract: exact source Type identity, spelling, value domain, alias policy, signed-value preservation, source-to-IR mapping and ABI mapping remain open. The older consolidation packet's recommendation to keep the inventory empty describes its pre-ICP-1 state and is superseded in part by the owner decision.

Therefore:
- do not implement an Int64 source type yet;
- do not infer source type identity from LLVM `i64`;
- do not treat the archive's `Int = Int64` summary as an approved alias rule;
- do not claim a Place/ownership/Drop non-applicability proof from the word “scalar”;
- keep the exact source value semantics and by-value/address-identity rule open.

## 3. Gate A crosswalk

The earlier A-03…A-16 numbering in this file was a local summary, not the canonical GA numbering. Use this crosswalk only to locate the owning decision:

| Topic | Canonical decision(s) | Required closure evidence |
|---|---|---|
| P1-01 object-only boundary | GA-01 | Owner-approved COFF object milestone boundary; entry/runtime/linking remain later |
| One source unit | GA-02 | Explicit one-file/no-imports restriction |
| Function category and modifiers | GA-03 | Exact accepted function category and exclusions |
| Parameter/result annotations | GA-04 | Exact annotation grammar plus semantic policy |
| Source type inventory | GA-05 | Verified historical source or new approved source type contract, plus ABI mapping |
| Direct calls and exact arity/type | GA-06 | Call grammar, lookup, evaluation order, effects and type compatibility |
| Declaration order / forward calls | GA-07 | Explicit owner choice; current evidence does not establish it |
| Recursion | GA-08 | Explicit include/exclude choice; if excluded with forward calls, cycle detection contract |
| Body and return | GA-09 | Exact body/return grammar, result compatibility, fallthrough and call-exit behavior |
| Unit/Void/Never | GA-10 | Explicit subset restriction |
| Locals | GA-11 | Explicit exclusion and rejection phase |
| Operators and literal expressions | GA-12 | Explicit exclusion; no inherited arithmetic semantics |
| Branches, loops and exceptional control flow | GA-13 | Explicit source-level restriction and proof that calls cannot introduce unmodelled exits |
| Stable resolved symbol identity | GA-14 | Name lookup and stable declaration identity contract |
| Internal linkage | GA-15 | Source linkage restriction and later object-symbol policy |
| Diagnostics | GA-16 | Recovered CYR-DOC-0008 or new approved diagnostic contract, including structured tests |

### Grammar production checklist

The seven missing/incomplete production areas identified by the evidence sheet are:
1. ordinary function declaration header;
2. parameter list and parameter declarations;
3. result type annotation placement;
4. function body and statement grammar;
5. return statement/expression;
6. direct-call expression and argument list;
7. visibility and declaration ordering.

The master archive's §27 grammar fragments and generic example remain Draft / Proposed. They do not constitute a complete accepted grammar. No concrete source fixture should be presented as valid Cyrastra until the grammar authority is resolved.

### Diagnostics constraint

The source-recovery review for CYR-DOC-0008 found no recoverable normative diagnostic code namespace, severity taxonomy, localization/rendering contract, or complete error-handling policy. The P1-01 diagnostics proposal is not normative. Parser recovery, coordinates, diagnostic codes and severity must not be frozen by copying archive summaries.

## 4. Gate B crosswalk

Gate B is owned by the Gate B Closure Decision Dependency Register. The following are the dependency layers that must be resolved; this is not a second decision register.

| Layer | Required outcome | Important guardrail |
|---|---|---|
| A — source contract | Gate A source grammar, types and call/return semantics | Gate B cannot decide source types or syntax |
| B1 — IR identity/structure | Module/function/block containment, SSA identity, parameters, terminators | One-block profile still requires valid SSA ordering and one final terminator |
| B2 — logical types/signatures | Type identity/equality and logical function signatures | Exact primitive set is Gate A-owned; do not choose Int64 by convenience |
| B3 — calls/effects | Resolved direct callee, ordered arguments, result and conservative effects | Unknown call effects remain conservative |
| B4 — CFG/control flow | One-block validity plus divergence/exception/cleanup boundary | One-block CFG does not prove normal return or absence of cleanup |
| B5 — Place/ownership | Preserve required facts or prove non-applicability | Parameter SSA value is not a semantic Place; “scalar” is not proof of no Drop |
| B6 — physical ABI | Versioned target profile and classification before physical call emission | Logical signature and physical signature remain separate |
| B7 — Smart Passing | Explicit PPP-vs-ABI-only owner choice and validation if PPP is selected | ABI classification is always required; PPP is not yet established as mandatory |
| B8 — verifier/conformance | Structural, type, semantic and target-aware validation with negative fixtures | No Gate B closure without verifier obligations and evidence |

The Int64 cross-contract audit adds two unresolved points that must remain visible:
- Source by-value parameter/result semantics and observable address/object identity require explicit approval.
- PPP argument-only scope versus call-result/return participation remains open under SP-031. ABI result classification does not prove PPP covers result/return transfer.

## 5. Authority path for historical gaps

For source grammar/type/semantic authorities and diagnostics, preserve the two-path rule:

- **Path A — recover originals:** preserve exact source, provenance, version and checksum; verify clauses before using them.
- **Path B — approve new bounded authority:** create a new versioned P1-01 contract, label each adopted rule as a new owner decision, and explicitly state that it does not reconstruct or replace the Unverified historical source.

Do not mix archive summaries, Draft proposals and recovered text without provenance labels. CYR-DOC-0001/0002/0003/0025/0026/0072 and CYR-DOC-0008 remain Unverified in the current registry. Separately, the registry records the original v0.1 editions of CYR-DOC-0074 and CYR-DOC-0083…0096 as Lost — Owner Declared; their standalone v0.2 files are new Draft / Proposed editions, not recovered originals. CYR-DOC-0089 and CYR-DOC-0091 v0.2 are also Draft / Proposed new editions and do not close their Open decision IDs.

## 6. Implementation authorization

Until Gate A and the applicable Gate B contracts close:
- no conforming Lexer/Parser or typed frontend implementation;
- no Cyrastra source-to-IR lowering;
- no source-to-COFF conformance claim;
- no selection of Int64 source identity or Smart Passing path by implementation convenience.

Independent infrastructure and clearly labelled disposable prototypes may proceed, but cannot be merged or reported as language-conforming implementation.

After Gate A closes, implement lexer/parser and semantic checks against the approved grammar and source contract. After Gate B closes, implement logical IR, verifier, ABI classification and the approved physical passing path. Keep process entry, runtime startup and executable linking in their later milestones.

## 7. Current status

- Gate A: **Open**.
- Gate B: **Open**.
- GA-05 profile direction: **ICP-1 Option A accepted**; detailed source Type identity/value/alias/transfer contract: **Open / blocking**.
- GA-07 declaration-order policy: **Open**.
- GA-16 diagnostics authority: **Open**.
- PPP-vs-ABI-only and PPP result/return scope: **Open**.
- Lexer/parser, typed frontend, Cyrastra IR builder/verifier and source-to-COFF pipeline: **not implemented**.
- Compiler milestone progress: **1/10 (10%)**, bootstrap infrastructure only.

This packet is a navigation and consistency aid. It does not replace the canonical registers or make owner decisions.


## 11. Current-state reconciliation — 2026-12-22

This packet predates the accepted ICP-1 owner decision and must be read historically wherever it says the source scalar/profile is wholly unselected or no owner decision exists. Current disposition: ICP-1 Option A direction Accepted for the first compiler only; AUTH-01 Path A/Path B remains unselected; detailed GA-05 remains Open / blocking; Gate A and Gate B remain Open. The exact source Type identity/value/alias/transfer contract, grammar, lexical policy, call effects/termination, Place/ownership proof, IR verifier, ABI and Smart Passing decisions remain to be closed. This reconciliation does not authorize Lexer/Parser, typed frontend, VLU, IR, ABI or source-to-object implementation.


## 12. GA-05 detailed source Type contract follow-up — 2026-12-23

See [GA-05 Detailed Source Type Contract Decision Packet](Cyrastra_GA05_Detailed_Source_Type_Contract_Decision_Packet_2026-12-23.md). It distinguishes accepted ICP-1 Option A premises from twelve unresolved detailed clauses, maps owner restrictions to normative wording and compiler/Gate B proof obligations, and preserves the AUTH-01 and SP-031 blockers. No canonical Gate A or Gate B status changes.


## 2026-12-23 — Minimal normative change-set execution reference

See [P1-01 Minimal Normative Change-Set Execution Plan](Cyrastra_P1_01_Minimal_Normative_Change_Set_Execution_Plan_2026-12-23.md). It is a non-normative navigation aid that maps the existing Gate A and Gate B owner documents to the smallest targeted amendment set. It does not choose AUTH-01 Path A/Path B, approve GA-05 D01–D12, or authorize frontend/IR implementation.
