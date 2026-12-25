# CYR-DEC-GA-CALL-RETURN-001 — ICP-1 Call, Return and Effect Profile

**Date:** 2026-12-25  
**Version:** 0.1.0  
**Status:** Accepted within ICP-1 / P1-01 only  
**Branch:** `develop`  
**Authority:** Delegated technical-decision authority. Cross-checked against CYR-SPEC-P1-01 v0.6.0, CYR-DEC-GA05-D05-001, CYR-DEC-GA05-TRANSFER-001, the canonical Gate A register, the Call Graph/Effects/Termination Closure Audit, the Gate A Closure Simulation, Gate B CFG/Place/Smart Passing reconciliation, and source/IR/ABI/Smart Passing cross-contract audit.

## 1. Decision and scope

This decision closes the semantic profile owned by GA-06, GA-07, GA-08, GA-09 and GA-13 for ICP-1/P1-01. It selects one deliberately narrow, internally consistent call/return profile. It does not define concrete source grammar, lexer tokens, punctuation, name spelling, diagnostic codes, IR schemas, ABI classification, Smart Passing, or implementation APIs. It does not constrain later Cyrastra profiles or the full language.

The decision is conditional on the already accepted ICP-1 source type and value domain: exact canonical Int64, immutable logical parameter bindings, logical by-value argument/result transfer, and the D05 value-node inventory.

## 2. GA-06 — direct calls and argument domain

1. Only a direct call to one statically resolved function declaration in the same compilation unit is admitted.
2. Indirect calls, function values, callbacks, dynamic dispatch, overload resolution, variadic calls, foreign/external targets and cross-unit calls are excluded.
3. A call must supply exactly one argument for every declared parameter of its target. Exact canonical source Type identity is required at every position; no conversion or coercion is performed.
4. Every call argument must be a resolved ParameterReference belonging to the caller function. A DirectCallResult, nested call, literal, operator or other expression is not an admitted argument.
5. Argument position is significant: argument i maps to parameter i. The compiler and logical IR must preserve this ordered mapping exactly.
6. Parameter-reference reads have no source-visible evaluation side effects. No relative evaluation order is observable in this profile, but source positional order must be retained for binding, provenance and ABI classification.
7. A DirectCallResult is admitted only as the sole return operand of the containing function, never as an argument or as part of a larger expression.

## 3. GA-07 — declaration collection and forward calls

The compiler must collect the complete function declaration inventory for the one source compilation unit before resolving any function body or call edge. A call may target a compatible function declared earlier or later in the same unit. No call may target a declaration outside that complete inventory.

The call graph is built only after all call targets have been resolved to exact declaration identities under the applicable name-resolution authority. An incomplete, ambiguous, stale or foreign declaration inventory is a hard rejection, not a reason to guess a target.

## 4. GA-08 — recursion exclusion

Direct and indirect recursion are excluded from ICP-1. The complete resolved direct-call graph for the compilation unit must be acyclic.

The validator must detect every cycle length, including self-cycles, mutual cycles and cycles involving three or more functions. It must inspect the complete graph, not only functions reachable from a presumed entry point. Forward calls remain admitted when the graph is acyclic.

Cycle rejection must be deterministic for an identical compatible snapshot. Exact diagnostic identity, wording, source coordinate policy and precedence remain owned by GA-16 and the diagnostic authority.

## 5. GA-09 — return and body shape

1. Every admitted function declares the exact canonical Int64 result type.
2. Every function body contains exactly one return operation, and that return is the only executable body operation in ICP-1. No fallthrough path, implicit return, early return, or additional statement is admitted.
3. The sole return operand is either:
   - a ParameterReference belonging to the current function; or
   - one DirectCallResult from an admitted direct call satisfying §2.
4. The operand's exact canonical source Type identity must equal the declared result Type identity.
5. A direct-call result is a logical source value with compositional source provenance. Its physical extraction and the callee's physical result placement remain the responsibility of the separately approved ABI/backend boundary; no Smart Passing result/return participation is implied.
6. Every function must declare at least one parameter. Empty parameter lists are excluded from ICP-1. Since call arity is exact and every target has at least one parameter, empty argument lists are also excluded.

The non-empty parameter rule resolves the existing terminal-producer contradiction without reopening D05 or adding literals: every finite acyclic call graph has at least one leaf, and every leaf can return one of its own parameters.

## 6. GA-13 — source effects and normal-return profile

The admitted ICP-1 source operation set is effect-free and normal-returning at the source-language level:

- parameter-reference reads are immutable, pure logical-value reads;
- a direct call inherits only the already validated source effect and normal-return summary of its exact callee;
- no admitted source construct performs I/O, mutation, allocation, synchronization, suspension, cancellation, panic, throw, unwind, abort, process exit, or an external operation;
- no admitted construct introduces a branch, loop, cleanup action, destructor, or other exit path.

The compiler must produce or validate explicit, immutable, snapshot-bound call-graph and effect/normal-return evidence. The following inductive rule is selected:

- **Base case:** a function whose sole return operand is a ParameterReference has an empty source-effect set and a proven normal source return.
- **Inductive case:** a function whose sole return operand is a DirectCallResult has an empty source-effect set and a proven normal source return only when its exact callee identity has a current, complete, accepted normal-return summary and the call graph is complete and acyclic.
- **Failure rule:** missing, Unknown, Unsupported, Invalid, Stale, foreign, incomplete or contradictory evidence never becomes a success verdict. No source-to-IR handoff may rely on an unproven summary.

The acyclic graph bounds the chain of source calls. This is a bounded source-level proof, not a theorem that arbitrary Cyrastra programs terminate. Host/environment failures such as process termination, hardware faults and resource exhaustion are outside this source-effect guarantee and must not be relabeled as a successful compiler proof.

This decision does not waive the independent D09 PlaceNonApplicability and OwnershipCleanupNonApplicability proofs. It does not infer those proofs from an empty effect set, a scalar type label, or call-graph acyclicity. Runtime/host exceptional cleanup remains a separate concern.

## 7. Empty-list contradiction resolution

The previous candidate allowed empty parameter and argument lists while admitting only parameter references and direct-call results as value producers and excluding recursion. That combination has no finite acyclic zero-parameter leaf.

ICP-1 therefore requires at least one parameter per function and exact non-empty argument lists at every call. This is a profile limitation only. Zero-argument functions remain a possible future-language feature when a terminal value producer or another coherent return rule is designed and approved.

## 8. Required compiler-owned evidence and validation

Before any future VLU acceptance or lowering:

- the declaration inventory and resolved call graph must be complete and bound to one compatible CompilationSnapshotId;
- every edge must identify its exact caller, callee and ordered ParameterReference-to-parameter mapping;
- the graph validator must reject all cycles;
- every function must have a validated one-return body shape and exact result provenance;
- effect and normal-return summaries must be producer-owned, dependency-complete, immutable and freshness-checked;
- every DirectCallResult must consume a current accepted callee summary;
- all missing, unknown, stale, foreign or contradictory evidence must fail closed;
- source result provenance must remain distinct from logical IR identity, LLVM carrier and physical ABI result classification.

These requirements select semantic obligations, not concrete schemas, hash formats, algorithms, diagnostic codes or APIs.

## 9. Explicit non-decisions and remaining blockers

This decision does not close:

- concrete grammar/EBNF, lexical rules, tokenization, punctuation or source examples;
- GA-01…GA-04, GA-10…GA-12, GA-14…GA-16, except the narrowly stated semantic constraints above;
- detailed function/parameter name lookup, declaration-ID schema, namespace spelling or diagnostic precedence;
- GA-05 D09 function-level proof schemas/coverage/validators, concrete D11 type-ID/mapping entries, or D12 physical ABI/Smart Passing route;
- logical IR call/result schemas, CFG/effect producer schemas, VLU schema or evidence lifecycle implementation;
- Windows x64 physical ABI classification, LLVM lowering, PPP-vs-ABI-only policy, or Smart Passing API/strategy;
- any compiler implementation authorization.

GA-05 remains Open / blocking for its remaining proof/mapping/ABI obligations. Gate A and Gate B remain Open. No source frontend, call-graph validator, effect analysis, VLU, lowering or source-to-COFF implementation is claimed.

## 10. Required conformance coverage

The conformance matrix must include positive and negative scenarios for parameter-only arguments, exact ordered arity/type mapping, forward calls, direct/mutual/longer cycles, acyclic call chains, one-return body shape, return type mismatch, nested-call argument rejection, zero-parameter function rejection, empty argument rejection, pure source-effect closure, normal-return induction and fail-closed stale/unknown callee evidence.

All scenarios remain Blocked until the concrete grammar, dependent Gate B evidence contracts, implementation authorization and executable test harness exist.

## 11. Status effect

GA-06, GA-07, GA-08, GA-09 and GA-13 are Accepted within ICP-1/P1-01 only under this decision. The semantic call/return/effect profile is closed; concrete grammar and proof schemas remain open. Gate A and Gate B remain Open. Compiler implementation progress remains 1/10 (10%).
