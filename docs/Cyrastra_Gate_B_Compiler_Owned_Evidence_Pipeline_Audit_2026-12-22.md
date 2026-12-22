# Cyrastra Gate B — Compiler-Owned Evidence Pipeline Audit — 2026-12-22

**Date:** 2026-12-22  
**Status:** Architecture audit / Proposed — no owner decision recorded  
**Branch:** `develop`  
**Scope:** Producer authority, evidence identity, pipeline handoffs, verifier ownership and invalidation for P1-01 Place/ownership non-applicability evidence and dependent Smart Passing / ABI decisions.

## 1. Executive conclusion

The existing proposals describe the required evidence content and the major phase responsibilities, but they do not yet define an implementable evidence lifecycle. In particular, they do not settle the concrete producer authority, canonical evidence identity, dependency graph representation, handoff API, pass mutation model, or exact verifier result contract.

The safest current architecture is a **compiler-owned evidence ledger over an immutable compilation snapshot**, with evidence produced only by named compiler analyses, consumed by later validators through typed handles, and invalidated by dependency changes. This is an engineering recommendation, not an accepted architecture or API.

Three boundaries are critical:

1. A source-profile approval is an authority input, not a proof that a particular compilation unit conforms to it.
2. A profile-conformance / Place-applicability analysis result is a compiler-produced fact, not a claim supplied by the Smart Passing package.
3. PPP validation is a consumer of already-established facts; it must not create source-semantic or ownership facts.

Until the source authority path, GA-05 and relevant Gate B contracts are approved, the pipeline can be designed but cannot truthfully produce a valid P1-01 non-applicability proof. No source frontend, evidence producer, IR verifier, PPP validator or ABI result path is implemented by this audit.

## 2. Evidence reviewed

- [Place / Ownership Non-Applicability Proof Audit](Cyrastra_Gate_B_Place_Ownership_NonApplicability_Proof_Audit_2026-12-22.md)
- [Frontend-to-IR Implementation Contract Proposal](Cyrastra_P1_01_Frontend_to_IR_Implementation_Contract_Proposal_2026-12-22.md)
- [Frontend Stage Applicability Proposal](Cyrastra_P1_01_Frontend_Stage_Applicability_Proposal_2026-12-22.md)
- [Frontend Readiness Matrix](Cyrastra_P1_01_Frontend_Readiness_Matrix_2026-12-22.md)
- [Minimal Structural IR Contract Proposal](Cyrastra_Gate_B_Minimal_Structural_IR_Contract_Proposal_2026-12-22.md)
- [Smart Passing Minimal Int64 Contract Proposal](Cyrastra_Gate_B_Smart_Passing_Minimal_Int64_Contract_Proposal_2026-12-22.md)
- [Gate B Closure Decision Dependency Register](Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md)

CYR-DOC-0083, CYR-DOC-0084, CYR-DOC-0085, CYR-DOC-0087, CYR-DOC-0088 and CYR-DOC-0092 remain distinct authority inputs. Their complete normative originals and exact phase/API contracts are not established by this audit. The proposed VLU is a conceptual read-only handoff, not an approved data structure.

## 3. Evidence classes and authority

| Evidence class | Producer authority | Consumer | What it may establish | What it must not establish |
|---|---|---|---|---|
| Approved source profile | Owner-approved normative source contract / versioned profile registry | Decoder, parser, semantic analysis | Admitted grammar, types, operations and explicit semantic exclusions | That a particular source file conforms |
| Source/AST validity | Lexer/parser and AST integrity checks | Resolver and typed frontend | Well-formed syntax and source provenance | Type correctness, by-value semantics or ownership triviality |
| Binding/resolution facts | Compiler name-resolution pass | Type checking, VLU builder | Stable declaration/reference/callee identities and scopes | Type compatibility or absence of Place |
| Type/signature facts | Compiler type checker and signature validator | VLU builder, logical IR type verifier | Exact source Type identities, signatures, operand/result compatibility | LLVM type or physical ABI classification |
| Control-flow/effect facts | Compiler control-flow and effect analysis | VLU builder, IR verifier | Reachability, admitted exit shape and explicitly modeled call effects | Purity/non-divergence from missing metadata |
| Place/ownership facts | Compiler Place/ownership analysis, or compiler-owned profile-conformance analysis where a proof route is approved | Semantic-preservation verifier, PPP validator | Exact Place/ownership facts or scoped non-applicability | Facts outside its approved type/operation/profile scope |
| VLU validation result | Compiler-owned VLU builder/validator | Cyrastra IR lowering | All required dependencies are present, current and internally consistent | Physical ABI correctness |
| Logical IR verification | Compiler-owned IR verifier phases | ABI lowering and later passes | Structural, SSA, type/signature and carried semantic invariants | Source semantics not represented in IR or target ABI legality |
| PPP proposal | Smart Passing component/package | Compiler PPP validator | Candidate carrier strategy and references to evidence | Source facts, proof validity, ABI placement or acceptance |
| PPP validation result | Compiler-owned PPP validator | ABI lowering | Candidate accepted/rejected under current evidence and target context | Physical register allocation or final machine legality |
| ABI classification | Compiler-owned target ABI classifier | ABI lowering/backend | Physical argument/result classes under exact target profile | Source-language semantic approval |
| Backend validation | LLVM/backend and object verifier | Build/output stage | Target/object legality and object-level invariants | Full source-to-object correctness absent end-to-end source evidence |

A producer must be named by the approved contract. “Compiler-owned” is not enough if multiple passes can assert the same fact without a defined authority and invalidation rule.

## 4. Recommended pipeline and trust boundaries

The following is a responsibility graph, not a requirement for separate processes or classes.

```text
Approved Source Profile (normative authority)
                |
Source Snapshot + Decode + Lex + Parse
                |
AST Integrity + Recovery-State Validation
                |
Name / Declaration Resolution
                |
Type + Signature Validation
                |
Control-Flow + Call-Effect Validation
                |
Place / Ownership Analysis
       OR approved profile-conformance proof
                |
Validated Lowering Unit (VLU) construction + validation
                |
Logical Cyrastra IR lowering
                |
IR verification:
  structural -> type/signature -> semantic preservation
                |
Smart Passing proposal (untrusted candidate), if selected
                |
Compiler-owned PPP validation
                |
Target ABI classification + caller/callee result lowering
                |
Backend verification / object emission
```

Required trust rules:

- Normative source-profile identity must be resolved from an approved registry/version, not supplied by a source file or package.
- Every semantic fact must name its producer, subject, profile, source/IR snapshot and dependencies.
- VLU is read-only and snapshot-bound; it cannot upgrade an unknown fact to “valid”.
- IR lowering translates validated facts and rejects gaps. It does not repair or infer them.
- IR verification reports distinct phase outcomes. Structural success cannot imply semantic or ABI success.
- Smart Passing output is untrusted until the compiler validator accepts it.
- ABI classification is compiler-owned and remains required regardless of PPP selection.
- A failed or missing phase blocks every downstream phase whose preconditions depend on it.

## 5. Minimum evidence lifecycle

### 5.1 Profile authority

The approved source profile should have a stable identity and version. It must define the admitted source feature set, type inventory, binding/passing/return semantics, and explicit exclusions relevant to Place/ownership. It is an authority object, not per-call evidence.

The current state has no approved P1-01 profile: Path A/Path B remains unselected and GA-05 remains blocking. Therefore no valid profile-level proof can currently be issued.

### 5.2 Per-subject analysis evidence

For every subject (type, binding, argument, call, result or return) the compiler needs a scoped result with at least:

- evidence kind and schema version;
- producer identity and producer version;
- approved profile identity/version;
- exact subject identity and operation kind;
- source and typed-IR snapshot identity;
- required type/signature/symbol identities;
- analysis outcome: proven applicable, proven not applicable, or unknown/unsupported;
- dependency identities/revisions;
- provenance references;
- deterministic failure/rejection category.

Do not encode “unknown” as an absent field or default false. It must be an explicit non-success outcome.

### 5.3 VLU assembly

The VLU builder should consume only successful results from required producers. It should verify that every handle refers to the same compilation snapshot and approved profile, that all dependency revisions are current, and that no recovery/error marker enters the lowering unit.

The VLU should hold references/handles to authoritative facts rather than copying booleans such as `ownership_trivial=true`. If a compact summary is required, it must retain traceable references to the producer results that justify it.

### 5.4 IR handoff

The lowering adapter should carry semantic evidence references and source provenance into logical IR wherever the IR contract requires preservation. The exact encoding remains open. It must not mint source Type IDs, Place IDs or ownership facts.

The IR verifier should check that required evidence exists and applies to the exact operation, but it must not impersonate the semantic analysis that produced it. A verifier may validate a proof's structure, scope and freshness; it cannot independently conclude that source-level address identity is impossible unless it runs the approved analysis or checks a formally closed profile proof.

### 5.5 PPP and ABI handoff

The PPP proposal may reference evidence handles. The compiler validator independently resolves those handles and checks subject, scope, profile, freshness, target context and invalidation state. A package-generated “valid” bit is never authoritative.

The ABI classifier consumes the logical signature and target ABI profile. It does not consume PPP as a substitute for source type semantics. If PPP is argument-only, result extraction and callee return placement remain explicit ABI-lowering responsibilities under the separate SP-031 decision.

## 6. Dependency graph and invalidation

Evidence validity is a dependency relation, not a timestamp check. Each result depends on exact semantic inputs.

| Evidence | Minimum dependencies | Must invalidate when |
|---|---|---|
| Profile-conformance result | Approved profile version, source snapshot, AST/recovery state, admitted construct inventory | Profile version, source bytes, AST interpretation or feature inventory changes |
| Binding/resolution result | AST snapshot, scope/declaration graph, name table identity and resolver version | Declaration, scope, spelling, visibility, import or resolver rules change |
| Type/signature result | Resolved bindings, source Type registry/version, type rules, function/call/return nodes | Any binding, type, signature, literal or typing rule changes |
| CFG/effect result | Typed operation graph, call graph, effect rules, return/exit semantics | Calls, edges, effects, control-flow or termination assumptions change |
| Place/ownership result | Typed subject, approved semantic mode, Place rules, operation graph, analysis version | Addressability, mutation, alias, borrow, escape, initialization, Move/Copy, Drop or cleanup facts change |
| VLU | All consumed result identities and revisions, source snapshot, lowering profile and IR contract version | Any dependency changes or any consumed result is invalidated |
| Logical IR semantic evidence | VLU, IR entities, source provenance, type/signature identities | IR transformation changes a covered entity or semantic dependency |
| PPP proposal/validation | Call identity, operands/order, signature, evidence handles, profile, target ABI, backend capabilities, schema version | Any relevant IR, semantic, target, backend or evidence dependency changes |
| ABI classification | Logical signature, target triple, ABI profile/version, layout environment and relevant backend capabilities | Signature, target, profile, layout or classifier changes |

Recommended default: immutable snapshots and derived evidence objects. If an analysis result is invalidated, downstream evidence becomes unusable immediately. Recompute lazily or eagerly, but never silently retain “accepted” status.

A transformation may preserve evidence only if it emits a preservation proof for every dependency it changes. Otherwise it must invalidate the evidence. Stable SSA IDs or unchanged instruction positions do not prove semantic preservation.

## 7. Failure-state model

Use explicit outcomes rather than a single success boolean:

- **NotRun:** producer has not executed.
- **ProvenApplicable:** the fact/analysis applies and its required invariants were established.
- **ProvenNotApplicable:** the approved analysis proves the construct/obligation does not apply within exact scope.
- **Unknown:** evidence is incomplete or cannot establish either outcome.
- **Rejected:** subject violates the approved profile or semantic contract.
- **Stale:** evidence dependencies no longer match the current snapshot.
- **InternalFailure:** producer/validator failed and cannot certify a result.

Only explicitly permitted positive outcomes may pass a downstream precondition. Unknown, rejected, stale and internal failure must fail closed. “ProvenNotApplicable” is not interchangeable with “analysis not run”.

Diagnostics must identify the owning phase and relevant source provenance. A downstream phase should not emit a misleading type or ownership diagnostic when the actual cause is stale/missing upstream evidence; preserve the causal rejection category.

## 8. Phase ownership and verification split

| Phase | Responsible for | Must not claim |
|---|---|---|
| Source-profile loader | Resolve approved profile identity/version | Runtime source conformance |
| Parser/AST validator | Syntax and AST integrity/recovery state | Type, effect or ownership validity |
| Resolver | Binding and callee identity | Type compatibility |
| Type checker | Source Type/signature compatibility | LLVM/ABI classification |
| CFG/effect analysis | Reachability and approved exit/effect facts | Purity/non-divergence without a defined analysis |
| Place/ownership or profile proof producer | Exact applicable facts / exact non-applicability proof | Facts outside its declared subject/profile |
| VLU builder/validator | Completeness, snapshot coherence and dependency freshness | Invent missing semantic facts |
| Logical IR verifier | Structure, SSA, logical types/signatures and preserved semantic evidence | Physical ABI correctness |
| Semantic-preservation verifier | Required fact/provenance preservation and invalidation integrity | Re-run or silently replace upstream semantic authority |
| PPP validator | Proposal integrity and applicability against authoritative evidence | Create source facts or select physical ABI locations |
| ABI classifier/lowering | Physical parameter/result classification and lowering | Approve source semantics |
| Backend verifier | Target/object legality | Claim source conformance without source-generated evidence |

The phase responsibilities may be fused in implementation, but authority and result categories must remain distinguishable.

## 9. Minimal negative conformance matrix

| Test | Expected result |
|---|---|
| Evidence produced for a different source snapshot | Reject as stale; no VLU |
| Type/profile version mismatch | Reject; no type mapping or PPP acceptance |
| Missing Place/ownership analysis and no approved profile proof | Unknown/reject; no VLU |
| Package supplies its own ownership-trivial boolean | Ignore/reject as unauthoritative |
| Evidence subject is a different parameter/call/result | Reject scope mismatch |
| Required evidence is marked ProvenNotApplicable but producer is unapproved | Reject producer authority |
| AST contains recovery/error node in lowered function | Reject VLU |
| IR transformation changes alias/address/ownership-relevant semantics without preservation proof | Invalidate evidence and dependent PPP |
| Callee/signature/argument order changes after PPP proposal | Invalidate proposal and validation |
| Target ABI profile/layout changes after validation | Invalidate physical classification and any target-dependent plan |
| PPP validator fails internally | Fail closed; no accepted plan |
| Unknown evidence is treated as “no Place” | Verifier must reject |
| Argument-only PPP is used as proof of return transfer | Reject scope mismatch; SP-031 remains independent |
| Structural IR verifier passes while semantic evidence is missing | Unit remains not fully verified |

These are proposed conformance families, not existing tests.

## 10. Unresolved contract decisions

1. **Authority path:** Path A historical recovery vs Path B new normative bounded profile vs defer.
2. **Profile registry:** where approved source-profile identities/versions live and who may promote them.
3. **Producer ownership:** whether one combined profile-conformance analysis or multiple Place/ownership analyses own the proof.
4. **Fact schema:** exact evidence kinds, identity domains, status enum, producer identity and dependency fingerprint.
5. **VLU lifecycle:** exact handle model, construction point, lifetime and API; no public schema selected.
6. **Pass manager:** exact mutation/invalidation protocol and preservation-proof format.
7. **Verifier contract:** which phase validates evidence structure, semantic applicability, provenance and freshness; diagnostic ownership.
8. **IR encoding:** how evidence references/provenance are preserved without confusing source Type, logical IR Type, Place and SSA identities.
9. **PPP mode:** mandatory PPP vs approved ABI-only vs no calls; this is separate from evidence production.
10. **SP-031:** argument-only vs result-inclusive PPP vs separate ABI result handling.
11. **Target identity:** exact ABI profile/layout/backend capability fingerprint required for target-dependent evidence.

These are not selected by this audit.

## 11. Recommended closure order

1. Select AUTH-01 and establish an approved source authority.
2. Close GA-05 and the source binding/value/address/ownership semantics.
3. Approve the bounded profile's admitted types and operation inventory.
4. Reconcile with CYR-DOC-0083/CYR-DOC-0088 and define the minimum required Place/ownership facts.
5. Name the compiler-owned proof producer(s) and explicit evidence result categories.
6. Define evidence identities, dependencies, invalidation and VLU validation.
7. Define semantic IR preservation and verifier handoffs.
8. Decide PPP-required / ABI-only / no-call route and close SP-031 independently.
9. Define positive/negative fixtures and only then implement the approved stages.

## 12. Status and non-claims

- This is an architecture audit, not an approved implementation contract.
- No concrete evidence API, schema, pass manager protocol or VLU struct is approved.
- No compiler-owned Place/ownership proof producer or validator is implemented.
- No source profile is approved; Path A/Path B remains unselected.
- GA-05 remains Open / blocking.
- Gate A and Gate B remain Open.
- Place/ownership non-applicability remains unproven.
- SP-031 remains Open; PPP result/return coverage is not inferred.
- No conforming Lexer, Parser, semantic pipeline, Cyrastra IR builder/verifier, PPP validator, ABI lowering or source-to-object path is claimed.
- Compiler implementation progress remains 1/10 (10%).

## 13. Changelog

- **2026-12-22:** Added compiler-owned evidence pipeline audit. Mapped evidence authorities and consumers, proposed snapshot-bound lifecycle and invalidation, separated phase responsibilities, and enumerated negative conformance families. No owner decision or implementation status changed.


## 14. Evidence lifecycle follow-up — 2026-12-22

The [Evidence Lifecycle and Invalidation Contract Proposal](Cyrastra_Gate_B_Evidence_Lifecycle_and_Invalidation_Contract_Proposal_2026-12-22.md) expands the audit into a candidate record shape, producer-authority table, dependency graph, explicit outcomes, snapshot lifecycle, mutation classes, preservation-certificate requirements, VLU acceptance conditions and IR/PPP/ABI handoffs. It is a non-normative follow-up, not an accepted API. The original audit findings and all open statuses remain unchanged.
