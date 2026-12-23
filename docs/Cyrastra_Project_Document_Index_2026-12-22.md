# Cyrastra — Project Document Index

**Snapshot:** 2026-12-23  
**Branch:** `develop`  
**Source tree commit:** `accf5e7df1af93ae9d41a4a53d7fde216c2e5c97`  
**Scope:** all 123 tracked Markdown files under `docs/` at this snapshot.

This is a navigation inventory, not a normative authority list. A document's existence, listing here, or presence in the repository does not make its contents Accepted or Implemented. Use the [Document Registry](Cyrastra_Document_Registry.md) for the 106 Canonical IDs and the [Source Verification Matrix](Cyrastra_Source_Verification_Matrix.md) for source provenance/completeness. Use the document's own status and latest explicit owner decision for design authority.

## Target, build and toolchain

- [`ADR_First_Compiler_Target_Windows_x86_64.md`](ADR_First_Compiler_Target_Windows_x86_64.md)
- [`ADR_Stage_0_Implementation_Language_and_Build_System_Proposal_2026-12-22.md`](ADR_Stage_0_Implementation_Language_and_Build_System_Proposal_2026-12-22.md)
- [`Cyrastra_Toolchain_Linker_Artifacts_Release_Pipeline_Audit_2026-12-20.md`](Cyrastra_Toolchain_Linker_Artifacts_Release_Pipeline_Audit_2026-12-20.md)
- [`Proposed_Windows_x86_64_Toolchain_Profile.md`](Proposed_Windows_x86_64_Toolchain_Profile.md)
- [`Windows_x86_64_COFF_Conformance_Plan.md`](Windows_x86_64_COFF_Conformance_Plan.md)

## Governance, memory and roadmap

- [`CyrastraHistory.md`](CyrastraHistory.md)
- [`Cyrastra_Compiler_Progress.md`](Cyrastra_Compiler_Progress.md)
- [`Cyrastra_Document_Registry.md`](Cyrastra_Document_Registry.md)
- [`Cyrastra_Documentation_Continuity_Policy.md`](Cyrastra_Documentation_Continuity_Policy.md)
- [`Cyrastra_Final_Documents.md`](Cyrastra_Final_Documents.md)
- [`Cyrastra_Language_Overview.md`](Cyrastra_Language_Overview.md)
- [`Cyrastra_Open_Source_Project_Readiness.md`](Cyrastra_Open_Source_Project_Readiness.md)
- [`Cyrastra_Philosophy_and_Positioning.md`](Cyrastra_Philosophy_and_Positioning.md)
- [`Cyrastra_Project_Document_Index_2026-12-22.md`](Cyrastra_Project_Document_Index_2026-12-22.md)
- [`Cyrastra_Project_Memory.md`](Cyrastra_Project_Memory.md)
- [`Cyrastra_Source_Verification_Matrix.md`](Cyrastra_Source_Verification_Matrix.md)
- [`RoadmapCyrastra.md`](RoadmapCyrastra.md)

## Subsystem and cross-domain audits

- [`Cyrastra_AST_Source_Ownership_Boundary_Audit_2026-12-22.md`](Cyrastra_AST_Source_Ownership_Boundary_Audit_2026-12-22.md)
- [`Cyrastra_FFI_Platform_SDK_Integration_Audit_2026-12-20.md`](Cyrastra_FFI_Platform_SDK_Integration_Audit_2026-12-20.md)
- [`Cyrastra_GC_Ownership_Pin_Provenance_Integration_Audit_2026-12-20.md`](Cyrastra_GC_Ownership_Pin_Provenance_Integration_Audit_2026-12-20.md)
- [`Cyrastra_GC_Roots_Managed_Lifecycle_Audit_2026-12-20.md`](Cyrastra_GC_Roots_Managed_Lifecycle_Audit_2026-12-20.md)
- [`Cyrastra_Ownership_Source_to_Draft_Traceability_Audit_2026-12-20.md`](Cyrastra_Ownership_Source_to_Draft_Traceability_Audit_2026-12-20.md)
- [`Cyrastra_Primary_Ownership_Memory_Unsafe_Source_Recovery_Audit_2026-12-20.md`](Cyrastra_Primary_Ownership_Memory_Unsafe_Source_Recovery_Audit_2026-12-20.md)
- [`Cyrastra_Runtime_Concurrency_Async_GC_First_Executable_Audit_2026-12-20.md`](Cyrastra_Runtime_Concurrency_Async_GC_First_Executable_Audit_2026-12-20.md)
- [`Cyrastra_Safepoint_Root_Map_Contract_Proposal_2026-12-20.md`](Cyrastra_Safepoint_Root_Map_Contract_Proposal_2026-12-20.md)
- [`Cyrastra_Testing_Security_Release_Engineering_Audit_2026-12-20.md`](Cyrastra_Testing_Security_Release_Engineering_Audit_2026-12-20.md)
- [`Smart_Passing_Architecture_Audit.md`](Smart_Passing_Architecture_Audit.md)
- [`Smart_Passing_Technical_Register.md`](Smart_Passing_Technical_Register.md)

## Compiler slice, Gate A/B and full audit

- [`Cyrastra_Bounded_Compiler_Vertical_Slice_Proposal.md`](Cyrastra_Bounded_Compiler_Vertical_Slice_Proposal.md)
- [`Cyrastra_First_IR_Slice_Specification_Reconciliation_2026-12-22.md`](Cyrastra_First_IR_Slice_Specification_Reconciliation_2026-12-22.md)
- [`Cyrastra_Frontend_Context_Composition_Proposal_2026-12-22.md`](Cyrastra_Frontend_Context_Composition_Proposal_2026-12-22.md)
- [`Cyrastra_Full_Project_Audit_2026-12-22.md`](Cyrastra_Full_Project_Audit_2026-12-22.md)
- [`Cyrastra_Initial_Compiler_Profile_A_Decision_2026-12-22.md`](Cyrastra_Initial_Compiler_Profile_A_Decision_2026-12-22.md) — owner decision selecting temporary ICP-1 Option A while preserving the full Cyrastra language vision for later profiles.
- [`Cyrastra_GA05_Decision_Simulation_2026-12-22.md`](Cyrastra_GA05_Decision_Simulation_2026-12-22.md) — compares three GA-05 options and their Gate A/Gate B consequences.
- [`Cyrastra_GA05_Source_Type_Identity_and_Value_Semantics_Closure_Audit_2026-12-22.md`](Cyrastra_GA05_Source_Type_Identity_and_Value_Semantics_Closure_Audit_2026-12-22.md) — GA-05 source Type identity, representation, value-transfer and ownership evidence audit.
- [`Cyrastra_GA05_Detailed_Source_Type_Contract_Decision_Packet_2026-12-23.md`](Cyrastra_GA05_Detailed_Source_Type_Contract_Decision_Packet_2026-12-23.md) — twelve owner-review cards separating accepted ICP-1 premises from unresolved GA-05 details.
- [`Cyrastra_GA05_Bounded_Int64_Source_Type_Contract_Proposal_2026-12-22.md`](Cyrastra_GA05_Bounded_Int64_Source_Type_Contract_Proposal_2026-12-22.md)
- [`Cyrastra_GA05_Source_Scalar_Type_and_Windows_ABI_Investigation_2026-12-22.md`](Cyrastra_GA05_Source_Scalar_Type_and_Windows_ABI_Investigation_2026-12-22.md)
- [`Cyrastra_Gate_A_Closure_Dependency_Evidence_Readiness_Review_2026-12-22.md`](Cyrastra_Gate_A_Closure_Dependency_Evidence_Readiness_Review_2026-12-22.md)
- [`Cyrastra_Gate_A_Owner_Decision_Consolidation_Packet_2026-12-22.md`](Cyrastra_Gate_A_Owner_Decision_Consolidation_Packet_2026-12-22.md)
- [`Cyrastra_Gate_A_Source_Grammar_Type_Evidence_Sheet_2026-12-22.md`](Cyrastra_Gate_A_Source_Grammar_Type_Evidence_Sheet_2026-12-22.md)
- [`Cyrastra_Gate_A_Seven_Grammar_Productions_Closure_Audit_2026-12-22.md`](Cyrastra_Gate_A_Seven_Grammar_Productions_Closure_Audit_2026-12-22.md)
- [`Cyrastra_Gate_A_Historical_Authority_Recovery_Check_2026-12-22.md`](Cyrastra_Gate_A_Historical_Authority_Recovery_Check_2026-12-22.md)
- [`Cyrastra_P1_01_Bounded_Source_Grammar_Approval_Draft_2026-12-22.md`](Cyrastra_P1_01_Bounded_Source_Grammar_Approval_Draft_2026-12-22.md)
- [`Cyrastra_Gate_A_Source_Grammar_and_Semantic_Authority_Audit_2026-12-22.md`](Cyrastra_Gate_A_Source_Grammar_and_Semantic_Authority_Audit_2026-12-22.md)
- [`Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md`](Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md)
- [`Cyrastra_Gate_A_Source_Subset_Owner_Decision_Worksheet_2026-12-22.md`](Cyrastra_Gate_A_Source_Subset_Owner_Decision_Worksheet_2026-12-22.md)
- [`Cyrastra_Gate_B_CFG_Place_Smart_Passing_Reconciliation_2026-12-22.md`](Cyrastra_Gate_B_CFG_Place_Smart_Passing_Reconciliation_2026-12-22.md)
- [`Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md`](Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md)
- [`Cyrastra_Gate_B_Int64_IR_Type_Profile_Proposal_2026-12-22.md`](Cyrastra_Gate_B_Int64_IR_Type_Profile_Proposal_2026-12-22.md)
- [`Cyrastra_Gate_B_Minimal_IR_Contract_Proposal_2026-12-22.md`](Cyrastra_Gate_B_Minimal_IR_Contract_Proposal_2026-12-22.md)
- [`Cyrastra_Gate_B_Minimal_Structural_IR_Contract_Proposal_2026-12-22.md`](Cyrastra_Gate_B_Minimal_Structural_IR_Contract_Proposal_2026-12-22.md)
- [`Cyrastra_Gate_B_P1_01_Decision_ID_Scope_and_Readiness_Audit_2026-12-22.md`](Cyrastra_Gate_B_P1_01_Decision_ID_Scope_and_Readiness_Audit_2026-12-22.md)
- [`Cyrastra_Gate_B_Smart_Passing_Minimal_Int64_Contract_Proposal_2026-12-22.md`](Cyrastra_Gate_B_Smart_Passing_Minimal_Int64_Contract_Proposal_2026-12-22.md)
- [`Cyrastra_Gate_B_Windows_x64_Int64_ABI_Profile_Proposal_2026-12-22.md`](Cyrastra_Gate_B_Windows_x64_Int64_ABI_Profile_Proposal_2026-12-22.md)
- [`Cyrastra_P1_01_Bounded_Source_Language_Contract_Proposal_2026-12-22.md`](Cyrastra_P1_01_Bounded_Source_Language_Contract_Proposal_2026-12-22.md)
- [`Cyrastra_P1_01_Call_Graph_Effects_and_Termination_Closure_Audit_2026-12-22.md`](Cyrastra_P1_01_Call_Graph_Effects_and_Termination_Closure_Audit_2026-12-22.md)
- [`Cyrastra_P1_01_Frontend_Diagnostics_Contract_Proposal_2026-12-22.md`](Cyrastra_P1_01_Frontend_Diagnostics_Contract_Proposal_2026-12-22.md)
- [`Cyrastra_P1_01_Frontend_Readiness_Matrix_2026-12-22.md`](Cyrastra_P1_01_Frontend_Readiness_Matrix_2026-12-22.md)
- [`Cyrastra_P1_01_Frontend_Stage_Applicability_Proposal_2026-12-22.md`](Cyrastra_P1_01_Frontend_Stage_Applicability_Proposal_2026-12-22.md)
- [`Cyrastra_P1_01_Frontend_to_IR_Implementation_Contract_Proposal_2026-12-22.md`](Cyrastra_P1_01_Frontend_to_IR_Implementation_Contract_Proposal_2026-12-22.md)
- [`Cyrastra_P1_01_Int64_Source_IR_ABI_Smart_Passing_Cross_Contract_Audit_2026-12-22.md`](Cyrastra_P1_01_Int64_Source_IR_ABI_Smart_Passing_Cross_Contract_Audit_2026-12-22.md)
- [`Cyrastra_P1_01_Owner_Decision_Packet_2026-12-22.md`](Cyrastra_P1_01_Owner_Decision_Packet_2026-12-22.md)
- [`Cyrastra_P1_01_PreGate_Engineering_Scaffolding_Readiness_Audit_2026-12-22.md`](Cyrastra_P1_01_PreGate_Engineering_Scaffolding_Readiness_Audit_2026-12-22.md)
- [`Cyrastra_Source_Coordinates_and_Arena_Policy_Review_2026-12-22.md`](Cyrastra_Source_Coordinates_and_Arena_Policy_Review_2026-12-22.md)
- [`Cyrastra_Stage0_Diagnostic_Provenance_Verification_2026-12-22.md`](Cyrastra_Stage0_Diagnostic_Provenance_Verification_2026-12-22.md)

## Historical audits, reviews and checkpoints

- [`Cyrastra_Diagnostics_Spec_Source_Recovery_Review_2026-12-22.md`](Cyrastra_Diagnostics_Spec_Source_Recovery_Review_2026-12-22.md)
- [`Cyrastra_Documentation_Consistency_Audit_2026-12-20.md`](Cyrastra_Documentation_Consistency_Audit_2026-12-20.md)
- [`Cyrastra_End_to_End_Project_Audit_2026-12-21.md`](Cyrastra_End_to_End_Project_Audit_2026-12-21.md)
- [`Cyrastra_First_Vertical_Slice_Reconciliation_Audit_2026-12-21.md`](Cyrastra_First_Vertical_Slice_Reconciliation_Audit_2026-12-21.md)
- [`Cyrastra_Frontend_Lifetime_and_Reset_Contract_Audit_2026-12-22.md`](Cyrastra_Frontend_Lifetime_and_Reset_Contract_Audit_2026-12-22.md)
- [`Cyrastra_IR_to_LLVM_Lowering_Boundary_Proposal_2026-12-22.md`](Cyrastra_IR_to_LLVM_Lowering_Boundary_Proposal_2026-12-22.md)
- [`Cyrastra_Independent_Repository_Audit_2026-12-19.md`](Cyrastra_Independent_Repository_Audit_2026-12-19.md)
- [`Cyrastra_Integrated_Dependency_Map_Audit_2026-12-20.md`](Cyrastra_Integrated_Dependency_Map_Audit_2026-12-20.md)
- [`Cyrastra_Language_Memory_IR_Authority_Reconciliation_Audit_2026-12-20.md`](Cyrastra_Language_Memory_IR_Authority_Reconciliation_Audit_2026-12-20.md)
- [`Cyrastra_Managed_Root_Model_Contract_Proposal_2026-12-20.md`](Cyrastra_Managed_Root_Model_Contract_Proposal_2026-12-20.md)
- [`Cyrastra_P0_01B_Source_Verification_Tranche_01_2026-12-20.md`](Cyrastra_P0_01B_Source_Verification_Tranche_01_2026-12-20.md)
- [`Cyrastra_PR_Integration_Review_2026-12-21.md`](Cyrastra_PR_Integration_Review_2026-12-21.md)
- [`Cyrastra_Progress_Checkpoint_2026-12-20.md`](Cyrastra_Progress_Checkpoint_2026-12-20.md)
- [`Cyrastra_Progress_Checkpoint_Addendum_Primary_Source_Recovery_2026-12-20.md`](Cyrastra_Progress_Checkpoint_Addendum_Primary_Source_Recovery_2026-12-20.md)
- [`Cyrastra_Project_Wide_Audit.md`](Cyrastra_Project_Wide_Audit.md)
- [`Cyrastra_Roadmap_Final_Consistency_Critical_Path_Audit_2026-12-20.md`](Cyrastra_Roadmap_Final_Consistency_Critical_Path_Audit_2026-12-20.md)
- [`Cyrastra_Specification_Recovery_Plan.md`](Cyrastra_Specification_Recovery_Plan.md)
- [`Cyrastra_Technical_Architecture_Review_2026-12-19.md`](Cyrastra_Technical_Architecture_Review_2026-12-19.md)
- [`Cyrastra_Type_Generics_Traits_Grammar_Reconciliation_Audit_2026-12-20.md`](Cyrastra_Type_Generics_Traits_Grammar_Reconciliation_Audit_2026-12-20.md)

## Standalone specifications

- [`specifications/CYR-DOC-0074_Smart_Passing_Formal_Semantics_v0.2.md`](specifications/CYR-DOC-0074_Smart_Passing_Formal_Semantics_v0.2.md)
- [`specifications/CYR-DOC-0083_Place_Model_Borrow_Checking_IR_Contract_v0.2.md`](specifications/CYR-DOC-0083_Place_Model_Borrow_Checking_IR_Contract_v0.2.md)
- [`specifications/CYR-DOC-0084_Typed_AST_Frontend_IR_v0.2.md`](specifications/CYR-DOC-0084_Typed_AST_Frontend_IR_v0.2.md)
- [`specifications/CYR-DOC-0085_Frontend_Pass_Manager_Semantic_Pipeline_v0.2.md`](specifications/CYR-DOC-0085_Frontend_Pass_Manager_Semantic_Pipeline_v0.2.md)
- [`specifications/CYR-DOC-0086_Compiler_Context_Compilation_Session_Multi_Project_Compilation_v0.2.md`](specifications/CYR-DOC-0086_Compiler_Context_Compilation_Session_Multi_Project_Compilation_v0.2.md)
- [`specifications/CYR-DOC-0087_Frontend_Pipeline_Conformance_Verification_v0.2.md`](specifications/CYR-DOC-0087_Frontend_Pipeline_Conformance_Verification_v0.2.md)
- [`specifications/CYR-DOC-0088_Frontend_IR_Boundary_Lowering_Contract_v0.2.md`](specifications/CYR-DOC-0088_Frontend_IR_Boundary_Lowering_Contract_v0.2.md)
- [`specifications/CYR-DOC-0089_IR_Core_Instruction_Set_Value_Model_v0.2.md`](specifications/CYR-DOC-0089_IR_Core_Instruction_Set_Value_Model_v0.2.md)
- [`specifications/CYR-DOC-0090_IR_Memory_Addressing_Pointer_Semantics_v0.2.md`](specifications/CYR-DOC-0090_IR_Memory_Addressing_Pointer_Semantics_v0.2.md)
- [`specifications/CYR-DOC-0091_IR_CFG_Dominance_Analysis_v0.2.md`](specifications/CYR-DOC-0091_IR_CFG_Dominance_Analysis_v0.2.md)
- [`specifications/CYR-DOC-0092_IR_Optimization_Framework_Pass_Manager_v0.2.md`](specifications/CYR-DOC-0092_IR_Optimization_Framework_Pass_Manager_v0.2.md)
- [`specifications/CYR-DOC-0093_IR_Alias_Analysis_Memory_Dependence_v0.2.md`](specifications/CYR-DOC-0093_IR_Alias_Analysis_Memory_Dependence_v0.2.md)
- [`specifications/CYR-DOC-0094_IR_Type_System_Layout_Semantics_v0.2.md`](specifications/CYR-DOC-0094_IR_Type_System_Layout_Semantics_v0.2.md)
- [`specifications/CYR-DOC-0095_IR_Calling_Convention_Function_ABI_v0.2.md`](specifications/CYR-DOC-0095_IR_Calling_Convention_Function_ABI_v0.2.md)
- [`specifications/CYR-DOC-0096_IR_Instruction_Selection_Machine_Code_Generation_v0.2.md`](specifications/CYR-DOC-0096_IR_Instruction_Selection_Machine_Code_Generation_v0.2.md)
- [`specifications/CYR-DOC-0102_Generic_Constraints_Where_Clauses.md`](specifications/CYR-DOC-0102_Generic_Constraints_Where_Clauses.md)
- [`specifications/CYR-DOC-0103_Generic_Associated_Types.md`](specifications/CYR-DOC-0103_Generic_Associated_Types.md)
- [`specifications/CYR-DOC-0104_Generic_Functions_Monomorphization.md`](specifications/CYR-DOC-0104_Generic_Functions_Monomorphization.md)
- [`specifications/CYR-DOC-0105_Self_Hosting_Compiler_Bootstrap_v0.2.md`](specifications/CYR-DOC-0105_Self_Hosting_Compiler_Bootstrap_v0.2.md)
- [`specifications/CYR-DOC-0106_Async_IO_Event_Loop_v0.2.md`](specifications/CYR-DOC-0106_Async_IO_Event_Loop_v0.2.md)
- [`specifications/README.md`](specifications/README.md)

- [`Cyrastra_P1_01_Gate_A_Owner_Decision_Sheet_2026-12-22.md`](Cyrastra_P1_01_Gate_A_Owner_Decision_Sheet_2026-12-22.md) — non-binding owner decision aid for Gate A and lexical/Gate B dependencies.

- [`Cyrastra_Gate_B_Result_Return_Transfer_Closure_Audit_2026-12-22.md`](Cyrastra_Gate_B_Result_Return_Transfer_Closure_Audit_2026-12-22.md) — Gate B audit of logical result/return, ABI transfer and SP-031 scope.

- [`Cyrastra_Gate_B_Place_Ownership_NonApplicability_Proof_Audit_2026-12-22.md`](Cyrastra_Gate_B_Place_Ownership_NonApplicability_Proof_Audit_2026-12-22.md) — Gate B proof obligations for Place/ownership non-applicability.

- [`Cyrastra_Gate_B_Compiler_Owned_Evidence_Pipeline_Audit_2026-12-22.md`](Cyrastra_Gate_B_Compiler_Owned_Evidence_Pipeline_Audit_2026-12-22.md) — Gate B evidence producer/consumer, VLU and invalidation audit.

- [`Cyrastra_Gate_B_Evidence_Lifecycle_and_Invalidation_Contract_Proposal_2026-12-22.md`](Cyrastra_Gate_B_Evidence_Lifecycle_and_Invalidation_Contract_Proposal_2026-12-22.md) — proposed typed evidence lifecycle, VLU handoff and pass invalidation contract.

- [`Cyrastra_Gate_B_Evidence_Pipeline_Authority_Reconciliation_Audit_2026-12-22.md`](Cyrastra_Gate_B_Evidence_Pipeline_Authority_Reconciliation_Audit_2026-12-22.md) — cross-spec authority map for evidence lifecycle and invalidation.

- [`Cyrastra_P1_01_VLU_Contract_Closure_Review_2026-12-22.md`](Cyrastra_P1_01_VLU_Contract_Closure_Review_2026-12-22.md) — VLU boundary closure review and owner-decision list.
- [`Cyrastra_P1_01_Frontend_Semantic_Fact_Producer_Matrix_2026-12-22.md`](Cyrastra_P1_01_Frontend_Semantic_Fact_Producer_Matrix_2026-12-22.md) — semantic fact authority/producer matrix for the P1-01 VLU.\n- [`Cyrastra_P1_01_Semantic_Fact_Minimum_Set_and_Exclusion_Proof_Audit_2026-12-22.md`](Cyrastra_P1_01_Semantic_Fact_Minimum_Set_and_Exclusion_Proof_Audit_2026-12-22.md) — mandatory facts and exclusion-proof requirements for P1-01.
- [`Cyrastra_P1_01_Semantic_Dependency_Authority_Audit_2026-12-22.md`](Cyrastra_P1_01_Semantic_Dependency_Authority_Audit_2026-12-22.md) — cross-contract audit of semantic authority boundaries, producer gaps, effects/termination, Place applicability and SP-031.\n- [`Cyrastra_P1_01_Frontend_Fact_Dependency_Graph_and_Stage_Barriers_Proposal_2026-12-22.md`](Cyrastra_P1_01_Frontend_Fact_Dependency_Graph_and_Stage_Barriers_Proposal_2026-12-22.md) — proposed fact dependency graph and B0–B7 stage barriers.\n- [`Cyrastra_P1_01_Semantic_Producer_Closure_Package_2026-12-22.md`](Cyrastra_P1_01_Semantic_Producer_Closure_Package_2026-12-22.md) — owner-decision order, producer contract checklist and implementation gates.

## Inventory totals

- Markdown files under `docs/`: **116**.
- Standalone specification documents: **20**.
- Specification directory index: `specifications/README.md`.
- The full repository file inventory and non-document implementation/test status are recorded in [Full Project Audit](Cyrastra_Full_Project_Audit_2026-12-22.md).

- [`Cyrastra_Initial_Compiler_Profile_A_Decision_2026-12-22.md`](Cyrastra_Initial_Compiler_Profile_A_Decision_2026-12-22.md) — canonical owner decision selecting ICP-1 Option A for the first working compiler only.
- [`Cyrastra_Full_Project_Audit_2026-12-22.md`](Cyrastra_Full_Project_Audit_2026-12-22.md) — current consolidated project audit and implementation/CI status reconciliation.



## Current-state note

Several pre-ICP-1 review documents were reconciled after the accepted owner decision. Read their dated reconciliation addenda before relying on earlier status summaries. Current state: ICP-1 Option A direction Accepted; AUTH-01 Path A/Path B unselected; detailed GA-05 and Gate A/Gate B Open. Historical source authorities remain Unverified and have not been declared lost.



## Repository checkpoint

At the latest continuation checkpoint, `develop` is `2f74b9f8937e5b4d77b3ebaef376ec3476bf0e2e`, protected `main` is unchanged at `ddad7ff7db119be788a178318b68848ce66c38fa`, and Documentation checks run `51091330621` succeeded on current develop HEAD. `develop` is 995 commits ahead of `main`; no merge is authorized or implied. Branch enumeration does not prove exhaustive historical-source absence. AUTH-01 remains Open; Path B has not been selected.



- [AUTH-01 Master Archive Content Traceability Audit](Cyrastra_AUTH01_Master_Archive_Content_Traceability_Audit_2026-12-22.md) — record-by-record evidence map for the six historical source authorities; distinguishes archive-derived later resolution material from authenticated originals; non-normative.


**AUTH-01 evidence limitation:** the current visible Library inventory contains the consolidated Markdown archive but not its referenced source DOCX or standalone source-specification DOCX files. See the AUTH-01 traceability audit for the bounded Library inventory finding and provenance caveat.


- AUTH-01 traceability audit now includes a second pass over master archive §§36 and 38 for CYR-DOC-0003 (Semantic Analysis) and CYR-DOC-0026 (Control Flow & Execution). These are later integration-audit evidence only, not recovered originals; both records remain Unverified.


- **AUTH-01 archive-wide sweep:** full heading inventory and §14 registry review found no dedicated complete archive section for CYR-DOC-0003 or CYR-DOC-0026. Adjacent sections 32/34/36/38/39/41 are partial proposals, registry summaries or later integration/runtime material; §39 explicitly says frontend/IR records 84–88 were added from summaries and their full texts were not reconstructed. Both historical records remain Unverified. See [AUTH-01 Master Archive Content Traceability Audit](Cyrastra_AUTH01_Master_Archive_Content_Traceability_Audit_2026-12-22.md), §9.


- **AUTH-01 provenance boundary:** exact-ID/title search found CYR-DOC-0003/59317 and CYR-DOC-0026/81537 only in §14 registry rows. No clause-level citation chain or source metadata/checksum/revision lineage links later §§32/34/36/38/41 to either historical source. Treat these as topical correspondence only, not recovered source clauses. Both records remain Unverified; see traceability audit §10.
undefined

- **AUTH-01 foundational/grammar/type pass:** §§1–13 are synopsis evidence for CYR-DOC-0001; CYR-DOC-0002's §14 row points to an unidentified user-edited edition; §§27/30 are later Draft/Proposed grammar/type resolution passes, not authenticated originals for CYR-DOC-0002/0072 or 0025. Legacy ID 58326 collides between CYR-DOC-0012 and 0072; canonical IDs remain distinct. All four records remain Unverified. See [AUTH-01 Master Archive Content Traceability Audit](Cyrastra_AUTH01_Master_Archive_Content_Traceability_Audit_2026-12-22.md), §11.


- **CYR-DOC-0002 recovery follow-up:** prior Cyrastra conversation search found no identity or provenance for the “user-edited edition” mentioned in archive §14. General unavailability of historical DOCX snapshots does not establish a specific owner-declared loss. Keep Unverified; see traceability audit §12.


- **AUTH-01 registry integrity:** full 106-record registry scan confirms three duplicated Legacy ID groups: 58326 (0012/0072), 59382 (0052/0081), and 92741 (0024/0031). Canonical IDs remain distinct. The 58326 collision prevents treating that legacy value as a unique locator for CYR-DOC-0072 without source evidence. See traceability audit §13.

- **AUTH-01 Git-history boundary:** the master archive entered Git as a whole in ddad7ff on 18 December; §27 and §30 were already present in that initial upload. No pre-upload Git snapshots establish the v0.7/v0.8 editorial lineage. The repository tree has no DOC/DOCX/PDF file. The earlier DOCX v1.2 availability claim conflicts with the 22 December visible-Library inventory and is now treated as historical/unverified. See [AUTH-01 Master Archive Content Traceability Audit](Cyrastra_AUTH01_Master_Archive_Content_Traceability_Audit_2026-12-22.md), §§14–15.
- **ICP-1 / archive proposal boundary:** §§27/30 remain Draft / Proposed and are not blanket-approved by ICP-1. No grammar in §27 is the approved P1-01 grammar; no IntN/UIntN family or alias proposal in §30 is accepted by implication. Exact ICP-1 grammar and GA-05 identity/value/alias contract remain Open. See traceability audit §16.
- [`Cyrastra_GA06_GA07_GA08_GA09_GA13_Source_Authority_Evidence_Audit_2026-12-22.md`](Cyrastra_GA06_GA07_GA08_GA09_GA13_Source_Authority_Evidence_Audit_2026-12-22.md) — source evidence classification and dependencies for direct calls, declaration order, recursion, returns and control-flow/effects.

- Gate A owner-review package refreshed: `Cyrastra_Gate_A_Owner_Decision_Consolidation_Packet_2026-12-22.md` §§12–16 now provide GA-06/07/08/09/13 options, conformance cases, Gate B consequences and a decision-record template; `Cyrastra_P1_01_Gate_A_Owner_Decision_Sheet_2026-12-22.md` links to the expanded packet. No owner option selected.

- Gate A → Gate B crosswalk added to `Cyrastra_Gate_A_Owner_Decision_Consolidation_Packet_2026-12-22.md` §17, checked against `Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md`; dependency mapping only, no Gate B IDs closed.


- [`Cyrastra_Gate_B_Readiness_GA06_GA07_GA08_GA09_GA13_Options_Audit_2026-12-22.md`](Cyrastra_Gate_B_Readiness_GA06_GA07_GA08_GA09_GA13_Options_Audit_2026-12-22.md) — option-by-option Gate B coverage, owner-versus-normative decision boundary and remaining closure evidence for GA-06/07/08/09/13.

- Gate A Owner Decision Consolidation Packet §18 links the readiness findings. No Gate A option or Gate B decision ID was closed; ICP-1 direction accepted, detailed GA-05 and Gate A/B remain open; no implementation authorized.


- [`Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md`](Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md) — ID-by-ID minimum amendments to existing v0.2 Gate B drafts; separates reusable invariants, missing normative contracts, conditional obligations and upstream blockers.

- Gate A Owner Decision Consolidation Packet §19 links the change-set review. No owner option or Gate B ID was closed; AUTH-01 and detailed GA-05 remain open; no implementation authorized.


- Gate B minimal normative change-set audit §15 now reconciles the full physical target closure: TYPE-016/017/018/019 and ABI-014/015/016 are explicit requirements for emitted P1-01 calls; ABI-012/013 require explicit profile exclusions to defer; ABI-034 supplies executable target conformance. This is an audit refinement, not ABI selection or Gate B closure.


- Gate B minimal normative change-set audit §17 now includes CYR-DOC-0084 frontend identity/provenance and CYR-DOC-0088 lowering-boundary obligations (TAST and LOWER decisions), coordinated with CYR-DOC-0085/0086. No TAST/LOWER decision closed; no producer/VLU/lowering implementation authorized.


- Gate B minimal normative change-set audit §17.1 records an unresolved authority overlap: CYR-DOC-0094 §17 vs CYR-DOC-0088 LOWER-002 for source-to-IR type mapping. Proposed split (0094 logical IR Type semantics; 0088 boundary mapping/rejection/provenance; GA-05/AUTH-01 source meaning) is not approved; both documents require reconciliation.


- Correction to Gate B minimal change-set audit §17.1: the real conflict is between CYR-DOC-0094 §17 (mapping owner = 0088) and CYR-DOC-0088 §6.1 / §13.2 (mapping delegated to 0094), with LOWER-002 requiring consumer behavior. Candidate owner-review resolution: 0094 owns the sole canonical mapping table; 0088 owns total consumption/rejection/provenance/version validation; 0084 owns frontend references/ErrorType lifecycle; GA-05/AUTH-01 own source meaning/inventory. Not approved; amend both specs consistently before closure.


- Gate B Minimal Normative Change-Set Audit §17.2 provides clause-level proposed redlines for CYR-DOC-0094/0088/0084 and shared mapping conformance obligations. It distinguishes source semantic Type identity from logical IR Type ID. Owner review only; normative specifications remain unedited and TYPE/TAST/LOWER decisions remain Open.


- Gate B Minimal Normative Change-Set Audit §18 reviews TYPE-001/003/005/006/007/022 against ABI-001/002. It separates source type, IR type, declaration, logical signature, ABI-lowered signature and backend function-type identity domains; TYPE-022 ↔ ABI-001/002 ownership remains unresolved and all decisions remain Open. No normative specification or implementation was changed.


- Gate B Minimal Normative Change-Set Audit §19 traces the end-to-end direct-call identity chain across CYR-DOC-0084/0088/0089/0094/0095 and backend/linkage. It distinguishes source Symbol, IR Function, IR Type, LogicalSignature, SSA Value, ABI-lowered signature and backend linkage identities. Symbol-to-Function binding and Function-to-LogicalSignatureId relationship remain unresolved; all related decisions remain Open.


- Gate B Minimal Normative Change-Set Audit §§19–20 map the direct-call identity chain and propose clause-level redlines for SourceSymbolId → IR FunctionId → LogicalSignatureId → ABI-lowered signature. The model remains owner-review material; normative specs and decisions are unchanged/Open.


- Correction after CYR-DOC-0088 §14 primary-text review: LOWER-001 is only lowering-unit granularity, not declaration binding. Direct-call declaration binding/provenance is proposed under 0088 §§5, 6.2, 7.2, 9–11 and LOWER-014/015/016, with LOWER-009 where applicable; LOWER-002 remains source-to-IR Type mapping. All decisions remain Open.


- Gate B audit §20.10 cross-checks CYR-DOC-0085/0086 snapshot/pass ownership for direct-call identity: 0086 owns session/snapshot identity and artifact publication; 0085 owns frontend fact lifecycle; 0088 consumes validated Symbol/snapshot facts and creates IR binding/provenance. No parallel snapshot identity or per-function transaction API is proposed.


- Gate B audit §19 heading and scope now explicitly list CYR-DOC-0088 as part of the reviewed direct-call chain 0084 → 0088 → 0089 → 0094 → 0095.


- Gate B audit §21 reviews call effects, normal-return proof, exceptional/cleanup exits, ABI result ownership and exact SP-031 scope. It clarifies that SP-031 concerns non-call transfer boundaries; logical call-result creation is IR-owned and physical caller extraction/callee placement are ABI-008/CYR-DOC-0095-owned. Gate B register §25 and related audits/roadmap/history/project memory reflect this boundary; all decisions remain Open.


- Gate B audit §22 and related producer/authority documents now define six proposed domain-owned proof contract families and clarify the 0085/0086/0087/0088/0092 lifecycle split. No decisions or implementation status changed.


- Gate B Place/Ownership Non-Applicability Audit §14 evaluates the bounded ICP-1 Int64 feature surface, separates potentially excludable ownership machinery from still-required source binding/call facts, and narrows the proposed cleanup proof to ownership/Drop cleanup only. Gate B audit §23, producer matrix §16, dependency register §27, roadmap/history/memory and owner packet are synchronized. No PLACE/Gate A decision or implementation status changed.


- **GA-05 detailed contract:** ICP-1 Option A direction is Accepted; the new D01–D12 decision packet is a review aid only. AUTH-01 remains unselected, detailed GA-05 remains Open/blocking, and no implementation is authorized.


## Current execution status — 2026-12-23

- Roadmap §7.3.5 and Compiler Progress now reflect the accepted ICP-1 Option A direction, the still-open detailed GA-05 contract, unselected AUTH-01 path and GA-06/07/08/09/13 owner decisions, and the Gate B edit sequence.
- Gate B Minimal Normative Change-Set Audit §§17–22 remains the existing cross-contract edit ledger; no duplicate audit or normative authority was created.
- Compiler implementation progress remains 1/10 (10%). No source compiler implementation is claimed or authorized.
