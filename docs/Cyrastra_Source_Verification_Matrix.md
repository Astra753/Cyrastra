# Cyrastra — Source Verification Matrix

**Дата первичной инвентаризации:** 2026-12-19  
**Основа:** `docs/Cyrastra_Document_Registry.md` из `develop`, консолидированный Markdown-архив в GitHub и доступная Personal Library. Мастер-DOCX v1.2 упоминался в инвентаризации 19 декабря, но не найден в рекурсивной инвентаризации видимой Library от 22 декабря; его байты и метаданные в текущем проходе не проверены.  
**Статус:** обновлена решением владельца от 2026-12-19; Source Verification продолжается.

## Как читать матрицу

- **Unverified** не означает «утрачен». Это означает, что независимый полный оригинал ещё не сверен.
- **Partial / Missing** означает, что текущий реестр уже фиксирует неполноту или отсутствие подтверждённого полного источника.
- Полный текст в мастер-DOCX не равен подтверждённому самостоятельному WritingBlock-оригиналу.
- Резюме в реестре или сводном архиве не считается заменой оригинала.
- Для отсутствующих оригиналов запрещено выдавать реконструированный текст за восстановленный. Новая редакция должна иметь новую версию и явную историю происхождения.

## Решение владельца от 2026-12-19: классификация недоступных оригиналов

Владелец проекта распорядился считать ранее созданные, но не обнаруженные оригиналы утраченными и создавать новые редакции, связанные с актуальной документацией. Для перечисленных ниже источников применяется статус **Lost — Owner Declared**. Это операционная классификация по решению владельца, а не утверждение, что проверены все мыслимые внешние резервные копии.

- **CYR-DOC-0074 v0.1 — Smart Passing Formal Semantics:** оригинал v0.1 считается утраченным. Новая v0.2 создаётся с нуля по сохранившимся сводкам и принятым решениям; это не восстановление v0.1.
- **CYR-DOC-0083–0096:** самостоятельные оригиналы считаются утраченными; в мастер-архиве сохранились только краткие реестровые summaries. Для каждого документа требуется новая полноценная редакция либо обоснованное решение о слиянии/разделении ответственности.
- **Self-Hosting & Compiler Bootstrap v0.1** и **Async I/O & Event Loop v0.1:** прежние полные оригиналы считаются утраченными; в Part II доступны только summaries. Создать новые редакции с явной provenance.
- **Исторические DOCX v0.1–v1.1:** прежние экспортные snapshots считаются недоступными/утраченными для целей текущего аудита. **DOCX v1.2:** в инвентаризации 19 декабря сообщалось о доступном Project attachment и идентичной копии `(1)`, однако рекурсивная инвентаризация видимой Library 22 декабря (45 объектов) не обнаружила ни исходный DOCX, ни копию. До повторного предоставления/обнаружения считать доступность и побайтовую идентичность историческим, не подтверждённым текущим свидетельством; это не доказывает отсутствие внешней копии или другого attachment.

Важно: это решение не переводит автоматически все 101 записи реестра в Lost. Для остальных записей Source Verification сохраняет фактический статус до отдельного решения по конкретному источнику.

Политика ведения и восстановления документации: [Cyrastra Documentation Continuity & Source Preservation Policy](Cyrastra_Documentation_Continuity_Policy.md).

## Дополнительные записи, выявленные при аудите незарегистрированных разделов

Проверка мастер-архива установила, что разделы 16, 22 и 24 содержат полные Draft / Proposed тексты, а не только summaries. Самостоятельные WritingBlock-оригиналы не подтверждены. Чтобы не потерять сохранившееся содержание, текст выделен в отдельные archive-derived файлы с новой трассируемостью; это не объявляется восстановлением исходных WritingBlocks.

| Canonical ID | № | Документ | Источник | Source status | Принятая обработка |
|---|---:|---|---|---|---|
| CYR-DOC-0102 | 102 | Generic Constraints & Where Clauses Semantics v0.1 | Master archive §16 | Partial — archive text available | Извлечён в самостоятельный файл с provenance; Draft / Proposed сохранён |
| CYR-DOC-0103 | 103 | Generic Associated Types & Associated Type Semantics v0.1 | Master archive §22 | Partial — archive text available | Извлечён в самостоятельный файл с provenance; Draft / Proposed сохранён |
| CYR-DOC-0104 | 104 | Generic Functions & Monomorphization Semantics v0.1 | Master archive §24 | Partial — archive text available | Извлечён в самостоятельный файл с provenance; Draft / Proposed сохранён |
| CYR-DOC-0105 | 105 | Self-Hosting & Compiler Bootstrap v0.1 | Master archive Part II (Stage 0/1/2 summary) | Lost — Owner Declared (v0.1); v0.2 authored from surviving stage summary and current build/compiler contracts | New edition; not a reconstruction; Draft / Proposed; no bootstrap implementation evidence |
| CYR-DOC-0106 | 106 | Async I/O & Event Loop v0.1 | Master archive Part II (Event Loop/Scheduler and readiness/completion summary) | Lost — Owner Declared (v0.1); v0.2 authored from surviving architecture summary and current runtime/IR contracts | New edition; not a reconstruction; Draft / Proposed; no runtime implementation evidence |

## Матрица 101 исходной записи

| Canonical ID | № | Документ | Legacy ID | Source status в Registry | Доступное свидетельство на 2026-12-19 |
|---|---:|---|---:|---|---|
| CYR-DOC-0001 | 1 | Техническая спецификация языка Cyrastra v1.0 | 73184 | Unverified | Archive §§1–13 provide a broad language/architecture synopsis and §14 a registry summary only; no authenticated complete v1.0 or clause-level source lineage established. |
| CYR-DOC-0002 | 2 | Lexer & Parser Specification v0.1 | 84621 | Unverified | §14 says to use a “user-edited edition” as source, but the referenced artifact is not identified by filename/revision/checksum/location; §27 is a later Draft/Proposed grammar resolution pass (v0.7), not recovered original text. |
| CYR-DOC-0003 | 3 | Semantic Analysis Specification v0.1 | 59317 | Unverified | Архив §14 registry summary; §36.2–36.8 — поздний Draft/Proposed integration audit с этапами Type/Trait/Control Flow/Ownership Analysis и открытыми gaps; оригинал и самостоятельная полная спецификация не подтверждены |
| CYR-DOC-0004 | 4 | Cyrastra IR Specification v0.1 | 61482 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0005 | 5 | Runtime Specification v0.1 | 83164 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0006 | 6 | Standard Library Specification v0.1 | 93618 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0007 | 7 | Package Manager & Build System Specification v0.1 | 59274 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0008 | 8 | Diagnostics & Error Handling Specification v0.2 | 68421 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0009 | 9 | Testing & Quality Assurance Specification v0.1 | 75291 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0010 | 10 | Debugger & Profiling Specification v0.1 | 82741 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0011 | 11 | IDE & Language Server Specification v0.1 | 41963 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0012 | 12 | Security & Safety Specification v0.1 | 58326 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0013 | 13 | Cross-Platform & ABI Specification v0.1 | 62481 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0014 | 14 | Compiler Optimization Specification v0.1 | 73519 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0015 | 15 | FFI & Native Interoperability Specification v0.1 | 72539 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0016 | 16 | Compiler Validation & Testing Infrastructure Specification v0.1 | 85317 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0017 | 17 | Cyrastra Compatibility & Versioning Specification v0.1 | 64827 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0018 | 18 | Cyrastra Build & Deployment Specification v0.1 | — | Partial / Missing | В реестре помечен Partial/Missing; WritingBlock не подтверждён |
| CYR-DOC-0019 | 19 | Cyrastra Bridge & Foreign Language Compatibility Specification v0.1 | 48216 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0020 | 20 | Cyrastra Plugin System Specification v0.1 | 59283 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0021 | 21 | Cyrastra GUI & Application Framework Specification v0.1 | 63815 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0022 | 22 | Cyrastra UI Markup Language Specification v0.1 | 71386 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0023 | 23 | Cyrastra GUI Designer Specification v0.1 | 86429 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0024 | 24 | Cyrastra Architecture Consistency Audit v0.1 | 92741 | Partial / Missing | Аудитный материал §§36/38; точная привязка версий v0.1/v0.2 требует проверки |
| CYR-DOC-0025 | 25 | Cyrastra Type Semantics Specification v0.1 | 74629 | Unverified | §30 is a detailed later Draft/Proposed Type Semantics resolution pass (archive v0.8 addition) with Open TSR items; no authenticated original v0.1 or clause-level lineage. Must not override ICP-1. |
| CYR-DOC-0026 | 26 | Cyrastra Control Flow & Execution Semantics Specification v0.1 | 81537 | Unverified | Архив §14 registry summary; §36.2–36.8 — поздний Draft/Proposed CFG/evaluation-order/suspension integration material; §§38.2–38.6 — audit summary and open gaps; оригинал и полный normative contract не подтверждены |
| CYR-DOC-0027 | 27 | Cyrastra Ownership & Lifetime Semantics Specification v0.1 | 52941 | Unverified | Мастер-документ §§32/34: подробные ownership/lifetime resolution passes; исходник отдельно не подтверждён |
| CYR-DOC-0028 | 28 | Cyrastra Concurrency & Memory Model Specification v0.1 | — | Partial / Missing | Первоначальный документ неполон; §7 содержит только сводное описание |
| CYR-DOC-0029 | 29 | Concurrency & Memory Model — дополнительные разделы 7–17 | 46291 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0030 | 30 | Cyrastra FFI Concurrency & Thread Safety Specification v0.1 | 58314 | Partial / Missing | Partial/Missing; полный FFI concurrency/thread-safety текст не подтверждён |
| CYR-DOC-0031 | 31 | Cyrastra Architecture Consistency Audit v0.2 | 92741 | Partial / Missing | Мастер-документ §38: audit phase 2; точная привязка версии требует проверки |
| CYR-DOC-0032 | 32 | Cyrastra Concurrency–FFI Integration Specification v0.1 | 73916 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0033 | 33 | Cyrastra Concurrency–FFI Integration Decision Record v0.1 | 82643 | Partial / Missing | Partial/Missing; decision record имеет Proposed статус |
| CYR-DOC-0034 | 34 | Cyrastra Ownership–Concurrency–Runtime–FFI Compatibility Matrix v0.1 | 64183 | Partial / Missing | Partial/Missing; compatibility matrix имеет Draft статус |
| CYR-DOC-0035 | 35 | Cyrastra Send & Sync Semantics Specification v0.1 | 74826 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0036 | 36 | Cyrastra Atomic Operations & Memory Ordering Specification v0.1 | 39175 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0037 | 37 | Cyrastra Synchronization Primitives Specification v0.1 | 56382 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0038 | 38 | Cyrastra Channels & Message Passing Specification v0.1 | 68427 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0039 | 39 | Cyrastra Task Groups & Structured Concurrency Specification v0.1 | 59216 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0040 | 40 | Cyrastra Threading & Scheduler Specification v0.1 | 73582 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0041 | 41 | Cyrastra Runtime Architecture & Lifecycle Specification v0.2 | 63842 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0042 | 42 | Cyrastra Runtime API & Standard Library Integration Specification v0.1 | 49271 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0043 | 43 | Cyrastra Runtime ABI & Internal Interface Specification v0.1 | 57420 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0044 | 44 | Cyrastra Runtime Bootstrap & Process Lifecycle Specification v0.1 | 68135 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0045 | 45 | Cyrastra Process & Environment API Specification v0.1 | 68435 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0046 | 46 | Cyrastra Filesystem & Path Semantics Specification v0.1 | 59248 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0047 | 47 | Cyrastra Memory-Mapped Files & Virtual Memory API Specification v0.1 | 73952 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0048 | 48 | Cyrastra Memory Manager & Allocation Strategy Specification v0.1 | 82615 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0049 | 49 | Cyrastra Memory Safety & Runtime Verification Specification v0.1 | 85362 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0050 | 50 | Cyrastra Memory Model & Pointer Provenance Specification v0.1 | 93642 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0051 | 51 | Cyrastra Unsafe Code & Safety Contracts Specification v0.1 | 47291 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0052 | 52 | Cyrastra Memory Testing & Sanitizer Integration Specification v0.1 | 59382 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0053 | 53 | Cyrastra Runtime Diagnostics & Crash Reporting Specification v0.1 | 61847 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0054 | 54 | Cyrastra Logging & Observability Specification v0.1 | 72416 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0055 | 55 | Cyrastra Configuration & Environment Management Specification v0.1 | 83519 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0056 | 56 | Cyrastra Application Lifecycle & Service Management Specification v0.1 | 58371 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0057 | 57 | Cyrastra Architecture Master Specification v0.1 | 59364 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0058 | 58 | Cyrastra Application Hosting & Multi-Instance Runtime Specification v0.1 | 62741 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0059 | 59 | Cyrastra Incremental Compilation & Build Cache Specification v0.1 | 91462 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0060 | 60 | Cyrastra Linker & Binary Artifact Model Specification v0.1 | 83619 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0061 | 61 | Cyrastra Dynamic Library Loading & Module Runtime Specification v0.1 | 59238 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0062 | 62 | Cyrastra Hot Reload & Live Code Update Specification v0.1 | 73928 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0063 | 63 | Cyrastra Workspace & Monorepo Management Specification v0.1 | 83527 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0064 | 64 | Cyrastra Build Orchestration & Task Graph Specification v0.1 | 92753 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0065 | 65 | Cyrastra Build Reproducibility & Deterministic Compilation Specification v0.1 | 58319 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0066 | 66 | Cyrastra Compiler Toolchain Management Specification v0.1 | 49263 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0067 | 67 | Cyrastra SDK & Platform Toolchain Integration Specification v0.1 | 62841 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0068 | 68 | Cyrastra Platform Capabilities & Feature Detection Specification v0.1 | 73915 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0069 | 69 | Cyrastra Hardware Abstraction Layer (HAL) Specification v0.1 | 82736 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0070 | 70 | Cyrastra Project Status & Architecture Gap Analysis Audit v0.1 | 93617 | Partial / Missing | Мастер-документ §25 и §38 содержат audit summaries; исходный аудит отдельно не подтверждён |
| CYR-DOC-0071 | 71 | Cyrastra Architecture Decision Consolidation Specification v0.1 | 49286 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0072 | 72 | Cyrastra Language Grammar Completion Specification v0.1 | 58326 | Unverified | §27 is a later Draft/Proposed grammar resolution pass (archive v0.7 addition), not complete EBNF or authenticated v0.1. Legacy ID 58326 also appears on CYR-DOC-0012; canonical IDs remain distinct. |
| CYR-DOC-0073 | 73 | Cyrastra Type Inference & Trait Resolution Specification v0.1 | 72941 | Unverified | Возможная связь с §§16/22/24; точное соответствие записи и отдельных дополнений не установлено |
| CYR-DOC-0074 | 74 | Cyrastra Smart Passing Formal Semantics Specification v0.1 | 85371 | Lost — Owner Declared (v0.1); v0.2 authored from surviving archive summaries and current contracts | Оригинал v0.1 признан утраченным владельцем проекта; §5/§32.10 содержат только сводные положения; новая v0.2 не является восстановлением v0.1 |
| CYR-DOC-0075 | 75 | Cyrastra Calling Convention & Function ABI Specification v0.1 | 93651 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0076 | 76 | Cyrastra Type Layout & Data Representation Specification v0.1 | 62839 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0077 | 77 | Cyrastra Struct, Class & Object Model Specification v0.1 | 59271 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0078 | 78 | Cyrastra Constructors & Initialization Semantics Specification v0.1 | 73951 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0079 | 79 | Cyrastra Methods, Receivers & Method Dispatch Specification v0.1 | 82641 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0080 | 80 | Cyrastra Trait Objects & Dynamic Dispatch Specification v0.1 | 48162 | Unverified | DOCX §14 / архивная запись и сводные разделы §§1–15; независимый полный оригинал не подтверждён |
| CYR-DOC-0081 | 81 | Cyrastra Trait Composition & Supertrait Semantics Specification v0.1 | 59382 | Unverified | Мастер-документ §20: подробный Trait Composition / Supertrait текст |
| CYR-DOC-0082 | 82 | Cyrastra Trait Implementation & Coherence Rules Specification v0.1 | 73825 | Unverified | Мастер-документ §18: подробный Trait Coherence текст |
| CYR-DOC-0083 | 83 | Cyrastra Place Model & Borrow Checking IR Contract Specification v0.2 (new edition) | 94110 | Lost — Owner Declared (v0.1); v0.2 authored from surviving summaries | Original v0.1: only registry summary survived; v0.2 authored from archive §§32, 34, 36 and related contracts; not a recovered original |
| CYR-DOC-0084 | 84 | Typed AST & Frontend IR v0.1 | 94111 | Lost — Owner Declared (v0.1); v0.2 authored from surviving archive summaries and integration material | Draft / Proposed | New edition; not a reconstruction; no implementation evidence |
| CYR-DOC-0085 | 85 | Frontend Pass Manager & Semantic Pipeline v0.1 | 94112 | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry summary and current frontend/IR integration contracts | Master archive §39 registry summary plus current frontend/IR integration contracts; standalone v0.1 remains owner-declared lost | Draft / Proposed | New edition; not a reconstruction; no implementation evidence |
| CYR-DOC-0086 | 86 | Compiler Context, Compilation Session & Multi-Project Compilation v0.1 | 94113 | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry summary and current frontend/IR integration contracts | Master archive §39 registry summary plus current frontend/IR integration contracts; standalone v0.1 remains owner-declared lost | Draft / Proposed | New edition; not a reconstruction; no implementation evidence |
| CYR-DOC-0087 | 87 | Cyrastra Frontend Pipeline Conformance & Verification Specification v0.1 | 94114 | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry summary and current frontend/session/lowering contracts | DOCX/архив §39: только реестровое резюме; оригинал признан утраченным владельцем проекта |
| CYR-DOC-0088 | 88 | Frontend–IR Boundary & Lowering Contract v0.1 | 94115 | Lost — Owner Declared (v0.1); v0.2 authored from surviving archive integration material | Draft / Proposed | New edition; not a reconstruction; no implementation evidence |
| CYR-DOC-0089 | 89 | IR Core Instruction Set & Value Model v0.1 | 94116 | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry summary and integration audit material | Draft / Proposed | New edition; not a reconstruction; no implementation evidence |
| CYR-DOC-0090 | 90 | IR Memory, Addressing & Pointer Semantics v0.1 | 94117 | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry summary and integration audit material | Draft / Proposed | New edition; not a reconstruction; no implementation evidence |
| CYR-DOC-0091 | 91 | IR Control Flow Graph & Dominance Analysis v0.1 | 94118 | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry summary and integration audit material | Draft / Proposed | New edition; not a reconstruction; no implementation evidence |
| CYR-DOC-0092 | 92 | IR Optimization Framework & Pass Manager v0.1 | 94119 | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry summary and current IR integration contracts | Master archive §39 registry summary plus current IR/analysis integration contracts; standalone v0.1 remains owner-declared lost | Draft / Proposed | New edition; not a reconstruction; no implementation evidence |
| CYR-DOC-0093 | 93 | Cyrastra IR Alias Analysis & Memory Dependence Specification v0.2 (new edition) | 94120 | Lost — Owner Declared (v0.1); v0.2 created | Master archive §39 registry summary plus current IR/memory integration contracts; standalone v0.1 remains owner-declared lost |
| CYR-DOC-0094 | 94 | Cyrastra IR Type System & Layout Semantics Specification v0.1 | 94121 | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry and integration summaries | DOCX/архив §39: только реестровое резюме; v0.2 — новая редакция, не реконструкция; Draft / Proposed |
| CYR-DOC-0095 | 95 | Cyrastra IR Calling Convention & Function ABI Specification v0.1 | 94122 | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry and integration summaries | DOCX/архив §39: только реестровое резюме; v0.2 — новая редакция, не реконструкция; Draft / Proposed |
| CYR-DOC-0096 | 96 | Cyrastra IR Instruction Selection & Machine Code Generation Specification v0.1 | 94123 | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry and integration summaries | DOCX/архив §39: только реестровое резюме; v0.2 — новая редакция, не реконструкция; Draft / Proposed |
| CYR-DOC-0097 | 97 | Cyrastra Linker, Symbol Resolution & Binary Linking Specification v0.1 | 94101 | Unverified | Мастер-DOCX и Markdown-архив: полный текст draft-раздела §40; отдельный оригинал не подтверждён |
| CYR-DOC-0098 | 98 | Cyrastra Executable Format, Runtime Bootstrap & Program Startup Specification v0.1 | 94102 | Unverified | Мастер-DOCX и Markdown-архив: полный текст draft-раздела §41; отдельный оригинал не подтверждён |
| CYR-DOC-0099 | 99 | Cyrastra Binary Format & Artifact Metadata Specification v0.1 | 94103 | Unverified | Мастер-DOCX и Markdown-архив: полный текст draft-раздела §42; отдельный оригинал не подтверждён |
| CYR-DOC-0100 | 100 | Cyrastra Runtime Loader & Dynamic Module Loading Specification v0.1 | 94104 | Unverified | Мастер-DOCX и Markdown-архив: полный текст draft-раздела §43; отдельный оригинал не подтверждён |
| CYR-DOC-0101 | 101 | Cyrastra Module System & Runtime Reflection Specification v0.1 | 94105 | Unverified | Мастер-DOCX и Markdown-архив: полный текст draft-раздела §44; отдельный оригинал не подтверждён |

## Специальные наблюдения

1. **CYR-DOC-0074 / запись №74 — Smart Passing Formal Semantics v0.1:** оригинал не обнаружен в доступном GitHub/Library/Project corpus. В предыдущем аудите он был классифицирован как предположительно утраченный; это не доказательство окончательной утраты. Сохранились сводные положения в мастер-документе.
2. **Записи №83–96:** раздел 39 мастер-документа содержит только краткие реестровые описания и прямо требует сверки оригиналов. Полные исходные тексты в текущем корпусе не обнаружены.
3. **Записи №97–101:** соответствующие draft-тексты присутствуют в разделах 40–44 мастер-DOCX и Markdown-архива. Самостоятельные WritingBlock-оригиналы отдельно не подтверждены.
4. **Дополнительные разделы без однозначной отдельной записи:** §16 Generic Constraints & Where Clauses, §22 Generic Associated Types, §24 Generic Functions & Monomorphization. Требуется решить, являются ли они отдельными документами, дополнениями к другим документам или должны получить собственные Canonical ID.
5. **Исторические редакции v0.1–v1.1:** упомянуты в History как ранее обнаруженные, но отсутствуют в текущем доступном Library listing. Их нельзя считать доступными для сравнения до повторного обнаружения.
6. **Self-Hosting & Compiler Bootstrap v0.1** и **Async I/O & Event Loop v0.1:** в Part II мастер-архива есть только summaries; полные WritingBlock originals не подтверждены.
7. **Дополнительные разделы §§16, 22, 24:** содержат самостоятельные спецификационные блоки, но не имеют однозначного соответствия отдельным строкам реестра.

## Следующий этап проверки

Для каждой записи необходимо добавить:
- точный первичный источник и его идентификатор;
- имя файла / WritingBlock / чат / дату создания;
- версию и дату последнего изменения;
- полноту: full original / partial original / summary only / registry entry only / unavailable;
- сравнение с мастер-DOCX и Markdown-архивом;
- конфликты версий и дублирование ответственности;
- решение: retain / supersede / merge as supplement / recover / recreate as new revision;
- проверяющего и дату проверки.

**Ни одна запись не получает статус Verified только на основании наличия строки в реестре или сводного архива.**


## Обновление по CYR-DOC-0083 — 2026-12-19

Создана новая редакция [CYR-DOC-0083 v0.2](specifications/CYR-DOC-0083_Place_Model_Borrow_Checking_IR_Contract_v0.2.md). Оригинал v0.1 остаётся Lost — Owner Declared; новая редакция не меняет исторический source disposition.

Основания v0.2: master archive v1.2 §§32, 34, 36 и реестровое summary CYR-DOC-0083. Новая редакция консолидирует Place/Projection, overlap, access kinds, initialization/move state, Borrow Facts, NLL/reborrow, Drop obligations, CFG integration, ownership-checked IR boundary, verifier requirements и conformance categories. Все неутверждённые правила явно помечены Proposed/Open. Source verification для v0.2: archive-derived from surviving summaries; no original recovery claim.


## Cross-specification review: CYR-DOC-0083 v0.2 — 2026-12-19

Проведена сверка новой редакции с доступными выдержками Ownership & Lifetime Phase 1 (§32), Phase 2 (§34), Core Semantics Integration Audit (§36), а также summary по Control Flow, Cyrastra IR, Pointer Provenance и Type Layout.

**Результат:** прямых противоречий в проверенных материалах не выявлено. Это предварительная согласованность на уровне доступных выдержек, а не доказательство полной совместимости: полные оригиналы нескольких зависимых документов отсутствуют, а отдельные IR/Pointer/Layout контракты ещё предстоит формализовать.

Новые открытые вопросы: PLACE-021…PLACE-025 — Class handle vs object Place; field-sensitive borrowing through aliases; dereference provenance; partial Move with custom Drop; preservation/invalidation of proof dependencies across IR transformations. Подробный результат записан в §18 документа CYR-DOC-0083 v0.2.


## Update — CYR-DOC-0087 v0.2 — 2026-12-19

The independent original CYR-DOC-0087 v0.1 remains **Lost — Owner Declared**. A new standalone edition was created at `docs/specifications/CYR-DOC-0087_Frontend_Pipeline_Conformance_Verification_v0.2.md`. This does not change the source status of v0.1 and is not a recovered copy. Provenance is the surviving registry summary, master archive v1.2, and available frontend/session/lowering contracts. The new edition remains Draft / Proposed; FPC-001…FPC-025 remain Open. Implementation and passing conformance tests are not established.


## Update — CYR-DOC-0074 v0.2 — 2026-12-19

A new standalone Draft / Proposed edition was created at `docs/specifications/CYR-DOC-0074_Smart_Passing_Formal_Semantics_v0.2.md`. Original v0.1 remains **Lost — Owner Declared**; v0.2 is not a reconstruction. Provenance is the surviving master archive summary and current Place/Borrow, memory/provenance, alias, optimizer, type/layout, ABI, backend, and conformance contracts. SP-001…SP-032 remain Open. Source-level CYR-DOC-0027/0050/0051/0075/0076/0043 remain Unverified and require reconciliation. No implementation or passing tests are established.


## Проверка целостности матрицы — 2026-12-20

Матрица содержит 101 исходную запись и пять дополнительных Canonical ID (0102–0106), то есть 106 уникальных Canonical ID. Записи 0105 и 0106 описаны в верхней таблице дополнительных записей; повторные строки в конце файла удалены. Повторение не означало дополнительных документов.

Сводка по 106 уникальным Canonical ID:
- 78 — Unverified;
- 8 — Partial / Missing;
- 17 — Lost — Owner Declared (оригиналы v0.1; новые редакции 0074, 0083–0096, 0105–0106 не являются восстановлением);
- 3 — Partial — archive text available (0102–0104).

Итого: 106. Эти категории описывают provenance/source completeness, а не design approval, implementation или тестовую готовность. Для 0105–0106 статус Lost относится к оригиналам v0.1, а не к существованию новых Draft / Proposed редакций v0.2.


## AUTH-01 evidence refinement — archive-wide heading sweep — 2026-12-22

A full heading inventory and §14 registry sweep found no dedicated complete archive section for CYR-DOC-0003 or CYR-DOC-0026. For 0003, §§32/34 are adjacent ownership proposals and §39 lists frontend/IR records 84–88 from summaries only, explicitly without full source text. For 0026, §§36/38/41 are later integration/runtime lifecycle evidence, not a complete source-level contract. This is an archive-snapshot finding only. Both Matrix records remain **Unverified**; no status promotion or normative inference is made.


## AUTH-01 provenance refinement — 2026-12-22

Exact identifier/title search of the full master archive found CYR-DOC-0003 (59317) and CYR-DOC-0026 (81537) only in §14 registry rows; the literal CYR-DOC identifiers do not occur in the archive body. No clause-level source citation, original metadata, checksum or revision lineage connects §§32/34/36/38/41 to either historical source. Those sections have topical correspondence only and remain Draft/Proposed material. Do not describe them as recovered clauses. Both historical records remain Unverified.


### AUTH-01 evidence refinement — 0001/0002/0025/0072 — 2026-12-22

- **0001:** §§1–13 are a broad architecture/language synopsis and §14 a registry row; no authenticated complete v1.0 or clause-level source lineage.
- **0002:** §14 says to use a “user-edited edition” as source, but the archive does not identify that artifact by filename/date/revision/checksum/location. §27 is a later Draft/Proposed grammar resolution pass (added in archive v0.7), not proof of recovery.
- **0025:** §30 is a detailed but Draft/Proposed Type Semantics resolution pass with Open TSR items, recorded as a later v0.8 archive addition. It is not authenticated as the original v0.1 and must not override ICP-1.
- **0072:** §27 is a later Draft/Proposed grammar resolution pass, not a complete EBNF or authenticated v0.1. Legacy ID 58326 collides with CYR-DOC-0012 in the source registry; preserve distinct canonical IDs and track the collision separately.

All four remain Unverified. The §14 pointer to the user-edited CYR-DOC-0002 edition is the next high-value recovery lead. See traceability audit §11.


### CYR-DOC-0002 prior-conversation recovery check — 2026-12-22

A targeted prior-conversation search found no filename, location, version, excerpt or provenance record for the “user-edited edition” referenced by archive §14. P0-01B had already noted that consolidated grammar material exists but the standalone source and completeness are unconfirmed. General unavailability of historical DOCX snapshots is not treated as a specific owner declaration that CYR-DOC-0002 is Lost. Keep status **Unverified**. See traceability audit §12.
