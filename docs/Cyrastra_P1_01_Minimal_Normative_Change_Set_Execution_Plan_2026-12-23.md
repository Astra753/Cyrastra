# Cyrastra P1-01 — Minimal Normative Change-Set Execution Plan — 2026-12-23

**Status:** Engineering sequencing proposal; non-normative; owner decisions required  
**Branch:** develop  
**Purpose:** Turn existing Gate A/Gate B audits into the smallest non-duplicative set of owner-approved normative changes needed before conforming frontend implementation.  
**No implementation authorization is granted by this document.**

## 1. Executive conclusion

The repository already contains a large [Gate B Minimal Normative Change-Set Audit](Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md), a [Gate A Source Subset Owner Decision Proposal](Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md), a detailed GA-05 decision packet, and the integrated Gate B readiness audit. Rewriting these domains in another omnibus specification would create competing sources of truth.

The minimum approach is therefore:

1. keep the existing decision registers as the canonical place for owner decisions;
2. resolve AUTH-01 before treating any source proposal as normative;
3. if historical originals cannot be supplied, obtain explicit owner approval for a new bounded P1-01 source authority (Path B); do not infer this approval from continued work;
4. amend existing domain-owning specifications only where their current decision tables identify a concrete missing contract;
5. use one compact profile annex only if cross-document P1-01 constraints cannot be expressed without duplication;
6. create conformance fixtures only after the relevant rules are approved;
7. authorize implementation only after Gate A and applicable Gate B exit criteria are satisfied.

This plan does not select Path A or Path B, any GA-06/07/08/09/13 option, any GA-05 D01–D12 disposition, PPP-vs-ABI-only, or SP-031 scope.

## 2. Document inventory and reuse decision

| Existing artifact | Keep / change | Role; do not duplicate |
|---|---|---|
| Gate A Source Subset Owner Decision Proposal | Keep canonical; update only after owner decisions | GA-01…GA-16 decisions and profile boundaries |
| Initial Compiler Profile A Decision | Keep canonical | Accepted ICP-1 Option A direction only |
| AUTH-01 recovery and traceability audits | Keep as evidence | Historical provenance; not language authority |
| Bounded Source Grammar Approval Draft | Convert only after AUTH-01 route and owner decisions | Candidate source grammar and lexical contract |
| GA-05 Detailed Source Type Contract Decision Packet | Keep as decision aid; record actual dispositions in canonical Gate A register | D01–D12 owner choices |
| Gate B Closure Decision Dependency Register | Keep canonical Gate B cross-register | Gate B decision status and dependencies |
| Gate B Minimal Normative Change-Set Audit | Keep as detailed technical map | Clause-level reuse/narrow/add/conditional/defer analysis |
| Integrated Gate B Readiness Audit | Keep as navigation/closure audit | End-to-end chain and Gate B exit criteria |
| VLU, evidence lifecycle, Smart Passing and ABI proposals | Keep as proposals until approved | Candidate designs; not normative APIs |
| Compiler Progress, Roadmap, History, Document Registry | Update as indexes/status records | Project status and traceability, not semantic authority |

**Do not create:** a second universal Gate B spec, a second GA decision register, a second VLU schema document, a second Smart Passing architecture spec, or a duplicate source grammar spec.

## 3. Minimal normative package

### 3.1 Source authority — one explicit route is required

**Blocking owner choice: AUTH-01 Path A or Path B.**

- Path A: provide/recover authenticated historical source authority files and verify provenance/completeness.
- Path B: explicitly authorize a new, versioned bounded P1-01 source-language authority. It must state that it is a new authority and not claim to be a recovered historical original.

If Path B is selected, the existing Bounded Source Grammar Approval Draft is the starting source, not a second grammar document. It must be promoted/reworked into a normative version containing:
- concrete productions for compilation unit, ordinary function declaration, parameter list/type annotations, result annotation, body/return and direct-call expression;
- lexical encoding, tokenization, comments/whitespace, identifier equality and source-coordinate units;
- declaration collection, stable binding, visibility and duplicate handling;
- exact GA-05 type and transfer rules;
- call argument domain and evaluation order;
- recursion policy, call effects, divergence, normal return and exceptional behavior;
- deterministic rejection and diagnostic/recovery behavior;
- explicit exclusions and versioned profile identity.

Do not write source examples as accepted syntax until the productions are approved.

### 3.2 Gate A owner register — decisions, not prose duplication

The existing canonical Gate A register should record actual decisions for GA-01…GA-16. The owner must resolve at least:
- GA-03/04 function/type annotation scope;
- GA-05 D01–D12 detailed Type contract;
- GA-06 call argument domain and evaluation order;
- GA-07 declaration visibility/order and binding inventory;
- GA-08 recursion policy;
- GA-09 return and normal-return requirements;
- GA-10/11/12 excluded type/local/expression families;
- GA-13 effects/control-flow/exception policy;
- GA-14/15 stable resolution and linkage;
- GA-16 diagnostics authority and deterministic failure behavior.

ICP-1 Option A is accepted only as the initial profile direction. It does not answer the detailed GA-05 cards.

### 3.3 Existing Gate B domain specifications — minimum deltas only

The following is a non-normative edit map distilled from the existing 107k-character change-set audit and the integrated Gate B audit.

| Existing owner document | Minimum P1-01 delta if required by selected profile | Avoid duplicating |
|---|---|---|
| CYR-DOC-0084 Typed AST | Stable source declaration/reference/type/call identities; exact artifact/provenance and recovery states | Source grammar and type semantics owned upstream |
| CYR-DOC-0085 Frontend Pass Manager | Producer ownership, stage prerequisites/barriers, fact lifecycle and failure propagation | Domain meaning of Type, Place, effects or ABI |
| CYR-DOC-0086 Snapshot/Session | Canonical snapshot identity, compatibility and dependency revision contract | Semantic fact schemas owned by domain producers |
| CYR-DOC-0088 Frontend-to-IR | Source identity/type mapping, per-fact preservation/discharge, VLU acceptance handoff | Re-resolving source names or inventing semantic facts |
| CYR-DOC-0089 IR Core | Exact bounded function/parameter/call/return operation and terminator inventory; separate verifier outcomes | Source evaluation rules and physical ABI assignment |
| CYR-DOC-0091 CFG | Exact admitted exit/terminator model, reachability and non-returning/exceptional treatment | Source-level call semantics; those must be approved upstream |
| CYR-DOC-0092 Post-IR lifecycle | Analysis dependency, invalidation and preservation requirements for consumed facts/plans | A universal evidence authority replacing frontend/domain producers |
| CYR-DOC-0094 Type/Layout | Canonical logical Int64 and function type identity, equality, layout environment and source-to-IR mapping dependencies | Source Type spelling/value semantics and ABI register assignment |
| CYR-DOC-0095 ABI | Versioned Windows x64 profile; caller/callee parameter and result classification; unsupported cases | Logical Type identity and source-level passing semantics |
| CYR-DOC-0074 Smart Passing | If selected: minimal PPP proposal, evidence requirements, compiler validation, invalidation and ABI handoff | ABI classifier, source semantic authority or package self-approval |
| CYR-DOC-0083 Place/Borrow | Exact P1-01 applicability and scoped non-applicability proof obligations | Treating Int64 or absent syntax as blanket proof of no Place/ownership |

These are existing document owners and decision families. Exact clause IDs must be reconciled with the current canonical decision tables before any normative edit. Do not copy all details into a new annex.

### 3.4 Evidence and VLU — one boundary, multiple fact authorities

Do not approve one universal evidence record as the semantic authority for every fact. Preserve this division:
- CYR-DOC-0086: snapshot/session identity and compatibility;
- CYR-DOC-0085: frontend stage/fact lifecycle;
- source/type/place/effect authorities: semantic meaning and producer ownership;
- CYR-DOC-0088: frontend-to-IR handoff and preservation;
- CYR-DOC-0092: post-IR analysis lifecycle and invalidation.

VLU remains a proposed immutable lowering capability, not a concrete C++ struct. Before implementation, resolve its unit granularity, module context, snapshot binding, dependency closure, lifetime, atomic publication, target independence, fact-to-IR disposition and failure/partial-output policy.

### 3.5 Smart Passing and ABI — explicit independent decision

Keep the package architecture decision. Do not infer the remaining choices:
- PPP-required vs approved ABI-only route;
- argument-only vs result/return transfer scope;
- exact proposal/validation interface and producer data lifetime;
- validator owner and failure taxonomy;
- invalidation/preservation contract;
- fallback policy.

If PPP is selected, the package returns an untrusted proposal and compiler-owned validation decides acceptance. ABI classification remains independent and mandatory. SP-031 is not a substitute for the ABI result/return contract.

## 4. Minimal normative document count

The smallest practical package is **one source authority plus amendments to existing owners**, not a new suite of parallel specifications:

1. one approved source authority for P1-01 (existing grammar draft promoted only after AUTH-01 Path B, or recovered historical source authority under Path A);
2. one approved GA-05 source Type contract, preferably incorporated into the source authority and cross-referenced from the canonical decision register;
3. targeted amendments to existing frontend/snapshot/lowering/IR/CFG/Place/Type/ABI/Smart Passing owners as applicable;
4. existing canonical decision registers and the registry updated to record exact authority versions and statuses;
5. conformance fixtures and implementation docs after approval.

Whether GA-05 is a dedicated source spec or a normative section of the new P1-01 authority is an owner/editorial choice. Avoid two normative documents defining the same source Type rules.

## 5. Execution sequence and stop conditions

| Order | Work | Stop condition |
|---:|---|---|
| 1 | AUTH-01 owner disposition | No normative promotion until Path A/Path B is explicit |
| 2 | GA-05 D01–D12 decisions | No Type checker or source Type identity implementation |
| 3 | Remaining Gate A decisions and grammar/lexical contract | No conforming Lexer/Parser or positive source fixtures |
| 4 | Source call/effect/termination/diagnostic closure | No claim that a straight-line return is normally terminating |
| 5 | Gate B fact producer, snapshot and VLU contracts | No accepted lowering capability or semantic evidence API |
| 6 | IR/type/CFG/Place/lowering contracts | No typed IR builder or source-to-IR implementation |
| 7 | ABI and Smart Passing route | No physical call/result lowering |
| 8 | Conformance suite and Gate A/B exit review | No implementation authorization until required tests pass and owner registers close |

Parallel drafting is allowed only when it does not assume an unresolved source rule or elevate a proposal to normative authority.

## 6. Explicitly deferred work

For the initial compile-to-object slice, broader language features may be deferred only when the approved source authority explicitly excludes them and the compiler deterministically rejects them. Likely candidates include generics, traits, methods, closures, async, imports/modules, external/FFI calls, aggregates, operators/conversions, local variables, branching/loops, exceptions and process entry/runtime startup. The final exclusion set is owner-dependent; this list is not a decision.

Do not create full specifications for deferred features merely to make P1-01 appear complete. Preserve extension points and existing long-term design documents.

## 7. Immediate next engineering task

The next useful task is a **clause-level edit checklist**, not another broad audit:
- map each required normative delta to the exact existing decision ID and owning document clause;
- classify it as already covered, amend, new clause, owner decision, or blocked by authority;
- identify any contradictions between proposed clauses;
- keep one source-of-truth link per decision;
- mark each change as proposal until owner approval.

This checklist can be prepared without selecting AUTH-01 or language semantics. It should be short enough to drive actual review and avoid growing a parallel documentation system.

## 8. Status and non-claims

- AUTH-01 Path A/Path B: unselected.
- ICP-1 Option A direction: accepted; detailed GA-05: open/blocking.
- Gate A and Gate B: Open.
- GA-06/07/08/09/13 and GA-14/15/16: open/proposed as recorded in canonical registers.
- VLU, evidence schema, IR/type/CFG/ABI and PPP APIs: not approved.
- No normative source grammar or source Type contract is created by this plan.
- No source fixtures, conforming Lexer/Parser, source-to-IR or source-to-object implementation is authorized.
- Compiler milestone progress remains 1/10 (10%).

## 9. Changelog

- **2026-12-23:** Consolidated existing Gate A/Gate B normative change-set work into a non-duplicative execution plan. No owner decision, authority status or implementation permission changed.
