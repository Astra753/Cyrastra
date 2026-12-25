# CYR-DEC-GA01-GA04-001 — ICP-1 Object, Source-Unit, Function and Annotation Boundary

**Date:** 2026-12-25  
**Version:** 0.1.0  
**Status:** Accepted within ICP-1/P1-01  
**Branch:** `develop`  
**Authority:** Delegated technical-decision authority. Cross-checked against the canonical Gate A register, P1-01 Owner Resolution Packet Batch 2 v0.1.1, Gate A sequencing matrix, CYR-SPEC-P1-01 v0.10.0, the accepted GA-05 type contract and the accepted GA-06…GA-16 profile.

## 1. Decision summary

This decision closes GA-01, GA-02, GA-03 and GA-04 within ICP-1/P1-01 only. It fixes the first compiler vertical-slice boundary without claiming that the excluded capabilities are absent from the full Cyrastra language.

## 2. GA-01 — milestone artifact boundary

P1-01 compiles one admitted source compilation unit into a Windows x86-64 MSVC/COFF object file.

P1-01 does not promise:
- process entry-point semantics;
- executable linking or a runnable program;
- startup/runtime initialization;
- standard library/runtime packaging;
- deployment or installer output.

Object emission is permitted only after the frontend and every required Gate B proof/validation obligation succeeds. Any frontend source error or failed required semantic proof suppresses COFF object emission under GA-16.

The object-only boundary validates the source-to-object path without prematurely selecting process startup or runtime contracts. A later milestone may add executable linking/startup under separate approved contracts.

## 3. GA-02 — source-unit boundary

One physical source file is exactly one ICP-1 source compilation unit per compilation invocation.

ICP-1 excludes:
- multiple source files participating in one compilation unit;
- imports, modules, packages and dependency graphs;
- cross-file declaration aggregation or symbol resolution;
- cross-unit function references.

The source file's identity and immutable contents/revision are bound to its SourceUnitId and CompilationSnapshotId. This is a first-slice scope restriction, not a long-term module-system decision.

## 4. GA-03 — admitted function category

ICP-1 admits only ordinary free function declarations.

The following are excluded from this profile:
- generic functions and generic parameters;
- methods, receivers and member functions;
- closures, lambdas and captured environments;
- function values, indirect/dynamic calls and overloads;
- async functions, coroutine functions and variadics;
- trait/interface implementations and operator overloads;
- nested function declarations and other callable declaration categories.

These exclusions avoid introducing receiver, capture, substitution, dispatch, task, trait and additional ABI contracts into the first source-to-object slice. They do not remove these features from the full-language roadmap.

## 5. GA-04 — explicit annotation and exact type policy

- Every function parameter must have an explicit source type annotation.
- Every function must have an explicit result type annotation.
- Inference of parameter or result types is excluded from ICP-1.
- Type compatibility uses exact canonical source Type identity as defined by GA-05; no promotion, implicit conversion, cast, reinterpretation or conversion ranking is admitted.
- The only admitted source type in ICP-1 remains exact canonical Int64 under the existing GA-05 decisions.
- This decision does not define the concrete spelling/token grammar for annotations; that remains in the lexical/grammar contract.

## 6. Consistency and non-decisions

- GA-05's D01–D12 accepted/open boundary remains unchanged.
- GA-06…GA-16 remain governed by their separate accepted decisions and explicitly open subcontracts.
- The Windows x86-64 MSVC/COFF target does not define source semantics or select the detailed physical ABI/Smart Passing route.
- Build orchestration, incremental cache behavior and visible intermediate-file policy remain governed by their own specifications.
- Concrete grammar and lexical rules remain Proposed/Open.
- Gate A and Gate B remain Open. This decision does not authorize Lexer/Parser or source-to-object implementation.

## 7. Required conformance coverage

Add syntax-neutral blocked scenarios for:
- successful P1-01 output is a COFF object, not an executable;
- no process entry, startup or runtime artifact is required or implied;
- more than one source file, imports, modules, packages and cross-unit references are rejected;
- only ordinary free functions are admitted;
- generic, method, closure, async, variadic, trait, function-value and nested-function declarations are rejected;
- every parameter and function result requires explicit annotation;
- omitted/inferred parameter/result types are rejected;
- exact canonical Type identity is required and no implicit conversion/cast/reinterpretation is admitted;
- failed frontend or required Gate B proof prevents object emission.

All scenarios remain Blocked pending concrete grammar, Gate B contracts, implementation authorization and executable tests.

## 8. Status effect

GA-01, GA-02, GA-03 and GA-04 are Accepted within ICP-1/P1-01 only. Gate A and Gate B remain Open. Compiler implementation progress remains 1/10 (10%).
