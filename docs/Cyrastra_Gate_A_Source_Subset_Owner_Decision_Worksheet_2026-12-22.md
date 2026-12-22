# Gate A — Owner Decision Review Checklist

**Date:** 2026-12-22  
**Status:** Review aid — Draft / Proposed; not normative  
**Branch:** `develop`  
**Canonical decision register:** `Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md`  
**Evidence inventory:** `Cyrastra_Gate_A_Source_Grammar_Type_Evidence_Sheet_2026-12-22.md`

## 1. Purpose and document authority

This file is a compact review checklist for the existing Gate A decision proposal. It is not a second decision register and introduces no new language rules.

Use the **Owner Decision Proposal** as the canonical register for GA-01…GA-16. Use the **Evidence Sheet** for the source-backed grammar/type findings. This checklist maps the required review topics to those canonical records and identifies the closure evidence needed before implementation.

This worksheet's recommendations remain Draft / Proposed. It does not approve source grammar or detailed type semantics. The later owner decision accepts the ICP-1 Option A profile direction only; see §12.

## 2. Review checklist

| Review topic | Canonical decision(s) | Evidence / dependency | Closure evidence |
|---|---|---|---|
| P1-01 ends at COFF object, not executable | GA-01 | P1-02/P1-03 boundary; existing Windows target ADR | Explicit owner approval of milestone boundary |
| One source file; no imports/modules/packages | GA-02 | Module system and frontend session contracts | Approved source-unit restriction |
| Ordinary non-generic functions only | GA-03 | Unverified grammar sources 0002/0072 | Approved function category and exclusions |
| Explicit parameter and result types | GA-04 | Unverified type/semantic sources 0003/0025 | Approved annotation policy; no inferred types in slice |
| Exact scalar type inventory | GA-05 | Evidence Sheet §4; 0025 unverified; 0094/0095 downstream drafts | Explicit source type identity, spelling, representation and ABI mapping |
| Direct calls, exact arity/type | GA-06 | Evidence Sheet §5; 0003/0025 unverified; 0084 resolved-symbol boundary | Approved call semantics and source grammar |
| Declaration order / forward calls | GA-07 | Evidence Sheet §5; no verified rule found | Explicit lookup and declaration visibility policy |
| Recursion | GA-08 | Call-graph and recursion semantics | Explicit inclusion or exclusion |
| One straight-line return | GA-09 | Evidence Sheet §§3 and 5; 0026 unverified | Exact return grammar and result compatibility |
| Unit/Void/Never excluded | GA-10 | Evidence Sheet §4 | Explicit subset restriction |
| Locals excluded | GA-11 | Initialization, mutability, scopes and definite assignment | Explicit subset restriction |
| Operators and literal expressions excluded | GA-12 | Numeric semantics and evaluation rules | Explicit subset restriction |
| Branches/loops/exceptions excluded | GA-13 | 0026 unverified; 0091 is IR-level only | Explicit subset restriction |
| Stable resolved symbol identity | GA-14 | CYR-DOC-0084 v0.2 (Draft / Proposed) | Agreed symbol handoff contract and source lookup policy |
| Internal-only symbols; no external linkage | GA-15 | Source linkage/mangling authority; COFF fixture is backend-only | Explicit subset restriction and future linkage owner |
| Deterministic error categories | GA-16 | Diagnostics authority and 0084 coordinate/recovery gaps | Approved diagnostic classes, spans and test oracle policy |

## 3. Seven grammar productions still requiring evidence

The Evidence Sheet identifies these missing or incomplete productions:

1. Ordinary function declaration header.
2. Parameter list and parameter declarations.
3. Result type annotation placement.
4. Function body and statement grammar.
5. Return statement/expression.
6. Direct-call expression and argument list.
7. Visibility and declaration ordering.

Do not create source fixtures by guessing the syntax. The archive's overview is summary evidence; proposed fragments in §27 are not a complete accepted EBNF.

## 4. Recommended review order

1. **GA-01…GA-04:** approve the milestone, source-unit and function/type-annotation boundaries.
2. **GA-05:** keep blocked until source type identity and ABI mapping are evidenced. Do not select `Int`, `Int64`, `Bool` or LLVM types by convenience.
3. **GA-06…GA-09:** approve direct-call, declaration-order, recursion and return restrictions together; these decisions interact.
4. **GA-10…GA-13:** approve exclusions for unit-like results, locals, operators/literals and control flow.
5. **GA-14…GA-16:** define symbol handoff, linkage boundary and diagnostics obligations.
6. Record each decision and its owner in the canonical proposal. Update the Evidence Sheet only when new source evidence is found.

## 5. Gate A exit criteria

Gate A remains **Open** until:

- each GA-01…GA-16 decision in the canonical proposal is explicitly approved, revised or rejected;
- the seven required grammar productions are supported by verified primary-source text or a new owner-approved bounded grammar proposal;
- the exact source scalar type set is approved with a documented ABI dependency;
- name lookup, declaration order, recursion, call and return behavior are unambiguous;
- positive and negative source fixtures can be authored without guessed syntax or semantics.

Until then, do not implement a parser against inferred syntax. Gate B may continue as a dependency review only; it must not freeze source syntax or a scalar type list.

## 4.1 Call graph and effects review questions — 2026-12-22

Use the [Call Graph, Effects and Termination Closure Audit](Cyrastra_P1_01_Call_Graph_Effects_and_Termination_Closure_Audit_2026-12-22.md) alongside GA-06…GA-09 and GA-13. Before those decisions can be closed, the owner review must explicitly answer:

1. Are direct-call arguments limited to parameter references, or may they contain nested call results?
2. If forward calls are permitted, is every cycle rejected when recursion is excluded?
3. Must every admitted callee return normally, and how is this guaranteed or verified?
4. Are exceptional exits, divergence, panic, cleanup and Drop excluded from the bounded profile, or represented in Gate B?
5. Does argument-only PPP remain separate from call-result and function-return transfer while SP-031 is open?
6. What deterministic cycle diagnostic policy is required if GA-08 excludes recursion?

The parameter-reference-only argument option is recommended for review but is not accepted. These questions add no new canonical IDs and do not change any decision status.

## 6. Changelog

- **2026-12-22:** Reframed this file as a review checklist to avoid duplicating the canonical GA-01…GA-16 register. The decision proposal and evidence sheet remain the sources of truth. No owner decision was made or promoted.

## 7. Archive-derived evidence reconciliation (added 2026-12-22)

A further review of the available `Cyrastra_Final_Documents.md` master archive identified detailed Draft / Proposed material relevant to Gate A:

- §27, **Core Grammar Resolution — Phase 1**, including GRR-001…GRR-010;
- §30, **Type Semantics Resolution — Phase 1**, including TSR-001…TSR-014;
- §36, **Core Semantics Integration Audit — Phase 1**, describing the intended frontend stage outputs and semantic invariants.

These are useful surviving project evidence, but they do not upgrade the original CYR-DOC-0002/0003/0025/0026/0072 records from Unverified, and they do not turn Proposed decisions into Accepted rules.

### 7.1 Grammar evidence and limitations

Section 27 proposes, among other things:

- multiword constructs are token sequences, not indivisible lexer tokens (GRR-001);
- explicit `return` is recommended while block-tail-expression rules remain unsettled (GRR-002);
- a `for pattern in expression` form is proposed (GRR-003);
- Pattern is distinct from Expression (GRR-006);
- `break` and `continue` are proposed not to carry values (GRR-007);
- tuple types and function types are distinguished (GRR-008);
- type-alias keyword policy remains Open (GRR-009);
- `Ok` / `Err` is the proposed Result constructor pair (GRR-010).

The normalized fragments in §27.3 do **not** define a complete function declaration production, parameter-list production, function-call expression production, or complete expression precedence grammar. They therefore do not yet authorize concrete source fixtures for the recommended P1-01 slice. A return-statement fragment exists, but that alone does not close function-body or function-signature grammar.

### 7.2 Type evidence and limitations

Section 30.2 retains the proposal that `Int = Int64`, with fixed-width signed/unsigned families. It also notes that the unsuffixed integer literal uses context when unambiguous and otherwise defaults to `Int`. However, the alias `Long = Int64` remains an Open API question (TSR-013), and the original source type semantics record is still Unverified.

Section 30.11 keeps the following relevant decisions Open or Proposed: ordinary integer overflow policy (TSR-001), division edge cases (TSR-003), implicit widening matrix (TSR-004), explicit cast APIs (TSR-005), Void/unit identity (TSR-007), Never (TSR-008), and common numeric type (TSR-014).

For the proposed P1-01 subset, the cleanest candidate remains to avoid arithmetic, conversions, and literals entirely. A single explicit scalar type such as the proposed `Int` may be considered for parameters and results, but this worksheet does not approve it; its source identity and downstream IR/ABI mapping still need an owner decision.

### 7.3 Integration evidence

Section 36.2 describes the expected pipeline as Lexer → Parser → Name Resolution → Type Inference/Checking → Trait/Overload Resolution → Control Flow Analysis → Ownership Analysis → Smart Passing → Cyrastra IR Lowering. The recommended P1-01 restrictions can omit most advanced analyses only if the owner explicitly approves that they are unreachable or unnecessary for the selected subset. Do not silently skip a semantic stage that may still be required for ordinary functions and calls.

Section 36 is itself an integration audit, not a normative replacement for the individual language specifications. Its stage table is useful for dependency tracing, not as a source of new syntax or accepted semantics.

### 7.4 Updated Gate A evidence table

| Topic | Surviving archive evidence | What it establishes | What it does not establish |
|---|---|---|---|
| Function declarations | Broad syntax summary uses `function` and `returns Type`. | Candidate vocabulary and intended style. | Complete production, parameter grammar, attributes/modifiers, body rules. |
| Direct calls | Architecture and lowering contracts refer to calls. | Calls are a required semantic concept. | Source call syntax, resolution/overload policy, argument evaluation grammar. |
| Return | §27.3 gives `ReturnStatement = "return" [ Expression ]`. | Proposed statement form. | Function declaration/body grammar, return-type checking and full expression rules. |
| Types | §3 and §30.2 list fixed-width numeric families and aliases. | Candidate type inventory and proposed `Int = Int64`. | Accepted source type set, all alias identities, complete literal/conversion rules. |
| Control flow | §27 and §30 list proposed restrictions and open semantics. | Several candidate exclusions are aligned with archive proposals. | Complete source execution semantics or final control-flow rules. |
| Semantic pipeline | §36.2 defines stage responsibilities at audit level. | Cross-stage dependency map. | Permission to omit stages or claim their implementation. |

## 8. Revised Gate A conclusion

The archive materially improves traceability but does not close Gate A. The next safe action is to obtain explicit owner decisions on the bounded subset and either (a) verify the original grammar/type sources, or (b) author new, explicitly versioned bounded specifications for the missing function/call productions and selected scalar type. Do not infer missing productions from examples or LLVM fixtures.



## 6. Consolidated owner review packet — 2026-12-22

For a compact decision sequence and per-item recommended disposition, see `Cyrastra_Gate_A_Owner_Decision_Consolidation_Packet_2026-12-22.md`. This remains a review aid, not a second canonical register. Record all final dispositions, owner/date, evidence and linked normative clauses in the canonical Owner Decision Proposal only. No GA status changes are implied.



## 12. ICP-1 reconciliation — 2026-12-22

This worksheet predates the owner decision. The ICP-1 Option A profile direction is Accepted; this does not approve the worksheet's candidate syntax, lexical policy, detailed GA-05 Type contract or any other GA item. AUTH-01 Path A/Path B remains unselected. Historical source authorities remain Unverified. Gate A/Gate B and conforming frontend implementation remain blocked pending their documented closure conditions.
