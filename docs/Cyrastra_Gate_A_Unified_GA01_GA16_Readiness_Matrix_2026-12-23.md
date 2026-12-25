# Cyrastra Gate A — Unified GA-01…GA-16 Readiness Matrix — 2026-12-23

**Status:** Integrated readiness analysis — Draft / Proposed; not an owner approval record  
**Branch:** develop  
**Canonical decision register:** `Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md`  
**Scope:** P1-01 compile-to-object source subset for Windows x86-64 COFF.  
**Gate status:** Gate A Open; Gate B Open.  
**Implementation status:** No conforming Lexer/Parser or source-to-IR implementation authorized.

## 1. Executive result

The sixteen decisions do not form sixteen independent tasks. They form a small number of dependency chains. The only recorded owner acceptance in the GA register is **ICP-1 Option A direction** under GA-05 §24: a narrow immutable logical by-value signed-64-bit profile direction. That does not close the detailed source Type contract, grammar, ABI classifier or Gate B mapping.

All other GA decisions remain Proposed or Open as recorded in the canonical register. The word “owner-decidable” below means that an explicit project restriction could be chosen; it does not mean the restriction has already been accepted.

## 2. Unified decision matrix

| ID | Current disposition | Readiness class | Required closure evidence / decision | Critical dependencies | Implementation consequence |
|---|---|---|---|---|---|
| GA-01 | Proposed | Owner policy | Explicitly approve P1-01 ending at COFF object emission; exclude executable linking, entry point and runtime startup. | VSL-01; target/toolchain contract | Driver/object pipeline scope only after approval. |
| GA-02 | Proposed | Owner policy + context contract | Approve one source file per compilation unit; define snapshot/source-unit identity and invocation context. | SourceManager, CompilationSession, snapshot model | No imports/modules/cross-file lookup in P1-01. |
| GA-03 | Proposed | Owner policy + grammar | Approve ordinary non-generic functions only; close function declaration and parameter grammar. | AUTH-01; GA-07; GA-14 | Parser may admit only the approved function form. |
| GA-04 | Proposed | Owner policy + type/grammar | Approve explicit parameter/result annotations and no inference/coercion; close annotation grammar and equality semantics. | GA-05; AUTH-01 | Typed frontend cannot proceed until source type identity is normative. |
| GA-05 | **ICP-1 direction Accepted; detailed contract Open / blocking** | Hard type/ABI blocker | Normatively close source Type identity/spelling/domain, aliases, legal positions, value/transfer semantics, source-to-IR mapping, and Windows x64 ABI classification. | AUTH-01; CYR-DOC-0025; GA-04/06/09/10/14; Gate B TYPE/IR/ABI/SP | No source type implementation or ABI lowering based on LLVM convenience. |
| GA-06 | Proposed | Coupled semantic + grammar | Close direct-call grammar, argument domain (parameter-only vs nested call results), evaluation order, arity/type matching and call effects. | GA-05; GA-07/08/14/15; GA-13; SP-031 | No call lowering or call conformance fixtures. |
| GA-07 | **Open** | Owner choice + evidence gap | Choose whole-file declaration collection/forward references or declaration-before-use; define duplicate policy, declaration inventory and scope. | AUTH-01; GA-14/15; GA-08 | No stable complete call graph before declaration policy. |
| GA-08 | Proposed | Owner policy + graph proof | Approve recursion inclusion/exclusion. If excluded with forward calls, require complete resolved call graph and rejection of all cycles. | GA-07; GA-14; GA-16; GA-13 | No recursion policy inferred from one-pass parsing. |
| GA-09 | Proposed | Grammar + semantic proof | Close body/return grammar, exactly-one-return restriction if selected, result compatibility, fallthrough and normal-return/callee effect obligations. | GA-05/06; GA-13; Gate B effects/cleanup | Single return syntax is not proof of normal return. |
| GA-10 | Proposed | Owner policy + type | Approve exclusion of Unit/Void/Never results and define rejection behavior. | GA-05; source type authority | Positive scalar result still depends on GA-05. |
| GA-11 | Proposed | Owner policy + grammar/recovery | Approve no local declarations/storage; define how excluded forms are rejected and diagnosed. | AUTH-01; GA-16 | No local storage/Place implementation in P1-01 unless later admitted. |
| GA-12 | Proposed | Owner policy + grammar/semantics | Approve operator/cast/literal-expression exclusions; define admitted expression forms and rejection diagnostics. | GA-05/06/09; lexical and expression grammar; GA-16 | No operator/literal lowering in first slice. |
| GA-13 | Proposed | Owner policy + call effects | Approve straight-line/no-control-flow restriction and settle divergence, panic, exceptional exit, cleanup/Drop effects of admitted calls. | GA-06/08/09; GA-05; Gate B effects and cleanup evidence | No assumption that acyclic calls or one return imply normal termination. |
| GA-14 | Proposed | Representation-supported; lookup blocked | Define namespace/scope, identifier equality, duplicate/ambiguity rules, SymbolId owner/lifetime/snapshot validity and binding evidence. | AUTH-01; GA-03/07/15; CYR-DOC-0084; GA-16 | No resolver or frozen SymbolId API. |
| GA-15 | Proposed | Owner policy + linkage contract | Approve internal-only source visibility and define compiler linkage separately from LLVM/COFF symbol representation, naming and collision rules. | GA-02/07/14; GA-01; ABI contracts | No external/public ABI or source linkage inferred from COFF smoke tests. |
| GA-16 | Proposed | Diagnostics authority + contract | Resolve CYR-DOC-0008 or approve a new bounded contract; define stable codes/severity, coordinates, ordering, recovery, cascade suppression and object-emission policy. | AUTH-01; GA-03/07/08/09/11/12/14/15; source spans | No frozen frontend diagnostic schema or positive/negative source oracle. |

## 3. Readiness classes

### A. Explicit project-policy decisions that can be reviewed as restrictions
GA-01, GA-02, GA-03, GA-04, GA-08, GA-10, GA-11, GA-12, GA-13 and GA-15.

These can be selected as new P1-01 restrictions, but approvals must be recorded in the canonical register. Some remain coupled to grammar or semantic contracts before implementation.

### B. Coupled decisions requiring a complete semantic contract
GA-06, GA-07, GA-09, GA-14 and GA-16.

Their high-level policy can be discussed, but isolated approval is insufficient:
- GA-06 depends on argument grammar, binding, effects and type compatibility.
- GA-07 changes the declaration inventory and call graph model.
- GA-09 requires return grammar and normal-return/cleanup semantics.
- GA-14 depends on declaration inventory and visibility.
- GA-16 must describe failures and recovery across all preceding phases.

### C. Hard blocker
GA-05 detailed contract remains the type/ABI blocker. ICP-1 Option A direction is accepted, but no source-level type or ABI implementation should be inferred from that profile label alone.

### D. Cross-cutting authority blocker
AUTH-01 remains Open / unselected. Historical source authorities are Unverified. The project must either recover and verify the originals (Path A) or explicitly approve a new bounded versioned authority (Path B). No path is selected by this matrix.

## 4. Dependency graph and review order

Recommended closure order (not a set of approved decisions):

1. **AUTH-01** — owner selects the authority path. This controls whether source clauses are recovered or new bounded contracts are explicitly authored.
2. **GA-05 detailed Type contract + lexical/grammar evidence** — settle the exact admitted source type and the productions needed to express the P1-01 subset.
3. **GA-03 / GA-04 / GA-10 / GA-11 / GA-12** — approve the admitted declaration/type/exclusion surface as one coherent subset.
4. **GA-07 + GA-14 + GA-15** — settle declaration inventory/order, name binding and visibility/linkage together.
5. **GA-06 + GA-08 + GA-09 + GA-13** — settle calls, argument evaluation, recursion, return and callee effects/termination/cleanup as one semantic group.
6. **GA-16** — finalize diagnostics against the approved syntax and semantic failure states; diagnostics design can be prepared earlier but its final oracle depends on these contracts.
7. **Gate B** — close exact source-to-IR mapping, identity, effect/cleanup facts, ABI/SP boundaries, evidence schema, invalidation and verifier acceptance.
8. **Gate A exit review** — confirm every decision and production is approved, exact grammar is available, source fixtures have unambiguous expected results, and no authority gap remains.

This is a dependency-aware work order, not a claim that every item must be decided strictly serially. Parallel drafting is allowed only where it does not silently assume unresolved inputs.

## 5. Cross-cutting invariants

- Accepted ICP-1 profile direction does not make the detailed GA-05 contract normative.
- Source Type identity, Logical IR Type, ABI physical classification and Smart Passing Physical Passing Plan are separate layers.
- Source name resolution produces stable declaration identity; downstream passes consume that identity and do not redo textual lookup.
- Source visibility, compiler linkage and object-format linkage are distinct.
- Call-graph acyclicity does not prove normal return; no-Drop proof does not prove absence of panic/unwind/runtime cleanup.
- Diagnostics report semantic failures; they do not invent valid bindings or repair stale evidence.
- `NotRun`, `Unknown`, `Rejected`, `Stale` and `InternalFailure` cannot be treated as successful proof.
- Draft / Proposed v0.2 documents do not replace missing historical normative authorities unless explicitly approved through AUTH-01.

## 6. Gate A exit checklist

Gate A remains Open until all of the following are true:

- [ ] AUTH-01 authority path explicitly selected and provenance recorded.
- [ ] GA-01…GA-16 dispositions recorded in the canonical owner-decision register.
- [ ] Detailed GA-05 source Type and ABI mapping contract closed.
- [ ] Required lexical rules and seven grammar-production areas closed with evidence.
- [ ] Declaration order, name resolution, visibility and stable identity contracts closed.
- [ ] Calls, argument order, recursion, effects, return and cleanup behavior closed.
- [ ] Diagnostic codes/severity/coordinates/order/recovery policy closed.
- [ ] Gate B dependencies and evidence acceptance contracts closed sufficiently for the P1-01 slice.
- [ ] Positive and negative source fixtures can be written without guessed syntax or semantics.
- [ ] Owner explicitly authorizes implementation against the approved baseline.

## 7. Immediate work allowed without owner decisions

- Continue evidence/provenance checks and consistency audits.
- Reconcile decision cards and registers without promoting Proposed clauses.
- Define traceability templates and non-normative dependency maps.
- Audit existing Stage 0 infrastructure and diagnostic provenance independently of future source diagnostic semantics.
- Prepare owner-facing decision records with options and consequences.

Do not implement the source Lexer/Parser, name resolver, source type checker, call lowering or positive source fixtures from the current proposal alone.

## 8. Changelog

- **2026-12-23:** Created unified GA-01…GA-16 readiness matrix. No owner option selected, no source authority promoted, no normative contract frozen, no implementation authorized and no gate status changed. ICP-1 Option A direction remains the sole explicit owner acceptance within the GA register; detailed GA-05 remains Open / blocking. Gate A/B remain Open. Compiler progress remains 1/10 (10%).


## 9. Current disposition reconciliation — 2026-12-25

This readiness matrix is a historical planning artifact. Its original tables describe the state on 2026-12-23 and are superseded by the canonical Gate A owner register §3 and its current reconciliations §§26–42.

Current bounded ICP-1 status:
- GA-01…GA-15 have accepted bounded decisions as recorded in the canonical register; GA-05 still has open proof issuance/validation and implementation/conformance evidence.
- GA-16 minimum contract is Accepted. Public code strings/additive compatibility, 1-based line/byte-column, one deterministic diagnostic per SCC and no lexical/parser recovery are additionally Accepted.
- Remaining GA-16 Open items: localized messages/parameters, renderer/source excerpts, display columns/tab expansion, external UTF-16/LSP conversion, independent-error precedence, duplicate-event suppression identity and historical CYR-DOC-0008 recovery/replacement.
- D11 SourceTypeId/LogicalIRTypeId and Int64 mapping are Accepted. The bounded module-local TypeId entity relation is also Accepted; representation/allocation/serialization and implementation remain Open.
- D12 Windows x64 ABI profile and ABI-only direct-call route are Accepted; general ABI/classifier/backend implementation and conformance remain Open.
- D09 proof issuance/validation remains Open; Gate A and Gate B remain Open; compiler implementation progress remains 1/10 (10%).

The matrix does not authorize implementation and does not override the canonical register.
