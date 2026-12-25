# Cyrastra P1-01 — Gate A Owner Resolution Packet, Batch 2

**Document ID:** CYR-P1-01-GATE-A-OWNER-RESOLUTION-BATCH-2  
**Version:** 0.1.1  
**Date:** 2026-12-24  
**Status:** Owner review packet / Proposed — no decisions approved  
**Branch:** `develop`  
**Authority:** Canonical Gate A register: `docs/Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md`. Batch 1 remains the detailed recommendation source for GA-05 and coupled call/return semantics. This packet does not replace the canonical register.

## 1. Objective and scope

Batch 1 already treats GA-05 and the GA-06/07/08/09/13 call semantics as a coupled technical package. The dependency matrix subsequently classified the remaining decisions. This packet makes a narrower set of policy-level decisions reviewable by presenting concrete alternatives, consequences and a bounded recommendation.

**In scope:** GA-01, GA-02, GA-03, GA-04, GA-11, GA-14 namespace/identity subchoices, GA-15, and the deferral boundary for GA-16.

**Out of scope:** GA-05 D01–D12 and the coupled GA-06/07/08/09/10/13 package. Those remain governed by Batch 1 and their canonical owner decisions.

No option below is approved. A recommendation repeated here does not become normative by repetition.

## 2. Status baseline

- AUTH-01 Path B: Selected.
- ICP-1 Option A direction: Accepted, details open.
- GA-01…GA-04, GA-11, GA-14, GA-15, GA-16: current canonical statuses remain as recorded in the Gate A register; recommendations below do not change them.
- GA-05 detailed contract: Open / blocking.
- Gate A and Gate B: Open.
- Grammar Candidate v0.1.1 remains non-normative.
- No implementation authorization is granted.

## 3. Decision options

### GA-01 — P1-01 milestone boundary

**Question:** What artifact does the first source compiler milestone promise?

| Option | Scope | Consequences |
|---|---|---|
| A — COFF object only | Compile admitted functions to Windows x86-64 COFF object files; no process entry, executable link, startup or runtime. | Smallest honest milestone; validates frontend→IR→ABI→object path without conflating runtime design. |
| B — executable without runtime facilities | Add a process entry convention and link a minimal executable, with a precisely bounded startup contract. | Requires entry-point semantics, object/link contract and platform startup decisions; expands Gate B and P1-02 boundary. |
| C — complete executable/runtime slice | Include startup and runtime integration. | Largest scope; depends on runtime ABI, initialization, errors and deployment behavior not yet closed. |

**Recommendation:** A. Keep P1-01 explicitly source-to-object. Define executable entry/runtime as a later milestone. This matches the existing P1-01 objective and avoids claiming an executable compiler before its entry and startup contracts exist.

**Closure evidence:** normative milestone clause; object format/target statement; negative scope list; test proving object emission and explicitly not claiming executable linking.

### GA-02 — source-unit scope

**Question:** What is the compilation and name-resolution unit?

| Option | Scope | Consequences |
|---|---|---|
| A — one physical source file | One file is one compilation unit; no imports, modules, packages or cross-file symbol resolution. | Bounded declaration collection, identity and diagnostics. |
| B — multiple files in one module | Several files form one module with shared declarations. | Requires module identity, file ordering, duplicate rules, visibility, deterministic aggregation and cross-file diagnostics. |
| C — package/module graph | Imports and package dependencies are part of P1-01. | Requires package resolution, dependency graph, manifests and build integration. |

**Recommendation:** A. It gives the first compiler a deterministic closed-world declaration set and does not prevent multi-file modules in the full language.

**Closure evidence:** define whether the unit is one input path or one source buffer; duplicate declaration scope; file identity in diagnostics; explicit rejection/deferment of imports and cross-file references.

### GA-03 — function category

**Question:** Which callable declaration kinds are admitted?

| Option | Scope | Consequences |
|---|---|---|
| A — ordinary free functions | Non-generic, non-method, non-closure, non-async functions only. | One declaration and call model; no receiver, capture, generic substitution or task semantics. |
| B — ordinary functions plus methods | Add methods and receiver semantics. | Requires nominal/structural type identity, receiver lookup, method resolution and possibly implicit receiver passing. |
| C — broad callable model | Add generics, closures, async, traits or function values. | Requires several independent semantic and ABI contracts; incompatible with a minimal P1-01 slice. |

**Recommendation:** A. Treat it as a bounded profile restriction, not a statement that these features are absent from Cyrastra.

**Closure evidence:** exact declaration category and explicit exclusion list; ensure grammar candidate does not accidentally admit unsupported declaration forms.

### GA-04 — annotation and conversion policy

**Question:** How are parameter/result types supplied and matched in P1-01?

| Option | Scope | Consequences |
|---|---|---|
| A — explicit annotations, exact identity | Every parameter and result is explicitly annotated; no inference, implicit conversion, promotion, cast or reinterpretation. | Avoids inference and coercion algorithms; depends on GA-05 defining canonical Type identity. |
| B — explicit annotations with conversions | Annotations required, but selected conversions are admitted. | Requires conversion graph, ranking, diagnostics, value-preservation/overflow rules and IR conversion operations. |
| C — inference permitted | Some or all annotations may be omitted. | Requires inference constraints, generalization/binding rules, diagnostics and interaction with generics/overloads. |

**Recommendation:** A. Exact source Type identity must be defined by GA-05; LLVM carrier equality is not a substitute.

**Closure evidence:** required annotation locations; exact type equality predicate; explicit no-conversion rule; positive and negative typing fixtures.

### GA-11 — local declarations and storage

**Question:** Are local variables part of the first slice?

| Option | Scope | Consequences |
|---|---|---|
| A — exclude locals | No let/var, local storage, assignment or local scope in P1-01. | Avoids initialization, definite assignment, mutability, local Place and storage-lifetime rules. |
| B — immutable locals only | Add initialized immutable locals. | Still requires lexical scope, shadowing, initializer typing, lifetime/storage, Place and cleanup applicability rules. |
| C — mutable and immutable locals | Add let/var and assignment. | Adds mutability, definite assignment, reinitialization, aliasing/borrow and potentially Drop semantics. |

**Recommendation:** A. It is the only option that keeps the initial profile aligned with the existing parameter-reference/direct-call return proposal without silently inventing local semantics.

**Closure evidence:** exact exclusion of local declarations and assignments; parser/semantic negative fixture families; explicit statement that this is a P1-01 exclusion only.

### GA-14 — names, namespaces and stable declaration identity

**Question:** How are function and parameter names compared and resolved?

| Subdecision | Option A — bounded deterministic policy (recommended) | Option B — alternative |
|---|---|---|
| Identifier case | Case-sensitive exact spelling. | Case-insensitive or normalized identifiers; requires normalization and collision rules. |
| Function namespace | One compilation-unit-wide namespace for ordinary functions. | Nested/module namespaces; requires scope graph and qualification. |
| Parameter namespace | One separate namespace per function. | Shared or nested scope model; increases collision/shadowing complexity. |
| Duplicate declarations | Reject duplicate function names in the unit and duplicate parameter names in one function. | Permit overloads/shadowing; requires signatures, overload resolution and ambiguity rules. |
| Cross-kind spelling collision | A parameter may have the same spelling as a function because callee and value-reference lookup use disjoint syntactic/name categories; each reference resolves only in its category. | Forbid all cross-kind collisions; simpler diagnostics but unnecessarily couples independent namespaces. |
| Identity | Every declaration gets a stable compilation-context-qualified ID; every resolved reference stores that ID. | Name strings remain primary through later passes; risks repeated lookup and unstable binding. |

**Recommendation:** Option A as a complete bundle. It gives deterministic binding without adding overloads or nested scopes. However, the exact identifier character set, Unicode normalization and source coordinate rules remain separate lexical decisions; case sensitivity alone does not settle them.

**Dependencies:** GA-06 call binding, GA-07 declaration collection, GA-08 graph construction, GA-16 diagnostics and the relevant Gate B provenance rules.

**Closure evidence:** exact namespace clauses; positive and negative collision fixtures; stable identity/provenance checks; duplicate and unresolved-name diagnostics.

### GA-15 — symbol visibility and linkage

**Question:** Which symbols may cross the compilation-unit boundary?

| Option | Scope | Consequences |
|---|---|---|
| A — internal-only | All P1-01 functions have internal linkage; no public/exported/external declarations. | Avoids public ABI and external declaration semantics; object still contains internally callable functions. |
| B — exported definitions | Allow explicitly public functions. | Requires visibility syntax, export policy, externally stable naming and ABI compatibility rules. |
| C — external declarations and imports | Allow references to functions defined outside the unit. | Requires external symbol declarations, import/link model, unresolved-symbol behavior, ABI contract and dependency handling. |

**Recommendation:** A. This is the narrowest source/object boundary and preserves the option to add exported and external linkage later.

**Closure evidence:** source visibility rule or explicit absence of visibility modifiers; object symbol visibility mapping; rejection of external declarations and cross-unit calls; test that does not confuse LLVM linkage mechanics with source semantics.

## 4. GA-16 diagnostic deferral boundary

GA-16 cannot be completely closed by choosing a few diagnostic categories. The packet recommends splitting its closure work:

**Minimum P1-01 diagnostic contract (closure-critical):**
- stable diagnostic IDs/categories for lexical error, syntax error, duplicate declaration, unresolved reference, arity mismatch, source Type mismatch, invalid return and prohibited construct;
- deterministic source span units and line/column mapping;
- deterministic primary location and ordering for diagnostics emitted from the same compilation;
- clear phase gating so invalid/unresolved syntax is not lowered;
- no fabricated recovery semantics for constructs not in the grammar.

**Defer from P1-01 only if explicitly recorded:**
- rich IDE fix-it edits;
- multi-file diagnostic aggregation;
- sophisticated parser recovery beyond safe synchronization;
- localized prose and long-term diagnostic compatibility policy.

**Not recommended:** defer coordinate units or stable diagnostic identity. Source spans are part of compiler/editor interoperability and cannot be left as an accidental property of the current byte-based SourceSpan implementation.

GA-16 remains Proposed in the canonical register. Its closure work remains open until the canonical owner clauses and source-coordinate authority are reconciled.

## 5. Recommended bounded disposition set for owner review

This is the recommended coherent set, not an approval:

| Decision | Recommended option | Current state |
|---|---|---|
| GA-01 | A — COFF object only | Proposed |
| GA-02 | A — one source file | Proposed |
| GA-03 | A — ordinary free functions only | Proposed |
| GA-04 | A — explicit annotations and exact Type identity | Proposed |
| GA-11 | A — exclude locals | Proposed |
| GA-14 | A bundle — case-sensitive, separate function/parameter namespaces, reject duplicates, stable context-qualified IDs | Proposed |
| GA-15 | A — internal-only linkage | Proposed |
| GA-16 | Minimum compiler diagnostic contract required; IDE enhancements deferred explicitly | Proposed |

No status is changed by this table. If the owner selects a different option, downstream specifications and fixtures must be revised rather than preserving contradictory defaults.

## 6. Required update protocol after owner disposition

For each owner decision:
1. Record Accepted, Rejected or Deferred in the canonical Gate A register with date, exact option and rationale.
2. Update CYR-SPEC-P1-01 in a new version; retain the old version.
3. Update the grammar candidate only where the disposition changes grammar or rejection behavior.
4. Update the Gate A dependency matrix and relevant Gate B contracts.
5. Add positive/negative fixture definitions with expected outcomes and proof provenance.
6. Re-run the cross-contract audit and documentation CI.

Do not change canonical status merely because an option is recommended in this packet.

## 7. Explicit non-decisions

This packet does not:
- approve GA-01, GA-02, GA-03, GA-04, GA-11, GA-14, GA-15 or GA-16;
- close GA-05 or settle its D01–D12;
- select the empty/non-empty parameter and argument rule;
- settle forward references, recursion, call argument domain, evaluation order or normal-return effects;
- define concrete grammar or lexical coordinate units;
- close Gate A or Gate B;
- authorize Lexer/Parser, source-to-IR or source-to-object implementation.

## 8. Changelog

- **0.1.1 — 2026-12-25:** Corrected two GA-16 status references to match the canonical Gate A register (Proposed); clarified that the diagnostic closure work remains open. No owner decision or recommendation changed.
- **0.1.0 — 2026-12-24:** Initial Batch 2 owner review packet for source/object boundary, source-unit scope, function category, annotation policy, locals, name identity, linkage and minimum diagnostic deferral. All recommendations remain Proposed/Open.
