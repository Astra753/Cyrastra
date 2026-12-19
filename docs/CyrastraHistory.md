# CyrastraHistory.md

**Назначение:** переносимый журнал контекста проекта Cyrastra для продолжения работы в другом чате, Codex или репозитории.  
**Срез состояния:** 19 декабря 2026.  
**Источник:** контекст предыдущего чата «Cyrastra», сохранённые проектные заметки и проверка доступной библиотеки файлов.

## 1. Идентичность проекта

- Рабочее имя: **Cyrastra**. Ранее рассматривалось имя Nexus; пользователь выбрал Cyrastra.
- Это отдельный проект языка программирования. Не смешивать с отдельным игровым проектом пользователя.
- Цель языка: performance-first, универсальный язык с современной системой типов и безопасной моделью памяти.
- Юридическая/товарно-знаковая свобода имени не подтверждена окончательной проверкой.

## 2. Зафиксированные архитектурные ориентиры

| Область | Текущее направление | Статус |
|---|---|---|
| Главная цель | Производительность | Подтверждённая цель |
| Типизация | Гибридная модель; статическая типизация по умолчанию в сводной документации | Требует единого нормативного определения |
| Память | Ownership/borrowing; гибридная модель управления памятью | Архитектурное направление; нормативные правила не закрыты |
| GC | Hybrid GC обсуждается как направление; связь `Managed<T>` с tracing GC встречается в исторических заметках | Не считать утверждённой семантикой: roots, safepoints, barriers, перемещение объектов и взаимодействие с borrow/Pin не определены |
| Backend | LLVM — первый backend | Подтверждённый выбор направления |
| IR | Собственный Cyrastra IR между frontend и backend | Архитектурное решение |
| Generics | Статические, monomorphization | Подтверждённое направление |
| Ошибки | `Result<T,E>` и `Option<T>` | Подтверждённое направление |
| Concurrency | `Task<T>` отдельно от `Thread`; async не равен новому OS thread | Подтверждённое направление |
| Self-hosting | Долгосрочная цель, этапы Stage 0 → Stage 1 → Stage 2 | Draft / Proposed |
| UI | Отдельный UI Markup Language Specification, `.cyui` и `.cystyle` | Наличие в реестре; исходник требует сверки |

## 3. Синтаксис и удобство языка

- Требование пользователя: чистый, простой и читаемый синтаксис.
- References/pointers должны быть проще для пользователя, чем в C++.
- Обсуждалась возможность анализа компилятором, чтобы выбирать допустимую передачу/копирование по ссылке там, где это безопасно.
- Важное ограничение: оптимизация Smart Passing не должна менять семантику владения, lifetime, наблюдаемое поведение или copy semantics.
- Сравнительные ориентиры: C++, Rust, Go и JavaScript; задача — выбрать удачные свойства, а не механически копировать один язык.

## 4. Названия инструментов и build UX

Использовать последовательно:
- CLI: `cyrastra`
- Manifest: `cyrastra.toml`
- Lock-файл: `cyrastra.lock`
- Внутреннее представление: **Cyrastra IR**
- Компилятор: **Cyrastra Compiler**

Пользовательские требования к сборке:
- UX близок к `g++`: один основной исполняемый артефакт в `build/`.
- Внутренние/промежуточные файлы скрыты в `.cyrastra/`.
- Инкрементальная сборка включена по умолчанию.
- Не засорять проект множеством видимых build-файлов.
- `--rebuild` может выполнять полную пересборку; точная CLI-семантика должна быть согласована с Build Specification.

## 5. Экосистема и interop

- Учесть JSON, CSV и другие форматы структурированных данных в Standard Library / Data APIs.
- Предусмотреть Bridge для взаимодействия с библиотеками и кодом других языков, в частности Python.
- Bridge может включать Native Binding, Source Translation и Compatibility Runtime; это не обязательно обычная библиотека.
- В проектном реестре упомянуты C/C++/Python/Rust/Java/C#/JavaScript.
- Точные границы FFI ABI, Bridge и Plugin System необходимо разделить и согласовать.

## 6. Документация, обнаруженная в Library

Основная доступная сводная редакция:
- `Cyrastra_Full_Technical_Documentation_v1.2.docx` — 63 страницы, 922 абзаца, 20 таблиц.
- `Cyrastra_Full_Technical_Documentation_v1.2(1).docx` — побайтно идентичная копия (совпадает SHA-256); не считать новой версией.
- Также обнаружены сводные редакции v0.1–v1.1. Они являются историческими снимками; не смешивать их записи без сравнения версий.
- В ранних заметках упоминался оригинал `Cyrastra_Full_Technical_Documentation_v1.2.docx`.

Документы/блоки, подтверждённые реестром и содержанием сводной редакции, включают:
- техническую спецификацию языка;
- Lexer & Parser; Semantic Analysis; Cyrastra IR;
- Type Semantics; Control Flow; Ownership & Lifetime;
- Traits, Generics, Generic Constraints, GAT, Generic Functions & Monomorphization;
- Runtime, Concurrency & Memory; Send/Sync; FFI concurrency;
- FFI, ABI, Bridge, Plugin System;
- Package Manager, Build System, Workspace, Incremental Build, Build Orchestration, Reproducibility;
- Linker, Binary Format, Artifact Metadata, Runtime Bootstrap, Runtime Loader, Module System & Reflection;
- Platform, SDK, Capabilities, HAL;
- Standard Library, System API, JSON/CSV and other Data APIs;
- GUI/Application Framework, UI Markup Language, GUI Designer;
- Diagnostics, Testing, Debugger/Profiler, IDE/LSP, Security, Compatibility;
- Architecture Consistency Audits, Project Status Review, Architecture Decision Consolidation.

Важное ограничение: реестр мастер-документа содержит краткие описания, но не доказывает, что все исходные WritingBlock-тексты доступны. Поэтому в `Cyrastra_Final_Documents.md` перенесён полный текст доступного мастер-DOCX; отсутствующие отдельные оригиналы не реконструировались как будто они были найдены.

## 7. Последние дополнения из чата (15 декабря 2026)

По истории предыдущего чата подтверждены два новых Draft v0.1:
1. **Self-Hosting & Compiler Bootstrap** — этапы Stage 0 → Stage 1 → Stage 2.
2. **Async I/O & Event Loop** — Event Loop отделён от Scheduler.

Открытые вопросы:
- bootstrap-язык Stage 0;
- cancellation semantics;
- backend conformance;
- согласование ABI;
- платформенная модель I/O.

Полные исходные тексты этих двух WritingBlock-спецификаций в доступной сводной редакции v1.2 не найдены. В сводный архив добавлено только явно помеченное резюме из сохранённой истории.

## 8. Аудит и известные проблемы документации

### 8.1 Расхождения версий и метаданных
- Титульная часть DOCX указывает «Сводная редакция 1.2».
- Повторяющийся footer внутри файла указывает «Версия 1.1 • 15 декабря 2026».
- Внутренние changelog-разделы описывают локальные версии дополнений v0.1/v0.2/v0.3, но не дают единой истории изменения мастер-документа.
- Два файла с именем v1.2 — точные дубликаты.

### 8.2 Реестр и ID
- Архивный документ `Cyrastra_Final_Documents.md` содержит устаревшую строку «Всего записей: 82»; фактическая таблица и канонический реестр содержат 101 запись.
- Канонический реестр `Cyrastra_Document_Registry.md` содержит 101 запись с Canonical ID `CYR-DOC-0001`…`CYR-DOC-0101`.
- Подтверждены три группы коллизий Legacy ID:
  - `58326`: №12 Security & Safety и №72 Language Grammar Completion.
  - `59382`: №52 Memory Testing & Sanitizer Integration и №81 Trait Composition & Supertrait Semantics.
  - `92741`: №24 Architecture Consistency Audit v0.1 и №31 Architecture Consistency Audit v0.2.
- `82741` встречается только в №10 Debugger & Profiling и не является коллизией.
- Canonical ID обеспечивает однозначность записей, но не меняет Legacy ID в оригиналах. Source verification, Design status и Implementation status независимы; наличие записи не доказывает принятие решения или реализацию.
- Полная построчная сверка всех оригинальных WritingBlock-спецификаций ещё не выполнена; это отдельная задача P0-01B (Source Verification).

### 8.3 Семантические коллизии и пробелы
- Type system: `Int`/`Long` дублируют друг друга как `Int64`; требуется решение об alias policy.
- SIMD-типы: не определено, входят ли они в core или библиотеку.
- Не закрыты overflow modes, numeric conversions, IEEE 754 corner cases, `dynamic`, tuple/Void/Never.
- Grammar: остаются вопросы `await`/`spawn`, trailing block expressions, generic `>`, patterns, `break` с expression, tuple/function types, alias syntax и Err/Error naming.
- Traits: открыты Orphan Rules, blanket impl, overlap, specialization, negative impl, auto traits, GAT, trait object safety/upcasting.
- Ownership: нужно согласовать borrow checker, NLL, reborrowing, partial moves, pinning, collection invalidation, closures, Drop/panic/cancellation и async.
- ABI/FFI/Bridge: нужно унифицировать Type Layout, Calling Convention, Smart Passing, error/panic/async ABI, generic export и platform ABI.
- Runtime: Task/Thread/Scheduler/Event Loop/Async I/O должны иметь непересекающиеся контракты.
- Build/artifacts: Artifact Metadata, Linker, Runtime Bootstrap, Runtime Loader и Package Manifest требуют единого формата идентичности и зависимостей.

### 8.4 Реальный статус проекта
- Документация широкая, но большая часть решений имеет статус Draft/Proposed/Open.
- Работающий компилятор и Runtime не подтверждены.
- Полный source-to-executable vertical slice не подтверждён.
- Самохостинг — цель, а не достигнутое состояние.
- Benchmark-превосходство над C++/Rust не доказано.
- Предыдущий аудит не был построчной сверкой всех оригинальных WritingBlock-спецификаций и не проверял исходный код.

## 9. Процесс работы, который необходимо соблюдать

Перед каждым новым крупным архитектурным блоком:
1. Выполнить широкий аудит уже существующих спецификаций и зависимостей.
2. Проверить противоречия, пробелы, дублирование ответственности и несогласованные термины.
3. Составить карту задач с приоритетами, зависимостями и критериями готовности.
4. Отдельно указать статусы: «описано в документации», «согласовано/утверждено», «реализовано», «проверено тестами».
5. Только после этого начинать новый документ или архитектурный блок.

Не создавать новый документ автоматически до аудита и task map. Добавлять в задачи ориентировочные чек-листы, чтобы прогресс был измеримым.

## 10. Источник истины и дальнейшее обновление

- `CyrastraHistory.md` — история, принципы, контекст и решения.
- `Cyrastra_Final_Documents.md` — перенос доступного финального/сводного документального корпуса с явными пометками статусов и происхождения.
- `RoadmapCyrastra.md` — актуальная карта работ, приоритеты, зависимости и критерии готовности.
- При расхождении источников не угадывать: фиксировать конфликт в ADR/issue, назначать статус Open и сохранять ссылку на исходные версии.

## 11. Независимый технический аудит и решения по следующему этапу (2026-12-19)

В Arena checkout `arena/05ddf818-cyrastra` на базе `develop` (`414adfa863251e722ba66b8ee2ab26bef16898c5`) проведён углублённый review ключевых draft-контрактов PR #4 (CYR-DOC-0074, 0083–0096, 0105–0106) и Smart Passing материалов PR #3. Полные мастер-DOCX и оригиналы WritingBlock в checkout отсутствуют; review не является подтверждением их содержимого, owner approval, реализации или тестирования.

Подробные результаты и task map: `Cyrastra_Technical_Architecture_Review_2026-12-19.md`. Сводный аудит состояния репозитория: `Cyrastra_Independent_Repository_Audit_2026-12-19.md`.

Основные выводы:
- Прямое противоречие Place Model / Memory-Provenance / Smart Passing не доказано; блокер — неформализованный evidence interface, версии и invalidation.
- Hybrid GC остаётся архитектурным направлением без достаточного контракта roots, safepoints, barriers, relocation, Pin, Drop, async и FFI. Предложение для MVP — отложить GC и управляемые объекты.
- IR и lowering drafts задают архитектурные границы, но их собственные Open decisions не позволяют реализовать общий язык. Предложение — ограниченный scalar IR/profile и независимый verifier.
- LLVM остаётся первым backend-направлением. Предложение — поручить LLVM целевой codegen и не строить собственный MIR/register allocator до доказанной необходимости.
- Smart Passing остаётся семантическим направлением; отдельная package boundary не считать утверждённой без явного owner decision.
- Stage 0 не выбран. Сначала определить subset языка, один target/ABI/toolchain profile, IR profile и bootstrap gates.
- README уточнён так, чтобы отражать реальное содержимое checkout и отличать текущие файлы от документов открытого PR #4.

Все эти пункты являются рекомендациями для следующего этапа, не меняют задним числом исходные решения и не повышают документы до Accepted/Implemented/Tested. Source specs, PR #3/#4 и защищённые ветки не изменялись этим аудитным проходом.
