# Cyrastra — Ownership Source-to-Draft Traceability Audit

**Дата:** 2026-12-20  
**Branch:** `docs/progress-checkpoint-2026-12-20`  
**Тип:** provenance-aware traceability audit; not a normative specification.

## 1. Проверенные источники

Проверен tree commit `bff0366ec5feeca1f11c6a63068777950e80564c`. В нём присутствуют:
- `docs/Cyrastra_Final_Documents.md` — мастер-архив;
- `docs/Cyrastra_Document_Registry.md`;
- `docs/Cyrastra_Source_Verification_Matrix.md`;
- `docs/specifications/CYR-DOC-0083_Place_Model_Borrow_Checking_IR_Contract_v0.2.md`;
- `docs/specifications/CYR-DOC-0074_Smart_Passing_Formal_Semantics_v0.2.md`.

В tree отсутствует самостоятельный файл `CYR-DOC-0027 v0.1`. Registry и Source Verification Matrix классифицируют его как **Unverified**; Matrix указывает на подробные archive-derived sections §§32/34, но отдельный оригинал не подтверждён.

Важно: 0083 v0.2 прямо обозначает себя как новую редакцию, authored from surviving summaries and archive §§32/34/36, а не как восстановленный оригинал. 0074 v0.2 — новая редакция; оригинал v0.1 имеет отдельный статус Lost — Owner Declared. Его нельзя считать независимым источником подтверждения 0027.

## 2. Source-to-draft traceability matrix

| Исторический материал 0027 / archive | Содержание | Отражение в 0083 v0.2 | Отражение в 0074 v0.2 | Статус трассировки |
|---|---|---|---|---|
| §32 Owned / Move / Copy | Ownership transfer, moved-from state, Copy semantics | Place initialization/move tracking; PLACE-006/007; Copy not fully specified | SP-002…SP-006 | Частично отражено; exact source rules не подтверждены |
| §32 Borrowing / lifetime | Shared/mutable access, lifetime and non-extension | Place/BorrowFact model; PLACE-009…012 | Semantic Passing must preserve borrow/lifetime | Концептуально трассируется; нормативные детали open |
| §32 field-sensitive borrow | Disjointness and projection-aware access | PLACE-004, 021, 022; layout/object identity dependencies | Alias/provenance evidence constraints | Частично; class alias and layout proof remain open |
| §32 partial move / Drop | Partial initialization, Drop responsibility and order | PLACE-008, 013, 024; exceptional cleanup | SP-016, SP-024 | Прямо отражено как unresolved |
| §32 async / Pin | Borrow across suspension and pinning | PLACE-015; suspension conformance | SP-023 | Отражено; Pin semantics intentionally not finalized |
| §32 FFI callbacks | Ownership transfer and retained callback lifetime | PLACE-016 | SP-022; delegates FFI obligations | Только boundary mapping; source FFI contract missing |
| §32 Smart Passing | Copy/Move/Drop observability | Related contract boundary | SP-001…SP-006 and semantic/physical separation | Сильная концептуальная связь; historical exact rules unverified |
| §32 unsafe / pointer provenance | Raw pointer alias/provenance rules | PLACE-016; explicitly delegated to 0050/0051 | GAP-0074-02; SP-022 | Не восстановлено из 0027; source docs 0050/0051 Unverified |
| §32 Shared / Weak / AtomicShared | Mutation and ownership policy | Shared alias/object identity issues appear as gaps | Storage/alias constraints only | Недостаточно для точной трассировки |
| §32 Managed / GC | Managed and deterministic Drop interaction | Not a complete GC contract | Physical strategy must preserve lifetime/Drop; no GC policy | Недостаточно; GC lifecycle remains separate audit area |
| §32 GAT / higher-ranked lifetime | Lifetime parameters and bounds | Not a central Place contract | Not a central Smart Passing contract | Не трассируется в этих drafts; dependency to generic/trait specs |
| §34 Borrow Checker algorithm | CFG/dataflow/fixed point, NLL, liveness | Core of 0083; PLACE-010 and conformance obligations | Consumes validated facts, does not own checker algorithm | Концептуально отражено; algorithm remains Open |
| §34 Place Paths / projections | Move paths, projections, field/tuple/dynamic index | Place roots/projections and PLACE-001…008 | Consumes Place/ownership facts | Отражено; exact representation remains Proposed/Open |
| §34 reborrow | Parent suspension and nested reborrow | PLACE-011 | Preserves borrow facts | Частично; exact rules remain Open |
| §34 Pin / self-referential | Pin API, Unpin-like contract, initialization | PLACE-015 | SP-023 | Не закрыто; 0083 explicitly leaves final Pin contract open |
| §34 collections | Dynamic indices, slices and mutation invalidation | PLACE-005 and conformance cases | Strategy legality depends on valid alias/lifetime evidence | Частично; collection-specific invalidation matrix absent |
| §34 Fn/FnMut/FnOnce | Closure call traits | Out of central Place scope | Captures/transfer boundaries relevant, but hierarchy not defined here | Требуется отдельный source-to-trait audit |
| §34 panic/cancellation | Cleanup on unwind, double panic and async cancellation | PLACE-014; cleanup-edge contract | SP-024; delegates runtime/ownership cleanup | Отражено как dependency; exact behavior open |
| §34 FFI retained handles | Borrow across callbacks and retention | PLACE-016 | SP-022 | Boundary only; source contract absent |
| §34 unsafe aliasing/provenance | Unsafe enforcement and pointer validity | PLACE-016 | GAP-0074-02 | Explicitly unresolved |

## 3. Что проверка подтверждает

1. 0083 v0.2 является новой редакцией, созданной в том числе на основе §§32/34/36; её собственная provenance note это прямо указывает.
2. 0083 переносит значительную часть ownership resolution themes в единый Place/Borrow/IR boundary, но оставляет ключевые решения PLACE-001…025 открытыми.
3. 0074 v0.2 потребляет Place/ownership facts и формально отделяет Semantic Passing от Physical Passing; он не должен создавать новые ownership permissions или Drop obligations.
4. 0074 явно сохраняет source reconciliation gaps для 0027, 0050, 0051, 0075, 0076 и других authority documents.
5. Открытые OLR/OLR2 пункты нельзя считать закрытыми только потому, что новая редакция содержит похожий раздел или invariant.

## 4. Важные пробелы и запреты на выводы

- Нельзя установить, что 0083 полностью и без потерь покрывает все clauses исходного 0027: оригинал отдельно не подтверждён.
- Нельзя автоматически считать PLACE-001…025 эквивалентом OLR/OLR2; это новый набор решений в новой редакции.
- Нельзя выводить final Pin, self-referential, unsafe, provenance, GC или FFI semantics из соседних draft sections.
- Нельзя считать согласованность 0083/0074 доказательством исходной семантики 0027.
- Нельзя закрывать OLR-015/OLR2-015 на основании IR-level pointer draft 0090: language-level provenance and unsafe authorities остаются отдельными.

## 5. Follow-up tasks

| ID | Приоритет | Задача | Критерий |
|---|---|---|---|
| SRC-OWN-03 | P0 | Clause-level reconciliation 0027 source if recovered | Каждое решение OLR/OLR2 связано с точным source clause или помечено archive-only |
| SRC-OWN-04 | P1 | Reconcile OLR decisions with PLACE-001…025 | Явная mapping table: same / refined / split / not represented / conflict / unknown |
| SRC-OWN-05 | P1 | Trace closure traits, lifetime bounds and GAT dependencies | Сверка с trait/generic documents без переноса чужой ответственности в 0083 |
| SRC-OWN-06 | P1 | Reconcile ownership/Drop/cancellation with Runtime lifecycle | Нормативные clauses и cleanup semantics подтверждены первичными источниками |
| SRC-OWN-07 | P1 | Reconcile Shared/Weak/AtomicShared/Managed with memory/concurrency | Разделены ownership, object identity, synchronization and GC reachability |

## 6. Рекомендуемое продолжение

Следующий source audit должен быть CYR-DOC-0050 и CYR-DOC-0051: проверить архивные упоминания, 0090/0093 memory/alias boundaries, 0083 PLACE-016 и 0074 GAP-0074-02. До этого не писать pointer provenance или unsafe normative proposal.

**Итог:** ownership themes трассируются из доступных архивных §§32/34 в новые drafts 0083/0074 на концептуальном уровне. Clause-level completeness и equivalence не доказаны, потому что самостоятельный оригинал 0027 v0.1 не подтверждён.
