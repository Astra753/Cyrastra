# Cyrastra — AST, NameTable & Arena Infrastructure Audit — 2026-12-23

**Status:** Non-normative Stage 0 implementation audit. No source-language AST schema, grammar, name-equivalence rule, owner decision, gate closure or frontend implementation authorization.
**Branch:** develop

## 1. Scope and evidence

Reviewed:
- `AstContext`, `AstNodeHeader`, `AstNodeId`;
- `NameTable`, `NameId`;
- `Arena`;
- unit tests for AST, names, arena and strong IDs;
- CMake registration and Stage 0 workflow #126.

This is an audit of generic infrastructure, not a language-specific AST or resolver design.

## 2. Findings

### AST-01 — Context-qualified node identity and reset epochs are robust

AstNodeId combines a process-unique context identity with a context-local 32-bit index. Context identity allocation is atomic and refuses wraparound. Contexts are non-copyable and non-movable. Reset allocates a new identity before releasing old arena storage, so old IDs do not resolve to nodes in the new epoch.

**Disposition:** No defect found. Keep the distinction between syntactic validity of an ID and proof that a particular context owns it. Public `from_parts` construction means consumers must use `owns/get`, not trust `is_valid` alone.

### AST-02 — Arena pointer lifetime is explicit; only trivial destruction is supported

Arena is a monotonic resource, accepts over-aligned allocations, and invalidates pointers on reset/destruction. `create<T>` statically requires trivially destructible T. If construction throws, the consumed monotonic allocation is not reclaimed until reset/destruction; the arena remains usable.

**Disposition:** This is a deliberate current contract, not a general-purpose object store. Language AST node types requiring destructors, owned strings or RAII resources cannot simply be placed in this arena. Before introducing such nodes, choose explicit destructor registration, separate owned storage, or a trivially destructible representation. Do not silently relax the restriction.

### AST-03 — Generic graph substrate does not enforce AST tree/schema invariants

AstContext stores ordered child edges and verifies context ownership, node headers and acyclicity. It intentionally allows shared children and therefore represents a DAG/general graph rather than enforcing a strict tree. It does not define node kinds, child roles, cardinality, parent uniqueness, source-span containment, semantic invariants or typed child access.

**Disposition:** Correct for a generic substrate. A future language-specific AST layer must define and verify its own schema. Do not tighten the generic graph to tree-only without an approved AST ownership model; some representations may intentionally share immutable nodes.

### AST-04 — Traversal is iterative and guarded against API mutation

Preorder traversal uses an explicit stack, preserves child order, visits shared nodes once, and detects cycles. A guard prevents mutation through AstContext APIs while callbacks execute; nested read-only traversals are supported and exceptions release the guard through RAII. A 4,096-node deep-chain test exercises stack-safe traversal and verification.

**Disposition:** No correctness defect found in the tested behavior. The guard is not a synchronization primitive: AstContext remains single-thread-confined, and unsynchronized concurrent access is not supported.

### AST-05 — Verification is structural, not semantic or source-provenance validation

The verifier checks registered headers, context/local ID agreement, valid child references and cycles, including disconnected components. It does not prove that spans belong to a particular SourceManager, that child spans fit parent spans, or that edges satisfy a language grammar. Session-level creation currently supplies the source provenance check; generic AstContext only checks span well-formedness.

**Disposition:** Preserve the boundary. Future typed-AST verification and source-provenance checks belong to explicit frontend contracts, not assumptions attached to this generic verifier.

### NAME-01 — NameTable has stable storage and table-qualified IDs

NameId combines a table identity and local index. Table identities are process-unique 32-bit values and allocation fails on exhaustion rather than wrapping. Spellings are owned in a deque, so returned string_views remain stable while more names are interned. IDs from another table are rejected.

**Disposition:** No defect found in current ownership/stability behavior. A future cross-module symbol system must not treat a NameId as a globally meaningful symbol identity; it is only an interned spelling within one table.

### NAME-02 — Equality is exact byte equality, not language identifier equivalence

NameTable interns exact byte sequences. It performs no Unicode normalization, case folding, decoding or validation; tests cover UTF-8 byte preservation and embedded NUL bytes.

**Disposition:** This is a low-level interning policy, not an accepted Cyrastra identifier rule. Lexer/grammar authority must decide encoding validity, normalization, case sensitivity, escaped identifiers and whether distinct spellings can denote the same source name. Do not add normalization to NameTable by guesswork.

### NAME-03 — Empty spelling is accepted but indistinguishable from lookup failure through spelling()

intern("") can produce a valid NameId, while spelling() returns an empty string_view both for that ID and for invalid/foreign/unknown IDs.

**Disposition:** Record as an API ambiguity, not a language bug. The lexer may never produce an empty identifier, but that is not yet a basis for a normative rule. Before public use, either reject empty spellings at an appropriate validated boundary or expose a lookup result that distinguishes “known empty spelling” from “unknown ID”. The decision must align with the source identifier contract.

### NAME-04 — Intern lookup constructs a temporary std::string

The current unordered_map lookup materializes a temporary std::string for each lookup, including repeated spellings. This is straightforward and correct but may allocate on the hot path.

**Disposition:** Performance optimization candidate only. Consider transparent heterogeneous lookup with transparent hash/equality after measuring representative lexer/name workloads. Do not optimize speculatively or claim a performance defect without benchmarks.

### NAME-05 — NameTable mutation has no concurrency contract

The identity allocator is atomic, but the per-table deque and unordered_map are not synchronized.

**Disposition:** Treat each NameTable as single-thread-confined. Atomic table identity allocation does not imply thread-safe interning.

## 3. Test coverage

Current tests cover:
- unique/context-qualified AST IDs and reset epochs;
- malformed spans and cross-context ID rejection;
- ordered child edges, foreign-child rejection, direct/indirect cycles;
- shared children, preorder order and one-visit behavior;
- mutation rejection during traversal and nested read-only traversal;
- deep acyclic graph traversal/verification (4,096 nodes);
- visitor exception cleanup;
- exact spelling interning, case-distinct names, UTF-8 bytes and embedded NUL;
- stable string views across table growth and repeated interning;
- foreign/unknown NameId rejection;
- Arena alignment, raw allocation, reset/reuse and constructor failure behavior.

Not covered or not yet specified:
- allocator exhaustion paths (not practically exercised);
- empty-name API distinction;
- large-scale memory/throughput benchmarks;
- Unicode normalization/identifier equivalence (language authority);
- multi-table/module sharing and symbol identity;
- concurrent mutation;
- typed AST node invariants, parent/child schema and source-span containment;
- destructor-bearing AST node storage.

## 4. CI evidence

Stage 0 workflow #126 completed successfully on code commit `f21add741828deef1c14c6a1cf5cf63fdcfa3b0b`. MSVC x64 / C++20 build, unit-test target, CTest, CLI smoke and LLVM C++ link smoke all passed. CTest reported **58/58 tests passed**. This includes the corrected CLI newline behavior and the AST/NameTable tests. Subsequent commits for this audit are documentation-only and do not change the tested code.

## 5. Implementation boundary and next sequence

1. Preserve generic AstContext, qualified IDs and the current Arena trivial-destruction contract.
2. Do not build typed AST nodes until AUTH-01 and the relevant Gate A source grammar/type/name rules are approved.
3. Define typed AST node kinds, child roles/cardinality, source provenance and semantic invariants in the owning AST specification.
4. Resolve identifier encoding/equivalence and empty-identifier behavior in source authority; keep NameTable a byte interner unless the approved contract explicitly changes it.
5. Keep NameId distinct from SymbolId and module/declaration identity.
6. Benchmark interning before changing its lookup representation.
7. Define concurrency only as part of an approved parallel frontend design.

## 6. Status

- Generic AST graph substrate: implemented and covered by Stage 0 tests.
- Typed Cyrastra AST schema: not implemented; blocked by source authority/gates.
- Name interning: implemented; language identifier equivalence remains unapproved.
- Arena: implemented for trivially destructible objects only.
- Performance benchmark for NameTable: absent.
- Concurrent mutation: unsupported by an established contract.
- Gate A / Gate B: remain Open.
- Compiler milestone progress: remains 1/10 (10%).

## 7. Changelog

- **2026-12-23:** Completed AST/NameTable/Arena audit; recorded AST-01…AST-05 and NAME-01…NAME-05. Confirmed Stage 0 workflow #126 passed 58/58 CTest tests. No code change or language authority decision was made.
