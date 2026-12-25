# Cyrastra P1-01 — Consolidated Gate A Owner Decision Agenda

**Document ID:** CYR-P1-01-OWNER-DECISION-AGENDA  
**Version:** 0.1.3  
**Date:** 2026-12-25  
**Status:** Decision-preparation / Proposed — no owner decisions approved by this agenda  
**Branch:** `develop`  
**Canonical authority:** `docs/Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md`  
**Supporting analysis:** Gate A sequencing matrix v0.1.0; Owner Resolution Batches 1–4; GA-05 proof matrix v0.1.6; Normative Change Package v0.1.1; Gate B dependency register.

## 1. Purpose

This agenda consolidates the existing Gate A decision backlog into a small number of ordered owner-review sessions. It reduces repeated questions across Batches 1–4 and makes dependencies explicit.

It is **not** a new decision register. It does not change any canonical status, accept a recommendation, select a grammar, or authorize compiler implementation. Every decision must be recorded in the canonical Gate A register first; the normative specification and dependent Gate B owners are updated afterward.

## 2. Current baseline

| Item | Canonical state |
|---|---|
| AUTH-01 | Path B Selected; CYR-SPEC-P1-01 is a new bounded authority, currently v0.5.0; historical originals remain Unverified |
| ICP-1 Option A | High-level initial compiler profile direction Accepted |
| GA-05 D01–D10 | Bounded ICP-1 decisions Accepted in part; D09 function-level proofs and concrete D11/D12 mapping/ABI details remain Open / blocking |
| GA-05 D11/D12 | Mapping architecture Accepted by CYR-DEC-TYPE-MAP-001; concrete Type ID schemas/entries and physical ABI/Smart Passing route remain Open |
| GA-01…GA-04 | Proposed |
| GA-06 | Proposed |
| GA-07 | Open |
| GA-08…GA-16 | Proposed, except statuses otherwise recorded in the canonical register |
| Gate A / Gate B | Open |
| Grammar Candidate | Non-normative candidate only |
| Conformance Matrix v0.2.9 | 170 unique scenarios; all Blocked |
| Implementation authorization | Not granted for conforming Lexer/Parser, typed frontend or source-to-IR |

**Status caution:** the agenda's recommended options are recommendations only. “Recommended” never means “accepted”.

## 3. Decision sequence

The sequence is dependency-driven. It is not a requirement to decide everything in one sitting.

| Order | Review session | Decisions | Why this order |
|---:|---|---|---|
| 0 | P1-01 boundary | GA-01, GA-02, GA-03, GA-04, GA-10, GA-11, GA-12, GA-15 | Establish the exact milestone, source unit and admitted declaration/expression envelope before detailed semantic closure. |
| 1 | Names and identity | GA-14 plus lexical LEX-01…LEX-11 dependencies | Declaration collection, references, calls and diagnostics require unambiguous identity and coordinate rules. |
| 2 | Source type contract | GA-05 D01–D12 | Type identity/value/transfer rules are a hard blocker for typing, signatures and source-to-IR mapping. |
| 3 | Calls and exits | GA-06, GA-07, GA-08, GA-09, GA-13; revisit GA-10/12 as coupled | These decisions form one coherent call/return/effect profile; they cannot be independently mixed. |
| 4 | Diagnostics | GA-16 and the diagnostic authority / coordinate decisions | Final diagnostics depend on selected syntax, name binding, source spans and semantic failure modes. |
| 5 | Gate A closure review | All admitted GA and lexical decisions | Check exact normative clauses, exclusions, fixtures and Gate B traceability; only then consider Gate A closure. |

The ordering allows policy decisions in Session 0 to be considered early, but any unresolved upstream dependency must be carried forward explicitly.

## 4. Session 0 — P1-01 boundary

### 4.1 GA-01 — milestone output

**Recommendation:** P1-01 compiles admitted source declarations to Windows x86-64 COFF object files only. Process entry, executable linking, runtime startup and final executable production remain later milestones.

**Owner must choose:** object-only scope or a larger milestone including linking/runtime. If larger, the source, runtime and toolchain contracts must expand together.

**Evidence:** positive object artifact; explicit absence/deferment of executable/startup contract; object/target identity fixtures.

### 4.2 GA-02 — source-unit scope

**Recommendation:** one physical source file per P1-01 compilation unit; no imports, modules, packages or cross-file resolution.

**Owner must choose:** one file versus multi-file/module scope. A multi-file choice expands snapshot identity, declaration collection, visibility, diagnostics and incremental invalidation.

**Evidence:** single-unit acceptance; import/module/cross-file references rejected or handled exactly as selected.

### 4.3 GA-03 — declaration category

**Recommendation:** ordinary free functions only; exclude generics, methods, closures, async functions, variadics, traits and dynamic dispatch from P1-01.

**Owner must choose:** exact admitted function forms and exclusions.

**Evidence:** one positive fixture per admitted form and negative fixtures for each excluded declaration category.

### 4.4 GA-04 — annotations and conversions

**Recommendation:** explicit parameter and result annotations; no inference, implicit conversion, promotion, cast or reinterpretation in P1-01.

**Owner must choose:** exact annotation positions and whether any explicit conversion is admitted. Do not derive conversion semantics from backend casts.

**Evidence:** missing annotation and conversion fixtures; exact source Type identity checks delegated to GA-05.

### 4.5 GA-10 — result categories

**Recommendation:** require a concrete admitted non-Unit scalar result in P1-01; defer Unit/Void/Never until their source and IR termination contracts are defined.

**Owner must choose:** excluded result categories and whether this restriction applies to every function and call.

**Dependency:** GA-05 and GA-09.

### 4.6 GA-11 — locals

**Recommendation:** exclude local declarations and local storage from P1-01. This keeps local scope, initialization, mutability, definite assignment and Place obligations out of the first slice.

**Owner must choose:** exclusion versus admission. Admission is a scope expansion, not a small grammar addition.

### 4.7 GA-12 — expressions

**Recommendation:** use the narrowest expression set consistent with the chosen call profile; do not admit literals, operators, casts or conversions until their typing, evaluation, overflow and IR semantics are closed.

**Owner must choose:** parameter-reference-only, nested direct-call results, or a wider expression language. This choice is coupled to GA-06 and GA-13.

### 4.8 GA-15 — visibility/linkage

**Recommendation:** source functions have internal compilation-unit visibility only in P1-01; no public/exported/external declarations.

**Owner must choose:** internal-only versus explicit external/export contract. Source visibility must remain distinct from LLVM linkage and COFF symbol spelling.

**Evidence:** P1-SEM-030 covers public/exported/external source requests; it remains Blocked pending owner approval.

## 5. Session 1 — names, declaration identity and lexical prerequisites

### 5.1 GA-14 — namespaces and lookup

**Recommendation:** one compilation-unit function namespace plus one independent parameter namespace per function; reject duplicate function names and duplicate parameters within a function; permit a parameter and function to share spelling only if their lookup categories are syntactically distinct; no overloads, shadowing or implicit rewriting.

**Owner must choose:**
- namespace separation and cross-kind spelling collision;
- exact equality policy (delegated to lexical authority);
- declaration identity model and allocation scope;
- binding failure states and visibility eligibility.

### 5.2 Symbol identity lifetime

**Recommendation:** snapshot-local declaration IDs for P1-01. An ID is meaningful only with its owning CompilationSnapshotId; it is not globally stable or reusable across revisions.

**Alternatives:**
- A — snapshot-local IDs (recommended for the one-file bounded slice);
- B — session-stable handles (requires declaration matching, generations and tombstones);
- C — globally persistent IDs (requires durable project identity and migration/rename rules).

**Owner must choose:** identity lifetime, equality, owner/context, stale/foreign behavior and invalid/recovery identity handling. Do not conflate SourceSpelling, SourceOccurrence, AST node ID, SymbolId, CompilationSnapshotId or backend symbol.

### 5.3 Lexical dependencies

LEX-01…LEX-11 must settle at least:
- source encoding and BOM;
- newline forms;
- canonical source-span units and external coordinate conversion;
- tabs and display columns;
- identifier classes, case and normalization;
- keyword matching;
- whitespace/comments;
- separators/statement termination;
- literal/operator token inventory, conditional on GA-12;
- invalid input, EOF and deterministic recovery.

**Recommendation:** choose canonical half-open UTF-8 byte ranges internally, with snapshot-bound line indexing and explicit conversion to display/editor coordinates. This is a candidate only; it does not set Unicode identifier policy or editor coordinate conventions.

## 6. Session 2 — GA-05 source Type contract (hard blocker)

ICP-1 Option A is now partially closed by explicit bounded decisions. D01–D04/D10 and D06–D08 are Accepted within ICP-1; D09's exact Int64 type property is Accepted while function-level proofs remain Open. CYR-DEC-TYPE-MAP-001 accepts D11 identity separation/explicit mapping architecture and D12 target-independent mapping architecture. The concrete schemas, mapping entry and physical ABI/Smart Passing route remain Open. D05 is Accepted within ICP-1 by CYR-DEC-GA05-D05-001 (parameter/result annotations only; ParameterReference and DirectCallResult node kinds); GA-05 remains blocking for D09 function-level proofs and concrete D11/D12 entries/routes.

| Item | Owner must decide | Current recommendation / boundary |
|---|---|---|
| D01 | Exact spelling, canonical SourceTypeId scope and equality | Accepted: exact case-sensitive `Int64`, profile-generation-scoped semantic identity; concrete SourceTypeId schema remains Open |
| D02 | Signedness, width and exact mathematical value domain | Accepted: signed fixed-width 64-bit mathematical domain −2^63…2^63−1, independent of host/backend |
| D03 | Mathematical value semantics vs bit representation | Accepted: representation-independent mathematical values; physical representation is not source-observable; no implied bitwise/two's-complement guarantee |
| D04 | Alias set and canonicalization | Accepted: empty alias set for ICP-1; only exact `Int64` spelling is admitted |
| D05 | Legal type positions and expression forms | Accepted within ICP-1 by CYR-DEC-GA05-D05-001: parameter/result annotations; ParameterReference and DirectCallResult node kinds. Context placement and call argument rules remain GA-06/09. |
| D06 | Parameter immutability and observable storage/address identity | Immutable logical by-value binding; no address/borrow observation unless explicitly added |
| D07 | Argument transfer, borrow, retention and escape | Logical by-value; exact call applicability depends on GA-06/13 |
| D08 | Result transfer and result provenance | Logical by-value result; ABI owns physical call-result extraction/placement |
| D09 | Ownership payload, Drop and cleanup | Compiler-owned proof over exact admitted types/operations; PlaceNonApplicability and CleanupNonApplicability remain separate |
| D10 | Type compatibility and conversion | Accepted: exact canonical SourceTypeId equality; no promotion, implicit conversion, cast or reinterpretation |
| D11 | Source/IR/LLVM/ABI identity mapping | Mapping architecture Accepted: four distinct identity domains and explicit versioned, semantics-preserving mapping; concrete Type ID schemas/entries remain Open |
| D12 | Target independence and physical transfer route | Target-independent source-to-logical-IR mapping Accepted; physical ABI classification and PPP-vs-ABI-only/no-call route remain Open |

**GA-05 closure requires four aligned evidence classes:** explicit owner dispositions; normative source clauses; compiler-owned snapshot-bound proofs that fail closed; cross-layer source/IR/ABI/Smart Passing conformance. Documentation cross-reference alone is insufficient.

**Blocking subchoices that must not be collapsed (reconciled 2026-12-25):**
- PlaceNonApplicability producer authority is selected as Frontend Profile Conformance Analysis; exact applicability inventory, evidence schema, validator and proof issuance remain Open.
- OwnershipCleanupNonApplicability producer authority is independently selected as Source Ownership/Drop Cleanup Analysis; complete subject/exit coverage, evidence schema, validator and proof issuance remain Open.
- No-Drop is not a normal-return or effects proof.
- Equal LLVM carriers or ABI classes do not imply equal source Type identity.
- CYR-DEC-TYPE-MAP-001 accepts target-independent source-to-logical-IR mapping architecture; concrete Type IDs/entries and PPP-vs-ABI-only/no-call route remain Open.

## 7. Session 3 — integrated calls, declarations, returns and effects

This is one coupled decision package. Select a coherent bundle; do not mix individual conveniences from incompatible bundles.

### Bundle A — narrow acyclic parameter-reference profile (recommended)

- collect eligible declarations before body binding;
- permit same-unit forward calls;
- resolve each direct call to one declaration identity;
- require exact arity and exact canonical type identity;
- arguments are parameter references only;
- decide explicitly whether empty parameter/argument lists are prohibited or whether a terminal value producer is added;
- reject all cycles in the complete resolved call graph if recursion is excluded;
- exactly one straight-line return, from a parameter reference or direct-call result;
- no other statements, local storage, literals, operators, branches, loops, panic, throw, unwind, cancellation or defer;
- require compiler-owned, snapshot-bound evidence for every claimed normal-return and no-cleanup property.

**Caution:** acyclic call graph plus one syntactic return is not sufficient proof that every callee returns normally. Every admitted call must have explicit effect/normal-return evidence, or its effects/exits must be represented.

### Bundle B — nested direct-call arguments

Admits nested direct calls as argument expressions. Requires:
- explicit evaluation order and sequencing (left-to-right is a candidate, not an accepted rule);
- ordered nested call representation in IR;
- transitive call/effect/result-provenance dependencies;
- updated cycle and normal-return proofs.

This is not a minor extension of Bundle A.

### Bundle C — recursion or broader control flow

Admits recursion and/or branches, loops, exceptional exits or other effects. Requires a materially broader CFG, termination/effect, runtime and verifier contract. It cannot claim universal normal return from acyclicity or straight-line structure.

### GA-13 route choice

- **Route 13-A:** strict source subset plus compiler-owned normal-return proof; fail closed on missing, unknown, stale or incomplete evidence.
- **Route 13-B:** explicitly represent admitted divergence, exceptional exits, unwind, cancellation and cleanup in source semantics and IR/CFG.
- A hybrid is possible only with a bounded, exact effect set and explicit proof/representation boundary.

### Other required coupled choices

- GA-07: whole-file declaration collection and forward-reference policy.
- GA-08: recursion policy and complete call-graph requirements.
- GA-09: exact return grammar, missing/multiple return, fallthrough and result provenance.
- GA-10: Unit/Void/Never exclusion.
- GA-12: closed expression allowlist.
- GA-06: direct-call eligibility, argument domain, arity/type and evaluation order.
- Empty parameter/argument lists: explicitly choose non-empty restriction or terminal value producer. No implicit parser default.

## 8. Session 4 — minimum diagnostics (GA-16)

**Recommendation:** define a minimum compiler diagnostic contract before implementation:
- stable machine-readable diagnostic code;
- severity/category;
- producer phase and identity/version;
- primary and related source locations;
- CompilationSnapshotId and SourceUnit/revision provenance;
- related semantic identities when valid;
- explicit synthetic/recovery provenance;
- deterministic ordering independent of hash iteration, threads, allocation addresses or localized text;
- invalid/recovery declarations cannot leak into valid binding;
- source errors block object emission unless a separate partial-output contract is approved;
- internal compiler failures remain distinct from user source errors.

**Owner must choose:**
- authenticate/reconcile historical CYR-DOC-0008 or authorize a new versioned authority;
- coordinate model and source encoding/newline conversion;
- stable code/severity taxonomy and compatibility policy;
- deterministic ordering and cycle diagnostic grouping (conditional on GA-08);
- recovery states, phase barriers and output gating.

**Recommendation on coordinates:** canonical half-open UTF-8 byte ranges plus explicit snapshot-bound conversion to UTF-16/editor/display coordinates. This is not approved by the agenda.

## 9. Explicit deferrals vs silent omissions

A feature can be deferred from P1-01 only if its exclusion is explicit and bounded. Candidate deferrals:
- multi-file modules/imports/packages;
- generics, methods, closures, async and dynamic dispatch;
- local variables/storage;
- literals/operators/casts/conversions;
- Unit/Void/Never;
- public/exported/external declarations;
- branches, loops and exceptional control flow.

Deferring a feature from P1-01 does not define its future full-language semantics and does not remove it from the long-term Cyrastra roadmap.

## 10. Decision recording protocol

For every owner choice, update the canonical Gate A register with:
1. selected option or exact custom rule;
2. rejected alternatives and reason;
3. status and decision date;
4. normative clause(s) to amend;
5. dependent Gate B owning documents;
6. required positive/negative fixture IDs and expected results;
7. proof producer, consumer, provenance and invalidation obligations;
8. explicit P1-01 exclusions and later-milestone deferrals.

Then update the normative specification and the relevant Gate B owner specifications. Keep prior versions immutable. Never promote a fixture from Blocked until it is implemented and independently verified.

## 11. Gate A closure exit checklist

Gate A can be considered closed only when:
- every GA-01…GA-16 and applicable LEX decision is Accepted, Rejected or explicitly Deferred with owner-approved scope;
- CYR-SPEC-P1-01 contains the exact approved clauses and complete grammar/lexical contract;
- GA-05 D01–D12 owner choices and proof obligations agree;
- GA-14 identity and GA-16 diagnostics are precise and snapshot-bound;
- calls, effects, return and normal-return semantics are coherent;
- every admitted and excluded construct has appropriate positive/negative fixtures;
- Gate B mappings are consistent and no source rule improperly dictates LLVM/ABI/Smart Passing representation;
- the canonical register, spec, fixture matrix, registry, roadmap and history agree.

Gate A closure alone does not close Gate B or automatically authorize the entire source-to-object implementation. Implementation authorization must explicitly state which frontend and lowering work is permitted and which Gate B contracts are already closed.

## 12. Current non-claims

- No owner decision is made by this agenda.
- No GA status changes.
- No grammar or normative clause is approved.
- No test scenario is implemented or passing.
- No Lexer/Parser, typed frontend or source-to-IR implementation is authorized.
- Gate A and Gate B remain Open.
- Compiler implementation progress remains 1/10 (10%).

## 13. Changelog

- **0.1.3 — 2026-12-25:** Records the bounded ICP-1 D05 acceptance while preserving GA-06/09 context boundaries and the remaining D09/D11/D12 blockers.\n- **0.1.2 — 2026-12-25:** Updates the GA-05 Session 2 table to distinguish Accepted bounded ICP-1 decisions from remaining Open schemas, mapping entries, proofs and physical ABI/Smart Passing choices. No D05 choice, GA-05 closure or implementation authorization is created.
- **0.1.1 — 2026-12-25:** Reconciles the baseline with CYR-SPEC-P1-01 v0.5.0, accepted GA-05 ICP-1 decisions, CYR-DEC-TYPE-MAP-001, the selected independent D09 proof producers and Conformance Matrix v0.2.9 (170 Blocked scenarios). Historical candidate recommendations remain non-normative; GA-05, Gate A and Gate B remain Open.
- **0.1.0 — 2026-12-25:** Consolidated the existing Gate A register, sequencing matrix and Owner Resolution Batches 1–4 into ordered owner-review sessions. Preserved all canonical statuses, recorded recommended options and alternatives, and made the GA-05, identity, call/effect and diagnostic dependencies explicit. No owner decision or implementation authorization added.
