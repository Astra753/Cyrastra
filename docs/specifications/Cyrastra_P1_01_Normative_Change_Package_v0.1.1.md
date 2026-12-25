# Cyrastra P1-01 — Normative Change Package for Owner Review

**Document ID:** CYR-P1-01-NORMATIVE-CHANGE-PACKAGE  
**Version:** 0.1.1  
**Date:** 2026-12-25  
**Status:** Draft / Proposed — non-normative owner-review package; no new decisions approved  
**Target authority:** CYR-SPEC-P1-01  
**Target revision:** Candidate v0.2.0, not yet authorized for publication  
**Branch:** `develop`  
**Authority:** Canonical Gate A register; CYR-SPEC-P1-01 v0.1.0; accepted AUTH-01 Path B and ICP-1 Option A direction.

## 1. Purpose and release boundary

This package prepares clause-level changes for the next revision of CYR-SPEC-P1-01. It is not itself a language specification and does not create normative rules.

**Do not publish CYR-SPEC-P1-01 v0.2.0 as an approved normative revision from this package alone.** The current owner register has only two relevant accepted dispositions: AUTH-01 Path B and the high-level ICP-1 Option A direction. Detailed GA-05 remains Open/blocking; GA-01…GA-04 and GA-06…GA-16 remain Proposed or Open as recorded in the canonical register.

The next specification revision may be prepared as a Draft only after owner dispositions are recorded. Each semantic clause must carry its own status until explicitly accepted. Implementation convenience, candidate grammar text, fixture descriptions, and Gate B proposals cannot promote a clause.

## 2. Source-of-truth and precedence

1. The canonical Gate A register records owner status for GA-01…GA-16.
2. CYR-SPEC-P1-01 is the intended source-language authority, but its semantic clauses are not individually approved yet.
3. Owner Resolution Batches 1–4 are supporting decision packets, not decision registers.
4. The grammar candidate is review material, not grammar authority.
5. Gate B specifications own logical IR, type, CFG/effect, Place/ownership, ABI and Smart Passing contracts in their respective domains.
6. Conformance Fixture Matrix v0.1.9 records 133 proposed scenarios; all 133 are Blocked. It is not evidence that any source behavior is implemented or passing.
7. Historical CYR-DOC-0001/0002/0003/0025/0026/0072 remain Unverified. Path B creates a new authority; it does not reconstruct historical originals.

## 3. Clause-level change map for the future specification

| Target clause | Intended content | Decision authority | Current status | Required closure evidence |
|---|---|---|---|---|
| §1 Authority and status | Path B provenance, status vocabulary, precedence, historical-source boundary | AUTH-01 | Accepted for authority path; wording maintenance only | Preserve explicit non-recovery and clause-level status rules |
| §2 P1-01 objective/scope | Object-only milestone, source-unit scope, function category, annotation policy and exclusions | GA-01…GA-04 | Proposed | Owner dispositions; exact target/artifact boundary; positive and negative scope fixtures |
| §3 Grammar and lexical rules | Complete productions, tokenization, identifiers, comments, whitespace, coordinates, malformed input | GA-02…GA-04, GA-06…GA-16 | Open / Proposed | Complete approved grammar and lexical contract; grammar consistency audit; lexical and parser fixtures |
| §4 Source type profile | Canonical type identity, domain, aliases, legal positions, transfer and conversion semantics | GA-05 D01–D12 | Direction Accepted; detailed contract Open/blocking | All D01–D12 dispositions, source Type authority, proof contracts, Gate B mapping and executable conformance |
| §5 Functions, declarations and calls | Function category, namespaces, declaration collection, binding, call arguments, order, recursion, returns, effects, visibility | GA-03, GA-06…GA-15 | Proposed/Open | Coupled owner decisions; binding/call graph/effect/normal-return proofs; Gate B logical call contract |
| §6 Diagnostics and rejection | Stable diagnostic identity, provenance, coordinates, deterministic order, recovery barriers and object-output gating | GA-16 | Proposed | Diagnostic authority, exact coordinate policy, stable codes/severity and deterministic fixtures |
| §7 Gate A closure | Required accepted/rejected/deferred decisions and source conformance evidence | GA-01…GA-16 | Open | All decisions resolved or bounded-deferred with owner approval; approved grammar and executable fixtures |
| §8 Gate B dependency | Logical IR, type mapping, CFG/effects, verifier, Place/Cleanup, ABI and Smart Passing boundaries | Gate B owner specifications | Open | Owning Gate B clauses and verifiers closed consistently against the approved source profile |
| §9 Implementation authorization | Conditions for conforming Lexer/Parser and source-to-IR implementation | Gate A and Gate B | Prohibited pending closure | Explicit closure record and implementation authorization |

## 4. Decision-by-decision candidate clause register

The following are candidate clause intents. The status column is controlling. Text under “candidate formulation” is not normative unless the owner approves the corresponding decision and it is incorporated into a later specification revision.

| ID | Candidate formulation / required clause | Current status | Required owner choice or proof |
|---|---|---|---|
| GA-01 | P1-01 emits a Windows x86-64 COFF object only; process entry, executable linking and runtime startup are outside this milestone. | Proposed | Confirm object-only boundary and artifact contract. |
| GA-02 | One source file forms the P1-01 source unit; imports, modules, packages and cross-file resolution are excluded. | Proposed | Confirm source-unit identity and no cross-file lookup. |
| GA-03 | Only ordinary, non-generic free functions are admitted. Methods, closures, async, variadics, traits and generic parameters are excluded. | Proposed | Confirm exact function declaration category and exclusions. |
| GA-04 | Every admitted parameter and result has an explicit source type annotation; inference and implicit conversions are excluded. | Proposed | Confirm annotation positions and conversion/cast policy. |
| GA-05 / D01 | One canonical spelling and profile-scoped source Type identity; candidate spelling is `Int64`. | Open / blocking | Select exact spelling, identity scope, equality and version compatibility. |
| GA-05 / D02 | Candidate source domain is signed fixed-width 64-bit: `−2^63 … 2^63−1`. | Open / blocking | Approve exact mathematical value domain independently of host/backend representation. |
| GA-05 / D03 | Source values have representation-independent mathematical semantics; physical representation is private. | Proposed candidate | Approve value semantics and lowering-preservation relation; do not infer two's-complement/bitwise rules. |
| GA-05 / D04 | P1-01 alias set is empty; unlisted spellings are rejected. | Open | Approve empty alias table and scope; do not decide full-language aliases implicitly. |
| GA-05 / D05 | Type positions are limited to ordinary function parameters/results; expression forms are a closed allowlist. | Open / blocking | Approve exact source grammar, AST forms and exclusion inventory. |
| GA-05 / D06 | Parameter binding is immutable and logically by-value, with no source-observable address/storage identity. | Accepted direction; exact wording/proof open | Define assignment, rebinding, address-taking, address comparison and borrow exclusions; prove them. |
| GA-05 / D07 | Eligible arguments transfer logically by value; no source-level borrow, retention or escape. | Accepted direction; call applicability open | Resolve GA-06/07/08 and prove exact ordered argument mapping and no-borrow/no-escape behavior. |
| GA-05 / D08 | Results transfer logically by value without source-visible alias/borrow/retention. | Accepted direction; implementation boundary open | Define logical result provenance; ordinary physical result extraction/placement belongs to ABI lowering, not SP-031. |
| GA-05 / D09 | The exact admitted type/operation inventory has no ownership-bearing payload, user Drop or source ownership cleanup. | Accepted direction; proof open | Independent, compiler-owned, snapshot-bound proof; PlaceNonApplicability and CleanupNonApplicability remain distinct. |
| GA-05 / D10 | Type compatibility is exact canonical source Type identity; no promotion, implicit conversion, cast or reinterpretation. | Open | Approve equality predicate and negative cases. |
| GA-05 / D11 | Source Type ID, logical IR Type ID, LLVM carrier and ABI class are distinct identity domains with explicit mappings. | Architectural separation accepted; schema open | Specify mapping provenance, verifier checks and invalidation in Gate B owners. |
| GA-05 / D12 | Source type semantics remain target-independent; ABI owns physical classification; Smart Passing remains a separate decision. | Architectural separation accepted; concrete path open | Decide PPP vs approved ABI-only vs no-call route; no implicit fallback. |
| GA-06 | Calls are direct and statically resolved within the approved source unit, with exact arity/type. | Proposed | Choose parameter-reference-only Bundle A or nested-call Bundle B; define evaluation order and empty-list rule. |
| GA-07 | Whole-unit declaration collection may permit forward references. | Open | Choose declaration visibility/order, duplicate policy and binding identity prerequisites. |
| GA-08 | Candidate strict profile rejects every cycle in the complete resolved call graph. | Proposed | Decide recursion policy; if excluded, require complete graph and cycle evidence. |
| GA-09 | Candidate strict profile has exactly one return; operand is an admitted parameter reference or direct-call result; no fallthrough. | Proposed | Approve return grammar, typing, result provenance and fallthrough behavior. |
| GA-10 | Unit/Void/Never results are excluded from P1-01. | Proposed | Approve exact result-type exclusion. |
| GA-11 | Local declarations and local storage are excluded. | Proposed | Approve local-form rejection and Place implications. |
| GA-12 | Literals, operators, casts, conversions and expressions beyond the selected call/parameter forms are excluded. | Proposed | Approve closed expression allowlist and evaluation semantics. |
| GA-13 | Candidate strict route admits straight-line return bodies and requires a compiler-owned normal-return proof for all calls; otherwise selected effects/exits must be represented. | Proposed | Choose Route 13-A proof or Route 13-B explicit effects/exits; no-Drop and acyclicity are insufficient. |
| GA-14 | Every reference resolves to one context-valid declaration identity; candidate policy uses separate function and per-function parameter namespaces. | Proposed | Decide namespace/collision policy, SymbolId scope/equality, snapshot ownership and stale/foreign behavior. |
| GA-15 | Candidate P1-01 functions have internal-only source visibility/linkage. | Proposed | Approve source linkage separately from LLVM linkage and COFF symbol representation. |
| GA-16 | Diagnostics have stable machine identity, producer/phase and snapshot provenance, valid source spans, deterministic order and safe phase/output gating. | Proposed | Reconcile diagnostic authority; decide codes/severity, coordinates, grouping, recovery and emission policy. |

## 5. Coupled owner decisions — choices that cannot be silently mixed

### 5.1 GA-06/07/08/09/13 call and return bundle

**Bundle A — narrow acyclic normal-return profile (candidate):**
- collect all eligible declarations before body binding;
- permit same-unit forward calls;
- resolve every call to a stable function identity;
- reject every cycle in the complete resolved call graph;
- allow only parameter-reference arguments;
- require at least one parameter and a non-empty exact argument list;
- exactly one return, whose operand is a parameter reference or one direct-call result;
- no other statements or control-flow/effect constructs;
- establish a snapshot-bound NormalReturnProof from complete profile, call graph, type, Place and cleanup evidence.

The non-empty parameter/argument restriction is a separate owner choice. It must not be inferred from optional EBNF brackets or implemented as a parser convenience.

**Bundle B — nested direct-call arguments (alternative):**
- each nested call adds a call edge, result provenance and effect dependency;
- argument evaluation and sequencing must be explicit (left-to-right is a candidate);
- the IR must preserve ordered nested evaluation;
- the Bundle A one-call-per-function structural proof no longer applies.

**Bundle C — recursion or broader control flow (alternative):**
- requires a broader runtime/CFG/effect contract;
- cannot claim every call normally returns;
- recursive calls must not be rejected as cycles if recursion is admitted.

### 5.2 GA-13 architectural route

- **Route 13-A:** strict source profile plus compiler-owned proof of normal return; fail closed on unknown, missing, stale or incomplete evidence.
- **Route 13-B:** explicitly represent admitted divergence, exceptional exits, unwind, cancellation and cleanup in source semantics, IR/CFG and downstream lowering.
- A hybrid is possible only with a precisely bounded effect set and proof/representation boundary.

### 5.3 GA-14 identity and GA-16 diagnostics

The namespace candidate does not define identifier encoding, Unicode normalization, malformed UTF-8 behavior or coordinate units. Snapshot-local SymbolId is not globally persistent identity. Its owner/context, equality, invalidation and stale/foreign rejection must be explicit.

GA-16 coordinate candidates include UTF-8 byte ranges, Unicode scalar coordinates, UTF-16 coordinates and dual representation. Canonical UTF-8 byte ranges plus explicit snapshot-bound display/editor conversion is a recommendation only. Diagnostic codes, severity, ordering and recovery remain unselected.

## 6. Gate B traceability and authority boundaries

| Gate B layer | Source decisions consumed | Owning contracts / required boundary |
|---|---|---|
| B1 — logical IR | GA-05, GA-06, GA-09, GA-14 | CYR-DOC-0089 owns logical IR identity/structure; source-to-IR lowering preserves source identity and provenance. |
| B2 — logical types/signatures | GA-04, GA-05, GA-06, GA-09 | CYR-DOC-0094 owns logical IR Type semantics; source Type identity remains distinct; CYR-DOC-0095 owns logical function signature contract. |
| B3 — calls/effects | GA-06, GA-07, GA-08, GA-13 | Call identity, call effects and normal return are separate facts; IR call target does not prove normal return. |
| B4 — CFG/termination | GA-09, GA-13 | CYR-DOC-0091 owns IR CFG; source CFG/effects require source-semantic producers and explicit exit classification. |
| B5 — Place/ownership/cleanup | GA-05 D05–D09, GA-11/12/13 | CYR-DOC-0083 owns Place/ownership facts; PlaceNonApplicability and CleanupNonApplicability are separate proofs. Producer authority for PlaceNonApplicability remains unresolved. |
| B6 — physical ABI | GA-01, GA-05 D11/D12, GA-06/09/15 | CYR-DOC-0095 owns target-specific ABI classification and physical argument/result lowering; ABI classification is mandatory for physical call emission. |
| B7 — Smart Passing | GA-05 D12 and transfer boundaries | CYR-DOC-0074 defines Smart Passing; PPP-vs-ABI-only remains unresolved; SP-031 is not ordinary ABI call-result extraction. |
| B8 — verifier/conformance | All admitted Gate A decisions | Layered source, IR, CFG, Place, ABI and independent validators; fail closed on invalid or stale evidence. |

The source-language specification must not define LLVM carrier choices, register/stack placement, ABI classes, or Smart Passing optimization plans. Those belong to their Gate B owners.

## 7. Conformance fixture mapping

The current matrix v0.1.9 contains **133 unique scenarios; all 133 are Blocked**. The following mapping is traceability, not a claim that the fixtures are executable or that the decisions are closed.

| Gate A family | Existing fixture coverage |
|---|---|
| GA-01…GA-04 | P1-LEX-001…009; P1-PAR-001…006; source/object scope still needs explicit artifact-boundary evidence |
| GA-05 | P1-SEM-017…020, 023…025; P1-IR-014, 017, 018; P1-PLC-001…012; P1-ABI-001…010 |
| GA-06 | P1-SEM-011…014; P1-CALL-001/002; P1-IR-007…009, 019; P1-CFG-004…007, 014…016 |
| GA-07 | P1-SEM-006/007/026/027/028; declaration collection and snapshot identity |
| GA-08 | P1-SEM-008/009; P1-CALL-003; P1-VER-016 |
| GA-09 | P1-SEM-015/016; P1-IR-020; P1-CFG-014/015 |
| GA-10 | P1-SEM-017 |
| GA-11/12 | P1-PAR-006 and expression/type rejection cases in P1-SEM-017/018/025 |
| GA-13 | P1-CFG-004…010, 014…016; P1-PLC-006/008/012; P1-VER-015/016 |
| GA-14 | P1-SEM-001…006, 021, 027…029; P1-LEX-003/004/008/009 |
| GA-15 | P1-SEM-030 covers public/exported/external source visibility/linkage requests; remains Blocked until GA-15 is approved. |
| GA-16 | P1-LEX-009; P1-VER-017…020 |

The existing fixture inventory should be extended only when an approved clause has a missing observable conformance case. Do not duplicate scenarios merely to make every decision ID appear in a fixture label. Preserve all existing IDs.

## 8. Required owner decisions before a real CYR-SPEC-P1-01 v0.2.0

1. Record GA-01…GA-04 owner dispositions.
2. Resolve GA-05 D01–D12 as one coherent source-type and transfer contract, including independent proof authorities.
3. Select GA-06 argument/evaluation model and empty-list policy.
4. Resolve GA-07 declaration collection, visibility and binding order.
5. Resolve GA-08 recursion policy.
6. Resolve GA-09 return/fallthrough and result provenance.
7. Resolve GA-10/11/12 exact exclusions.
8. Select GA-13 strict proof route or explicit effect/exit representation.
9. Resolve GA-14 namespace, lexical equality and SymbolId lifecycle.
10. Resolve GA-15 source linkage.
11. Resolve GA-16 diagnostic authority, coordinate model, stable identity, ordering, recovery and output gating.
12. Reconcile all accepted decisions with Gate B owning specifications and independent validators.
13. Approve complete grammar and lexical rules; then close Gate A with positive/negative fixtures.
14. Close Gate B before claiming a conforming source-to-object compiler path.

## 9. Prohibited inferences

- Do not infer language semantics from LLVM IR, COFF output, Microsoft ABI documentation or the host compiler.
- Do not infer source Type equality from equal LLVM carriers, layout or ABI class.
- Do not infer no Place/ownership/Drop from scalar size or type label.
- Do not infer CleanupNonApplicability from PlaceNonApplicability.
- Do not infer normal return from one syntactic return, acyclic call graph or no-Drop evidence alone.
- Do not infer a complete call graph while binding or source analysis is incomplete.
- Do not infer source linkage from LLVM linkage defaults.
- Do not infer diagnostic coordinates from Stage 0 byte offsets without an approved source-coordinate policy.
- Do not treat Blocked fixtures or infrastructure CI as source-language conformance.
- Do not begin conforming Lexer/Parser or source-to-IR implementation before Gate A and applicable Gate B closure.

## 10. Changelog

- **0.1.1 — 2026-12-25:** Reconciled fixture traceability to Conformance Fixture Matrix v0.1.9. Added P1-SEM-030 for GA-15 source-level visibility/linkage and updated the total to 133 blocked scenarios. The source-linkage contract remains Proposed; no owner decision or implementation authorization added.
- **0.1.0 — 2026-12-25:** Initial clause-level normative change package for owner review. Maps the existing P1-01 authority clauses to GA-01…GA-16, records candidate wording and status without approving new rules, integrates Gate B ownership boundaries and maps the 132 blocked conformance scenarios. Does not create CYR-SPEC-P1-01 v0.2.0 and does not authorize implementation.
