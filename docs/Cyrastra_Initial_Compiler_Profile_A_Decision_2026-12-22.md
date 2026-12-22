# Cyrastra — Initial Compiler Profile A Decision — 2026-12-22

**Decision status:** Accepted by project owner on 2026-12-22  
**Scope:** First working Cyrastra compiler / initial bounded compiler profile (P1-01)  
**Decision authority:** The canonical Gate A register records the owner disposition. This document preserves the rationale and lifecycle boundary.  
**Important:** This is a staged implementation decision, not a permanent reduction of the Cyrastra language vision.

## 1. Owner decision

The project owner selected **Option A — narrow immutable by-value Int64 profile** for the first working compiler.

The first compiler may begin with a deliberately restricted, explicit source subset:
- one canonical signed 64-bit source type, subject to the detailed source contract and authority closure;
- explicit parameter and result annotations;
- immutable logical by-value parameter/result semantics;
- no observable source storage/address identity;
- no borrowing/references, ownership-bearing payload, Drop or hidden cleanup in this initial profile;
- only the exact function/call/return constructs admitted by the separately approved P1-01 grammar.

These are scope boundaries for the initial compiler profile. The exact syntax, source type identity, value domain, representation and transfer rules still require their normative contract and conformance evidence. The decision does not itself approve every detail of the candidate Int64 proposal.

## 2. Temporary scope boundary — not a language ceiling

The exclusions above apply only to the initial compiler profile. They must **not** be interpreted as permanent exclusions from Cyrastra.

The project retains its broader language direction and previously documented capabilities. Later compiler phases must account for the full intended language design, including richer type families, aliases and conversions, generics, traits/interfaces, aggregates and user-defined types, references/pointers and addressable storage, ownership/borrowing/lifetimes, initialization/move/copy and Drop/cleanup semantics, richer control flow and error handling, async/concurrency and I/O/event-loop capabilities, and the remaining documented language/toolchain capabilities.

This list is a preservation checklist, not a claim that every feature is already normatively specified or implemented. The authoritative feature inventory remains the project archive, specification registry and relevant source/design records. Before a later feature is implemented, its authority and semantics must be recovered or explicitly approved, reconciled with existing contracts, and added to the roadmap with conformance requirements.

No future feature may be silently dropped because it is absent from the first compiler profile.

## 3. Versioned profile and extension rule

Treat the initial restrictions as a named, versioned profile (working label: **ICP-1**, Initial Compiler Profile 1).

Required rules:
1. ICP-1 exclusions are local to the profile; they do not amend the full language vision.
2. Later profiles may extend the source type inventory and expression/statement constructs.
3. New features must not retroactively change ICP-1 semantics or silently reinterpret existing programs.
4. Any extension that changes representation, aliasing, address observability, ownership, borrowing, Drop, effects or ABI must define explicit compatibility and migration rules.
5. The source Type identity domain remains separate from logical IR Type identity, LLVM carrier type and target ABI classification.
6. Profile membership and any Place/ownership non-applicability claim must be compiler-checkable, typed, complete, snapshot-bound and fail-closed.
7. The compiler architecture must not hard-code “no Place/ownership ever”; it may establish non-applicability only for ICP-1 and must preserve extension points for later semantic facts.

## 4. Conditions before implementation

Selecting Option A does not close all dependencies. Before conforming implementation begins:
- resolve AUTH-01 (recover and verify historical authority or explicitly approve a new versioned authority);
- approve the concrete ICP-1 source grammar and lexical contract;
- close GA-05's exact source Type identity, value domain, alias policy and parameter/result transfer semantics;
- specify the complete ICP-1 exclusion inventory and typed proof of Place/ownership/borrow/Drop/cleanup non-applicability;
- close call graph, recursion, effects, normal return, divergence and exceptional behavior;
- close logical IR type/signature and total source-to-IR mapping;
- close target ABI and Smart Passing boundary, including SP-031 result/return transfer;
- define conformance fixtures and independent verifier oracles.

Until these conditions are met, Option A is a selected direction, not implementation authorization.

## 5. Gate and roadmap status

- **Option A:** selected for the first working compiler.
- **Option B:** deferred to later profiles if/when addressable, borrowed or ownership-bearing source constructs are admitted.
- **Option C:** not selected for the current P1-01 objective.
- **AUTH-01:** remains Open / unselected.
- **GA-05:** initial profile direction selected; detailed contract closure remains Open / blocking until conditions in §4 are satisfied.
- **Gate A / Gate B:** remain Open.
- **Compiler progress:** remains 1/10 (10%); no implementation work is counted by this decision.

## 6. Changelog

- **2026-12-22:** Owner selected Option A for the first working compiler, with an explicit temporary profile boundary and preservation of the broader Cyrastra language vision. No source grammar or detailed type/ownership rule is inferred beyond the decision above.
