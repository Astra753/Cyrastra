# GA-06 / GA-07 / GA-08 / GA-09 / GA-13 Source Authority Evidence Audit — 2026-12-22

**Branch:** `develop`  
**Baseline:** `44f8d1825daaeb099c599a37c8d8c549cb8c9d53`  
**Status:** Bounded evidence audit; no owner decisions; non-normative  
**Scope:** Direct calls, declaration order, recursion, return behavior and control-flow/effect exclusions in ICP-1/P1-01.

## 1. Executive result

The checked evidence does not establish normative source rules for GA-06, GA-07, GA-08, GA-09 or GA-13. The master archive provides broad vocabulary and later integration proposals, but not a complete authenticated source authority for declaration lookup, forward references, recursion, call arguments, return/fallthrough, effects or termination.

The accepted ICP-1 Option A direction does not settle any of these decisions. It narrows the initial value/parameter profile but does not establish that calls are finite, non-throwing, cleanup-free or recursion-free.

## 2. Evidence corpus and authority limits

### 2.1 Historical source authority

CYR-DOC-0003 (Semantic Analysis) and CYR-DOC-0026 (Control Flow & Execution Semantics) remain Unverified. The Source Verification Matrix records only archive registry summaries and later Draft/Proposed integration material. The original standalone authorities were not recovered in the checked Library/repository corpus.

### 2.2 Master archive §27

§27 “Core Grammar Resolution — Phase 1” is Draft / Proposed. It contains partial grammar fragments and unresolved grammar questions, but is not a complete EBNF and is not authenticated as CYR-DOC-0002 or CYR-DOC-0072. Its generic-aware parsing, statement termination and return fragments cannot be promoted to normative source rules.

### 2.3 Master archive §36

§36 is explicitly a Draft / Proposed integration audit of available consolidated material, not a reconstruction of all source specifications and not implementation evidence.

- §36.2 lists Name Resolution, Type Checking, Control Flow Analysis and Ownership Analysis as conceptual stages and expected outputs. It does not define lookup order, forward-reference policy, recursion semantics, a concrete source CFG schema or producer interfaces.
- §36.3 proposes invariants for evaluation order, divergence, ownership and async suspension. These are integration requirements, not closed source semantics for ICP-1.
- §36.4 identifies unresolved statement termination, block-tail behavior, await/spawn CFG edges, loop/`Never` integration and other gaps.

### 2.4 P1-01 proposals

The canonical Gate A proposal, bounded grammar draft, bounded source-language contract and call-graph/effects audit are useful owner-review artifacts. They consistently label the relevant rules Proposed/Open. They are not independent historical evidence and do not approve themselves.

## 3. Decision-by-decision evidence classification

| Decision | Available evidence | What it does not establish | Current state |
|---|---|---|---|
| GA-06 — direct calls | Archive registry summary mentions functions/calls; proposed profile restricts to statically resolved direct calls | Complete call grammar, argument domain, arity/type rules, evaluation order, effects | Proposed |
| GA-07 — declaration order | §36.2 says name resolution binds names to declarations; CYR-DOC-0084 summary expects stable symbol references | Whole-file collection, forward references, declaration-before-use, duplicate-name rules | Open |
| GA-08 — recursion | No recovered source rule; proposal identifies call-graph cycle check if recursion is excluded | Whether direct/mutual recursion is allowed; whether recursion exclusion is part of ICP-1 | Proposed |
| GA-09 — return | Archive examples include `return value`; §27 has a partial optional-expression return fragment | Complete return grammar, missing-return/fallthrough behavior, return operand domain, normal-return guarantee | Proposed |
| GA-13 — control flow/effects | §36.3 has proposed divergence/evaluation-order invariants; §36.4 lists open control-flow gaps | Whether panic/throw/unwind/cancellation/cleanup/Drop/divergence can occur in the initial profile | Proposed |

“Proposed” and “Open” are retained exactly as recorded in the canonical Gate A register; this audit does not normalize or upgrade them.

## 4. Dependency findings

1. **GA-07 and GA-08 are coupled but independent decisions.** If forward references are admitted and recursion is excluded, the compiler must resolve the complete direct-call graph and reject every cycle (self, mutual and longer). If forward references are excluded, the precise declaration visibility rule still requires approval.
2. **GA-06 and GA-13 are coupled.** Nested call arguments create evaluation-order and transitive effect/termination questions. Restricting call arguments to parameter references would reduce the problem but remains an unaccepted proposal.
3. **GA-09 and GA-13 are coupled.** A syntactic single return does not prove that a callee returns normally. Divergence, exceptional exits and cleanup behavior need either approved exclusions with a valid proof or explicit downstream representation.
4. **GA-14 is a prerequisite.** Call graph edges must use stable resolved declaration identities, not textual names or a second downstream lookup.
5. **GA-05 remains an upstream blocker.** The accepted ICP-1 direction does not define the complete source Type contract or the source-to-IR mapping required to check call arguments and results.
6. **Gate B remains independently blocking.** Logical call/result semantics, CFG/effect representation, ABI classification and SP-031 result/return transfer are not settled by Gate A grammar approval.

## 5. Safe conclusions

The following are evidence-backed conclusions about the current project state, not new language rules:

- No complete authenticated source authority for GA-06/07/08/09/13 is present in the checked corpus.
- §27 and §36 are Draft / Proposed material and cannot be treated as normative source authority.
- The P1-01 proposal's candidate rules remain unapproved.
- A one-block body and one return statement do not establish normal termination of called functions.
- Acyclicity checking is a required consequence only if the owner selects both forward calls and recursion exclusion.
- The compiler has no implemented name resolver, call graph analysis, source CFG analysis, effect/termination analysis or conformance fixtures for these rules.

## 6. Current status reconciliation

- ICP-1 Option A direction: Accepted for the initial working compiler only.
- Detailed GA-05: Open / blocking.
- GA-06: Proposed.
- GA-07: Open.
- GA-08: Proposed.
- GA-09: Proposed.
- GA-13: Proposed.
- GA-14 and GA-16: remain separate dependencies in the canonical register.
- AUTH-01: Open; Path A/Path B unselected.
- Gate A / Gate B: Open.
- Compiler progress: 1/10 (10%).

## 7. Changes and non-claims

This audit records evidence classification and dependencies only. It does not choose declaration ordering, call argument domain, recursion policy, return semantics, effect exclusions or CFG semantics. It does not create normative grammar, promote archive proposals, authorize implementation or change any gate status.

## 8. Next action

The next owner-review package should present GA-06/07/08/09/13 as explicit independent choices with their cross-dependencies, required conformance cases and Gate B consequences. It must not infer the answers from §27/§36 or from the accepted ICP-1 Option A direction. Until the owner selects an authority path and approves the required rules, source fixtures and frontend implementation remain gated.


## 9. Owner-review packet completion — 2026-12-22

The existing Gate A Owner Decision Consolidation Packet was expanded in §§12–16 rather than creating a duplicate packet. It now contains explicit option sets for GA-06/07/08/09/13, minimum conformance cases, Gate B consequences, conditional cross-decision logic and an owner decision-record template. The canonical Gate A register remains the sole decision authority; no options were selected and no status changed. The P1-01 Gate A Owner Decision Sheet links to the expanded packet. This fulfils the next-action recommendation in §8 without changing AUTH-01, Gate A/B or implementation authorization.

## 2026-12-23 — Integrated GA-06/07/08/09/13 closure cross-check

See [Integrated GA-06/07/08/09/13 Closure Audit](Cyrastra_GA06_GA07_GA08_GA09_GA13_Integrated_Closure_Audit_2026-12-23.md). The cross-check preserves the original authority finding: CYR-DOC-0003 and 0026 remain Unverified, and archive §27/§36 plus v0.2 integration drafts do not authorize source rules. It clarifies the dependency order GA-07/14 → GA-08 → GA-06 → GA-09 → GA-13, with GA-13 requiring effect closure for every admitted callee. Acyclicity is conditional on recursion exclusion and is not a normal-return proof. No option or implementation was approved.
