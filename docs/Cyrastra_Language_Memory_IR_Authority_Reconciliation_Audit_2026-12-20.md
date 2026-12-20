# Cyrastra — Language, Memory & IR Authority Reconciliation Audit

**Date:** 2026-12-20  
**Branch:** `docs/progress-checkpoint-2026-12-20`  
**Status:** Audit findings and proposed authority boundaries; not an accepted normative specification.

## 1. Scope and evidence

This pass inspected the current repository editions of CYR-DOC-0074, 0083, 0090, 0093, 0094 and 0095, plus the primary Ownership/Memory/Unsafe source recovery audit, Ownership source-to-draft traceability audit, GC/Ownership/Pin/Provenance integration audit, and Managed Root / Safepoint proposals.

The source-level records 0027, 0050, 0051, 0076 and 0075 remain Unverified in the source inventory. The v0.2 documents inspected here are new or archive-derived Draft / Proposed editions. Therefore this audit can establish scope boundaries, explicit delegations, and unresolved interfaces, but cannot certify a final normative authority or claim that the original source decisions have been recovered.

## 2. Authority model

Use four distinct labels in future specification and roadmap work:

1. **Source-semantic authority candidate** — the document intended to own a source-language rule, subject to source verification and approval.
2. **Representation contract** — defines how already-established semantic facts are represented across compiler layers; it must not redefine those facts.
3. **Target/ABI contract** — defines target-dependent physical realization; it must not change source-language semantics.
4. **Consumer / evidence producer** — computes or consumes facts within a stated validity scope; it cannot promote its analysis result into a language rule.

A document may be the intended owner without being verified or accepted. Every Registry row should preserve that distinction.

## 3. Reconciled authority matrix

| Domain | Intended semantic owner / source candidate | Representation or downstream contract | Boundary and unresolved work |
|---|---|---|---|
| Source types, type equality, conversions | 0025 Type Semantics | 0084 typed frontend; 0089 IR value/type model; 0094 IR type/layout | 0025 remains Draft/Proposed archive-derived evidence; reconcile inference, overloads, traits and generic projections |
| Grammar and syntax | 0002 Grammar | 0084 frontend AST; 0085 pipeline | No complete verified source grammar established; grammar must reflect resolved generic, trait, async and ownership syntax |
| Type inference / trait resolution | 0073 and source records 0080–0082 | 0084/0085 semantic pipeline; 0102–0104 generic drafts | Exact authority split among inference, trait selection, coherence, projections and generic constraints remains open |
| Generics and associated types | 0102–0104 archive-derived Draft / Proposed | 0084/0089 and monomorphization/codegen pipeline | These files are not proof of recovered originals or accepted semantics; reconcile with 0025/0073 and grammar |
| Control flow / execution | 0026 | 0091 CFG; 0088 lowering; runtime/async contracts | CFG representation cannot decide source control-flow, unwind, cancellation or cleanup semantics |
| Ownership, lifetime, Move/Copy/Borrow/Drop | 0027 | 0083 Place/Borrow representation; 0088 lowering; 0074 passing constraints | 0027 source remains Unverified; 0083 must not close OLR decisions or create ownership permissions |
| Place paths, projections, borrow facts | 0083 v0.2 proposed representation contract, derived from §§32/34/36 | 0084/0088/0089 and analyses | Exact overlap lattice, partial move/drop, dynamic indices, reborrow, Pin and unsafe edges remain open |
| Memory object, pointer and provenance | 0050 intended source authority candidate | 0090 IR Memory Object/Address/Pointer/provenance representation | 0050 Unverified; 0090 explicitly leaves object identity scope, lifetime, reuse and relocation open |
| Unsafe obligations | 0051 intended source authority candidate | 0083 PLACE-016; 0090 pointer/access evidence; FFI contracts | 0051 Unverified; IR validity evidence cannot define source unsafe obligations |
| Alias and memory dependence | Semantics delegated to source ownership/memory/unsafe authorities | 0093 analysis contract; optimizer 0092 | 0093 can report conservative alias/Mod-Ref facts, not grant borrow permission or repair unknown provenance |
| Type layout / representation | 0076 intended source-level representation authority | 0094 target-independent IR layout environment; target ABI profile | 0076 Unverified; 0094 is not its replacement and does not settle target object representation |
| Smart Passing | 0074 v0.2 proposed physical-planning contract | 0095 ABI validation; 0096 backend lowering | 0074 consumes semantic facts; it cannot invent ownership, provenance, lifetime, NoAlias or ABI facts |
| Calling convention / ABI | 0075 and 0043 intended source/runtime ABI authorities | 0095 IR call-boundary contract; target ABI profile | 0075/0043 source verification and target profiles remain outstanding; 0095 is not a platform ABI selection |
| Backend / machine code | Target/backend implementation contract | 0096 instruction selection and codegen | Backend must preserve validated semantics; LLVM or target behavior is not Cyrastra semantic authority |
| GC roots / relocation | Ownership, Memory and Runtime authorities jointly | Root Model and Safepoint proposals; IR/backend root metadata | Proposals are non-normative; collector algorithm, relocation, Pin, root transfer and external roots remain open |

## 4. Conflict and overlap findings

### AUTH-01 — Ownership vs Place Model

**No direct contradiction established.** 0027 is the intended source-level owner of ownership/lifetime semantics. 0083 describes Place paths, projections and borrow-checking representation, and explicitly does not replace the complete source Ownership, pointer provenance, unsafe, or IR instruction specifications.

Required rule for the authority map: 0083 may formalize the representation of a decision only after the source semantic decision is established. It cannot settle Move/Copy, Drop order, partial-move legality, Pin, FFI ownership or unsafe aliasing by implication.

### AUTH-02 — Memory Model vs IR Pointer Semantics

**The current boundary is clear, but the source semantics are not recovered.** 0050 is the intended source-level Memory Model / Pointer Provenance owner. 0090 distinguishes SSA Value, Place, Address, Pointer and Memory Object and carries IR-level provenance/access evidence.

0090 explicitly leaves Memory Object identity scope, lifetime tokens, object reuse and relocation open. Therefore it cannot be used to close source-level pointer derivation, integer-pointer conversion, bounds, one-past, exposure/recovery or invalidation semantics.

### AUTH-03 — Unsafe vs IR validation

0051 must own the source unsafe obligations and safety contract. 0090/0083 can represent and validate compiler-visible facts, but an IR verifier cannot prove arbitrary external unsafe preconditions merely because an instruction is well-formed. Unknown provenance or missing evidence must remain unknown/invalid for operations that require proof; it must not be silently upgraded to safe.

### AUTH-04 — Type Layout vs IR Layout

0076 is the intended source-level data representation authority candidate. 0094 defines a proposed IR type/layout contract with an explicit layout environment and separates logical type identity, layout and ABI classification.

0094 must consume the approved source representation rules and target layout inputs where applicable. It must not retroactively define source field order, packing, bit-fields, zero-sized identity, enum representation or stable offsets. Its open aggregate/ZST/DST decisions remain explicit.

### AUTH-05 — Smart Passing vs ABI

0074 defines the semantic/physical separation and requires physical plans to preserve ownership, lifetime, alias permissions, initialization and Drop behavior. 0095 owns the proposed IR call-boundary classification contract, consuming layout and target ABI context.

0074 must not classify target ABI parameters. 0095 must not infer source ownership from direct/indirect physical passing. The plan validator must reject or fail when the semantic facts, layout environment, target ABI identity or backend capability are unresolved.

### AUTH-06 — Type Semantics vs Generics

0025 is the intended general source Type Semantics owner. 0102–0104 provide archive-derived proposed detail for generic constraints, associated types and monomorphization. 0073 is the intended inference/trait-resolution area.

A generic draft cannot independently redefine type equality, inference, trait coherence or overload resolution. A decision table is needed for ownership of: constraint satisfaction, projection normalization, associated-type equality, inference variables, coherence/overlap, specialization identity and monomorphization boundaries.

### AUTH-07 — GC roots vs pointer/borrow validity

Root liveness, object reachability, borrow validity, pointer provenance and address stability are separate facts. Root maps do not themselves validate derived pointers, interior pointers, FFI-retained addresses or Pin obligations. A relocation contract must coordinate object identity, root locations, derived references, provenance evidence, layout and pin constraints. No collector algorithm or moving/non-moving policy is selected by this audit.

## 5. Cross-layer invariants to preserve

The following are reconciliation requirements, not newly approved language semantics:

1. A lower compiler layer cannot weaken or reinterpret a source-level ownership, lifetime, unsafe or type rule.
2. Place/Borrow facts and pointer provenance are independent dimensions; neither substitutes for the other.
3. Memory Object identity is not equivalent to a machine address.
4. Reachability under GC is not deterministic destruction and does not discharge an Owned Drop obligation.
5. Pin/address stability is not equivalent to borrow validity or ownership.
6. Layout compatibility is not type identity, alias permission or ABI equivalence.
7. Physical passing is not source-level Move, Copy or Borrow.
8. ABI lowering consumes semantic and layout facts; it does not manufacture them.
9. Alias analysis may conservatively prove disjointness or dependence only within its explicit evidence scope.
10. Optimizer and backend transformations must preserve all semantic obligations and invalidate dependent evidence when assumptions change.

## 6. Consolidated P0 reconciliation work

| ID | Work | Required inputs | Exit evidence |
|---|---|---|---|
| AUTH-P0-01 | Verify and approve Ownership authority | 0027 original/provenance; §32/34/36; 0083 | Owner-reviewed Move/Copy/Borrow/Drop and Place rules; OLR/PLACE dispositions |
| AUTH-P0-02 | Verify Memory/Provenance and Unsafe authorities | 0050/0051 originals or explicit loss; 0090/0093 | Pointer lifecycle, derivation, bounds, conversion, invalidation and unsafe obligations |
| AUTH-P0-03 | Reconcile source type/layout with IR layout | 0025/0076/0073; 0094 | Type identity, representation, layout environment and target-dependent boundaries |
| AUTH-P0-04 | Reconcile Smart Passing and ABI | 0074/0075/0043; 0094/0095/0096 | Semantic input schema, physical plan validation, target ABI profile and failure behavior |
| AUTH-P0-05 | Reconcile GC roots, Pin and relocation | 0027/0050/0051/0076; 0083/0090; root proposals | Explicit root/relocation/FFI/Pin contract and negative conformance cases |
| AUTH-P0-06 | Establish evidence provenance and invalidation model | 0084–0096; source semantic owners | Every fact has producer, subject, validity scope, dependencies and invalidation triggers |

## 7. Recommended sequence

1. Source verification / owner disposition for 0027, 0050, 0051, 0076 and 0075; do not block on recovering an original if the owner explicitly declares it lost, but record that loss and approve a replacement through governance.
2. Resolve the semantic ownership of types, generics, inference and trait coherence (0025, 0073, 0080–0082, 0102–0104).
3. Close the minimum Ownership / Place / Memory / Unsafe rules for a bounded first language subset.
4. Define the first target-independent IR contracts and verifier evidence.
5. Define one target ABI profile and validate Smart Passing against it.
6. Integrate GC roots and runtime only to the extent required by the chosen first executable; defer unneeded collector sophistication explicitly.
7. Build positive, negative, regression and differential conformance tests for each closed rule.

## 8. Roadmap implications

- Keep source verification, design acceptance, implementation and test evidence as separate status dimensions.
- Add AUTH-P0-01…06 under G0–G5 dependencies; do not treat them as independent sequential documents.
- G1 language subset depends on approved grammar/type/inference/generic decisions and minimum ownership rules.
- G2 memory-safe subset depends on 0050/0051 authority, Place integration and negative tests.
- G3 frontend/IR depends on typed semantic facts and explicit evidence provenance.
- G4 optimization depends on 0093 alias evidence and 0092 invalidation contracts.
- G5 ABI depends on approved source layout semantics, 0094, 0074, 0095 and a concrete target profile.
- GC root/relocation work is a conditional first-slice dependency: required if the selected subset exposes Managed<T>/GC; otherwise it may be staged, but its future boundary must not be contradicted.

## 9. Explicit non-decisions

This audit does not select:
- a pointer provenance model;
- integer-to-pointer conversion semantics;
- a GC algorithm or moving/non-moving policy;
- final Pin / Unpin or self-referential type semantics;
- struct/class/enum/union layout rules;
- a concrete platform ABI or register/stack classification;
- a complete unsafe contract;
- trait coherence or specialization policy;
- exact Drop/unwind/cancellation behavior.

These require source verification, explicit owner decisions and conformance evidence.
