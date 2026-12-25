# Cyrastra P1-01 — Clause-Level Normative Edit Checklist — 2026-12-25

**Version:** 0.2.0  
**Status:** Non-normative editorial/engineering checklist; reflects recorded AUTH-01 Path B disposition; no new owner decisions made  
**Branch:** develop  
**Purpose:** Map existing Gate A and Gate B decision IDs to the canonical owner document, minimum change, closure evidence and blockers.  
**Rule:** The canonical owner register records decisions; the owning specification defines the contract. This checklist is navigation, not a second authority.

## 1. Editing rules

1. Preserve existing document ownership. Do not copy normative text into this checklist.
2. Keep every unresolved choice labelled Proposed/Open/Owner choice.
3. Reuse an existing clause when it already states the invariant; amend only the P1-01 profile boundary or missing acceptance criteria.
4. New clauses are justified only where an existing owner document has no adequate contract.
5. Conformance fixtures follow owner approval; no guessed Cyrastra syntax.
6. Source-level semantics must not be decided by IR/LLVM/ABI convenience.
7. No changes to `main`; no implementation authorization implied.

## 2. Gate A source decisions — upstream blockers

| Decision | Canonical decision owner | Normative owner / evidence source | Minimum edit or disposition | Closure evidence | Current status |
|---|---|---|---|---|---|
| AUTH-01 | Gate A Source Subset Owner Decision Proposal; historical-authority recovery register | CYR-SPEC-P1-01 v0.1.0; historical CYR-DOC-0001/0002/0003/0025/0026/0072 provenance | Path B selected: new versioned bounded authority; historical originals remain Unverified and are not reconstructed | Owner disposition recorded; new authority/version and non-recovery boundary documented | **Path B Selected**; original records Unverified |
| GA-01/02 | Gate A source subset register | P1-01 bounded source-language authority | State compilation-unit and compile-to-object boundary; no executable entry/runtime | Approved profile and deterministic rejection tests | Proposed |
| GA-03/04 | Gate A source subset register | P1-01 grammar/type authority | Exact ordinary-function and explicit annotation grammar; exclusions | Verified productions + lexical tests | Proposed |
| GA-05 D01–D12 | GA-05 Detailed Source Type Contract Decision Packet; canonical Gate A register | Source Type authority; TYPE/ABI docs consume, not own source semantics | Decide canonical signed Int64 identity, domain, aliases, legal positions, value preservation, transfer and source-to-logical mapping | Owner disposition for each D01–D12 + source/type conformance cases | ICP-1 Option A direction accepted; detailed contract Open/blocking |
| GA-06 | Gate A register | Source call/evaluation authority; CYR-DOC-0003 if authenticated or approved P1-01 authority | Decide call argument domain, arity/type rules, sequencing and nested-call policy | Positive/negative grammar and evaluation-order cases | Proposed |
| GA-07 | Gate A register | Source declaration/name-resolution authority; TAST consumer in 0084 | Decide whole-file declaration collection, forward references, duplicates and declaration identity | Binding inventory and unresolved/duplicate cases | Open |
| GA-08 | Gate A register | Source call-graph semantics; CFG/IR consume result | Decide recursion policy and direct/mutual/long-cycle rejection if excluded | Complete resolved graph + cycle fixtures | Proposed |
| GA-09 | Gate A register | Source return/control-flow authority | Decide return operand domain, fallthrough, normal-return and non-returning behavior | Return/fallthrough/callee termination fixtures | Proposed |
| GA-10/11/12 | Gate A register | Source type/expression/local semantics | Explicitly exclude or define unit/never, locals, operators/literals/conversions | Parser/type rejection fixtures after grammar approval | Proposed |
| GA-13 | Gate A register | Source control-flow/effect authority; 0091 only owns IR CFG | Decide straight-line profile, panic/exception/unwind/divergence/cancellation boundary | Call effect + normal-return proof and negative cases | Proposed |
| GA-14 | Gate A register | CYR-DOC-0084 frontend identity contract consumes source lookup rules | Stable declaration binding for every reference; unresolved/ambiguous states | Identity/provenance and lookup fixtures | Proposed |
| GA-15 | Gate A register | Source visibility/linkage authority + CYR-DOC-0095 physical mapping | Distinguish source visibility, compiler linkage and object symbols | Same-unit linkage and symbol collision tests | Proposed |
| GA-16 | Gate A register | CYR-DOC-0008 if authenticated or approved diagnostic authority; 0084/0085 consume | Stable diagnostic categories, source coordinates, ordering/recovery and output policy | Deterministic malformed-input diagnostics | Proposed |

**Gate A stop condition:** no conforming Lexer/Parser, positive source fixtures or source Type checker until AUTH-01, exact grammar and required GA decisions are approved.

## 3. Gate B — frontend identity, facts and lowering boundary

| Decision family | Owning document | Minimum normative edit | Required evidence / test | Dependency |
|---|---|---|---|---|
| TAST declaration/reference/type identity (0084) | CYR-DOC-0084 Typed AST | Stable IDs, identity scope, resolved/unresolved/ambiguous states, source provenance, snapshot association | Duplicate/unresolved binding and stale-reference tests | AUTH-01, GA-07/14/15 |
| Frontend pass/fact lifecycle (0085) | CYR-DOC-0085 Frontend Pass Manager | Producer ownership, prerequisites, stage barriers, explicit outcomes, failure propagation | Missing/unknown/stale/internal-failure producer tests | Source authorities + 0086 |
| Snapshot compatibility (0086) | CYR-DOC-0086 | Canonical compilation snapshot identity and exact compatibility/dependency revisions | Stale source/profile/config invalidation tests | Source profile and producer contracts |
| Semantic facts | Domain authority and producer; producer matrix is index only | Each fact defines subject, scope, producer, provenance, dependencies and outcomes | Per-fact positive/negative/stale tests | Gate A semantics |
| VLU | VLU closure review + owner decisions; implementation boundary consumed by 0088 | Unit granularity, immutable accepted object vs verdict, snapshot, dependency closure, lifetime, atomicity, module context, failure policy | Atomic accept/reject, stale dependency, partial output tests | 0085/0086 and semantic producers |
| LOWER-001/002/006/007/009/015/016 | CYR-DOC-0088 Frontend-to-IR | Unit boundary, source-to-IR mapping, return/call lowering, order/effect preservation, provenance and semantic preservation | Source-to-IR traceability and negative lowering cases | GA-05/06/09/13; VLU |
| LOWER-003/004/005 | CYR-DOC-0088 + CYR-DOC-0083 | Preserve Place/Move/Copy/Borrow/Drop when applicable; otherwise require scoped compiler proof | Place/ownership non-applicability proof and invalidation cases | GA-05 and PLACE decisions |
| LOWER-008 | CYR-DOC-0088 + CYR-DOC-0074/0095 | PPP handoff only if selected; otherwise explicit ABI-only boundary | No unvalidated plan influences lowering | SP-008/010/013/014 and ABI |

## 4. Gate B — IR, CFG, Type, ABI, Place and Smart Passing

### 4.1 Core IR — CYR-DOC-0089

| IDs | Required disposition/edit | Classification |
|---|---|---|
| IR-001/002 | Define one-module/function/entry-block containment and SSA identity/use ordering for parameters and call results | Amend / hard |
| IR-004/005 | Exact one-block terminator and admitted operation shapes; decide normal vs exceptional/non-returning exits | Amend / hard |
| IR-006 | Reuse conservative unknown-effect invariant; define P1-01 call effect summary/consumer behavior | Reuse + narrow / hard |
| IR-007/008 | Preserve Place and ownership facts or require scoped non-applicability proofs | Conditional / hard if applicable |
| IR-009 | Separate structural, type/signature, semantic-preservation, effect and ABI verifier outcomes | Amend / hard |
| IR-012/013 | Source provenance and direct call to resolved function identity with ordered logical args/result | Amend/add / hard |
| IR-003/010/011/014/015/016/018 | Keep broader CFG/regions/constants/runtime/textual/multi-result/interchange features deferred with explicit scope | Defer |
| IR-017 | Exceptional CFG may be deferred only if source profile closes exceptional/non-returning behavior | Conditional semantic blocker |

### 4.2 CFG — CYR-DOC-0091

| IDs | Required disposition/edit | Classification |
|---|---|---|
| CFG-001/002 | One-function/one-block CFG unit and entry identity/lifetime | Narrow / hard |
| CFG-004/011 | Exceptional/cleanup reachability and Drop obligations: model or prove excluded | Conditional |
| CFG-017/019 | Verifier phase ownership; intraprocedural dominance boundary and no implicit call-graph CFG edges | Amend / hard |
| CFG-021 | Explicit non-returning and exceptional termination policy | Hard semantic boundary |
| CFG-003/005/007/008/009/010/012/014/015/016/018/020/022 | Defer edges, loops, suspension, graph export and profile weights for one-block slice | Defer |
| CFG-006/013 | Same-block def-before-use invariant remains; dominance algorithm/cache deferred until mutation/optimization | Reuse + future condition |

### 4.3 Type and layout — CYR-DOC-0094

| IDs | Required disposition/edit | Classification |
|---|---|---|
| TYPE-001/002/006/007 | Canonical logical Type entity, local identity scope, equality and canonicalization for admitted types | Add/narrow / hard |
| TYPE-003/005 | Exact admitted primitive set, width/signedness/value representation; source meaning remains GA-05-owned | Hard / Gate A-blocked |
| TYPE-016/017/018/019 | Target/layout environment identity and minimal scalar layout/classification facts, distinct from logical type | Add/narrow / ABI hard |
| TYPE-022 | Logical function type/signature identity and compatibility | Add / hard |
| TYPE-028/029/030 | Preserve type/provenance; separate target-independent type verification from ABI/layout verification; conformance fixtures | Amend / hard at Gate B |
| TYPE-004/008…015/020/021/023…027 | Explicitly defer unsupported primitive, aggregate, pointer, generic and layout families | Defer |

### 4.4 ABI — CYR-DOC-0095

| IDs | Required disposition/edit | Classification |
|---|---|---|
| ABI-001/002/006 | Logical signature and stable identity, direct callee, ordered logical args/result | Add / hard |
| ABI-003/004/005 | Exact versioned Windows x64 calling convention and target profile identity | Add / hard |
| ABI-007/008/010 | Parameter/result classification and exact integer extension/truncation rules | Add/narrow / hard |
| ABI-014/015/016 | Caller/callee stack responsibilities, register assignment/preserved set, alignment/outgoing area if profile can require stack args | Add / hard |
| ABI-019…022/017 | Explicitly exclude variadic, FFI, callback, tail-call, unwind/panic/cancellation support or model it where source semantics require | Conditional/defer |
| ABI-023/024/030/031/034 | Emitted attributes only; phase placement; diagnostics; target-feature compatibility; positive/negative target fixtures | Narrow/add / hard at closure |
| ABI-009/011…013/026…029/032 | Defer aggregate/vector/hidden result/cross-module/public ABI and persistent cache unless selected profile requires | Defer |
| ABI-025 | PPP validation handshake only if PPP selected; otherwise approved ABI-only route | Owner choice |
| ABI-033 | Deterministic object symbol identity needed for emission; broader public mangling policy deferred | Narrow |

### 4.5 Place/ownership — CYR-DOC-0083

| IDs | Required disposition/edit | Classification |
|---|---|---|
| PLACE-001/003/006/007/009/010/013/014/017/018/025 | For each admitted construct, preserve required Place/alias/init/borrow/Drop/metadata facts or supply typed scoped non-applicability proof | Conditional hard |
| PLACE-011/012 | Call escape/retention summaries if references/borrows admitted | Conditional |
| PLACE-002/004/005/008/015/016/019…024 | Explicitly exclude projections, partial move, async/Pin, unsafe/pointers/FFI and advanced alias/diagnostic/cache features for P1-01 | Defer with proof |
| Global rule | No “scalar”, “SSA” or “one block” shortcut as proof of non-applicability | Mandatory invariant |

### 4.6 Smart Passing — CYR-DOC-0074

| IDs | Required disposition/edit | Classification |
|---|---|---|
| SP-001/008/009/010/011 | If selected, define semantic mode, minimal PPP schema/API, pipeline placement and evidence handle contract | Owner choice |
| SP-005/006 | Define value/address identity and observable equivalence for selected plan | Conditional hard |
| SP-013/014 | Compiler-owned validator; unknown/missing/stale evidence fails closed | Hard if PPP selected |
| SP-020 | ABI classifier/profile remains independently compiler-owned | Hard regardless of PPP |
| SP-026/027/028/032 | Deterministic plan selection, diagnostics, conformance and explicit approval criteria | Hard if PPP selected |
| SP-002…004/007/012/015…019/021…025/029/030 | Defer broader strategy families, escape analysis, mutation invalidation, aggregates, FFI/async/unwind, heuristics and persisted plan reuse unless selected | Conditional/defer |
| SP-031 | Explicitly decide argument-only PPP vs result/return transfer; do not absorb entire call-result ABI contract | Owner choice |

## 5. Contradiction and ownership checks

Before merging any normative edit, reviewers must verify:
- SourceTypeId, LogicalIRTypeId, LogicalSignatureId, FunctionId, ABI profile identity and backend carrier are not conflated.
- Source call evaluation order is owned by source semantics; IR lowering preserves it; ABI lowering does not redefine it.
- Acyclic call graph is not a normal-return proof.
- No-Drop proof is only about source ownership/Drop cleanup, not panic/unwind/runtime cleanup.
- VLU accepted object is distinct from the validation verdict and binds to one current snapshot.
- Unknown/NotRun/Stale/Rejected/InternalFailure never count as a successful proof.
- Structural verifier success does not imply semantic or ABI success.
- Smart Passing proposes; compiler validator accepts/rejects; ABI classifier independently classifies.
- No proposal or audit is silently promoted to normative authority.

## 6. Minimal conformance matrix after approval

| Test family | Positive case | Negative cases |
|---|---|---|
| Lexer/parser | Each approved production and token boundary | malformed delimiters, invalid token, unsupported syntax, invalid coordinates |
| Name binding | stable local function/parameter references | unresolved, ambiguous, duplicate, stale identity |
| Type/signature | canonical admitted type and matching signature | unsupported type, wrong argument/result type, identity mismatch |
| Calls/effects | admitted direct call with complete current facts | unknown effects, recursion if prohibited, wrong arity, divergence/exception boundary violation |
| VLU/evidence | complete current dependency closure accepted atomically | missing, stale, rejected, internal failure, cross-snapshot fact |
| IR | well-formed one-block function, ordered SSA, direct call, return | malformed identity/use order/type/terminator/callee/signature |
| Place/ownership | only if applicable; otherwise approved exclusion proof | any construct violating proof preconditions |
| ABI | approved Windows x64 argument/result classification | wrong profile/version, unsupported signature, caller/callee mismatch |
| Smart Passing | only if PPP selected and independently validated | fabricated/stale plan, illegal strategy, ABI mismatch |
| End-to-end | source-to-object for approved syntax | each unsupported or semantically invalid source category rejected |

Fixtures are not authorized until the relevant source/owner rules are approved.

## 7. Execution checklist

- [x] AUTH-01 Path B disposition recorded by owner; CYR-SPEC-P1-01 v0.1.0 established as the new authority track. Historical originals remain Unverified.
- [ ] GA-05 D01–D12 individually dispositioned.
- [ ] GA-01…GA-16 canonical register reconciled to owner decisions.
- [ ] Source grammar and lexical contract approved.
- [ ] Call/effect/termination/diagnostic source authority approved.
- [ ] 0084/0085/0086 identity, stage and snapshot contracts reconciled.
- [ ] VLU owner decisions closed and testable.
- [ ] 0088 source-to-IR mapping and preservation obligations approved.
- [ ] 0089 IR and verifier phase contracts approved.
- [ ] 0091 CFG termination boundary approved.
- [ ] 0083 Place/ownership applicability explicitly discharged or represented.
- [ ] 0094 logical type/layout contracts approved.
- [ ] 0095 Windows x64 ABI profile and fixtures approved.
- [ ] 0074 PPP-vs-ABI-only and SP-031 decisions approved.
- [ ] Document Registry and status records updated with exact versions.
- [ ] Gate A and Gate B exit reviews passed before corresponding implementation authorization.

## 8. Current status

- AUTH-01: Path B selected; CYR-SPEC-P1-01 v0.1.0 is the new bounded authority; historical originals remain Unverified.
- ICP-1 Option A direction: accepted; detailed GA-05: open/blocking.
- GA-01…GA-16: as recorded in canonical Gate A register; no new decisions.
- Gate A and Gate B: Open.
- v0.2 contracts and proposed schemas: Draft/Proposed unless canonical registry says otherwise.
- No source fixtures, conforming Lexer/Parser, VLU/IR implementation or source-to-object implementation authorized by this checklist.
- Compiler milestone progress: 1/10 (10%).

## 9. Changelog

- **0.2.0 — 2026-12-25:** Reconciled stale AUTH-01 references after the 2026-12-24 owner selection of Path B. Updated the decision row, execution checklist and current-status summary. Historical source authorities remain Unverified; no other Gate A status or implementation permission changed.

- **2026-12-23:** Created clause-level decision-to-owner mapping from the current Gate A unified matrix, Gate B decision-ID audit, minimal normative change-set audit, VLU review and semantic producer matrix. No owner decision, authority status or implementation permission changed.
