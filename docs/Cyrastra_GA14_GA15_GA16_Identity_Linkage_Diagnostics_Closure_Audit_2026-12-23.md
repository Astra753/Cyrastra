# Cyrastra GA-14 / GA-15 / GA-16 Identity, Linkage and Diagnostics Closure Audit — 2026-12-23

**Status:** Cross-contract audit — Draft / Proposed; no owner decisions recorded  
**Branch:** develop  
**Scope:** Gate A decisions GA-14, GA-15 and GA-16, with dependencies on source authority, Typed AST, session/snapshot identity, frontend fact production, diagnostics and Gate B.

## 1. Executive conclusion

GA-14, GA-15 and GA-16 are related but must not be collapsed into one frontend concern:

- **GA-14 (name resolution)** establishes which declaration a source reference denotes. It is semantic binding, not merely string lookup.
- **GA-15 (visibility/linkage)** determines which declarations are eligible to be referenced and what symbol linkage is emitted. It is not the same as source name resolution or object-file symbol naming.
- **GA-16 (diagnostics)** reports failures from the preceding phases. Diagnostic output must be deterministic and provenance-correct, but the diagnostic subsystem must not redefine lookup, visibility or type semantics.

The available v0.2 documents describe representation and lifecycle requirements, but are Draft / Proposed new editions. They do not replace the missing historical source authorities. The canonical Gate A register still lists all three decisions as Proposed. No implementation or normative closure is authorized.

## 2. Authority and evidence boundary

Reviewed the canonical Gate A owner-decision register, owner-decision consolidation packet, Gate B dependency register, frontend readiness and semantic fact producer matrices, frontend fact dependency graph, diagnostics contract proposal, CYR-DOC-0084 v0.2 and CYR-DOC-0086 v0.2.

| Concern | Semantic/contract authority | Current limitation |
|---|---|---|
| Source grammar and identifier occurrences | CYR-DOC-0002 | Historical source authority Unverified; concrete grammar/identifier rules incomplete |
| Source name/scope semantics | CYR-DOC-0003 and approved source contracts | Historical authority Unverified; lookup rules not closed |
| Source type identity and compatibility | CYR-DOC-0025 and related source authorities | Unverified; GA-05 detailed contract remains blocking |
| Frontend representation / Symbol references | CYR-DOC-0084 v0.2 | Draft / Proposed; explicitly does not define lookup semantics |
| Frontend pass/fact orchestration | CYR-DOC-0085 v0.2 | Draft / Proposed; does not own every semantic rule |
| Snapshot and identity compatibility | CYR-DOC-0086 v0.2 | Draft / Proposed; does not define source symbol lookup |
| Frontend-to-IR preservation | CYR-DOC-0088 v0.2 | Draft / Proposed; downstream boundary, not source visibility authority |
| Diagnostics | CYR-DOC-0008 | Full original authority not recovered; new diagnostics proposal is non-normative |
| Object/linkage mechanics | Target/COFF/ABI contracts | Toolchain behavior does not approve Cyrastra source visibility or external ABI |

The current identity model distinguishes CompilationSnapshotId, SourceUnitId/SourceSpan, SymbolId, SourceTypeId, LogicalIRTypeId, PlaceId, ValueId, OperationId, EvidenceId and TargetProfileId. That separation is necessary but not sufficient: each ID still needs an owner, allocation scope, equality/validity rules and cross-context validation.

## 3. GA-14 — Name resolution and stable declaration identity

### 3.1 Required semantic result

For every source occurrence consumed downstream, resolution must yield exactly one of:
- one stable declaration/binding identity;
- an explicit unresolved state;
- an explicit ambiguous state;
- an invalid/recovery state where parsing did not produce a trustworthy occurrence.

A textual spelling is an input to lookup, not a durable semantic binding. Typed AST, call graph construction and lowering must consume the resolved identity rather than repeat string lookup.

### 3.2 Dependency chain

1. Bind the exact source/configuration snapshot.
2. Parse declarations and identifier occurrences with source provenance.
3. Establish the approved declaration inventory and namespace/scope model.
4. Apply approved visibility and lookup rules.
5. Assign or retrieve stable SymbolId values in the owning identity domain.
6. Resolve each use to one declaration or explicit failure state.
7. Validate that all references and symbols belong to compatible compilation/snapshot contexts.
8. Publish binding facts with producer/version/dependency provenance.
9. Only then construct resolved call edges and type-check references.

GA-07 declaration-order/forward-reference policy is upstream of a complete call graph. GA-15 visibility is also upstream of lookup eligibility. GA-14 cannot be implemented correctly in isolation from these decisions.

### 3.3 Open contract items

- Namespace model: one function namespace or multiple namespaces.
- Identifier equality: case sensitivity, Unicode normalization, permitted code points and escape rules.
- Scope rules for parameters and nested scopes, even though local declarations are excluded in the proposed profile.
- Duplicate declaration policy and whether duplicate symbols receive identities.
- Forward declarations/references and declaration collection order (GA-07).
- Visibility filtering and treatment of inaccessible versus nonexistent names (GA-15).
- Ambiguity behavior, even if overloads are excluded from P1-01.
- SymbolId allocation scope, owner/context qualification, lifetime and stale-handle behavior.
- Whether stable IDs persist across reparses/incremental revisions; CYR-DOC-0084 explicitly leaves incremental stability to other contracts.
- Error/recovery representation: malformed declarations must not silently become valid lookup candidates.

### 3.4 Critical invariants

- A SymbolId is not a source offset, spelling, AST node ID, PlaceId, ValueId or ABI symbol name.
- A SymbolId must resolve only in its declared owner/context and compatible snapshot/profile.
- Every successful binding must preserve provenance to the exact source occurrence and declaration.
- Consumers must not re-resolve by text after binding.
- Duplicate or invalid declarations must not enter the callable symbol table unless the approved semantic contract explicitly defines recovery behavior.
- Unknown, ambiguous, stale or cross-context binding evidence must fail closed at the next semantic barrier.

**Disposition:** GA-14 remains Proposed. Stable-identity requirements are supported at the representation level by CYR-DOC-0084 v0.2, but source lookup, namespace, scope, equality and identity lifecycle are not closed.

## 4. GA-15 — Visibility and linkage

### 4.1 Three different layers

The decision must explicitly distinguish:

1. **Source visibility:** whether a declaration is eligible to be named/referenced from a source context.
2. **Compiler symbol linkage:** whether a resolved declaration is internal to a compilation unit/module or participates in cross-unit linking.
3. **Object-format symbol representation:** how the backend encodes a compiler-approved linkage decision in COFF/LLVM.

These are not interchangeable. An internal source function may still need a backend symbol name; a COFF external symbol in a hand-authored smoke fixture proves only toolchain mechanics, not Cyrastra source-level public visibility or ABI.

### 4.2 Candidate P1-01 restriction

The current proposal recommends all functions internal to the one-file compilation unit, with no exported/public ABI and no external declarations. This is a bounded project restriction, but it remains a proposal and must not be silently treated as accepted.

If approved, the implementation contract still needs:
- exact meaning of internal visibility;
- whether calls across functions in the same source unit are eligible subject to GA-14;
- whether any declaration can be referenced from another compilation unit;
- whether emitted object symbols are local/private and the exact backend mapping;
- deterministic symbol mangling/uniqueness rules, even for internal symbols;
- collision handling and reserved compiler/runtime symbol namespace;
- whether dead/unreferenced internal functions are emitted or removed;
- separation between source visibility, LLVM linkage, COFF storage class and eventual public ABI;
- behavior for declarations with invalid or unsupported visibility syntax.

### 4.3 Cross-contract dependencies

- GA-02 one-file unit restriction is necessary but does not itself define linkage.
- GA-07 declaration collection controls which declarations are available before bodies are resolved.
- GA-14 defines binding identity after visibility eligibility.
- GA-01 object-only milestone does not define exported symbol semantics.
- GA-05 and source ABI authorities are needed before any public/external function ABI can be admitted.
- Build/module identity and CYR-DOC-0086 snapshot/unit identity must be aligned before multi-unit linkage is introduced.

**Disposition:** GA-15 remains Proposed. Internal-only linkage is a candidate P1-01 restriction, not an accepted source or ABI rule.

## 5. GA-16 — Diagnostics contract

### 5.1 Required phase ownership

| Failure | Producer phase | Required semantic context |
|---|---|---|
| Malformed identifier/declaration syntax | Lexer/parser | Source snapshot, token/span and recovery state |
| Duplicate declaration | Declaration collection | Both declaration identities/spans and namespace |
| Unresolved name | Name resolver | Source occurrence, lookup scope and snapshot |
| Ambiguous name | Name resolver | Candidate declaration identities and deterministic candidate ordering |
| Inaccessible declaration | Resolver/visibility analysis | Name occurrence and visibility reason; distinguish only if approved policy requires |
| Invalid/cross-context/stale SymbolId | Semantic barrier/validator | Expected and actual identity owner/snapshot |
| Unsupported linkage/visibility | Declaration validation | Source declaration and approved profile |
| Call arity/type mismatch | Call/type analysis | Resolved callee identity, argument/parameter mapping and types |
| Recursion cycle | Call-graph validator, conditional on GA-08 | Resolved call edges and graph snapshot |

Diagnostics are observations of failed semantic obligations. A diagnostic engine should not make a best-effort name binding or fabricate a valid symbol to keep later passes running.

### 5.2 Determinism and provenance

The existing proposal's deterministic ordering candidate (source span, phase rank, stable code, stable identity) is a useful engineering direction, but not accepted. The final contract must define:
- stable diagnostic identity/code namespace and versioning;
- severity taxonomy and whether warnings/notes exist in P1-01;
- canonical coordinate unit and line/column conversion;
- primary and secondary span ownership;
- deterministic tie-breaking independent of hash iteration, scheduling and filesystem order;
- diagnostic grouping for cycles and duplicate declarations;
- independent-error precedence and cascade suppression;
- whether any frontend error blocks all object emission;
- parser recovery limits and explicit invalid/recovery nodes;
- localization/message text policy separate from machine-stable codes.

The current source infrastructure uses byte-based half-open spans, but this implementation detail does not by itself approve the language diagnostic coordinate contract or user-facing line/column conventions.

### 5.3 Error-state propagation

A failed phase must publish an explicit failure/recovery state. Downstream passes may continue only when their contract declares the invalid input irrelevant and safe to inspect. Otherwise they must stop at a barrier. In particular:
- unresolved references cannot become guessed SymbolIds;
- malformed declarations cannot be treated as valid callable declarations;
- a stale fact cannot be reported as a current semantic fact;
- secondary diagnostics must not hide the root cause or rely on message-text deduplication;
- no object should be emitted from a frontend-invalid compilation unless an explicitly approved partial-output contract says otherwise.

**Disposition:** GA-16 remains Proposed. The category families and ordering/recovery ideas are useful proposals, but CYR-DOC-0008 authority, coordinate conventions, stable code/severity policy and owner decisions remain open.

## 6. Shared evidence lifecycle requirements

- Every semantic fact must identify its producer, producer/schema version, subject, snapshot/profile, direct dependencies and provenance.
- NotRun must not be represented as ProvenNotApplicable.
- Unknown, Rejected, Stale and InternalFailure must not be accepted as successful binding/visibility/diagnostic evidence.
- Every dependency must resolve to the compatible snapshot or an explicitly permitted immutable authority input.
- Any change to declarations, visibility policy, identifier rules, source snapshot, compiler/profile version or relevant semantic authority invalidates dependent binding and downstream call/type facts.
- Evidence publication must be atomic at a semantic barrier; consumers must not observe a partially updated binding set.
- One semantic fact kind has one declared producer authority; downstream consumers may validate but must not impersonate the producer.

These are requirements for a future approved contract, not frozen C++ types, pass names, APIs or serialized schemas.

## 7. Consolidated blockers and safe work

### Hard blockers
1. AUTH-01 source authority path remains unselected.
2. GA-07 declaration collection/forward-reference policy is unresolved.
3. GA-14 lookup, namespace, identifier equality and SymbolId lifecycle are unresolved.
4. GA-15 internal/public/external visibility and linkage policy is unapproved.
5. GA-16 depends on missing CYR-DOC-0008 authority or a new approved diagnostic contract.
6. GA-05 detailed source type contract remains blocking for call/type diagnostics and downstream typed binding.
7. Gate B evidence schema, invalidation and VLU acceptance contracts remain proposals.

### Safe work
- Maintain traceability from each GA decision to authority, producer, consumer and evidence lifecycle.
- Prepare owner-facing decision questions without selecting answers.
- Reconcile diagnostic category coverage with the exact GA-01…GA-16 profile.
- Verify current Stage 0 diagnostic provenance tests separately from future frontend diagnostic conformance.

### Blocked work
- Implementing source name resolution or visibility rules as if proposed options were approved.
- Creating positive Cyrastra source fixtures with guessed grammar.
- Freezing SymbolId APIs, persistent ID policy or evidence serialization.
- Freezing diagnostic codes/severities/coordinate conventions.
- Treating LLVM/COFF linkage behavior as Cyrastra source semantics.

## 8. Required owner decisions (no selections made)

1. Approve or amend GA-14 lookup and stable declaration identity contract, including identifier equality and scope.
2. Approve or amend GA-15 internal-only P1-01 visibility/linkage restriction and define its compiler-to-COFF mapping boundary.
3. Approve or amend GA-16 diagnostic taxonomy, deterministic ordering, recovery and artifact suppression policy after reconciling CYR-DOC-0008.
4. Decide GA-07 declaration ordering/forward-reference policy jointly with GA-14.
5. Select AUTH-01 recovery of original authorities or explicit approval of new bounded versioned contracts.

## 9. Status and changelog

- **2026-12-23:** Initial integrated GA-14/15/16 audit. No owner decision selected, no normative specification promoted, no source implementation or fixture authorized, and no gate status changed. Gate A and Gate B remain Open. Compiler progress remains 1/10 (10%).


## 10. Current decision reconciliation — 2026-12-25

The findings in §§1–9 are historical audit evidence. Their former dispositions (GA-14/15/16 Proposed) are superseded by CYR-DEC-GA14-GA15-GA16-001 and CYR-SPEC-P1-01 v0.10.0:

- GA-14 is Accepted within ICP-1: separate function and per-function parameter namespaces; unique declarations; exact case-sensitive equality without normalization; whole-unit collection; opaque snapshot/unit-scoped identity; stale/foreign/recovery identities fail closed. Concrete SymbolId representation remains Open.
- GA-15 is Accepted within ICP-1: internal-only source visibility for the one source compilation unit; no public/exported/external/imported/cross-unit source declarations or references. LLVM/COFF linkage and mangling remain backend-owned/Open.
- GA-16 minimum is Accepted within ICP-1: structured category/phase/span/snapshot provenance, deterministic ordering, half-open UTF-8 byte spans, Error-only severity, invalid/recovery isolation, separation of internal failures and fail-closed COFF gating.

GA-16 public code allocation, localization/rendering, invalid-encoding and external coordinate conversion, grammar-dependent parser recovery/budgets, cycle grouping/primary-edge policy, independent-error precedence and CYR-DOC-0008 reconciliation remain Open. Concrete grammar/lexical policy, Gate A and Gate B remain Open. No source frontend implementation is claimed.

## 11. Current GA-16 subcontract reconciliation — 2026-12-25

The historical Open statements in §§5/7 are superseded in part by CYR-DEC-GA16-DIAGNOSTIC-CODES-001 and GA14/15/16 decision v0.2.0. ICP-1 now has accepted public code strings and additive compatibility, 1-based line/byte-column presentation, one deterministic diagnostic per cyclic SCC, and no lexical/parser recovery. The accepted grammar's parser fail-fast rule and lexical first-unsupported-byte rule govern; generic recovery language in earlier proposals does not apply to ICP-1.

Remaining Open: localized message catalogue/parameters, renderer/source excerpts, display columns/tab expansion, external UTF-16/LSP conversion, independent-error precedence, duplicate-event suppression identity and historical CYR-DOC-0008 recovery/replacement. GA-14/15 remain Accepted within ICP-1. D11/D12 bounded decisions are Accepted. Gate A/B remain Open; compiler progress remains 1/10 (10%).