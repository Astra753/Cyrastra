# Cyrastra P1-01 — Gate A Decision Dependency and Sequencing Matrix

**Document ID:** CYR-P1-01-GATE-A-DECISION-SEQUENCING-MATRIX  
**Version:** 0.1.0  
**Date:** 2026-12-24  
**Status:** Engineering analysis / Proposed — no owner decisions approved  
**Branch:** `develop`  
**Authority:** The canonical Gate A register remains `Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md`. This matrix is not a second register and cannot change decision status.

## 1. Purpose

Batch 1 already contains detailed candidate recommendations for GA-05 and the coupled GA-06/07/08/09/13 set. Repeating those recommendations would add little value. This matrix instead identifies:

- which decisions can be considered independently at the policy level;
- which decisions are coupled and must be resolved as a package;
- which decisions are hard blockers for the P1-01 source-to-object slice;
- which decisions can be deliberately deferred without silently inventing semantics;
- what evidence and fixture families are needed before implementation.

All recommendations remain non-binding. No GA status is promoted by this document.

## 2. Current authority and status baseline

- AUTH-01 Path B is **Selected**: `CYR-SPEC-P1-01 v0.1.0` is a new bounded authority track. Historical source originals remain Unverified.
- ICP-1 Option A direction is **Accepted** for the first compiler only.
- Detailed GA-05 D01–D12 remains **Open / blocking**.
- GA-01…GA-16 retain their individual canonical statuses; there is no blanket approval.
- Gate A and Gate B remain **Open**.
- Grammar Candidate v0.1.1 is non-normative. Its semantic restrictions remain Proposed/Open.
- No conforming Lexer, Parser, typed frontend or source-to-IR implementation is authorized.

## 3. Decision classification

| Decision | Current canonical state | Dependency class | P1-01 consequence |
|---|---|---|---|
| GA-01 milestone boundary | Proposed | Independently decidable policy | Needed to state exactly what object milestone means; does not itself define source syntax. |
| GA-02 source-unit scope | Proposed | Independently decidable policy | One-file choice bounds declaration collection and symbol identity. Multi-file choice would expand the entire profile. |
| GA-03 function category | Proposed | Independently decidable policy | Ordinary non-generic function envelope can be chosen independently, but concrete grammar remains separate. |
| GA-04 annotation policy | Proposed | Independently decidable policy | Explicit annotations can be selected as policy; exact type grammar and equality still depend on GA-05. |
| GA-05 source Type contract | Profile direction Accepted; details Open/blocking | Hard blocker; internally coupled D01–D12 | No source type checking, typed IR signature or source-to-ABI mapping can be frozen until the exact contract and proof obligations close. |
| GA-06 calls | Proposed | Coupled package A | Must define call target class, argument domain, arity/type rule and evaluation order together. |
| GA-07 declaration visibility/order | Open | Coupled package A; depends on GA-14 | Forward calls require stable function identities and a complete call graph. |
| GA-08 recursion | Proposed | Coupled package A; depends on GA-06/07/14 | If recursion is excluded, complete graph construction and cycle diagnostics are required. Acyclicity alone does not prove normal return. |
| GA-09 return behavior | Proposed | Coupled package A; depends on GA-05/06/10/13 | Return operand, result identity, missing/multiple return and call-result rules must agree. |
| GA-10 Unit/Void/Never | Proposed | Coupled package A with GA-05/09 and IR result model | Excluding these categories is a policy choice, but result/terminator semantics must be explicit. |
| GA-11 locals | Proposed | Independently decidable exclusion policy; conditional Gate B expansion if admitted | Excluding locals avoids local initialization/Place obligations; admitting them requires a materially larger frontend and ownership contract. |
| GA-12 expressions/operators | Proposed | Coupled package B with GA-05/06/09/13 | Any literal/operator admission requires exact typing, evaluation, overflow, precedence and IR operation semantics. |
| GA-13 control flow/effects | Proposed | Coupled package A/B; Gate B CFG/effect blocker | One-return syntax does not prove normal return. Callee divergence, exceptions, cleanup and runtime effects must be excluded by contract or represented. |
| GA-14 name/symbol identity | Proposed | Foundational dependency for GA-06/07/08/16 | Stable context-qualified identities, namespaces, duplicate handling and lookup rules precede call graph and semantic diagnostics. |
| GA-15 visibility/linkage | Proposed | Independently decidable policy with ABI/object consequences | Internal-only linkage is a bounded option; public/external declarations require source visibility, symbol and ABI contracts. |
| GA-16 diagnostics | Proposed | Cross-cutting; depends on lexical coordinates, GA-14 and selected grammar | Diagnostic categories, stable codes, spans, ordering and recovery cannot be finalized from DiagnosticEngine transport alone. |

## 4. Coupled decision packages

### Package A — callable function semantics

**Members:** GA-05, GA-06, GA-07, GA-08, GA-09, GA-10, GA-13, GA-14.

Required order:

1. Close GA-14 identity prerequisites: function and parameter namespace model, identifier equality/case policy, duplicate declaration rules, stable declaration IDs and reference binding.
2. Close GA-05 source Type identity, value domain, representation independence, aliases, legal positions, immutable parameter semantics, argument/result transfer and compiler-owned ownership/Drop proof.
3. Choose GA-06 call target and argument forms; specify argument evaluation/sequence behavior.
4. Choose GA-07 declaration visibility/order.
5. If forward calls are admitted and recursion excluded, close GA-08 graph-cycle semantics and diagnostics.
6. Close GA-10 result category and GA-09 return rules.
7. Close GA-13 call effects, normal-return evidence and CFG/exit representation.

**Non-substitution rules:**
- Stable symbol IDs do not define source lookup by themselves.
- Acyclic call graphs do not establish termination or normal return.
- No-Drop proof does not establish absence of divergence, panic, exceptions, unwind or runtime cleanup.
- Logical result semantics do not define physical ABI result extraction.
- Smart Passing argument transfer does not automatically settle SP-031 result transfer.

### Package B — expression and control-flow envelope

**Members:** GA-11, GA-12, GA-13, with GA-05/06/09 dependencies.

A parameter-reference-only expression profile can avoid literal typing and operator semantics, but it must be explicit. Admitting any literal or operator expands the required source type, evaluation-order, overflow/conversion, precedence, IR opcode and verifier contracts. Admitting locals adds scopes, initialization, mutability, Place/ownership and storage rules. Branches/loops add CFG, merge, reachability and effect semantics.

### Package C — source and object boundary

**Members:** GA-01, GA-02, GA-03, GA-04, GA-15.

These can be reviewed as project-policy choices independently of the detailed call/type contract. They still need exact clauses in CYR-SPEC-P1-01 and conformance fixtures before they become implementation rules.

### Package D — diagnostics and lexical contract

**Members:** GA-16 and LEX-01…LEX-11.

GA-16 depends on the accepted source constructs and GA-14 resolution behavior. Lexical encoding, BOM, newline policy, coordinate model, tabs, identifier classes, keyword policy, comments, terminators, literal/operator tokens and EOF/error recovery must be explicit. A byte-based SourceSpan implementation is not itself a user-facing coordinate policy.

## 5. Minimal P1-01 closure-critical set vs deferrable scope

The following is a dependency classification, not an approval recommendation.

**Closure-critical for the proposed P1-01 call/return object slice:**
- AUTH-01 Path B (already selected).
- GA-01 milestone boundary, GA-02 one-unit scope, GA-03 function category, GA-04 annotation policy.
- Detailed GA-05.
- GA-06 call/argument domain and evaluation contract, GA-07 declaration order, GA-08 recursion policy if forward calls exist, GA-09 return, GA-10 result category, GA-13 effects/normal-return contract.
- GA-14 stable symbol identity.
- GA-15 linkage policy for emitted functions.
- GA-16 diagnostics contract sufficient for every admitted construct and rejection.
- Exact lexical and grammar clauses for every admitted token/production.
- Minimum Gate B logical type/signature, call/effect/CFG, ownership applicability proof, ABI classification and verifier contracts.

**Potentially deferrable by explicit exclusion from P1-01:**
- Local declarations (GA-11).
- Literals, arithmetic and other operators (GA-12).
- Public/exported/external declarations (GA-15 alternative).
- Branches, loops and exceptional control flow (GA-13 alternatives).
- Multi-file modules, imports and packages (GA-02 alternatives).
- Generics, methods, closures, async and dynamic dispatch (GA-03 alternatives).

A deferral must appear as an explicit P1-01 exclusion. It does not define the feature's full-language semantics and does not erase the later roadmap requirement.

## 6. Lexical decision order

| Order | Decisions | Reason |
|---:|---|---|
| 1 | LEX-01 encoding; LEX-02 BOM; LEX-03 newline forms | Establish valid byte stream and line boundaries. |
| 2 | LEX-04 coordinate model; LEX-05 tabs | Establish span and diagnostic presentation contract. |
| 3 | LEX-06 identifier classes; LEX-07 keywords/case | Establish token identity and name spelling constraints; coordinate with GA-14. |
| 4 | LEX-08 whitespace/comments; LEX-09 separators/terminators | Establish token boundaries and parser synchronization. |
| 5 | LEX-10 literals/operators | Only after GA-12's admitted expression inventory is selected. |
| 6 | LEX-11 invalid input/EOF/recovery | Finalize deterministic lexical failure and parser handoff behavior. |

This order is a proposed dependency order, not a normative lexical specification.

## 7. Gate B dependencies that remain separate

| Contract | Must establish | Must not be inferred from |
|---|---|---|
| Logical IR type/signature | Source Type → logical IR Type mapping; identity and value preservation | LLVM carrier width or ABI register class |
| Calls/effects/CFG | Call identity, effects, normal-return/divergence and exit kinds | Acyclicity or one syntactic return |
| Place/ownership | Compiler-owned proof that Place/borrow/Drop obligations do not apply to the exact admitted profile | Scalar-looking syntax or absence of locals alone |
| ABI | Target-specific classification of each physical argument/result and call boundary | Source Type identity or logical IR type alone |
| Smart Passing | Semantic transfer invariants and separately selected physical optimization policy | ABI classification alone; PPP-vs-ABI-only remains open |
| Verifier/conformance | Layered checks, provenance, invalidation and negative evidence | Hand-authored LLVM smoke fixtures |

## 8. Required closure evidence

Before Gate A closure, the owner-approved clauses must be represented in CYR-SPEC-P1-01 and the canonical Gate A register, with:
- exact accepted productions and token inventory;
- exact source type/signature/call/return rules;
- namespace and symbol identity rules;
- explicit exclusions and their scope;
- deterministic lexical/semantic diagnostic contract;
- positive and negative fixture definitions with expected outcomes;
- traceability to the corresponding Gate B proof and verifier obligations.

Before implementation authorization, Gate B must additionally close the minimum logical IR, type/signature, CFG/effect, conditional Place/ownership, ABI and verifier contracts. Physical ABI and Smart Passing decisions must remain distinct.

## 9. Explicit non-decisions

This matrix does not:
- approve any GA-01…GA-16 or LEX-01…LEX-11 option;
- select the non-empty parameter/argument restriction or a terminal value producer;
- approve the `Int64` spelling, exact value domain or alias set;
- approve forward calls, recursion rejection or normal-return guarantees;
- settle namespace collisions, evaluation order or diagnostics codes;
- close Gate A or Gate B;
- authorize Lexer/Parser, typed frontend, IR lowering or source-to-object implementation.

## 10. Changelog

- **0.1.0 — 2026-12-24:** Initial dependency and sequencing analysis. Built from the canonical Gate A register, Owner Decision Sheet, Gate A Owner Resolution Batch 1, CYR-SPEC-P1-01 v0.1.0, Grammar Candidate v0.1.1 and existing Gate A/Gate B audits. No owner status changed.


## 10. Current decision reconciliation — 2026-12-25

This sequencing matrix is an engineering analysis and remains non-authoritative. The following canonical statuses supersede its earlier Proposed/Open baseline:

- GA-01/02/03/04 Accepted within ICP-1 by CYR-DEC-GA01-GA04-001.
- GA-05 remains Open/blocking for D09 proof schemas/validators/issuance, D11 registry/mapping implementation and cross-layer conformance, and D12 ABI classifier/backend implementation and conformance.
- GA-06/07/08/09/10/11/12/13 Accepted within ICP-1 by CYR-DEC-GA-CALL-RETURN-001 and CYR-DEC-GA-EXPR-BOUNDARY-001.
- GA-14/15 and minimum GA-16 Accepted within ICP-1 by CYR-DEC-GA14-GA15-GA16-001; GA-16 subcontracts remain Open.
- Concrete grammar and LEX-01…LEX-11 remain Proposed/Open; no Lexer/Parser implementation is authorized.
- Gate A and Gate B remain Open. The decisions do not close logical IR/CFG/effect/VLU/Place/ABI/Smart Passing/verifier contracts or authorize source-to-object implementation.



## 11. Current lexical decision reconciliation — 2026-12-25

CYR-DEC-P1-01-LEX-001 accepts the bounded ICP-1 lexical policy and CYR-SPEC-P1-01 v0.12.0 §5.6 records it. LEX-01/02/03/06/07/08/09/10 and minimum LEX-11 are accepted within ICP-1; LEX-04 canonical byte spans and LEX-05 HT acceptance are accepted, while display/editor coordinates and tab expansion remain open.

The accepted profile is ASCII-only; rejects BOM/non-ASCII bytes; accepts LF/CRLF and rejects standalone CR; uses exact ASCII identifiers and four exact case-sensitive reserved words; admits SP/HT/LF/CRLF whitespace and six punctuation tokens; excludes comments, semicolons, literals and operators; fails fast on the first unsupported byte and uses implicit EOF at [N,N).

The sequencing matrix remains non-authoritative. The seven parser productions, parser recovery, empty-source validity, GA-16 presentation/recovery subcontracts, GA-05 D09/D11/D12 and Gate B remain open. No Lexer/Parser implementation is authorized.


## 12. Current concrete grammar disposition reconciliation — 2026-12-25

CYR-DEC-P1-01-GRAMMAR-001 accepts the seven concrete parser production areas for ICP-1. The authoritative EBNF is CYR-SPEC-P1-01 v0.13.0 §§3.4–3.5 and CYR-P1-01-CONCRETE-GRAMMAR v0.1.0. Empty source is rejected; one or more function declarations are required; parameter/argument lists are non-empty; one-return blocks and bare same-unit calls are defined; parser is fail-fast with no recovery or partial AST publication.

The grammar and lexical inventory are accepted within ICP-1, but this does not close Gate A. GA-05 D09 proof issuance, D11 implementation/conformance and D12 ABI backend implementation/conformance remain open; GA-16 public code catalogue, localization, display coordinates and independent-error precedence remain open. Gate B remains open for CFG/effects/IR/VLU/verifier/ABI/Smart Passing. No Lexer/Parser or source-to-object implementation is authorized.


## 13. Current D09 proof-scope reconciliation — 2026-12-25

CYR-DEC-P1-01-D09-PROOF-SCOPE-001 accepts the ICP-1 applicability inventory and proof subjects. PlaceNonApplicability and OwnershipCleanupNonApplicability remain independent; their producer authorities were previously selected separately. The former covers every typed source role and requires explicit applicability dispositions; the latter covers every parameter/reference/argument/result/return value, transitive callee and the single normal source exit. GA-13 normal-return evidence is independent; runtime exceptional cleanup is not discharged. Proof schemas, validators, proof issuance and implementation remain open. GA-05 D11/D12 implementation/conformance and GA-16 subcontracts remain open; Gate A/B remain open.


## 14. Current D11 concrete identity/mapping reconciliation — 2026-12-25

CYR-DEC-P1-01-D11-TYPE-IDENTITY-001 accepts the bounded ICP-1 SourceTypeId and LogicalIRTypeId schemas and the sole Int64-to-signed-64 logical IR mapping entry. Type semantic/catalog generations are separate from CompilationSnapshotId; type IDs remain stable across compatible snapshots, while mapping evidence and all consumers remain snapshot-bound. Typed identity wrappers, full tuple equality, duplicate-key conflict rejection and explicit cross-generation compatibility are required. Serialized encoding, registry implementation, broader type inventory and cross-layer conformance remain open; LLVM carrier and D12 profile/ABI-only route are accepted, while ABI backend implementation remains open. D11 implementation and cross-layer tests remain necessary; GA-05/Gate A remain Open.


## 15. Current D12 ABI profile and route reconciliation — 2026-12-25

CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001 accepts the exact ICP-1 project ABI profile cyrastra.windows-x86_64.microsoft-x64.int64.v1 for x86_64-pc-windows-msvc/COFF, including LLVM i64 carrier, positional RCX/RDX/R8/R9 and stack argument classification, shadow space, stack alignment, RAX result, register preservation and platform unwind metadata. It explicitly selects ABI-only for ICP-1 direct calls/results; no PPP is required for the trivial scalar boundary and no-call is rejected. ABI classification is mandatory and no implicit route switching is allowed.

Smart Passing remains a separate package for future nontrivial strategy choices; SP-031 remains Open globally. ABI classifier/LLVM backend implementation, frame/unwind emission and source-generated caller/callee conformance remain Open. D12 design is accepted; GA-05/Gate A remain Open.


## 16. D09 evidence schema proposal dependency update — 2026-12-25

The accepted D09 applicability and proof subjects remain unchanged. The non-normative [D09 Proof Evidence Schema and Validation Contract v0.1.0](Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.0.md) now proposes distinct Place/cleanup evidence payloads, complete coverage manifests, explicit non-success states, dependency closure, invalidation and independent VLU validation.

The proposal is not an accepted Gate B contract. CYR-DOC-0085 must close producer/pass lifecycle and frontend dependency schemas; CYR-DOC-0086 must close identity/snapshot/dependency record formats; CYR-DOC-0088 must close VLU capability, atomic acceptance and lowering-preservation records. D09 proof issuance remains blocked until those owners reconcile and validators are implemented. GA-05 and Gate A/B remain Open.
