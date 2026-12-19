# Cyrastra — Standalone Specifications

This directory contains standalone specification files with explicit Canonical IDs and provenance.

## Reconstructed/new editions

| Canonical ID | Document | Version | Source/provenance |
|---|---|---:|---|
| CYR-DOC-0083 | [Place Model & Borrow Checking IR Contract](CYR-DOC-0083_Place_Model_Borrow_Checking_IR_Contract_v0.2.md) | 0.2 | New edition based on archive §§32, 34, 36 and registry summary; original v0.1 remains Lost — Owner Declared |

This edition is Draft / Proposed and requires cross-specification review.

## Archive-derived specifications

| Canonical ID | Document | Version | Source |
|---|---|---:|---|
| CYR-DOC-0102 | [Generic Constraints & Where Clauses Semantics](CYR-DOC-0102_Generic_Constraints_Where_Clauses.md) | 0.1 | Master archive §16; standalone original not confirmed |
| CYR-DOC-0103 | [Generic Associated Types & Associated Type Semantics](CYR-DOC-0103_Generic_Associated_Types.md) | 0.1 | Master archive §22; standalone original not confirmed |
| CYR-DOC-0104 | [Generic Functions & Monomorphization Semantics](CYR-DOC-0104_Generic_Functions_Monomorphization.md) | 0.1 | Master archive §24; standalone original not confirmed |

All three remain **Draft / Proposed**. These files preserve available archive text; they are not recovered WritingBlock originals and their presence does not imply acceptance.

## Governance

- [Document Registry](../Cyrastra_Document_Registry.md)
- [Source Verification Matrix](../Cyrastra_Source_Verification_Matrix.md)
- [Documentation Continuity Policy](../Cyrastra_Documentation_Continuity_Policy.md)


### Review status

CYR-DOC-0083 v0.2 has a provisional cross-spec review recorded in §18. No direct contradiction was found in the surviving Ownership & Lifetime and Core Semantics Integration archive evidence. The review is not a full compatibility proof; PLACE-001…PLACE-025 remain open and dependent Pointer Provenance, Type Layout, CFG and IR contracts still require formalization.

- [CYR-DOC-0084 — Typed AST & Frontend Intermediate Representation v0.2](CYR-DOC-0084_Typed_AST_Frontend_IR_v0.2.md) — new edition from surviving archive summaries; v0.1 owner-declared lost; Draft / Proposed.

- [CYR-DOC-0088 — Frontend–IR Boundary & Lowering Contract v0.2](CYR-DOC-0088_Frontend_IR_Boundary_Lowering_Contract_v0.2.md) — new edition from surviving integration audit material; v0.1 owner-declared lost; Draft / Proposed.

- [CYR-DOC-0089 — IR Core Instruction Set & Value Model v0.2](CYR-DOC-0089_IR_Core_Instruction_Set_Value_Model_v0.2.md) — new edition from surviving registry summary and integration audit; v0.1 owner-declared lost; Draft / Proposed.

- [CYR-DOC-0090 — IR Memory, Addressing & Pointer Semantics v0.2](CYR-DOC-0090_IR_Memory_Addressing_Pointer_Semantics_v0.2.md) — new edition from surviving registry/integration summaries; v0.1 owner-declared lost; Draft / Proposed.

- [CYR-DOC-0091 — IR Control Flow Graph & Dominance Analysis v0.2](CYR-DOC-0091_IR_CFG_Dominance_Analysis_v0.2.md) — new edition from surviving registry/integration summaries; v0.1 owner-declared lost; Draft / Proposed.


- [CYR-DOC-0094 — IR Type System & Layout Semantics v0.2](CYR-DOC-0094_IR_Type_System_Layout_Semantics_v0.2.md) — new edition from surviving registry and integration summaries; v0.1 owner-declared lost; Draft / Proposed. TYPE-001…TYPE-030 remain Open; cross-spec review is provisional.

- [CYR-DOC-0095 — IR Calling Convention & Function ABI v0.2](CYR-DOC-0095_IR_Calling_Convention_Function_ABI_v0.2.md) — new edition from surviving registry and integration summaries; v0.1 owner-declared lost; Draft / Proposed. ABI-001…ABI-034 remain Open; cross-spec review is provisional.

- [CYR-DOC-0096 — IR Instruction Selection & Machine Code Generation v0.2](CYR-DOC-0096_IR_Instruction_Selection_Machine_Code_Generation_v0.2.md) — new edition from surviving registry and integration summaries; v0.1 owner-declared lost; Draft / Proposed. CODEGEN-001…CODEGEN-034 remain Open; cross-spec review is provisional.


- [CYR-DOC-0093 — IR Alias Analysis & Memory Dependence v0.2](CYR-DOC-0093_IR_Alias_Analysis_Memory_Dependence_v0.2.md) — new edition from surviving registry and IR/memory integration constraints; v0.1 owner-declared lost; Draft / Proposed. ALIAS-001…ALIAS-028 remain Open; cross-spec review is provisional.


- [CYR-DOC-0092 — IR Optimization Framework & Pass Manager v0.2](CYR-DOC-0092_IR_Optimization_Framework_Pass_Manager_v0.2.md) — new edition from surviving registry summary and current IR integration contracts; v0.1 owner-declared lost; Draft / Proposed. OPT-001…OPT-030 remain Open; cross-spec review is provisional.


- [CYR-DOC-0085 — Frontend Pass Manager & Semantic Pipeline v0.2](CYR-DOC-0085_Frontend_Pass_Manager_Semantic_Pipeline_v0.2.md) — new edition from surviving registry summary and current frontend/IR integration contracts; v0.1 owner-declared lost; Draft / Proposed. FRONT-001…FRONT-025 remain Open; cross-spec review is provisional.


- [CYR-DOC-0086 — Compiler Context, Compilation Session & Multi-Project Compilation v0.2](CYR-DOC-0086_Compiler_Context_Compilation_Session_Multi_Project_Compilation_v0.2.md) — new edition from surviving registry summary and current frontend/IR integration contracts; v0.1 owner-declared lost; Draft / Proposed. SESSION-001…SESSION-028 remain Open; cross-spec review is provisional.

- [CYR-DOC-0087 — Frontend Pipeline Conformance & Verification v0.2](CYR-DOC-0087_Frontend_Pipeline_Conformance_Verification_v0.2.md) — new edition from surviving registry/archive summary and current frontend/session/lowering contracts; v0.1 owner-declared lost; Draft / Proposed. FPC-001…FPC-025 remain Open; no executable conformance suite is claimed.

- [CYR-DOC-0074 — Smart Passing Formal Semantics v0.2](CYR-DOC-0074_Smart_Passing_Formal_Semantics_v0.2.md) — new edition from surviving archive summaries and current contracts; v0.1 owner-declared lost; Draft / Proposed. SP-001…SP-032 remain Open; no package implementation or passing conformance suite is claimed.

- [CYR-DOC-0105 — Self-Hosting & Compiler Bootstrap v0.2](CYR-DOC-0105_Self_Hosting_Compiler_Bootstrap_v0.2.md) — new edition from surviving Stage 0/1/2 archive summary and current build/compiler contracts; v0.1 owner-declared lost; Draft / Proposed. SH-001…SH-024 remain Open; no bootstrap implementation is claimed.

- [CYR-DOC-0106 — Async I/O & Event Loop v0.2](CYR-DOC-0106_Async_IO_Event_Loop_v0.2.md) — new edition from surviving archive architecture summary and current runtime/IR contracts; v0.1 owner-declared lost; Draft / Proposed. AIO-001…AIO-032 remain Open; no Event Loop or platform backend implementation is claimed.
