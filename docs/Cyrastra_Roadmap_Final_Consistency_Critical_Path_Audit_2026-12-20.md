# Cyrastra Roadmap Final Consistency & Critical-Path Audit — 2026-12-20

## Status and scope

This is a final consistency pass over the current Roadmap after the language/generics, authority, runtime/GC and toolchain audits. It checks priority coherence, first-executable dependencies, readiness gates, evidence semantics and stale historical material. It does not approve any language semantics or claim implementation.

## Findings

### RMA-01 — Competing planning authorities

The P0/P1 tables and the older section 9 sequence coexist with the newer section 7.3 dependency-ordered programme. The older wording implied that complete verification of all 106 source records must precede all P0 work, while §7.3 correctly allows a bounded first slice when the exact subset's authorities and evidence are resolved.

**Resolution:** P0/P1 tables remain task inventories. Section 7.3 is the operative implementation order. Full-original verification remains an independent governance workstream; it does not block a bounded slice on unrelated ecosystem documents. Each construct actually admitted to the initial subset still requires sufficient source/decision authority.

### RMA-02 — Vertical-slice/linker dependency cycle

P1-01 previously required an object/executable, while P1-03 (the linker) depended on P1-01. This made the dependency graph circular.

**Resolution:** P1-01 now ends at verified object emission. P1-02 establishes the minimal process/runtime contract. P1-03 links the object and runtime into the first executable and validates symbols, relocations and target metadata.

### RMA-03 — Diagnostics and conformance were sequenced too late

P1-06 was listed after the compiler slice, although grammar, semantics, IR and ABI decisions need executable positive/negative fixtures before implementation.

**Resolution:** P1-06 is now a cross-cutting harness beginning with P0-02 and continuing through P1. Test design precedes the implementation it validates.

### RMA-04 — Runtime scope could be misread as mandatory full runtime

The earlier broad runtime/concurrency roadmap could imply that GC, scheduler, async I/O and FFI integration are prerequisites for any executable.

**Resolution:** retain R0/R1 as the minimum candidate runtime. R2 GC is conditional on Managed<T>; R3/R4 concurrency and async can be deferred if excluded from the selected subset; R5 external integration is later. Unsupported constructs must be rejected by the frontend.

### RMA-05 — Historical source counts are stale

Older recovery-plan text contains a 101-record status breakdown. The current matrix snapshot covers 106 Canonical IDs, including five additional records, with the current categories recorded in §7.1.

**Resolution:** §7.1 and Source Verification Matrix are the current count authorities. Historical count blocks must not be used as current totals. Source disposition remains separate from approval, implementation and testing.

### RMA-06 — Duplicate subsection number

The final Roadmap section had two subsections numbered 7.5.

**Resolution:** the non-claims subsection is now 7.7.

### RMA-07 — P1-10 and release provenance

Reproducible builds, cache correctness and release provenance are related but distinct. A correct incremental cache does not prove reproducibility; a hash or lockfile does not prove publisher identity.

**Resolution:** P1-10 is now in the P1 priority table and remains dependent on the clean build, linker/artifact pipeline, cache and conformance evidence.

## Canonical implementation sequence

1. **Subset and authority selection:** define the exact initial language/target subset and identify authoritative contracts and unresolved decisions for every admitted construct.
2. **Language and memory semantics:** close only the grammar, types, control flow, required generics/traits, ownership, borrow, Drop and unsafe/provenance rules needed by that subset.
3. **Frontend and IR:** typed frontend, session/pass contracts, lowering, core IR, CFG, verifier and source/diagnostic mapping.
4. **Conservative transformations:** begin with minimal optimization; require preservation and invalidation evidence.
5. **One target and ABI:** target profile, data layout, calling convention, object format, LLVM/toolchain/SDK/sysroot identity.
6. **Compile-to-object:** source through verified IR and LLVM to a validated object (P1-01).
7. **Minimal runtime:** process entry, main, Runtime ABI boundary, allocation/cleanup, diagnostics and shutdown (P1-02; R0/R1).
8. **Link first executable:** one-target object-to-executable path and artifact metadata (P1-03).
9. **Build UX and cache:** CLI/manifest, one primary executable in build/, internals in .cyrastra/, incremental builds enabled by default after clean-build correctness and complete cache invalidation (P1-04/05).
10. **Conformance and release:** target-scoped test corpus, malformed-input/fuzz evidence, security threat model, reproducibility and provenance (P1-06/P1-10).
11. **Expansion:** concurrency, async I/O, GC, broader standard library, FFI bridges, platforms, modules/plugins, IDE/debugger, GUI and self-hosting only as their prerequisites are approved and tested.

## Priority interpretation

- **P0** means a semantic/architecture contract is blocking for the selected subset, not that every feature in the full language must be implemented before a first executable.
- **P1** means first-executable/toolchain work or its quality evidence.
- **P2** means expansion after the bounded compiler/runtime path is stable.
- Cross-cutting governance, source verification, diagnostics and conformance work may proceed in parallel where dependencies allow.
- A readiness gate is passed only by the specified evidence, not by the existence of a draft document.

## Remaining open work

- Owner decisions for the exact initial language subset and first target profile.
- Source verification/provenance reconciliation for the full 106-ID corpus.
- Closure of subset-specific grammar, type, trait/generic, ownership, provenance, layout and ABI decisions.
- Executable frontend/IR/backend/linker/runtime/conformance evidence.
- Clean/incremental equivalence, reproducible-build policy and release provenance.
- No working compiler, runtime, conformance corpus, sanitizer/fuzz campaign, cross-platform build or release pipeline is established by these documentation audits.

## Result

The Roadmap now has one operative dependency order (§7.3), a non-circular first-executable path (compile-to-object → minimal runtime → linker), explicit conditional runtime staging, and a distinct reproducible-build/release milestone. The remaining work is implementation and owner decisions, not another broad architectural audit.

**Audit status:** documentation consistency pass completed for the inspected Roadmap and linked audit set; full source verification and implementation readiness remain open.
