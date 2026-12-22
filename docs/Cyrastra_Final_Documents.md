# Cyrastra — сводный архив финальных документов

**Состояние источника:** преобразовано из `Cyrastra_Full_Technical_Documentation_v1.2.docx` (63 страницы, 922 абзаца, 20 таблиц).  
**Дата сборки архива:** 16 декабря 2026.  
**Важно:** это перенос последней доступной сводной редакции, а не утверждение, что все включённые решения окончательно приняты. Внутренние статусы `Draft / Proposed / Open / Needs Source Verification` сохранены по смыслу. Спецификация и реализация — разные состояния.

## Состав и происхождение

- Основной источник: `Cyrastra_Full_Technical_Documentation_v1.2.docx`.
- Найден файл `Cyrastra_Full_Technical_Documentation_v1.2(1).docx`; его SHA-256 совпадает с основным файлом — это точная копия, а не отдельная редакция.
- Более ранние редакции v0.1–v1.1 найдены в Library, но не включены повторно: они являются историей изменений сводного документа и могут содержать устаревшие состояния.
- Отдельные исходные тексты некоторых WritingBlock-спецификаций недоступны как самостоятельные файлы. Их краткие записи в реестре не расширялись выдуманным содержанием.
- В конце архива добавлены два раздела-переноса из истории чата: Self-Hosting & Compiler Bootstrap и Async I/O & Event Loop. Полные исходные тексты этих двух Draft v0.1 в доступном DOCX не обнаружены; поэтому ниже зафиксировано только подтверждённое резюме и явно отмечена необходимость восстановить оригиналы.

## Предупреждение по качеству источника

В источнике найдены метаданные, требующие исправления: титульная страница называет редакцию 1.2, колонтитулы — 1.1; заявлено 82 записи реестра, но таблица содержит 102 строки с заголовком (то есть 101 строку данных); обнаружены повторяющиеся/потенциально конфликтующие ID. См. аудит в `CyrastraHistory.md` и `RoadmapCyrastra.md`. До устранения расхождений этот архив следует считать **консолидированным рабочим снимком**, а не канонической нормативной редакцией.

---

# Часть I. Последняя доступная сводная редакция

CYRASTRA

Полная техническая документация языка

Master Language Documentation • Сводная редакция 1.2

Управление документом

Назначение: единый рабочий DOCX для консолидации всех известных спецификаций Cyrastra и дальнейшего редактирования.

Важно: документированные возможности не означают, что они реализованы. В текущем контексте доступны подробные архитектурные заметки и реестр документов, но не все исходные WritingBlock-тексты доступны как самостоятельные файлы. Поэтому здесь собраны все известные записи и содержание, которое подтверждается доступными сведениями; краткие описания не подменяют отсутствующие оригиналы.

# Статусы

- Final / Accepted — утверждено владельцем проекта.
- Draft / Proposed — предложено, но не утверждено.
- Open — требует отдельного решения.
- Not Implemented — описано, реализация не подтверждена.
- Needs Source Verification — требуется сверка с полным оригиналом.

# Содержание

1. 1. Видение и принципы
1. 2. Архитектура компилятора
1. 3. Система типов
1. 4. Синтаксис и грамматика
1. 5. Ownership, Lifetime и Smart Passing
1. 6. Traits и Generics
1. 7. Runtime, Concurrency и Memory
1. 8. FFI, ABI, Bridge и Plugins
1. 9. Build, Package Manager и Toolchain
1. 10. Platform, SDK и HAL
1. 11. Standard Library, OS и Data APIs
1. 12. GUI и UI Tooling
1. 13. Diagnostics, Security, Testing и IDE
1. 14. Реестр спецификаций
1. 15. План редакции

# 1. Видение и принципы

Cyrastra проектируется как универсальный performance-first язык. Основные цели: статическая типизация по умолчанию; ownership/borrowing; Smart Passing; собственный frontend и Cyrastra IR; LLVM как первый backend; статические generics с мономорфизацией; композиция и Traits вместо наследования классов; Result<T,E>/Option<T>; async/await и Task<T>.

- Не заявлять превосходство над C++/Rust без прототипов и benchmark.
- Async не означает автоматическое создание системного потока.
- Описанная спецификация не является доказательством реализации.
- Backend interface должен допускать будущие backend помимо LLVM.

# 2. Архитектура компилятора

Cyrastra Source → Lexer → Parser → AST → Semantic Analysis ├─ Type Checking / Type Inference / Trait Resolution / Ownership Checking ↓ Cyrastra IR → Backend Interface → LLVM Backend → LLVM IR → Optimization → Object Generation → Linker → Executable / Library / WASM

# 3. Система типов

Числа: Int8/16/32/64/128, UInt8/16/32/64/128, Float16/32/64. Алиасы: Int=Int64, UInt=UInt64, Float=Float64, Byte=UInt8, Short=Int16, Long=Int64 (Long дублирует Int и требует решения). Целочисленные литералы по умолчанию Int, дробные — Float.

Прочие типы: Bool, Char, String, StringView; Array<T>, FixedArray<T,N>, Vector<T>, List<T>, Map<K,V>, Set<T>, Queue<T>, Stack<T>; struct (value semantics), class (reference identity без автоматического GC), enum с данными, Option<T>, Result<T,E>, dynamic. SIMD-типы включают Vector2/3/4, Matrix4, Quaternion, SIMD<T,N>, но их статус ядро/библиотека открыт.

String — владеющая UTF-8 строка; StringView — невладеющее представление с lifetime; Char — Unicode scalar value. Произвольное UTF-8 индексирование не обещает O(1). Открыты: overflow, checked/wrapping арифметика, числовые преобразования, IEEE 754, dynamic, SIMD layout.

# 4. Синтаксис и грамматика

Ключевые формы: function, let, var, mutable reference, reference, implement, public, async function, returns Type. Фигурные скобки; точки с запятой необязательны. Имена типов/модулей PascalCase, функций/переменных/файлов snake_case, констант UPPER_SNAKE_CASE. Перегрузка — по типам и числу параметров, не по return type. Лямбда: (value: Int) => value * 2.

Известные грамматические вопросы: multiword tokens, block trailing expression, for grammar, nested generic `>`, await/spawn в expression grammar, match patterns, break с expression, function_type/tuple, type alias и единый вариант Err/Error.

# 5. Ownership, Lifetime и Smart Passing

Категории: Owned<T>, Reference<T>, Mutable Reference<T>, Shared<T>, AtomicShared<T>, Managed<T>, Pointer<T>. Несколько immutable references допустимы; mutable reference эксклюзивна. Ссылки не продлевают lifetime автоматически. Shared защищает счётчик владения, но не содержимое; AtomicShared делает счётчик атомарным, но не гарантирует thread safety объекта. Managed предполагает tracing GC; Pointer требует unsafe.

Smart Passing отделяет Semantic Passing от Physical Passing. Компилятор выбирает регистры, stack/indirect passing, temporary materialization, direct construction и copy/move elision, но не меняет ownership, copy semantics, сохранение значения или lifetime.

# 6. Traits и Generics

Traits задают контракты поведения; Supertraits объединяют требования, но не поля и Object Layout. Generics статические, с мономорфизацией. Trait Objects используют динамическую диспетчеризацию и VTable при соблюдении Object Safety.

Открытые вопросы: Orphan Rules, Blanket Implementations, Conditional Overlap, Specialization, Negative Implementations, Associated Type Bindings, конфликт Default Methods, Trait Upcasting при нескольких Supertraits и Object Safety async methods.

# 7. Runtime, Concurrency и Memory

Task и Thread разделены. Async function моделируется как Task<T>; scheduler/runtime управляет исполнением. Подсистемы: ThreadPool, Work Stealing, Async/Blocking/Local Executors, cancellation, Task Groups/Structured Concurrency, Send/Sync, atomics и memory ordering, Mutex/RwLock/Semaphore/ConditionVariable/Barrier/Once, channels и message passing.

Memory: System/Arena/Pool/Stack/Custom allocators, memory-mapped files, virtual memory, pointer provenance, unsafe contracts, runtime verification и ASan/TSan/UBSan/LSan/MSan.

# 8. FFI, ABI, Bridge и Plugins

Разделять внутренний Cyrastra ABI и публичный FFI ABI. ABI включает calling conventions, layout, value representation, mangling, Drop Glue, error/panic/async ABI и platform providers. Bridge: Native Binding, Source Translation, Compatibility Runtime; языки C/C++/Python/Rust/Java/C#/JavaScript. Plugin runtimes: Native, Wasm, Out-of-Process; Native plugin не изолирован автоматически.

# 9. Build, Package Manager и Toolchain

Проект: cyrastra.toml, cyrastra.lock, src/, tests/, assets/. CLI: new/build/run/test/add/remove/update/clean/format/check/publish/doc. Build subsystem включает incremental compilation/cache, linker, dynamic loading, hot reload, workspace/monorepo, orchestration task graph, reproducibility, toolchain и SDK management.

Пользовательское требование: один основной executable по умолчанию; внутренние артефакты скрыты в .cyrastra/cache, temp, artifacts. --rebuild — полная пересборка; --standalone пытается статически включить доступные зависимости, но не гарантирует автономность от системных библиотек.

# 10. Platform, SDK и HAL

Целевые платформы: Windows, Linux, macOS, Android, iOS, WebAssembly; x86-64/ARM64, далее возможно RISC-V. Capability detection охватывает CPU/SIMD/atomics/OS/graphics/audio/network/storage. HAL: CPU, Memory, Timer, Atomic, Device, Graphics, Audio, Storage, Power, Platform.

# 11. Standard Library, OS и Data APIs

System API: FileSystem, Network, Memory, Process, Thread, Native, Graphics, Audio, Input, Display, Hardware. Network: TCP/UDP/DNS/IPv4/IPv6/TLS/HTTP/HTTPS/WebSocket. Graphics backends: Vulkan, DirectX, Metal.

Data: JSON, CSV, XML, YAML, TOML, INI, JSONL, MessagePack, CBOR, Serialization, Database. Encoder/Decoder используют ByteBuffer. CSV имеет отдельную табличную модель; SQL — parameterized queries. Проектируемые атрибуты: @serializable, @rename, @skip, @default, @required.

# 12. GUI и UI Tooling

Cyrastra.GUI: Application, Window, UI Tree, Widgets, Layout, Styling, Events, Input, State, Rendering, Graphics Backends, Text, Resources, Animation, Accessibility, Localization, Dialogs, Clipboard, DragDrop. Поддержка Desktop/Mobile/WebAssembly и embedded UI.

.cyui: декларативная разметка, UI AST/IR/Tree, components, layout, bindings, conditional rendering, loops, resources, .cystyle, localization, hot reload. GUI Designer: canvas, component library, hierarchy, property/layout/style/binding/event editors, preview, code/visual synchronization.

# 13. Diagnostics, Security, Testing и IDE

Подсистемы: compiler diagnostics, runtime diagnostics/crash reporting, structured logging, metrics, tracing/OpenTelemetry, configuration/environment, debugger/profiler, IDE/LSP, security/safety, conformance tests, sanitizers и fuzzing.

# 14. Реестр всех известных спецификаций

Всего записей: 101. Описания отражают только содержание, подтверждаемое доступными заметками. Статус большинства документов — Draft/Proposed или Needs Source Verification.

| № | Название | ID | Содержание / примечание |
| --- | --- | --- | --- |
| 1 | Техническая спецификация языка Cyrastra v1.0 | 73184 | Базовая концепция: performance-first, static typing, ownership/borrowing, Smart Passing, Cyrastra IR, LLVM backend, generics, Traits, Result/Option, async/await, modules, CLI. |
| 2 | Lexer & Parser Specification v0.1 | 84621 | Лексер, токены, грамматика, parser, AST. Использовать пользовательскую редакцию как исходную. |
| 3 | Semantic Analysis Specification v0.1 | 59317 | Type checking/inference, Trait resolution, ownership checking, semantic validation. |
| 4 | Cyrastra IR Specification v0.1 | 61482 | Собственный промежуточный IR и независимость frontend от backend. |
| 5 | Runtime Specification v0.1 | 83164 | Runtime execution model, memory, tasks и системные ресурсы. |
| 6 | Standard Library Specification v0.1 | 93618 | Стандартная библиотека. |
| 7 | Package Manager & Build System Specification v0.1 | 59274 | Пакеты, зависимости, lock-файл, сборка и CLI. |
| 8 | Diagnostics & Error Handling Specification v0.2 | 68421 | Диагностика, ошибки и обработка ошибок. |
| 9 | Testing & Quality Assurance Specification v0.1 | 75291 | Тестирование языка, компилятора и качества. |
| 10 | Debugger & Profiling Specification v0.1 | 82741 | Отладчик, профилирование и runtime-инспекция. |
| 11 | IDE & Language Server Specification v0.1 | 41963 | IDE, LSP, навигация и диагностика. |
| 12 | Security & Safety Specification v0.1 | 58326 | Безопасность языка, runtime и инструментов; ID требует проверки на дубликат. |
| 13 | Cross-Platform & ABI Specification v0.1 | 62481 | Платформенная совместимость и ABI. |
| 14 | Compiler Optimization Specification v0.1 | 73519 | Оптимизации frontend/backend и code generation. |
| 15 | FFI & Native Interoperability Specification v0.1 | 72539 | FFI и взаимодействие с нативными библиотеками. |
| 16 | Compiler Validation & Testing Infrastructure Specification v0.1 | 85317 | Инфраструктура валидации компилятора. |
| 17 | Cyrastra Compatibility & Versioning Specification v0.1 | 64827 | Совместимость и версионирование. |
| 18 | Cyrastra Build & Deployment Specification v0.1 | — | Предложен; WritingBlock не подтверждён. |
| 19 | Cyrastra Bridge & Foreign Language Compatibility Specification v0.1 | 48216 | Native Binding, Source Translation, Compatibility Runtime; мосты C/C++/Python/Rust/Java/C#/JavaScript; bridge.toml. |
| 20 | Cyrastra Plugin System Specification v0.1 | 59283 | Compiler/Bridge/Build/IDE/Runtime/Tooling plugins; Native/Wasm/Out-of-Process. |
| 21 | Cyrastra GUI & Application Framework Specification v0.1 | 63815 | Application, Window, Widgets, Layout, Styling, Events, Rendering, Graphics, Accessibility, Localization. |
| 22 | Cyrastra UI Markup Language Specification v0.1 | 71386 | .cyui, UI AST/IR/Tree, components, layout, bindings, conditional rendering, resources, .cystyle, hot reload. |
| 23 | Cyrastra GUI Designer Specification v0.1 | 86429 | Visual Canvas, hierarchy, property/layout/style/binding/event editors, preview, code/visual sync. |
| 24 | Cyrastra Architecture Consistency Audit v0.1 | 92741 | Предварительный аудит CA-001…CA-015; не построчная проверка оригиналов. |
| 25 | Cyrastra Type Semantics Specification v0.1 | 74629 | Числа, overflow, Float/IEEE 754, Bool/Char/String, коллекции, struct/class/enum, Option/Result, dynamic, SIMD. |
| 26 | Cyrastra Control Flow & Execution Semantics Specification v0.1 | 81537 | Порядок вычисления, scopes, if/match, циклы, return, defer, panic, async/await, closures, CFG. |
| 27 | Cyrastra Ownership & Lifetime Semantics Specification v0.1 | 52941 | Owned/Move/Copy, borrowing, lifetime, Shared/Weak/AtomicShared, Managed, Pointer/Unsafe, Drop, closures, async. |
| 28 | Cyrastra Concurrency & Memory Model Specification v0.1 | — | Первоначальный документ неполон; ID не подтверждён. |
| 29 | Concurrency & Memory Model — дополнительные разделы 7–17 | 46291 | Send/Sync, synchronization, ordering, channels, Thread/Task, cancellation, runtime/backend. |
| 30 | Cyrastra FFI Concurrency & Thread Safety Specification v0.1 | 58314 | FFI thread safety; полный текст не подтверждён. |
| 31 | Cyrastra Architecture Consistency Audit v0.2 | 92741 | Предварительные гипотезы CA-016…CA-035; не доказанные противоречия. |
| 32 | Cyrastra Concurrency–FFI Integration Specification v0.1 | 73916 | Внешние потоки, RuntimeContext, FFI ownership, callbacks, synchronization, scheduler, errors. |
| 33 | Cyrastra Concurrency–FFI Integration Decision Record v0.1 | 82643 | Предлагаемые решения CFI-001…008; статус Proposed. |
| 34 | Cyrastra Ownership–Concurrency–Runtime–FFI Compatibility Matrix v0.1 | 64183 | Матрица четырёх подсистем, GAP-001…010; Draft. |
| 35 | Cyrastra Send & Sync Semantics Specification v0.1 | 74826 | Send/Sync, auto traits, negative impl, unsafe impl, ownership, closures, async, FFI. |
| 36 | Cyrastra Atomic Operations & Memory Ordering Specification v0.1 | 39175 | Atomics, memory model, Relaxed/Acquire/Release/AcqRel/SeqCst, LLVM mapping. |
| 37 | Cyrastra Synchronization Primitives Specification v0.1 | 56382 | Mutex, AsyncMutex, RwLock, Semaphore, ConditionVariable, Barrier, Once, guards. |
| 38 | Cyrastra Channels & Message Passing Specification v0.1 | 68427 | Channels, bounded/unbounded, sync/async, MPSC/SPMC/MPMC, backpressure, select. |
| 39 | Cyrastra Task Groups & Structured Concurrency Specification v0.1 | 59216 | TaskGroup/Scope/Handle, cancellation, supervision, failure policies, shutdown. |
| 40 | Cyrastra Threading & Scheduler Specification v0.1 | 73582 | Thread, ThreadPool, Scheduler, executors, work stealing, timers, affinity. |
| 41 | Cyrastra Runtime Architecture & Lifecycle Specification v0.2 | 63842 | Runtime instances, lifecycle, scheduler, memory, cancellation, FFI, diagnostics. |
| 42 | Cyrastra Runtime API & Standard Library Integration Specification v0.1 | 49271 | Runtime, Task, Thread, Executor, cancellation, synchronization, channels, timers. |
| 43 | Cyrastra Runtime ABI & Internal Interface Specification v0.1 | 57420 | Internal ABI, calling convention, layout, mangling, Drop, error/panic/async ABI. |
| 44 | Cyrastra Runtime Bootstrap & Process Lifecycle Specification v0.1 | 68135 | Runtime bootstrap и жизненный цикл процесса. |
| 45 | Cyrastra Process & Environment API Specification v0.1 | 68435 | Process API и environment variables. |
| 46 | Cyrastra Filesystem & Path Semantics Specification v0.1 | 59248 | Filesystem API и семантика путей. |
| 47 | Cyrastra Memory-Mapped Files & Virtual Memory API Specification v0.1 | 73952 | Memory mapping и virtual memory. |
| 48 | Cyrastra Memory Manager & Allocation Strategy Specification v0.1 | 82615 | Memory manager и стратегии аллокации. |
| 49 | Cyrastra Memory Safety & Runtime Verification Specification v0.1 | 85362 | Memory safety и runtime verification. |
| 50 | Cyrastra Memory Model & Pointer Provenance Specification v0.1 | 93642 | Memory model и pointer provenance. |
| 51 | Cyrastra Unsafe Code & Safety Contracts Specification v0.1 | 47291 | Unsafe code и safety contracts. |
| 52 | Cyrastra Memory Testing & Sanitizer Integration Specification v0.1 | 59382 | ASan/TSan/UBSan/LSan/MSan, fuzzing, CI, instrumentation. |
| 53 | Cyrastra Runtime Diagnostics & Crash Reporting Specification v0.1 | 61847 | Runtime errors, stack traces, panic, crash reports, async traces, privacy. |
| 54 | Cyrastra Logging & Observability Specification v0.1 | 72416 | Structured logging, metrics, tracing, OpenTelemetry, sampling. |
| 55 | Cyrastra Configuration & Environment Management Specification v0.1 | 83519 | Config formats/sources/schema, profiles, secrets, reload, remote config. |
| 56 | Cyrastra Application Lifecycle & Service Management Specification v0.1 | 58371 | Application lifecycle, ServiceRegistry, dependency graph, shutdown, health. |
| 57 | Cyrastra Architecture Master Specification v0.1 | 59364 | Сводная архитектура compiler/type/ownership/runtime/build/FFI/GUI/tooling; не построчная консолидация. |
| 58 | Cyrastra Application Hosting & Multi-Instance Runtime Specification v0.1 | 62741 | ApplicationHost/Instance, runtime isolation, resource domains, failure isolation. |
| 59 | Cyrastra Incremental Compilation & Build Cache Specification v0.1 | 91462 | Dependency graph, fingerprints, stage cache, invalidation, remote cache. |
| 60 | Cyrastra Linker & Binary Artifact Model Specification v0.1 | 83619 | Object files, libraries, executable/WASM, symbols, relocations, LTO. |
| 61 | Cyrastra Dynamic Library Loading & Module Runtime Specification v0.1 | 59238 | Dynamic loading, Module Manager/Loader, ABI validation, handles, lifecycle. |
| 62 | Cyrastra Hot Reload & Live Code Update Specification v0.1 | 73928 | Resource/UI/code reload, generations, quiescence, migration, rollback. |
| 63 | Cyrastra Workspace & Monorepo Management Specification v0.1 | 83527 | Workspace manifest, members, dependencies, shared lock, profiles, tests. |
| 64 | Cyrastra Build Orchestration & Task Graph Specification v0.1 | 92753 | Build DAG, task scheduler/executor, fingerprints, cache, cancellation, retry. |
| 65 | Cyrastra Build Reproducibility & Deterministic Compilation Specification v0.1 | 58319 | Reproducibility levels, deterministic stages, hashes, provenance, attestation. |
| 66 | Cyrastra Compiler Toolchain Management Specification v0.1 | 49263 | Toolchain discovery/install/version resolution, LLVM/linker/SDK management. |
| 67 | Cyrastra SDK & Platform Toolchain Integration Specification v0.1 | 62841 | SDK/sysroot/headers/system libs, platform providers and cross-compilation. |
| 68 | Cyrastra Platform Capabilities & Feature Detection Specification v0.1 | 73915 | CPU/SIMD/atomic/OS/graphics/audio/network/storage capability detection. |
| 69 | Cyrastra Hardware Abstraction Layer (HAL) Specification v0.1 | 82736 | CPU/Memory/Timer/Atomic/Device/Graphics/Audio/Storage/Power/Platform HAL. |
| 70 | Cyrastra Project Status & Architecture Gap Analysis Audit v0.1 | 93617 | Инвентаризация Documented/Partial/Draft/Open/Missing/Not Implemented; P0/P1/P2. |
| 71 | Cyrastra Architecture Decision Consolidation Specification v0.1 | 49286 | ADR registry, статусы решений, authority, conflict resolution, traceability. |
| 72 | Cyrastra Language Grammar Completion Specification v0.1 | 58326 | Полная grammar model; есть известные вопросы await/spawn, blocks, generics и patterns. |
| 73 | Cyrastra Type Inference & Trait Resolution Specification v0.1 | 72941 | Type variables, constraints, unification, generic inference, coherence, overloads. |
| 74 | Cyrastra Smart Passing Formal Semantics Specification v0.1 | 85371 | Semantic/Physical Passing, ABI strategies, ownership/lifetime preservation, escape analysis. |
| 75 | Cyrastra Calling Convention & Function ABI Specification v0.1 | 93651 | ABI profiles, argument/return passing, aggregates, stack frames, mangling, LLVM. |
| 76 | Cyrastra Type Layout & Data Representation Specification v0.1 | 62839 | Primitive/aggregate layout, alignment, enums, strings, collections, Option/Result. |
| 77 | Cyrastra Struct, Class & Object Model Specification v0.1 | 59271 | Struct value semantics, Class identity, methods, constructors, Drop, composition. |
| 78 | Cyrastra Constructors & Initialization Semantics Specification v0.1 | 73951 | init, field initialization, constructor delegation, partial init, factories. |
| 79 | Cyrastra Methods, Receivers & Method Dispatch Specification v0.1 | 82641 | Receiver modes, method resolution, static/dynamic dispatch, Trait methods. |
| 80 | Cyrastra Trait Objects & Dynamic Dispatch Specification v0.1 | 48162 | Fat pointers, VTables, Object Safety, type erasure, up/downcast, async traits. |
| 81 | Cyrastra Trait Composition & Supertrait Semantics Specification v0.1 | 59382 | Supertraits, composition, method/default conflicts, associated types, upcasting. |
| 82 | Cyrastra Trait Implementation & Coherence Rules Specification v0.1 | 73825 | Implement validation, generic/blanket impls, Orphan Rules, overlap/coherence. |
| 83 | Cyrastra Place Model & Borrow Checking IR Contract Specification v0.1 | 94110 | Place roots/projections, overlap, initialization/move states, borrow records, CFG integration, Drop obligations, verifier, diagnostics CYR5101–CYR5112. Полный текст: требуется сверка оригинала перед verbatim-консолидацией. |
| 84 | Cyrastra Typed AST & Frontend Intermediate Representation Specification v0.1 | 94111 | AST/Resolved AST/Typed AST, symbol/type metadata, desugaring, CFG/place/ownership/drop metadata, source provenance. Полный текст: требуется сверка оригинала перед verbatim-консолидацией. |
| 85 | Cyrastra Frontend Pass Manager & Semantic Pipeline Specification v0.1 | 94112 | Pass dependency graph, analysis manager, preservation/invalidation, scheduling, parallel/incremental execution, diagnostics. Полный текст: требуется сверка оригинала перед verbatim-консолидацией. |
| 86 | Cyrastra Compiler Context, Compilation Session & Multi-Project Compilation Specification v0.1 | 94113 | Compiler instance, compilation sessions, workspace/module context, snapshots, multi-target/concurrent compilation and cancellation. Полный текст: требуется сверка оригинала перед verbatim-консолидацией. |
| 87 | Cyrastra Frontend Pipeline Conformance & Verification Specification v0.1 | 94114 | Unit/pass/stage/integration/E2E tests, cross-pass consistency, differential/property/fuzz/regression testing. Полный текст: требуется сверка оригинала перед verbatim-консолидацией. |
| 88 | Cyrastra Frontend–IR Boundary & Lowering Contract Specification v0.1 | 94115 | Frontend/IR boundary, lowering of types, symbols, control flow, ownership, lifetime, Drop, calls, generics, traits and async. Полный текст: требуется сверка оригинала перед verbatim-консолидацией. |
| 89 | Cyrastra IR Core Instruction Set & Value Model Specification v0.1 | 94116 | SSA values, block arguments, instruction/terminator model, arithmetic, memory, aggregate, call, ownership and runtime operations. Полный текст: требуется сверка оригинала перед verbatim-консолидацией. |
| 90 | Cyrastra IR Memory, Addressing & Pointer Semantics Specification v0.1 | 94117 | Memory objects, load/store, pointer provenance, address spaces, alignment, aliasing, lifetime, atomic/volatile and FFI memory. Полный текст: требуется сверка оригинала перед verbatim-консолидацией. |
| 91 | Cyrastra IR Control Flow Graph & Dominance Analysis Specification v0.1 | 94118 | CFG, edges, reachability, dominators, dominance frontier, post-dominators, loops, control dependence and incremental analysis. Полный текст: требуется сверка оригинала перед verbatim-консолидацией. |
| 92 | Cyrastra IR Optimization Framework & Pass Manager Specification v0.1 | 94119 | Optimization passes, analysis preservation, O0/O1/O2/O3/Os/Oz/Ofast, LTO, PGO, parallel and incremental optimization. Полный текст: требуется сверка оригинала перед verbatim-консолидацией. |
| 93 | Cyrastra IR Alias Analysis & Memory Dependence Specification v0.1 | 94120 | Alias result model, memory regions, ownership-based aliasing, effects, Memory SSA, dependence graph, interprocedural and loop analysis. Полный текст: требуется сверка оригинала перед verbatim-консолидацией. |
| 94 | Cyrastra IR Type System & Layout Semantics Specification v0.1 | 94121 | IR type registry, primitive/aggregate/struct/class/enum/array/tuple/Option/Result/SIMD layout, alignment, target data layout and LLVM mapping. Полный текст: требуется сверка оригинала перед verbatim-консолидацией. |
| 95 | Cyrastra IR Calling Convention & Function ABI Specification v0.1 | 94122 | Function ABI, semantic/physical parameter modes, parameter/return classification, hidden parameters, Smart Passing, FFI and LLVM mapping. Полный текст: требуется сверка оригинала перед verbatim-консолидацией. |
| 96 | Cyrastra IR Instruction Selection & Machine Code Generation Specification v0.1 | 94123 | Backend interface, target machine model, instruction selection/legalization, Machine IR, register allocation, stack frames and object emission. Полный текст: требуется сверка оригинала перед verbatim-консолидацией. |
| 97 | Cyrastra Linker, Symbol Resolution & Binary Linking Specification v0.1 | 94101 | Object files, symbols, mangling, static/dynamic linking, relocations, LTO, platform formats and binary validation. |
| 98 | Cyrastra Executable Format, Runtime Bootstrap & Program Startup Specification v0.1 | 94102 | Entry point, process context, Runtime bootstrap, initialization phases, main/async main, shutdown and exit codes. |
| 99 | Cyrastra Binary Format & Artifact Metadata Specification v0.1 | 94103 | Binary header, metadata sections, target/ABI/dependencies, Build ID, integrity, debug references and inspection API. |
| 100 | Cyrastra Runtime Loader & Dynamic Module Loading Specification v0.1 | 94104 | Module lifecycle, discovery, validation, dependency/symbol resolution, reference tracking, safe unloading and plugin integration. |
| 101 | Cyrastra Module System & Runtime Reflection Specification v0.1 | 94105 | Namespaces, imports/exports, module interfaces, RTTI, type identity, field/method/generic/trait reflection and reload safety. |

# 15. План дальнейшей редакции

1. Перенести полные исходные тексты WritingBlock в соответствующие разделы, сохраняя исходные формулировки.
1. Сверить дубли ID и определить канонические редакции.
1. Свести неполную Concurrency & Memory Model и дополнительные разделы 7–17 в единый документ.
1. Провести cross-document consistency audit по грамматике, ownership, traits, ABI, runtime и build.
1. Присвоить каждому решению Proposed / Accepted / Implemented / Verified / Rejected / Superseded.
1. Для Accepted решений добавить rationale, affected specifications и conformance tests.
1. Вести changelog каждой редакции мастер-документа.

# 16. Generic Constraints & Where Clauses Semantics

Cyrastra Generic Constraints & Where Clauses Semantics Specification v0.1 — Draft / Proposed. Этот раздел добавлен в мастер-документ как проект спецификации. Он не считается утверждённым до отдельного решения.

## 16.1 Назначение

Раздел определяет ограничения Generic Parameters, синтаксис where clauses, проверку Trait Bounds, композицию ограничений и взаимодействие с Type Inference, Trait Resolution, Coherence и Monomorphization.

## 16.2 Базовый синтаксис

function draw<T>(value: T) where T: Drawable { ... }

implement Serializable for Container<T> where T: Serializable { ... }

function compare<T, U>(left: T, right: U) where T: Comparable, U: Comparable { ... }

function process<T>(value: T) where T: Readable + Send + Sync { ... }

## 16.3 Виды ограничений

- Trait Bound: T: Drawable — тип должен реализовывать Trait.
- Multiple Trait Bounds: T: Readable + Serializable — должны выполняться все требования.
- Associated Type Constraint: T: Iterator<Item = Int> — связанный тип фиксируется или ограничивается.
- Lifetime Constraint: ссылка должна удовлетворять требуемому lifetime; точный синтаксис требует согласования с Ownership & Lifetime.
- Type Equality Constraint: два типа должны совпадать согласно правилам type identity.
- Const/Value Constraint: ограничения generic-констант допускаются только после определения const generics.

## 16.4 Размещение where clause

Where clause может располагаться после списка параметров функции, после возвращаемого типа либо в конце заголовка Trait Implementation. Для v1.0 рекомендуется единое место: после списка параметров и перед телом объявления. Альтернативные позиции не должны поддерживаться одновременно без необходимости.

## 16.5 Логика проверки

1. Построить набор Generic Parameters и их declared bounds.
1. Нормализовать ограничения к внутреннему Constraint Set.
1. Подставить известные Generic Arguments.
1. Разрешить Trait Bounds через Trait Resolution.
1. Проверить Associated Type и Type Equality Constraints.
1. Обнаружить противоречивые или циклические ограничения.
1. Сформировать диагностические сообщения с цепочкой доказательства.

## 16.6 Композиция ограничений

Ограничения из объявления Generic Type, Trait, метода и конкретного вызова объединяются. Повторяющиеся эквивалентные ограничения дедуплицируются. Противоречащие ограничения должны приводить к диагностике, а не к выбору одного из них по порядку объявления.

## 16.7 Inference и Trait Resolution

Вывод Generic Arguments может использовать контекст типов и сигнатуры, но не должен обходить ограничения. Если несколько наборов Generic Arguments или реализаций остаются допустимыми, компилятор сообщает неоднозначность. Constraint Solver должен быть детерминированным и иметь ограничение ресурсов.

## 16.8 Monomorphization

Generic specialization выполняется после проверки ограничений и разрешения необходимых Traits. Ключ кэша специализации должен учитывать идентичность Generic Arguments и значимые разрешённые ограничения. Изменение публичных bounds может инвалидировать зависимые специализации.

## 16.9 Диагностика

- UnsatisfiedTraitBound — тип не удовлетворяет Trait Bound.
- AssociatedTypeMismatch — несовместимый Associated Type.
- ConflictingConstraints — ограничения противоречат друг другу.
- AmbiguousConstraintResolution — ограничение разрешается неоднозначно.
- RecursiveConstraint — обнаружена циклическая зависимость.
- UnsupportedConstraintForm — форма ограничения не поддерживается текущей версией.

## 16.10 Открытые решения

| ID | Вопрос | Статус |
| --- | --- | --- |
| GCW-001 | Окончательное положение where clause в объявлениях | Proposed |
| GCW-002 | Lifetime bounds в общей грамматике | Open |
| GCW-003 | Поддержка const/value constraints | Open |
| GCW-004 | Синтаксис Associated Type equality | Proposed |
| GCW-005 | Нормализация и дедупликация constraints | Proposed |
| GCW-006 | Правила отрицательных/negative bounds | Open |
| GCW-007 | Алгоритм разрешения циклических constraints | Open |
| GCW-008 | Ограничения глубины и ресурсов solver | Proposed |
| GCW-009 | Влияние изменения bounds на SemVer | Open |
| GCW-010 | Кэширование результатов constraint solving | Proposed |

## 16.11 Критерии готовности

Нужно утвердить грамматику where clauses, модель Constraint Set, правила композиции, Trait/Associated Type resolution, диагностики, ограничения solver и тесты на успешные, конфликтующие, циклические и неоднозначные ограничения.

## 16.12 Связанные документы

Type Inference & Trait Resolution; Trait Implementation & Coherence Rules; Type Semantics; Language Grammar Completion; Ownership & Lifetime Semantics; Incremental Compilation & Build Cache.

# 17. Changelog мастер-документа

- v0.1 — создана первичная сводная редакция; включён реестр 82 известных записей и архитектурное резюме.
- v0.2 — добавлен раздел Generic Constraints & Where Clauses Semantics; статус Draft / Proposed; зафиксированы открытые решения GCW-001…GCW-010.

# 18. Trait Implementation & Coherence Rules

Cyrastra Trait Implementation & Coherence Rules Specification v0.1 — Draft / Proposed. Раздел описывает правила объявления implement, применимость реализаций, coherence и разрешение конфликтов. Он дополняет Trait Objects, Trait Composition и Generic Constraints, но не заменяет их.

## 18.1 Назначение и область действия

Система должна гарантировать, что для одной пары (Trait, Target Type) в заданном контексте не возникает непредсказуемого выбора нескольких несовместимых реализаций. Проверка выполняется компилятором до monomorphization. Coherence является свойством набора объявленных реализаций, а не runtime-диспетчеризацией.

## 18.2 Базовая форма реализации

implement Display for Player { ... }

implement<T> Serializable for Array<T> where T: Serializable { ... }

implement<T> Container<T> for MyContainer<T> where T: Clone { ... }

Точная EBNF-форма generic implement должна быть унифицирована с Language Grammar Completion. Примеры выше иллюстрируют намерение, но не утверждают окончательный порядок generic-параметров.

## 18.3 Место объявления и владение реализацией

Предлагается Orphan Rule: реализация допустима, если текущий пакет владеет либо Trait, либо Target Type. Реализация Trait из стороннего пакета для стороннего типа запрещена. Под «владением» понимается пакет, в котором объявлен соответствующий Trait или тип, а не пакет, который лишь импортирует его.

Для составных типов и generic-типов правило должно проверять номинального владельца типа. Наличие локального generic-параметра само по себе не должно автоматически разрешать реализацию для чужого внешнего типа.

## 18.4 Overlap и пересечение реализаций

Две реализации потенциально пересекаются, если существует допустимая подстановка типов, при которой обе применимы к одной и той же паре Trait и Target Type. В первой версии рекомендуется запрещать любое такое пересечение, кроме случаев, которые явно разрешены отдельным принятым решением.

Проверка должна учитывать generic-параметры, where constraints, associated type bindings и ограничения типов. Если компилятор не может доказать непересечение, реализация считается потенциально конфликтующей и отклоняется.

## 18.5 Blanket Implementations

Blanket implementation — реализация, применимая к семейству типов, например `implement<T> Printable for T where T: Display`. Такие реализации удобны, но могут перекрывать конкретные реализации и создавать нестабильность при добавлении новых Traits.

Для v1.0 предлагается разрешать blanket implementations только при прохождении обычной coherence-проверки. Специальное правило «конкретная реализация имеет приоритет над blanket» не вводится без отдельного решения о specialization.

## 18.6 Specialization

Specialization позволяет более конкретной реализации перекрывать более общую. Она усложняет coherence, type inference, инкрементальную компиляцию и стабильность API. Для первой версии предлагается считать specialization неподдерживаемой. Пересекающиеся реализации отклоняются, даже если одна выглядит более конкретной.

## 18.7 Negative Implementations

Negative implementation выражает, что тип не реализует Trait, например `implement !Send for LocalHandle`. Поддержка negative impl требует отдельной модели логики ограничений и проверки того, что отрицательное утверждение не конфликтует с положительными или автоматически выводимыми реализациями.

До принятия отдельного решения negative implementations не должны считаться частью обязательного минимального ядра v1.0. Существующее обсуждение `!Send`/`!Sync` сохраняется как Proposed и требует согласования с Send & Sync Semantics.

## 18.8 Auto Traits и производные реализации

Автоматически выводимые Traits (например, Send/Sync) должны иметь явно определённые структурные правила. Пользовательская implement не должна незаметно отменять или подменять auto-trait вывод. Для каждого auto Trait необходимо определить: состав полей, обработку generic-параметров, исключения, unsafe ручную реализацию и диагностики.

## 18.9 Associated Types и методы

Реализация обязана удовлетворять всем обязательным методам Trait и всем обязательным Associated Type. Default Methods могут быть опущены. Associated Type Bindings должны быть однозначными в рамках выбранной реализации. Конфликты имён и несовместимые сигнатуры диагностируются до генерации кода.

## 18.10 Coherence и динамическая диспетчеризация

Coherence определяет корректность выбора реализации на этапе компиляции. Trait Object/VTable определяет способ вызова уже выбранного набора методов во время выполнения. Наличие динамического dispatch не отменяет coherence-проверку исходной реализации.

## 18.11 Влияние на пакетную совместимость

Добавление новой реализации Trait для публичного типа может изменить доступность методов и разрешение вызовов в зависимых пакетах. Поэтому изменения публичных implement должны учитываться при вычислении interface fingerprint, incremental build invalidation и SemVer. Точная классификация breaking/non-breaking изменений остаётся открытой.

## 18.12 Диагностики

- OrphanImplementation — реализация объявлена пакетом, не владеющим Trait или Target Type.
- OverlappingImplementations — две реализации могут применяться к одной паре Trait/Type.
- UnresolvedImplementation — ограничения реализации не могут быть доказаны.
- MissingTraitMember — отсутствует обязательный метод или Associated Type.
- ConflictingAssociatedType — Associated Type задан несовместимо.
- UnsupportedSpecialization — реализация использует неподдерживаемую specialization.
- AutoTraitConflict — пользовательская реализация конфликтует с auto-trait правилами.

## 18.13 Открытые решения

| ID | Вопрос | Статус |
| --- | --- | --- |
| TIC-001 | Точная формулировка Orphan Rule для generic и составных типов | Open |
| TIC-002 | Разрешать ли local type внутри внешнего generic-типа для Orphan Rule | Open |
| TIC-003 | Алгоритм доказательства непересечения реализаций | Proposed |
| TIC-004 | Допустимый набор ограничений where при overlap checking | Open |
| TIC-005 | Blanket implementation policy для v1.0 | Proposed |
| TIC-006 | Отложить ли specialization за пределы v1.0 | Proposed |
| TIC-007 | Формальная семантика negative implementations | Open |
| TIC-008 | Правила auto-trait derivation и ручного override | Open |
| TIC-009 | Порядок проверки Associated Types и default methods | Proposed |
| TIC-010 | SemVer-классификация добавления публичной implement | Open |
| TIC-011 | Coherence между пакетами, workspace и версиями зависимостей | Open |
| TIC-012 | Детерминизм выбора реализации и диагностик | Proposed |

## 18.14 Критерии готовности

- Orphan Rule формализовано для локальных, внешних, generic и составных типов.
- Overlap checker имеет детерминированный алгоритм и ограничение ресурсов.
- Blanket implementations и specialization имеют однозначную политику.
- Negative impl и auto Traits согласованы с Send/Sync.
- Associated Types, методы и default methods проверяются единообразно.
- Добавлены conformance tests для конфликтов, generic bounds и межпакетных сценариев.

## 18.15 Связанные разделы

Type Inference & Trait Resolution; Generic Constraints & Where Clauses; Trait Objects & Dynamic Dispatch; Trait Composition & Supertrait Semantics; Send & Sync Semantics; Compatibility & Versioning; Incremental Compilation & Build Cache; Language Grammar Completion.

# 19. Обновление реестра и changelog

В мастер-документ добавлена новая спецификация: Cyrastra Trait Implementation & Coherence Rules Specification v0.1, Draft / Proposed. Реестр исходных документов в разделе 14 пока сохраняет исторический состав; новый раздел зарегистрирован здесь как дополнение v0.3.

v0.3 — добавлен раздел 18: Orphan Rules, overlap checking, blanket implementations, specialization policy, negative implementations, auto Traits, Associated Types, diagnostics и решения TIC-001…TIC-012.

# 20. Trait Composition & Supertrait Semantics

Cyrastra Trait Composition & Supertrait Semantics Specification v0.1 — Draft / Proposed. Раздел описывает композицию Traits, обязательные supertrait-зависимости, разрешение методов и взаимодействие с Trait Objects, Generic Constraints и Coherence.

## 20.1 Назначение и базовая модель

Trait задаёт набор требований к типу: методы, associated types, associated constants и supertraits. Композиция позволяет строить более специализированные контракты из нескольких базовых Traits без наследования классов и без изменения модели Struct/Class.

Supertrait — Trait, который должен быть реализован для типа прежде, чем тип сможет реализовать зависимый Trait. Требование транзитивно: если A требует B, а B требует C, реализация A требует также доказанной реализации B и C.

## 20.2 Предлагаемый синтаксис

trait Printable { function print(self) }

trait Serializable: Printable { function serialize(self) returns String }

trait ReadWrite: Readable + Writable { }

trait Repository<T>: Send + Sync { function load(self, id: Int) returns Option<T> }

Синтаксис `trait Child: ParentA + ParentB` предлагается как единая форма объявления supertraits. Пустое тело допустимо для composite Trait, если оно только объединяет требования.

## 20.3 Требования Supertrait

- Реализация зависимого Trait допустима только при доказанной реализации каждого прямого supertrait.
- Транзитивные требования вычисляются по графу зависимостей.
- Повторяющиеся supertraits дедуплицируются по идентичности Trait и совместимости generic arguments.
- Циклическая зависимость supertraits запрещена.
- Generic supertrait requirements должны сохранять ограничения параметров и associated type bindings.
- Доступность supertrait должна проверяться с учётом видимости и границ пакета.

## 20.4 Композиция нескольких Traits

Composite Trait может объединять несколько Traits. Тип, реализующий composite Trait, обязан удовлетворять всем включённым требованиям. Композиция не должна автоматически создавать отдельные реализации исходных Traits: наличие реализации composite Trait доказывает требования только в пределах формально объявленной модели и не подменяет отдельные impl-записи без принятого правила.

Для v1.0 рекомендуется трактовать композицию как логическое объединение контрактов, а не как синтез новых методов или автоматическое создание дополнительных Trait Implementations.

## 20.5 Конфликты методов и Associated Items

- Если два supertraits объявляют методы с одинаковым именем, разрешение должно учитывать сигнатуры и источник требования.
- Одинаковое имя при несовместимых сигнатурах не должно разрешаться случайным выбором.
- Если сигнатуры совместимы, но default implementations различаются, требуется явное правило выбора или явное переопределение.
- Associated Types с одинаковым именем должны быть совместимы; несовместимые ограничения приводят к диагностике.
- Associated Constants подчиняются аналогичным правилам совместимости и неоднозначности.

## 20.6 Переопределение и разрешение неоднозначностей

Предлагается требовать явное переопределение метода в реализации дочернего Trait либо в конкретной implement, если несколько унаследованных default methods остаются неоднозначными. Не следует вводить неявный приоритет по порядку перечисления supertraits.

Qualified Trait Syntax может использоваться для явного обращения к реализации конкретного Trait. Его точная форма должна быть согласована с общей грамматикой выражений и Method Resolution.

## 20.7 Generic Supertraits

Supertrait может иметь generic parameters и associated type constraints. Проверка должна сопоставлять аргументы по правилам type identity и нормализации типов. Две зависимости на один Trait с различными несовместимыми аргументами считаются конфликтом, если система не определяет отдельную модель множественных инстанциаций.

## 20.8 Trait Objects и Upcasting

Если Trait Object построен для дочернего Trait, возможность преобразования к Trait Object его supertrait может быть полезна. Такое Trait Object Upcasting допустимо только при однозначном отображении vtable и совместимой модели object safety. Механизм не должен предполагать, что layout всех vtable совпадает.

Upcasting не меняет ownership и lifetime исходного объекта. Для owned, immutable reference и mutable reference форм должны сохраняться соответствующие правила владения и заимствования.

## 20.9 Coherence и реализация композиции

Композиция не отменяет Orphan Rules и overlap checking. Реализация дочернего Trait должна проверяться вместе с supertrait requirements. Автоматическое порождение impl для каждого supertrait не допускается по умолчанию, чтобы избежать скрытых конфликтов и неожиданных изменений coherence.

## 20.10 Диагностики

- MissingSupertraitImplementation — отсутствует реализация обязательного supertrait.
- CyclicSupertraitDependency — обнаружен цикл в графе supertraits.
- ConflictingSupertraitArguments — один Trait требуется с несовместимыми generic arguments.
- AmbiguousDefaultMethod — несколько default implementations подходят одинаково.
- IncompatibleAssociatedItem — associated type или constant несовместим с другим требованием.
- InvalidTraitObjectUpcast — преобразование к supertrait object невозможно или неоднозначно.
- SupertraitVisibilityViolation — обязательный Trait недоступен в текущем контексте.

## 20.11 Открытые решения

| ID | Вопрос | Статус |
| --- | --- | --- |
| TCS-001 | Окончательная грамматика объявления supertraits | Proposed |
| TCS-002 | Разрешать ли пустые composite Traits | Proposed |
| TCS-003 | Формальная модель транзитивного вывода supertrait bounds | Open |
| TCS-004 | Правила дедупликации generic supertraits | Open |
| TCS-005 | Разрешение конфликтующих default methods | Proposed |
| TCS-006 | Qualified Trait Syntax для явного выбора метода | Open |
| TCS-007 | Совместимость Associated Types и Constants из нескольких Traits | Open |
| TCS-008 | Поддержка множественных инстанциаций одного generic Trait | Open |
| TCS-009 | Правила Trait Object Upcasting и vtable mapping | Open |
| TCS-010 | Влияние supertrait changes на ABI и SemVer | Open |
| TCS-011 | Автоматическое доказательство supertrait requirements | Proposed |
| TCS-012 | Порядок диагностики при нескольких нарушенных требованиях | Proposed |

## 20.12 Критерии готовности

- Грамматика supertraits согласована с Lexer, Parser и Language Grammar Completion.
- Граф supertrait dependencies проверяется на циклы и детерминированно нормализуется.
- Generic constraints и associated type bindings разрешаются однозначно.
- Конфликты методов и default implementations имеют формальные правила.
- Trait Object Upcasting согласован с object safety, ownership и vtable ABI.
- Coherence checker и conformance tests покрывают композицию, generic bounds и конфликты.

## 20.13 Связанные разделы

Trait Implementation & Coherence Rules; Generic Constraints & Where Clauses; Trait Objects & Dynamic Dispatch; Methods, Receivers & Method Dispatch; Type Inference & Trait Resolution; Type Layout & Data Representation; Calling Convention & Function ABI; Language Grammar Completion.

# 21. Changelog

v0.4 — добавлен раздел Trait Composition & Supertrait Semantics: supertrait graph, транзитивные требования, composite Traits, конфликты методов, generic supertraits, Trait Object Upcasting, coherence и решения TCS-001…TCS-012.

# 22. Generic Associated Types & Associated Type Semantics

Cyrastra Generic Associated Types & Associated Type Semantics Specification v0.1 — Draft / Proposed. Раздел определяет связанные типы в Traits, включая параметризованные associated types, их ограничения, проекцию типов и взаимодействие с Trait Resolution, Generics и Trait Objects.

## 22.1 Назначение и базовые понятия

Associated Type — тип, объявляемый внутри Trait и конкретизируемый реализацией Trait. Он позволяет описать тип, связанный с контрактом Trait, не добавляя отдельный generic parameter в каждую функцию, использующую этот Trait.

Generic Associated Type (GAT) — associated type, принимающий собственные параметры типов и, при отдельном утверждении const generics, значения-константы. Параметры GAT принадлежат объявлению associated type и не являются параметрами самого Trait.

## 22.2 Базовый синтаксис

trait IteratorLike { type Item function next(self: mutable reference Self) returns Option<Self::Item> }

trait Container { type Element: Display }

trait Collection { type View<T> }

trait LendingIterator { type Item<'a> where Self: 'a }

implement IteratorLike for NumberIterator { type Item = Int }

Примеры иллюстрируют возможные формы. Lifetime-параметры и точная грамматика GAT остаются открытыми и должны быть согласованы с Ownership & Lifetime и Language Grammar.

## 22.3 Объявление Associated Types

- Associated type объявляется внутри Trait с уникальным именем в пространстве associated items этого Trait.
- Реализация Trait обязана определить каждый associated type без default definition.
- Trait может задавать default associated type, если правило defaulting не создаёт неоднозначности.
- Associated type может иметь Trait bounds и where constraints.
- Associated type может ссылаться на Self, параметры Trait и другие associated types при отсутствии циклической зависимости.
- Видимость associated type следует видимости Trait и правилам экспорта API; отдельная независимая публичность требует явного решения.

## 22.4 Generic Associated Types

GAT может объявлять параметры типов. Каждая реализация должна задавать соответствующее определение, сохраняющее число, порядок и ограничения параметров. Допускается специализация определения по параметрам GAT только в рамках обычных правил type substitution; отдельная перегрузка associated type не предполагается.

Предлагается разрешать GAT с lifetime parameters после формализации lifetime model. Const parameters и value-level parameters не входят в обязательный минимум v1.0 до принятия решения о const generics.

## 22.5 Проекция Associated Types

Проекция обращается к связанному типу через Trait-qualified путь, например `<T as IteratorLike>::Item`. Сокращённая форма `T::Item` допустима только если Trait и соответствующая реализация однозначно выводятся из контекста.

Проекция должна нормализоваться после разрешения необходимой Trait Implementation. Если подходящая реализация не доказана или существует неоднозначность, компилятор выдаёт диагностику, а не угадывает тип.

## 22.6 Bounds и where constraints

Associated type может задавать bounds непосредственно в объявлении и дополнительные условия через where clause. Реализация обязана удовлетворять этим требованиям. Bounds могут включать другие Traits и equality constraints для associated types.

Ограничения, зависящие от GAT parameters, проверяются для каждой используемой инстанциации. Solver должен избегать бесконечной рекурсии при взаимных проекциях и сообщать о циклическом или неразрешимом наборе constraints.

## 22.7 Совместимость и равенство типов

- Associated type equality constraint фиксирует проекцию в конкретном контексте, например T: IteratorLike<Item = Int>.
- Сравнение проекций выполняется после нормализации, если она возможна.
- Две проекции считаются равными только при наличии доказательства type equality; совпадения имён недостаточно.
- Несовместимые определения associated type в одной реализации запрещены.
- Изменение публичного associated type может быть breaking change для зависимых пакетов и ABI.

## 22.8 Associated Types и Trait Objects

Trait Object, использующий Trait с associated types, должен фиксировать все associated types, необходимые для object-safe представления, например `dynamic reference IteratorLike<Item = Int>`. Неопределённая проекция не должна оставаться скрытым runtime-параметром без отдельной модели.

GAT могут ограничивать object safety. В первой версии предлагается считать Trait с GAT не object-safe по умолчанию, если не доказано, что используемая форма может быть безопасно представлена в VTable ABI.

## 22.9 Type Inference, Coherence и Monomorphization

Associated type projections участвуют в constraint generation и type inference. Trait Resolution должна сначала определить применимую реализацию, затем нормализовать проекцию. Coherence гарантирует отсутствие конкурирующих реализаций, способных дать разные определения одного associated type.

При monomorphization GAT инстанцируются с конкретными аргументами. Кэш специализаций должен учитывать нормализованные associated type bindings и relevant bounds.

## 22.10 Диагностики

- MissingAssociatedType — реализация не определяет обязательный associated type.
- AmbiguousAssociatedType — проекция не разрешается однозначно.
- UnresolvedAssociatedTypeProjection — реализация или необходимые bounds не доказаны.
- AssociatedTypeBoundViolation — определение не удовлетворяет объявленным bounds.
- AssociatedTypeMismatch — equality constraint не совпадает с фактическим типом.
- InvalidGATDefinition — параметры GAT не соответствуют объявлению Trait.
- GATObjectSafetyViolation — GAT несовместим с выбранной формой Trait Object.
- CyclicAssociatedTypeProjection — обнаружена циклическая нормализация проекций.

## 22.11 Открытые решения

| ID | Вопрос | Статус |
| --- | --- | --- |
| GAT-001 | Точная грамматика associated type и GAT | Open |
| GAT-002 | Поддержка lifetime parameters в GAT v1.0 | Open |
| GAT-003 | Поддержка const parameters в GAT | Open |
| GAT-004 | Синтаксис default associated types | Open |
| GAT-005 | Правила сокращённой проекции T::Item | Proposed |
| GAT-006 | Алгоритм нормализации проекций и циклические зависимости | Proposed |
| GAT-007 | Ограничения GAT для Trait Objects и object safety | Proposed |
| GAT-008 | Взаимодействие GAT с higher-ranked lifetime bounds | Open |
| GAT-009 | Влияние изменения associated types на ABI и SemVer | Open |
| GAT-010 | Порядок разрешения Trait Implementation и type projection | Proposed |
| GAT-011 | Кэширование GAT specialization и incremental invalidation | Open |
| GAT-012 | Пределы рекурсии и ресурсов при projection solving | Proposed |

## 22.12 Критерии готовности

- Грамматика associated types и GAT согласована с общей грамматикой языка.
- Определены обязательные и default associated types.
- Проекции типов нормализуются детерминированно и с ограничением ресурсов.
- Bounds и equality constraints интегрированы с Trait Resolution.
- Object safety и VTable ABI имеют формальные ограничения для GAT.
- Добавлены тесты на generic projections, неоднозначности, циклы, bounds и межпакетную совместимость.

## 22.13 Связанные разделы

Trait Composition & Supertrait Semantics; Trait Implementation & Coherence Rules; Generic Constraints & Where Clauses; Type Inference & Trait Resolution; Trait Objects & Dynamic Dispatch; Ownership & Lifetime Semantics; Type Layout & Data Representation; Calling Convention & Function ABI.

# 23. Changelog

v0.5 — добавлен раздел Generic Associated Types & Associated Type Semantics: associated type declarations, GAT, projection normalization, bounds, equality constraints, Trait Object restrictions, diagnostics и решения GAT-001…GAT-012.

# 24. Generic Functions & Monomorphization Semantics

Cyrastra Generic Functions & Monomorphization Semantics Specification v0.1 — Draft / Proposed. Раздел описывает generic-функции, вывод generic arguments, специализацию, генерацию экземпляров и интеграцию с Trait Resolution, ABI и Incremental Build.

## 24.1 Назначение

Generic function — функция, параметризованная типами и ограничениями. Компилятор проверяет её тело относительно declared constraints, а затем формирует конкретные специализации для используемых наборов аргументов типов. Базовая стратегия v1.0 предлагается как compile-time monomorphization; универсальный runtime generic dispatch не входит в обязательную модель.

## 24.2 Синтаксис и параметры

function identity<T>(value: T) returns T { return value }

function max<T>(left: T, right: T) returns T where T: Comparable { ... }

function convert<T, U>(value: T) returns U where T: ConvertTo<U> { ... }

function map<T, U>(items: Array<T>, transform: (T) => U) returns Array<U> { ... }

## 24.3 Generic Parameter Scope

- Параметры generic объявляются в заголовке функции и видимы в параметрах, return type, where clause и теле функции.
- Имена generic parameters имеют локальную область объявления и не создают глобальные типы.
- Shadowing generic parameters в вложенных объявлениях требует отдельного правила; до его утверждения рекомендуется запрещать неоднозначное повторное объявление.
- Порядок параметров фиксирован объявлением; аргументы могут выводиться из типов аргументов функции и ожидаемого типа результата.
- Частичное явное указание generic arguments допускается только после определения синтаксиса и правил inference.

## 24.4 Generic Argument Inference

Inference собирает ограничения из типов фактических аргументов, ожидаемого return type, контекста вызова и where constraints. Все источники должны быть согласованы. Компилятор не должен выбирать произвольный тип при нескольких допустимых решениях.

Если параметр не выводится однозначно, вызывающая сторона должна указать его явно либо получить диагностическую ошибку. Inference не должен использовать runtime-значения для изменения статического типа.

## 24.5 Проверка тела Generic Function

Тело проверяется один раз в generic environment относительно параметров и их constraints. Операции над T разрешены только если они гарантированы самим типом либо доказанными Traits и bounds. Конкретная специализация не должна делать допустимым тело, которое некорректно для объявленного множества типов.

## 24.6 Monomorphization

- Для каждого реально необходимого набора generic arguments компилятор формирует конкретную specialization.
- Specialization получает конкретные типы, нормализованные associated type projections и разрешённые Trait implementations.
- Неиспользуемые generic-функции не обязаны порождать машинный код, если они не нужны для экспорта, reflection или иных явно заданных механизмов.
- Рекурсивные generic-вызовы должны обнаруживать уже создаваемую specialization и ссылаться на неё, а не создавать бесконечную цепочку копий.
- Компилятор должен ограничивать глубину и число специализаций, чтобы предотвращать чрезмерное потребление ресурсов.
- Inlining и дальнейшие оптимизации выполняются отдельно и не являются частью семантики monomorphization.

## 24.7 Specialization Identity и Cache Key

Идентичность specialization должна учитывать исходную generic declaration, concrete type arguments, релевантные const arguments при их поддержке, нормализованные associated types и выбранные implementation bindings, если они влияют на сгенерированный код. Cache key должен быть детерминированным и независимым от порядка обхода графа компиляции.

## 24.8 Code Sharing и ограничения роста кода

Полная monomorphization может увеличить размер бинарного файла. Компилятор может применять безопасное объединение идентичных или эквивалентных машинных тел, если это не нарушает типовую идентичность, ABI, диагностики, отладочную информацию или поведение адресов функций.

Generic code sharing не должно менять публичную семантику и не должно предполагать, что разные типы имеют одинаковый layout или calling convention.

## 24.9 ABI, FFI и экспорт Generic Functions

Внутренний ABI может представлять специализации как отдельные concrete symbols. Экспорт generic-функции через стабильный внешний ABI требует отдельного механизма: экспорта набора специализаций, generic metadata/runtime support либо source-level bridge. Автоматически экспортировать внутреннюю generic declaration как C ABI нельзя.

## 24.10 Incremental Build и Dependency Tracking

Изменение тела generic-функции должно инвалидировать специализации, зависящие от её реализации. Изменение публичных bounds, параметров или associated type bindings может требовать пересчёта типовой проверки и specialization cache. Зависимости должны фиксировать конкретные generic arguments и resolution results.

## 24.11 Диагностики

- CannotInferGenericArgument — generic argument не выводится однозначно.
- GenericConstraintNotSatisfied — аргумент не удовлетворяет объявленным bounds.
- ConflictingGenericInference — ограничения вывода противоречат друг другу.
- RecursiveSpecialization — обнаружена неконтролируемая рекурсивная генерация специализаций.
- SpecializationLimitExceeded — превышен лимит глубины или количества специализаций.
- InvalidGenericExport — generic-функция экспортируется через неподдерживаемый ABI.
- SpecializationCacheMismatch — сохранённая специализация не соответствует текущему fingerprint.

## 24.12 Открытые решения

| ID | Вопрос | Статус |
| --- | --- | --- |
| GFM-001 | Синтаксис частичного явного указания generic arguments | Open |
| GFM-002 | Generic parameter shadowing и вложенные объявления | Open |
| GFM-003 | Вывод типов из ожидаемого return type | Proposed |
| GFM-004 | Лимиты глубины и числа специализаций | Proposed |
| GFM-005 | Стратегия code sharing между специализациями | Open |
| GFM-006 | Правила экспорта generic-функций и ABI | Open |
| GFM-007 | Ключ specialization cache и invalidation | Proposed |
| GFM-008 | Рекурсивные и взаимно рекурсивные generic-вызовы | Proposed |
| GFM-009 | Влияние compile-time evaluation на specialization | Open |
| GFM-010 | Generic closures и function values | Open |
| GFM-011 | Generic methods и generic trait methods | Open |
| GFM-012 | Детерминизм порядка генерации специализаций | Proposed |

## 24.13 Критерии готовности

- Generic environment и правила проверки generic body формализованы.
- Inference rules согласованы с Type Inference & Trait Resolution.
- Monomorphization identity, recursion handling и resource limits определены.
- Specialization cache интегрирован с Incremental Build fingerprints.
- ABI/FFI export policy определена и покрыта тестами.
- Добавлены conformance tests для inference, constraints, recursion, code sharing и cache invalidation.

## 24.14 Связанные разделы

Type Inference & Trait Resolution; Generic Constraints & Where Clauses; Generic Associated Types; Trait Implementation & Coherence; Calling Convention & Function ABI; Type Layout & Data Representation; Incremental Compilation & Build Cache; Compiler Optimization.

# 25. Project Status Review & Remaining Work

Проверка выполнена по фактическому содержимому мастер-документа v0.5 перед добавлением разделов 24–25: структуре заголовков, имеющимся таблицам, сводным описаниям и реестру. Это аудит документации и полноты архитектурного описания, а не проверка исходных WritingBlock целиком, исходного кода компилятора или работающей реализации.

## 25.1 Что уже документировано

- Ядро языка: общая архитектура компилятора, Lexer/Parser, AST, грамматика, типовая система и семантика управления потоком.
- Типы и объектная модель: числовые и составные типы, String/StringView, Struct/Class, конструкторы, методы, Traits, Trait Objects, Associated Types и GAT.
- Generics: type inference, trait resolution, where constraints, coherence, generic functions и monomorphization описаны отдельными разделами; часть решений остаётся Proposed/Open.
- Память и безопасность: ownership/lifetimes, Smart Passing, memory manager, pointer provenance, unsafe contracts, Send/Sync, atomics и sanitizers.
- Выполнение: Runtime, bootstrap, process lifecycle, tasks, threads, scheduler, structured concurrency, channels, synchronization и application hosting.
- Сборка: package/workspace, incremental build cache, build orchestration, reproducibility, linker/artifacts, dynamic loading, hot reload, toolchain и SDK.
- Интеграция: ABI/calling convention, FFI, language bridge, plugins и platform capabilities/HAL.
- Библиотеки и приложения: OS APIs, filesystem, virtual memory, serialization/data, configuration, observability, GUI, UI markup и GUI Designer.
- Инструменты качества: diagnostics, crash reporting, testing, debugger/profiling, IDE/LSP, security и compatibility/versioning.

## 25.2 Что сделано в текущем проходе

Добавлена спецификация Generic Functions & Monomorphization Semantics v0.1 (раздел 24, решения GFM-001…GFM-012). Выполнена инвентаризационная проверка содержания мастер-документа и сформирован перечень следующих работ.

## 25.3 Пробелы и задачи, требующие завершения

| Приоритет | Задача | Что требуется |
| --- | --- | --- |
| P0 | Сверить и унифицировать грамматику | Сопоставить Lexer/Parser v0.1 с Language Grammar Completion; разрешить противоречия по await, spawn, match, блоковым выражениям, generic parsing, break/return и типам. |
| P0 | Зафиксировать семантику типов | Закрыть numeric overflow/conversions, Float semantics, dynamic, tuple, Never/Void, SIMD и layout ABI. |
| P0 | Завершить ownership/lifetime | Утвердить move/copy, lifetime inference, borrow checking, partial moves, closure capture, async lifetimes и Smart Passing invariants. |
| P0 | Утвердить Core IR и lowering | Связать typed AST, ownership operations, async state machines, trait dispatch, monomorphization и backend contract в проверяемый IR pipeline. |
| P0 | Определить conformance suite | Создать исполняемые тесты для lexer/parser/type checker/borrow checker/IR/backend и критерии совместимости компилятора. |
| P1 | Закрыть Generic/Trait решения | Согласовать bounds, GAT, associated type projection, coherence, negative impl, auto traits, specialization policy и generic export. |
| P1 | Согласовать Runtime и concurrency | Свести Task/Thread/Scheduler/Runtime lifecycle, cancellation, panic propagation, synchronization и external-thread attachment. |
| P1 | Утвердить ABI/FFI | Зафиксировать layout, calling conventions, symbol mangling, error/panic boundary, callbacks, thread safety и generic export. |
| P1 | Закончить build/deployment contract | Согласовать target profiles, linker, static/dynamic dependencies, reproducibility, packaging, deployment и cross-compilation. |
| P1 | Проверить Standard Library completeness | Составить перечень обязательных модулей, API contracts, platform availability и версионирование. |
| P2 | Уточнить GUI/UI модель | Закрыть declarative syntax, binding expressions, style cascade, UI IR, designer round-trip и accessibility behavior. |
| P2 | Уточнить plugin/bridge security | Определить permission model, sandbox guarantees, trust/signing, ABI compatibility и failure isolation. |
| P2 | Свести observability/debugging | Уточнить async stack traces, symbol mapping, profiler events, tracing context и crash artifact format. |
| P2 | Проверить документацию на коллизии | Устранить дубли ID спецификаций, сверить версии, статусы и ссылки между разделами. |

## 25.4 Что нельзя считать завершённым

- Наличие спецификации не означает наличие реализации компилятора или runtime.
- Наличие сводного описания подсистемы не доказывает, что её полный API и все edge cases определены.
- Статусы Draft / Proposed / Open не являются принятыми языковыми решениями.
- Архитектурная совместимость пока подтверждена только предварительными аудитами и перекрёстными описаниями, а не полным автоматизированным conformance validation.
- Нельзя подтвердить производительность относительно C++, Rust или других языков без работающего компилятора и воспроизводимых benchmark suites.

## 25.5 Рекомендуемый порядок дальнейшей работы

1. Сначала провести отдельный Grammar & Core Semantics Resolution Pass и закрыть P0-конфликты.
1. Затем формализовать Cyrastra IR, lowering и backend conformance.
1. После этого собрать минимальный executable compiler vertical slice: source → diagnostics → typed IR → LLVM → executable.
1. Параллельно превратить спецификации в тестируемые conformance cases и зафиксировать accepted decisions.
1. Только после стабилизации ядра расширять стандартную библиотеку, GUI, plugins и дополнительные bridge.

## 25.6 Ограничения текущего аудита

Проверена редакция v0.5: 299 абзацев, 78 заголовков и 5 таблиц до внесения этого обновления. Проверка основана на содержимом этого DOCX и доступном реестре. Полные исходные тексты всех отдельных спецификаций не были построчно открыты в рамках этой проверки; поэтому список пробелов является архитектурной оценкой по имеющейся документации, а не исчерпывающим доказательством отсутствия требований.

# 26. Changelog

v0.6 — добавлен раздел 24 Generic Functions & Monomorphization Semantics (GFM-001…GFM-012); добавлен раздел 25 Project Status Review & Remaining Work с классификацией P0/P1/P2 и рекомендуемой последовательностью завершения.

# 27. Core Grammar Resolution — Phase 1

Cyrastra Core Grammar Resolution Phase 1 v0.1 — Draft / Proposed. Раздел начинает закрытие грамматических противоречий, выявленных в мастер-документе. Это набор согласующих решений и правил для следующей редакции EBNF, а не утверждение, что Lexer/Parser уже реализованы или что вся грамматика окончательно заморожена.

## 27.1 Исходные проблемы

- Многословные конструкции `mutable reference` и `owned` нельзя без необходимости моделировать как один неделимый токен: Lexer должен выдавать отдельные keyword tokens, а Parser распознаёт последовательности.
- Правило block с необязательным завершающим expression неоднозначно без разделителя между statement и tail expression.
- Грамматика `for` должна различать обычный iterator loop и диапазонную форму, если обе поддерживаются.
- Вложенные generic-типы создают конфликт между закрывающим `>` и операторами `>`/`>>`.
- `await` и `spawn` присутствуют в словаре ключевых слов, но должны иметь явные позиции в expression grammar.
- `match` требует отдельной грамматики Pattern; pattern нельзя сводить к обычному Expression.
- `break` с возвращаемым expression конфликтует с ранее описанной простой формой break.
- Function type и tuple type нуждаются в различимой грамматике.
- Type alias и ключевое слово `type` требуют явного решения о резервировании.
- Для ошибок `Result` необходимо выбрать единый вариант конструктора: `Err` либо `Error`.

## 27.2 Рекомендуемые согласующие решения

| ID | Предлагаемое решение | Статус |
| --- | --- | --- |
| GRR-001 | Multiword constructs состоят из отдельных токенов; Parser распознаёт последовательности `mutable reference T` и `owned T`. | Proposed |
| GRR-002 | Block tail expression отделяется от предыдущих statements правилом отсутствия statement terminator; до стабилизации рекомендуется требовать явный `return` для возвращаемых значений. | Proposed |
| GRR-003 | В v1.0 поддерживать `for pattern in expression { ... }`; диапазоны предоставлять как выражения Range в стандартной библиотеке/ядре после отдельного решения. | Proposed |
| GRR-004 | Parser использует generic-aware token handling: в type-argument context `>` закрывает generic level; `>>` остаётся shift operator в expression context. | Proposed |
| GRR-005 | `await` — postfix/unary-like expression operator с чётким binding power; `spawn` — prefix expression form, а не отдельный statement. | Proposed |
| GRR-006 | `match` получает отдельную Pattern grammar и отдельные AST Pattern Nodes. | Proposed |
| GRR-007 | В v1.0 `break` и `continue` не возвращают значения; значение из цикла оформляется через loop expression и отдельное правило, если оно будет принято. | Proposed |
| GRR-008 | Tuple type `(T, U)` отличать от function type `(T, U) => R`; единичный tuple требует запятой `(T,)`. | Proposed |
| GRR-009 | Зарезервировать `type` только если принимается явный TypeAliasDeclaration; иначе не включать в keyword list до утверждения. | Open |
| GRR-010 | Для Result выбрать единый вариант `Ok(value)` и `Err(error)`; `Error` оставить именем типа/ошибки, не variant constructor. | Proposed |

## 27.3 Нормализованные грамматические фрагменты

Type = Identifier | "reference" Type | "mutable" "reference" Type | "owned" Type | "Array" "<" Type ">" | "Option" "<" Type ">" | "Result" "<" Type "," Type ">" | "(" TypeList ")" ;

ForStatement = "for" Pattern "in" Expression Block ;

AwaitExpression = PostfixExpression [ "await" ] ; SpawnExpression = "spawn" UnaryExpression ;

MatchExpression = "match" Expression "{" { MatchArm } "}" ; MatchArm = Pattern [ "if" Expression ] "=>" Expression [ "," ] ;

BreakStatement = "break" ; ContinueStatement = "continue" ; ReturnStatement = "return" [ Expression ] ;

FunctionType = "(" [ TypeList ] ")" "=>" Type ; TupleType = "(" Type "," Type { "," Type } [ "," ] ")" ;

Эти фрагменты являются нормализующими предложениями, а не полной EBNF. В частности, AwaitExpression должен быть встроен в общую иерархию precedence; Pattern, TypeList, Range и tuple expression требуют самостоятельных полных правил.

## 27.4 Требования к Lexer и Parser

- Lexer реализует maximal munch для операторов и сохраняет отдельные токены для multiword constructs.
- Parser работает с ограниченным lookahead и generic-aware parsing без произвольного backtracking.
- AST различает Expression, Statement, Pattern, Type и Declaration nodes.
- Все узлы, необходимые для диагностики, содержат SourceSpan.
- Parser error recovery синхронизируется на границах деклараций, `}`, `;` и EOF.
- Grammar conformance tests проверяют как принятие корректных программ, так и отклонение неоднозначных/некорректных форм.

## 27.5 Нерешённые вопросы

- Точная модель statement termination при необязательных точках с запятой.
- Полная грамматика Pattern: wildcard, binding, literal, tuple, struct, enum, range и OR-patterns.
- Приоритет и ассоциативность `await`, `spawn`, postfix calls, member access и indexing.
- Синтаксис диапазонов и inclusive/exclusive bounds.
- Поддержка loop expression и возвращаемых значений циклов.
- Полная грамматика generic arguments, turbofish/explicit generic call syntax и nested `>`.
- Синтаксис TypeAliasDeclaration и политика резервирования `type`.
- Tuple expressions, tuple types и destructuring consistency.
- Единый синтаксис Result constructors во всех примерах и спецификациях.

## 27.6 Проверки согласованности, которые необходимо выполнить

1. Сверить Lexer keyword/operator inventory с Language Grammar Completion.
1. Сверить все примеры функций с `function`, `returns`, generic parameters и where clauses.
1. Проверить, что `async`, `await`, `spawn`, `unsafe` имеют согласованные declaration/expression positions.
1. Проверить `implement` syntax против Trait Coherence и Generic Constraints.
1. Проверить `reference`, `mutable reference`, `owned` против Ownership/Lifetime и Smart Passing.
1. Проверить `Option`, `Result`, `Ok`, `Err` против Type Semantics и Error Handling.
1. Проверить все precedence levels на отсутствие пропусков и конфликтов.

# 28. Следующий этап Core Semantics Resolution

После грамматической нормализации следующий документ должен закрыть Type Semantics P0: numeric overflow, checked/wrapping operations, implicit/explicit conversions, Float/IEEE 754, dynamic type behavior, tuple/Void/Never и статус SIMD. До этого нельзя считать типовую систему полностью нормативной.

# 29. Changelog

v0.7 — добавлен раздел 27 Core Grammar Resolution Phase 1 с перечнем конфликтов, предлагаемыми согласующими решениями GRR-001…GRR-010, нормализованными грамматическими фрагментами и тестами; добавлен следующий этап Type Semantics Resolution.

# 30. Type Semantics Resolution — Phase 1

Cyrastra Type Semantics Resolution Phase 1 v0.1 — Draft / Proposed. Раздел уточняет базовую модель числовых типов, арифметики, преобразований, Float, dynamic, Tuple, Void/Never и SIMD. Предложения ниже предназначены для согласования с Type Semantics, Type Layout, Calling Convention, LLVM Backend и Language Grammar.

## 30.1 Цели и принципы

- Статическая типизация остаётся моделью по умолчанию; dynamic является явно выбираемой возможностью.
- Операции должны иметь определённую семантику независимо от целевого процессора и оптимизаций.
- Неявные преобразования не должны скрывать потерю точности, переполнение или изменение знаковости.
- Оптимизатор не может использовать предположения об отсутствии переполнения, если это не гарантировано семантикой операции.
- LLVM lowering обязан сохранять наблюдаемое поведение Cyrastra, а не механически наследовать неопределённое или poison-поведение LLVM.

## 30.2 Целочисленные типы и диапазоны

Для IntN диапазон составляет от −2^(N−1) до 2^(N−1)−1; для UIntN — от 0 до 2^N−1. Размер типа фиксирован и не зависит от разрядности целевой платформы. Алиасы Int=Int64, UInt=UInt64, Byte=UInt8, Short=Int16 и Long=Int64 сохраняют прежнее предложение; дублирование Long и Int фиксируется как вопрос API, а не как различие типов.

Целочисленный литерал без суффикса получает тип из контекста, если контекст однозначен; иначе используется Int. Если значение не помещается в Int и нет контекстного типа, компилятор выдаёт диагностическую ошибку, а не молча выбирает более широкий тип.

## 30.3 Переполнение и арифметические режимы

| Операция | Предлагаемая семантика | Статус |
| --- | --- | --- |
| Обычные `+ - *` для IntN/UIntN | Проверяемое переполнение: ошибка выполнения/паника согласно выбранной политике build/runtime; поведение должно быть одинаковым во всех режимах. | Proposed |
| `checked_add/sub/mul` | Возвращает Option<T> или Result<T, ArithmeticError>; не вызывает panic при переполнении. | Proposed |
| `wrapping_add/sub/mul` | Модульная арифметика по ширине типа. | Proposed |
| `saturating_add/sub/mul` | Ограничивает результат минимальным/максимальным значением типа. | Proposed |
| `overflowing_add/sub/mul` | Возвращает пару (результат, флаг переполнения). | Proposed |
| Деление на ноль | Определённая ArithmeticError/Runtime error; точная модель обработки ещё выбирается. | Open |
| MIN / -1 для signed division | Должно быть определено явно и не зависеть от LLVM lowering. | Open |

Ключевой вопрос: обычная арифметика с проверкой переполнения может быть дороже unchecked арифметики. Однако переключение её семантики между Debug и Release недопустимо без явного языкового решения. Рекомендуется сохранять одинаковое поведение во всех build profiles, а unchecked/wrapping операции предоставлять явно.

## 30.4 Преобразования числовых типов

- Неявное widening разрешается только для преобразований, сохраняющих все значения исходного типа и не меняющих смысл знаковости.
- Преобразования signed ↔ unsigned не выполняются неявно, даже если конкретное значение помещается в целевой тип.
- Narrowing conversions требуют явного преобразования с выбранной политикой: checked, saturating или truncating/wrapping.
- Integer ↔ Float требует явного преобразования, если точное представление не гарантировано правилами конкретной пары типов.
- Преобразование Float64 → Float32 явно и может терять точность; Float → Int требует явно выбранной политики округления и обработки NaN/Infinity/out-of-range.
- Компилятор не должен выводить тип арифметического результата только по размеру операндов; правила common numeric type должны быть формализованы.

## 30.5 Float и IEEE 754

Float16/32/64 предлагаются как типы с соответствующими форматами IEEE 754, где платформа и backend это поддерживают. Семантика должна определить NaN, infinities, signed zero, subnormals, rounding mode и exceptional conversions. По умолчанию математические операции не должны автоматически использовать fast-math допущения, нарушающие наблюдаемое IEEE-поведение.

- Сравнение NaN должно следовать выбранной IEEE-политике; обычное равенство NaN с самим собой не считается истинным.
- Для проверки NaN/Infinity предоставляются явные методы/функции.
- Fast-math разрешается только в явно выбранном профиле/аннотации с документированными ослаблениями.
- FMA contraction, reassociation и flush-to-zero должны иметь определённую политику.

## 30.6 Dynamic

dynamic — явный типизированный контейнер значения с runtime type information, а не отключение всей системы типов. Операция над dynamic выполняет runtime dispatch/type check и может завершиться типовой ошибкой времени выполнения. Преобразование между T и dynamic должно быть явным либо разрешаться только в точно определённых контекстах.

- Runtime metadata должна идентифицировать реальный Cyrastra type и поддерживать безопасную проверку.
- Нельзя считать dynamic эквивалентом raw pointer или произвольного ABI void*.
- Ownership и lifetime содержащегося значения сохраняются и не обходятся dynamic boxing/unboxing.
- FFI representation dynamic не стандартизуется автоматически; требуется отдельный bridge contract.

## 30.7 Tuple, Void и Never

- Tuple<T1, T2, ...> — структурированный value type с фиксированным числом элементов и позиционным доступом.
- Пустой tuple `()` предлагается использовать как единственный тип результата без полезного значения; имя Void может быть алиасом `()` либо отдельным unit type — требуется решение.
- Never — тип выражения, которое не может завершиться нормальным образом (например, безусловный panic или бесконечный control transfer); он совместим с ожидаемым типом в diverging position.
- Never не является обычным instantiable value type и не должен иметь допустимых значений.
- Tuple destructuring и tuple types должны согласовываться с pattern grammar и ABI layout.

## 30.8 SIMD

Нужно разделить математические типы Vector2/3/4, Matrix4, Quaternion и низкоуровневые SIMD<T,N>. Математические типы могут быть частью стандартной библиотеки, тогда как SIMD<T,N> предоставляет явно векторизованную модель с платформенно-зависимым lowering.

- SIMD lanes имеют единый scalar element type и фиксированную ширину в конкретной инстанциации.
- Нельзя обещать одинаковую аппаратную поддержку на всех CPU; capability detection и fallback обязательны.
- Операции должны иметь определённую lane-wise семантику, включая маски и сравнения.
- Layout и ABI SIMD values должны быть согласованы с Type Layout и Calling Convention.
- Автоматическая векторизация обычных циклов — оптимизация компилятора, не то же самое, что явный SIMD type.

## 30.9 LLVM lowering и оптимизации

Frontend должен выразить checked arithmetic, wrapping operations, conversions и Float flags в Cyrastra IR явно. LLVM Backend выбирает инструкции и intrinsic, но не определяет семантику языка. Любое использование LLVM `nsw`, `nuw`, fast-math flags или poison-sensitive transforms допустимо только при доказанном соответствии правилам Cyrastra.

## 30.10 Диагностики

- IntegerLiteralOutOfRange — литерал не помещается в выбранный тип.
- ImplicitNarrowingConversion — запрещённое неявное narrowing conversion.
- SignednessConversionRequiresExplicitCast — преобразование signed/unsigned требует явной формы.
- PossibleIntegerOverflow — компилятор обнаружил потенциальное переполнение, если включён соответствующий анализ.
- InvalidFloatConversion — преобразование Float невозможно по выбранной политике.
- DynamicTypeCheckFailure — runtime type check для dynamic не пройден.
- InvalidNeverValue — попытка создать значение типа Never.
- UnsupportedSIMDCapability — целевая платформа не поддерживает требуемую SIMD capability без fallback.

## 30.11 Открытые решения

| ID | Вопрос | Статус |
| --- | --- | --- |
| TSR-001 | Обычная integer arithmetic: checked panic, Result или иная модель | Open |
| TSR-002 | Одинакова ли overflow policy во всех build profiles | Proposed |
| TSR-003 | Поведение division by zero и signed MIN / -1 | Open |
| TSR-004 | Точная матрица implicit widening conversions | Open |
| TSR-005 | Набор явных cast APIs и rounding modes | Open |
| TSR-006 | IEEE 754 edge cases и default floating-point environment | Open |
| TSR-007 | Void как unit alias или отдельный тип | Open |
| TSR-008 | Формальная семантика Never и его layout/ABI | Proposed |
| TSR-009 | dynamic boxing, metadata и runtime dispatch contract | Open |
| TSR-010 | SIMD<T,N> в ядре языка или Standard Library | Open |
| TSR-011 | SIMD ABI и fallback guarantees | Open |
| TSR-012 | Позиция Vector2/3/4, Matrix4 и Quaternion | Open |
| TSR-013 | Long alias: оставить, убрать или сделать deprecated | Open |
| TSR-014 | Common numeric type и mixed-type arithmetic | Open |

## 30.12 Критерии готовности

- Для каждого числового типа определены диапазон, layout и literal rules.
- Overflow/division/conversion semantics одинаково реализуемы на всех backend.
- Float behavior и fast-math permissions определены и тестируемы.
- dynamic имеет явную runtime representation и безопасный ownership contract.
- Tuple/Void/Never согласованы с grammar, control flow, layout и ABI.
- SIMD имеет ясную границу между языковым ядром, библиотекой и platform capability.
- Добавлены conformance tests и LLVM lowering validation tests.

## 30.13 Связанные разделы

Type Semantics; Type Layout & Data Representation; Calling Convention & Function ABI; Control Flow & Execution Semantics; Ownership & Lifetime; Platform Capabilities & Feature Detection; HAL; Compiler Optimization; LLVM Backend.

# 31. Changelog

v0.8 — добавлен раздел 30 Type Semantics Resolution Phase 1: numeric ranges, overflow, conversions, IEEE 754, dynamic, tuple/Void/Never, SIMD, LLVM lowering, diagnostics и решения TSR-001…TSR-014.

# 32. Ownership & Lifetime Resolution — Phase 1

Cyrastra Ownership & Lifetime Resolution Phase 1 v0.1 — Draft / Proposed. Раздел начинает согласование модели владения и времени жизни на уровне языка. Он связывает ранее описанные Owned, Move, Copy, Reference, Mutable Reference, Shared, Weak, Managed, Pointer и Smart Passing с правилами проверки программы. Предложения не считаются окончательно утверждёнными до закрытия решений OLR-001…OLR-018.

## 32.1 Цели и инварианты

- Безопасный код не должен читать освобождённую память, создавать висячие ссылки или допускать конфликтующие mutable/immutable accesses.
- Владение ресурсом должно быть прослеживаемым: для каждого Owned value существует определённый владелец и момент завершения его lifetime.
- Borrowing временно предоставляет доступ, но само по себе не передаёт владение и не продлевает lifetime владельца.
- Физическое размещение значения и способ передачи параметра не меняют семантику ownership.
- Unsafe операции могут обходить часть статических гарантий, но обязаны иметь явно обозначенную границу и safety contract.
- Проверка ownership выполняется до lowering в Cyrastra IR; backend не должен самостоятельно исправлять или переопределять ownership semantics.

## 32.2 Категории владения и доступа

| Форма | Семантика | Ограничение |
| --- | --- | --- |
| T / Owned<T> | Владеющее значение; передача по правилам Move или Copy конкретного типа. | После move прежнее место использования недоступно до допустимой повторной инициализации. |
| reference T | Неизменяемое заимствование. | Не допускает конфликтующей мутации на время активного borrow. |
| mutable reference T | Эксклюзивное изменяемое заимствование. | На пересекающемся lifetime не допускаются другие активные доступы, несовместимые с эксклюзивностью. |
| Shared<T> | Совместное владение через reference counting. | Счётчик управляет временем освобождения; mutability содержимого регулируется отдельно. |
| Weak<T> | Невладеющая слабая ссылка на Shared allocation. | Доступ возможен только после успешного upgrade. |
| Managed<T> | Ссылка на объект под tracing GC. | GC управляет достижимостью, но не отменяет правила доступа и синхронизации. |
| Pointer<T> | Низкоуровневый указатель. | Validity, alignment, provenance и lifetime должны обеспечиваться unsafe-контрактом. |

## 32.3 Move и Copy

Move переносит владение значением в новое место без требования побитового копирования. После move исходное место считается moved-from и не может использоваться до допустимой повторной инициализации. Drop для moved value не выполняется в исходном месте.

Copy создаёт независимое значение по правилам Copy-типа. Предлагается сделать Copy явно ограниченным свойством типов, для которых копирование семантически корректно и предсказуемо. Наличие Copy не должно автоматически означать, что любой крупный объект следует физически копировать: это остаётся предметом оптимизаций только при сохранении наблюдаемой семантики.

- Присваивание Owned non-Copy value по умолчанию выполняет Move.
- Присваивание Copy value создаёт копию согласно Copy contract.
- Нельзя реализовать Copy для типа, содержащего уникально владеющие ресурсы, если копирование не определено безопасным способом.
- Повторная инициализация moved-from variable разрешается только если control-flow analysis доказывает инициализацию до следующего чтения.
- Move из поля struct может создавать partially-moved state; доступ к остальным полям определяется отдельными правилами.

## 32.4 Borrowing и эксклюзивность

Immutable borrow предоставляет read access без передачи владения. Несколько immutable borrows могут сосуществовать, если их области действия совместимы. Mutable borrow предоставляет эксклюзивный доступ к соответствующей области памяти.

Для первой версии предлагается консервативная модель: пока mutable borrow активен, нельзя использовать исходный owner или другие aliases для чтения/записи пересекающейся области. Non-lexical lifetimes могут завершать borrow после последнего фактического использования, но точный алгоритм должен быть формализован.

- Borrow не переживает lifetime владельца.
- Mutable borrow не может быть скопирован как обычное значение; его передача подчиняется правилам reborrow/move reference.
- Reborrow временно заимствует уже существующий reference и не создаёт независимого права доступа.
- Доступ к непересекающимся полям может быть разрешён раздельно, если компилятор способен доказать disjointness.
- Runtime aliasing через Pointer/FFI относится к unsafe boundary и не считается автоматически доказанным безопасным.

## 32.5 Lifetime Inference и области действия

Lifetime описывает период, в течение которого ссылка гарантированно указывает на живое значение. Компилятор может выводить lifetime локальных borrows из control flow и последнего использования, но не должен продлевать lifetime владельца или ссылки ради удовлетворения вызова.

- Локальные borrows проверяются по CFG и точкам создания/последнего использования.
- Возвращаемая ссылка должна быть связана с одним или несколькими допустимыми входными lifetimes либо с явно обозначенным статическим ресурсом.
- Ссылка на локальную переменную не может быть возвращена после завершения её lifetime.
- Для методов receiver lifetime может участвовать в выводе lifetime результата при наличии однозначного контракта.
- Elision rules должны быть простыми, документированными и не должны скрывать неоднозначный источник lifetime.
- Lifetime parameters в GAT и higher-ranked bounds требуют отдельной согласованной грамматики и solver model.

## 32.6 Struct, Class и частичное перемещение

Struct использует value semantics: его поля принадлежат значению struct, а move/copy определяется типом и его полями. Class имеет reference identity; перемещение handle не означает перемещение самого allocation. Правила aliasing и interior mutability для Class должны быть согласованы с borrow checker и synchronization model.

- После move отдельного поля struct остальные независимые поля могут оставаться доступными, если Drop contract и layout это допускают.
- Вызов метода, требующего целостный self, запрещён для partially-moved struct.
- Частичное перемещение из Class через обычный безопасный доступ предлагается запретить в v1.0.
- Destruction struct должен корректно уничтожать только ещё инициализированные поля.
- Field-sensitive borrowing разрешается только при доказанной непересекаемости областей.

## 32.7 Drop, RAII и исключительные пути

Owned values с ресурсами освобождаются детерминированно при завершении lifetime по Drop contract. Порядок уничтожения локальных переменных предлагается определить как обратный порядку успешной инициализации; поля aggregate уничтожаются в документированном порядке. Panic/unwind и abort должны иметь отдельные гарантии cleanup.

- Move передаёт обязанность Drop новому владельцу.
- Moved-from place не уничтожает переданное значение.
- Частично инициализированный aggregate уничтожает только успешно инициализированные поля.
- Unsafe destructor и повторный Drop не должны приводить к двойному освобождению в safe abstraction.
- GC-managed objects не используют тот же deterministic Drop guarantee, если ресурс не обёрнут отдельным deterministic handle.

## 32.8 Closure Capture

Closure capture должна быть явной по семантике, даже если синтаксис позволяет компилятору выводить минимально необходимый режим. Возможные режимы: immutable borrow, mutable borrow, move capture и copy capture для Copy values.

- Closure, хранящее borrow, не может пережить lifetime захваченного значения.
- Closure, передаваемое в другой Task или Thread, должно удовлетворять Send/Sync constraints соответствующего API.
- Move closure принимает владение захваченными non-Copy values.
- Escape analysis может выбрать representation closure, но не может менять capture semantics.
- Повторный вызов Fn/FnMut/FnOnce-подобных категорий требует отдельного формального контракта.

## 32.9 Async, Task и Thread

Значения, захваченные async function, могут сохраняться в state machine до завершения соответствующей операции. Borrow, пересекающий suspension point, допустим только если его владелец гарантированно остаётся живым и правила pinning/movement не нарушают validity.

- Task, способная пережить текущий stack frame, не должна содержать borrow локального значения, которое завершится раньше Task.
- Перенос Task между worker threads требует Send для захваченного состояния.
- Shared access между потоками требует соответствующих Sync/synchronization guarantees.
- Cancellation должна уничтожать или безопасно завершать сохранённое состояние по определённому lifecycle contract.
- Pinning и self-referential async state требуют отдельной спецификации; до её утверждения такие конструкции не считаются автоматически безопасными.

## 32.10 Smart Passing и оптимизации

Smart Passing выбирает физическое представление передачи после определения семантического режима. Он может использовать registers, stack slots, indirect passing, temporary materialization, direct construction и copy/move elision, но обязан сохранять ownership, aliasing, lifetime и drop behavior.

Оптимизация не может превращать borrow в ownership transfer, продлевать ссылку, удалять наблюдаемый Drop или создавать дополнительную observable copy. Любое elision должно быть допустимо моделью наблюдаемого поведения Cyrastra.

## 32.11 FFI и Unsafe Boundary

- Передача Owned value через FFI требует явного transfer contract и согласованного allocator/deallocator ownership.
- Borrowed pointer нельзя сохранять за пределами гарантированного lifetime без отдельного retain/clone/registration contract.
- Callback, сохраняющий Cyrastra reference, должен иметь явный registration lifetime и безопасную процедуру unregister/quiescence.
- C ABI не переносит автоматически Cyrastra ownership semantics; bridge обязан отображать их явно.
- Raw Pointer validity, provenance, alignment, aliasing и thread-safety остаются обязанностью unsafe caller/abstraction.

## 32.12 Диагностики

- UseAfterMove — использование значения после перемещения.
- UseAfterLifetime — ссылка используется после завершения lifetime владельца.
- ConflictingBorrow — пересекающиеся несовместимые borrows.
- EscapingLocalReference — попытка вернуть или сохранить ссылку на локальное значение.
- PartialMoveAccess — запрещённый доступ к partially-moved aggregate.
- InvalidDropState — некорректное уничтожение или повторная инициализация.
- ClosureCaptureLifetimeViolation — closure переживает захваченное значение.
- BorrowAcrossSuspendViolation — borrow не удовлетворяет требованиям async suspension.
- SendBoundNotSatisfied — состояние не может безопасно перемещаться между потоками.
- UnsafeContractViolation — использование unsafe API не удовлетворяет объявленным условиям.

## 32.13 Открытые решения

| ID | Вопрос | Статус |
| --- | --- | --- |
| OLR-001 | Точная модель Move и повторной инициализации | Proposed |
| OLR-002 | Набор Copy types и пользовательское подтверждение Copy | Open |
| OLR-003 | NLL algorithm и borrow region inference | Open |
| OLR-004 | Lifetime elision для функций и методов | Open |
| OLR-005 | Field-sensitive borrowing и доказательство disjointness | Proposed |
| OLR-006 | Частичный Move из Struct и Drop order | Proposed |
| OLR-007 | Ownership semantics для Class и interior mutability | Open |
| OLR-008 | Closure traits и повторный вызов closures | Open |
| OLR-009 | Async borrows, suspension safety и Pinning | Open |
| OLR-010 | Drop order при panic unwind и abort | Open |
| OLR-011 | Borrowing коллекций и invalidation при mutation | Open |
| OLR-012 | Возвращение references и множественные input lifetimes | Open |
| OLR-013 | FFI ownership transfer и callback lifetime | Proposed |
| OLR-014 | Smart Passing и наблюдаемость Copy/Move/Drop | Proposed |
| OLR-015 | Unsafe Pointer provenance и aliasing contract | Open |
| OLR-016 | Shared/Weak/AtomicShared mutation policy | Open |
| OLR-017 | Managed GC взаимодействие с deterministic Drop | Open |
| OLR-018 | Lifetime parameters для GAT и higher-ranked bounds | Open |

## 32.14 Критерии готовности

- Для всех ownership categories определены допустимые операции и переходы состояний.
- Borrow checker имеет формальную модель regions, CFG points и conflict detection.
- Lifetime inference и elision не допускают скрытого продления lifetime.
- Move, Copy, partial initialization и Drop имеют проверяемые правила.
- Closures, async state и FFI сохраняют ownership/lifetime guarantees.
- Smart Passing и LLVM lowering доказуемо сохраняют семантику.
- Conformance tests покрывают use-after-move, aliasing, reborrow, partial move, Drop, async и FFI.

## 32.15 Связанные разделы

Ownership & Lifetime Semantics; Smart Passing Formal Semantics; Send & Sync Semantics; Control Flow & Execution Semantics; Type Layout & Data Representation; Runtime Architecture & Lifecycle; Concurrency & Memory Model; FFI Concurrency & Thread Safety; Unsafe Code & Safety Contracts; Generic Associated Types; Trait Objects & Dynamic Dispatch.

# 33. Changelog

v0.9 — добавлен раздел 32 Ownership & Lifetime Resolution Phase 1: Move/Copy, borrowing, lifetime inference, Struct/Class, partial moves, Drop, closures, async, Smart Passing, FFI и решения OLR-001…OLR-018.

# 34. Ownership & Lifetime Resolution — Phase 2

Cyrastra Ownership & Lifetime Resolution Phase 2 v0.1 — Draft / Proposed. Раздел уточняет алгоритмическую модель Borrow Checker и связанные правила NLL, reborrowing, field-sensitive borrowing, Pinning, коллекций, Closure Call Traits и cleanup при ошибках. Он дополняет Phase 1, но не объявляет открытые решения окончательно принятыми.

## 34.1 Модель Borrow Checker

Предлагается выполнять ownership analysis на Control Flow Graph (CFG), построенном после синтаксического и базового semantic analysis. CFG должен сохранять операции чтения, записи, move, borrow, reborrow, drop, initialization и suspension point.

- Каждое место хранения представляется Place Path: local, field projection, tuple index или поддерживаемая index projection.
- Анализ строит набор фактов о состоянии инициализации, доступности после move и активных borrow regions.
- Проверка должна учитывать все достижимые control-flow paths, а не только линейный порядок исходного текста.
- На merge point CFG состояние объединяется консервативно: значение считается доступным только если корректность доказана для всех входящих путей.
- Если анализ не может доказать безопасность, программа отклоняется либо требует явной unsafe boundary.

## 34.2 Place Paths и конфликты доступа

Place Path обозначает конкретное место в памяти. Два пути могут быть идентичны, заведомо непересекающимися или потенциально пересекающимися. Для первой версии предлагается консервативно считать неизвестные динамические индексы пересекающимися.

- `player.health` и `player.speed` могут считаться раздельными полями, если тип не использует специальный layout/aliasing contract, мешающий доказать disjointness.
- `items[i]` и `items[j]` при неизвестных i и j считаются потенциально пересекающимися.
- Два разных константных индекса фиксированного массива могут считаться непересекающимися.
- Borrow целого aggregate конфликтует с доступом к его полям, если borrow contract не позволяет безопасное разделение.
- Union-like overlays, raw pointers и FFI aliases требуют более строгих правил и обычно переходят в unsafe analysis.

## 34.3 Non-Lexical Lifetimes (NLL)

NLL определяет область borrow по фактическим точкам использования, а не только по лексической области переменной. Borrow может завершиться после последнего использования ссылки, если CFG доказывает, что ссылка больше не используется ни на одном достижимом пути.

- Borrow region начинается в точке создания reference/reborrow.
- Region распространяется до всех достижимых использований, включая передачу в вызовы и сохранение в aggregate.
- Region не может выходить за lifetime владельца или источника borrow.
- При control-flow merge region объединяет необходимые пути использования.
- Последнее использование в одном ответвлении не завершает borrow, если ссылка используется в другом достижимом ответвлении.
- Вызов функции считается потенциальным использованием/сохранением согласно её проверенному signature и escape contract.

## 34.4 Reborrowing

Reborrow создаёт временное заимствование через уже существующую ссылку. Он не передаёт первоначальное владение и не продлевает lifetime исходной ссылки. На время mutable reborrow доступ через исходную mutable reference приостанавливается в соответствующей области.

- Immutable reference может быть reborrowed как immutable reference.
- Mutable reference может быть reborrowed как immutable или mutable reference при соблюдении эксклюзивности.
- Mutable reborrow временно блокирует использование исходной mutable reference до завершения дочернего borrow.
- Возврат из функции, получившей reborrow, не должен автоматически продлевать его за пределы исходного reference.
- Передача reborrow в closure/Task требует доказательства, что вызываемая сущность не переживёт исходный lifetime.

## 34.5 Borrowing в циклах и CFG Loops

Borrow analysis для циклов выполняется до фиксированной точки dataflow equations. Borrow, созданный в одной итерации, не должен ошибочно считаться завершённым, если ссылка может использоваться в следующей итерации или выйти из цикла.

- Loop back-edge участвует в анализе lifetime и initialization.
- Move внутри цикла должен быть безопасен на каждой итерации; повторное использование требует повторной инициализации.
- Borrow коллекции, пересекающий mutation/invalidation операции, отклоняется, если API не предоставляет отдельную стабильную view-модель.
- Break/continue edges должны корректно завершать локальные borrow regions и выполнять требуемый cleanup.

## 34.6 Pinning и Self-Referential Values

Pinning предлагается как отдельная гарантия стабильности адреса после перехода значения в pinned state. Pinning не заменяет ownership, lifetime или synchronization и не делает произвольные указатели безопасными.

- Pinned value не может быть перемещён обычной операцией Move, если его тип или pin contract требует address stability.
- Освобождение pinned value остаётся разрешённым после завершения всех borrow и runtime obligations.
- Создание self-reference допускается только через проверенный initialization protocol и тип, который гарантирует корректный Drop.
- Safe API не должен позволять получить mutable access, способный нарушить self-referential invariants.
- Unpin-подобная возможность может разрешать move только для типов, явно удовлетворяющих соответствующему contract.

## 34.7 Borrowing Collections и Invalidation

- Immutable view коллекции запрещает операции, способные изменить наблюдаемые элементы или инвалидировать view.
- Mutable view предоставляет эксклюзивный доступ к разрешённой области коллекции.
- Append/reallocation, remove, clear, sort и capacity-changing operations могут инвалидировать ссылки/итераторы и должны конфликтовать с активными borrows.
- Для отдельных контейнеров стандартная библиотека может предоставлять stable handles или generational indices вместо долговечных references.
- Map/Set mutation должна учитывать возможное перемещение элементов, rehash и изменение bucket storage.
- Unsafe raw access не получает гарантий стабильности коллекции автоматически.

## 34.8 Closure Call Traits

Для классификации способа вызова closures предлагается модель трёх call traits. Названия и семантика должны быть согласованы с Trait System и Method Dispatch.

| Trait | Контракт | Типичный capture |
| --- | --- | --- |
| Fn | Может вызываться многократно через immutable access к состоянию closure. | Immutable borrow или Copy capture. |
| FnMut | Может вызываться многократно через mutable access к состоянию closure. | Mutable borrow или owned mutable state. |
| FnOnce | Вызов может потреблять closure и его захваченное состояние. | Move capture non-Copy values. |

Closure может удовлетворять более строгому набору call traits в зависимости от capture и тела. FnOnce рассматривается как минимальный общий контракт вызова; точная иерархия supertraits должна быть зафиксирована в Trait Composition и Standard Library.

## 34.9 Drop, Panic, Cancellation и Cleanup

- Cleanup выполняется по CFG exit edges: normal return, break, continue, propagated error и выбранная panic-unwind path.
- Owned values уничтожаются ровно один раз; moved values и неинициализированные поля пропускаются.
- При panic=abort детерминированное выполнение destructors для текущего стека не гарантируется.
- При panic=unwind cleanup выполняется согласно установленному unwind contract; повторная panic во время cleanup может приводить к abort.
- Task cancellation должна переводить Task в определённое состояние и освобождать принадлежащие ей ресурсы после достижения безопасной точки остановки.
- Cancellation не должна прерывать произвольный участок кода так, чтобы оставить ownership state частично изменённым без cleanup protocol.

## 34.10 Диагностики Borrow Checker

- BorrowConflictAtControlFlowMerge — конфликт borrow на merge point CFG.
- BorrowMayOutliveOwner — region потенциально выходит за lifetime владельца.
- UseOfSuspendedMutableReference — исходная mutable reference использована во время активного mutable reborrow.
- OverlappingDynamicIndexBorrow — компилятор не может доказать непересечение динамических индексов.
- BorrowAcrossLoopMutation — borrow пересекает потенциально инвалидирующую операцию цикла.
- MoveInLoopWithoutReinitialization — moved value используется в следующей итерации без reinitialization.
- PinnedValueMove — запрещённое перемещение pinned value.
- InvalidSelfReferenceConstruction — self-reference создана без безопасного initialization contract.
- CollectionViewInvalidation — операция инвалидирует активную view/reference.
- ClosureCallTraitNotSatisfied — closure не удовлетворяет требуемому Fn/FnMut/FnOnce contract.
- DropMayRunMoreThanOnce — анализ обнаружил потенциальный повторный Drop.
- CancellationCleanupNotProven — безопасное освобождение ресурсов при cancellation не доказано.

## 34.11 Открытые решения

| ID | Вопрос | Статус |
| --- | --- | --- |
| OLR2-001 | Точный dataflow/fixed-point алгоритм Borrow Checker | Open |
| OLR2-002 | Представление Place Paths и projection alias analysis | Proposed |
| OLR2-003 | NLL region inference и liveness model | Open |
| OLR2-004 | Правила reborrow для вложенных mutable references | Proposed |
| OLR2-005 | Разделение borrows для полей и tuple projections | Proposed |
| OLR2-006 | Borrow rules для динамических индексов и slices | Open |
| OLR2-007 | Pin API и Unpin-like trait contract | Open |
| OLR2-008 | Безопасная инициализация self-referential types | Open |
| OLR2-009 | Collection invalidation matrix для Standard Library | Open |
| OLR2-010 | Точная иерархия Fn/FnMut/FnOnce | Proposed |
| OLR2-011 | Drop order при panic=unwind и двойной panic | Open |
| OLR2-012 | Cancellation safe points и async cleanup | Open |
| OLR2-013 | Borrow checking across async suspension points | Open |
| OLR2-014 | Borrowing через FFI callbacks и retained handles | Open |
| OLR2-015 | Unsafe aliasing и pointer provenance enforcement | Open |

## 34.12 Критерии готовности

- Borrow Checker имеет детерминированный CFG/dataflow алгоритм и ограниченную стоимость анализа.
- NLL, reborrow, loops и merge points имеют формальные правила и conformance tests.
- Place Path alias analysis корректно обрабатывает поля, массивы, slices и динамические индексы.
- Pinning и self-referential values имеют проверяемый безопасный API contract.
- Коллекции публикуют invalidation guarantees для каждого mutating operation.
- Fn/FnMut/FnOnce интегрированы с Trait Solver, closures и async captures.
- Drop/panic/cancellation cleanup согласованы с Runtime lifecycle.
- Ownership diagnostics содержат source spans и объяснение конфликтующих путей.

## 34.13 Связанные разделы

Ownership & Lifetime Resolution Phase 1; Control Flow & Execution Semantics; Trait Composition & Supertrait Semantics; Trait Implementation & Coherence; Generic Associated Types; Runtime Architecture & Lifecycle; Task Groups & Structured Concurrency; Channels & Message Passing; Standard Library; FFI Concurrency & Thread Safety; Unsafe Code & Safety Contracts.

# 35. Changelog

v1.0 — добавлен раздел 34 Ownership & Lifetime Resolution Phase 2: CFG Borrow Checker, Place Paths, NLL, reborrowing, loops, Pinning, collection invalidation, Fn/FnMut/FnOnce, cleanup при panic/cancellation и решения OLR2-001…OLR2-015.

# 36. Core Semantics Integration Audit — Phase 1

Cyrastra Core Semantics Integration Audit Phase 1 v0.1 — Draft / Proposed. Раздел проверяет согласованность основных контрактов Frontend по материалам, включённым в мастер-документ: Grammar, Type Semantics, Control Flow, Ownership & Lifetime, Smart Passing, Generics и Traits. Это аудит доступной сводной документации, а не построчная проверка всех исходных WritingBlock-спецификаций и не подтверждение реализации компилятора.

## 36.1 Область аудита и метод

- Проверяются межкомпонентные контракты: какие факты производит каждый этап и какие гарантии он обязан передать следующему.
- Различаются подтверждённые решения, предложения и открытые вопросы; Proposed не трактуется как Accepted.
- Противоречием считается несовместимость двух явно описанных правил; недостаток формализации фиксируется как Gap, а не объявляется ошибкой.
- Цель — сформировать проверяемую границу Frontend → Typed AST → Ownership-Checked IR, не проектируя заново уже описанные подсистемы.

## 36.2 Контракт этапов Frontend

| Этап | Вход | Результат | Обязательная гарантия |
| --- | --- | --- | --- |
| Lexer | Source Text | Tokens + SourceSpan | Детерминированная токенизация; корректные позиции и диагностики. |
| Parser | Token Stream | AST | Грамматически корректная структура; отдельные узлы Type/Pattern/Expression/Statement. |
| Name Resolution | AST + Module Graph | Resolved AST | Каждое имя связано с декларацией либо диагностировано. |
| Type Inference / Checking | Resolved AST + Constraints | Typed AST | У каждого выражения определён тип или диагностирована ошибка. |
| Trait / Overload Resolution | Typed constraints + impl registry | Resolved calls | Результат разрешения детерминирован и воспроизводим. |
| Control Flow Analysis | Typed AST | CFG + flow facts | Явные точки выхода, merge, suspension и unreachable paths. |
| Ownership Analysis | CFG + typed places | Ownership-checked AST/IR | Move/borrow/drop/lifetime constraints доказаны либо отклонены. |
| Smart Passing | Checked semantic operations | Physical passing plan | Не меняет ownership, aliasing, lifetime и наблюдаемый Drop. |
| Cyrastra IR Lowering | Checked AST + plans | Cyrastra IR | Сохраняет типы, control flow, ownership и source mapping. |

## 36.3 Межкомпонентные инварианты

| Инвариант | Требование |
| --- | --- |
| CSI-INV-001 — Source Identity | Каждый AST/IR node, участвующий в диагностике, сохраняет SourceSpan или корректную provenance-связь с исходным узлом. |
| CSI-INV-002 — Type Totality | До Ownership Analysis все выражения, места хранения и вызовы имеют разрешённый тип; ошибки не маскируются placeholder type без явной ErrorType-модели. |
| CSI-INV-003 — Evaluation Order | Control Flow и IR сохраняют установленный порядок вычисления и side effects; оптимизации не переставляют наблюдаемые операции. |
| CSI-INV-004 — Place Consistency | Type Checker, Borrow Checker и IR используют совместимую модель Place/Projection для local, field, tuple и index access. |
| CSI-INV-005 — Ownership Preservation | Ни Trait Resolution, ни Smart Passing, ни lowering не могут неявно менять Move/Copy/Borrow semantics. |
| CSI-INV-006 — Drop Exactly Once | Каждое успешно инициализированное Owned value имеет ровно один активный cleanup obligation, который передаётся при Move. |
| CSI-INV-007 — Divergence | Never/diverging expressions корректно меняют CFG: после безусловного diverging point нет достижимого normal successor. |
| CSI-INV-008 — Async Suspension | Каждый suspension point представлен в CFG/IR и передаёт Ownership Analysis сведения о живых значениях и borrows. |
| CSI-INV-009 — Trait Determinism | Trait/overload resolution не зависит от порядка обхода файлов, хеш-таблиц или параллельного расписания. |
| CSI-INV-010 — Backend Independence | Typed AST и Cyrastra IR не содержат LLVM-only семантики; backend lowering не является источником языковых правил. |

## 36.4 Обнаруженные пробелы и риски интеграции

| ID | Пробел / риск | Затронутые подсистемы | Приоритет |
| --- | --- | --- | --- |
| CSI-GAP-001 | Единая формальная модель Place/Projection пока описана частями; нужны общие определения для type checking, borrow checking и IR. | Type / Ownership / IR | P0 |
| CSI-GAP-002 | Statement termination и block tail expression остаются открытыми, что влияет на Parser и CFG construction. | Grammar / Control Flow | P0 |
| CSI-GAP-003 | Await/spawn precedence и точные CFG edges для suspension/spawn требуют завершения. | Grammar / Control Flow / Runtime | P0 |
| CSI-GAP-004 | Result/Option constructors и propagation `?` должны иметь единый синтаксис и control-flow lowering. | Type / Grammar / Error Handling | P0 |
| CSI-GAP-005 | ErrorType/recovery nodes не формализованы как контракт между Parser, Type Checker и diagnostics. | Parser / Type / Diagnostics | P1 |
| CSI-GAP-006 | Loop expression, break values и Never должны иметь единый control-flow/type contract. | Grammar / Type / Control Flow | P1 |
| CSI-GAP-007 | Fn/FnMut/FnOnce supertrait hierarchy и capture inference должны совпадать с Trait Solver. | Closures / Traits / Ownership | P1 |
| CSI-GAP-008 | Generic-aware parsing, explicit generic call syntax и nested `>` нуждаются в окончательном grammar rule. | Lexer / Parser / Generics | P1 |
| CSI-GAP-009 | Overload resolution, numeric coercions и literal inference могут конфликтовать; требуется единый conversion ranking. | Type Inference / Overloads | P0 |
| CSI-GAP-010 | Async state-machine lowering должен передавать Pin/lifetime/Drop facts в Runtime ABI. | Ownership / Async / IR / ABI | P0 |
| CSI-GAP-011 | Partial move, field-sensitive borrow и Drop glue требуют единой модели initialized fields. | Ownership / Type Layout / Runtime | P0 |
| CSI-GAP-012 | Unsafe boundary и pointer provenance должны иметь явное представление в Typed AST/IR и diagnostics. | Unsafe / Ownership / IR / FFI | P1 |
| CSI-GAP-013 | Trait coherence/blanket impl и specialization policy должны быть закреплены до стабильного generic resolution. | Traits / Generics | P1 |
| CSI-GAP-014 | SourceSpan mapping после desugaring/monomorphization нуждается в устойчивой provenance chain. | Frontend / IR / Debugger | P1 |

## 36.5 Предлагаемый порядок закрытия P0

1. Зафиксировать общий Place Model: Place, Projection, access kind, initialization state, alias relation.
1. Закрыть numeric conversion и overload ranking, чтобы типы выражений были детерминированными.
1. Утвердить единый синтаксис и lowering для Option/Result и оператора `?`.
1. Зафиксировать grammar и CFG-контракт для await, spawn, loops и diverging expressions.
1. Определить Drop/partial initialization data model и передавать его в IR.
1. Определить async suspension contract: live set, borrow set, pin state, cancellation cleanup.
1. После этого зафиксировать Typed AST → Cyrastra IR boundary и запустить conformance suite.

## 36.6 Интеграционная тестовая матрица

| Группа тестов | Проверяемый контракт | Ожидаемый результат |
| --- | --- | --- |
| Grammar → AST | Каждая допустимая форма создаёт однозначный AST; некорректная форма даёт локальную диагностику. | AST snapshots + diagnostic tests |
| Type → Overload | Литералы, coercions и overloads разрешаются одинаково независимо от порядка деклараций. | Typed AST + resolution trace |
| CFG → Never | Diverging expression не имеет normal successor; merge facts корректны. | CFG structural assertions |
| Move → Drop | Move переносит cleanup obligation; moved-from place не уничтожает значение. | Ownership state + Drop glue tests |
| Borrow → Place | Disjoint fields допускают независимые borrows; потенциально пересекающиеся индексы конфликтуют. | Borrow-check pass/fail tests |
| Closure → Traits | Capture mode определяет допустимый Fn/FnMut/FnOnce contract. | Trait resolution + capture tests |
| Async → Ownership | Borrow через suspension принимается только при доказанном lifetime/pinning contract. | Async state-machine validation |
| Smart Passing → ABI | Физический план не меняет semantic passing и ABI contract. | ABI lowering equivalence tests |
| Unsafe → FFI | Raw pointer и callback требуют явного contract; diagnostics сохраняют source provenance. | FFI boundary tests |
| AST → IR | IR сохраняет evaluation order, types, ownership operations и source mapping. | IR verifier + differential tests |

## 36.7 Статус аудита

- Подтверждено по мастер-документу: основные подсистемы и их предполагаемые роли описаны.
- Не подтверждено: единая формальная модель всех межкомпонентных контрактов; реализация frontend; прохождение conformance tests.
- Явных доказанных противоречий в этом проходе не заявляется там, где документы содержат лишь неполные или Proposed правила.
- Главные P0 gaps: Place Model, conversion/overload ranking, Result propagation, async suspension contract, partial move/Drop model и grammar-to-CFG contract.

## 36.8 Открытые решения

| ID | Решение | Статус |
| --- | --- | --- |
| CSI-001 | Единая нормативная Place/Projection модель | Open |
| CSI-002 | Общий conversion ranking для literals, numeric coercions и overloads | Open |
| CSI-003 | Единый `?` lowering для Option и Result | Open |
| CSI-004 | CFG representation для await/spawn/suspension | Open |
| CSI-005 | Drop obligation и partial initialization representation в IR | Open |
| CSI-006 | ErrorType и error recovery contract между frontend passes | Open |
| CSI-007 | Source provenance после desugaring и monomorphization | Open |
| CSI-008 | Точная Fn/FnMut/FnOnce supertrait hierarchy | Open |
| CSI-009 | Unsafe/Pointer provenance representation в IR | Open |
| CSI-010 | Порядок и обязательность frontend verification passes | Open |

## 36.9 Следующий этап

Следующий документ должен формализовать Cyrastra Place Model & Borrow Checking IR Contract: общие Place/Projection, access kinds, initialization/move state, borrow regions, alias relations, Drop obligations и CFG facts. Это наиболее фундаментальный P0 контракт для объединения Type, Ownership, Control Flow и Cyrastra IR.

# 37. Changelog

v1.1 — добавлен Core Semantics Integration Audit Phase 1: Frontend stage contract, 10 межкомпонентных инвариантов, 14 integration gaps, P0 closure order, integration test matrix и решения CSI-001…CSI-010.

# 38. Architecture Consistency & Completion Audit — Phase 2

Статус: Draft / Proposed. Основание: мастер-документ v1.1, реестр, доступные сводки спецификаций и полные тексты пяти последних документов в текущем чате. Это документальный и архитектурный аудит, не аудит исходного кода компилятора и не подтверждение реализации.

## 38.1 Область и ограничения аудита

Проверены структура мастер-документа, реестр из 101 записи, ранее добавленные разделы 16–36 и новые спецификации по Linking, Startup, Binary Metadata, Runtime Loader и Module System/Reflection. Полные исходные тексты ряда более ранних документов доступны только как краткие записи; их нельзя считать построчно сверенными.

## 38.2 Что уже документировано

В мастер-документе подробно представлены базовая концепция, Generic Constraints, Trait Coherence, Trait Composition, GAT, Generic Functions/Monomorphization, Phase 1 Grammar Resolution, Type Semantics Resolution и две фазы Ownership/Lifetime. Раздел 36 уже содержит интеграционный аудит Core Semantics.

- Архитектура Frontend, Typed AST, Cyrastra IR, lowering, CFG, оптимизации и backend описана в отдельных проектных спецификациях и сводках.
- Ownership/borrow checking, Place Model, NLL, Reborrowing, Drop, closures и async lifetime получили отдельную детализацию.
- Runtime, Concurrency, FFI, Build, Toolchain, Platform, GUI, Plugins, IDE, Testing и Security представлены в реестре.
- В текущем дополнении формализованы пять смежных областей: Linker, Startup, Binary Metadata, Runtime Loader и Module System/Reflection.

## 38.3 Реестр выявленных проблем

Ниже перечислены реальные документальные несогласованности и незакрытые контракты. Предлагаемые решения не считаются принятыми без отдельного ADR.

| ID | Приоритет | Наблюдение | Требуемое действие |
| --- | --- | --- | --- |
| AUD2-001 | P0 | Коллизия ID 58326: Security & Safety и Language Grammar Completion. | Назначить один новый уникальный ID; обновить ссылки и реестр. |
| AUD2-002 | P0 | Коллизия ID 59382: Memory Testing & Sanitizer Integration и Trait Composition & Supertrait Semantics. | Назначить один новый уникальный ID; проверить ссылки. |
| AUD2-010 | P0 | Коллизия ID 92741: Architecture Consistency Audit v0.1 (№24) и v0.2 (№31). | Сохранить оба Legacy ID для трассируемости; использовать Canonical ID и выполнить контролируемую миграцию ссылок только после сверки оригиналов. |
| AUD2-003 | P0 | Grammar, Lexer/Parser и поздние grammar resolutions не сведены в единую нормативную грамматику. | Сформировать canonical grammar и parser conformance suite. |
| AUD2-004 | P0 | Семантика типов, layout и ABI имеют открытые решения по overflow, conversions, Void/Never, dynamic и SIMD. | Утвердить нормативную матрицу типов и ABI layout. |
| AUD2-005 | P0 | Ownership, borrow checker, async suspension, Pinning, Drop и FFI callbacks ещё содержат Open items. | Закрыть lifetime/async/FFI safety contract и реализовать verifier tests. |
| AUD2-006 | P0 | Core IR и lowering требуют сквозного доказательства сохранения семантики между Typed AST, ownership IR и backend. | Зафиксировать pass contracts и end-to-end conformance tests. |
| AUD2-007 | P1 | Linker, Binary Metadata, Runtime Bootstrap и Runtime Loader пересекаются по ABI, dependency manifest и artifact identity. | Утвердить единый Artifact/ABI/Dependency contract и версионирование. |
| AUD2-008 | P1 | Module System, Runtime Loader и Plugin System имеют пересекающиеся модели identity, initialization и unloading. | Определить единый Module Lifecycle и ownership handles. |
| AUD2-009 | P1 | Reflection field/method access может конфликтовать с private visibility, ownership и unloading. | Разделить inspect/read/write/invoke; закрепить lifetime и capability rules. |
| AUD2-010 | P1 | Dynamic loading и plugin isolation не эквивалентны; InProcess module не является sandbox. | Зафиксировать trust model, process isolation и permission model. |
| AUD2-011 | P1 | Startup cleanup, async main, task cancellation и panic во время shutdown требуют единой модели. | Свести Runtime Lifecycle, Structured Concurrency и Shutdown contracts. |
| AUD2-012 | P1 | Статические и динамические зависимости, LTO, dead stripping и reproducible linking описаны разными документами. | Согласовать Build Graph, Linker policy и binary provenance. |
| AUD2-013 | P2 | Мастер-документ содержит сводки, но не все исходные WritingBlock тексты. | Выполнить поэтапную консолидацию оригиналов с сохранением формулировок. |
| AUD2-014 | P2 | Статусы Draft/Proposed/Open не всегда отделены от Implemented/Verified. | Вести статус каждого решения и тестового доказательства отдельно. |

## 38.4 Что сделано в этой редакции

В редакцию v1.2 добавлены реестровые записи для ранее подготовленных frontend/IR документов, пять новых технических разделов и этот аудит. Для документов, полные оригиналы которых не представлены в текущем доступном контексте, внесены только проверяемые названия и краткие описания; они явно помечены как требующие сверки полного текста.

## 38.5 Что ещё необходимо сделать — порядок работ

- P0-1: устранить дубли ID и назначить единую систему идентификаторов документов и решений.
- P0-2: собрать нормативную грамматику Cyrastra v1.0 и согласовать Lexer, Parser, AST и grammar resolutions.
- P0-3: утвердить Type Semantics, Type Layout и ABI representation, включая numeric conversions, overflow, Void/Never и SIMD.
- P0-4: завершить Ownership/Lifetime/Async/FFI contracts, включая NLL, partial moves, Pinning, cancellation и callback lifetime.
- P0-5: завершить сквозной Frontend → Cyrastra IR → Backend contract и тесты семантического сохранения.
- P1-1: консолидировать Artifact Metadata, Linker, Runtime Bootstrap, Runtime Loader и Package Manifest.
- P1-2: унифицировать Module Identity, Plugin Lifecycle, Reflection Handles и Hot Reload generations.
- P1-3: определить Security Trust Model для native plugins, signed artifacts, sandbox и out-of-process modules.
- P1-4: закрыть Build/Deployment/SDK/Toolchain contracts и воспроизводимость.
- P2: консолидировать Standard Library, GUI/UI, IDE, Debugger, Profiler, Observability и документацию.

## 38.6 Матрица фактического состояния

- Документировано: концепции, архитектурные модели, проектные интерфейсы и значительная часть семантики.
- Частично формализовано: грамматика, типы, ownership, async, ABI, linker, loader, reflection и platform behavior.
- Не подтверждено: работающий compiler, runtime, linker pipeline, package manager, GUI framework, debugger, LSP и production toolchain.
- Не выполнено в рамках этого аудита: запуск исходного кода компилятора, benchmark, fuzz campaign, cross-platform build и ABI conformance на реальных платформах.

## 38.7 Вывод

Cyrastra имеет широкую документированную архитектуру, но пока находится на стадии спецификации. Главный риск — не отсутствие отдельных подсистем, а незакрытые междокументные контракты и неоднозначные статусы решений. Следующий приоритет — нормативная консолидация P0, а не бесконечное расширение перечня подсистем.

# 39. Дополнение реестра: ранее подготовленные Frontend и IR документы

Эти записи добавлены на основании доступных сводок. Полные тексты соответствующих документов не реконструируются по кратким описаниям; для окончательной консолидации требуется сверка оригиналов.

# 40. Linker, Symbol Resolution & Binary Linking Specification v0.1

ID: 94101 • Draft / Proposed • Object files, symbols, relocations, static/dynamic linking, LTO and binary generation.

## 40.1 Назначение

Linker объединяет объектные файлы и библиотеки, разрешает внешние символы, применяет relocations и создаёт executable/library/WASM artifact. Он не выполняет повторный semantic analysis.

## 40.2 Архитектура

Build Orchestrator → Object Discovery → Validation → Symbol Table → Symbol Resolution → Library Resolution → Relocation → LTO → Section Layout → Binary Writer → Binary Validation.

## 40.3 Object File Model

ObjectFile содержит target triple, architecture, ABI, object format, sections, symbols, relocations, dependencies и metadata. Входы проверяются на формат, архитектуру, ABI, размеры, границы и корректность таблиц.

## 40.4 Symbol Model и Linkage

Symbol содержит name/mangled_name, kind, linkage, visibility, section, size, alignment и metadata. Предусмотрены Internal, External, Weak, LinkOnce и AvailableExternally; точная семантика зависит от Object Format.

## 40.5 Name Mangling

Mangling учитывает module path, source name, parameter types, generic specialization, calling convention и ABI version. Return type не участвует в разрешении обычной перегрузки. C ABI экспорт использует unmangled C-compatible name.

## 40.6 Symbol Resolution

Resolver находит определения, проверяет linkage/ABI/target, обрабатывает weak/strong rules и сообщает unresolved/duplicate strong symbols. Несколько несовместимых strong definitions — ошибка.

## 40.7 Static и Dynamic Linking

Static linking извлекает необходимые object members из архивов. Dynamic linking формирует imports/exports и dependency records; фактическая загрузка выполняется системным loader/Runtime Loader.

## 40.8 Library Search

Порядок поиска: workspace/project paths, package cache, toolchain/sysroot, системные каталоги и явно заданные пути согласно конфигурации. Случайный выбор библиотеки запрещён; версия и target фиксируются в build report.

## 40.9 Relocations и Sections

Relocation содержит source section, offset, symbol, relocation type и addend. Linker проверяет тип, диапазон и target-specific ограничения. Секции включают Text, ReadOnlyData, Data, BSS, TLS, Metadata и Debug.

## 40.10 Dead Stripping и LTO

Удаление неиспользуемого кода учитывает reflection, dynamic loading, FFI, registration и exported symbols. LTO: None/Thin/Full; допустим LLVM LTO как первая реализация.

## 40.11 Output и платформы

PE/COFF для Windows, ELF для Linux, Mach-O для macOS, WASM для WebAssembly. Для executable сохраняется политика одного основного пользовательского output; промежуточные файлы остаются во внутреннем build directory.

## 40.12 Reproducibility и Security

Детерминируются входной порядок, timestamps, symbol ordering, toolchain и metadata. Проверяются malformed object files, path traversal, ABI mismatch, invalid relocations и недоверенные библиотеки.

## 40.13 Diagnostics

CYR8201–CYR8220: invalid object, target/ABI mismatch, undefined/duplicate symbols, library/relocation/section/LTO/binary failures и reproducibility mismatch.

## 40.14 Open Decisions

LINK-001…LINK-020: собственный linker или LLD; mangling; weak/COMDAT; link defaults; library order; plugin binary; LTO; dead stripping; scripts; cross-target; symbol versioning; validation.

## 40.15 Критерии готовности

Нужны формальные object/symbol/relocation contracts, static/dynamic linking, library resolution, LTO, validation и platform conformance tests.

# 41. Executable Format, Runtime Bootstrap & Program Startup Specification v0.1

ID: 94102 • Draft / Proposed • Entry point, process startup, Runtime initialization, main invocation and shutdown.

## 41.1 Назначение

Определяет системный запуск Cyrastra-программы, создание Runtime Context, подготовку process context, вызов main и управляемое завершение.

## 41.2 Executable Formats

Используются нативные форматы PE, ELF, Mach-O и WASM. Cyrastra metadata дополняет их и не заменяет платформенный формат.

## 41.3 Entry Point и main

Системный Entry Point вызывает Cyrastra Startup Code, затем Runtime Bootstrap и Main Dispatcher. Предлагаемые main signatures: main(), main(args: Array<String>), с Void или Int result. Main не generic и должна разрешаться однозначно.

## 41.4 Startup Context

ProcessStartupContext содержит arguments, environment, working_directory, executable_path, platform_info и startup_mode. Представление аргументов и environment платформенно-зависимо.

## 41.5 Runtime Bootstrap

Проверка Runtime ABI → Runtime Context → Memory Manager → Diagnostics/Panic Handler → Thread Context → optional Scheduler/Async Services → Application Context.

## 41.6 Initialization Phases

Platform Initialization, Core Runtime, Runtime Services, Global Initialization, Application Initialization. Необязательные службы не запускаются без потребности.

## 41.7 Global и TLS Initialization

Compile-time/constant initialization предпочтительны. Runtime initializers упорядочиваются dependency graph; циклы диагностируются. TLS создаётся на поток и очищается по правилам thread lifecycle.

## 41.8 Main и Async Main

После обязательной инициализации вызывается main. Async main создаёт Task и ожидает её завершения через Scheduler; async не означает обязательный новый системный поток.

## 41.9 Shutdown

Запрет новых задач → drain/cancel задач согласно policy → завершение callbacks и ресурсов → global cleanup → остановка services → освобождение Runtime Context → Exit Code.

## 41.10 Panic и системное завершение

Panic на startup/runtime/shutdown имеет отдельную обработку. Повторный panic в cleanup не должен запускать бесконечную рекурсию. Принудительное завершение ОС не гарантирует cleanup.

## 41.11 Exit Codes

Нулевой код означает успех; ненулевые коды сообщают ошибку. Конкретный диапазон и mapping зависят от платформы; предложенные коды 1–6 являются соглашением, не ограничением языка.

## 41.12 Dynamic Libraries и WASM

Library initializers учитывают dependency order. WASM startup использует imports/exports/start function/host environment и не предполагает наличие обычного OS process API.

## 41.13 Diagnostics

CYR8301–CYR8318: invalid metadata, ABI mismatch, entry/main errors, bootstrap/manager/scheduler/global/TLS/async/shutdown/cleanup failures.

## 41.14 Open Decisions

START-001…START-020: metadata layout, main signatures, async main, initialization order, TLS, bootstrap ABI, minimal runtime, shutdown, panic cleanup, exit mapping, signals, WASM и lifecycle hooks.

## 41.15 Критерии готовности

Требуются Entry ABI, main contract, bootstrap, initialization order, TLS, async main, shutdown, panic/cleanup, exit mapping и platform tests.

# 42. Binary Format & Artifact Metadata Specification v0.1

ID: 94103 • Draft / Proposed • Binary identity, metadata sections, target/ABI/dependency metadata, integrity and inspection.

## 42.1 Назначение

Определяет версионируемые метаданные бинарных артефактов и правила проверки совместимости между Compiler, Linker, Runtime и Package Manager.

## 42.2 Artifact Types

Executable, StaticLibrary, DynamicLibrary, Plugin, WebAssemblyModule, ObjectFile и DebugArtifact.

## 42.3 Header и Sections

Предлагаемый Cyrastra metadata header: magic, format_version, header_size, metadata_size, artifact_type, flags, section_count, metadata_offset. Предлагаемая magic signature CYRA — проектное решение, не утверждённый бинарный стандарт.

## 42.4 Section Directory

Секции: Binary Identity, Target, Language, Runtime ABI, Dependencies, Build, Symbols, Integrity, Debug References, Plugin и Feature Requirements. Неизвестные optional sections пропускаются; неизвестные required sections приводят к несовместимости.

## 42.5 Identity и Target

Artifact ID, Build ID, Package ID, Module ID, name/version. Target metadata включает triple, architecture, OS, environment, object format, endianness, pointer width, CPU features и ABI.

## 42.6 Runtime ABI Metadata

Содержит ABI version, minimum runtime version, required/optional features, linkage, memory model и threading model. Runtime проверяет обязательные возможности до запуска пользовательского кода.

## 42.7 Dependency Manifest

Для каждой зависимости фиксируются package/artifact identity, version, target, ABI, linkage и required flag. Manifest не содержит автоматически исполняемых команд.

## 42.8 Build и Symbol Metadata

Build metadata содержит compiler/linker versions, build mode, optimization/LTO, target и reproducibility flags. Symbol metadata связывает mangled/source names, module, kind, visibility, ABI и source location.

## 42.9 Debug и Integrity

Debug artifacts связываются через Build ID. Integrity metadata может содержать SHA-256/SHA-512 hash и цифровую подпись. Hash подтверждает целостность относительно ожидаемого значения, но не авторство.

## 42.10 Encoding и Sidecar

Encoding использует фиксированный header, section directory, typed records и string table с явными размерами/endianness. Допускаются sidecar .cyrmeta/.debug, связанные с основным артефактом Build ID.

## 42.11 Inspection и Validation

CLI: cyrastra inspect <artifact> с флагами target/abi/dependencies/symbols/integrity. Validator проверяет offsets, bounds, alignment, metadata version, target, ABI, dependencies и соответствие native format.

## 42.12 Compatibility и Evolution

Binary format, language version, target, ABI, runtime features и dependency versions проверяются независимо. Добавление optional fields допускается при безопасном пропуске; required extensions требуют совместимого читателя.

## 42.13 Diagnostics

CYR8401–CYR8420: invalid header/magic/version/section bounds, target/ABI/dependency/build/symbol/debug/integrity/signature/encoding failures.

## 42.14 Open Decisions

BFM-001…BFM-020: header layout, magic, encoding, section IDs, Build ID, target/ABI schemas, manifest, symbol storage, debug sidecar, hash/signature, compression, unknown sections, WASM metadata and compatibility.

## 42.15 Критерии готовности

Нужны спецификация header/encoding, metadata schema, dependency manifest, Build ID, integrity verification, inspection API и validators для каждого формата.

# 43. Runtime Loader & Dynamic Module Loading Specification v0.1

ID: 94104 • Draft / Proposed • Dynamic loading, dependency resolution, module lifecycle, symbol lookup and safe unloading.

## 43.1 Назначение

Определяет загрузку, проверку, регистрацию, использование и выгрузку бинарных модулей. Runtime Loader управляет lifecycle, но не заменяет OS loader.

## 43.2 Architecture и Module Model

Компоненты: Runtime Loader, Module Registry, Dependency Resolver, Library Resolver, Platform Loader, Symbol Resolver, Validator, Initialization Manager и Unload Manager. RuntimeModule содержит identity, artifact/ABI, handles, symbols, dependencies, state и references.

## 43.3 Lifecycle

Unloaded → Discovered → Loading → Loaded → Validating → Initializing → Active → Stopping → Unloading → Unloaded; ошибки имеют отдельные состояния.

## 43.4 Discovery и Validation

Источники — application/project/package/plugin/system paths и явные конфигурации. До activation проверяются format, target, ABI, runtime features, dependencies, integrity и exported symbols.

## 43.5 Dependency Resolution

Resolver строит dependency graph, проверяет версии/target/ABI и порядок загрузки. Циклы в первой версии рекомендуется запрещать до появления формального cycle-safe initialization contract.

## 43.6 Symbol Resolution

ResolvedSymbol содержит symbol identity, address/handle, kind, module, ABI и signature metadata. Имя без проверки сигнатуры и calling convention не доказывает совместимость.

## 43.7 Initialization

После validation и инициализации зависимостей модуль регистрируется в Runtime, выполняет lifecycle hooks и становится Active. Ошибка требует rollback регистрации и освобождения принадлежащих операции ресурсов.

## 43.8 Reference Tracking и Unload

Учитываются symbol/function/object/task/callback/dependency/external references. Выгрузка запрещена при активных вызовах, tasks, callbacks, объектах с Drop в модуле или зависимых модулях. Unload: block new calls → drain → revoke callbacks → cleanup → unregister → release binary handle.

## 43.9 Handles и FFI

ModuleHandle включает module ID и generation. Native function pointers недействительны после unload. FFI contract проверяет calling convention, signature, ownership transfer, error boundary и lifetime.

## 43.10 Plugin и Hot Reload

Plugin Manager отвечает за manifest/API policy, Runtime Loader — за binary lifecycle. Hot Reload требует generations, quiescence, migration contract и rollback; несовместимые объекты не переносятся автоматически.

## 43.11 WASM и Isolation

WASM imports/exports и memory limits проверяются явно. InProcess native module не является sandbox; недоверенный код требует Sandbox или SeparateProcess с IPC/capability boundary.

## 43.12 Concurrency

Registry updates, concurrent load, state transitions и unload должны быть синхронизированы. Повторные concurrent requests на один identity должны приводить к одному согласованному результату.

## 43.13 Diagnostics

CYR8501–CYR8525: module discovery/load/format/ABI/target/dependency/cycle/symbol/init/registration/unload/reference/handle/generation/plugin/hotreload/concurrency/isolation/WASM failures.

## 43.14 Open Decisions

RML-001…RML-020: identity, registry, discovery, paths, API, lifecycle hooks, cycles, symbol priority, reference tracking, unload algorithm, FFI lifetime, plugin/hotreload/WASM/isolation/concurrency.

## 43.15 Критерии готовности

Нужны Module Lifecycle, Registry, discovery, validation, dependency/symbol resolution, safe unload, FFI and plugin integration, concurrency tests and WASM policy.

# 44. Module System & Runtime Reflection Specification v0.1

ID: 94105 • Draft / Proposed • Namespaces, imports/exports, module interfaces, RTTI and Reflection API.

## 44.1 Назначение

Определяет compile-time organization modules and namespaces, module interfaces, visibility and runtime type inspection.

## 44.2 Module Identity

Различаются logical Module Identity, Module Instance ID, Artifact ID и Build ID. Модуль может иметь platform-specific artifacts, сохраняя логическую идентичность.

## 44.3 Namespace и Imports

Namespace обеспечивает полные имена. Поддерживаются import module, selective import и alias. Конфликты имён диагностируются, автоматический выбор запрещён.

## 44.4 Exports и Visibility

public/internal/private применяются к декларациям. Binary visibility не смешивается с source visibility. Exported Module Interface содержит публичные types/functions/constants/traits, dependencies и ABI metadata.

## 44.5 Module Interface

Предлагаемый .cymi содержит exported declarations, signatures, generic constraints, trait metadata, dependency и compatibility metadata. Формат может быть бинарным и не зависит от LLVM internals.

## 44.6 Dependency Graph и Initialization

Compiler строит graph, определяет анализ и incremental invalidation. Циклические зависимости запрещены, если нет отдельного безопасного interface/initialization contract. Global initializers учитывают dependency order.

## 44.7 RTTI и Type Identity

TypeMetadata содержит Type ID, full name, module identity, kind, layout metadata, generic arguments, fields/methods/traits и flags. Идентичность не основывается только на имени; учитываются declaration и specialization identity.

## 44.8 Reflection API

Предлагаемые операции: type_of, get_type, find_type, compare_types, is_instance, get_fields, get_methods, get_traits. Ошибки поиска выражаются Option/Result.

## 44.9 Field и Method Reflection

Разделяются inspection, read, write и invoke. Visibility, ownership, borrowing, mutability, lifetime и signature проверяются; Reflection не обходит private автоматически.

## 44.10 Generic, Trait и Enum Reflection

Metadata различает generic definition и monomorphized specialization, generic arguments, trait implementations/object metadata и enum variants/payloads. Reflection не превращает статические generics в универсальную runtime dispatch систему.

## 44.11 Object Inspection

Безопасный API предоставляет Type ID, type name и безопасные метаданные; raw address не открывается обычному высокоуровневому API.

## 44.12 Profiles и Performance

Minimal/Standard/Full profiles управляют объёмом metadata. Metadata генерируется на compile time, кэшируется, может strip-иться если не требуется; обычный статический вызов не несёт обязательного reflection dispatch.

## 44.13 Security и Reload

Reflection соблюдает visibility/ownership/lifetime и module generation. Handles старого поколения становятся stale; перенос объектов при Hot Reload требует явного Migration Contract.

## 44.14 Diagnostics

CYR8601–CYR8620: module/interface/import/namespace/export errors, missing type metadata, invalid identity, denied field/method access, invocation mismatch, generic/trait metadata and stale handles.

## 44.15 Open Decisions

MOD-001…MOD-020: identity, namespace, .cymi format, internal boundary, cycle policy, type ID, RTTI storage, reflection profile, private metadata, invocation, generic/trait/enum reflection, handle lifetime, hot reload and performance.

## 44.16 Критерии готовности

Нужны Module Interface, namespace/import/export rules, stable type identity, RTTI schema, safe Reflection API, lifetime model and compatibility tests.

# 45. Changelog мастер-документа

v1.2 — 2026-12-15: выполнен Architecture Consistency & Completion Audit — Phase 2; добавлены 14 реестровых записей Frontend/IR документов с пометкой о необходимости сверки полных оригиналов; добавлены пять новых спецификаций: Linker, Executable Startup, Binary Metadata, Runtime Loader и Module System/Reflection; обновлён реестр. Никакая реализация компилятора или Runtime этим изменением не подтверждается.


---

# Часть II. Дополнения из последней истории чата (не восстановленные оригиналы)

## Self-Hosting & Compiler Bootstrap Specification v0.1
**Статус:** Draft / Proposed.  
**Наличие полного оригинала:** не подтверждено в доступном DOCX.

Зафиксированное решение по этапности:
- **Stage 0:** первоначальный компилятор реализуется на внешнем языке/инструментарии; он обеспечивает минимальный рабочий pipeline Cyrastra.
- **Stage 1:** появляется компилятор, написанный на Cyrastra, но собираемый Stage 0-компилятором.
- **Stage 2:** Cyrastra-компилятор способен пересобирать себя; результат проверяется bootstrap-сравнением и воспроизводимыми тестами.

Подтверждённые ориентиры: LLVM — первый backend; frontend и Cyrastra IR должны сохранять архитектурную независимость от backend. Самохостинг является целью развития, но не текущей реализацией.

Открытые вопросы, которые нельзя считать решёнными:
- язык реализации Stage 0;
- минимальный набор возможностей языка, необходимый до Stage 1;
- политика доверия к bootstrap-цепочке и проверка воспроизводимости;
- правила сравнения Stage 0/Stage 1 compiler outputs;
- управление версиями компилятора и форматом IR;
- conformance gates для каждого перехода.

## Async I/O & Event Loop Specification v0.1
**Статус:** Draft / Proposed.  
**Наличие полного оригинала:** не подтверждено в доступном DOCX.

Зафиксированные архитектурные положения:
- Event Loop отделён от Scheduler; это не синонимы и не одна подсистема.
- Async I/O не должно автоматически означать создание отдельного системного потока.
- Async function моделируется через `Task<T>`; Runtime/Scheduler управляет исполнением задач.
- I/O readiness/completion и исполнение готовых задач должны быть разделены интерфейсами.
- Система должна допускать платформенные backend-реализации, не протекая в семантику языка.

Открытые вопросы:
- модель cancellation и cleanup при отмене;
- readiness-based против completion-based I/O и единый контракт абстракции;
- интеграция blocking I/O и thread pool;
- fairness, backpressure и обработка ошибок;
- backend conformance и platform matrix;
- согласование с Ownership/Lifetime, Pinning, Task Groups и Shutdown.

---

# Часть III. Указатель по статусам

Статусы, используемые в исходной документации, не взаимозаменяемы:
- **Accepted / Final** — решение принято владельцем проекта.
- **Draft / Proposed** — описано/предложено, но не утверждено.
- **Open** — требуется решение.
- **Needs Source Verification** — требуется сверка с полным оригиналом.
- **Not Implemented / Implementation unverified** — реализация не подтверждена.

Нельзя повышать статус спецификации до Accepted только потому, что она включена в этот архив.


## P1-01 bounded Int64 / Windows x64 decision proposals — 2026-12-22

The following new supporting proposals are Draft / Proposed and do not replace the historical source authorities or close Gate A/Gate B:

- `Cyrastra_GA05_Source_Scalar_Type_and_Windows_ABI_Investigation_2026-12-22.md` — source evidence and candidate analysis.
- `Cyrastra_GA05_Bounded_Int64_Source_Type_Contract_Proposal_2026-12-22.md` — candidate source-level Int64 contract.
- `Cyrastra_Gate_B_Int64_IR_Type_Profile_Proposal_2026-12-22.md` — conditional logical IR type profile.
- `Cyrastra_Gate_B_Windows_x64_Int64_ABI_Profile_Proposal_2026-12-22.md` — conditional versioned Windows x64 physical ABI profile and Smart Passing integration alternatives.

The original CYR-DOC-0025 and original v0.1 editions of the newer IR/ABI receiver specifications remain Unverified or Owner-Declared Lost as stated in the Source Verification Matrix. The proposals do not authorize a parser, type checker, IR type registry, ABI classifier, Smart Passing package API, LLVM lowering, or end-to-end compiler implementation.


## Smart Passing bounded Int64 proposal — 2026-12-22

- `Cyrastra_Gate_B_Smart_Passing_Minimal_Int64_Contract_Proposal_2026-12-22.md` — conditional proposal for the first Smart Passing identity plan, its evidence, validation, invalidation and test obligations. Draft / Proposed; no package API or implementation.


## Сквозной аудит P1-01 Int64 Source / IR / ABI / Smart Passing — 2026-12-22

- `Cyrastra_P1_01_Int64_Source_IR_ABI_Smart_Passing_Cross_Contract_Audit_2026-12-22.md` — согласованность четырёх bounded proposals, семь unresolved findings, минимальный набор owner decisions и зависимый порядок реализации. Audit / Proposed; не закрывает Gate A/B и не меняет implementation status.


## P1-01 Frontend-to-IR implementation boundary — 2026-12-22

- `Cyrastra_P1_01_Frontend_to_IR_Implementation_Contract_Proposal_2026-12-22.md` — conditional implementation handoff from Typed AST through a snapshot-bound Validated Lowering Unit to bounded logical Cyrastra IR. Includes phase contract, required evidence, source-to-IR type mapping boundary, candidate lowering, rejection/verification and conformance obligations. Draft / Proposed; does not approve syntax/types or claim implementation.


## P1-01 Pre-Gate engineering scaffolding readiness audit — 2026-12-22

- `Cyrastra_P1_01_PreGate_Engineering_Scaffolding_Readiness_Audit_2026-12-22.md` — repository-state evidence, safe/provisional/blocked work classification, E0–E4 milestones and E1 Definition of Done. Draft / Proposed; does not approve host language/build system or close Gate A/B.


## E0 Stage 0 host-language and build-stack proposal — 2026-12-22

- `ADR_Stage_0_Implementation_Language_and_Build_System_Proposal_2026-12-22.md` — сравнение C++20/Rust/C и рекомендация C++20 + CMake + LLVM C++ API + CTest/GoogleTest для Stage 0. Draft / Proposed; SH-001/SH-004/SH-005 остаются Open до owner approval.


## Stage 0 host stack — owner approval — 2026-12-22

- `ADR_Stage_0_Implementation_Language_and_Build_System_Proposal_2026-12-22.md` — approved by owner: C++20/CMake/LLVM C++ API/CTest/GoogleTest; initial Windows x86-64 host CI baseline. E1 implementation authorized. SH-011 remains Open.
