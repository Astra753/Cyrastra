# Cyrastra P1-01 Frontend Readiness Matrix — 2026-12-22

**Status:** Engineering readiness assessment — Draft / Proposed; not normative  
**Scope:** Candidate P1-01 source-to-Windows-x86-64-COFF object slice  
**Branch:** develop  
**Authority:** Gate A canonical decision register GA-01…GA-16; Gate B dependency register; CYR-DOC-0084/0088 v0.2; related specifications as listed below.

## 1. Executive conclusion

**Frontend implementation is not yet ready to begin as a conforming Cyrastra compiler.** The pipeline responsibilities are sufficiently understood to plan the architecture, but core source-language decisions and evidence remain unresolved.

The principal blockers are:
1. Gate A has not approved the source subset.
2. The seven required grammar productions are incomplete or unverified.
3. The exact source scalar type inventory and source-to-IR/Windows x64 ABI mapping are unresolved.
4. Call semantics, declaration ordering/recursion, and return/control-flow guarantees are not closed.
5. The full CYR-DOC-0008 diagnostic authority has not been recovered.
6. Gate B has not approved the minimal IR contract and lowering facts.

This does not prevent non-normative scaffolding or isolated experiments, provided they are clearly labelled as prototypes and do not claim Cyrastra conformance. The recommended implementation start gate is defined in §8.

## 2. Status vocabulary

- **Defined (proposed):** a Draft / Proposed document describes the responsibility, but it is not an accepted normative rule.
- **Partially defined:** some required invariants exist; key choices or authority are missing.
- **Blocked:** implementation would require inventing language semantics, type identity, ABI behavior, or diagnostic policy.
- **Conditional:** applicability depends on the approved type/construct inventory or other Gate A decision.
- **Not implemented:** no compiler stage or executable conformance implementation exists.

A design proposal is not evidence that the corresponding compiler stage exists.

## 3. Stage readiness matrix

| Stage | Required P1-01 responsibility | Current evidence | Missing decisions / blockers | Readiness |
|---|---|---|---|---|
| Source acquisition / decoding | Establish source snapshot, encoding and stable source identity | CYR-DOC-0084 §6 proposes source identity and spans | Encoding, invalid UTF-8/BOM/newline policy and canonical coordinate unit | Partially defined |
| Lexer | Deterministic tokenization, token spans, lexical errors | Historical CYR-DOC-0002 Unverified; archive has only partial summaries | Full token inventory, comments/literals, escapes, identifier rules, keywords, encoding and lexical diagnostics | Blocked |
| Parser | Parse approved one-file function subset into AST; recover without fabricating valid syntax | CYR-DOC-0084 §§4, 14 describe representation/recovery constraints; bounded contract is semantic proposal | Exact seven grammar productions; precedence/ambiguity where relevant; concrete recovery rules | Blocked |
| Declaration collection | Collect eligible function declarations and detect duplicates | GA-07 proposes whole-file collection; bounded contract §17 proposes duplicate rejection and internal IDs | Owner approval; exact declaration syntax; symbol namespace and case/Unicode rules | Partially defined |
| Name / scope resolution | Resolve function and parameter references to stable declaration identities | CYR-DOC-0084 §8 requires stable symbol identity; GA-14 proposes resolved references | Forward-reference policy, parameter scope, lookup/visibility rules, recursion policy and owner approval | Partially defined |
| Call graph validation | If recursion is excluded, reject direct/mutual/long cycles | Bounded contract §17 proposes cycle rejection if forward calls allowed | Whether recursion is excluded; exact call edge semantics; cycle diagnostic policy | Conditional / blocked |
| Type checking | Validate declared parameter/result types, call arity and argument/result compatibility | CYR-DOC-0084 typed representation; Gate A GA-05; CYR-DOC-0094 draft | Exact source type identities/spellings/aliases, equality, widths, signedness, value semantics and source-to-IR mapping | Blocked |
| Control-flow validation | Prove body shape, return completeness, no unsupported fallthrough/divergence | Stage applicability proposal; CYR-DOC-0084 and CYR-DOC-0088 | Return semantics, divergence/non-returning calls, exceptional exits and cleanup behavior | Partially defined |
| Ownership / Place / initialization / Drop | Preserve required Place and lifetime facts where admitted constructs require them | CYR-DOC-0083 draft; Gate B reconciliation | Exact admitted types and constructs; prove whether ownership-bearing values, borrows, moves or Drop are unreachable | Conditional / blocked |
| Smart Passing / ABI classification | Produce validated physical call plan for admitted signatures/calls | CYR-DOC-0074 and CYR-DOC-0095 drafts; Windows x64 ABI family selected | Source type mapping, parameter/return classification, extension/truncation, aggregate and indirect cases; whether explicit PPP is required for scalar calls | Blocked |
| Typed AST / Frontend IR | Carry resolved IDs, types, call targets, source provenance and validated semantic facts | CYR-DOC-0084 v0.2 describes the boundary | Owner approval and alignment with Gate A; exact error/recovery node contract | Partially defined |
| Frontend diagnostics | Stable diagnostic identity, source spans, phase ownership, recovery and cascade policy | CYR-DOC-0084 §§6, 14, 15; new P1-01 diagnostics proposal | Full CYR-DOC-0008 missing; codes, severity, coordinates, rendering, precedence and recovery policy | Blocked |
| Cyrastra IR lowering | Lower validated frontend facts without semantic invention | CYR-DOC-0088 v0.2; Gate B proposals | Gate A and Gate B closure; type, effects, Place/ownership and ABI facts | Blocked |
| IR verifier | Verify structure, SSA, types, calls, returns and semantic facts | CYR-DOC-0089/0091/0094/0095 drafts; Gate B proposals | Approved profile and executable verifier contract/tests | Blocked; not implemented |
| LLVM lowering / verification | Lower verified Cyrastra IR to LLVM IR and validate target contract | Architecture proposals and hand-authored LLVM fixtures | Cyrastra IR operations/types, semantic preservation and LLVM mapping | Blocked; not implemented |
| COFF object emission | Emit Windows x86-64 COFF object | CI exercises hand-authored LLVM IR → COFF fixtures | Compiler-driven input path and source-to-object integration | Backend mechanics tested only; compiler stage not implemented |

## 4. Cross-stage hard blockers

### 4.1 Gate A source contract

Gate A remains Open. The seven required grammar productions remain incomplete:
1. ordinary function declaration header;
2. parameter list and parameter declarations;
3. result type annotation placement;
4. function body and statement grammar;
5. return statement/expression;
6. direct-call expression and argument list;
7. visibility and declaration ordering.

The bounded source contract and syntax evidence review are proposals only. The partial generic example in the archive does not establish a complete non-generic grammar or call production.

### 4.2 Type identity and ABI

GA-05 remains the principal blocker. A source type cannot be selected by convenience from LLVM's available integer types. The owner-approved source type inventory must define canonical identity, spelling, aliases, width, signedness, value semantics, argument/return rules, and mapping to the target ABI.

The accepted Windows x86-64 target profile does not itself settle these source-level decisions.

### 4.3 Calls, effects and control flow

A one-block IR shape does not prove that calls always return normally. The source contract must settle divergence, exceptional exits, panic, cleanup and any other non-local behavior. If recursion is excluded while forward references are allowed, the frontend needs a defined cycle-rejection rule.

### 4.4 Diagnostics

CYR-DOC-0084 provides partial provenance and recovery invariants. The full CYR-DOC-0008 source was not recovered; the archive's registry and summaries are not substitutes. The P1-01 diagnostics proposal must remain non-normative until the original is recovered or a new versioned authority is owner-approved.

### 4.5 Gate B

Gate B remains Open. Structural IR proposals do not define approved source types, concrete opcodes, serialized schema, effect semantics, physical ABI layout or executable verifier behavior. Gate B cannot freeze source-to-IR mapping before Gate A is closed.

## 5. What can be prepared safely before closure

The following work can proceed as clearly non-conforming engineering scaffolding:
- repository/build/test harness structure for frontend components;
- source-buffer and span experiments that keep coordinate units configurable;
- prototype lexer/parser experiments using explicitly labelled provisional grammar fixtures;
- diagnostic data structures with provisional fields and no frozen public codes;
- IR verifier test harness with synthetic test IR, without declaring the IR schema final;
- integration harness for feeding generated LLVM IR into the existing COFF checks.

Such work must not:
- accept provisional syntax as normative Cyrastra;
- publish stable diagnostic codes or ABI behavior;
- emit a "successful Cyrastra object" from guessed source semantics;
- treat hand-authored LLVM fixtures as compiler conformance.

## 6. Implementation entry criteria by stage

| Stage | Minimum entry criteria |
|---|---|
| Lexer | Approved encoding and identifier/token rules; source span policy; lexical error requirements |
| Parser | Approved concrete grammar for all seven productions; recovery boundaries and malformed-input behavior |
| Declaration / resolution | Approved symbol scopes, duplicate rules, forward-reference and recursion policy |
| Type checking | Approved source type registry, type equality and call/return compatibility rules |
| Control flow | Approved return, divergence, exception/panic and cleanup semantics for the subset |
| Ownership / Place | Either approved proof that relevant features are unreachable, or an explicit required analysis contract |
| Smart Passing | Approved logical signatures, type layouts and target ABI classification rules |
| Diagnostics | Recovered/approved diagnostic authority, code/severity policy, coordinate and recovery contract |
| Typed AST / Frontend IR | Gate A decisions closed and CYR-DOC-0084 reconciled with source/type authorities |
| IR lowering | Gate A and relevant Gate B decisions closed; validated frontend facts and preservation rules defined |
| IR verifier | Approved structural/type/semantic/target verifier obligations and negative test catalogue |
| LLVM lowering | Approved Cyrastra IR operation/type mapping and semantic preservation tests |
| COFF integration | Compiler-produced LLVM IR reaches the existing object harness; source-to-object CI verifies artifacts and diagnostics |

## 7. Evidence required to claim readiness

A stage is not ready merely because a document exists. Readiness requires:
- an approved specification or explicit owner decision for its inputs and outputs;
- deterministic positive and negative conformance fixtures;
- tests for source provenance and diagnostic spans where applicable;
- tests proving invalid upstream facts cannot be consumed as valid downstream facts;
- no reliance on guessed syntax, types, ABI rules or error policy;
- CI evidence on the actual compiler implementation, not only manually authored fixtures.

## 8. Recommended implementation start gate

Recommend a two-part gate:

**Gate A — Source Frontend Contract**
- all GA-01…GA-16 decisions either approved or explicitly marked out of scope with rationale;
- seven grammar productions approved;
- exact source type subset and source-level call/return/control-flow semantics approved;
- declaration ordering, visibility, parameter scope and recursion policy approved;
- diagnostics authority recovered or replaced by a newly approved versioned specification.

**Gate B — Frontend-to-IR Contract**
- minimal module/function/block/SSA structure approved;
- logical type and signature identity approved;
- direct-call and return operation semantics approved;
- effect/divergence and cleanup obligations resolved;
- Place/ownership applicability proven or required analysis specified;
- target ABI and Smart Passing boundary approved;
- verifier obligations and negative conformance tests approved.

Only after both gates close should the team start the first conforming parser → semantic frontend → Cyrastra IR implementation. Earlier scaffolding may proceed only as non-normative prototype work.

## 9. Current implementation status

- Lexer: not implemented.
- Parser: not implemented.
- Name/scope resolution: not implemented.
- Type checker: not implemented.
- Control-flow frontend validation: not implemented.
- Ownership/Place analysis: not implemented for this source subset.
- Generic AST/source/session infrastructure: implemented and Stage 0 CI-verified; language-specific typed AST / Frontend IR: not implemented.
- Cyrastra IR builder/verifier: not implemented.
- Cyrastra IR → LLVM lowering: not implemented.
- End-to-end source → COFF: not implemented.
- Windows COFF smoke tests: hand-authored LLVM IR → COFF only; the tested backend mechanics do not establish Cyrastra compiler functionality.
- E2 infrastructure: SourceManager, manager-qualified SourceId, immutable SourceFile storage, SourceSpan validation at FrontendInvocation boundary, session-owned diagnostics, per-invocation AstContext/NameTable, generic AST identity/child-edge/traversal/verifier substrate, and unit/integration tests are implemented. Stage 0 CI #102 passed. These are scaffolding contracts, not a conforming language frontend.

## 10. Status

This matrix is an engineering readiness assessment, not an approval. Gate A and Gate B remain Open. No source grammar, scalar type, diagnostic code system, parser behavior or frontend implementation contract is promoted to Accepted by this document.


## 11. GA-05 focused type/ABI readiness update — 2026-12-22

The detailed investigation is recorded in `Cyrastra_GA05_Source_Scalar_Type_and_Windows_ABI_Investigation_2026-12-22.md`. A repository-level review of CYR-DOC-0094/0095/0074 v0.2 confirms that these receiver specifications deliberately separate source type meaning, IR type identity, layout, target ABI classification and Smart Passing validation. Their original v0.1 documents are marked Lost — Owner Declared; v0.2 are new editions, not reconstructions.

**GA-05 remains blocked.** `Int64` is the strongest candidate for owner review, not an accepted type. TYPE-003/005/006, ABI-001/002/003/004/005/007/008/010/015/016 and SP-008/010/013/014/020/021 remain relevant open dependencies. The accepted Windows x64 ABI family and existing hand-authored LLVM i64 COFF fixtures do not establish a Cyrastra source-type mapping or compiler-owned ABI classifier.


## 12. Repository / pre-Gate engineering scaffolding audit — 2026-12-22

See `Cyrastra_P1_01_PreGate_Engineering_Scaffolding_Readiness_Audit_2026-12-22.md`. The initial repository-root inspection recorded here was superseded by subsequent E0/E2 implementation work. The repository now has `src/`, `include/`, a root CMake build, a compiler driver, unit tests and frontend/session integration tests. Stage 0 CI #102 builds the C++20 bootstrap project, runs CTest and smoke-tests the driver. This does not change Gate A/B readiness or establish source-language compilation.

This refines §5's safe-preparation list:
- after host implementation language/build generator selection: repository build/test skeleton and CI;
- semantics-neutral prototypes: immutable raw source-byte buffer with opaque identity/revision, in-process session IDs, provisional diagnostic transport, fixture metadata/reporting;
- disposable experiments only: lexer/parser fixtures, coordinate-unit experiments, synthetic IR/VLU, LLVM integration harness;
- blocked as conforming implementation: decoder/public SourceSpan, lexer/parser, resolver/type checker, effect/ownership analysis, trusted VLU, IR builder/verifier, ABI classifier/Smart Passing and source-to-COFF.

The checked-in project material does not settle host implementation language, build generator, production LLVM integration mode, or test framework. These are E0 engineering choices, separate from Gate A/B. The audit defines E0–E4 and an E1 Definition of Done. Gate A/B remain Open; no implementation status is upgraded.


## 13. E2 infrastructure implementation update — 2026-12-22

The generic source/session/AST infrastructure described as safe pre-Gate scaffolding in earlier sections is now implemented on `develop` and verified by Stage 0 CI #102. In particular, SourceId is manager-qualified; SourceManager rejects foreign IDs; CompilationSession owns multiple stable FrontendInvocation objects; each invocation owns an AstContext and NameTable; and node-header creation validates source membership and byte-range containment. Integration tests cover multiple source files and invocations, cross-session isolation, diagnostics sharing/clearing, and invocation address stability.

This update changes only the implementation-evidence column for engineering scaffolding. It does not close Gate A or Gate B and does not change the blocked status of a conforming lexer, parser, resolver, type checker, control-flow frontend, ownership analysis, Cyrastra IR builder/verifier, LLVM lowering, or source-to-COFF pipeline. Stage 0 CI #102 is infrastructure verification, not a Cyrastra source conformance result. See [Stage 0 CI #102](https://github.com/Astra753/Cyrastra/actions/runs/51031510832) and the updated AST/source ownership audit.

## 14. Seven-production grammar closure audit update — 2026-12-22

The [Gate A Seven Grammar Productions Closure Audit](Cyrastra_Gate_A_Seven_Grammar_Productions_Closure_Audit_2026-12-22.md) refines the Parser row and Gate A blocker:

- Five required areas have partial evidence only (function header, parameter list, result annotation, body/statement and return).
- Direct-call grammar and visibility/declaration ordering remain unresolved.
- No complete concrete production exists; the bounded contract's abstract grammar is syntax-neutral and not parseable.
- Lexer readiness additionally requires the minimum token/trivia/identifier/keyword/encoding contract, not just the seven parser categories.

The parser stage remains Blocked. This does not change owner decisions, GA-05 or Gate A/B status and does not authorize implementation.
