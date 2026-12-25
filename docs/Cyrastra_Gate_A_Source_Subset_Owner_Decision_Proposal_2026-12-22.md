# Cyrastra Gate A — Source Subset Owner Decision Proposal

**Date:** 2026-12-22  
**Status:** Draft / Proposed — owner decisions required  
**Branch:** `develop`  
**Scope:** P1-01 compile-to-object source subset only; no executable entry/runtime contract.

## 1. Purpose and evidence boundary

This document turns the Gate A dependencies from the First IR Slice Reconciliation into a concrete decision register. It proposes a deliberately small source-language profile that could later feed the minimal IR slice.

It does **not** approve language syntax or semantics. The original source records CYR-DOC-0002, 0003, 0025, 0026 and 0072 are classified Unverified in the Source Verification Matrix. CYR-DOC-0084 v0.2 is a new Draft / Proposed edition and explicitly does not define grammar, name lookup, overload ranking, source type rules or control-flow semantics. The master archive overview is summary evidence, not a normative grammar.

Accordingly:
- no source code examples are presented as valid Cyrastra;
- no unverified archive statement is promoted to an accepted rule;
- the candidate profile below is a decision proposal, not a compiler implementation specification;
- exact syntax and conformance fixtures remain blocked until grammar authority is resolved.

## 2. Recommended Gate A profile

The recommendation is to approve the **semantic shape** of a narrow subset while keeping its concrete spelling blocked:

- one source file per compilation unit;
- ordinary, non-generic functions;
- explicitly declared parameter and result types;
- direct calls to statically resolved functions;
- exact argument count and type agreement;
- return of an existing parameter value or direct-call result;
- straight-line bodies with no local declarations, operators, branches, loops, exceptions or implicit conversions;
- no process entry point, runtime startup, imports, packages, FFI, variadics, overloads, traits, generics, closures or async;
- only a minimal scalar type set, to be selected after source type and ABI review.

This scope is intentionally smaller than the language overview. It exercises frontend resolution, type checking, function signatures, calls, returns, IR verification and object emission without importing unresolved arithmetic or control-flow semantics.

## 3. Owner decision register

| ID | Decision | Recommendation | Evidence / dependency | Status |
|---|---|---|---|---|
| GA-01 | P1-01 milestone boundary | Accepted within ICP-1 by CYR-DEC-GA01-GA04-001: P1-01 emits a Windows x86-64 MSVC/COFF object only; no process entry, executable linking, startup/runtime initialization, runtime packaging or deployment. | CYR-SPEC-P1-01 v0.40.0 §5.5; COFF object milestone; output gated by GA-16 and Gate B proofs. | Accepted within ICP-1 |
| GA-02 | Source-unit scope | Accepted within ICP-1: one physical source file is exactly one source compilation unit per invocation; no multi-file units, imports, modules, packages, dependency graphs or cross-unit references. | CYR-SPEC-P1-01 v0.13.0 §5.5; SourceUnitId/CompilationSnapshotId boundaries. | Accepted within ICP-1 |
| GA-03 | Function category | Accepted within ICP-1: ordinary free functions only; no generics, methods/receivers, closures/captures, function values/indirect calls, overloads, async/coroutines, variadics, traits/operator overloads or nested functions. | CYR-SPEC-P1-01 v0.13.0 §5.5; GA-06…GA-16 bounded profile. | Accepted within ICP-1 |
| GA-04 | Type annotation policy | Accepted within ICP-1: every parameter and result explicitly annotated; exact canonical source Type identity only; no inference, promotion, implicit conversion, cast, reinterpretation or conversion ranking. Only canonical Int64 is admitted by GA-05. | CYR-SPEC-P1-01 v0.13.0 §5.5; CYR-DEC-GA05-TYPE-CORE-001; CYR-DEC-GA05-D05-001. | Accepted within ICP-1 |
| GA-05 | Initial scalar type inventory | **ICP-1 Option A direction Accepted.** D01, D02, D03, D04 and D10 are now Accepted by CYR-DEC-GA05-TYPE-CORE-001: canonical exact spelling Int64 and profile-scoped semantic identity; signed fixed-width 64-bit mathematical domain −2^63…2^63−1; representation-independent value semantics; empty ICP-1 alias set; exact canonical identity compatibility with no conversions. D05 is Accepted within ICP-1 by CYR-DEC-GA05-D05-001: annotations only on function parameters/results; value-node inventory limited to ParameterReference and DirectCallResult, with call argument contexts separately owned by GA-06. D06 immutable logical binding, D07 logical by-value argument transfer and D08 logical by-value result/provenance are Accepted within the exact scope of CYR-DEC-GA05-TRANSFER-001. Their grammar, call-eligibility/evaluation, and return-expression dependencies remain open. D09 has an Accepted Int64 no-Drop type property and accepted complete applicability/proof subjects under CYR-DEC-P1-01-D09-PROOF-SCOPE-001; proof schemas, validators and issuance remain Open. D11 SourceTypeId/LogicalIRTypeId schemas and the Int64 mapping entry are Accepted. CYR-DEC-P1-01-IR-TYPE-ENTITY-001 also accepts the bounded ICP-1 LogicalIRTypeId-to-module-local-TypeId relation and module-local table ownership; numeric handle representation, allocation, serialization, reclamation, registry implementation and cross-layer conformance remain Open. D12 Windows x64 ABI profile and explicit ABI-only route are Accepted; ABI classifier/backend implementation and conformance remain Open. | Owner decisions §§24–25 and CYR-DEC-GA05-TYPE-CORE-001 / CYR-DEC-GA05-TRANSFER-001; Path B authority CYR-SPEC-P1-01 v0.12.0; CYR-DEC-GA05-DROP-001 v0.2.0; CYR-DEC-GATEB-PLACE-NA-001; CYR-DEC-GATEB-CLEANUP-NA-001. Historical CYR-DOC-0025 remains Unverified; LLVM carrier and ABI do not define source semantics. | **D01/D02/D03/D04/D05/D06/D07/D08/D09 type property/D10 Accepted; GA-05 Open / blocking** |
| GA-06 | Calls | Accepted within ICP-1 by CYR-DEC-GA-CALL-RETURN-001: direct same-unit statically resolved calls only; exact arity/type; ordered ParameterReference-only arguments; no nested calls, indirect calls, overloads or external targets. | CYR-SPEC-P1-01 §5.1; D05/06/07/08; call/effects audit; GA-14 resolved identity dependency. | Accepted within ICP-1 |
| GA-07 | Declaration visibility/order | Accepted within ICP-1: collect complete same-unit function declarations before body/call resolution; forward calls to later declarations are permitted; no foreign/cross-unit target. | CYR-SPEC-P1-01 §5.1; complete declaration inventory and GA-14 identity required. | Accepted within ICP-1 |
| GA-08 | Recursion | Accepted within ICP-1: reject every cycle in the complete resolved same-unit call graph, including self, mutual and longer cycles; forward acyclic calls remain allowed. | CYR-SPEC-P1-01 §5.1; complete snapshot-bound graph; deterministic cycle verdict; GA-16 owns diagnostic details. | Accepted within ICP-1 |
| GA-09 | Return behavior | Accepted within ICP-1: exactly one return as the only executable body operation; operand is a same-function ParameterReference or one admitted DirectCallResult with exact result type; no fallthrough; every function has at least one parameter. | CYR-SPEC-P1-01 §5.1; D05/D08; non-empty lists resolve terminal-producer contradiction. | Accepted within ICP-1 |
| GA-10 | Void/unit/never results | Accepted within ICP-1 by CYR-DEC-GA-EXPR-BOUNDARY-001: every function must explicitly declare and return exact canonical Int64; Unit/Void/Never/inferred/omitted result categories are excluded. | CYR-SPEC-P1-01 §5.2; GA-05 D05; CYR-DEC-GA-EXPR-BOUNDARY-001. | Accepted within ICP-1 |
| GA-11 | Local declarations | Accepted within ICP-1 by CYR-DEC-GA-EXPR-BOUNDARY-001: no source local declarations or local storage; backend-only temporaries/spills remain permitted when unobservable. | CYR-SPEC-P1-01 §5.2; D05/06; Place/Cleanup proofs remain independent. | Accepted within ICP-1 |
| GA-12 | Expressions/operators | Accepted within ICP-1 by CYR-DEC-GA-EXPR-BOUNDARY-001: ParameterReference only in call arguments or sole return; DirectCallResult only as sole return; all other expression families excluded. | CYR-SPEC-P1-01 §5.2; D05; CYR-DEC-GA-CALL-RETURN-001. | Accepted within ICP-1 |
| GA-13 | Control flow | Accepted within ICP-1: only parameter reads, one direct call in return position (if any), and one return; empty source-effect set; compositional normal-return proof over complete acyclic graph; no source panic/throw/unwind/cancel/abort/async/I/O/mutation/cleanup operations. Host/environment resource failures are outside the source-level guarantee. | CYR-SPEC-P1-01 §5.1; call graph/effect summary evidence; independent D09 Place/Cleanup proofs remain required. | Accepted within ICP-1 |
| GA-14 | Name resolution | Accepted within ICP-1 by CYR-DEC-GA14-GA15-GA16-001 v0.2.1: one source-unit function namespace plus one per-function parameter namespace; unique names; exact case-sensitive lookup without normalization; whole-unit declaration collection; snapshot/unit-scoped opaque identities; stale/foreign/invalid bindings fail closed. | CYR-SPEC-P1-01 v0.40.0 §5.3; GA-07; identity/snapshot dependency audits. Concrete SymbolId schema/allocation remains Open. | Accepted within ICP-1 |
| GA-15 | Symbol visibility/linkage | Accepted within ICP-1 by CYR-DEC-GA14-GA15-GA16-001 v0.2.1: all source functions internal to one source compilation unit; no public/exported/external/imported/cross-unit declarations or references. | CYR-SPEC-P1-01 v0.40.0 §5.3. Exact LLVM/COFF linkage, mangling, symbol collision and dead-function emission remain backend-owned/Open. | Accepted within ICP-1 |
| GA-16 | Diagnostics | Minimum GA-16 contract Accepted by CYR-DEC-GA14-GA15-GA16-001; CYR-DEC-GA16-DIAGNOSTIC-CODES-001 additionally accepts stable public ICP-1 code strings/additive compatibility, 1-based logical line and source-byte column, deterministic one-diagnostic-per-SCC cycle grouping, and no lexical/parser recovery. | CYR-SPEC-P1-01 v0.40.0 §§5.4/6. Stable public codes, byte line/column and SCC grouping are Accepted; localized message catalogue/parameters, renderer/source excerpts, display columns/tab expansion, external UTF-16/LSP conversion, independent-error precedence, duplicate-event suppression identity and historical CYR-DOC-0008 recovery/replacement remain Open. | Accepted within ICP-1 (minimum contract) |

## 4. Important type decision: do not infer acceptance from the archive

The archive overview describes a broad numeric family and aliases, including `Int` as an alias for `Int64`. The first vertical-slice audit also records that integer literals default to `Int` in the archive summary.

That is insufficient to approve `Int` or `Int64` for the first compiler slice:
- the standalone 0025 source is Unverified;
- the archive overview is not a complete normative type contract;
- type identity, alias normalization, signedness and representation need a source-level owner;
- the Microsoft x64 ABI family is accepted, but Cyrastra's exact source-type-to-ABI classification is not;
- CYR-DOC-0094 is an IR type/layout proposal and cannot decide source-language type semantics.

**Recommendation:** leave GA-05 explicitly Open. The next type-verification task should establish whether a fixed-width signed integer such as the archive-described `Int64` can be selected without importing unresolved literal, arithmetic or conversion rules. If not, use a different type only when its source contract and ABI mapping are evidenced. Do not select Bool merely because LLVM has an `i1` type.

## 5. Grammar gate — what is and is not known

The available archive summary mentions function declarations and return types, but does not provide complete productions for:
- function declaration header;
- parameter list and parameter type annotation;
- result type annotation;
- function body delimiters;
- return statement/expression;
- direct call expression and argument list;
- visibility and declaration ordering.

The unresolved grammar list also includes multiword tokens, trailing block expressions, generic closing tokens, patterns, function/tuple types, aliases and other forms. Those details are not needed if excluded, but they demonstrate that a complete grammar cannot be reconstructed from the overview.

**Required next artifact:** a clause-level grammar evidence sheet for only the seven productions above, with each item classified as (a) verified primary-source text, (b) archive summary only, or (c) absent/open. Until then, source fixtures must be syntax-neutral test plans, not guessed code.

## 6. Gate A exit criteria

Gate A can be marked complete only when all of the following are true:

1. The owner approves or edits GA-01…GA-16.
2. The exact grammar productions for the selected constructs are supported by verified source evidence or explicitly approved as a new language decision.
3. The exact source scalar type inventory is approved with source-level semantics and a documented ABI mapping dependency.
4. Name resolution, declaration ordering, recursion and visibility decisions are explicit.
5. The selected return and call semantics are explicit, including unsupported forms.
6. Positive and negative source fixtures can be written without guessing syntax or expected semantics.

Until then, Gate B IR schema work may continue as a dependency review, but it must not freeze source syntax or a scalar type list.

## 7. Immediate engineering recommendation

Proceed with a **source-evidence tranche**, not parser implementation:

1. Reinspect all surviving archive material relevant to grammar §4, type §3/§30, semantics §5 and control-flow §4, recording exact provenance and whether each statement is summary or proposal.
2. Build the seven-production grammar evidence sheet.
3. Resolve GA-05 with the source type/layout/ABI authorities.
4. Present the decision register for owner review.
5. Only after owner approval, convert the accepted subset into grammar fixtures and the minimal frontend contract.

## 8. Changelog

- **2026-12-22:** Initial Gate A owner-decision proposal. All recommendations remain Draft / Proposed; no language rule, syntax, scalar type or implementation status is accepted by this document.

## 9. Evidence follow-up — 2026-12-22

The detailed evidence inventory is now recorded in [Gate A Source Grammar & Type Evidence Sheet](Cyrastra_Gate_A_Source_Grammar_Type_Evidence_Sheet_2026-12-22.md).

Key finding: archive §27 is explicitly Draft / Proposed and its grammar fragments are not a complete EBNF. The available material does not supply complete productions for ordinary function declarations, parameter lists or direct-call expressions. Section 30 is also Draft / Proposed. It offers useful type candidates and proposed integer rules, but does not close source type identity, alias policy, or target ABI mapping. Therefore GA-05 remains Open and no source fixtures can yet be authored without guessing syntax.

The evidence sheet also identifies GA-07 (whole-file declaration collection / forward calls) as a newly proposed semantic rule with no supporting source evidence. It must remain an owner decision, not an implementation assumption.


## 10. Gate A closure readiness review — 2026-12-22

Added `Cyrastra_Gate_A_Closure_Dependency_Evidence_Readiness_Review_2026-12-22.md`. This is a decision-by-decision readiness analysis, not a second decision register. It separates owner-decidable project restrictions from missing grammar/semantic evidence and the GA-05 type/ABI blocker, groups coupled decisions, and defines two valid paths for missing historical authority: recover/verify originals or explicitly approve a new bounded language contract. No GA decision is approved and Gate A remains Open.


## 10. Bounded source contract alternative — 2026-12-22

Added `Cyrastra_P1_01_Bounded_Source_Language_Contract_Proposal_2026-12-22.md` as a syntax-neutral alternative if historical source authorities cannot be recovered. It separates the proposed semantic subset from unresolved concrete spelling/punctuation and the GA-05 type/ABI decision. It is not normative, does not approve GA-01…GA-16, and does not authorize parser implementation. The canonical register remains authoritative.


## 10. Declaration collection and resolution follow-up — 2026-12-22

GA-07 and GA-08 require joint review. The archive's §36.2 and CYR-DOC-0084 §8 support the general requirement that names resolve to declaration identities, but do not establish forward-reference or recursion policy. GA-07's whole-file declaration collection/forward-call rule remains an owner proposal. If forward calls are permitted while recursion is excluded, the implementation must detect and reject direct, mutual and longer call-graph cycles; declaration collection alone does not enforce acyclicity. The bounded source contract §17 records the alternatives, recommended phase order, duplicate-name/parameter policy and required conformance cases. No status is changed by this clarification.


## 11. Frontend diagnostics contract follow-up — 2026-12-22

A separate non-normative proposal, `Cyrastra_P1_01_Frontend_Diagnostics_Contract_Proposal_2026-12-22.md`, now reconciles CYR-DOC-0084 diagnostic/provenance constraints with the bounded P1-01 profile. It proposes diagnostic categories, pass gating, cascade control, deterministic ordering, source-span conventions and conformance families. It does not close GA-16. Exact source coordinate units, severity/code taxonomy, wording, error precedence and parser recovery remain open. The standalone CYR-DOC-0008 authority was not found in the current `docs/specifications` directory and must be reconciled before adoption.


## 12. Owner decision consolidation packet — 2026-12-22

Added `Cyrastra_Gate_A_Owner_Decision_Consolidation_Packet_2026-12-22.md` as a review aid. The canonical GA-01…GA-16 register in this document remains authoritative. The packet classifies project-policy decisions, contract-dependent decisions and the GA-05 type/ABI blocker; groups coupled decisions; and defines the owner decision-recording protocol. It does not approve any item or change any status. Gate A remains Open.


## 13. GA-05 source scalar and Windows ABI investigation — 2026-12-22

See `Cyrastra_GA05_Source_Scalar_Type_and_Windows_ABI_Investigation_2026-12-22.md`. [Historical pre-ICP-1 investigation; superseded in part by §24–25.] At the time of this investigation, the archive-listed Int64 was only a candidate, CYR-DOC-0025 remained Unverified, and GA-05 was wholly Open. The owner has since accepted the ICP-1 Option A profile direction. That acceptance does not approve the detailed source Type contract, alias/value/transfer rules, source-to-IR mapping or Windows x64 classification; those remain Open / blocking under §24–25.


## 13. GA-05 source scalar and Windows ABI investigation — 2026-12-22

[Historical pre-ICP-1 investigation; superseded in part by §24–25.] This passage originally treated Int64 as a candidate only. ICP-1 Option A direction is now Accepted, but the platform ABI observations below do not close the detailed source Type identity/value/alias/transfer contract, source-to-IR mapping or ABI classifier. GA-05 remains Open / blocking for those details.


## 14. Decision-ready GA-05 candidate contract — 2026-12-22

See `Cyrastra_GA05_Bounded_Int64_Source_Type_Contract_Proposal_2026-12-22.md`. It is a proposed detailed contract for one canonical signed fixed-width `Int64` type in P1-01, with aliases excluded, exact type identity, parameter/result-only use and forwarding-only expressions. The owner has since accepted the ICP-1 Option A profile direction, including the narrow immutable by-value/no-observable-address-identity boundary. This proposal's detailed Type identity/value/alias/transfer clauses remain Draft / Proposed; GA-05 remains Open / blocking pending normative closure and Gate B mapping.

## 15. Call graph, effects and termination closure audit — 2026-12-22

See [P1-01 Call Graph, Effects and Termination Closure Audit](Cyrastra_P1_01_Call_Graph_Effects_and_Termination_Closure_Audit_2026-12-22.md). The audit identifies a remaining ambiguity in the direct-call argument domain (parameter references only versus nested call results), confirms that a one-return body does not by itself prove normal-returning calls, and traces the dependency between GA-07 forward calls and GA-08 recursion exclusion. If forward calls and recursion exclusion are both selected, every cycle in the resolved call graph must be rejected. Acyclicity supports a bounded termination argument only when internal-only calls, restricted bodies/arguments, no exceptional or cleanup behavior, and approved plain-value type semantics are also established.

The audit recommends parameter-reference-only call arguments for P1-01 as the narrowest candidate, but this is not an accepted rule. It also keeps argument PPP separate from call-result/return handling while SP-031 remains open. Record any final owner decisions only in this canonical register. GA-06…GA-09 and GA-13 remain Proposed/Open; detailed GA-05 remains Open / blocking. No Gate A/B status changes.

## 16. Call-argument, call-graph and normal-return clarification — 2026-12-22

The [P1-01 Call Graph, Effects and Termination Closure Audit](Cyrastra_P1_01_Call_Graph_Effects_and_Termination_Closure_Audit_2026-12-22.md) and subsequent cross-document reconciliation clarify the canonical dependencies:

- **GA-06:** exact arity/type matching does not settle the syntactic/semantic domain of call arguments. Parameter-reference-only and nested-call-result arguments remain alternatives; the narrow option is recommended but not accepted.
- **GA-07 + GA-08:** if whole-file forward calls and recursion exclusion are both selected, every cycle in the resolved call graph must be rejected. This requires compiler-owned graph validation after stable call-edge resolution.
- **GA-09 + GA-13:** a single return statement does not prove normal return of the callee. Divergence, exceptional exits, cleanup and Drop must be excluded by approved source/type semantics or represented and verified downstream.
- **GA-14:** graph edges consume stable resolved declaration identities.
- **GA-16:** cycle diagnostics are conditional on GA-08 and require deterministic grouping/primary-edge/precedence rules under the eventual diagnostic authority.

These are dependency clarifications, not owner decisions. All affected statuses remain Proposed/Open as listed; GA-05 remains Open / blocking; Gate A remains Open. The canonical register remains the only place to record owner dispositions.

## 17. Seven-production grammar closure audit — 2026-12-22

See [Gate A Seven Grammar Productions Closure Audit](Cyrastra_Gate_A_Seven_Grammar_Productions_Closure_Audit_2026-12-22.md). The audit distinguishes partial evidence from complete productions: function declaration, parameter list, result annotation, body/statement and return areas have partial examples/summary evidence; direct-call grammar and visibility/declaration ordering remain unresolved. The syntax-neutral abstract grammar in the bounded source proposal is a category inventory, not concrete EBNF; it leaves lexical terminals, separators, token rules and recovery unspecified.

No production is closed. The audit identifies a required lexical appendix in addition to the seven production areas and recommends selecting the authority path before creating a new normative grammar. This does not select Path A or Path B, approve syntax, or change any GA status. GA-05 remains Open / blocking; Gate A remains Open; conforming Lexer/Parser implementation remains unauthorized.

## 18. Historical authority recovery check — 2026-12-22

The [Historical Authority Recovery Check](Cyrastra_Gate_A_Historical_Authority_Recovery_Check_2026-12-22.md) rechecked the connected Library and repository corpus. No standalone original was found for CYR-DOC-0001, 0002, 0003, 0025, 0026 or 0072. The connected Library exposes the consolidated archive and project navigation files; exact title search returned no separate original. Checked repository trees/searches likewise exposed no standalone source-authority files.

This is a bounded availability result, not proof of permanent loss. Keep all six records Unverified. Path A is not presently retrievable from connected sources; it remains possible if the owner supplies an exact export or authoritative external locator. Path B remains the practical alternative only after explicit owner approval of a new versioned bounded authority. No path is selected here. GA-05 remains Open / blocking; Gate A remains Open; no source rule or implementation authorization changes.

## 19. P1-01 grammar approval draft — 2026-12-22

A separate [P1-01 Bounded Source Grammar Approval Draft](Cyrastra_P1_01_Bounded_Source_Grammar_Approval_Draft_2026-12-22.md) now assembles candidate EBNF, the lexical decision inventory, semantic constraints, diagnostics/recovery requirements and a Gate A/Gate B traceability matrix.

The EBNF is deliberately marked Draft / Proposed. It uses archive-supported declaration vocabulary as partial evidence, but labels direct-call syntax and statement termination unresolved. The lexical contract is an open decision inventory, not an accepted lexer specification. The draft does not choose Path B, approve GA-01…GA-16, select a source type or authorize implementation.

Owner review remains required for all seven production areas, lexical rules, GA-05 source types, name resolution/order/recursion, call effects, diagnostics and the Gate B transfer/verifier boundary. Gate A/B remain Open; GA-05 remains Open / blocking.


## 20. Consolidated owner decision sheet — 2026-12-22

The [P1-01 Gate A Owner Decision Sheet](Cyrastra_P1_01_Gate_A_Owner_Decision_Sheet_2026-12-22.md) consolidates options, non-binding engineering recommendations and downstream consequences for AUTH-01, GA-01…GA-16, the lexical contract and cross-cutting Gate B dependencies.

This is a review aid only. The present document remains the sole canonical Gate A decision register. No option in the sheet is selected by default; owner decisions must be recorded here with rationale and status. Historical status when written: Path A/Path B and ICP-1 were unselected. Current status: ICP-1 Option A is Accepted under §24; AUTH-01 Path A/Path B remains unselected; detailed GA-05, Gate A and Gate B remain Open.


## 20. P1-01 semantic fact minimum-set audit — 2026-12-22

The [Semantic Fact Minimum Set and Exclusion Proof Audit](Cyrastra_P1_01_Semantic_Fact_Minimum_Set_and_Exclusion_Proof_Audit_2026-12-22.md) maps the bounded source profile to mandatory semantic facts and identifies which families could be omitted only by an approved profile-scoped proof. It explicitly rejects deriving Place/ownership/Drop non-applicability from grammar exclusions or inferring normal termination from one return statement.

This is supporting analysis, not a second decision register. Historical status when written: GA-05 was Open / blocking and no owner decisions were changed by that audit. Current status is governed by §24–25: ICP-1 Option A direction is Accepted; detailed GA-05 remains Open / blocking; AUTH-01 and the remaining GA-01…GA-16 decisions remain unresolved unless explicitly dispositioned in this register.


## 21. P1-01 semantic producer closure package — 2026-12-22

The [Semantic Producer Closure Package](Cyrastra_P1_01_Semantic_Producer_Closure_Package_2026-12-22.md) consolidates the required closure sequence before producer APIs can be specified. It identifies AUTH-01 and GA-05 as first blockers, then groups declaration/binding, control flow/calls, effects/cleanup and Place/ownership applicability decisions. It also defines a minimum producer contract template and a fail-closed typed proof requirement for any non-applicability claim.

This is a work-order and acceptance checklist, not a second decision register. Historical status when written: no Gate A option had been selected. Current status under §24: ICP-1 Option A direction is Accepted; detailed GA-05 remains Open / blocking.


## 22. GA-05 source type identity and value semantics closure audit — 2026-12-22

The [GA-05 Source Type Identity and Value Semantics Closure Audit](Cyrastra_GA05_Source_Type_Identity_and_Value_Semantics_Closure_Audit_2026-12-22.md) separates the unresolved source-type decisions: type identity/domain, representation model, aliases, legal positions, value transfer, address observability, ownership/Drop and exact compatibility. It reconciles the bounded Int64 candidate with logical IR, ABI, Place and Smart Passing dependencies.

This is supporting evidence, not a second decision register. Historical status when written: CYR-DOC-0025 remained Unverified, AUTH-01 was unselected, and GA-05 was Open / blocking. **Superseded in part by owner decision §24:** ICP-1 Option A direction is now Accepted, including immutable logical by-value parameter/result semantics and no observable source address identity for the initial profile. CYR-DOC-0025 remains Unverified; AUTH-01 and the detailed GA-05 contract remain Open / blocking.


## 23. GA-05 decision simulation — 2026-12-22

The [GA-05 Decision Simulation](Cyrastra_GA05_Decision_Simulation_2026-12-22.md) compares three coherent alternatives: (A) narrow immutable by-value Int64 with explicit compiler-checked non-applicability proof; (B) Int64 with applicable Place/ownership facts; and (C) defer Int64 and explicitly re-scope P1-01. It records relative Gate A/Gate B consequences, implementation risks and owner prompts.

Historical recommendation before the owner decision in §24: Option A was recommended conditionally and was not yet selected. **Superseded by §24:** ICP-1 Option A direction is Accepted. AUTH-01 remains unselected and GA-05 detailed contract remains Open / blocking. Final dispositions and subsequent refinements must be recorded here, in this canonical register.


## 24. Owner decision — Option A for the initial compiler profile — 2026-12-22

**Owner disposition: Accepted / selected for the first working compiler.** The project will use Option A (narrow immutable by-value Int64 profile) as the temporary initial compiler profile, working label **ICP-1**. The initial profile excludes observable source storage/address identity, borrowing/references, ownership-bearing payload, Drop and hidden cleanup, subject to the exact normative contract and compiler-checkable proof.

**This is not a permanent language restriction.** The exclusions apply only to ICP-1. The broader Cyrastra language vision and previously documented capabilities remain in scope for later profiles and compiler phases. In particular, future work must account for richer types, aliases/conversions, generics, traits/interfaces, aggregates/user-defined types, references/pointers/addressable storage, ownership/borrowing/lifetimes, initialization/move/copy/Drop/cleanup, richer control flow/error handling, async/concurrency and I/O/event-loop capabilities. This is a preservation checklist, not a claim that those features are fully specified today. They must be recovered or explicitly approved, specified, reconciled and tracked in the roadmap before implementation.

The [Initial Compiler Profile A Decision](Cyrastra_Initial_Compiler_Profile_A_Decision_2026-12-22.md) records the lifecycle boundary, extension rules and implementation prerequisites. Option B is deferred to later profiles if the admitted language requires those semantics; Option C is not selected for the current P1-01 objective.

**Closure boundary:** Option A direction is selected, but GA-05's detailed source Type identity/value/alias/transfer contract remains open and blocking until AUTH-01, concrete grammar, full exclusion inventory, compiler-checkable proof and Gate B TYPE/IR/ABI/SP dependencies are closed. This selection is not implementation authorization. AUTH-01 remains Open / unselected; Gate A and Gate B remain Open.


### 25. Register reconciliation after ICP-1 owner decision — 2026-12-22

Section 24 is the latest owner disposition and supersedes older GA-05 recommendations and earlier status summaries in §§3–4 and §§20–23. Historical statements in those sections describe the state when written, not the current decision. GA-05 must now be read as two layers: **ICP-1 Option A direction is Accepted**, while the detailed normative source Type identity/value/alias/transfer contract remains **Open / blocking**. AUTH-01 remains Open; the original source authorities remain Unverified; Gate A and Gate B remain Open. This distinction prevents both errors: treating Int64 as wholly unselected, and treating the detailed GA-05 contract as closed merely because the profile direction was selected.



### 26. Current-status reminder for historical register entries — 2026-12-22

Earlier sections that say “no source type selected” or “Option A not approved” describe the state before §24 and are superseded for the initial compiler profile direction. Current disposition: ICP-1 Option A direction Accepted; detailed GA-05 contract remains Open / blocking; AUTH-01 remains Open / unselected; Gate A and Gate B remain Open. No other GA item is blanket-approved by ICP-1. No conforming frontend or source-to-IR implementation is authorized.


## 27. GA-05 detailed source Type decision packet — 2026-12-23

The [GA-05 Detailed Source Type Contract Decision Packet](Cyrastra_GA05_Detailed_Source_Type_Contract_Decision_Packet_2026-12-23.md) provides D01–D12 review cards. It does not replace this canonical Gate A register or record owner dispositions. Section 24 remains the accepted ICP-1 Option A direction. The detailed source Type contract remains Open / blocking, and AUTH-01 Path A/Path B remains Open / unselected.

The packet's recommendations (including the candidate Int64 spelling, signed 64-bit domain, representation-independent value semantics and empty alias set) are not accepted rules. Record any owner choices here only after AUTH-01 is explicitly resolved and the corresponding normative clauses and conformance obligations are prepared. No implementation authorization follows from the packet.

## 2026-12-23 — GA-05 D01–D12 consistency audit

The non-normative [GA-05 D01–D12 Consistency and Closure Audit](Cyrastra_GA05_D01_D12_Consistency_and_Closure_Audit_2026-12-23.md) reconciles the detailed GA-05 decision cards with GA-06/09, Place/ownership, call/effect, ABI and Smart Passing boundaries. It identifies D05/D07/D08/D09 as coupled closure areas: expression positions must be separately enumerated; direct calls require closed callee/effect evidence; logical result semantics remain distinct from ABI result handling and SP-031; and no-Drop proof cannot imply normal return or absence of runtime cleanup. No Gate A status or owner decision changes. AUTH-01 remains unselected, GA-05 remains Open / blocking, and concrete source grammar/fixtures remain blocked.

## 2026-12-23 — Integrated GA-06/07/08/09/13 audit cross-reference

The [Integrated GA-06/07/08/09/13 Closure Audit](Cyrastra_GA06_GA07_GA08_GA09_GA13_Integrated_Closure_Audit_2026-12-23.md) reconciles the owner option cards with Gate B evidence obligations. It does not replace this canonical decision register. No option selected; GA-06/08/09/13 remain Proposed and GA-07 remains Open. GA-14 stable identity is a prerequisite for graph construction. Forward references plus recursion exclusion require complete call-graph validation. Acyclicity alone does not establish normal return; GA-13 needs compiler-owned callee effect/exit evidence or explicit downstream representation. AUTH-01 remains unselected; no frontend implementation is authorized.


## 2026-12-23 — GA-14/15/16 integrated closure audit

See [GA-14/15/16 Identity, Linkage and Diagnostics Closure Audit](Cyrastra_GA14_GA15_GA16_Identity_Linkage_Diagnostics_Closure_Audit_2026-12-23.md). GA-14 remains Proposed pending source lookup/namespace/scope/identifier-equality and SymbolId lifecycle rules. GA-15 remains Proposed; source visibility, compiler linkage and LLVM/COFF symbol representation must be specified separately. GA-16 remains Proposed pending CYR-DOC-0008 reconciliation, coordinate/code/severity/order/recovery policy. GA-07 is coupled to GA-14; no owner option was selected and no status changed.


## 17. Owner decision — Path B selected (2026-12-24)

The project owner explicitly selected **Path B**: create a new, versioned bounded P1-01 source-language authority rather than treating inaccessible historical originals as recovered. The new authority is `docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.1.0.md` (CYR-SPEC-P1-01 v0.1.0).

This decision authorizes the new specification track only. It does not approve GA-01…GA-16, does not close detailed GA-05, and does not automatically promote the existing recommendations to Accepted. ICP-1 Option A direction remains Accepted as previously recorded. Gate A and Gate B remain Open; conforming Lexer/Parser implementation remains blocked until the relevant clauses and fixtures are approved.


## 18. Path B status reconciliation — 2026-12-24

Section 17 is the current owner disposition for AUTH-01: **Path B is selected** and the new bounded authority track is `CYR-SPEC-P1-01 v0.1.0`. Earlier statements in this register that Path A/Path B remains unselected (including historical follow-ups before §17) describe the state when written and are superseded for the authority-path choice. They must not be used as the current status. This does **not** recover or verify CYR-DOC-0002/0003/0025/0026/0072; those historical records remain Unverified. Path B does not approve GA-01…GA-16, close detailed GA-05, or authorize conforming Lexer/Parser or source-to-IR implementation. Current status remains: ICP-1 Option A direction Accepted; detailed GA-05 Open / blocking; Gate A and Gate B Open. See `Cyrastra_P1_01_Gate_A_Gate_B_Decision_Readiness_Reconciliation_v0.1.0.md`.

## 2026-12-25 — GA-05 partial owner disposition: D01/D02/D03/D04/D10

Under the owner's explicit delegation of bounded technical decisions, the project accepted CYR-DEC-GA05-TYPE-CORE-001. Within ICP-1 only, D01 selects exact case-sensitive source spelling Int64 and one profile-generation-scoped semantic identity; D02 selects signed fixed-width 64-bit mathematical domain −2^63 through 2^63−1; D03 selects representation-independent mathematical value semantics with no source-visible physical representation guarantee; D04 selects an empty source alias set; D10 selects exact canonical source-type identity compatibility and excludes promotions/conversions/casts/reinterpretation.

The normative clauses are recorded in CYR-SPEC-P1-01 v0.2.0 §4.2. The decision does not close D05–D09 or D11–D12 and does not close GA-05, Gate A or Gate B. It does not authorize Lexer/Parser, type checker or source-to-IR implementation. The full-language roadmap retains aliases, conversions, representation-aware facilities and richer type features for later profiles; these ICP-1 restrictions are not permanent language restrictions.

## 2026-12-25 — GA-05 partial transfer disposition: D06/D07/D08

CYR-DEC-GA05-TRANSFER-001 accepts the bounded ICP-1 logical semantics: immutable parameter binding without source-observable storage identity; logical by-value argument transfer without source borrow/reference/Place/caller-storage capability; and logical by-value results with expression provenance distinct from physical ABI return transport. Physical copies are not mandated; backend spills/materialization and unobservable storage sharing remain permitted. Ordinary call-result extraction/placement belongs to ABI lowering, not SP-031.

The decision does not close D05 grammar/expression inventory, GA-06/07/08 call eligibility/order, GA-09/13 return/exits, D09 ownership/Place/Drop/Cleanup proof, D11 mapping schemas or D12 ABI/Smart Passing route. GA-05, Gate A and Gate B remain Open; no implementation authorized. CYR-SPEC-P1-01 advanced to v0.3.0.

## 2026-12-25 — GA-05 partial D09 type-property disposition

CYR-DEC-GA05-DROP-001 accepts that the exact canonical built-in ICP-1 Int64 source type contains only its abstract mathematical integer value, has no embedded reference/ownership-bearing payload, and has no user-defined Drop or per-value source ownership destruction obligation. This is a type-level semantic property, not an inference from LLVM i64, machine width or ABI class.

Function-level PlaceNonApplicability and OwnershipCleanupNonApplicability remain independent, Open proof families. Their producers, schemas, complete subject/call/exit coverage, snapshot binding, invalidation and consumer validation remain unresolved. Runtime exceptional cleanup, effects and normal-return guarantees are not discharged. No Place analysis omission is authorized; GA-05/Gate A/Gate B remain Open.

## 2026-12-25 — Gate B D09 producer authority disposition

CYR-DEC-GATEB-PLACE-NA-001 selects Frontend Profile Conformance Analysis as the sole producer of profile-scoped PlaceNonApplicability. CYR-DEC-GATEB-CLEANUP-NA-001 selects Source Ownership/Drop Cleanup Analysis as the sole producer of the independent OwnershipCleanupNonApplicability result. These are Gate B evidence-architecture decisions, not additional GA-05 language rules.

The complete P1-01 type/operation/applicability inventory, call/exit coverage, proof schemas, validators and proof issuance remain Open. D09 function-level proofs are not established; no Place/ownership analysis omission is authorized. GA-05 and Gate A/B remain Open.

## 2026-12-25 — Gate B source-to-logical-IR mapping architecture disposition (D11/D12 partial)

Under the delegated technical-decision authority, CYR-DEC-TYPE-MAP-001 accepts the bounded mapping architecture: source type meaning/identity, logical IR type identity, LLVM carrier identity and target ABI classification are distinct domains; an explicit versioned, semantics-preserving mapping relation connects source types to logical IR types; mapping is target-independent, fail-closed, snapshot/dependency-bound and consumed as immutable evidence by VLU. CYR-DOC-0088 owns the mapping relation/preservation obligations; CYR-DOC-0089/0094 own logical IR type entities/well-formedness; CYR-DOC-0095 owns downstream target ABI classification.

This partially resolves the architectural portions of GA-05 D11 and D12 only. Concrete SourceTypeId/LogicalIRTypeId schemas, scope/allocation/interning rules, the ICP-1 Int64 mapping entry, LLVM carrier selection, Microsoft x64 ABI classification, and the PPP-vs-approved-ABI-only-vs-no-call route remain Open. No mapping entry or ABI path is inferred from this architecture decision. GA-05 remains Open / blocking; Gate A and Gate B remain Open; no conforming frontend or source-to-IR implementation is authorized.


## 26. Current GA-14/15/16 disposition reconciliation — 2026-12-25

The current normative source authority is CYR-SPEC-P1-01 v0.40.0. CYR-DEC-GA14-GA15-GA16-001 v0.2.1 accepts GA-14/15 and the minimum GA-16 contract within ICP-1; CYR-DEC-GA16-DIAGNOSTIC-CODES-001 accepts the additional bounded code, coordinate and SCC subcontracts. Older statements in historical audit sections saying GA-14/15/16 remain Proposed describe the state when those audits were written and are superseded by this §26 and the current owner-decision table in §3.

- **GA-14 Accepted within ICP-1:** one function namespace per source unit and one parameter namespace per function; unique declarations; exact case-sensitive lookup without normalization; whole-unit declaration collection; opaque snapshot/unit-scoped identity; stale, foreign, invalid and recovery bindings fail closed. Concrete SymbolId schema/allocation/serialization remain Open.
- **GA-15 Accepted within ICP-1:** all functions are internal to the one source compilation unit; no public/exported/external/imported/cross-unit source declarations or references. Exact LLVM/COFF linkage/mangling and symbol emission remain backend-owned/Open.
- **GA-16 Accepted within ICP-1:** structured stable categories, producer phase, snapshot provenance, primary/related spans, deterministic ordering, half-open UTF-8 byte spans, Error-only source diagnostics, invalid/recovery isolation, internal-failure separation and no COFF object on frontend errors or failed required proofs. CYR-DEC-GA16-DIAGNOSTIC-CODES-001 additionally accepts stable public code strings/additive compatibility, 1-based logical line/source-byte column, one deterministic diagnostic per SCC and no lexical/parser recovery. Localization/message parameters, renderer/source excerpts, display columns/tab expansion, external UTF-16/LSP conversion, independent-error precedence, duplicate-event suppression and historical CYR-DOC-0008 recovery/replacement remain Open.

These dispositions do not close Gate A/Gate B, resolve D09 proof issuance/validation, complete D11/D12 implementation/conformance, or authorize Lexer/Parser implementation. Gate A and Gate B remain Open; compiler implementation progress remains 1/10 (10%).


## 27. Current GA-01…GA-04 disposition reconciliation — 2026-12-25

CYR-DEC-GA01-GA04-001 and CYR-SPEC-P1-01 v0.11.0 accept GA-01…GA-04 within ICP-1/P1-01. Older statements in historical sections describing these rows as Proposed are superseded by this §27 and the current owner-decision table in §3.

- **GA-01 Accepted:** one Windows x86-64 MSVC/COFF object output only; no process entry, executable link, startup/runtime initialization, runtime packaging or deployment.
- **GA-02 Accepted:** one physical source file per compilation invocation; no multi-file units, imports, modules, packages or cross-unit references.
- **GA-03 Accepted:** ordinary free functions only; generic, method, closure, async, variadic, trait/operator-overload, function-value and nested-function categories excluded from ICP-1.
- **GA-04 Accepted:** explicit annotations for every parameter/result; exact canonical source Type identity; no inference or conversions. Exact Int64 remains the only admitted source type under GA-05.

These are first-profile boundaries only. They do not define full-language feature semantics or remove later milestones from the roadmap. GA-05 D09 proof issuance/validation and remaining GA-16 presentation contracts remain open. D11/D12 bounded design decisions are accepted; implementation/conformance remain open. Gate A/B remain Open; compiler implementation progress remains 1/10 (10%).


## 28. LEX-01…LEX-11 bounded ICP-1 lexical disposition — 2026-12-25

[CYR-DEC-P1-01-LEX-001](decisions/CYR-DEC-P1-01-LEX-001_ICP1_Lexical_Profile_v0.1.0.md) accepts the bounded lexical profile within ICP-1/P1-01. The current normative parent is CYR-SPEC-P1-01 v0.12.0 §5.6.

| Lexical decision | Accepted disposition within ICP-1 | Remaining Open scope |
|---|---|---|
| LEX-01 — Source encoding/repertoire | ASCII source bytes only; bytes 0x80–0xFF rejected; source bytes preserved unchanged | Full-language UTF-8/Unicode support |
| LEX-02 — BOM | No BOM; never stripped; first BOM byte rejected | Full-language BOM policy |
| LEX-03 — Newlines | LF and CRLF accepted; CRLF is one logical line break; standalone CR rejected; no normalization | Full-language newline policy beyond ICP-1 |
| LEX-04 — Coordinates | Canonical half-open byte spans; derived 1-based logical line and 1-based source-byte column | Display/editor coordinates, source excerpts and external UTF-16/LSP conversion |
| LEX-05 — Tabs | HT accepted as whitespace | Tab expansion and visual/display columns |
| LEX-06 — Identifiers | ASCII `[A-Za-z_][A-Za-z0-9_]*`; exact byte equality | Unicode and escaped identifiers |
| LEX-07 — Keywords | Exact case-sensitive reserved words `function`, `returns`, `return`, `Int64`; maximal identifier scan before keyword classification | Full-language contextual/reserved keyword policy |
| LEX-08 — Whitespace/comments | SP, HT, LF, CRLF only; no comments; unsupported controls/comment introducers rejected | Comment syntax in later profiles |
| LEX-09 — Separators/terminators | Punctuation exactly `(){},:`; no semicolon; body termination is governed by the one-return ICP-1 grammar boundary | Full-language statement terminators and separators |
| LEX-10 — Literals/operators | Numeric/string/character literals, operators and all unlisted token families rejected | Future expression token inventory under later GA-12 profiles |
| LEX-11 — Invalid input/EOF/recovery | First unsupported byte yields one one-byte lexical error and fail-fast stop; parser not invoked; EOF is implicit at `[N,N)` | Parser recovery is prohibited; public ICP-1 codes accepted; display/external coordinates and multi-error precedence remain Open; empty source is invalid under the accepted grammar |

The lexical decision and grammar decision together approve the bounded ICP-1 lexical/parser profile. Gate A and Gate B remain Open. No Lexer/Parser implementation is authorized. Compiler implementation progress remains 1/10 (10%).


## 29. ICP-1 concrete grammar and parser boundary — 2026-12-25

[CYR-DEC-P1-01-GRAMMAR-001](decisions/CYR-DEC-P1-01-GRAMMAR-001_ICP1_Concrete_Grammar_and_Parse_Boundary_v0.1.0.md) accepts all seven concrete parser production areas within ICP-1/P1-01. The normative grammar is incorporated in the current CYR-SPEC-P1-01 v0.40.0 §§3.4–3.5 (originally published in v0.13.0) and republished in [CYR-P1-01-CONCRETE-GRAMMAR v0.1.0](specifications/Cyrastra_P1_01_Concrete_Grammar_v0.1.0.md).

- SourceFile requires one or more FunctionDeclarations and implicit EOF; empty source is invalid.
- Function declarations are ordinary free functions with non-empty parameter lists, exact Int64 result annotations and one-return blocks.
- Calls are bare same-unit function identifiers, admitted only as the sole return operand; arguments are non-empty caller ParameterReferences.
- No trailing commas, semicolons, comments, literals, operators, modifiers, attributes, generics or other excluded token families.
- Parser consumes EOF and is fail-fast: first syntax error stops parsing; no recovery, partial AST publication or downstream semantic pass.

The former Grammar Candidate v0.1.5 is superseded and retained as provenance in v0.1.6. Gate A remains Open due D09 proof issuance/validation and remaining GA-16 presentation/precedence subcontracts; D11/D12 design decisions are accepted but implementation/conformance remain Open; Gate B remains Open. No Lexer/Parser implementation is authorized. Compiler implementation progress remains 1/10 (10%).


## 30. ICP-1 D09 applicability and proof-subject closure — 2026-12-25

Accepted [CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0](decisions/CYR-DEC-P1-01-D09-PROOF-SCOPE-001_ICP1_Place_and_Cleanup_Proof_Scope_v0.2.0.md). The decision fixes the complete typed ICP-1 construct inventory and independent subjects for PlaceNonApplicability and OwnershipCleanupNonApplicability. Place coverage includes every declaration/binding/reference/call/argument/result/return role; cleanup coverage includes every parameter/reference/argument/result/return value, transitive callee and the single normal source exit. GA-13 normal-return evidence remains independent. Runtime exceptional cleanup is outside D09. Evidence schemas, validators, proof issuance and implementation remain open. D11/D12 bounded design decisions are accepted; their implementation/conformance remain open. Gate A/B remain open. No implementation authorized.


## 31. ICP-1 D11 concrete type identities and mapping entry — 2026-12-25

Accepted [CYR-DEC-P1-01-D11-TYPE-IDENTITY-001](decisions/CYR-DEC-P1-01-D11-TYPE-IDENTITY-001_ICP1_Type_Identity_and_Mapping_Entry_v0.1.0.md). The decision fixes separate typed tuple schemas for SourceTypeId and LogicalIRTypeId, with semantic/catalog generations distinct from CompilationSnapshotId. The exact source identity is (CYR-SPEC-P1-01, ICP-1, generation 1, BuiltinInt64); the exact logical identity is (CYR-DOC-0094, P1-01-LogicalTypeCatalog, generation 1, SignedInteger{bit_width=64}). The sole mapping rule is P1-01-SOURCE-INT64-TO-IR-SIGNED-I64 v1, target-independent and semantics-preserving. Full tuple equality, typed identity domains, duplicate-key conflict rejection and explicit cross-generation compatibility prevent silent identity collapse.

This closes the concrete D11 identity/mapping entry design only for ICP-1. The module-local TypeId relationship is accepted for ICP-1 by CYR-DEC-P1-01-IR-TYPE-ENTITY-001. Numeric handle representation, allocation, serialization, registry/interner implementation and cross-layer conformance remain Open. D12's bounded Windows x64 ABI-only route is accepted; classifier/backend implementation and conformance remain Open. GA-05 and Gate A remain Open; no implementation authorized.


## 32. ICP-1 D12 Windows x64 ABI profile and ABI-only route — 2026-12-25

Accepted [CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001](decisions/CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001_ICP1_Windows_x64_ABI_and_ABI_only_Route_v0.1.0.md). The exact bounded profile is cyrastra.windows-x86_64.microsoft-x64.int64.v1, target x86_64-pc-windows-msvc, COFF, fixed-prototype same-unit native functions with the exact signed-64 logical type. LLVM i64 is the backend carrier while source/logical signedness remains separately identified. Parameters 1–4 map positionally to RCX/RDX/R8/R9; 5+ use the stack; calls reserve 32-byte shadow space and obey 16-byte stack alignment; scalar results use RAX; register preservation and platform-required unwind metadata are mandatory.

The explicit ABI-only route is selected for ICP-1 direct calls/results; no PPP is required for this trivial scalar boundary, and the no-call route is rejected because direct calls are accepted. ABI classification and compiler validation remain mandatory; unsupported or failed classification rejects emission. Smart Passing remains a separate shipped package for future nontrivial strategy choices; SP-031 remains Open globally.

The profile/route design is accepted only. ABI classifier/backend implementation, COFF frame/unwind emission, caller/callee conformance, source-generated COFF tests and GA-05 closure remain Open. No implementation authorized.


## 33. D09 evidence schema and validation proposal — 2026-12-25

Published [P1-01 D09 Proof Evidence Schema and Validation Contract v0.2.3](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.2.3.md) as a non-normative Gate B proposal. It defines separate Place and OwnershipCleanup evidence envelopes, exact typed subject-role coverage, fail-closed result states, snapshot/source-unit/provenance/dependency binding, independent completeness validation, conservative invalidation and separate VLU acceptance.

The proposal does not alter accepted D09 applicability/subject decisions or producer authorities. It does not close proof issuance, CYR-DOC-0085/0086/0088 hosting contracts, validator implementation, serialization, identity encoding or cache/API decisions. GA-05 remains Open; Gate A/B remain Open. No proof instance or implementation is claimed.


## 34. D09 evidence state-model refinement — 2026-12-25

The proposed CYR-P1-01-D09-EVIDENCE-SCHEMA was refined to v0.1.1. The immutable proof record now carries a producer outcome; independent validation has a separate verdict; freshness is resolved externally and does not mutate the proof. NotRun/Missing are lookup states and Stale is a validation state. Place and cleanup validation contracts remain separate. This is a non-normative Gate B proposal only; proof issuance and CYR-DOC-0085/0086/0088 hosting contracts remain Open.


## 41. Current GA-16 diagnostic subcontract disposition — 2026-12-25

CYR-DEC-GA16-DIAGNOSTIC-CODES-001 accepts the ICP-1 public diagnostic code registry, additive code compatibility, 1-based logical line/source-byte column, one deterministic cycle diagnostic per SCC and exact no-recovery alignment with the accepted lexer/parser contracts.

The remaining Open GA-16 items are localized message catalogue/parameters, renderer/source excerpts, display columns/tab expansion, external UTF-16/LSP conversion, independent-error precedence, duplicate-event suppression identity and historical CYR-DOC-0008 recovery/replacement. The full CYR-DOC-0008 source remains unavailable/unverified.

## 42. Current D11 IR Type entity and D12 ABI disposition — 2026-12-25

D11's SourceTypeId/LogicalIRTypeId tuples and Int64 mapping entry are Accepted. CYR-DEC-P1-01-IR-TYPE-ENTITY-001 additionally accepts, for ICP-1 only, the stable LogicalIRTypeId to module-local TypeId resolution and module-local table ownership. CYR-DOC-0094 TYPE-001/002 are partially resolved for the sole signed-64 entity. Numeric handle representation, allocation, IRModule stable identity, serialization, reclamation, full type inventory and cross-layer implementation/conformance remain Open.

D12's bounded Windows x64 ABI profile and explicit ABI-only direct-call route are Accepted. General CYR-DOC-0095 ABI schema, classifier/backend implementation, COFF frame/unwind emission and source-generated conformance remain Open. Smart Passing SP-031 remains Open outside the bounded ICP-1 scalar call route.

Gate A and Gate B remain Open; compiler implementation progress remains 1/10 (10%).


## 43. Current D09 evidence schema and conformance baseline — 2026-12-25

The current accepted D09 applicability and proof-subject decision is CYR-DEC-P1-01-D09-PROOF-SCOPE-001 v0.2.0. The current normative logical evidence schema is CYR-P1-01-D09-EVIDENCE-SCHEMA v0.3.0, accepted by CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001. It is not a wire format or implementation authorization. Its current unit reference is compilation_unit_identity_ref, an opaque reference to the conceptual CompilationUnitId domain accepted under SESSION-002.

The current conformance baseline is CYR-P1-01 Conformance Matrix v0.2.50 with 376 unique scenarios, all Blocked. P1-D09-001…014 cover independent Place/cleanup proof completeness, exit and call dependencies, snapshot compatibility, target-only reuse, environment admission, VLU module context and atomic publication.

The current D09 frontend/snapshot/VLU integration audit is v0.2.2; the Gate B Evidence Producer Authority Matrix is v0.2.11. Proof schema acceptance, proof issuance, independent validators, concrete 0085/0086/0088 hosting interfaces and executable conformance remain Open. Gate A/B remain Open; compiler implementation progress remains 1/10 (10%).


## 44. Accepted D09 logical evidence schema — 2026-12-25

Accepted CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001 and CYR-P1-01-D09-EVIDENCE-SCHEMA v0.3.0 as the normative logical evidence envelope and validation contract for ICP-1. It defines separate Place and OwnershipCleanup payloads, exact typed coverage, immutable producer outcomes, independent validator verdicts, dependency/freshness/invalidation rules, VLU consumption and lowering-preservation obligations.

This is logical schema acceptance only. Concrete 0085/0086/0088 identity/fact/VLU interfaces, encodings, APIs, algorithms, proof issuance, independent validator implementation and executable conformance remain Open. Gate A/B remain Open; compiler implementation progress remains 1/10 (10%).


## 45. Current VLU/lowering reconciliation for accepted D09 schema — 2026-12-25

Updated CYR-DEC-0088-VLU-001 to v0.3.1 and CYR-DOC-0088 to v0.4.0. They now explicitly reconcile with accepted D09 proof scope and logical evidence schema v0.3.0. Function VLU/module-context architecture, atomic acceptance and Preserve/Recompute/Invalidate obligations remain accepted; concrete capability/handle, publication/lifetime and preservation-record representations remain Open. D09 integration audit v0.2.5 and Evidence Producer Authority Matrix v0.2.14 record the current cross-spec state. Gate A/B remain Open; compiler progress remains 1/10 (10%).
