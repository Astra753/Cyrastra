# Cyrastra — Primary Ownership / Memory / Unsafe Source Recovery Audit

**Дата:** 2026-12-20  
**Ветка:** `docs/progress-checkpoint-2026-12-20`  
**Тип:** source-provenance audit and recovery plan; not a language specification.

## 1. Цель и пределы проверки

Проверены доступные GitHub-версии:
- `docs/Cyrastra_Final_Documents.md`;
- `docs/Cyrastra_Source_Verification_Matrix.md`;
- `docs/Cyrastra_Document_Registry.md`;
- текущий progress checkpoint.

Дополнительно выполнен поиск в доступных Conversation/Library files по названиям и идентификаторам CYR-DOC-0027, 0050, 0051 и 0076. Поиск вернул мастер-архив `Cyrastra_Final_Documents.md`, но не отдельные исходные файлы этих спецификаций.

**Ограничение:** это подтверждает отсутствие отдельного оригинала среди проверенных доступных источников, но не доказывает, что файл никогда не существовал или не хранится в другом месте. Не выполнялась проверка всех возможных внешних резервных копий и старых локальных экспортов.

## 2. Source recovery matrix

| Canonical ID | Спецификация | Legacy ID | Подтверждённый материал | Provenance assessment | Статус |
|---|---|---:|---|---|---|
| CYR-DOC-0027 | Ownership & Lifetime Semantics v0.1 | 52941 | Мастер-архив §§32, 34, 36; registry; source matrix | Подробные archive-derived resolution sections, но самостоятельный исходник v0.1 не подтверждён | Unverified; original not independently recovered |
| CYR-DOC-0050 | Memory Model & Pointer Provenance v0.1 | 93642 | Реестровая запись и краткое описание в мастер-архиве; поздние интеграционные summaries | Только archive/registry-level description в проверенном наборе; полный текст не найден | Unverified |
| CYR-DOC-0051 | Unsafe Code & Safety Contracts v0.1 | 47291 | Реестровая запись и ссылки/темы в связанных archive sections | Самостоятельный полный текст не найден; нельзя реконструировать нормативные правила по названию | Unverified |
| CYR-DOC-0076 | Type Layout & Data Representation v0.1 | 62839 | Реестровая запись и краткое описание; cross-layer references to 0094 | Самостоятельный полный текст не найден; 0094 v0.2 не является заменой source-level 0076 | Unverified |

### 2.1 Важное различие по 0027

В мастер-архиве присутствуют подробные разделы:
- §32 Ownership & Lifetime Resolution Phase 1, включая OLR-001…OLR-018;
- §34 Ownership & Lifetime Resolution Phase 2, включая OLR2-001…OLR2-015;
- §36 Core Semantics Integration Audit Phase 1, включая CSI invariants.

Это содержательные материалы, а не только заголовки. Однако сам архив предупреждает, что самостоятельные исходные WritingBlock-тексты не все доступны, а source verification matrix прямо отмечает, что исходник CYR-DOC-0027 отдельно не подтверждён. Поэтому корректный статус: **подробное archive-derived содержание доступно; независимый оригинал v0.1 не восстановлен**. Нельзя объявлять эти разделы verbatim-копией исходной спецификации.

## 3. Извлечённые решения и открытые вопросы

Ниже приведено только содержание, непосредственно представленное в архивных разделах. Это не утверждение, что все пункты приняты.

### 3.1 Ownership / Lifetime — archive-derived sections §32 и §34

Phase 1 open/proposed items:
- OLR-001 — точная модель Move и повторной инициализации;
- OLR-002 — набор Copy types и пользовательское подтверждение Copy;
- OLR-003 — NLL algorithm и borrow region inference;
- OLR-004 — lifetime elision для функций и методов;
- OLR-005 — field-sensitive borrowing и доказательство disjointness;
- OLR-006 — partial Move из Struct и Drop order;
- OLR-007 — Class ownership semantics и interior mutability;
- OLR-008 — closure traits и повторный вызов closures;
- OLR-009 — async borrows, suspension safety и Pinning;
- OLR-010 — Drop order при panic unwind и abort;
- OLR-011 — borrowing коллекций и invalidation при mutation;
- OLR-012 — возвращение references и множественные input lifetimes;
- OLR-013 — FFI ownership transfer и callback lifetime;
- OLR-014 — Smart Passing и наблюдаемость Copy/Move/Drop;
- OLR-015 — unsafe pointer provenance и aliasing contract;
- OLR-016 — Shared/Weak/AtomicShared mutation policy;
- OLR-017 — Managed GC и deterministic Drop;
- OLR-018 — lifetime parameters для GAT и higher-ranked bounds.

Phase 2 open/proposed items:
- OLR2-001 — точный dataflow/fixed-point алгоритм Borrow Checker;
- OLR2-002 — Place Paths и projection alias analysis;
- OLR2-003 — NLL region inference и liveness model;
- OLR2-004 — reborrow для вложенных mutable references;
- OLR2-005 — field/tuple projection borrowing;
- OLR2-006 — dynamic indices и slices;
- OLR2-007 — Pin API и Unpin-like trait contract;
- OLR2-008 — безопасная инициализация self-referential types;
- OLR2-009 — collection invalidation matrix;
- OLR2-010 — Fn/FnMut/FnOnce hierarchy;
- OLR2-011 — Drop order при panic=unwind и double panic;
- OLR2-012 — cancellation safe points и async cleanup;
- OLR2-013 — borrow checking across async suspension;
- OLR2-014 — FFI callbacks и retained handles;
- OLR2-015 — unsafe aliasing и pointer provenance enforcement.

Archive-derived integration invariants (§36):
- Type Checker, Borrow Checker и IR должны использовать совместимую Place Model.
- Lowering не должен менять Move/Copy/Borrow semantics.
- Для Owned value существует ровно одно активное Drop obligation.
- Suspension points передают сведения о живых values и borrows.
- Языковая семантика не зависит от LLVM backend.

Статус этих материалов: Draft / Proposed / Open согласно архиву; не Accepted.

### 3.2 Memory Model / Pointer Provenance — CYR-DOC-0050

Проверенные первичные материалы не содержат полного текста 0050. Реестр и мастер-архив называют pointer provenance и memory model, но не дают достаточной нормативной детализации, чтобы достоверно восстановить:
- provenance creation, derivation, exposure и recovery;
- pointer arithmetic и in-bounds rules;
- allocation identity и lifetime;
- integer/pointer casts;
- aliasing and access validity;
- interaction with atomics, volatile, FFI and concurrency;
- invalidation on deallocation/reallocation;
- rules for subobjects, address spaces and one-past pointers.

Это **список вопросов для восстановления**, а не утверждение, что именно такие формулировки были в оригинале 0050.

### 3.3 Unsafe Code & Safety Contracts — CYR-DOC-0051

Полный оригинал не найден. Доступные названия и cross-references не дают основания восстановить нормативный unsafe contract. Требуется оригинал, чтобы установить:
- unsafe operation inventory;
- obligations of unsafe blocks/functions/traits/implementations;
- caller/callee responsibility split;
- validity, alignment, initialization and lifetime preconditions;
- aliasing and data-race obligations;
- FFI boundary requirements;
- safety invariants and documentation requirements;
- soundness criteria and diagnostic/test expectations.

Все пункты выше — recovery checklist, не извлечённые решения исходного документа.

### 3.4 Type Layout & Data Representation — CYR-DOC-0076

Проверенная запись реестра указывает primitive/aggregate layout, alignment, enums, strings, collections, Option/Result. Полный текст 0076 не найден.

Документ 0094 v0.2 содержит IR type/layout semantics, но не является доказательством исходного source-level layout contract 0076. Нельзя переносить решения 0094 назад в 0076 без явного provenance и owner approval.

Нужно восстановить точные правила:
- target-independent semantic layout versus target ABI layout;
- field order, padding, alignment, packing;
- enum/tag/niche representation;
- Option/Result representation;
- ZST, arrays, tuples, unions;
- String/collection headers and element storage;
- layout stability guarantees;
- FFI-compatible representation;
- layout metadata and compiler evidence.

Это recovery checklist, не утверждённые решения.

## 4. Что можно и нельзя заключить

### Можно заключить
1. Доступный мастер-архив содержит значительный ownership resolution material (§32/34/36).
2. Source Verification Matrix классифицирует 0027, 0050, 0051 и 0076 как Unverified.
3. Для 0050/0051/0076 проверенный набор не предоставляет самостоятельных полных текстов.
4. Новые IR-level спецификации 0083/0090/0094 помогают выявить зависимости, но не заменяют исходные source-level specifications.
5. Ownership open decisions непосредственно затрагивают Pin, self-referential types, provenance, async suspension, Drop, GC и FFI.

### Нельзя заключить
- что архивные §§32/34 являются точной копией исходного 0027;
- что исходники 0050/0051/0076 окончательно утрачены;
- что в Cyrastra уже принят конкретный pointer provenance model;
- что Pin гарантирует определённый набор свойств сверх формулировки, явно присутствующей в конкретном источнике;
- что выбран конкретный enum/aggregate layout;
- что unsafe semantics или GC relocation policy уже определены;
- что какие-либо из этих контрактов реализованы или протестированы.

## 5. Recovery tasks

| ID | Приоритет | Задача | Критерий завершения |
|---|---|---|---|
| SRC-OWN-01 | P0 | Найти исходный CYR-DOC-0027 v0.1 / исходный WritingBlock | Получен полный текст с provenance, датой/версией и owner confirmation; либо владелец явно объявляет его утраченным |
| SRC-MEM-01 | P0 | Найти полный CYR-DOC-0050 v0.1 | Полный оригинал и происхождение подтверждены; либо owner-declared loss |
| SRC-UNSAFE-01 | P0 | Найти полный CYR-DOC-0051 v0.1 | Полный оригинал и provenance подтверждены; либо owner-declared loss |
| SRC-LAYOUT-01 | P0 | Найти полный CYR-DOC-0076 v0.1 | Полный оригинал и provenance подтверждены; либо owner-declared loss |
| SRC-OWN-02 | P1 | Сопоставить 0027 с 0083 и 0074 | Таблица source-to-new-edition traceability без приписывания отсутствующих правил |
| SRC-MEM-02 | P1 | Сопоставить 0050 с 0090 и 0093 | Разделены source-level memory semantics и IR-level memory/alias contracts |
| SRC-UNSAFE-02 | P1 | Сопоставить 0051 с FFI/IR/ownership documents | Caller/callee obligations и safety boundaries подтверждены источниками |
| SRC-LAYOUT-02 | P1 | Сопоставить 0076 с 0094 и ABI docs | Отделены semantic object layout, IR layout и target ABI classification |

## 6. Рекомендуемый следующий порядок

1. Получить от владельца проекта исходные DOCX/WritingBlock/export для 0027, 0050, 0051 и 0076 либо явное подтверждение потери каждого оригинала.
2. Зафиксировать provenance и completeness каждого полученного источника до извлечения решений.
3. Для 0027 сначала построить traceability matrix: source clauses → §§32/34/36 → 0083/0074; не переписывать правила.
4. Для 0050/0051/0076 не создавать реконструированные нормативные документы из названий и summary.
5. Только после восстановления источников повторить интеграционный аудит Pin, pointer provenance, unsafe, layout, GC relocation и FFI.
6. Не выбирать GC algorithm, moving/non-moving policy, Pin semantics, pointer provenance model или object layout в рамках source recovery.

## 7. Итог

В текущем доступном корпусе нет подтверждённых самостоятельных оригиналов CYR-DOC-0027, 0050, 0051 и 0076. Для 0027 есть богатое archive-derived содержание, но оно не подтверждено как verbatim original. Для 0050, 0051 и 0076 доступные записи слишком кратки для нормативной реконструкции.

Следующий блокер — не проектирование нового контракта, а подтверждение первичных источников и их происхождения.
