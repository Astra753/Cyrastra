# Cyrastra — Project-Wide Documentation Audit

**Первоначальный срез:** 2026-12-19  
**Текущая актуализация:** 2026-12-21  
**Проверяемая ветка:** `develop`  
**Статус:** repository-wide cross-document audit pass completed 2026-12-21; P0-01B source verification, owner decisions, implementation, and conformance remain open.  

> Sections describing the 2026-12-19 inventory and earlier checkpoints are historical snapshots. The current repository-wide synthesis and corrected task order are recorded in [Cyrastra End-to-End Project Audit](Cyrastra_End_to_End_Project_Audit_2026-12-21.md).
**Назначение:** сквозная проверка документационного корпуса Cyrastra, поиск утраченных/неполных оригиналов, расхождений между хранилищами, дублей, неучтённых документов и междокументных конфликтов.

## 1. Цель и границы

Аудит охватывает:
- GitHub repository `Astra753/Cyrastra`: `main`, `develop`, доступные рабочие ветки, PR и историю;
- Project conversation files, включая исходные DOCX-вложения;
- доступную Personal Library, включая каталог `/Cyrastra`;
- реестр `CYR-DOC-0001…CYR-DOC-0101`;
- сводный мастер-документ и его Markdown-перенос;
- History, Roadmap, README и существующие архитектурные аудиты.

Аудит **не может** подтвердить отсутствие документов во всех прошлых чатах, старых WritingBlocks, внешних хранилищах или резервных копиях, к которым текущий контекст не имеет доступа. Поэтому формулировка «не найден в доступных источниках» предпочтительнее безусловного «утрачен».

## 2. Методика и статус доказательств

Каждый документ проверяется по независимым осям:

1. **Artifact existence** — существует ли файл/исходный блок.
2. **Provenance** — известны ли источник, дата, авторство и путь.
3. **Completeness** — полный оригинал, частичный текст, summary, только запись реестра или unavailable.
4. **Version integrity** — совпадают ли версии между DOCX, Markdown, Library и GitHub.
5. **Design status** — Proposed / Draft / Open / Accepted / Superseded.
6. **Implementation status** — Not established / Implemented / Tested / Verified.
7. **Cross-document consistency** — нет ли противоречий, дублирующих контрактов и пробелов ответственности.

Статусы нельзя смешивать. Наличие текста не доказывает принятие решения; Accepted не доказывает реализацию; summary не доказывает наличие оригинала.

## 3. Инвентаризация хранилищ

### 3.1 GitHub: develop

На проверенном commit `414adfa863251e722ba66b8ee2ab26bef16898c5` дерево содержит:
- `.github/PULL_REQUEST_TEMPLATE.md`;
- `.gitignore`;
- `CONTRIBUTING.md`;
- `README.md`;
- `docs/CyrastraHistory.md`;
- `docs/Cyrastra_Document_Registry.md`;
- `docs/Cyrastra_Final_Documents.md`;
- `docs/RoadmapCyrastra.md`.

Ветка не содержит `src/`, реализацию компилятора/Runtime, тестовый набор или CI workflow. Это соответствует документированному состоянию проекта как стадии спецификации, но означает, что реализация и тестирование технических контрактов репозиторием пока не подтверждены.

### 3.2 GitHub: branches and PRs

Обнаружены ветки:
- `main`;
- `develop`;
- `docs/add-document-registry-to-readme`;
- `docs/cyrastra-vision-and-project-memory`;
- `docs/smart-passing-internal-package-audit`.

В том историческом срезе `develop` опережал `main` на 15 commits. Эти branch counts не являются текущим состоянием; актуальная проверка на 2026-12-21 показывает, что `develop` опережает `main` на 266 commits.

На исходном срезе `develop` были открыты PR #1–#3. В ходе продолжения аудита создан PR #4 — Documentation continuity and recovery (ветка `docs/project-wide-documentation-audit`), содержащий 29 файлов: реестр на 106 записей, Source Verification Matrix, Recovery Plan, 17 core recovery drafts и синхронизированные проектные документы. PR #1–#4 остаются отдельными от `develop`, пока не объединены. Состояние PR и head SHA необходимо перепроверять перед каждым новым аудитным срезом. Историческая формулировка Project Memory в PR #2 о Smart Passing как implemented должна быть исправлена: принята архитектура отдельного внутреннего пакета, но реализация не установлена.

### 3.3 Project conversation files

В текущем Files-контексте поиск по поверхности conversation вернул **ноль файлов**. Поэтому DOCX v1.2 сейчас нельзя повторно открыть или независимо переизвлечь в рамках этой сессии.

Предыдущая инвентаризация фиксировала две копии `Cyrastra_Full_Technical_Documentation_v1.2.docx` размером 102,676 байт, совпадавшие по извлечённому тексту (3,314 строк, 63 страницы, 45 нумерованных разделов). Эти сведения сохраняются как исторический результат прежней проверки, но текущая доступность исходных DOCX не подтверждена. Сообщённые тогда метаданные — титул «Сводная редакция 1.2» и footer «Версия 1.1 • 15 декабря 2026» — требуют повторной проверки после восстановления доступа к файлу.

### 3.4 Personal Library

Предыдущая инвентаризация Library каталога `/Cyrastra` фиксировала следующие объекты (полный текущий listing в этой сессии не подтверждён):
- `Cyrastra_Document_Registry.md`;
- `Cyrastra_Final_Documents.md`;
- `CyrastraHistory.md`;
- `RoadmapCyrastra.md`;
- четыре изображения `image.webp`, `image(1).webp`, `image(2).webp`, `image(3).webp`.

В текущем поиске Library обнаружены Markdown-артефакты `Cyrastra_Final_Documents.md`, `CyrastraHistory.md` и `RoadmapCyrastra.md`; сам DOCX v1.2 и прежние DOCX v0.1–v1.1 поиском не возвращены. История и Final Documents Markdown сообщают, что DOCX v1.2 и его идентичная копия существовали, однако это историческое свидетельство, а не доступ к текущим байтам. Поэтому PWA-012 остаётся открытым: нужно восстановить доступ к каноническому DOCX и проверить checksum, либо явно закрепить Markdown как единственный доступный канонический источник.

## 4. Сверка версий между хранилищами

| Артефакт | Personal Library | GitHub develop | Результат |
|---|---|---|---|
| Final Documents Markdown | 1,941 строка; заголовок §14 говорит 82, фактическая таблица — 101 запись | 1,943 строки; заголовок §14 говорит 101, таблица — 101 запись | В develop исправлен stale count; таблица §14 совпадает после нормализации заголовка; остальной diff ещё требует проверки |
| Document Registry | 101 запись | 101 запись | Содержимое совпадает, кроме завершающего перевода строки |
| History | срез 16 декабря 2026, 154 строки | срез 19 декабря 2026, 157 строк | Library-копия устарела |
| Roadmap | срез 16 декабря 2026, 226 строк | срез 19 декабря 2026, 231 строк | Library-копия устарела |

В обеих Markdown-копиях фактическая таблица §14 содержит 101 запись. В Library и DOCX заголовок §14 всё ещё сообщает «82», тогда как GitHub develop исправляет его на «101». Следовательно, это ошибка метаданных, а не отсутствие 19 строк в Library-таблице. Раздел §39 и §§40–44 документируют позднее расширение исходного набора: записи №83–96 и №97–101 соответственно. Таблица в Library и develop совпадает после исправления заголовка; полный diff остальных разделов ещё требуется завершить.

Library History и Roadmap действительно являются более старыми снимками. В дальнейшем следует определить один канонический источник и формальную процедуру синхронизации.

## 5. Состояние реестра

Текущий Canonical Registry в рабочей ветке содержит **106 записей**: 101 исходную запись и пять дополнительных записей `CYR-DOC-0102–0106` (три archive-derived документа и две новые редакции). Для исходных 101 записей матрица фиксирует 79 `Unverified` и 22 `Partial / Missing`; это не следует переносить на пять дополнительных записей. Из них 0102–0104 имеют статус `Partial — archive text available`, а оригиналы v0.1 для 0105–0106 помечены `Lost — Owner Declared`. Design status и implementation status независимы; реализация не установлена для всех 106 записей.

Сверка исходной таблицы §14 архива с Canonical Registry выполнена для 101 исходной записи: номер, название и Legacy ID совпадают. Это подтверждает идентичность реестровых записей, но не подлинность/полноту исходных спецификаций. P0-01B — полная проверка первичных источников исходных 101 записей — остаётся открытой. Для дополнительных 0102–0106 требуется отдельная проверка provenance и cross-document consistency. `Unverified` не равен `Lost`; `Lost — Owner Declared` является отдельной операционной классификацией владельца.

Подробная построчная матрица: [Cyrastra_Source_Verification_Matrix.md](Cyrastra_Source_Verification_Matrix.md).

## 6. Подтверждённые находки

| ID | Приоритет | Находка | Статус / действие |
|---|---|---|---|
| PWA-001 | P0 | Два DOCX v1.2 — дубликаты по полному извлечённому тексту | Сохранить одну каноническую архивную копию; вторую пометить как duplicate, не считать новой редакцией |
| PWA-002 | P1 | Заголовок §14 в DOCX и Library Markdown сообщает 82, хотя фактическая таблица содержит 101 запись; в develop заголовок исправлен | Исправить stale metadata во всех архивных копиях и завершить diff разделов |
| PWA-003 | P0 | 79 записей Unverified и 22 Partial/Missing | Выполнить построчную Source Verification 101 записей |
| PWA-004 | P0 | Для CYR-DOC-0083–0096 в доступном архиве сохранились summaries, полные оригиналы объявлены владельцем утраченными | Новые редакции v0.2 подготовлены; сверить зависимости, получить owner review и закрыть решения, не выдавая их за восстановленные оригиналы |
| PWA-005 | P0 | §§16, 22, 24 содержали самостоятельные Draft / Proposed спецификационные блоки без отдельных Canonical ID | Выполнено: извлечены в `CYR-DOC-0102–0104` с provenance; source-level WritingBlock provenance остаётся неподтверждённым |
| PWA-006 | P1 | В §38 два разных findings используют ID `AUD2-010` | Развести идентификаторы; сохранить исторические ссылки |
| PWA-007 | P1 | Три группы Legacy ID collisions: 58326, 59382, 92741 | Canonical ID уже устраняет неоднозначность реестра; миграцию ссылок вести контролируемо |
| PWA-008 | P1 | PR #1–#4 открыты; изменения находятся в отдельных ветках и не входят в `develop` | Сверить PR и их актуальность; merge — только по отдельному решению владельца |
| PWA-009 | P1 | README в `develop` на исходном срезе не индексировал новые документы; PR #4 добавляет ссылки, но изменения ещё не влиты | После отдельного решения о merge проверить README в `develop` и соответствие фактическому дереву |
| PWA-010 | P1 | History/Roadmap/Archive в Library расходятся с develop | Установить правило синхронизации и дату актуальности каждого snapshot |
| PWA-011 | P1 | Историческая формулировка Project Memory в PR #2 описывает Smart Passing как implemented, хотя реализация не подтверждена | Исправить терминологию до merge; PR #4 уже фиксирует accepted architecture / implementation not established |
| PWA-012 | P1 | Предыдущая инвентаризация фиксировала DOCX v1.2, но текущий Files-поиск не возвращает DOCX ни в conversation, ни в Library | Восстановить доступ к исходному файлу и проверить checksum; если это невозможно, зафиксировать Markdown как доступный архивный источник без заявления о наличии DOCX |
| PWA-013 | P0 | Полные оригиналы Self-Hosting v0.1 и Async I/O v0.1 не найдены; владелец объявил их утраченными | Статус `Lost — Owner Declared`; новые редакции `0105 v0.2` и `0106 v0.2` созданы, но требуют source reconciliation и owner review |
| PWA-014 | P0 | CYR-DOC-0074 v0.1 объявлен владельцем утраченным | Статус `Lost — Owner Declared`; новая редакция `0074 v0.2` создана, не является восстановлением; 32 решения остаются Open |
| PWA-015 | P1 | History сообщает, что snapshots v0.1–v1.1 были найдены в Library, но в текущем доступном Library listing их нет | Повторно найти архивные версии или пометить unavailable in accessible sources; не строить историю изменений по догадке |

## 7. Структурные пробелы и потенциальные дубли ответственности

Ниже — не доказанные противоречия, а пары/группы, требующие сравнения полных текстов и определения единого владельца контракта:

- №1 Technical Language Specification ↔ №57 Architecture Master Specification.
- №28 Concurrency & Memory Model ↔ №29 supplementary sections 7–17.
- №43 Runtime ABI ↔ №75 Calling Convention & Function ABI ↔ №95 IR Calling Convention & Function ABI.
- №44 Runtime Bootstrap & Process Lifecycle ↔ №98 Executable Format / Runtime Bootstrap / Program Startup.
- №60 Linker & Binary Artifact Model ↔ №97 Linker / Symbol Resolution / Binary Linking ↔ №99 Binary Format & Artifact Metadata.
- №61 Dynamic Library Loading & Module Runtime ↔ №100 Runtime Loader & Dynamic Module Loading ↔ №101 Module System & Runtime Reflection.
- №27 Ownership & Lifetime ↔ №83 Place Model & Borrow Checking IR Contract.
- №4 Cyrastra IR ↔ №84 Typed AST/Frontend IR ↔ №88 Frontend–IR Boundary ↔ №89 IR Core Instruction Set.
- №14 Compiler Optimization ↔ №92 IR Optimization Framework.
- №16 Compiler Validation Infrastructure ↔ №87 Frontend Pipeline Conformance.
- №13 Cross-Platform & ABI ↔ №67 SDK/Platform Toolchain ↔ №68 Capabilities ↔ №69 HAL.

Для каждой группы необходимо определить: distinct scope, parent/supplement relation, normative authority, supersession, shared interfaces and tests.

## 8. Существующие архитектурные аудиты: подтверждённые P0 gaps

Мастер-документ уже содержит два полезных интеграционных прохода:
- §36 Core Semantics Integration Audit — Phase 1;
- §38 Architecture Consistency & Completion Audit — Phase 2.

Они не проверяют исходный код и не являются построчной сверкой всех WritingBlock-оригиналов. Их подтверждённые незакрытые области:
- canonical grammar и parser conformance;
- Place/Projection model;
- numeric conversions, literal inference и overload ranking;
- Option/Result и propagation `?`;
- CFG contract для await/spawn/loops/diverging expressions;
- partial initialization/move и Drop Glue;
- async suspension, Pin, cancellation cleanup;
- Typed AST → Cyrastra IR boundary и verifier;
- ownership/lifetime/FFI callbacks;
- ABI/layout consistency;
- linker/artifact/runtime-loader/module lifecycle boundaries.

Эти пункты должны войти в общий cross-document audit, а не дублироваться как новые независимые задачи без сверки с текущим Roadmap.

## 9. Предлагаемые этапы сквозного аудита

### Phase A — Source Inventory and Recovery (P0)
- [ ] Зафиксировать все доступные файлы, attachments, Library objects, GitHub branches and PRs.
- [ ] Для 101 записей определить первичный источник, версию, полноту и местонахождение.
- [ ] Найти исторические v0.1–v1.1 snapshots либо отметить их как unavailable in accessible sources.
- [ ] Найти WritingBlock originals для №74, №83–96 и дополнительных разделов.
- [ ] Сохранить checksums и provenance для каждого найденного оригинала.

### Phase B — Registry and Document Identity (P0)
- [ ] Сверить все 101 Canonical ID с реальными источниками.
- [ ] Разрешить 3 Legacy ID collisions без потери истории.
- [ ] Зарегистрировать или классифицировать §§16, 22, 24.
- [ ] Проверить duplicate titles, superseded versions и duplicate responsibilities.
- [ ] Добавить в реестр source path, source version, provenance, completeness и canonical status.

### Phase C — Domain-by-Domain Consistency (P0)
- [ ] Language grammar, lexer, parser, AST.
- [ ] Types, inference, traits, generics, coherence.
- [ ] Ownership, borrowing, lifetime, Place, initialization, Drop, Pin.
- [ ] Cyrastra IR, lowering, verifier, alias/effect/memory model.
- [ ] Type layout, calling convention, ABI, FFI, Bridge, plugins.
- [ ] Runtime, memory management, concurrency, scheduler, async I/O.
- [ ] Build, package manager, toolchain, linker, artifact metadata, loader, modules.
- [ ] Standard Library, OS APIs, data APIs.
- [ ] GUI, UI Markup, Designer.
- [ ] Diagnostics, testing, security, debugger, profiler, IDE/LSP.

### Phase D — Decision and Status Audit (P0/P1)
- [ ] Для каждого решения определить Documented / Proposed / Accepted / Rejected / Superseded.
- [ ] Отдельно фиксировать Implemented / Tested / Verified только при наличии доказательств.
- [ ] Установить authority map для пересекающихся документов.
- [ ] Вести ADR и единый changelog.

### Phase E — Consolidation and Closeout (P1)
- [ ] Утвердить canonical source location and version policy.
- [ ] Синхронизировать Library, GitHub and Project attachments.
- [ ] Создать отдельные файлы спецификаций только после source verification.
- [ ] Обновить README и документный индекс.
- [ ] Закрыть аудит с остаточным списком Open items и новым dependency/task map.

## 10. Критерии завершения сквозного аудита

Аудит может быть помечен Complete только если:
1. Все 101 записи имеют source disposition: verified original / partial original / summary only / registry only / unavailable.
2. Все найденные оригиналы имеют provenance, version/date и checksum.
3. Каждая запись сопоставлена с разделами мастер-документа и отдельными файлами.
4. Все unregistered sections и duplicate/overlap groups классифицированы.
5. Все Legacy ID и audit finding ID collisions устранены или имеют документированное решение.
6. Все междокументные конфликты имеют ID, владельца, приоритет и disposition.
7. Все Accepted решения отделены от Proposed/Open.
8. Существуют единый dependency graph и приоритетная task map.
9. Источники синхронизированы либо явно помечены как historical snapshots.
10. Отсутствующие оригиналы не маскируются реконструкциями.

## 11. Сквозная task map

| Task ID | Приоритет | Работа | Зависимости | Definition of Done | Статус |
|---|---|---|---|---|---|
| PWA-T01 | P0 | Инвентаризация GitHub, Library, Project attachments, branches и PR | — | Все доступные хранилища и ветки перечислены; текущая структура и ограничения доступа зафиксированы | **Completed — Phase 1** |
| PWA-T02 | P0 | Source disposition для всех 101 записей | PWA-T01 | Для каждой записи определены источник, версия, полнота, provenance и фактическая доступность | In Progress |
| PWA-T03 | P0 | Поиск/восстановление отсутствующих оригиналов | PWA-T02 | Проверены №74, №83–96, Self-Hosting, Async I/O и исторические snapshots; отсутствующие помечены без выдуманной реконструкции | Open |
| PWA-T04 | P0 | Классификация незарегистрированных блоков | PWA-T02 | Для §§16, 22, 24 и Part II решено: отдельный документ, supplement или новая запись реестра | Open |
| PWA-T05 | P1 | Синхронизация master DOCX, Markdown, Library и GitHub | PWA-T01 | Назначен canonical source; исторические snapshots имеют дату/статус; stale metadata исправлена или помечена | Open |
| PWA-T06 | P1 | Нормализация идентификаторов документов и аудитов | PWA-T02 | Разрешены Legacy ID collisions и повторный AUD2-010; ссылки трассируются без потери истории | Open |
| PWA-T07 | P0 | Core Language: grammar, lexer/parser, types, inference, traits/generics | PWA-T02–T04 | Нет неразрешённых конфликтов в нормативной грамматике и базовой семантике; оставшиеся Open items перечислены | Open |
| PWA-T08 | P0 | Ownership, memory model, Drop, concurrency и async | PWA-T02–T04 | Согласованы ownership/lifetime/GC/unsafe/Pin/Drop/cancellation/Task-Thread контракты | Open |
| PWA-T09 | P0 | Frontend, Cyrastra IR, optimizer и backend | PWA-T02–T04 | Есть проверяемые контракты AST→IR→backend, verifier rules и единая ответственность за анализы | Open |
| PWA-T10 | P0 | ABI, FFI, Bridge и Plugin System | PWA-T07–T09 | Разделены internal/public ABI, ownership transfer, callback lifetime, interop и trust/isolation boundaries | Open |
| PWA-T11 | P1 | Build, linker, artifacts, loader и module lifecycle | PWA-T05, PWA-T09, PWA-T10 | Устранены дубли ответственности; согласованы symbol, artifact, dependency, module identity и lifecycle contracts | Open |
| PWA-T12 | P2 | Standard Library, OS APIs, GUI/UI и developer tooling | PWA-T07–T11 | Для каждого блока есть scope, API owner, platform matrix и conformance/acceptance criteria | Open |
| PWA-T13 | P1 | Decision status, ADR и registry governance | PWA-T02–T12 | Каждое архитектурное решение имеет ID, статус, rationale, owner и affected documents | Open |
| PWA-T14 | P1 | Audit closeout и обновление Roadmap | PWA-T01–T13 | Выпущены итоговый audit report, unresolved risk register, dependency graph и новый приоритетный roadmap | Open |

## 12. Текущий вывод

Cyrastra не лишился всего мастер-документа: в текущем Project context доступны две идентичные по извлечённому тексту копии DOCX v1.2. Однако обнаружена реальная фрагментация источников: Library archive содержит старый вариант на 82 записи, GitHub develop — обновлённый вариант на 101 запись; History и Roadmap также имеют более старые Library snapshots. Для части документов (особенно №83–96 и Smart Passing v0.1) самостоятельные оригиналы в доступных источниках не обнаружены.

Поэтому риск потери касается не только Smart Passing: нужна полная Source Verification всех 101 записей и отдельная проверка незарегистрированных блоков. Ни один отсутствующий текст не следует восстанавливать как будто он найден.

**Следующее действие:** продолжить Phase A/B с полной построчной Source Verification и классификацией источников; только после этого переходить к полному cross-document consistency pass.


## 12. Решение владельца: утраченные оригиналы и новые редакции (2026-12-19)

Владелец проекта принял решение считать ранее созданные, но недоступные оригиналы утраченными для целей дальнейшей работы. Повторный поиск по недоступным старым контекстам не должен блокировать проект. Применяется статус `Lost — Owner Declared`, определённый в [Documentation Continuity Policy](Cyrastra_Documentation_Continuity_Policy.md).

К этой классификации отнесены:
- `CYR-DOC-0074 v0.1` — Smart Passing Formal Semantics;
- `CYR-DOC-0083–0096` — самостоятельные оригиналы, для которых в мастер-архиве остались только краткие summaries;
- `Self-Hosting & Compiler Bootstrap v0.1` и `Async I/O & Event Loop v0.1` — полные оригиналы не сохранились, доступны summaries;
- исторические DOCX snapshots v0.1–v1.1, отсутствующие в текущем доступном Library inventory.

Это owner-declared operational status, а не доказательство отсутствия копий во всех внешних хранилищах. Все новые редакции должны иметь явную provenance и не могут выдаваться за восстановленные оригиналы.

### Обязательные действия

1. Создать новые полноценные редакции для утраченных спецификаций либо обосновать их объединение/разделение по scope.
2. Для каждой редакции проверить актуальность унаследованных решений и назначить нормативного владельца контракта.
3. Связать новые редакции с Canonical ID, Registry, History, Roadmap и зависимыми документами.
4. Завершить Source Verification всех 101 записей; не менять статусы остальных документов без доказательств или отдельного решения владельца.
5. Считать Documentation Continuity Policy обязательным процессом для всех последующих изменений.

**Аудит остаётся открытым.** Это решение закрывает вопрос о бесконечном поиске перечисленных оригиналов, но не закрывает Source Verification и междокументный технический аудит.


## 13. Source disposition: unregistered archive sections 16, 22 and 24

A targeted inspection of docs/Cyrastra_Final_Documents.md established that sections 16, 22 and 24 contain complete Draft / Proposed specification text:
- §16 — Generic Constraints & Where Clauses Semantics;
- §22 — Generic Associated Types & Associated Type Semantics;
- §24 — Generic Functions & Monomorphization Semantics.

These are not the same as registry entries №16, №22 and №24. The numeric collision is between master-archive section numbering and the original registry's row numbering, not proof that the content belongs to those existing records.

The full archive text survives, but independent original WritingBlock/file provenance is not confirmed. Therefore these sources are **Partial — archive text available**, not Lost. To preserve the text without falsely claiming recovery, standalone archive-derived records were created:
- CYR-DOC-0102 — docs/specifications/CYR-DOC-0102_Generic_Constraints_Where_Clauses.md;
- CYR-DOC-0103 — docs/specifications/CYR-DOC-0103_Generic_Associated_Types.md;
- CYR-DOC-0104 — docs/specifications/CYR-DOC-0104_Generic_Functions_Monomorphization.md.

Their lifecycle remains Draft / Proposed. No architectural approval is implied. Registry and Source Verification Matrix now contain the three new Canonical IDs. Remaining work: resolve grammar/type-system dependencies, compare overlaps with parent specifications, and define conformance tests.


## 14. Source disposition snapshot after extraction

The Source Verification Matrix now contains 101 original registry records plus three additional archive-derived records. The 101 original records are classified as follows:
- 78 — Unverified;
- 8 — Partial / Missing;
- 15 — Lost — Owner Declared.

The three additional records CYR-DOC-0102–0104 have status Partial — archive text available. This is a separate provenance category and must not be added to the 101-record historical denominator.

The [Specification Recovery Plan](Cyrastra_Specification_Recovery_Plan.md) defines the dependency-ordered reconstruction waves and acceptance gates. The audit remains open.


## 15. CYR-DOC-0083 v0.2 — первый восстановительный документ Wave A

Создана новая редакция `CYR-DOC-0083 v0.2` после проверки сохранившихся разделов master archive v1.2 (§§32, 34, 36) и registry summary. Оригинал v0.1 остаётся Lost — Owner Declared; v0.2 не является восстановлением исходного текста.

Документ формирует Draft / Proposed контракт для Place/Projection, overlap, access kinds, initialization and Move Paths, Borrow Facts, NLL/reborrowing, Drop obligations, CFG integration, ownership-checked IR boundary, verifier requirements и conformance suite. Он явно отделяет источники истины и оставляет PLACE-001…PLACE-020 открытыми.

Следующая обязательная работа — междокументная сверка и закрытие зависимостей, а не объявление документа Accepted. Registry, Source Verification Matrix, Recovery Plan, Roadmap и History обновлены.


## 16. Cross-specification review: CYR-DOC-0083 v0.2

Сверка с доступными материалами Ownership & Lifetime Phase 1/2 и Core Semantics Integration Audit завершена на уровне доступных выдержек. Прямых противоречий не выявлено. Выявлены и зарегистрированы дополнительные gaps: Class handle/object identity, field-sensitive borrowing through aliases, dereference provenance, partial Move with custom Drop, and IR proof preservation/invalidation (PLACE-021…PLACE-025).

Ограничение: Pointer Provenance, Type Layout, CFG и IR contracts пока доступны не как полные независимые нормативные документы. Поэтому результат классифицирован как **provisional consistency**, не как полная совместимость или approval. CYR-DOC-0083 остаётся Draft / Proposed.

## 17. Recovery progress — CYR-DOC-0084 v0.2 (2026-12-19)

A new edition of CYR-DOC-0084, Typed AST & Frontend Intermediate Representation, has been created at `docs/specifications/CYR-DOC-0084_Typed_AST_Frontend_IR_v0.2.md`.

- The v0.1 original remains `Lost — Owner Declared`; v0.2 is not represented as a recovered original.
- Source basis is limited to the surviving registry summary and integration material in master archive §§36 and 38.
- The draft formalizes representation-stage authority, node/symbol/type identity, source provenance, recovery nodes, Place/ownership fact references, CFG metadata, and the separation between Frontend IR and Cyrastra IR.
- CYR-DOC-0083 remains the single Place/borrow authority.
- TAST-001…TAST-018 are Open decisions.
- Cross-spec review found no direct contradiction in the available material. This is provisional consistency only; full dependent specifications and implementation evidence remain unavailable.

The project-wide audit remains open.

## 18. Recovery progress — CYR-DOC-0088 v0.2 (2026-12-19)

A new edition of CYR-DOC-0088, Frontend–IR Boundary & Lowering Contract, has been created at `docs/specifications/CYR-DOC-0088_Frontend_IR_Boundary_Lowering_Contract_v0.2.md`.

- The v0.1 original remains `Lost — Owner Declared`; v0.2 is not represented as a recovered original.
- Source basis is the surviving registry summary and master archive integration material in §§36 and 38.
- The draft formalizes lowering preconditions, authority boundaries, type/evaluation/CFG/ownership/Drop preservation, calls, generics/traits, async, Smart Passing, provenance, and fact invalidation.
- It records CSI-INV-001…010 as integration requirements and adds LOWER-001…LOWER-018 as Open decisions.
- Cross-spec review against CYR-DOC-0083 v0.2 and CYR-DOC-0084 v0.2 found no direct contradiction in available material. This is provisional consistency only; receiving IR contracts and implementation evidence remain unavailable.

The project-wide audit remains open.

## 19. Recovery progress — CYR-DOC-0089 v0.2 (2026-12-19)

A new edition of CYR-DOC-0089, IR Core Instruction Set & Value Model, has been created at `docs/specifications/CYR-DOC-0089_IR_Core_Instruction_Set_Value_Model_v0.2.md`.

- The v0.1 original remains `Lost — Owner Declared`; v0.2 is not represented as a recovered original.
- Source basis is the surviving registry summary for entry 89 and integration material in master archive §§36 and 38.
- The draft formalizes the proposed IR containment/value model, SSA definitions and uses, block arguments, instruction/terminator separation, effect boundary, operation families, provenance, and structural verifier obligations.
- It intentionally leaves concrete opcode inventory, memory/pointer semantics, CFG/dominance, type/layout, and ABI details to their normative owners.
- Cross-spec review against CYR-DOC-0083, 0084, and 0088 v0.2 found no direct contradiction in available material. This is provisional consistency only.
- IR-001…IR-018 remain Open; implementation and tests are not established.

The project-wide audit remains open.


## 20. Recovery progress — CYR-DOC-0090 v0.2 (2026-12-19)

A new edition of CYR-DOC-0090, IR Memory, Addressing & Pointer Semantics, has been created at `docs/specifications/CYR-DOC-0090_IR_Memory_Addressing_Pointer_Semantics_v0.2.md`.

- The v0.1 original remains Lost — Owner Declared; v0.2 is a new edition, not a reconstruction.
- The draft distinguishes SSA Value, Place, Address, Pointer, and Memory Object; it proposes contracts for address derivation, provenance, loads/stores, permissions, alignment, address spaces, alias evidence, and invalidation.
- MEM-001…MEM-024 remain Open. Atomic/volatile/fence semantics are deliberately left unresolved.
- Review against CYR-DOC-0083, 0084, 0088 and 0089 found no direct contradiction in available material. This is provisional consistency only; full dependent specifications and implementation evidence remain unavailable.
- Registry, Source Verification Matrix, Recovery Plan, and specification index were updated. The project-wide audit remains open.


## Recovery progress — CYR-DOC-0091 v0.2 (2026-12-19)

Created [CYR-DOC-0091 v0.2 — IR Control Flow Graph & Dominance Analysis](specifications/CYR-DOC-0091_IR_CFG_Dominance_Analysis_v0.2.md) as a new edition. The v0.1 original remains Lost — Owner Declared; this is not a reconstruction. The draft covers CFG structure, reachability, dominance, post-dominance, loops, exceptional/cleanup/suspension flow, verifier obligations, and invalidation. CFG-001…CFG-022 remain Open. Cross-spec review against CYR-DOC-0083, 0084, 0088, 0089 and 0090 is provisional; no direct contradiction was found in the available material. No implementation or passing tests are claimed.


## 2026-12-19 — Recovery update: CYR-DOC-0094 v0.2

A new Draft / Proposed edition of CYR-DOC-0094, IR Type System & Layout Semantics, has been created. The owner-declared lost v0.1 is not represented as recovered. The draft establishes the proposed IR type identity and layout contract, target layout environment boundary, verifier obligations, and cache invalidation requirements; TYPE-001…TYPE-030 remain Open. Available cross-spec review found no direct contradiction, but the result is provisional because source type/layout originals and receiver contracts CYR-DOC-0092/0093/0095/0096 remain incomplete. Registry, Source Verification Matrix, Recovery Plan, specification index, History, and Roadmap were updated. No implementation or test completion is claimed.


## 2026-12-19 — Recovery update: CYR-DOC-0095 v0.2

A new Draft / Proposed edition of CYR-DOC-0095, IR Calling Convention & Function ABI, has been created. The owner-declared lost v0.1 is not represented as recovered. The draft establishes the logical-signature/physical-ABI boundary, call-site model, parameter/result classification responsibilities, hidden parameter rules, caller/callee obligations, FFI/variadic/unwind/tail-call boundaries, Smart Passing integration, ABI validation, and cache validity. ABI-001…ABI-034 remain Open. Available cross-spec review found no direct contradiction, but the result is provisional because full source ABI originals and receiver contracts CYR-DOC-0092/0093/0096 remain incomplete. Registry, Source Verification Matrix, Recovery Plan, specification index, History, and Roadmap were updated. No implementation or interoperability test completion is claimed.


## 2026-12-19 — Recovery update: CYR-DOC-0096 v0.2

A new Draft / Proposed edition of CYR-DOC-0096, IR Instruction Selection & Machine Code Generation, has been created. The owner-declared lost v0.1 is not represented as recovered. The draft defines backend input/target identity, instruction selection and coverage, legalization, Machine IR boundary, register constraints/allocation, memory and CFG lowering, ABI integration, frame construction, atomics/volatile, runtime helper lowering, machine transformations, emission boundary, reproducibility/cache dependencies, and verifier obligations. CODEGEN-001…CODEGEN-034 remain Open. Available cross-spec review found no direct contradiction, but the result is provisional: CYR-DOC-0092/0093, target ABI profiles, target descriptions, MIR and LLVM compatibility contracts remain incomplete. LLVM remains the selected first backend without becoming normative Cyrastra IR semantics. Registry, Source Verification Matrix, Recovery Plan, specification index, History, and Roadmap were updated. No backend implementation or passing conformance tests are claimed.


## 2026-12-19 — Recovery update: CYR-DOC-0093 v0.2

A new Draft / Proposed edition of CYR-DOC-0093, IR Alias Analysis & Memory Dependence, has been created. The owner-declared lost v0.1 is not represented as recovered. The draft establishes the conservative alias-result model, memory-location/range evidence, Mod/Ref and dependence reasoning, call/escape analysis boundaries, CFG scope, analysis dependency/invalidation rules, optimizer integration, and Smart Passing evidence boundary. ALIAS-001…ALIAS-028 remain Open. Available cross-spec review found no direct contradiction, but the result is provisional: CYR-DOC-0092, source memory/provenance/concurrency contracts, and Smart Passing's detailed evidence API remain incomplete. Registry, Source Verification Matrix, Recovery Plan, specification index, History, and Roadmap were updated. No implementation or passing conformance tests are claimed.


## 2026-12-19 — Recovery update: CYR-DOC-0092 v0.2

A new Draft / Proposed edition of CYR-DOC-0092, IR Optimization Framework & Pass Manager, has been created. The owner-declared lost v0.1 is not represented as recovered. The draft defines pass descriptors/scopes, pipeline ordering, analysis dependencies and validity, preservation/invalidation, transformation legality, verifier integration, determinism, parallel execution boundaries, diagnostics, caching, and authority boundaries across the core IR contracts. OPT-001…OPT-030 remain Open. Available cross-spec review found no direct contradiction, but the result is provisional: CYR-DOC-0014, language/runtime memory and concurrency semantics, Smart Passing API, and executable conformance requirements remain incomplete. Registry, Source Verification Matrix, Recovery Plan, specification index, History, and Roadmap were updated. No optimizer implementation or passing conformance tests are claimed.


## 2026-12-19 — Recovery update: CYR-DOC-0085 v0.2

A new Draft / Proposed edition of CYR-DOC-0085, Frontend Pass Manager & Semantic Pipeline, has been created. The owner-declared lost v0.1 is not represented as recovered. The draft defines frontend stage and pass responsibilities, dependency ordering, semantic fact authority, representation transitions, metadata invalidation, recovery/error handling, verification barriers, incremental compilation boundaries, diagnostics, and lowering handoff. FRONT-001…FRONT-025 remain Open. Available cross-spec review found no direct contradiction, but the result is provisional: full semantic-analysis/type/ownership contracts, CYR-DOC-0086 session identity, CYR-DOC-0087 conformance tests, and shared APIs with CYR-DOC-0092 remain incomplete. Registry, Source Verification Matrix, Recovery Plan, specification index, History, and Roadmap were updated. No frontend implementation or passing conformance tests are claimed.


## 2026-12-19 — Recovery update: CYR-DOC-0086 v0.2

A new Draft / Proposed edition of CYR-DOC-0086, Compiler Context, Compilation Session & Multi-Project Compilation, has been created. The owner-declared lost v0.1 is not represented as recovered. The draft defines compiler process/context/session boundaries, snapshot and identity domains, project isolation, session state ownership, incremental dependency tracking, cache validity, parallel execution, cancellation, diagnostic attribution, and artifact publication. SESSION-001…SESSION-028 remain Open. Available cross-spec review found no direct contradiction, but the result is provisional: package/build, diagnostics, IDE, concurrency, and executable conformance contracts remain incomplete. Registry, Source Verification Matrix, Recovery Plan, specification index, History, and Roadmap were updated. No session implementation or passing conformance tests are claimed.


## 2026-12-19 — Follow-up after CYR-DOC-0087 v0.2

Repository review on the documentation working branch confirmed CYR-DOC-0087 as the next missing Wave B specification. Existing 0084/0085/0086/0088/0092/0093 contracts and the archive registry summary were reviewed for scope and authority overlap. A new v0.2 edition was authored with frontend-specific fixture, oracle, stage/pass, invalidation, session, and lowering-boundary conformance requirements. Original v0.1 remains Lost — Owner Declared. No direct contradiction was identified in available material; this is provisional consistency only. Full-source reconciliation for CYR-DOC-0002/0003/0008/0009/0011/0016 and executable test evidence remain open. Recovery progress is 14/17; the audit remains open.


## 2026-12-19 — Smart Passing package-status precision

A follow-up consistency check found that CYR-DOC-0093 v0.2 described Smart Passing as an internal package "with its own codebase", which could be read as evidence that the package implementation already exists. This is stronger than the verified project state. The wording was corrected: the separate internal-package architecture is accepted, but a separate package codebase/implementation is not established. The API, Physical Passing Plan format, pipeline placement, authority contract, compiler validator, and conformance suite remain Open. This preserves the distinction between an accepted architecture and implemented software.


### CYR-DOC-0074 pre-authoring audit and task map — 2026-12-19

**Status:** preliminary dependency/authority audit completed from the available repository editions and surviving master-archive summaries. This is sufficient to map the work, but not a full source-verification sign-off for older specifications whose independent originals remain Unverified or summary-only.

#### Confirmed architectural boundaries

1. Language/compiler semantics own the logical passing mode. Smart Passing may select a physical representation only; it cannot change Copy/Move/Borrow meaning, ownership, lifetime, alias permissions, observable Drop behavior, or evaluation semantics.
2. CYR-DOC-0083 owns Place/Projection, move/initialization, borrow facts, and Drop obligations. Smart Passing consumes these facts; it does not create or weaken them.
3. CYR-DOC-0090 owns IR memory/address/pointer/provenance semantics. A physical indirect strategy cannot invent pointer provenance, extend lifetime, or imply unique access.
4. CYR-DOC-0093 owns alias/Mod-Ref evidence. Unknown or invalid evidence is conservative and cannot be promoted to NoAlias by Smart Passing.
5. CYR-DOC-0094 and source-level CYR-DOC-0076 own layout facts; CYR-DOC-0095 and source-level CYR-DOC-0075 own ABI classification. Physical plans must satisfy both independently.
6. CYR-DOC-0092 owns optimization-pass validity/preservation; CYR-DOC-0096 owns backend legalization/code generation. Smart Passing cannot bypass either boundary.
7. Smart Passing's separate internal-package architecture is accepted, but a separate package codebase/implementation is not established. API, Physical Passing Plan schema, pipeline placement, evidence handoff, compiler validator, and conformance suite remain Open.

#### Risks requiring explicit treatment

- Copy Elision must not erase observable Copy/Move/Drop semantics or change source-level identity guarantees.
- Register/stack/indirect passing must not change logical parameter modes, aliasing, pointer provenance, or lifetime.
- Temporary materialization and direct construction must preserve initialization and cleanup obligations.
- Escape-analysis evidence must be scoped, attributable, conservative, and invalidated when dependencies change.
- ABI legality and target/backend capability are independent constraints; a preferred strategy may be rejected even when semantically safe.
- FFI, variadic calls, async suspension, cancellation, panic/unwind, and Drop cleanup require explicit boundaries rather than assumed support.
- Optimizer transformations and incremental caches must invalidate or revalidate affected Physical Passing Plans.

#### Ordered task map

| Task | Priority | Dependencies | Readiness criterion |
|---|---|---|---|
| SP-AUD-01: Reconcile source-level ownership/Copy/Move/Drop rules | P0 | CYR-DOC-0027; archive §5; CYR-DOC-0083 | Every semantic passing mode traces to one authoritative rule; unresolved Copy/Drop behavior stays Open |
| SP-AUD-02: Reconcile pointer/provenance/alias evidence | P0 | CYR-DOC-0050/0051 summaries; CYR-DOC-0090/0093 | Evidence classes, scope, unknown state, and invalidation are explicit |
| SP-AUD-03: Reconcile type layout and ABI constraints | P0 | CYR-DOC-0075/0076 summaries; CYR-DOC-0094/0095 | Logical signature, layout, target ABI, and physical classification have non-overlapping authority |
| SP-AUD-04: Define Smart Passing package boundary and pipeline placement | P0 | CYR-DOC-0088/0092/0096; accepted package decision | Inputs/outputs and compiler validation authority are explicit; no implementation claim |
| SP-AUD-05: Define Physical Passing Plan data model | P0 | SP-AUD-01…04 | Plan binds logical operation, chosen physical strategy, evidence, target context, and dependency fingerprint |
| SP-AUD-06: Define legal strategies and fallback behavior | P0 | SP-AUD-01…05 | Each strategy has preconditions, semantic/ABI constraints, rejection conditions, and semantics-preserving fallback |
| SP-AUD-07: Define preservation/invalidation lifecycle | P0 | CYR-DOC-0092/0093/0095/0096 | Stale plans cannot survive changed IR, alias, layout, ABI, or target facts |
| SP-AUD-08: Define conformance and failure model | P0 | CYR-DOC-0087; all prior tasks | Positive/negative tests cover semantic equivalence, ABI legality, invalid evidence, fallback, and invalidation |

**Do not begin normative strategy selection until SP-AUD-01…04 have been reconciled.** The new v0.2 may record unresolved choices as Open; it must not silently decide them from archive summaries.


## 2026-12-19 — CYR-DOC-0074 v0.2 Smart Passing Formal Semantics

Created a new Draft / Proposed edition at `docs/specifications/CYR-DOC-0074_Smart_Passing_Formal_Semantics_v0.2.md`. Original v0.1 remains Lost — Owner Declared; the new document is not a reconstruction. The draft formalizes Semantic Passing versus Physical Passing, authority boundaries, preservation of ownership/Copy/Move/Borrow/lifetime/alias/Drop/evaluation semantics, Copy/Move Elision constraints, evidence and escape analysis, conceptual Physical Passing Plan, compiler-owned validation, ABI/layout/backend restrictions, invalidation, FFI/async/exception boundaries, and conformance requirements. SP-001…SP-032 remain Open.

Provisional cross-review against archive summaries and CYR-DOC-0083/0087/0090/0092/0093/0094/0095/0096 found no direct contradiction in available material. This is not a complete compatibility proof: source-level CYR-DOC-0027/0050/0051/0075/0076/0043 remain Unverified. The accepted separate-package architecture does not prove a package implementation exists. No PPP schema, compiler validator, executable corpus, or passing tests are established.

**Recovery progress:** 15/17 core documents drafted; only Self-Hosting & Compiler Bootstrap and Async I/O & Event Loop remain in the core recovery denominator.

## Next recovery block audit — Self-Hosting & Compiler Bootstrap / Async I/O & Event Loop — 2026-12-19

**Status:** preliminary dependency and authority audit completed. Both independent v0.1 originals are owner-declared lost; only short summaries survive in master archive v1.2 Part II. This audit is sufficient to define the authoring order and task map, but not to claim full source verification or implementation readiness.

### A. Source evidence and current status

- Self-Hosting & Compiler Bootstrap v0.1: only Stage 0/1/2 summary survives. Stage 0 is an external-language/toolchain compiler; Stage 1 is a Cyrastra compiler built by Stage 0; Stage 2 can rebuild itself and is checked through bootstrap comparison and reproducible tests. The Stage 0 implementation language is explicitly Open.
- Async I/O & Event Loop v0.1: only a short architecture summary survives. Event Loop is separate from Scheduler; async I/O does not imply a new OS thread; async functions are represented through Task<T>; I/O readiness/completion and execution of runnable tasks are separated by interfaces; platform backends must not leak into language semantics.
- Neither original full specification is available. New editions must be labelled new editions, not recovered originals.

### B. Self-Hosting & Compiler Bootstrap — authority map

1. **Compiler semantics and pipeline:** CYR-DOC-0085/0088 define frontend stages and lowering boundaries; CYR-DOC-0089–0096 define IR, memory, CFG, optimizer, alias, layout, ABI and backend contracts. Bootstrap must consume these contracts, not redefine them.
2. **Build orchestration and reproducibility:** CYR-DOC-0064/0065 own build task graphs, fingerprints, cache and reproducibility policy. The bootstrap specification owns the compiler-specific stage chain and its verification gates, not a second general build system.
3. **Toolchain and platform:** CYR-DOC-0066/0067 own toolchain discovery/versioning, LLVM/linker/SDK/sysroot and cross-compilation context. Stage outputs must record exact toolchain identity.
4. **Artifact and startup boundary:** CYR-DOC-0097/0098 and CYR-DOC-0044 own linking, executable metadata, program entry, and runtime/process bootstrap. Compiler bootstrap is not runtime startup; these boundaries must remain separate.
5. **Session and provenance:** CYR-DOC-0086 owns compilation snapshot/session identity; bootstrap artifacts and comparisons must bind to source revision, target, configuration, dependencies, and compiler/toolchain versions.
6. **LLVM:** LLVM is the selected first backend, but its version, packaging, stage-0 dependency, and bootstrap availability are not fixed by the surviving summary.

#### Risks / unresolved points

- Do not select the Stage 0 language without an explicit decision; do not assume the initial compiler is written in Cyrastra.
- Stage 0, Stage 1 and Stage 2 must have explicit capability boundaries and accepted source-language subsets; no circular dependency may be hidden in the build graph.
- Bootstrap comparison must distinguish semantic/compiler-output equivalence from byte-for-byte artifact reproducibility.
- Compiler versioning, IR format compatibility, generated sources, LLVM/linker/SDK identity, and host/target separation must be part of provenance.
- A successful self-rebuild is not by itself proof of correctness or trustworthiness; independent tests and a defined trust root are required.
- Bootstrap trust model, independent rebuild strategy, artifact attestation, stage promotion gates, and rollback policy remain Open.

#### Ordered task map

| Task | Priority | Dependencies | Readiness criterion |
|---|---|---|---|
| SH-AUD-01: Define Stage 0/1/2 capability and responsibility boundaries | P0 | surviving Stage 0/1/2 summary; CYR-DOC-0085/0088 | Each stage has explicit input/output, compiler role, and allowed source subset; no circular build dependency |
| SH-AUD-02: Reconcile compiler pipeline and IR compatibility | P0 | CYR-DOC-0085/0088/0089/0096 | Stage artifacts bind to a defined compiler/IR contract and compatibility policy |
| SH-AUD-03: Reconcile build graph, cache and reproducibility | P0 | CYR-DOC-0064/0065; CYR-DOC-0086 | Declared inputs, toolchain identity, fingerprints, clean/incremental behavior and reproducibility levels are explicit |
| SH-AUD-04: Reconcile toolchain/LLVM/platform dependencies | P0 | CYR-DOC-0066/0067/0096 | Host/target roles and LLVM/linker/SDK versions are recorded; Stage 0 language remains a decision, not an assumption |
| SH-AUD-05: Define bootstrap trust and comparison model | P0 | SH-AUD-01…04 | Trust root, independent test evidence, comparison scope, and failure handling are explicit |
| SH-AUD-06: Define versioning, artifact provenance and stage promotion | P1 | SH-AUD-01…05; CYR-DOC-0097/0098 | Every stage artifact can be traced and accepted/rejected reproducibly |
| SH-AUD-07: Define bootstrap conformance gates and recovery | P1 | CYR-DOC-0087; SH-AUD-01…06 | Each stage has executable positive/negative gates and documented rollback/rebuild path |

**Current disposition:** CYR-DOC-0105 v0.2 exists as Draft / Proposed. The next work is dependency reconciliation and owner decisions, not another authoring pass. Keep Stage 0 language, trust-root details, compiler/IR compatibility policy, and exact comparison method Open until source reconciliation supports them. Do not merge compiler bootstrap with runtime process bootstrap.

### C. Async I/O & Event Loop — authority map

1. **Language async/control-flow meaning:** CYR-DOC-0026 owns async/await and source control-flow semantics; CYR-DOC-0027 and CYR-DOC-0083 own borrow/lifetime/Drop and suspension safety.
2. **Task lifecycle and structured concurrency:** CYR-DOC-0039 and CYR-DOC-0042 own Task/TaskGroup/runtime API integration; CYR-DOC-0041 owns Runtime lifecycle; CYR-DOC-0040 owns Scheduler/executor/threading. Their source originals are Unverified.
3. **Event Loop vs Scheduler:** Event Loop owns I/O readiness/completion observation and dispatch of I/O events; Scheduler owns selection/dispatch of runnable Tasks; Executors perform task execution. This is a proposed authority separation consistent with the surviving summary, not a finalized API.
4. **I/O platform abstraction:** CYR-DOC-0067 owns SDK/platform providers; the async I/O document may define a portable backend interface but cannot hardcode one OS mechanism as language semantics.
5. **IR/ABI/lowering:** CYR-DOC-0088/0091/0095/0096 own suspension metadata preservation, CFG relations, call ABI and backend lowering. They explicitly leave state-machine, cancellation, and platform-specific details Open.
6. **Process startup/shutdown:** CYR-DOC-0044/0098 own runtime startup and shutdown. Event Loop lifecycle must integrate without duplicating the process bootstrap contract.

#### Risks / unresolved points

- Keep Event Loop, Scheduler, Executor, ThreadPool, and compiler/build task scheduler distinct.
- Do not choose readiness-based or completion-based I/O globally until the backend abstraction and platform matrix are reviewed.
- Cancellation semantics, safe points, cleanup, TaskGroup propagation, shutdown drain/cancel policy, and panic/unwind remain unresolved.
- Blocking I/O offload, fairness, backpressure, timer integration, error delivery, callback lifetime, and FFI integration need explicit owners.
- Async suspension, Pinning, self-referential state, Send/Sync, and Drop require source-level ownership/runtime reconciliation.
- No one-OS-thread-per-async-task assumption is permitted; exact executor/thread-pool policy remains Open.

#### Ordered task map

| Task | Priority | Dependencies | Readiness criterion |
|---|---|---|---|
| AIO-AUD-01: Reconcile Task/Thread/Scheduler/Executor terminology | P0 | CYR-DOC-0039/0040/0041/0042 | Each subsystem has a non-overlapping responsibility and lifecycle |
| AIO-AUD-02: Reconcile async suspension and ownership safety | P0 | CYR-DOC-0026/0027; CYR-DOC-0083/0088/0091 | Live values, borrows, Pin, Drop, cancellation and CFG facts have explicit owners |
| AIO-AUD-03: Define Event Loop I/O abstraction boundary | P0 | surviving archive summary; CYR-DOC-0067 | Readiness/completion backends can be represented without leaking platform details into language semantics |
| AIO-AUD-04: Reconcile cancellation, cleanup and shutdown | P0 | CYR-DOC-0039/0041/0044/0098 | Task, Event Loop, Runtime and process shutdown contracts compose without double ownership |
| AIO-AUD-05: Define blocking I/O and backpressure integration | P1 | CYR-DOC-0038/0040/0042 | Blocking offload, queue bounds, fairness and overload behavior have explicit policy owners |
| AIO-AUD-06: Reconcile ABI/backend/platform contracts | P1 | CYR-DOC-0043/0067/0095/0096 | Backend capabilities and FFI/runtime ABI are explicit per platform |
| AIO-AUD-07: Define conformance/platform matrix | P1 | CYR-DOC-0087; AIO-AUD-01…06 | Tests cover event delivery, task scheduling separation, cancellation, cleanup, fairness and platform differences |

**Current disposition:** CYR-DOC-0106 v0.2 exists as Draft / Proposed. The next work is Task/Runtime/Ownership/ABI reconciliation and owner decisions. Do not select a concrete readiness/completion strategy, cancellation policy, or thread-pool topology from the summary alone.

### D. Source verification limitations

The registry/source matrix marks CYR-DOC-0039/0040/0041/0042/0044/0064/0065/0066/0067/0098 as Unverified or summary-only; CYR-DOC-0028/0030/0033/0034 as Partial / Missing. CYR-DOC-0083/0088/0091/0095/0096 are new Draft / Proposed editions and preserve unresolved async/runtime/ABI contracts. Full original source reconciliation remains required. No runtime, event loop, scheduler, compiler bootstrap, or self-hosting implementation is established by these documents.


## 2026-12-19 — CYR-DOC-0105 v0.2 Self-Hosting & Compiler Bootstrap

Created a new Draft / Proposed edition at `docs/specifications/CYR-DOC-0105_Self_Hosting_Compiler_Bootstrap_v0.2.md`. Original v0.1 remains Lost — Owner Declared; v0.2 is not a reconstruction. It defines Stage 0/1/2 responsibilities, host/target separation, bootstrap dependency graph, compiler language-subset gates, IR/toolchain provenance, reproducibility and stage comparison, bootstrap trust, stage promotion, failure recovery, and the boundary with runtime/process bootstrap. SH-001…SH-024 remain Open. Provisional cross-review found no direct contradiction in available material; full build/toolchain/runtime source reconciliation remains open. No compiler stage, bootstrap chain, or passing tests are established.

**Recovery progress:** 16/17 core documents drafted; Async I/O & Event Loop remains.


## 2026-12-19 — CYR-DOC-0106 v0.2 Async I/O & Event Loop

Created a new Draft / Proposed edition at `docs/specifications/CYR-DOC-0106_Async_IO_Event_Loop_v0.2.md`. Original v0.1 remains Lost — Owner Declared; v0.2 is not a reconstruction. The document defines Event Loop/Scheduler/Executor/ThreadPool boundaries, readiness/completion abstraction, I/O operation lifecycle, Task integration, cancellation and cleanup, ownership/lifetime/Pin/Drop, blocking I/O, fairness/backpressure, platform abstraction, startup/shutdown, and conformance. AIO-001…AIO-032 remain Open. Provisional review found no direct contradiction in available material; runtime/concurrency/FFI originals remain Unverified or Partial / Missing. No Event Loop, I/O backend, scheduler implementation, or passing platform tests are claimed.

**Recovery progress:** 17/17 planned core recovery documents are drafted. This is document-drafting completion only, not approval, source verification, implementation, or conformance completion.


## 10. Phase B — Cross-document technical audit checkpoint (2026-12-19)

**Scope of this checkpoint:** repository state and the 17 new core recovery drafts, with focused review of the Place/Borrow, frontend, IR, ABI, Smart Passing, bootstrap, and async-I/O dependency chain. This is not a full source-verification sign-off for the 101 original records.

### 10.1 Repository and validation state

- Working branch: `docs/project-wide-documentation-audit`; target branch: `develop`.
- The working branch is 170 commits ahead of `develop`, with no commits behind it at this checkpoint. The PR remains open and unmerged.
- PR #4 contains 29 changed files. The reviewed follow-up edits synchronize the Roadmap, Recovery Plan, Project-Wide Audit, and dependency references in the frontend/IR drafts.
- No workflow runs are associated with the latest audited commit. Therefore no automated tests, lint, build, or CI success is claimed.
- Historical branch counts in this checkpoint are superseded by the 2026-12-21 repository comparison recorded in the end-to-end audit.

### 10.2 Cross-document findings

| Finding | Severity | Evidence | Required action |
|---|---|---|---|
| PWA-016 — Stale forward references | P1 | Several 0084–0096 drafts still said dependent documents “must be authored” although those drafts now exist | Updated those references to say draft exists and reconciliation/approval/tests remain |
| PWA-017 — Semantic authority depends on unverified source documents | P0 | 0083/0088/0091/0095/0096 define proposed contracts, while source-level Ownership, Control Flow, Memory/Provenance, Type Layout, Calling Convention, and Runtime originals remain Unverified or Partial / Missing | Reconcile source authorities before closing dependent Open decisions |
| PWA-018 — IR/ABI has no selected concrete target profile | P0 | 0094–0096 explicitly leave target-aware layout, target ABI profile, Target Description, MIR, and backend conformance open | Select one initial target/ABI profile and define testable layout/call/codegen contracts |
| PWA-019 — Documentation completion is not implementation readiness | P0 | All 17 core recovery documents are Draft / Proposed; open decision sets remain; no source tree, executable conformance corpus, CI run, or implementation evidence is established | Keep implementation status Not established; create executable tests only after semantic decisions are approved |
| PWA-020 — Bootstrap and async runtime depend on unresolved core contracts | P0 | 0105 depends on IR/build/toolchain/ABI contracts; 0106 depends on Task, Scheduler, Ownership, CFG, Runtime, FFI and platform contracts | Keep Stage 0 language and I/O backend/cancellation policy Open until upstream decisions are reconciled |

### 10.3 Current dependency-critical task map

| Task | Priority | Dependencies | Readiness / exit criterion |
|---|---|---|---|
| AUD-CORE-01 — Source verification of the original 101 records | P0 | Master DOCX v1.2, Registry, Source Verification Matrix, available Library/Project sources | Each record has a verified source disposition, version, completeness, and provenance; unresolved records remain explicitly Unverified/Partial/Missing/Lost |
| AUD-CORE-02 — Establish authority map for Ownership / Memory / CFG / IR / ABI | P0 | CYR-DOC-0027/0026/0050/0051/0075/0076/0043 plus 0083–0096 | Each shared semantic fact has one normative owner; dependent drafts reference it without redefining it |
| AUD-CORE-03 — Close the semantic/physical passing and layout boundary | P0 | CYR-DOC-0074/0083/0090/0093/0094/0095/0096 | Semantic Passing remains independent of physical ABI strategy; every physical plan has verifiable evidence, target constraints, invalidation, and fallback |
| AUD-CORE-04 — Select initial target ABI profile | P0 | CYR-DOC-0067/0075/0076/0094/0095/0096 | One target triple, data layout, calling convention, object format, linker and LLVM compatibility profile is explicit and testable |
| AUD-CORE-05 — Approve minimal language/IR vertical slice | P0 | Grammar, Type Semantics, Ownership, 0084/0088/0089/0090/0091/0094/0095 | Minimal supported syntax and semantics lower deterministically to verified IR with explicit diagnostics |
| AUD-CORE-06 — Define executable conformance corpus | P1 | CYR-DOC-0009/0016/0087 plus approved semantics | Positive/negative fixtures, expected diagnostics, IR verifier checks, and repeatable results exist |
| AUD-CORE-07 — Choose Stage 0 toolchain and bootstrap root | P1 | AUD-CORE-04/05, CYR-DOC-0064–0067/0105 | Stage 0 implementation language, compiler, LLVM version, host/target, dependency lock, and reproducible build recipe are approved |
| AUD-CORE-08 — Define Task/Scheduler/Runtime minimum contract | P1 | CYR-DOC-0026/0027/0028/0035/0039–0044/0106 | Task lifecycle, cancellation, ownership at suspension, scheduling boundary, and runtime startup/shutdown compose without conflicting ownership |
| AUD-CORE-09 — Reconcile build, diagnostics, and package interfaces | P1 | CYR-DOC-0007/0008/0016/0064–0067/0086 | CLI/config/cache/diagnostics/session/package contracts have one source of truth and observable acceptance tests |

### 10.4 Audit exit gate

Do not start a new architecture specification or claim the core is ready for implementation until:

1. AUD-CORE-01 has a documented disposition for every original record and all five additional records.
2. AUD-CORE-02 identifies the authoritative source for ownership, memory, CFG, IR, layout, and ABI facts.
3. AUD-CORE-03/04 close the physical passing and initial target ABI boundary.
4. AUD-CORE-05 defines a minimal compiler vertical slice with explicit unsupported-feature behavior.
5. AUD-CORE-06 has an executable conformance plan tied to approved semantic decisions.
6. All project documents distinguish Draft, Accepted, Implemented, Tested, and Verified states.
7. PR #4 has been reviewed independently; merge remains an explicit owner decision.

**Checkpoint conclusion:** the drafting phase for the planned 17 core recovery documents is complete. The technical audit is still in progress. The next work item is AUD-CORE-01 and the ownership/memory/IR/ABI authority reconciliation, not another specification draft.


## Source inventory and Roadmap reconciliation — 2026-12-20

The current Registry contains 106 unique Canonical IDs: 101 original records plus five additional records CYR-DOC-0102–0106. The Source Verification Matrix was checked for duplicate IDs; duplicate trailing rows for CYR-DOC-0105 and CYR-DOC-0106 were removed. The corrected matrix now has exactly 106 data rows and 106 unique Canonical IDs.

Current source-disposition snapshot: 78 Unverified, 8 Partial / Missing, 15 Lost — Owner Declared (original versions), and 3 Partial — archive text available. These categories total 106. For 0105/0106, Lost applies to v0.1 originals; v0.2 drafts are not recovered originals. These are provenance/completeness categories, not design approval or implementation status.

The Roadmap was updated on 2026-12-20 with gates G0–G9, a dependency-ordered implementation programme, explicit source inventory, testing/security/release evidence requirements, and the required build UX. This is a planning update, not a declaration that any gate has passed. Full source verification remains open.


## Correction — current source-disposition arithmetic (2026-12-20)

The preceding section 96 records the historical 101-record snapshot and its 79 Unverified / 22 Partial / Missing split. It must not be used as the current 106-record distribution. The current corrected Source Verification Matrix has exactly 106 unique rows, with normalized categories:
- 78 Unverified;
- 8 Partial / Missing;
- 17 Lost — Owner Declared for original v0.1 sources (including originals associated with new editions 0074, 0083–0096, 0105 and 0106);
- 3 Partial — archive text available (0102–0104).

Total: 106. The 15 Lost originals among the initial 101 plus two additional Lost originals 0105/0106 explain the 17-record current count. This corrects the arithmetic in the preceding 2026-12-20 reconciliation note, which incorrectly stated 15 Lost while also claiming a total of 106. The 17 Lost count does not mean 17 current Draft editions are missing: it refers to original v0.1 source records; several new v0.2 editions exist and remain Draft / Proposed.

The earlier 79/22 split remains historical for the initial 101-record inventory, not the current matrix. Full source verification remains open.


## 17. End-to-end repository audit closeout — 2026-12-21

The full cross-document pass over the available Git repository corpus is complete. The detailed findings and residual risks are recorded in [Cyrastra_End_to_End_Project_Audit_2026-12-21.md](Cyrastra_End_to_End_Project_Audit_2026-12-21.md).

Current baseline at the start of the pass: `develop` commit `269d9fc50b821fdf0276b4bbc5e649d4b282db60`; 69 tree entries, 64 files, 59 Markdown files. The repository has 106 Canonical IDs and the corrected source-disposition split is 78 Unverified, 8 Partial / Missing, 17 Lost — Owner Declared originals, and 3 Partial — archive text available.

The audit confirmed:
- 17/17 planned core recovery drafts exist; this is drafting completion only.
- Smart Passing's separate internal package architecture is Accepted; API, pipeline, strategy legality, compiler validation and conformance remain Open.
- LLVM is the first-backend direction; no initial target/ABI/toolchain profile is selected.
- No compiler/Runtime implementation, executable conformance corpus, or source-to-executable build pipeline is established.
- The documentation workflow checks local Markdown links only.
- The repository has no selected license.

The Roadmap now treats §7.3 as the sole active implementation order. P0-01B continues in parallel with a bounded compiler vertical slice and is not a blanket prerequisite for all compiler work. The old sequence in §9 is explicitly historical.

**Closeout boundary:** the repository-wide cross-document audit pass is complete. Full-original source verification, owner decisions, implementation, tests, release readiness, and external source searches remain open and are not represented as complete.

## Current-state correction — 2026-12-22

The 2026-12-21 closeout above is a historical repository snapshot, not the current status. The current synthesis is [Cyrastra Full Project Audit (2026-12-22)](Cyrastra_Full_Project_Audit_2026-12-22.md), and all 96 Markdown files under `docs/` are indexed in [Cyrastra Project Document Index](Cyrastra_Project_Document_Index_2026-12-22.md).

Corrections to the 2026-12-21 checkpoint:
- The first target family is now owner-accepted: Windows x86-64, COFF, Microsoft x64 ABI. Exact linker/SDK/deployment/data-layout details remain Open.
- Stage 0 host stack is owner-accepted: C++20/CMake/LLVM C++ API/CTest/GoogleTest.
- Stage 0 bootstrap support code exists. CI #116 and later revalidation #118 passed 56/56 CTest cases, LLVM C++ link smoke and driver smoke checks. This is not a Cyrastra source compiler.
- The separate Windows COFF fixture workflow exists but has no run found in the current `develop` Actions history; hand-authored LLVM IR fixtures are not source compiler conformance.
- The Registry and Source Verification Matrix contain 106 unique IDs with the same normalized source-disposition totals: 78 Unverified, 8 Partial / Missing, 17 Lost original versions, 3 Partial — archive text available. Twelve Lost-original provenance descriptions were aligned in the matrix on 2026-12-22.
- The current implementation progress remains 1/10 (10%); Gate A and Gate B remain Open; ICP-1 Option A profile direction is Accepted, while the detailed GA-05 source Type contract remains Open / blocking.

Historical rows in this document that describe “no source tree/build/CI”, “no initial target selected”, or old repository counts must be read as dated snapshots, not current facts. No historical owner decision or source-provenance classification is changed by this correction.



## Current-state reconciliation — 2026-12-22

This audit is a historical project-wide snapshot. Its former statement that the GA-05 source type/profile direction was wholly unselected is superseded by the later owner decision recorded in `Cyrastra_Initial_Compiler_Profile_A_Decision_2026-12-22.md`: ICP-1 Option A direction Accepted for the first compiler only. AUTH-01 Path A/Path B remains unselected; historical source authorities remain Unverified; detailed GA-05, Gate A and Gate B remain Open. Compiler implementation progress remains 1/10 (10%). No frontend or source-to-IR implementation is authorized.
