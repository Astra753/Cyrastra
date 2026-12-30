# Cyrastra — реестр документов

**Целевая ветка:** `develop`  
**Источник:** исходная таблица `docs/Cyrastra_Final_Documents.md` (101 запись); три archive-derived specifications (CYR-DOC-0102–0104) и две новые редакции summary-only originals (CYR-DOC-0105–0106) добавлены с отдельной provenance.  
**Назначение:** единая идентификация документов и раздельный учёт происхождения, статуса проектирования и реализации.

> Это рабочий реестр, построенный по таблице архива. Наличие записи не доказывает, что полный оригинал доступен, решение принято или функциональность реализована.

## Сводка

- Записей в реестре: **106** (101 исходная запись + 3 archive-derived specifications + 2 новые recovery editions).
- Canonical ID назначены последовательно: `CYR-DOC-0001`–`CYR-DOC-0106`.
- Legacy ID сохранены без изменения.
- 3 группы повторяющихся Legacy ID обнаружены.
- Статус реализации для всех записей: **Not established** — исходный реестр сам по себе не подтверждает реализацию или тестирование.
- Current Source Verification Matrix snapshot: **78 Unverified, 8 Partial / Missing, 17 Lost — Owner Declared (original versions), 3 Partial — archive text available**. These 106 source-disposition categories are provenance/completeness classifications, not Design or Implementation status.
- A Lost original may have a separately registered Draft / Proposed replacement edition; the replacement does not change the original's source status.

## Правила

1. Canonical ID уникален, неизменяем и никогда не переиспользуется.
2. Legacy ID сохраняется дословно. `—` означает, что ID в источнике отсутствует.
3. Source verification, Design status и Implementation status — независимые поля.
4. `Verified` допустим только после сверки полного оригинала; строка в архивном реестре недостаточна.
5. `Accepted` требует явного утверждения владельцем проекта.
6. `Implemented` и `Tested` требуют подтверждения реализации и тестов.
7. Audit finding IDs (например, `AUD2-001`) не являются идентификаторами документов.

## Source status: Lost — Owner Declared

Допустимые статусы источника и процедура создания новых редакций определены в [Documentation Continuity Policy](Cyrastra_Documentation_Continuity_Policy.md).

По решению владельца от 2026-12-19 статус `Lost — Owner Declared` применяется к недоступным оригиналам `CYR-DOC-0074 v0.1` и `CYR-DOC-0083–0096`. Самостоятельные оригиналы Self-Hosting & Compiler Bootstrap v0.1 и Async I/O & Event Loop v0.1 также считаются утраченными; их новые редакции зарегистрированы как CYR-DOC-0105 и CYR-DOC-0106. Недоступные исторические DOCX snapshots v0.1–v1.1 фиксируются в Source Verification Matrix и History. Этот статус не следует автоматически распространять на все записи со значениями Unverified или Partial / Missing.

Новая редакция не заменяет историческую запись: сохраняются исходный Canonical ID, версия, Legacy ID и provenance; новая версия явно помечается как новая редакция, а не восстановленный оригинал.

## Основной реестр

| Canonical ID | № источника | Документ | Legacy ID | Type | Source verification | Design status | Implementation status |
|---|---:|---|---:|---|---|---|---|
| CYR-DOC-0001 | 1 | Техническая спецификация языка Cyrastra v1.0 | 73184 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0002 | 2 | Lexer & Parser Specification v0.1 | 84621 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0003 | 3 | Semantic Analysis Specification v0.1 | 59317 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0004 | 4 | Cyrastra IR Specification v0.1 | 61482 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0005 | 5 | Runtime Specification v0.1 | 83164 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0006 | 6 | Standard Library Specification v0.1 | 93618 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0007 | 7 | Package Manager & Build System Specification v0.1 | 59274 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0008 | 8 | Diagnostics & Error Handling Specification v0.2 | 68421 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0009 | 9 | Testing & Quality Assurance Specification v0.1 | 75291 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0010 | 10 | Debugger & Profiling Specification v0.1 | 82741 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0011 | 11 | IDE & Language Server Specification v0.1 | 41963 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0012 | 12 | Security & Safety Specification v0.1 | 58326 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0013 | 13 | Cross-Platform & ABI Specification v0.1 | 62481 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0014 | 14 | Compiler Optimization Specification v0.1 | 73519 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0015 | 15 | FFI & Native Interoperability Specification v0.1 | 72539 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0016 | 16 | Compiler Validation & Testing Infrastructure Specification v0.1 | 85317 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0017 | 17 | Cyrastra Compatibility & Versioning Specification v0.1 | 64827 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0018 | 18 | Cyrastra Build & Deployment Specification v0.1 | — | Specification | Partial / Missing | Not established | Not established |
| CYR-DOC-0019 | 19 | Cyrastra Bridge & Foreign Language Compatibility Specification v0.1 | 48216 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0020 | 20 | Cyrastra Plugin System Specification v0.1 | 59283 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0021 | 21 | Cyrastra GUI & Application Framework Specification v0.1 | 63815 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0022 | 22 | Cyrastra UI Markup Language Specification v0.1 | 71386 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0023 | 23 | Cyrastra GUI Designer Specification v0.1 | 86429 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0024 | 24 | Cyrastra Architecture Consistency Audit v0.1 | 92741 | Audit / Review | Partial / Missing | Open / preliminary | Not established |
| CYR-DOC-0025 | 25 | Cyrastra Type Semantics Specification v0.1 | 74629 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0026 | 26 | Cyrastra Control Flow & Execution Semantics Specification v0.1 | 81537 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0027 | 27 | Cyrastra Ownership & Lifetime Semantics Specification v0.1 | 52941 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0028 | 28 | Cyrastra Concurrency & Memory Model Specification v0.1 | — | Specification | Partial / Missing | Not established | Not established |
| CYR-DOC-0029 | 29 | Concurrency & Memory Model — дополнительные разделы 7–17 | 46291 | Supplement | Unverified | Not established | Not established |
| CYR-DOC-0030 | 30 | Cyrastra FFI Concurrency & Thread Safety Specification v0.1 | 58314 | Specification | Partial / Missing | Not established | Not established |
| CYR-DOC-0031 | 31 | Cyrastra Architecture Consistency Audit v0.2 | 92741 | Audit / Review | Partial / Missing | Open / preliminary | Not established |
| CYR-DOC-0032 | 32 | Cyrastra Concurrency–FFI Integration Specification v0.1 | 73916 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0033 | 33 | Cyrastra Concurrency–FFI Integration Decision Record v0.1 | 82643 | Decision Record | Partial / Missing | Proposed | Not established |
| CYR-DOC-0034 | 34 | Cyrastra Ownership–Concurrency–Runtime–FFI Compatibility Matrix v0.1 | 64183 | Specification | Partial / Missing | Draft | Not established |
| CYR-DOC-0035 | 35 | Cyrastra Send & Sync Semantics Specification v0.1 | 74826 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0036 | 36 | Cyrastra Atomic Operations & Memory Ordering Specification v0.1 | 39175 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0037 | 37 | Cyrastra Synchronization Primitives Specification v0.1 | 56382 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0038 | 38 | Cyrastra Channels & Message Passing Specification v0.1 | 68427 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0039 | 39 | Cyrastra Task Groups & Structured Concurrency Specification v0.1 | 59216 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0040 | 40 | Cyrastra Threading & Scheduler Specification v0.1 | 73582 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0041 | 41 | Cyrastra Runtime Architecture & Lifecycle Specification v0.2 | 63842 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0042 | 42 | Cyrastra Runtime API & Standard Library Integration Specification v0.1 | 49271 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0043 | 43 | Cyrastra Runtime ABI & Internal Interface Specification v0.1 | 57420 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0044 | 44 | Cyrastra Runtime Bootstrap & Process Lifecycle Specification v0.1 | 68135 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0045 | 45 | Cyrastra Process & Environment API Specification v0.1 | 68435 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0046 | 46 | Cyrastra Filesystem & Path Semantics Specification v0.1 | 59248 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0047 | 47 | Cyrastra Memory-Mapped Files & Virtual Memory API Specification v0.1 | 73952 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0048 | 48 | Cyrastra Memory Manager & Allocation Strategy Specification v0.1 | 82615 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0049 | 49 | Cyrastra Memory Safety & Runtime Verification Specification v0.1 | 85362 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0050 | 50 | Cyrastra Memory Model & Pointer Provenance Specification v0.1 | 93642 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0051 | 51 | Cyrastra Unsafe Code & Safety Contracts Specification v0.1 | 47291 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0052 | 52 | Cyrastra Memory Testing & Sanitizer Integration Specification v0.1 | 59382 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0053 | 53 | Cyrastra Runtime Diagnostics & Crash Reporting Specification v0.1 | 61847 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0054 | 54 | Cyrastra Logging & Observability Specification v0.1 | 72416 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0055 | 55 | Cyrastra Configuration & Environment Management Specification v0.1 | 83519 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0056 | 56 | Cyrastra Application Lifecycle & Service Management Specification v0.1 | 58371 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0057 | 57 | Cyrastra Architecture Master Specification v0.1 | 59364 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0058 | 58 | Cyrastra Application Hosting & Multi-Instance Runtime Specification v0.1 | 62741 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0059 | 59 | Cyrastra Incremental Compilation & Build Cache Specification v0.1 | 91462 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0060 | 60 | Cyrastra Linker & Binary Artifact Model Specification v0.1 | 83619 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0061 | 61 | Cyrastra Dynamic Library Loading & Module Runtime Specification v0.1 | 59238 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0062 | 62 | Cyrastra Hot Reload & Live Code Update Specification v0.1 | 73928 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0063 | 63 | Cyrastra Workspace & Monorepo Management Specification v0.1 | 83527 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0064 | 64 | Cyrastra Build Orchestration & Task Graph Specification v0.1 | 92753 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0065 | 65 | Cyrastra Build Reproducibility & Deterministic Compilation Specification v0.1 | 58319 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0066 | 66 | Cyrastra Compiler Toolchain Management Specification v0.1 | 49263 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0067 | 67 | Cyrastra SDK & Platform Toolchain Integration Specification v0.1 | 62841 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0068 | 68 | Cyrastra Platform Capabilities & Feature Detection Specification v0.1 | 73915 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0069 | 69 | Cyrastra Hardware Abstraction Layer (HAL) Specification v0.1 | 82736 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0070 | 70 | Cyrastra Project Status & Architecture Gap Analysis Audit v0.1 | 93617 | Audit / Review | Partial / Missing | Open / preliminary | Not established |
| CYR-DOC-0071 | 71 | Cyrastra Architecture Decision Consolidation Specification v0.1 | 49286 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0072 | 72 | Cyrastra Language Grammar Completion Specification v0.1 | 58326 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0073 | 73 | Cyrastra Type Inference & Trait Resolution Specification v0.1 | 72941 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0074 | 74 | [Cyrastra Smart Passing Formal Semantics Specification v0.2](specifications/CYR-DOC-0074_Smart_Passing_Formal_Semantics_v0.2.md) (new edition; v0.1 lost) | 85371 | Specification | Lost — Owner Declared (v0.1); v0.2 authored from surviving archive summaries and current contracts | Draft / Proposed | Not established |
| CYR-DOC-0075 | 75 | Cyrastra Calling Convention & Function ABI Specification v0.1 | 93651 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0076 | 76 | Cyrastra Type Layout & Data Representation Specification v0.1 | 62839 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0077 | 77 | Cyrastra Struct, Class & Object Model Specification v0.1 | 59271 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0078 | 78 | Cyrastra Constructors & Initialization Semantics Specification v0.1 | 73951 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0079 | 79 | Cyrastra Methods, Receivers & Method Dispatch Specification v0.1 | 82641 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0080 | 80 | Cyrastra Trait Objects & Dynamic Dispatch Specification v0.1 | 48162 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0081 | 81 | Cyrastra Trait Composition & Supertrait Semantics Specification v0.1 | 59382 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0082 | 82 | Cyrastra Trait Implementation & Coherence Rules Specification v0.1 | 73825 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0083 | 83 | [Cyrastra Place Model & Borrow Checking IR Contract Specification v0.2](specifications/CYR-DOC-0083_Place_Model_Borrow_Checking_IR_Contract_v0.2.md) (new edition; v0.1 lost) | 94110 | Specification | Lost — Owner Declared (v0.1); v0.2 authored from surviving summaries | Draft / Proposed | Not established |
| CYR-DOC-0084 | 84 | [Cyrastra Typed AST & Frontend Intermediate Representation Specification v0.2](specifications/CYR-DOC-0084_Typed_AST_Frontend_IR_v0.2.md) (new edition; v0.1 lost) | 94111 | Specification | Lost — Owner Declared (v0.1); v0.2 authored from surviving archive summaries and integration material | Draft / Proposed | Not established |
| CYR-DOC-0085 | 85 | [Cyrastra Frontend Pass Manager & Semantic Pipeline Specification v0.2](specifications/CYR-DOC-0085_Frontend_Pass_Manager_Semantic_Pipeline_v0.2.md) (new edition; v0.1 lost) | 94112 | Specification | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry summary and current frontend/IR integration contracts | Draft / Proposed | Not established |
| CYR-DOC-0086 | 86 | [Cyrastra Compiler Context, Compilation Session & Multi-Project Compilation Specification v0.8](specifications/CYR-DOC-0086_Compiler_Context_Compilation_Session_Multi_Project_Compilation_v0.8.md) (new edition; v0.1 lost) | 94113 | Specification | Lost — Owner Declared (v0.1); v0.8 is a versioned new edition, not a reconstruction | Draft / Proposed | Not established |
| CYR-DOC-0087 | 87 | [Cyrastra Frontend Pipeline Conformance & Verification Specification v0.2](specifications/CYR-DOC-0087_Frontend_Pipeline_Conformance_Verification_v0.2.md) (new edition; v0.1 lost) | 94114 | Specification | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry summary and current frontend/session/lowering contracts | Draft / Proposed | Not established |
| CYR-DOC-0088 | 88 | [Cyrastra Frontend–IR Boundary & Lowering Contract Specification v0.2](specifications/CYR-DOC-0088_Frontend_IR_Boundary_Lowering_Contract_v0.2.md) (new edition; v0.1 lost) | 94115 | Specification | Lost — Owner Declared (v0.1); v0.2 authored from surviving archive integration material | Draft / Proposed | Not established |
| CYR-DOC-0089 | 89 | [Cyrastra IR Core Instruction Set & Value Model Specification v0.2](specifications/CYR-DOC-0089_IR_Core_Instruction_Set_Value_Model_v0.2.md) (new edition; v0.1 lost) | 94116 | Specification | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry summary and integration audit material | Draft / Proposed | Not established |
| CYR-DOC-0090 | 90 | [Cyrastra IR Memory, Addressing & Pointer Semantics Specification v0.2](specifications/CYR-DOC-0090_IR_Memory_Addressing_Pointer_Semantics_v0.2.md) (new edition; v0.1 lost) | 94117 | Specification | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry summary and integration audit material | Draft / Proposed | Not established |
| CYR-DOC-0091 | 91 | [Cyrastra IR Control Flow Graph & Dominance Analysis Specification v0.2](specifications/CYR-DOC-0091_IR_CFG_Dominance_Analysis_v0.2.md) (new edition; v0.1 lost) | 94118 | Specification | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry summary and integration audit material | Draft / Proposed | Not established |
| CYR-DOC-0092 | 92 | [Cyrastra IR Optimization Framework & Pass Manager Specification v0.2](specifications/CYR-DOC-0092_IR_Optimization_Framework_Pass_Manager_v0.2.md) (new edition; v0.1 lost) | 94119 | Specification | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry summary and current IR integration contracts | Draft / Proposed | Not established |
| CYR-DOC-0093 | 93 | Cyrastra IR Alias Analysis & Memory Dependence Specification v0.2 (new edition) | 94120 | Specification | Lost — Owner Declared (v0.1); v0.2 created | Draft / Proposed | Not established |
| CYR-DOC-0094 | 94 | [Cyrastra IR Type System & Layout Semantics Specification v0.2](specifications/CYR-DOC-0094_IR_Type_System_Layout_Semantics_v0.2.md) (new edition; v0.1 lost) | 94121 | Specification | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry and integration summaries | Draft / Proposed | Not established |
| CYR-DOC-0095 | 95 | [Cyrastra IR Calling Convention & Function ABI Specification v0.2](specifications/CYR-DOC-0095_IR_Calling_Convention_Function_ABI_v0.2.md) (new edition; v0.1 lost) | 94122 | Specification | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry and integration summaries | Draft / Proposed | Not established |
| CYR-DOC-0096 | 96 | [Cyrastra IR Instruction Selection & Machine Code Generation Specification v0.2](specifications/CYR-DOC-0096_IR_Instruction_Selection_Machine_Code_Generation_v0.2.md) (new edition; v0.1 lost) | 94123 | Specification | Lost — Owner Declared (v0.1); v0.2 authored from surviving registry and integration summaries | Draft / Proposed | Not established |
| CYR-DOC-0097 | 97 | Cyrastra Linker, Symbol Resolution & Binary Linking Specification v0.1 | 94101 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0098 | 98 | Cyrastra Executable Format, Runtime Bootstrap & Program Startup Specification v0.1 | 94102 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0099 | 99 | Cyrastra Binary Format & Artifact Metadata Specification v0.1 | 94103 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0100 | 100 | Cyrastra Runtime Loader & Dynamic Module Loading Specification v0.1 | 94104 | Specification | Unverified | Not established | Not established |
| CYR-DOC-0101 | 101 | Cyrastra Module System & Runtime Reflection Specification v0.1 | 94105 | Specification | Unverified | Not established | Not established |

## Дополнительно зарегистрированные archive-derived specifications

| Canonical ID | № | Документ | Legacy ID | Type | Source verification | Design status | Implementation status |
|---|---:|---|---:|---|---|---|---|
| CYR-DOC-0102 | 102 | Cyrastra Generic Constraints & Where Clauses Semantics Specification v0.1 | — | Specification | Partial — archive text available | Draft / Proposed | Not established |
| CYR-DOC-0103 | 103 | Cyrastra Generic Associated Types & Associated Type Semantics Specification v0.1 | — | Specification | Partial — archive text available | Draft / Proposed | Not established |
| CYR-DOC-0104 | 104 | Cyrastra Generic Functions & Monomorphization Semantics Specification v0.1 | — | Specification | Partial — archive text available | Draft / Proposed | Not established |

## Дополнительно зарегистрированные новые редакции

| Canonical ID | № | Документ | Legacy ID | Type | Source verification | Design status | Implementation status |
|---|---:|---|---:|---|---|---|---|
| CYR-DOC-0105 | 105 | [Cyrastra Self-Hosting & Compiler Bootstrap Specification v0.2](specifications/CYR-DOC-0105_Self_Hosting_Compiler_Bootstrap_v0.2.md) (new edition; v0.1 lost) | — | Specification | Lost — Owner Declared (v0.1); v0.2 authored from surviving stage summary and current build/compiler contracts | Draft / Proposed | Not established |
| CYR-DOC-0106 | 106 | [Cyrastra Async I/O & Event Loop Specification v0.2](specifications/CYR-DOC-0106_Async_IO_Event_Loop_v0.2.md) (new edition; v0.1 lost) | — | Specification | Lost — Owner Declared (v0.1); v0.2 authored from surviving architecture summary and current runtime/IR contracts | Draft / Proposed | Not established |

Эти документы являются новыми редакциями двух owner-declared lost originals. Они не относятся к archive-derived extraction sections 16/22/24 и не доказывают наличие реализации.

These records were added after identifying complete Draft / Proposed sections 16, 22, and 24 in the master archive. Standalone files preserve the archived text with explicit provenance; the original independent WritingBlock/file was not confirmed. These are not replacements for lost originals and are not Accepted specifications.

## Коллизии Legacy ID

| Legacy ID | Записи |
|---|---|
| 58326 | №12 — Security & Safety; №72 — Language Grammar Completion |
| 59382 | №52 — Memory Testing & Sanitizer Integration; №81 — Trait Composition & Supertrait Semantics |
| 92741 | №24 — Architecture Consistency Audit v0.1; №31 — Architecture Consistency Audit v0.2 |

`82741` встречается только в записи №10 и **не является коллизией**.

Коллизии Legacy ID не исправляются переименованием исходных документов в этом реестре. Canonical ID обеспечивает однозначную идентичность, Legacy ID сохраняется для трассируемости.

## Ограничения источника и follow-up

- **№18:** предложение; исходный WritingBlock не подтверждён.
- **№24 и №31:** предварительные аудиты, не построчная проверка всех оригиналов.
- **№28:** первоначальный документ неполон; Legacy ID отсутствует.
- **№30:** полный текст FFI Concurrency & Thread Safety не подтверждён.
- **№33:** Decision Record имеет статус Proposed.
- **№34:** Compatibility Matrix имеет статус Draft.
- **№70:** инвентаризация статусов не доказывает реализацию.
- **№83–96:** owner-declared lost; only short summaries survive. New editions or scope-merger decisions are required.
- **Sections 16, 22, 24 of the master archive:** complete Draft / Proposed text survives; standalone archive-derived records CYR-DOC-0102–0104 now preserve it with provenance.
- Для остальных записей `Unverified` означает, что в рамках этого реестра не выполнена отдельная проверка полного оригинала.

## Рекомендуемое дальнейшее ведение

1. Проверить доступность полного оригинала каждой записи и обновить Source verification.
2. Разрешить три группы коллизий Legacy ID отдельными решениями, не теряя исторической трассируемости.
3. Проставить Design status только по явным решениям владельца проекта.
4. Проставлять Implementation status только по результатам реализации и проверок.
5. Добавлять зависимости между документами после сверки их содержания.

---

**Важно:** Canonical ID в этом файле — предложенная нормализация реестра. Она не изменяет Legacy ID внутри исходных спецификаций и не утверждает архитектурные решения.

## Дополнительно зарегистрированные P1-01 engineering audit artifacts

| Документ | Тип | Статус дизайна | Статус реализации |
|---|---|---|---|
| [P1-01 Frontend Readiness Matrix](Cyrastra_P1_01_Frontend_Readiness_Matrix_2026-12-22.md) | Engineering readiness assessment | Draft / Proposed | Not implemented |
| [P1-01 Frontend-to-IR Implementation Contract Proposal](Cyrastra_P1_01_Frontend_to_IR_Implementation_Contract_Proposal_2026-12-22.md) | Implementation-boundary proposal | Draft / Proposed | Not implemented |
| [P1-01 Pre-Gate Engineering Scaffolding Readiness Audit](Cyrastra_P1_01_PreGate_Engineering_Scaffolding_Readiness_Audit_2026-12-22.md) | Repository/readiness audit | Draft / Proposed | Not implemented |
| [P1-01 Owner Decision Packet](Cyrastra_P1_01_Owner_Decision_Packet_2026-12-22.md) | Gate A/Gate B owner decision consolidation | Draft / Proposed | Not implemented |
| [Gate B P1-01 Decision-ID Scope and Readiness Audit](Cyrastra_Gate_B_P1_01_Decision_ID_Scope_and_Readiness_Audit_2026-12-22.md) | P1-01 scope audit across IR/CFG/TYPE/ABI/PLACE/SP/LOWER decision IDs | Draft / Proposed | Not implemented |

Эти supporting artifacts не являются новыми canonical CYR-DOC specifications и не меняют статусы исходных authority documents, Gate A или Gate B.


## Repository-wide audit and navigation artifacts

| Документ | Тип | Статус | Назначение |
|---|---|---|---|
| [Full Project Audit (2026-12-22)](Cyrastra_Full_Project_Audit_2026-12-22.md) | Repository-wide audit | Findings recorded; no new owner decisions | Current branch/tree, files, architecture, decisions, implementation and CI baseline. |
| [Project Document Index (2026-12-22)](Cyrastra_Project_Document_Index_2026-12-22.md) | Navigation inventory | Snapshot of `develop` | Lists all 102 Markdown files under `docs/` in the updated snapshot; not a normative authority register. |
| [P1-01 Call Graph, Effects and Termination Closure Audit](Cyrastra_P1_01_Call_Graph_Effects_and_Termination_Closure_Audit_2026-12-22.md) | Gate A/B cross-contract audit | Draft / Proposed; no owner decision | Clarifies call-argument domain, acyclicity, call effects, conditional termination proof and argument/result boundary. |


| [P1-01 Bounded Source Grammar Approval Draft](Cyrastra_P1_01_Bounded_Source_Grammar_Approval_Draft_2026-12-22.md) | Gate A grammar/lexical approval package | Draft / Proposed; not normative; Path B not selected | Candidate EBNF, lexical decision inventory, semantic and diagnostic constraints, Gate A/Gate B traceability; no owner approval or implementation authorization. |
| [Gate A Historical Authority Recovery Check](Cyrastra_Gate_A_Historical_Authority_Recovery_Check_2026-12-22.md) | Gate A historical source authority availability audit | Draft / Proposed; bounded availability only | Rechecks connected Library and repository sources for six historical language authorities; does not declare them lost or select Path A/Path B. |
| [Gate A Seven Grammar Productions Closure Audit](Cyrastra_Gate_A_Seven_Grammar_Productions_Closure_Audit_2026-12-22.md) | Gate A grammar evidence/closure audit | Draft / Proposed; no owner decision | Classifies the seven required productions, lexical dependencies and concrete-grammar readiness; no syntax approval. |

Эти документы дополняют 106 Canonical ID и не создают новые CYR-DOC specification records.

## Дополнительно зарегистрированная E0 ADR proposal

| Документ | Тип | Статус дизайна | Статус реализации |
|---|---|---|---|
| [Stage 0 Implementation Language and Build System Proposal](ADR_Stage_0_Implementation_Language_and_Build_System_Proposal_2026-12-22.md) | Architecture Decision Record | Accepted by owner 2026-12-22 | E1 bootstrap skeleton implemented; Stage 0 CI #116 passed |

Фиксирует принятое решение C++20/CMake/LLVM C++ API/CTest/GoogleTest и initial Windows x64 host CI baseline. Stage 0 CI #116 подтверждает bootstrap skeleton и LLVM C++ link smoke; документ не закрывает Gate A/B и не доказывает компиляцию исходников Cyrastra.


## Дополнительно зарегистрированный Gate A decision aid

| Документ | Тип | Статус | Содержание / границы |
|---|---|---|---|
| [P1-01 Gate A Owner Decision Sheet](Cyrastra_P1_01_Gate_A_Owner_Decision_Sheet_2026-12-22.md) | Owner decision review aid | Draft / Proposed; ICP-1 status reconciled; other choices retain individual statuses | Consolidates AUTH-01, GA-01…GA-16, lexical decisions and Gate B cross-contract questions with options, recommendations and consequences. The canonical Gate A register remains authoritative. |


## Дополнительно зарегистрированный Gate B closure audit

| Документ | Тип | Статус | Содержание / границы |
|---|---|---|---|
| [Gate B Result and Return Transfer Closure Audit](Cyrastra_Gate_B_Result_Return_Transfer_Closure_Audit_2026-12-22.md) | Gate B cross-contract closure audit | Audit / Proposed; no owner decision | Separates logical result/return semantics, physical ABI result transfer and Smart Passing scope; enumerates SP-031 alternatives and required verifier/conformance evidence. |


| [Gate B Place / Ownership Non-Applicability Proof Audit](Cyrastra_Gate_B_Place_Ownership_NonApplicability_Proof_Audit_2026-12-22.md) | Gate B semantic proof audit | Audit / Proposed; no owner decision | Defines proof obligations and compiler-checkable evidence for omitting Place/ownership/initialization/Move/Borrow/Drop facts in the bounded P1-01 profile. Does not claim non-applicability is proven. |


| [Gate B Compiler-Owned Evidence Pipeline Audit](Cyrastra_Gate_B_Compiler_Owned_Evidence_Pipeline_Audit_2026-12-22.md) | Gate B architecture / evidence lifecycle audit | Audit / Proposed; no owner decision | Maps evidence producers/consumers, trust boundaries, snapshot-bound lifecycle, verifier handoffs and invalidation. No concrete API or implementation is approved. |


| [Gate B Evidence Lifecycle and Invalidation Contract Proposal](Cyrastra_Gate_B_Evidence_Lifecycle_and_Invalidation_Contract_Proposal_v0.2.0.md) | Gate B lifecycle / invalidation contract proposal | 0.2-draft / Proposed; non-normative | Reconciles selected EA-10/EA-11 producers; exact proof scopes, evidence/lifecycle schemas, validation and implementation remain Open. |


| [Gate B Evidence Pipeline Authority Reconciliation Audit](Cyrastra_Gate_B_Evidence_Pipeline_Authority_Reconciliation_Audit_2026-12-22.md) | Gate B cross-specification authority audit | Audit / Proposed; no owner decision | Reconciles evidence lifecycle with CYR-DOC-0083/0085/0086/0088/0092; separates semantic, frontend, session, lowering and IR pass-manager authority. |


| [P1-01 VLU Contract Closure Review](Cyrastra_P1_01_VLU_Contract_Closure_Review_2026-12-22.md) | P1-01 VLU closure and cross-specification review | Audit / Proposed; no owner decision | Separates artifacts, semantic facts, acceptance verdict and VLU capability; identifies 11 closure decisions and conformance requirements. |


| [P1-01 Frontend Semantic Fact Producer Matrix](Cyrastra_P1_01_Frontend_Semantic_Fact_Producer_Matrix_2026-12-22.md) | P1-01 semantic fact producer and authority audit | Audit / Proposed; no owner decision | Maps VLU-required fact families to authority, producer responsibility, identity, prerequisites, validity and closure status; no producer implementation is claimed. |


| [P1-01 Semantic Fact Minimum Set and Exclusion Proof Audit](Cyrastra_P1_01_Semantic_Fact_Minimum_Set_and_Exclusion_Proof_Audit_2026-12-22.md) | P1-01 semantic applicability and exclusion-proof audit | Audit / Proposed; no owner decision | Defines mandatory fact families and proof requirements before Place/ownership/effect/cleanup facts may be excluded; no proof producer or implementation is claimed. |


| [P1-01 Frontend Fact Dependency Graph and Stage Barriers Proposal](Cyrastra_P1_01_Frontend_Fact_Dependency_Graph_and_Stage_Barriers_Proposal_2026-12-22.md) | P1-01 frontend dependency/barrier proposal | Draft / Proposed; no owner decision | Candidate fact dependency graph, B0–B7 barriers, semantic cycles and module-context requirements; no pass implementation claimed. |


| [P1-01 Semantic Producer Closure Package](Cyrastra_P1_01_Semantic_Producer_Closure_Package_2026-12-22.md) | P1-01 semantic producer closure sequence and implementation authorization checklist | Draft / Proposed; no owner decision | Defines decision order, minimum producer contract fields, typed non-applicability proof requirements and conformance/implementation gates; no API or implementation claimed. |


| [GA-05 Source Type Identity and Value Semantics Closure Audit](Cyrastra_GA05_Source_Type_Identity_and_Value_Semantics_Closure_Audit_2026-12-22.md) | Gate A source type identity/value/ownership evidence audit | Audit / Proposed; ICP-1 Option A direction accepted; detailed contract open | Separates source Type identity, representation, alias policy, parameter/result transfer, address observability and ownership/Drop; no type approved. |


| [GA-05 Decision Simulation](Cyrastra_GA05_Decision_Simulation_2026-12-22.md) | Gate A/Gate B option comparison for the bounded P1-01 source type profile | Engineering comparison / Proposed; no owner decision | Compares narrow by-value Int64, Int64 with Place/ownership facts, and deferral with P1-01 re-scope; recommendation is not a decision. |


| [Initial Compiler Profile A Decision](Cyrastra_Initial_Compiler_Profile_A_Decision_2026-12-22.md) | Owner decision record for the first working compiler profile | Accepted by owner 2026-12-22; ICP-1 only | Selects narrow immutable by-value Int64 for the first compiler, explicitly preserves broader language capabilities for later profiles, and records closure/implementation prerequisites. |



### Current decision-state note — 2026-12-22

The Registry records both historical review artifacts and later owner decisions. The accepted ICP-1 decision supersedes pre-decision status summaries only for the initial compiler profile direction. AUTH-01 Path A/Path B remains unselected; the detailed GA-05 contract and Gate A/Gate B remain open. Draft/proposal documents remain non-normative unless explicitly approved in the canonical decision record.



### AUTH-01 archive content traceability audit — 2026-12-22

Added `Cyrastra_AUTH01_Master_Archive_Content_Traceability_Audit_2026-12-22.md`, a non-normative audit mapping surviving consolidated-archive evidence for CYR-DOC-0001/0002/0003/0025/0026/0072. This does not change any Source Verification Matrix status. Archive §§27 and 30 are later Draft / Proposed resolution passes, not authenticated originals; all six historical records remain Unverified.
### AUTH-01 evidence refinement — CYR-DOC-0003 and CYR-DOC-0026

The Source Verification Matrix now records additional archive evidence from §§36 and 38: later semantic frontend stage/invariant material for CYR-DOC-0003 and later evaluation-order/CFG/divergence/suspension integration material for CYR-DOC-0026. These sections are Draft/Proposed integration-audit content, not authenticated original specifications. Both records remain Unverified.


## Legacy-ID collision inventory — 2026-12-22

A complete scan of the 106 registry rows confirms exactly three duplicated non-empty Legacy IDs:

| Legacy ID | Canonical records | Document titles |
|---|---|---|
| 58326 | CYR-DOC-0012; CYR-DOC-0072 | Security & Safety Specification v0.1; Language Grammar Completion Specification v0.1 |
| 59382 | CYR-DOC-0052; CYR-DOC-0081 | Memory Testing & Sanitizer Integration Specification v0.1; Trait Composition & Supertrait Semantics Specification v0.1 |
| 92741 | CYR-DOC-0024; CYR-DOC-0031 | Architecture Consistency Audit v0.1; Architecture Consistency Audit v0.2 |

Canonical IDs remain unique and unchanged. Legacy IDs are source metadata and must not be silently reassigned. For CYR-DOC-0072, Legacy ID 58326 is not a unique locator until the original source evidence resolves the collision. No source status is changed.


### 2026-12-23 — P1-01 minimal normative change-set execution plan

Added [P1-01 Minimal Normative Change-Set Execution Plan](Cyrastra_P1_01_Minimal_Normative_Change_Set_Execution_Plan_2026-12-23.md). This is a non-normative sequencing and de-duplication aid. It reuses existing Gate A/Gate B owner documents and proposes targeted amendments rather than parallel specifications. AUTH-01 remains unselected; no proposal is promoted to normative authority; Gate A/B remain Open.


### 2026-12-23 — P1-01 clause-level normative edit checklist

Added [P1-01 Clause-Level Normative Edit Checklist](Cyrastra_P1_01_Clause_Level_Normative_Edit_Checklist_2026-12-23.md). It maps Gate A GA-01…GA-16 and Gate B IR/CFG/TYPE/ABI/PLACE/SP/LOWER decisions to their existing owning documents, minimum edit/disposition, closure evidence and upstream blockers. It is an editorial navigation aid only; no normative authority or owner decision is created.


### 2026-12-23 — Identity, snapshot and VLU cross-specification audit

Added `Cyrastra_P1_01_Identity_Snapshot_VLU_Cross_Spec_Contradiction_Audit_2026-12-23.md`. The audit reviewed CYR-DOC-0084/0085/0086/0088/0089/0094/0095 and the VLU closure review. It found no unconditional direct contradiction, but identified seven closure seams: target-independent VLU vs target-bearing snapshot identity; Symbol→Function→LogicalSignature mapping; module-context dependencies; source-to-IR type mapping; fact closure/atomic acceptance; verifier stage claims; conditional Place/ownership/Drop applicability. All remain proposals/open; no owner decisions changed.


### 2026-12-23 — Smart Passing / ABI / Place / IR cross-specification audit

Added `Cyrastra_SmartPassing_ABI_Place_IR_Cross_Spec_Audit_2026-12-23.md`. It reviews 0074/0083/0089/0090/0094/0095 and the Smart Passing technical register. No unconditional direct contradiction was established; eight open seams cover package API, PPP-vs-ABI-only route, verifier responsibility, physical-carrier identity, strategy legality, SP-031 result scope, invalidation/determinism and package lifecycle. No authority status or owner decision changed.


### 2026-12-23 — Compiler Pipeline & Build Architecture audit

Added `Cyrastra_Compiler_Pipeline_Build_Architecture_Audit_2026-12-23.md`. The audit checks the actual source tree, CMake graph, driver and CI workflows against the planned pipeline and artifact UX. It records seven findings: absent source compiler stages (expected and gated), inconsistent CMake test-option semantics, future target-boundary policy, LLVM smoke evidence limits, dependency reproducibility, Windows-only host CI evidence and unimplemented user build/cache UX. No normative authority or gate status changed.

## Дополнительно зарегистрированный инфраструктурный аудит — 2026-12-23

| Документ | Тип | Статус | Содержание / границы |
|---|---|---|---|
| [Compilation Session & Frontend Infrastructure Audit](Cyrastra_Compilation_Session_Frontend_Infrastructure_Audit_2026-12-23.md) | Stage 0 implementation/readiness audit | Non-normative; no owner decision | Reviews CompilationSession, FrontendInvocation, SourceManager, diagnostics, multi-file/parallel boundaries and driver behavior. Records CSI-01…CSI-08; no language authority or Gate A/Gate B status changes. |

## Дополнительный аудит AST / NameTable / Arena — 2026-12-23

| Документ | Тип | Статус | Содержание / границы |
|---|---|---|---|
| [AST, NameTable & Arena Infrastructure Audit](Cyrastra_AST_NameTable_Arena_Infrastructure_Audit_2026-12-23.md) | Stage 0 implementation audit | Non-normative; no owner decision | Generic AST graph, qualified IDs, Arena lifetime, exact-byte name interning, test coverage and language-authority boundaries. Records AST-01…AST-05 and NAME-01…NAME-05. |

## Дополнительный аудит Source Lifecycle / Diagnostics — 2026-12-23

| Документ | Тип | Статус | Содержание / границы |
|---|---|---|---|
| [Source Lifecycle & Diagnostics Revalidation Audit](Cyrastra_SourceLifecycle_Diagnostics_Revalidation_Audit_2026-12-23.md) | Stage 0 implementation audit | Non-normative; no owner decision | Revalidates SourceManager/SourceFile/CompilationSession/FrontendInvocation/DiagnosticEngine lifetime, mutation visibility, source provenance and test coverage. Records SLD-01…SLD-06; no source-language or gate status changes. |

## SourceSpan / Byte-Coordinate Boundary Audit — 2026-12-23

| Document | Type | Status | Scope |
|---|---|---|---|
| [SourceSpan & Byte-Coordinate Boundary Audit](Cyrastra_SourceSpan_ByteCoordinates_Boundary_Audit_2026-12-23.md) | Stage 0 implementation audit | Non-normative | Reviews half-open byte spans, file-bound checks, LF line indexing, EOF behavior, UTF-8/display-column boundary and diagnostic location presentation. Records COORD-01…COORD-06; no source-language authority or gate status change. |


## Дополнительный аудит Diagnostic Subsystem — 2026-12-23

| Документ | Тип | Статус | Содержание / границы |
|---|---|---|---|
| [Diagnostic Subsystem Implementation Audit](Cyrastra_Diagnostic_Subsystem_Implementation_Audit_2026-12-23.md) | Stage 0 implementation audit | Non-normative; no owner decision | Reviews Diagnostic/DiagnosticEngine/CompilationSession reporting: owned payload, severity/error accounting, source-span validation, producer provenance, ordering, related locations, recovery, renderer and test gaps. Records DIAG-01…DIAG-08; no GA-16 or source-language policy is approved. |


## SourceManager identity and registration audit — 2026-12-23

| Document | Type | Status | Scope |
|---|---|---|---|
| [SourceManager Identity & Source Registration Audit](Cyrastra_SourceManager_Identity_Registration_Audit_2026-12-23.md) | Stage 0 implementation audit | Non-normative; no owner decision | Reviews manager-qualified SourceId, in-memory registration, immutable SourceFile storage, duplicate names, opaque source names, append-only source set, lifetime, concurrency and tests. Records SRCM-01…SRCM-08. Does not approve filesystem, module, import or snapshot semantics. |
\n\n## CompilationSession / FrontendInvocation boundary audit — 2026-12-23\n\n| Документ | Тип | Статус | Scope |\n|---|---|---|---|\n| [CompilationSession / FrontendInvocation Boundary Audit](Cyrastra_CompilationSession_Invocation_Boundary_Audit_2026-12-23.md) | Stage 0 implementation audit | Non-normative; no owner decision | Reviews invocation identity, source membership, shared diagnostics, snapshot/transaction boundaries, state lifetime, reset/retry and project-context separation. Records CSI2-01…CSI2-08. |\n\n\n## Project Context / Module / Build boundary audit — 2026-12-23\n\n| Документ | Тип | Статус | Scope |\n|---|---|---|---|\n| [Project Context, Module & Build Boundary Audit](Cyrastra_ProjectContext_Module_BuildBoundary_Audit_2026-12-23.md) | Cross-layer architecture audit | Non-normative; no owner decision | Separates project/build orchestration, source loading, snapshots, language modules, compiler context/session, frontend invocation and artifact/cache responsibilities. Records PCB-01…PCB-10. |\n\n\n## CYR-DOC-0007 / CYR-DOC-0086 cross-specification audit — 2026-12-23\n\n| Документ | Тип | Статус | Scope |\n|---|---|---|---|\n| [CYR-DOC-0007 / CYR-DOC-0086 Project-Build & Compiler-Context Cross-Specification Audit](Cyrastra_CYR0007_CYR0086_ProjectBuild_Context_CrossSpec_Audit_2026-12-23.md) | Source-availability and authority-boundary audit | Non-normative; no owner decision | Audits available 0086 v0.2 text and checks 0007 source availability; records XSP-01…XSP-09. 0007 remains Unverified and no standalone source is present in the inspected repository tree. |\n\n\n## Build Cache / Orchestration / Reproducibility / Toolchain / SDK audit — 2026-12-23\n\n| Документ | Тип | Статус | Scope |\n|---|---|---|---|\n| [Build Cache, Orchestration, Reproducibility, Toolchain & SDK Boundary Audit](Cyrastra_BuildCache_Orchestration_Reproducibility_Toolchain_SDK_Audit_2026-12-23.md) | Cross-layer implementation/evidence audit | Non-normative; no owner decision | Reviews source availability for CYR-DOC-0059/0064/0065/0066/0067, current CMake/CI and toolchain evidence. Records BCRT-01…BCRT-12. All five originals remain Unverified. |\n\n\n## Workspace / Module System / Runtime Reflection boundary audit — 2026-12-23\n\n| Документ | Тип | Статус | Scope |\n|---|---|---|---|\n| [Workspace, Module System & Runtime Reflection Boundary Audit](Cyrastra_Workspace_ModuleSystem_RuntimeReflection_Boundary_Audit_2026-12-23.md) | Source-availability and architecture-boundary audit | Non-normative; no owner decision | Checks source availability for CYR-DOC-0063/0101 and adjacent runtime/linker authorities; records WMR-01…WMR-12. Both 0063 and 0101 remain Unverified; standalone originals were not found in inspected tree. |\n

## Type Inference / Generics / Traits / Monomorphization integrated audit — 2026-12-23

| Документ | Тип | Статус | Scope |
|---|---|---|---|
| [Type Inference, Generics, Traits & Monomorphization Integrated Closure Audit](Cyrastra_TypeInference_Generics_Traits_Monomorphization_Integrated_Audit_2026-12-23.md) | Cross-specification closure audit | Non-normative; no owner decision | Reconciles available archive-derived 0102–0104 drafts with Unverified source authorities and downstream frontend/IR/ABI/cache boundaries. Records TGM-01…TGM-17. |


## Trait Implementation / Coherence / Supertraits audit — 2026-12-23

| Документ | Тип | Статус | Scope |
|---|---|---|---|
| [Trait Implementation, Coherence & Supertrait Closure Audit](Cyrastra_TraitImplementation_Coherence_Supertraits_Audit_2026-12-23.md) | Cross-specification closure audit | Non-normative; no owner decision | Reviews surviving summaries of archive §§19–20 and records COH-01…COH-18. Full original section bodies were not present in the inspected repository; CYR-DOC-0081/0082 remain Unverified. |


## Trait Objects / Dynamic Dispatch / Object Safety audit — 2026-12-23

| Документ | Тип | Статус | Scope |
|---|---|---|---|
| [Trait Objects, Dynamic Dispatch, Object Safety & ABI Closure Audit](Cyrastra_TraitObjects_DynamicDispatch_ObjectSafety_ABI_Audit_2026-12-23.md) | Cross-specification closure audit | Non-normative; no owner decision | Reviews surviving 0103 GAT/object-safety text and 0084/0088/0095 v0.2 boundaries. Records TO-01…TO-22. CYR-DOC-0080 and source ABI/lifetime authorities remain Unverified; no object representation or dispatch rule approved. |


## Methods / Receivers / Dispatch audit — 2026-12-23

| Документ | Тип | Статус | Scope |
|---|---|---|---|
| [Methods, Receivers & Dispatch Closure Audit](Cyrastra_Methods_Receivers_Dispatch_Closure_Audit_2026-12-23.md) | Cross-specification closure audit | Non-normative; no owner decision | Records METH-01…METH-22 from registry and surviving archive §36 pipeline/overload summaries. CYR-DOC-0079 original remains Unverified; exact receiver syntax and overload policy are not approved. |


## Constructors / Initialization Semantics audit — 2026-12-23

| Документ | Тип | Статус | Scope |
|---|---|---|---|
| [Constructors & Initialization Semantics Closure Audit](Cyrastra_Constructors_Initialization_Semantics_Closure_Audit_2026-12-23.md) | Source-authority / cross-specification closure audit | Non-normative; no owner decision | Records INIT-01…INIT-23 from registry and surviving ownership/Place/Smart Passing/ABI evidence. CYR-DOC-0078 original remains Unverified; no constructor syntax, field order, default initialization, partial-construction or Drop/unwind policy is approved. |


## Nominal Types / Aggregates / Layout audit — 2026-12-23

| Документ | Тип | Статус | Scope |
|---|---|---|---|
| [Nominal Types, Aggregates & Layout Closure Audit](Cyrastra_Nominal_Types_Aggregates_Layout_Closure_Audit_2026-12-23.md) | Source-authority / cross-specification closure audit | Non-normative; no owner decision | Records AGG-01…AGG-26. CYR-DOC-0025/0076/0077 originals remain Unverified; 0083/0084/0088/0090/0094/0096 v0.2 are Draft/Proposed IR editions, not source authorities. No aggregate inventory, nominal equality, field layout or object representation approved. |


## Ownership / Borrowing / Lifetime / Memory integration audit — 2026-12-23

| Документ | Тип | Статус | Scope |
|---|---|---|---|
| [Ownership, Borrowing, Lifetime & Memory Integration Closure Audit](Cyrastra_Ownership_Borrowing_Lifetime_Memory_Integration_Closure_Audit_2026-12-23.md) | Source-authority / cross-specification closure audit | Non-normative; no owner decision | Records MEM-01…MEM-26. CYR-DOC-0027/0050/0051/0076 and related runtime/concurrency authorities remain Unverified or Partial/Missing; 0074/0083/0090 v0.2 are Draft/Proposed, not accepted source authorities. No ownership, borrow, GC, Pin or unsafe rule approved. |


## Runtime / GC / Allocator / Roots / Safepoints audit — 2026-12-23

| Документ | Тип | Статус | Scope |
|---|---|---|---|
| [Runtime, GC, Allocator, Roots & Safepoints Architecture Audit](Cyrastra_Runtime_GC_Allocator_Roots_Safepoints_Architecture_Audit_2026-12-23.md) | Runtime/GC architecture and readiness audit | Non-normative; no owner decision | Records RTGC-01…RTGC-32. Runtime/GC source authorities remain Unverified or Partial/Missing; Managed Root Model and Safepoint/Root Map are Proposed. Separates compiler-internal Arena from future runtime allocators and R0/R1 first executable from conditional Managed GC. No GC algorithm or runtime API approved. |


## Concurrency / Threads / Tasks / Synchronization audit — 2026-12-23

| Документ | Тип | Статус | Scope |
|---|---|---|---|
| [Concurrency, Threads, Tasks & Synchronization Architecture Audit](Cyrastra_Concurrency_Threads_Tasks_Synchronization_Architecture_Audit_2026-12-23.md) | Cross-specification architecture/readiness audit | Non-normative; no owner decision | Records CONC-01…CONC-32. 0028/0030/0035–0041 remain Unverified or Partial/Missing; 0106 v0.2 remains Draft/Proposed with AIO-001…032 Open. Separates Task/Thread and Scheduler/Executor/ThreadPool/Event Loop; no scheduler, memory order, Send/Sync or cancellation policy approved. |


## Runtime Lifecycle / Process ABI / Bootstrap / Executable Model audit — 2026-12-23

| Документ | Тип | Статус | Scope |
|---|---|---|---|
| [Runtime Lifecycle, Process ABI, Bootstrap & Executable Model Audit](Cyrastra_Runtime_Lifecycle_Process_ABI_Bootstrap_Executable_Model_Audit_2026-12-23.md) | Runtime/process/executable readiness audit | Non-normative; no owner decision | Records EXE-01…EXE-28. Separates Stage 0 driver entry, platform process entry, Runtime bootstrap and Cyrastra source main. Windows x64 COFF fixtures remain object-level evidence only; no Cyrastra executable/startup/link pipeline exists. CYR-DOC-0097…0101 remain Unverified. |


## Linker / Object Model / Artifact Metadata audit — 2026-12-23

| Документ | Тип | Статус | Scope |
|---|---|---|---|
| [Linker, Object Model & Artifact Metadata Architecture Audit](Cyrastra_Linker_ObjectModel_ArtifactMetadata_Architecture_Audit_2026-12-23.md) | Linker/object/artifact readiness audit | Non-normative; no owner decision | Records LINK-01…LINK-34. Separates hand-authored LLVM IR COFF fixture evidence from Cyrastra source symbols, compiler-generated objects and executable linking. CYR-DOC-0097/0099, 0059, 0065–0067 remain Unverified; linker choice and artifact schema remain open. |


## FFI / ABI / Ownership / Callback / Bridge cross-specification audit — 2026-12-23

| Документ | Тип | Статус | Scope |
|---|---|---|---|
| [FFI ABI, Ownership, Callback & Bridge Cross-Specification Audit](Cyrastra_FFI_ABI_Ownership_Callback_Bridge_CrossSpec_Audit_2026-12-23.md) | Integrated FFI readiness audit | Non-normative; no owner decision | Records FFI-X-01…FFI-X-34. Separates source FFI, internal Runtime ABI, foreign ABI, platform ABI and bridge adapters; proposes F0–F6 staging. FFI authorities remain Unverified/Partial; no C/C++ ABI or FFI syntax is approved. |


## Standard Library / Core Library / Runtime API architecture audit — 2026-12-23

| Документ | Тип | Статус | Scope |
|---|---|---|---|
| [Standard Library, Core Library & Runtime API Architecture Audit](Cyrastra_StandardLibrary_Core_Runtime_API_Architecture_Audit_2026-12-23.md) | Standard Library/runtime readiness audit | Non-normative; no owner decision | Records STD-01…STD-38. Original Standard Library and Runtime/System API authorities remain Unverified. Separates language primitives, pure Core Library, memory/ownership support, platform APIs, data formats, async/concurrency and interop. Defines no public API or implementation permission. |


## Stage 0 Testing / CI / Fuzzing / Sanitizer / Conformance Evidence Audit — 2026-12-23

| Документ | Тип | Статус | Scope |
|---|---|---|---|
| [Stage 0 Testing, CI, Fuzzing, Sanitizer & Conformance Evidence Audit](Cyrastra_Stage0_Testing_CI_Fuzzing_Sanitizer_Conformance_Audit_2026-12-23.md) | Testing/CI implementation and evidence audit | Non-normative; no owner decision | Counts 56 GoogleTest unit cases + 2 CLI + 1 LLVM C++ link-smoke = 59 CTest cases. Separates hand-authored LLVM IR/COFF smoke from Cyrastra compiler evidence. Records QA-CI-01…16, QA-LANG-01…08, QA-HARD-01…06, QA-PERF-01…03 and QA-REL-01…04. No source compiler, conformance corpus, fuzz/sanitizer/static-analysis, benchmark or release pipeline is implemented. |

## vcpkg Manifest / Baseline Adoption Assessment — 2026-12-24

| Document | Type | Status | Scope |
|---|---|---|---|
| [vcpkg Manifest / Baseline Adoption Assessment](Cyrastra_vcpkg_Manifest_Baseline_Adoption_Assessment_2026-12-24.md) | Dependency reproducibility assessment | Non-normative; no dependency policy approved | Compares current classic-mode zlib/zstd installation with manifest mode and pinned baseline. Recommends a separate CI experiment; no manifest, baseline or version pin is adopted. |


## Isolated vcpkg Manifest-Mode CI Experiment — 2026-12-24

| Artifact | Type | Status | Scope |
|---|---|---|---|
| [vcpkg manifest-mode experiment workflow](../.github/workflows/vcpkg-manifest-experiment.yml) | Non-production CI experiment | Added; first run pending | Tests zlib/zstd manifest resolution, runner-derived baseline, LLVM 23.1.7 CMake integration, two clean configure/build/CTest runs and package inventory equality. Does not alter production dependency installation or approve a pinned baseline. |


| CYR-SPEC-P1-01 | P1-01 Bounded Source Language Specification | 0.1.0 | New authority, owner-authorized track; clauses pending individual approval | `docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.1.0.md` | 2026-12-24 | Path B; not a recovered historical document |


| Artifact | Type | Status | Scope |
|---|---|---|---|
| vcpkg manifest-mode experiment run #51441937400 | CI evidence | Success (with assertion-revision caveat) | Two isolated Windows x64 manifest-mode configure/build/CTest passes and identical package inventory. Run used pre-hardening workflow revision e965b97; corrected zlib assertion in ca9172 is not yet independently verified. Production classic mode unchanged. |


| CYR-P1-01-GRAMMAR-CANDIDATE | P1-01 Grammar Candidate | 0.1.0 | Proposed; review only, not normative | `docs/specifications/Cyrastra_P1_01_Grammar_Candidate_v0.1.0.md` | 2026-12-24 | New grammar candidate under Path B; no clause approved and no parser implementation authorized |


| CYR-P1-01-GA05-WORKSHEET | P1-01 GA-05 Closure Worksheet | 0.1.0 | Engineering decision aid; detailed clauses remain Open/Proposed | `docs/specifications/Cyrastra_P1_01_GA05_Closure_Worksheet_v0.1.0.md` | 2026-12-24 | Reconciles accepted ICP-1 premises and detailed D01–D12 choices after Path B selection |
| CYR-P1-01-GRAMMAR-AUDIT | P1-01 Grammar Consistency Audit | 0.1.0 | Audit; findings and corrections Proposed | `docs/specifications/Cyrastra_P1_01_Grammar_Consistency_Audit_v0.1.0.md` | 2026-12-24 | Identifies grammar candidate inconsistencies and unresolved lexical/name/call semantics |


| CYR-AUDIT-STAGE0-FRONTEND-FOUNDATION | Stage 0 Frontend Foundation Code Audit | 0.1.0 | Audit; follow-up hardening recommended | `docs/audits/Cyrastra_Stage0_Frontend_Foundation_Code_Audit_v0.1.0.md` | 2026-12-24 | Reviews source manager, spans, names, generic AST substrate, diagnostics, sessions, Arena, driver, CMake and tests |


| CYR-P1-01-GATE-B-CROSS-CONTRACT-AUDIT | P1-01 Gate B Cross-Contract Consistency Audit | 0.1.0 | Audit; recommendations only, no Gate B decision approved | `docs/audits/Cyrastra_P1_01_Gate_B_Cross_Contract_Consistency_Audit_v0.1.0.md` | 2026-12-24 | Reconciles logical IR, type/signature, call/effects, Place/ownership, ABI classifier, Smart Passing and verifier boundaries |


| CYR-P1-01-GATE-B-MINIMAL-CONTRACT | P1-01 Gate B Minimal Normative Contract Draft | 0.1.0 | Draft / Proposed; no owner decision approved | `docs/specifications/Cyrastra_P1_01_Gate_B_Minimal_Normative_Contract_Draft_v0.1.0.md` | 2026-12-24 | Consolidates proposed logical IR, SSA, type/signature, calls/effects, termination, Place/ownership, ABI, Smart Passing, verifier and conformance boundaries |

| CYR-P1-01-DECISION-READINESS-RECONCILIATION | P1-01 Gate A / Gate B Decision Readiness Reconciliation | v0.1.0 | Audit / Proposed | 2026-12-24 | `docs/audits/Cyrastra_P1_01_Gate_A_Gate_B_Decision_Readiness_Reconciliation_v0.1.0.md` | Reconciles Path B, layered GA-05 status, GA-06/07/08/09/13, grammar consistency, Place/ownership proof, ABI and SP-031 dependencies. No owner decisions or gate closures. |

| CYR-P1-01-GATE-A-OWNER-RESOLUTION-BATCH-1 | P1-01 Gate A Owner Resolution Packet, Batch 1 | v0.1.0 | Owner review / Proposed | 2026-12-24 | `docs/specifications/Cyrastra_P1_01_Gate_A_Owner_Resolution_Packet_Batch_1_v0.1.0.md` | Consolidates GA-05 D01–D12 recommendations with coupled GA-06/07/08/09/10/11/12/13 proposals, empty-list consistency, namespace questions and conformance families. No decisions approved. |


## P1-01 Gate B owner resolution packet — 2026-12-24

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-GATE-B-OWNER-RESOLUTION-BATCH-1 | P1-01 Gate B Owner Resolution Packet, Batch 1 | 0.1.0 | Owner review / Proposed; no decision approved | `docs/specifications/Cyrastra_P1_01_Gate_B_Owner_Resolution_Packet_Batch_1_v0.1.0.md` | 2026-12-24 | Maps canonical IR/TYPE/CFG/PLACE/ABI/SP decision IDs to owner documents, status, bounded recommendations, dependencies and conformance evidence. Gate A/B remain Open. |


## P1-01 Conformance fixture matrix — 2026-12-24

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.1.0 | Test-design proposal / Proposed; not executable | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.1.0.md` | 2026-12-24 | Traceable source, IR, CFG, Place, ABI, Smart Passing and cross-layer fixture scenarios with decision dependencies and lifecycle states. No tests are claimed implemented or passing. |
## New audit — 2026-12-24

| Document ID | Document | Version | Source / design status | Implementation status |
|---|---|---|---|---|
| CYR-P1-01-IMPLEMENTATION-READINESS-AUDIT | [P1-01 Implementation Readiness Audit](audits/Cyrastra_P1_01_Implementation_Readiness_Audit_v0.1.0.md) | 0.1.0 | Engineering audit; Proposed findings, not a normative specification | Not applicable; audit only |

The audit inspects the current C++20 build graph, Stage 0 driver, source/session/diagnostic/name/AST/arena foundations and selected unit/integration tests. It confirms reusable frontend-support infrastructure but no Cyrastra source compilation pipeline. Gate A and Gate B remain Open; this audit grants no implementation authorization and no compiler milestone credit.
## Canonical decision register reconciliation — 2026-12-24

| Document ID | Document | Version | Status |
|---|---|---|---|
| CYR-P1-01-CANONICAL-REGISTER-RECONCILIATION | [Canonical Decision Register Reconciliation](audits/Cyrastra_P1_01_Canonical_Decision_Register_Reconciliation_v0.1.0.md) | 0.1.0 | Cross-document audit / Proposed; not a decision or approval |

The audit identifies two superseded AUTH-01 “unselected” statements in historical Gate B crosswalk entries and confirms the current status: Path B selected; historical originals Unverified; ICP-1 Option A direction Accepted; detailed GA-05 Open / blocking; Gate A and Gate B Open. No owner decision changes.
## Grammar candidate clarification — 2026-12-24

| Document ID | Document | Version | Status |
|---|---|---|---|
| CYR-P1-01-GRAMMAR-CANDIDATE | [P1-01 Grammar Candidate](specifications/Cyrastra_P1_01_Grammar_Candidate_v0.1.1.md) | 0.1.1 | Proposed; non-normative; supersedes v0.1.0 |

Version 0.1.1 clarifies that GA-06/07/08/09/13 semantic restrictions and rejection cases are proposals conditional on owner approval. It explicitly preserves GA-07 Open, GA-08 Proposed/Open, GA-06 Proposed/Open, GA-09/GA-13 Proposed/Open, GA-05 Open/blocking, and the empty-parameter/argument grammar tension. No grammar clause is approved.


## Gate A decision dependency matrix — 2026-12-24

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-GATE-A-DECISION-SEQUENCING-MATRIX | P1-01 Gate A Decision Dependency and Sequencing Matrix | 0.1.0 | Engineering analysis / Proposed; no owner decisions approved | `docs/specifications/Cyrastra_P1_01_Gate_A_Decision_Dependency_and_Sequencing_Matrix_v0.1.0.md` | 2026-12-24 | Classifies GA-01…GA-16 by independent policy choices, coupled packages, closure-critical dependencies and explicit deferrals; sequences LEX-01…LEX-11 and separates Gate B obligations. Does not change canonical statuses or authorize implementation.


## P1-01 Gate A owner resolution packet — Batch 2 — 2026-12-24

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-GATE-A-OWNER-RESOLUTION-BATCH-2 | P1-01 Gate A Owner Resolution Packet, Batch 2 | 0.1.0 | Owner review / Proposed; no decisions approved | `docs/specifications/Cyrastra_P1_01_Gate_A_Owner_Resolution_Packet_Batch_2_v0.1.0.md` | 2026-12-24 | Decision alternatives and bounded recommendations for GA-01…04, GA-11, GA-14 identity subchoices, GA-15 and GA-16 minimum diagnostic boundary. Canonical statuses unchanged; Gate A/B remain Open.


## P1-01 GA-05 closure proof obligations matrix — 2026-12-24

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-GA05-PROOF-MATRIX | P1-01 GA-05 Closure Proof Obligations Matrix | 0.1.0 | Engineering analysis / Proposed; non-normative; no owner decisions approved | `docs/specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.0.md` | 2026-12-24 | Converts D01–D12 into normative clause requirements, compiler-owned proof obligations, conformance evidence and downstream owners. Preserves GA-05 Open/blocking and Gate A/B Open; no implementation authorization.


## P1-01 GA-05 closure proof obligations matrix — reconciled v0.1.1 — 2026-12-24

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-GA05-PROOF-MATRIX | P1-01 GA-05 Closure Proof Obligations Matrix | 0.1.1 | Engineering analysis / Proposed; non-normative; supersedes v0.1.0 | `docs/specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.1.md` | 2026-12-24 | Reconciles D08/D09/D12 with Gate B result/return, Place non-applicability, ABI, Smart Passing and evidence lifecycle contracts. Ordinary call-result extraction/placement stays with ABI lowering; SP-031 is non-call Smart Passing scope; PlaceNonApplicability producer and PPP-vs-ABI-only/no-call route remain open. No owner decision or implementation authorization.


## Gate B evidence producer authority matrix — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-GATE-B-EVIDENCE-PRODUCER-AUTHORITY | Gate B Evidence Producer Authority Matrix | 0.2.0 | Cross-specification engineering analysis / Proposed; EA-10/EA-11 producer authority selected by accepted decisions; proof contracts remain Open | `docs/Cyrastra_Gate_B_Evidence_Producer_Authority_Matrix_v0.2.0.md` | 2026-12-25 | Selects Profile Conformance for profile-scoped PlaceNonApplicability and Source Ownership/Drop Cleanup Analysis for OwnershipCleanupNonApplicability; no proof schema or implementation authorized. |


## P1-01 evidence producer / fixture coverage reconciliation — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.1.1 | Test-design proposal / Proposed; non-executable; all scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.1.1.md` | 2026-12-25 | Retains original 84 fixture IDs and adds 10 evidence producer/VLU/lowering/IR lifecycle/PPP/ABI invalidation scenarios. Total 94; none implemented or passing. |
| CYR-P1-01-EVIDENCE-FIXTURE-COVERAGE-AUDIT | P1-01 Evidence Producer Authority / Conformance Fixture Coverage Audit | 0.1.0 | Engineering audit / Proposed; non-normative | `docs/Cyrastra_P1_01_Evidence_Producer_Authority_Conformance_Fixture_Coverage_Audit_2026-12-25.md` | 2026-12-25 | Maps all 18 authority families to fixture IDs, records partial/insufficient coverage and eight residual gaps. No implementation authorization. |


## Compilation snapshot identity and frontend dependency invalidation — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-SNAPSHOT-FRONTEND-INVALIDATION-AUDIT | P1-01 Compilation Snapshot Identity & Frontend Dependency Invalidation Audit | 0.1.0 | Cross-specification engineering audit / Proposed; non-normative | `docs/Cyrastra_P1_01_Compilation_Snapshot_Identity_Frontend_Dependency_Invalidation_Audit_2026-12-25.md` | 2026-12-25 | Separates snapshot, source-unit/revision, semantic-subject, evidence-result and target-context identity; maps candidate invalidation dependencies and preserves CYR-DOC-0085/0086/0088/0092 authority boundaries. No owner decision or implementation authorization. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.1.2 | Test-design proposal / Proposed; non-executable; all scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.1.2.md` | 2026-12-25 | Retains all 94 prior fixture IDs and adds P1-VER-011 for frontend dependency invalidation, mixed-snapshot VLU rejection and target-independent fact preservation. Total 95; none implemented or passing. |


## Frontend transactional publication and cyclic analysis safety — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-FRONTEND-PUBLICATION-CYCLE-AUDIT | P1-01 Frontend Transactional Publication & Cyclic Analysis Safety Audit | 0.1.0 | Cross-specification engineering audit / Proposed; non-normative | `docs/Cyrastra_P1_01_Frontend_Transactional_Publication_Cyclic_Analysis_Safety_Audit_2026-12-25.md` | 2026-12-25 | Separates dependency SCC admission from pass order; defines candidate/validated/published lifecycle boundaries and atomic publication/concurrency invariants. No scheduler, transaction primitive, fixed-point protocol or owner decision selected. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.1.3 | Test-design proposal / Proposed; non-executable; all scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.1.3.md` | 2026-12-25 | Retains all 95 prior IDs and adds P1-VER-012/013 and P1-CFG-011/012. Total 99 proposed scenarios; none implemented or passing. |


## Semantic producer contract closure audit — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-SEMANTIC-PRODUCER-CLOSURE-AUDIT | P1-01 Semantic Producer Contract Closure Audit | 0.1.0 | Cross-specification engineering audit / Proposed; non-normative | `docs/Cyrastra_P1_01_Semantic_Producer_Contract_Closure_Audit_2026-12-25.md` | 2026-12-25 | Audits six producer families: binding, source typing/operation selection, call graph/effects, source CFG, Place/ownership and profile conformance. Separates semantic facts from profile and non-applicability proofs. No owner decision or API authorization. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.1.4 | Test-design proposal / Proposed; non-executable; all scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.1.4.md` | 2026-12-25 | Retains all 99 prior fixture IDs and adds P1-SEM-021/022, P1-CFG-013, P1-PLC-009 and P1-VER-014. Total 104; none implemented or passing. |


## GA-05 source type identity and value-preservation boundary audit — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-GA05-SOURCE-TYPE-IDENTITY-BOUNDARY-AUDIT | P1-01 GA-05 Source Type Identity & Value-Preservation Boundary Audit | 0.1.0 | Cross-specification engineering audit / Proposed; non-normative | `docs/Cyrastra_P1_01_GA05_Source_Type_Identity_Value_Preservation_Boundary_Audit_2026-12-25.md` | 2026-12-25 | Reconciles GA-05 D01–D05/D10–D12 across source Type, logical IR Type, LLVM carrier, ABI, Typed AST and lowering. No detailed owner decision or implementation authorized. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.1.5 | Test-design proposal / Proposed; non-executable; all scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.1.5.md` | 2026-12-25 | Retains all 104 prior IDs and adds P1-SEM-023/024, P1-IR-017/018, P1-ABI-010 and P1-PLC-010. Total 110; none implemented or passing. |


## GA-05 D06–D09 transfer and ownership boundary audit — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-GA05-TRANSFER-OWNERSHIP-BOUNDARY-AUDIT | P1-01 GA-05 D06–D09 Parameter, Argument, Result & Ownership Boundary Audit | 0.1.0 | Cross-specification engineering audit / Proposed; non-normative | `docs/Cyrastra_P1_01_GA05_D06_D09_Parameter_Argument_Result_Ownership_Boundary_Audit_2026-12-25.md` | 2026-12-25 | Separates logical by-value semantics from physical ABI transport; reviews parameter binding, call argument mapping, result provenance, PlaceNonApplicability and CleanupNonApplicability. No owner decision or implementation authorized. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.1.6 | Test-design proposal / Proposed; non-executable; all scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.1.6.md` | 2026-12-25 | Retains all 110 prior IDs and adds P1-SEM-025, P1-IR-019/020, P1-PLC-011/012 and P1-VER-015. Total 116; none implemented or passing. |


## Integrated GA-06/07/08/09/13 owner-resolution packet — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-GATE-A-OWNER-RESOLUTION-BATCH-3 | P1-01 Gate A Owner Resolution Packet, Batch 3 — Integrated Call/Declaration/Recursion/Exit Profile | 0.1.0 | Owner review packet / Proposed; no decisions approved | `docs/specifications/Cyrastra_P1_01_Gate_A_Owner_Resolution_Packet_Batch_3_v0.1.0.md` | 2026-12-25 | Defines three coherent option bundles for GA-06/07/08/09/13, conditional normal-return proof premises and closure evidence. Canonical Gate A register remains sole decision authority. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.1.7 | Test-design proposal / Proposed; non-executable; all scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.1.7.md` | 2026-12-25 | Retains all 116 prior IDs and adds eight call/recursion/return/effect scenarios. Total 124; none implemented or passing. |


## GA-14 / GA-16 identity and diagnostics owner packet — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-GATE-A-OWNER-RESOLUTION-BATCH-4 | P1-01 Gate A Owner Resolution Packet, Batch 4 — GA-14 Identity and GA-16 Diagnostics | 0.1.0 | Owner review packet / Proposed; no decisions approved | `docs/specifications/Cyrastra_P1_01_Gate_A_Owner_Resolution_Packet_Batch_4_v0.1.0.md` | 2026-12-25 | Separates identifier spelling, occurrence, AST identity, SymbolId, snapshot identity and backend symbols; compares SymbolId lifetime and diagnostic coordinate/ordering options. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.1.8 | Test-design proposal / Proposed; non-executable; all scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.1.8.md` | 2026-12-25 | Retains all 124 prior IDs and adds eight identity/diagnostic scenarios. Total 132; none implemented or passing. |


## Gate A owner-packet cross-reconciliation — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-GATE-A-OWNER-RESOLUTION-BATCH-2 | P1-01 Gate A Owner Resolution Packet, Batch 2 | 0.1.1 | Owner review packet / Proposed; supersedes 0.1.0 | `docs/specifications/Cyrastra_P1_01_Gate_A_Owner_Resolution_Packet_Batch_2_v0.1.1.md` | 2026-12-25 | Corrects GA-16 status wording to match the canonical register (Proposed); no recommendation or owner disposition changed. |
| CYR-P1-01-GATE-A-PACKET-CROSS-RECONCILIATION | Gate A Owner Packets Batch 1–4 Cross-Packet Reconciliation Audit | 0.1.0 | Audit complete / Non-normative | `docs/audits/Cyrastra_P1_01_Gate_A_Owner_Packets_Batch_1_to_4_Cross_Reconciliation_Audit_v0.1.0.md` | 2026-12-25 | Reconciles all four owner packets against the canonical register, Path B and fixture matrix; records one corrected status inconsistency and five further documentary/interpretation findings. No owner decision approved. |


## AUTH-01 checklist and cross-reconciliation refresh — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-CLAUSE-LEVEL-NORMATIVE-EDIT-CHECKLIST | P1-01 Clause-Level Normative Edit Checklist | 0.2.0 | Non-normative editorial/engineering checklist; supersedes 2026-12-23 version | `docs/Cyrastra_P1_01_Clause_Level_Normative_Edit_Checklist_v0.2.0.md` | 2026-12-25 | Reconciles AUTH-01 to the recorded Path B selection; historical originals remain Unverified. |
| CYR-P1-01-GATE-A-PACKET-CROSS-RECONCILIATION | Gate A Owner Packets Batch 1–4 Cross-Packet Reconciliation Audit | 0.1.1 | Audit complete / Non-normative; supersedes 0.1.0 | `docs/audits/Cyrastra_P1_01_Gate_A_Owner_Packets_Batch_1_to_4_Cross_Reconciliation_Audit_v0.1.1.md` | 2026-12-25 | Adds stale AUTH-01 checklist finding DOC-GA-007 and records correction in checklist v0.2.0. |


## P1-01 normative change package — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-NORMATIVE-CHANGE-PACKAGE | P1-01 Normative Change Package for Owner Review | 0.1.0 | Draft / Proposed — non-normative; no new decisions approved | `docs/specifications/Cyrastra_P1_01_Normative_Change_Package_v0.1.0.md` | 2026-12-25 | Clause-level change map for future CYR-SPEC-P1-01 v0.2.0; maps GA-01…GA-16, Gate B ownership and all 132 blocked fixtures. Does not publish v0.2.0 or authorize implementation. |


## P1-01 normative package and GA-15 fixture update — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.1.9 | Test-design proposal / Proposed; non-executable; all 133 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.1.9.md` | 2026-12-25 | Retains all 132 prior IDs and adds P1-SEM-030 for GA-15 source-level visibility/linkage. No test implementation or owner decision. |
| CYR-P1-01-NORMATIVE-CHANGE-PACKAGE | P1-01 Normative Change Package for Owner Review | 0.1.1 | Draft / Proposed — non-normative; supersedes 0.1.0 | `docs/specifications/Cyrastra_P1_01_Normative_Change_Package_v0.1.1.md` | 2026-12-25 | Reconciles fixture mapping to v0.1.9 / 133 Blocked scenarios; maps GA-15 to P1-SEM-030. Does not publish CYR-SPEC-P1-01 v0.2.0. |


## Consolidated Gate A Owner Decision Agenda — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-OWNER-DECISION-AGENDA | Consolidated Gate A Owner Decision Agenda | 0.1.0 | Decision-preparation / Proposed; non-authoritative; no owner decisions approved | `docs/specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.1.0.md` | 2026-12-25 | Consolidates GA-01…GA-16 and LEX dependencies into ordered review sessions; maps recommended options, alternatives, closure evidence and decision-record protocol. Canonical Gate A register remains sole status authority. |


## Gate A Closure Simulation and vertical-slice fixture matrix — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-GATE-A-CLOSURE-SIMULATION | Gate A Closure Simulation and Source-to-COFF Vertical-Slice Audit | 0.1.0 | Engineering simulation / Proposed — non-normative; no owner decisions approved | `docs/audits/Cyrastra_P1_01_Gate_A_Closure_Simulation_and_Source_to_COFF_Vertical_Slice_Audit_v0.1.0.md` | 2026-12-25 | Simulates the dependency-oriented path from source bytes to Windows x64 COFF; identifies empty-list impossibility, inductive normal-return conditions, source result provenance/ABI separation, snapshot invalidation and object-only boundary. No implementation authorization. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.0 | Test-design proposal / Proposed; non-executable; all 137 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.0.md` | 2026-12-25 | Retains all 133 prior IDs and adds P1-E2E-001…004 for minimal source-to-COFF path, acyclic call-chain provenance, unknown/stale normal-return evidence and empty-list contradiction. |


## Gate A simulation and fixture matrix version reconciliation — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-GATE-A-CLOSURE-SIMULATION | Gate A Closure Simulation and Source-to-COFF Vertical-Slice Audit | 0.1.1 | Engineering simulation / Proposed — non-normative; supersedes 0.1.0 | `docs/audits/Cyrastra_P1_01_Gate_A_Closure_Simulation_and_Source_to_COFF_Vertical_Slice_Audit_v0.1.1.md` | 2026-12-25 | Reconciles the conformance matrix reference to v0.2.1; technical findings and decision states unchanged. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.1 | Test-design proposal / Proposed; non-executable; all 137 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.1.md` | 2026-12-25 | Corrects version history for P1-E2E-001…004; retains all 133 prior IDs; 137 unique scenarios total. |


## Gate B Source-to-COFF Contract Readiness Audit — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-GATE-B-SOURCE-TO-COFF-READINESS | Gate B Source-to-COFF Contract Readiness Audit | 0.1.0 | Cross-contract engineering audit / Proposed — non-normative; no owner decisions approved | `docs/audits/Cyrastra_Gate_B_Source_to_COFF_Contract_Readiness_Audit_v0.1.0.md` | 2026-12-25 | Reconciles CYR-DOC-0085/0086/0088/0092/0095 and related IR/CFG/type/Place/Smart Passing authorities against the P1-01 source-to-COFF slice. Identifies seven hard closure areas, invariant set, fixture coverage and dependency-ordered Gate B sequence. No implementation authorization. |


## Snapshot Identity Owner Resolution Packet — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-GATE-B-SNAPSHOT-IDENTITY-OWNER-PACKET | Gate B Snapshot Identity and Compatibility Owner Resolution Packet | 0.1.0 | Owner-resolution packet / Proposed — non-normative; all SESSION decisions Open | `docs/specifications/Cyrastra_Gate_B_Snapshot_Identity_Owner_Resolution_Packet_v0.1.0.md` | 2026-12-25 | Proposes distinct source-semantic, target-context, compilation-snapshot and producer-result identities; dependency-scoped compatibility; target-only invalidation and cross-session reuse rules. No hash/schema/implementation approved. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.2 | Test-design proposal / Proposed; non-executable; all 141 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.2.md` | 2026-12-25 | Adds P1-VER-021…024 for cross-target source fact reuse, cross-session compatibility, environment/toolchain dependencies and producer/schema version compatibility; retains all 137 prior IDs. |


## Frontend Fact Lifecycle Owner Resolution Packet — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-GATE-B-FRONTEND-FACT-LIFECYCLE-OWNER-PACKET | Gate B Frontend Fact Lifecycle Owner Resolution Packet | 0.1.0 | Owner-resolution packet / Proposed — non-normative; all FRONT decisions Open | `docs/specifications/Cyrastra_Gate_B_Frontend_Fact_Lifecycle_Owner_Resolution_Packet_v0.1.0.md` | 2026-12-25 | Proposes pass descriptor/result contracts, dependency invalidation, atomic publication, generation consistency, concurrency isolation, stage barriers, cycle protocol, recovery and diagnostic boundaries. No API or implementation approved. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.3 | Test-design proposal / Proposed; non-executable; all 145 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.3.md` | 2026-12-25 | Adds P1-VER-025…028 for incomplete pass descriptors, conflicting concurrent access, stage-barrier completeness/freshness and failed/cancelled candidate publication; retains all 141 prior IDs. |


## VLU Owner Decision Addendum — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-DEC-0088-VLU-001 | VLU Owner Decision Addendum | 0.2.0 | Selected VLU architecture decisions Accepted; EA-10/EA-11 producers selected; proof contracts and implementation remain blocked | `docs/decisions/CYR-DEC-0088_VLU_Owner_Decision_Addendum_v0.2.0.md` | 2026-12-25 | Reconciles VLU's fail-closed validator/consumer role with selected Place/Cleanup producers; VLU does not create semantic proofs. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.4 | Test-design proposal / Proposed; non-executable; all 152 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.4.md` | 2026-12-25 | Adds P1-VER-029…035 for accepted VLU architecture decisions; retains all 145 prior IDs. |


## Source-to-Logical-IR Type Mapping Decision — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-DEC-TYPE-MAP-001 | Source-to-Logical-IR Type Mapping Decision | 0.1.0 | Bounded mapping architecture Accepted; concrete source/IR type inventory and mapping entries Open | `docs/decisions/CYR-DEC-TYPE-MAP-001_Source_to_Logical_IR_Type_Mapping_v0.1.0.md` | 2026-12-25 | Establishes mapping authority split, distinct identity domains, explicit/versioned semantics-preserving mapping, no implicit conversion, proof for non-injective mapping, target independence and fail-closed VLU integration. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.5 | Test-design proposal / Proposed; non-executable; all 156 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.5.md` | 2026-12-25 | Adds P1-IR-021…024 for explicit mapping, nominal identity preservation, no implicit conversion and target-independent mapping; retains all 152 prior IDs. |


## ICP-1 Type Core Decisions — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-DEC-GA05-TYPE-CORE-001 | ICP-1 Detailed Source Type Decisions D01–D04 and D10 | 0.1.0 | Accepted within ICP-1; D05–D09 and D11–D12 remain open; GA-05 remains Open/blocking | `docs/decisions/CYR-DEC-GA05-TYPE-CORE-001_ICP1_Type_Core_Decisions_v0.1.0.md` | 2026-12-25 | Accepts canonical Int64 spelling/profile identity, signed 64-bit mathematical domain, representation-independent value semantics, empty ICP-1 alias set and exact-identity/no-conversion policy. |
| CYR-SPEC-P1-01 | P1-01 Bounded Source Language Specification | 0.2.0 | Owner-authorized authority; selected type-core clauses Accepted; remaining clauses individually Proposed/Open | `docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.1.0.md` | 2026-12-25 | §4.2 records D01/D02/D03/D04/D10. This is a new bounded authority, not recovered historical text. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.6 | Test-design proposal / non-executable; all 161 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.6.md` | 2026-12-25 | Adds P1-SEM-031…035 for the five accepted type-core decisions; retains all 156 previous IDs. |



| CYR-P1-01-GA05-PROOF-MATRIX | GA-05 Closure Proof Obligations Matrix | 0.1.2 | Engineering proof-obligation matrix / Proposed; reconciles accepted D01–D04/D10 and bounded D06–D08 decisions; D09 remains Open | `docs/specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.2.md` | 2026-12-25 | Updates proof obligations without creating new owner decisions; PlaceNonApplicability and CleanupNonApplicability producer routes remain unresolved. |

## ICP-1 Logical Transfer Semantics — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-DEC-GA05-TRANSFER-001 | ICP-1 Logical Parameter, Argument and Result Semantics | 0.1.0 | Accepted within bounded D06/D07/D08 scope; D05/D09 and coupled call/return decisions remain open | `docs/decisions/CYR-DEC-GA05-TRANSFER-001_ICP1_Logical_Transfer_Semantics_v0.1.0.md` | 2026-12-25 | Accepts immutable logical parameter binding, logical by-value argument transfer and logical by-value result/provenance; separates physical ABI transport and SP-031. |
| CYR-SPEC-P1-01 | P1-01 Bounded Source Language Specification | 0.3.0 | Owner-authorized authority; D01–D04/D10 and bounded D06–D08 semantics Accepted; remaining clauses individually Open/Proposed | `docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.1.0.md` | 2026-12-25 | §4.5 records logical transfer semantics; GA-05 remains Open. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.7 | Test-design proposal / non-executable; all 164 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.7.md` | 2026-12-25 | Adds P1-SEM-036…038 for D06/D07/D08; retains all prior fixture IDs. |


## ICP-1 Int64 ownership and Drop property — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-DEC-GA05-DROP-001 | ICP-1 Int64 Ownership Payload and Drop Property | 0.2.0 | Int64 type property Accepted; EA-10/EA-11 producer authorities selected; function-level proof scope/coverage/schema/validator remain Open | `docs/decisions/CYR-DEC-GA05-DROP-001_ICP1_Int64_Ownership_and_Drop_Property_v0.1.0.md` | 2026-12-25 | Exact Int64 no-ownership-payload/no-user-Drop property; profile conformance produces PlaceNonApplicability and Source Ownership/Drop Cleanup Analysis produces independent cleanup proof. |
| CYR-SPEC-P1-01 | P1-01 Bounded Source Language Specification | 0.5.0 | Owner-authorized authority; exact Int64 type property and bounded D06–D08 semantics Accepted; D09 proof scope/coverage remains Open; EA-10/EA-11 producers selected | `docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.1.0.md` | 2026-12-25 | §4.6 records D09 type property and selected Gate B proof producer authorities; no proof issuance or analysis omission. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.9 | Test-design proposal / non-executable; all 170 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.9.md` | 2026-12-25 | Adds P1-PLC-015…018 for selected Place/Cleanup producer authorities, complete subject coverage and separation from runtime/effect/normal-return proofs. |
| CYR-P1-01-GA05-PROOF-MATRIX | GA-05 Closure Proof Obligations Matrix | 0.1.5 | Engineering proof-obligation matrix / Proposed; D09 producer authorities selected; proof scope/coverage/schema/validator remain Open | `docs/specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.5.md` | 2026-12-25 | Records Profile Conformance as PlaceNonApplicability producer and Source Ownership/Drop Cleanup Analysis as independent cleanup producer. |

## P1-01 Place and ownership-cleanup proof producer decisions — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-DEC-GATEB-PLACE-NA-001 | P1-01 PlaceNonApplicability Producer Authority | 0.1.0 | Producer-authority architecture Accepted; proof inventory/schema/validator/issuance remain Open | `docs/decisions/CYR-DEC-GATEB-PLACE-NA-001_P1_01_Place_NonApplicability_Producer_v0.1.0.md` | 2026-12-25 | Selects Frontend Profile Conformance Analysis as sole producer for profile-scoped PlaceNonApplicability; positive Place facts remain with Place/ownership analysis. |
| CYR-DEC-GATEB-CLEANUP-NA-001 | P1-01 OwnershipCleanupNonApplicability Producer Authority | 0.1.0 | Producer-authority architecture Accepted; proof scope/exit coverage/schema/validator remain Open | `docs/decisions/CYR-DEC-GATEB-CLEANUP-NA-001_P1_01_Ownership_Cleanup_NonApplicability_Producer_v0.1.0.md` | 2026-12-25 | Selects Source Ownership/Drop Cleanup Analysis as sole producer; proof is independent from Place and excludes runtime exceptional cleanup/effects/normal return. |

## 2026-12-25 — GA-05 mapping architecture reconciliation

The following current editions supersede earlier registry rows for these evolving non-normative artifacts:

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-P1-01-GA05-PROOF-MATRIX | GA-05 Closure Proof Obligations Matrix | 0.1.6 | Engineering proof-obligation matrix / Proposed; reconciles accepted ICP-1 type core, transfer semantics, D09 type property and D11/D12 mapping architecture; remaining proof obligations Open | `docs/specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.6.md` | 2026-12-25 | D01–D04/D06–D10 accepted within bounded scope; D11 mapping architecture and D12 target-independent mapping architecture accepted; concrete IDs, mapping entries, ABI and Smart Passing route remain Open. |
| CYR-P1-01-OWNER-DECISION-AGENDA | Consolidated Gate A Owner Decision Agenda | 0.1.2 | Decision-preparation / Proposed; non-authoritative; current baseline and GA-05 table reconciled | `docs/specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.1.2.md` | 2026-12-25 | Reconciles current CYR-SPEC-P1-01 v0.5.0, partial GA-05 decisions, selected D09 proof producers and 170 Blocked scenarios. |

CYR-DEC-TYPE-MAP-001 v0.1.0 remains the accepted authority for mapping architecture. The normative source specification remains CYR-SPEC-P1-01 v0.5.0. Gate A and Gate B remain Open; compiler implementation progress remains 1/10 (10%).


## ICP-1 D05 type positions and value-expression domain — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-DEC-GA05-D05-001 | ICP-1 Type Positions and Value-Expression Domain | 0.1.0 | Accepted within ICP-1/P1-01; concrete grammar and context placement remain separately owned | `docs/decisions/CYR-DEC-GA05-D05-001_ICP1_Type_Positions_and_Value_Expression_Domain_v0.1.0.md` | 2026-12-25 | Limits type annotations to function parameters/results and value-expression node kinds to ParameterReference/DirectCallResult; excludes other expression families without selecting GA-06/09/13 rules. |
| CYR-SPEC-P1-01 | P1-01 Bounded Source Language Specification | 0.9.0 | Owner-authorized authority; D05 and prior bounded ICP-1 decisions accepted; D09 function-level proofs and concrete D11/D12 entries/routes remain Open | `docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.1.0.md` | 2026-12-25 | Adds §4.7 for D05; does not approve concrete grammar, call argument contexts, return/effect semantics or implementation. |
| CYR-P1-01-GA05-PROOF-MATRIX | GA-05 Closure Proof Obligations Matrix | 0.1.7 | Engineering proof-obligation matrix / Proposed; reconciles accepted D05 inventory and existing D01–D04/D06–D10 decisions; residual proof obligations remain Open | `docs/specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.7.md` | 2026-12-25 | Adds the D05 accepted inventory and residual context/proof boundaries; no implementation status change. |
| CYR-P1-01-OWNER-DECISION-AGENDA | Consolidated Gate A Owner Decision Agenda | 0.1.8 | Decision-preparation / Proposed; non-authoritative; records bounded D05 acceptance and remaining blockers | `docs/specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.1.3.md` | 2026-12-25 | Updates Session 2 D05 status; preserves GA-06/09/13 as separate decisions. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.14 | Test-design proposal / Proposed; non-executable; all 176 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.10.md` | 2026-12-25 | Adds P1-SEM-039…044 for D05 type positions and value-node allowlist; retains all 170 prior IDs. |


## ICP-1 integrated call/return/effect profile — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-DEC-GA-CALL-RETURN-001 | ICP-1 Call, Return and Effect Profile | 0.1.0 | Accepted within ICP-1/P1-01; concrete grammar and Gate B proof schemas remain Open | `docs/decisions/CYR-DEC-GA-CALL-RETURN-001_ICP1_Call_Return_and_Effect_Profile_v0.1.0.md` | 2026-12-25 | Closes GA-06/07/08/09/13 as one bounded profile: direct same-unit calls, ordered ParameterReference-only arguments, whole-unit declaration collection, acyclic graph, one-return bodies, non-empty parameter lists, empty source effects and fail-closed compositional normal-return evidence. |
| CYR-SPEC-P1-01 | P1-01 Bounded Source Language Specification | 0.8.1 | Owner-authorized bounded authority; D01–D05/D06–D08/D10 and GA-06/07/08/09/13 accepted within ICP-1; D09 function proofs and concrete D11/D12 entries/routes remain Open | `docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.1.0.md` | 2026-12-25 | Reconciles call/return profile, empty-list contradiction, D05 and D06–D08 dependencies; grammar remains Open. |
| CYR-P1-01-OWNER-DECISION-AGENDA | Consolidated Gate A Owner Decision Agenda | 0.1.6 | Decision-preparation / Proposed; non-authoritative; records accepted ICP-1 call profile | `docs/specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.1.6.md` | 2026-12-25 | Current baseline for GA-06/07/08/09/13 and remaining GA/Gate B blockers. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.13 | Test-design proposal / Proposed; non-executable; all 188 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.13.md` | 2026-12-25 | Adds P1-CALL-004…015 and reconciles prior conditional fixtures with the accepted call/return/effect profile; no test code or pass evidence. |


## ICP-1 result/local/expression boundary — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-DEC-GA-EXPR-BOUNDARY-001 | ICP-1 Result, Local and Expression Boundaries | 0.1.0 | Accepted within ICP-1/P1-01; concrete grammar remains Proposed | `docs/decisions/CYR-DEC-GA-EXPR-BOUNDARY-001_ICP1_Result_Local_and_Expression_Boundaries_v0.1.0.md` | 2026-12-25 | Closes GA-10/11/12: Int64-only function results, no source local declarations/storage, ParameterReference only in call arguments or sole return, DirectCallResult only as sole return, all other expression families excluded. |
| CYR-SPEC-P1-01 | P1-01 Bounded Source Language Specification | 0.9.0 | Owner-authorized bounded authority; D01–D05/D06–D08/D10 and GA-06…GA-13 except no change to GA-14/15/16 accepted within ICP-1; D09 function proofs and D11/D12 concrete entries/routes remain Open | `docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.1.0.md` | 2026-12-25 | Adds §5.2 for GA-10/11/12; concrete grammar and Gate B proof schemas remain open. |
| CYR-P1-01-GRAMMAR-CANDIDATE | P1-01 Grammar Candidate | 0.1.2 | Proposed / non-normative; semantic boundaries reconciled, concrete grammar and lexical rules not approved | `docs/specifications/Cyrastra_P1_01_Grammar_Candidate_v0.1.2.md` | 2026-12-25 | Uses non-empty parameter/argument productions consistent with accepted semantic rule; no Lexer/Parser authorization. |
| CYR-P1-01-GRAMMAR-AUDIT | P1-01 Grammar Consistency Audit | 0.1.0 | Audit with current semantic-decision reconciliation; lexical/name/source-unit findings remain Open | `docs/specifications/Cyrastra_P1_01_Grammar_Consistency_Audit_v0.1.0.md` | 2026-12-25 | GR-AUD-001/003/004/008 semantically resolved; GR-AUD-002/005/006/007 remain open. |
| CYR-P1-01-OWNER-DECISION-AGENDA | Consolidated Gate A Owner Decision Agenda | 0.1.8 | Decision-preparation / Proposed; non-authoritative; records accepted ICP-1 GA-06…GA-13 bounded decisions | `docs/specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.1.8.md` | 2026-12-25 | Current baseline for accepted call/result/local/expression profile and remaining Gate A/B blockers. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.14 | Test-design proposal / Proposed; non-executable; all 196 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.14.md` | 2026-12-25 | Adds P1-SEM-045…052; all fixtures remain design-only. |


## Current Gate A identity/linkage/diagnostics tranche — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-DEC-GA14-GA15-GA16-001 | ICP-1 Identity, Linkage and Minimum Diagnostics | 0.1.0 | Accepted within ICP-1/P1-01; GA-16 subcontracts listed in §4.4 remain Open | `docs/decisions/CYR-DEC-GA14-GA15-GA16-001_ICP1_Identity_Linkage_Diagnostics_v0.1.0.md` | 2026-12-25 | Accepts two source namespaces, snapshot-local declaration identity, internal-only source visibility, structured deterministic snapshot-bound diagnostics, UTF-8 byte spans, Error-only severity and fail-closed COFF gating. |
| CYR-SPEC-P1-01 | P1-01 Bounded Source Language Specification | 0.10.0 | Owner-authorized bounded authority; GA-14/15 and minimum GA-16 accepted within ICP-1; GA-16 subcontracts, D09 proofs, concrete D11/D12 and grammar/lexical rules remain Open | `docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.10.0.md` | 2026-12-25 | Adds §§5.3–5.4. No concrete grammar or implementation authorization. |
| CYR-P1-01-GRAMMAR-CANDIDATE | P1-01 Grammar Candidate | 0.1.3 | Proposed / non-normative; semantic decisions reconciled, concrete grammar and lexical rules not approved | `docs/specifications/Cyrastra_P1_01_Grammar_Candidate_v0.1.3.md` | 2026-12-25 | Reflects GA-14/15 and minimum GA-16 accepted status; no Lexer/Parser authorization. |
| CYR-P1-01-OWNER-DECISION-AGENDA | Consolidated Gate A Owner Decision Agenda | 0.1.9 | Decision-preparation / Proposed; non-authoritative; records accepted bounded ICP-1 decisions | `docs/specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.1.9.md` | 2026-12-25 | Current review baseline for GA-01…GA-16 and remaining lexical/Gate B blockers. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.15 | Test-design proposal / Proposed; non-executable; all 208 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.15.md` | 2026-12-25 | Adds P1-SEM-053…064; all scenarios remain design-only. |


## Current Gate A milestone/scope tranche — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-DEC-GA01-GA04-001 | ICP-1 Object, Source-Unit, Function and Annotation Boundary | 0.1.0 | Accepted within ICP-1/P1-01 | `docs/decisions/CYR-DEC-GA01-GA04-001_ICP1_Object_Unit_Function_and_Annotation_Boundary_v0.1.0.md` | 2026-12-25 | COFF-object-only Windows x86-64 milestone; one physical source file; ordinary free functions; explicit annotations/exact canonical type identity. |
| CYR-SPEC-P1-01 | P1-01 Bounded Source Language Specification | 0.11.0 | Owner-authorized bounded authority; GA-01…GA-16 semantic/profile decisions accepted within ICP-1 except explicitly open subcontracts and GA-05 D09/D11/D12 closure obligations | `docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.11.0.md` | 2026-12-25 | Adds §5.5 for GA-01…GA-04; concrete grammar/lexical rules and Gate B remain open. |
| CYR-P1-01-GRAMMAR-CANDIDATE | P1-01 Grammar Candidate | 0.1.4 | Proposed / non-normative; semantic/profile decisions reconciled, concrete grammar and lexical rules not approved | `docs/specifications/Cyrastra_P1_01_Grammar_Candidate_v0.1.4.md` | 2026-12-25 | No Lexer/Parser implementation authorization. |
| CYR-P1-01-OWNER-DECISION-AGENDA | Consolidated Gate A Owner Decision Agenda | 0.2.0 | Decision-preparation / Proposed; non-authoritative; records current accepted ICP-1 decisions | `docs/specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.2.0.md` | 2026-12-25 | Updated GA-01…GA-04 status and source/matrix baselines. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.16 | Test-design proposal / Proposed; non-executable; all 216 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.16.md` | 2026-12-25 | Adds P1-SEM-065…072; all scenarios remain design-only. |


## Current Gate A lexical-profile tranche — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-DEC-P1-01-LEX-001 | ICP-1 Bounded Lexical Profile | 0.1.0 | Accepted within ICP-1/P1-01; display and parser-recovery subcontracts remain Open | `docs/decisions/CYR-DEC-P1-01-LEX-001_ICP1_Lexical_Profile_v0.1.0.md` | 2026-12-25 | ASCII-only byte repertoire; identifier/keyword/token inventory; LF/CRLF; whitespace/comment policy; fail-fast lexical errors and implicit EOF. |
| CYR-SPEC-P1-01 | P1-01 Bounded Source Language Specification | 0.12.0 | Owner-authorized bounded authority; ICP-1 semantic and lexical decisions accepted except explicit open subcontracts and GA-05 D09/D11/D12 obligations | `docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.12.0.md` | 2026-12-25 | Adds §5.6; concrete parser grammar remains Proposed/Open. |
| CYR-P1-01-GRAMMAR-CANDIDATE | P1-01 Grammar Candidate | 0.1.5 | Proposed parser EBNF; lexical policy Accepted within ICP-1 | `docs/specifications/Cyrastra_P1_01_Grammar_Candidate_v0.1.5.md` | 2026-12-25 | No parser grammar or Lexer/Parser implementation authorization. |
| CYR-P1-01-OWNER-DECISION-AGENDA | Consolidated Gate A Owner Decision Agenda | 0.2.1 | Decision-preparation / Proposed; non-authoritative; records current accepted ICP-1 decisions | `docs/specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.2.1.md` | 2026-12-25 | Updates lexical disposition and source/matrix baselines. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.17 | Test-design proposal / Proposed; non-executable; all 227 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.17.md` | 2026-12-25 | Adds P1-LEX-010…020; all scenarios remain design-only. |


## Current Gate A concrete-grammar tranche — 2026-12-25

| Document ID | Document | Version | Status | Path | Date | Notes |
|---|---|---|---|---|---|---|
| CYR-DEC-P1-01-GRAMMAR-001 | ICP-1 Concrete Grammar and Parse Boundary | 0.1.0 | Accepted within ICP-1/P1-01 | `docs/decisions/CYR-DEC-P1-01-GRAMMAR-001_ICP1_Concrete_Grammar_and_Parse_Boundary_v0.1.0.md` | 2026-12-25 | Accepts seven concrete parser production areas, one-or-more source functions, empty-source rejection, fail-fast parser and no partial AST. |
| CYR-P1-01-CONCRETE-GRAMMAR | P1-01 Concrete Grammar | 0.1.0 | Accepted within ICP-1/P1-01; not full-language grammar; implementation not authorized | `docs/specifications/Cyrastra_P1_01_Concrete_Grammar_v0.1.0.md` | 2026-12-25 | Normative EBNF derived from P1-01 v0.13.0 §§3.4–3.5. |
| CYR-SPEC-P1-01 | P1-01 Bounded Source Language Specification | 0.13.0 | Owner-authorized bounded authority; ICP-1 grammar and lexical decisions accepted; GA-05 D09/D11/D12 and GA-16 presentation details remain Open | `docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.13.0.md` | 2026-12-25 | Adds accepted concrete grammar and fail-fast parser boundary. |
| CYR-P1-01-GRAMMAR-CANDIDATE | P1-01 Grammar Candidate | 0.1.6 | Superseded historical candidate; normative grammar is CYR-P1-01-CONCRETE-GRAMMAR v0.1.0 | `docs/specifications/Cyrastra_P1_01_Grammar_Candidate_v0.1.6.md` | 2026-12-25 | Retained for provenance; not normative. |
| CYR-P1-01-OWNER-DECISION-AGENDA | Consolidated Gate A Owner Decision Agenda | 0.2.2 | Decision-preparation / Proposed; non-authoritative; records current accepted ICP-1 decisions | `docs/specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.2.2.md` | 2026-12-25 | Updates grammar disposition and source/matrix baselines. |
| CYR-P1-01-CONFORMANCE-FIXTURE-MATRIX | P1-01 Conformance Fixture Matrix | 0.2.18 | Test-design proposal / Proposed; non-executable; all 236 scenarios Blocked | `docs/specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.18.md` | 2026-12-25 | Adds P1-PAR-010…018; all scenarios remain design-only. |


## Current ICP-1 D09 tranche — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [ICP-1 D09 Place and Cleanup Proof Scope](decisions/CYR-DEC-P1-01-D09-PROOF-SCOPE-001_ICP1_Place_and_Cleanup_Proof_Scope_v0.1.0.md) | Bounded normative decision | Accepted within ICP-1/P1-01; schemas/validators/proof issuance/implementation Open | Fixes the complete typed applicability inventory and independent Place/Cleanup proof subjects and normal-source-exit coverage. |
| [P1-01 Bounded Source Language Specification v0.14.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.14.0.md) | Bounded normative source authority | Owner-authorized; D09 proof scope accepted; proof implementation and D11/D12 remain Open | Incorporates the D09 applicability/coverage decision. |
| [P1-01 Conformance Fixture Matrix v0.2.19](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.19.md) | Test-design proposal | Proposed / non-executable; 250 scenarios, all Blocked | Adds 14 D09 proof-scope fixture families. |
| [Consolidated Gate A Owner Decision Agenda v0.2.3](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.2.3.md) | Decision-preparation aid | Proposed / non-authoritative | Reconciles D09 proof-subject closure. |


| CYR-SPEC-P1-01 | P1-01 Bounded Source Language Specification | 0.14.0 | Owner-authorized bounded authority; D09 applicability/proof subjects accepted; schemas/validators/issuance and D11/D12 remain Open | `docs/specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.14.0.md` | 2026-12-25 | Adds §4.6.1 for accepted ICP-1 D09 applicability and proof-subject coverage. |
| CYR-DEC-P1-01-D09-PROOF-SCOPE-001 | ICP-1 D09 Place and Cleanup Proof Scope | 0.1.0 | Accepted within ICP-1/P1-01; schemas/validators/proof issuance/implementation Open | `docs/decisions/CYR-DEC-P1-01-D09-PROOF-SCOPE-001_ICP1_Place_and_Cleanup_Proof_Scope_v0.1.0.md` | 2026-12-25 | Defines complete Place and ownership-cleanup proof subjects, per-role applicability and normal source exit coverage. |


## Current ICP-1 D11 tranche — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [ICP-1 D11 Type Identity and Int64 Mapping Entry](decisions/CYR-DEC-P1-01-D11-TYPE-IDENTITY-001_ICP1_Type_Identity_and_Mapping_Entry_v0.1.0.md) | Bounded normative decision | Accepted within ICP-1/P1-01; serialization/implementation/D12 Open | Defines separate SourceTypeId and LogicalIRTypeId schemas, generation/snapshot separation, collision rules and the sole Int64 mapping entry. |
| [P1-01 Bounded Source Language Specification v0.15.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.15.0.md) | Bounded normative source authority | Owner-authorized; D09 proof scope and D11 identities/mapping accepted; D09 proof issuance and D12 remain Open | Incorporates accepted D11 concrete identity and mapping clauses. |
| [P1-01 GA-05 Closure Proof Obligations Matrix v0.1.7](specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.7.md) | Engineering proof-obligation matrix | Proposed / non-normative; reconciles D11 acceptance | Updates D01/D11 proof obligations and preserves implementation/conformance requirements. |
| [P1-01 Conformance Fixture Matrix v0.2.20](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.20.md) | Test-design proposal | Proposed / non-executable; 275 scenarios, all Blocked | Adds 10 D11 identity/mapping scenarios. |
| [Consolidated Gate A Owner Decision Agenda v0.2.4](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.2.4.md) | Decision-preparation aid | Proposed / non-authoritative | Reconciles accepted D11 identity and mapping entry. |


## Current ICP-1 D12 tranche — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [ICP-1 D12 Windows x64 ABI Profile and ABI-only Route](decisions/CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001_ICP1_Windows_x64_ABI_and_ABI_only_Route_v0.1.0.md) | Bounded normative decision | Accepted within ICP-1/P1-01; backend implementation/conformance Open | Accepts Microsoft x64/COFF profile, LLVM i64 carrier, physical argument/result classification and explicit ABI-only route. |
| [P1-01 Bounded Source Language Specification v0.16.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.16.0.md) | Bounded normative source authority | Owner-authorized; D09 scope, D11 identity/mapping and D12 ABI route accepted; proof issuance and implementation Open | Incorporates D12 profile and route clauses. |
| [P1-01 GA-05 Closure Proof Obligations Matrix v0.1.8](specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.8.md) | Engineering proof-obligation matrix | Proposed / non-normative; reconciles D12 acceptance | Updates D12 obligations; preserves ABI/backend implementation and conformance requirements. |
| [P1-01 Conformance Fixture Matrix v0.2.21](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.21.md) | Test-design proposal | Proposed / non-executable; 275 scenarios, all Blocked | Adds 15 D12 Windows x64 ABI and route scenarios. |
| [Consolidated Gate A Owner Decision Agenda v0.2.5](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.2.5.md) | Decision-preparation aid | Proposed / non-authoritative | Reconciles accepted D12 profile and ABI-only route. |


## Current ICP-1 D09 evidence-schema tranche — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [P1-01 D09 Proof Evidence Schema and Validation Contract v0.1.0](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.1.md) | Gate B evidence schema/validation proposal | Proposed / non-normative; proof issuance and hosting contracts Open | Defines separate Place/cleanup envelopes and coverage, result states, dependency/invalidation, independent validation and VLU consumption. No ID encoding/API/implementation. |
| [P1-01 Bounded Source Language Specification v0.17.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.17.0.md) | Bounded normative source authority | Owner-authorized; D09 proof subjects accepted; schema proposal referenced; proof issuance Open | References proposed Gate B D09 schema without treating it as normative. |
| [P1-01 GA-05 Closure Proof Obligations Matrix v0.1.9](specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.9.md) | Engineering proof-obligation matrix | Proposed / non-normative | Records D09 schema proposal and preserves implementation/issuance obligations. |
| [P1-01 Conformance Fixture Matrix v0.2.22](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.22.md) | Test-design proposal | Proposed / non-executable; 290 unique scenarios, all Blocked | Adds 15 D09 schema, coverage, invalidation and VLU scenarios. |
| [Gate B Evidence Producer Authority Matrix v0.2.1](Cyrastra_Gate_B_Evidence_Producer_Authority_Matrix_v0.2.1.md) | Cross-specification engineering matrix | Proposed / non-normative | Records D09 schema proposal while retaining producer and authority boundaries. |


## Current ICP-1 D09 evidence refinement tranche — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [P1-01 D09 Proof Evidence Schema and Validation Contract v0.1.2](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.1.md) | Gate B evidence schema/validation proposal | Proposed / non-normative; proof issuance and hosting contracts Open | Separates immutable producer outcomes, independent validator verdicts and external freshness; keeps Place/cleanup validators distinct. |
| [P1-01 Bounded Source Language Specification v0.18.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.18.0.md) | Bounded normative source authority | Owner-authorized; D09 proof subjects accepted; schema proposal referenced; proof issuance Open | References the refined Gate B proposal without treating it as normative. |
| [P1-01 GA-05 Closure Proof Obligations Matrix v0.1.10](specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.10.md) | Engineering proof-obligation matrix | Proposed / non-normative | Reconciles D09 producer/validator/freshness state separation. |
| [P1-01 Conformance Fixture Matrix v0.2.23](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.23.md) | Test-design proposal | Proposed / non-executable; 291 unique scenarios, all Blocked | Adds explicit immutable proof versus external freshness-state coverage. |
| [Gate B Evidence Producer Authority Matrix v0.2.2](Cyrastra_Gate_B_Evidence_Producer_Authority_Matrix_v0.2.2.md) | Cross-specification engineering matrix | Proposed / non-normative | Records distinct Place/cleanup validator contracts and external freshness ownership. |
| [Consolidated Gate A Owner Decision Agenda v0.2.7](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.2.7.md) | Decision-preparation aid | Proposed / non-authoritative | Records D09 schema refinement without changing accepted owner decisions. |


## Current ICP-1 D09 VLU source-unit scope refinement — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [P1-01 D09 Proof Evidence Schema and Validation Contract v0.1.2](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.2.md) | Gate B evidence schema/validation proposal | Proposed / non-normative; proof issuance and VLU hosting contracts Open | Clarifies complete source-unit proof scope even if VLU later uses function-level lowering units. |
| [P1-01 Bounded Source Language Specification v0.19.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.19.0.md) | Bounded normative source authority | Owner-authorized; D09 proof subjects accepted; schema proposal referenced; proof issuance Open | References D09 source-unit/VLU granularity clarification. |
| [P1-01 Conformance Fixture Matrix v0.2.24](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.24.md) | Test-design proposal | Proposed / non-executable; 292 scenarios, all Blocked | Adds D09 function-VLU/source-unit proof-scope fixture. |
| [P1-01 GA-05 Closure Proof Obligations Matrix v0.1.11](specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.11.md) | Engineering proof-obligation matrix | Proposed / non-normative | Reconciles D09 source-unit proof scope with open VLU-01. |
| [Gate B Evidence Producer Authority Matrix v0.2.3](Cyrastra_Gate_B_Evidence_Producer_Authority_Matrix_v0.2.3.md) | Cross-specification engineering matrix | Proposed / non-normative | Reconciles D09 source-unit scope and VLU context. |
| [Consolidated Gate A Owner Decision Agenda v0.2.8](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.2.8.md) | Decision-preparation aid | Proposed / non-authoritative | Records D09 source-unit proof scope clarification. |


## Current D09 / function-VLU module-context reconciliation — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [P1-01 D09 Proof Evidence Schema and Validation Contract v0.1.3](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.3.md) | Gate B evidence schema proposal | Proposed / non-normative; proof issuance and SESSION-001 identity mapping Open | Reconciles accepted function VLU + module context; uses opaque 0086-owned unit identity reference. |
| [P1-01 Bounded Source Language Specification v0.20.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.20.0.md) | Bounded normative source authority | Owner-authorized; D09 evidence issuance Open | Corrects stale VLU-01 status and references D09 v0.1.3. |
| [P1-01 Conformance Fixture Matrix v0.2.25](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.25.md) | Test-design proposal | Proposed / non-executable; 295 scenarios, all Blocked | Adds function VLU/module-context, generation consistency and 0086 identity-reference fixtures. |
| [P1-01 GA-05 Closure Proof Obligations Matrix v0.1.12](specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.12.md) | Engineering proof-obligation matrix | Proposed / non-normative | Reconciles D09 with accepted VLU-OD-01/08. |
| [Gate B Evidence Producer Authority Matrix v0.2.4](Cyrastra_Gate_B_Evidence_Producer_Authority_Matrix_v0.2.4.md) | Cross-specification engineering matrix | Proposed / non-normative | Separates D09 unit-level proofs from module context and VLU verdict. |
| [Consolidated Gate A Owner Decision Agenda v0.2.9](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.2.9.md) | Decision-preparation aid | Proposed / non-authoritative | Records status correction and open 0086 identity mapping. |


## Current D09 identity-reference wording correction — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [P1-01 D09 Proof Evidence Schema and Validation Contract v0.1.4](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.4.md) | Gate B evidence schema proposal | Proposed / non-normative; SESSION-001 identity mapping and proof issuance Open | Uses an opaque 0086-owned unit identity reference; does not assume SourceUnitId is already defined. |
| [P1-01 Bounded Source Language Specification v0.21.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.21.0.md) | Bounded normative source authority | Owner-authorized; proof issuance Open | Records canonical unit identity terminology correction. |
| [P1-01 Conformance Fixture Matrix v0.2.26](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.26.md) | Test-design proposal | Proposed / non-executable; 295 scenarios, all Blocked | Preserves the identity non-invention fixture and corrects historical fixture-count metadata. |
| [P1-01 GA-05 Closure Proof Obligations Matrix v0.1.13](specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.13.md) | Engineering proof-obligation matrix | Proposed / non-normative | Reconciles D09 identity ownership. |
| [Gate B Evidence Producer Authority Matrix v0.2.5](Cyrastra_Gate_B_Evidence_Producer_Authority_Matrix_v0.2.5.md) | Cross-specification engineering matrix | Proposed / non-normative | Corrects D09 unit identity owner wording. |
| [Consolidated Gate A Owner Decision Agenda v0.3.0](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.3.0.md) | Decision-preparation aid | Proposed / non-authoritative | Records unresolved 0086 identity mapping without creating a competing ID. |


## Current D09 snapshot and producer-result identity reconciliation — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [P1-01 D09 Proof Evidence Schema and Validation Contract v0.1.5](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.5.md) | Gate B evidence schema proposal | Proposed / non-normative; SESSION-001 and FRONT-005/018 Open | Uses opaque owner-resolved snapshot, producer-result and publication-generation references; creates no identity domains. |
| [P1-01 Bounded Source Language Specification v0.22.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.22.0.md) | Bounded normative source authority | Owner-authorized; D09 proof issuance Open | Records owner-resolved identity references. |
| [P1-01 Conformance Fixture Matrix v0.2.27](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.27.md) | Test-design proposal | Proposed / non-executable; 298 scenarios, all Blocked | Adds tests for snapshot/result/publication identity separation. |
| [P1-01 GA-05 Closure Proof Obligations Matrix v0.1.14](specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.14.md) | Engineering proof-obligation matrix | Proposed / non-normative | Reconciles D09 identity owner boundaries. |
| [Gate B Evidence Producer Authority Matrix v0.2.6](Cyrastra_Gate_B_Evidence_Producer_Authority_Matrix_v0.2.6.md) | Cross-specification engineering matrix | Proposed / non-normative | Separates 0085/0086 identity references. |
| [Consolidated Gate A Owner Decision Agenda v0.3.1](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.3.1.md) | Decision-preparation aid | Proposed / non-authoritative | Records unresolved canonical field names/identity formats. |


## Current D09 final canonical identity-reference reconciliation — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [P1-01 D09 Proof Evidence Schema and Validation Contract v0.1.6](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.6.md) | Gate B evidence schema proposal | Proposed / non-normative; SESSION-001 and FRONT-005/018 Open | Uses opaque owner-resolved references only; no assumed canonical field names or new ID domains. |
| [P1-01 Bounded Source Language Specification v0.23.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.23.0.md) | Bounded normative source authority | Owner-authorized; D09 proof issuance Open | Records final D09 identity reference reconciliation. |
| [P1-01 Conformance Fixture Matrix v0.2.28](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.28.md) | Test-design proposal | Proposed / non-executable; 298 scenarios, all Blocked | Retains identity non-invention and separation fixtures. |
| [P1-01 GA-05 Closure Proof Obligations Matrix v0.1.15](specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.15.md) | Engineering proof-obligation matrix | Proposed / non-normative | Reconciles final D09 identity wording. |
| [Gate B Evidence Producer Authority Matrix v0.2.7](Cyrastra_Gate_B_Evidence_Producer_Authority_Matrix_v0.2.7.md) | Cross-specification engineering matrix | Proposed / non-normative | Reconciles opaque 0085/0086 identity references. |
| [Consolidated Gate A Owner Decision Agenda v0.3.2](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.3.2.md) | Decision-preparation aid | Proposed / non-authoritative | Records unresolved canonical field names/encodings. |


## Current SESSION/FRONT identity-publication reconciliation — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [SESSION-001 / FRONT-005 / FRONT-018 Identity/Publication Reconciliation Audit v0.1.0](Cyrastra_Gate_B_SESSION001_FRONT005_FRONT018_Identity_Publication_Reconciliation_Audit_2026-12-25.md) | Cross-specification engineering audit | Proposed / non-normative; all owner decisions Open | Separates snapshot/unit identity, producer-result/generation identity, and FRONT-018 mutation/publication obligations. |
| [Snapshot Identity Owner Resolution Packet v0.1.1](specifications/Cyrastra_Gate_B_Snapshot_Identity_Owner_Resolution_Packet_v0.1.1.md) | Owner-resolution packet | Proposed / non-normative | Clarifies SESSION-001 vs SESSION-002 and candidate snapshot identity layers. |
| [Frontend Fact Lifecycle Owner Resolution Packet v0.1.2](specifications/Cyrastra_Gate_B_Frontend_Fact_Lifecycle_Owner_Resolution_Packet_v0.1.2.md) | Owner-resolution packet | Superseded snapshot | Clarifies independent FRONT-018 mutation and result-publication obligations. |
| [Frontend Fact Lifecycle Owner Resolution Packet v0.1.3](specifications/Cyrastra_Gate_B_Frontend_Fact_Lifecycle_Owner_Resolution_Packet_v0.1.3.md) | Owner-resolution packet | Proposed / non-normative | Reconciles FRONT-005 against accepted SESSION/D09/VLU decisions; separates settled D09/VLU invariants from open generic 0085 hosting contracts. |
| [P1-01 Bounded Source Language Specification v0.24.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.24.0.md) | Bounded normative source authority | Owner-authorized; hosting identity/publication subcontracts Open | Records cross-specification hosting blockers and fixes D09 v0.1.6 link target. |
| [P1-01 Conformance Fixture Matrix v0.2.29](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.29.md) | Test-design proposal | Proposed / non-executable; 302 scenarios, all Blocked | Adds four identity and transactional-boundary fixtures. |
| [Consolidated Gate A Owner Decision Agenda v0.3.3](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.3.3.md) | Decision-preparation aid | Proposed / non-authoritative | Orders SESSION-001/002/007/008 and FRONT-005/018 resolution. |


## Current Stage 0 identity boundary and FRONT transactional reconciliation — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [SESSION-001 / FRONT-005 / FRONT-018 Identity/Publication Reconciliation Audit v0.1.1](Cyrastra_Gate_B_SESSION001_FRONT005_FRONT018_Identity_Publication_Reconciliation_Audit_2026-12-25.md) | Cross-specification engineering and code audit | Proposed / non-normative; SESSION/FRONT decisions Open | Adds source-level proof that SourceManager/SourceId are process-local handles only, not durable identity domains. |
| [P1-01 Bounded Source Language Specification v0.25.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.25.0.md) | Bounded normative source authority | Owner-authorized; hosting identity/publication subcontracts Open | Records Stage 0 source-handle boundary and implementation/test non-claims. |
| [P1-01 Conformance Fixture Matrix v0.2.30](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.30.md) | Test-design proposal | Proposed / non-executable; 303 scenarios, all Blocked | Adds P1-VER-040 for process-local identity misuse. |
| [Consolidated Gate A Owner Decision Agenda v0.3.4](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.3.4.md) | Decision-preparation aid | Proposed / non-authoritative | Records durable identity mapping as a future 0086-owned contract. |


## SESSION-001 conceptual identity decision — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [CYR-DEC-SESSION-001-IDENTITY-001 v0.1.0](decisions/CYR-DEC-SESSION-001-IDENTITY-001_Compiler_Context_Session_Snapshot_Identity_v0.1.0.md) | Gate B owner decision | Accepted — conceptual identity semantics only | Separates CompilerContextId, CompilationSessionId and SnapshotId; concrete formats and encoding remain Open. |
| [CYR-DOC-0086 v0.3](specifications/CYR-DOC-0086_Compiler_Context_Compilation_Session_Multi_Project_Compilation_v0.3.md) | Compiler context/session/snapshot specification | Draft / Proposed; partial SESSION-001 accepted | Records accepted conceptual identity semantics without closing representation or dependent decisions. |
| [Snapshot Identity Owner Resolution Packet v0.1.2](specifications/Cyrastra_Gate_B_Snapshot_Identity_Owner_Resolution_Packet_v0.1.2.md) | Owner-resolution packet | Proposed / non-normative | Records partial SESSION-001 disposition and keeps SESSION-002/007/008 open. |
| [SESSION-001 / FRONT-005 / FRONT-018 Identity/Publication Audit v0.1.2](Cyrastra_Gate_B_SESSION001_FRONT005_FRONT018_Identity_Publication_Reconciliation_Audit_2026-12-25.md) | Cross-specification audit | Proposed / non-normative | Records decision impact and remaining hosting blockers. |
| [P1-01 Source Specification v0.26.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.26.0.md) | Bounded source authority | Owner-authorized | Cross-links partial Gate B identity decision; source semantics unchanged. |
| [P1-01 Conformance Matrix v0.2.31](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.31.md) | Test-design proposal | Proposed / non-executable; 307 scenarios, all Blocked | Adds P1-VER-041…044. |
| [Consolidated Gate A Owner Decision Agenda v0.3.5](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.3.5.md) | Decision-preparation aid | Proposed / non-authoritative | Reconciles stale D11/D12 summary and records SESSION-001 partial disposition. |


## SESSION-002 ICP-1 compilation-unit identity decision — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [CYR-DEC-SESSION-002-UNIT-001 v0.1.0](decisions/CYR-DEC-SESSION-002-UNIT-001_P1-01_Compilation_Unit_Identity_v0.1.0.md) | Gate B owner decision | Accepted within ICP-1; allocation/encoding Open | One physical source file per invocation equals one compilation unit; CompilationUnitId is distinct and snapshot-scoped. |
| [CYR-DOC-0086 v0.4](specifications/CYR-DOC-0086_Compiler_Context_Compilation_Session_Multi_Project_Compilation_v0.4.md) | Compiler context/session/snapshot specification | Draft / Proposed; SESSION-001/002 partial decisions recorded | Adds accepted ICP-1 unit granularity and CompilationUnitId semantics. |
| [Snapshot Identity Owner Packet v0.1.3](specifications/Cyrastra_Gate_B_Snapshot_Identity_Owner_Resolution_Packet_v0.1.3.md) | Owner-resolution packet | Proposed / non-normative | Records SESSION-002 partial disposition and D09 unit-reference resolution boundary. |
| [SESSION-001 / FRONT-005 / FRONT-018 Audit v0.1.3](Cyrastra_Gate_B_SESSION001_FRONT005_FRONT018_Identity_Publication_Reconciliation_Audit_2026-12-25.md) | Cross-specification audit | Proposed / non-normative | Records unit identity ownership and remaining concrete resolver requirements. |
| [P1-01 Source Specification v0.27.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.27.0.md) | Bounded source authority | Owner-authorized | Cross-links ICP-1 compilation-unit identity boundary. |
| [P1-01 Conformance Matrix v0.2.32](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.32.md) | Test-design proposal | Proposed / non-executable; 311 scenarios, all Blocked | Adds P1-VER-045…048. |
| [Consolidated Gate A Owner Decision Agenda v0.3.6](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.3.6.md) | Decision-preparation aid | Proposed / non-authoritative | Records partial SESSION-002 disposition and updated baseline. |


## SESSION-007/008 source and target identity decisions — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [CYR-DEC-SESSION-007-SOURCE-SNAPSHOT-001 v0.1.0](decisions/CYR-DEC-SESSION-007-SOURCE-SNAPSHOT-001_Source_Revision_and_Snapshot_Semantics_v0.1.0.md) | Gate B owner decision | Accepted — conceptual semantics only | Separates SourceFileId, exact-byte SourceRevision, SourceSnapshotId and complete SESSION-001 SnapshotId; records generated-source provenance. |
| [CYR-DEC-SESSION-008-TARGET-CONTEXT-001 v0.1.0](decisions/CYR-DEC-SESSION-008-TARGET-CONTEXT-001_Target_Context_Identity_v0.1.0.md) | Gate B owner decision | Accepted — conceptual semantics only | Defines TargetContextId and target-only invalidation boundary; VLU cross-target acceptance remains CYR-DOC-0088-owned. |
| [CYR-DOC-0086 v0.5](specifications/CYR-DOC-0086_Compiler_Context_Compilation_Session_Multi_Project_Compilation_v0.5.md) | Compiler context/session/snapshot specification | Draft / Proposed; SESSION-001/002/007/008 partial decisions recorded | Separates source-semantic, target and complete compilation input identities. |
| [Snapshot Identity Owner Packet v0.1.4](specifications/Cyrastra_Gate_B_Snapshot_Identity_Owner_Resolution_Packet_v0.1.4.md) | Owner-resolution packet | Proposed / non-normative | Reconciles accepted SESSION-007/008 decisions with SESSION-001 SnapshotId. |
| [Snapshot/Dependency Invalidation Audit v0.1.1](Cyrastra_P1_01_Compilation_Snapshot_Identity_Frontend_Dependency_Invalidation_Audit_2026-12-25.md) | Cross-specification audit | Proposed / non-normative | Resolves source-snapshot/target-context/complete-snapshot separation. |
| [P1-01 Source Specification v0.28.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.28.0.md) | Bounded source authority | Owner-authorized | Cross-links hosting identity boundaries; source syntax/semantics unchanged. |
| [P1-01 Conformance Matrix v0.2.33](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.33.md) | Test-design proposal | Proposed / non-executable; 318 scenarios, all Blocked | Adds P1-VER-049…055. |
| [Consolidated Gate A Owner Decision Agenda v0.3.7](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.3.7.md) | Decision-preparation aid | Proposed / non-authoritative | Records partial SESSION-007/008 dispositions and updated baseline. |


## SESSION-009 environment and external-tool input decision — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [CYR-DEC-SESSION-009-ENV-INPUT-001 v0.1.0](decisions/CYR-DEC-SESSION-009-ENV-INPUT-001_Environment_and_External_Tool_Input_Semantics_v0.1.0.md) | Gate B owner decision | Accepted — conceptual admission/reuse semantics only | Default-deny environment admission; explicit dependency closure; secret non-reuse; external-tool provenance. |
| [CYR-DOC-0086 v0.6](specifications/CYR-DOC-0086_Compiler_Context_Compilation_Session_Multi_Project_Compilation_v0.6.md) | Compiler context/session/snapshot specification | Draft / Proposed; SESSION-001/002/007/008/009 partial decisions recorded | Adds environment/external-tool input admission and corrects open-decision status summary. |
| [Snapshot Identity Owner Packet v0.1.5](specifications/Cyrastra_Gate_B_Snapshot_Identity_Owner_Resolution_Packet_v0.1.5.md) | Owner-resolution packet | Proposed / non-normative | Records SESSION-009 default-deny input and secret handling boundary. |
| [Snapshot/Dependency Invalidation Audit v0.1.2](Cyrastra_P1_01_Compilation_Snapshot_Identity_Frontend_Dependency_Invalidation_Audit_2026-12-25.md) | Cross-specification audit | Proposed / non-normative | Records SESSION-009 dependency and reuse boundary. |
| [P1-01 Source Specification v0.29.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.29.0.md) | Bounded source authority | Owner-authorized | Cross-links environment/build hosting boundary; source semantics unchanged. |
| [P1-01 Conformance Matrix v0.2.34](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.34.md) | Test-design proposal | Proposed / non-executable; 325 scenarios, all Blocked | Adds P1-VER-056…062. |
| [Consolidated Gate A Owner Decision Agenda v0.3.8](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.3.8.md) | Decision-preparation aid | Proposed / non-authoritative | Records partial SESSION-009 disposition and updated baseline. |


## SESSION-006 dependency-graph taxonomy audit — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001 v0.1.0](decisions/CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001_P1-01_Graph_NonApplicability_v0.1.0.md) | Gate B owner decision | Accepted within ICP-1 only; general SESSION-006 remains Open | No project/package dependency graph is admitted or required for the single-file, no-import ICP-1 profile; frontend fact closure remains mandatory. |
| [SESSION-006 Dependency-Graph Taxonomy and Authority Audit v0.1.1](Cyrastra_SESSION006_Dependency_Graph_Taxonomy_Audit_2026-12-25.md) | Cross-specification authority audit | Non-normative; general SESSION-006 remains Open | Separates graph families, reconciles bounded ICP-1 non-applicability and records CYR-DOC-0007/0063 source-verification blockers. |
| [CYR-DOC-0086 v0.8](specifications/CYR-DOC-0086_Compiler_Context_Compilation_Session_Multi_Project_Compilation_v0.8.md) | Compiler context/session/snapshot specification | Draft / Proposed; SESSION-006 partially disposed for ICP-1 only | Records the bounded graph non-applicability decision; general project/workspace graph semantics remain Open. |
| [Snapshot Identity Owner Packet v0.1.7](specifications/Cyrastra_Gate_B_Snapshot_Identity_Owner_Resolution_Packet_v0.1.7.md) | Owner-resolution packet | Proposed / non-normative | Reconciles accepted ICP-1 project/package graph non-applicability; general SESSION-006 remains Open. |
| [Snapshot Identity Owner Packet v0.1.6](specifications/Cyrastra_Gate_B_Snapshot_Identity_Owner_Resolution_Packet_v0.1.6.md) | Owner-resolution packet | Proposed / non-normative | Records SESSION-006 blockers; no graph schema accepted. |
| [P1-01 Conformance Matrix v0.2.35](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.35.md) | Test-design proposal | Proposed / non-executable; 329 scenarios, all Blocked | Adds P1-VER-063…066 graph-family safeguards. |
| [P1-01 Conformance Matrix v0.2.51](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.51.md) | Test-design proposal | Proposed / non-executable; 384 unique scenarios, all Blocked | Adds P1-VER-074…077 for ICP-1 project/package graph non-applicability and continued frontend fact dependency closure. |
| [P1-01 Conformance Matrix v0.2.52](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.52.md) | Test-design proposal | Proposed / non-executable; 386 unique scenarios, all Blocked | Adds P1-VER-078/079 for independent FRONT-018 pass-local mutation isolation on failure/cancellation. |
| [P1-01 Conformance Matrix v0.2.53](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.53.md) | Test-design proposal | Proposed / non-executable; 390 unique scenarios, all Blocked | Adds P1-VER-080…083 for forward calls, complete call-graph cycle rejection, GA-13 compositional summaries and independent D09 proof-family coverage. |
| [Consolidated Gate A Owner Decision Agenda v0.3.9](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.3.9.md) | Decision-preparation aid | Proposed / non-authoritative | Records SESSION-006 authority blockers and updated baseline. |


## D09 evidence schema reconciliation with SESSION-007/008/009 — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [D09 Proof Evidence Schema and Validation Contract v0.1.8](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.8.md) | Gate B evidence-schema proposal | Proposed / non-normative; proof issuance and implementation Open | Adds source-semantic snapshot identity, explicit admitted environment/external-tool references, target-context non-dependency by default, and canonical snapshot wording reconciliation. |
| [P1-01 Source Specification v0.30.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.30.0.md) | Bounded source authority | Owner-authorized | Cross-links D09 schema reconciliation; no source syntax/semantics changed. |
| [P1-01 Conformance Matrix v0.2.36](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.36.md) | Test-design proposal | Proposed / non-executable; 334 unique scenarios, all Blocked | Adds P1-VER-067…071 for SESSION-007/008/009 D09 evidence dependencies. |
| [Consolidated Gate A Owner Decision Agenda v0.4.0](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.4.0.md) | Decision-preparation aid | Proposed / non-authoritative | Records D09 identity reconciliation and current source/matrix baselines. |


## D09 immutable issuing-snapshot / VLU consuming-snapshot reconciliation — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [D09 Proof Evidence Schema and Validation Contract v0.2.0](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.2.0.md) | Gate B evidence-schema proposal | Proposed / non-normative; proof issuance and implementation Open | Separates immutable issuing snapshot from current VLU consuming snapshot; requires 0086 compatibility validation. |
| [P1-01 Source Specification v0.32.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.32.0.md) | Bounded source authority | Owner-authorized | Cross-links D09 issuing/consuming snapshot reconciliation; source semantics unchanged. |
| [P1-01 Conformance Matrix v0.2.38](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.38.md) | Test-design proposal | Proposed / non-executable; 336 unique scenarios, all Blocked | Adds P1-VER-073. |
| [Consolidated Gate A Owner Decision Agenda v0.4.2](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.4.2.md) | Decision-preparation aid | Proposed / non-authoritative | Records immutable issuing/consuming snapshot separation. |


## D09 / 0085 / 0086 / 0088 cross-spec integration audit — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [D09 Frontend/Snapshot/VLU Cross-Spec Integration Audit v0.1.0](Cyrastra_P1_01_D09_Frontend_Snapshot_VLU_CrossSpec_Integration_Audit_2026-12-25.md) | Cross-specification integration audit | Non-normative; D09 schema and all lifecycle implementations remain Open | Reconciles D09 v0.2.0 with 0085 producer lifecycle, 0086 identity/dependency ownership and 0088/VLU acceptance; records residual blockers. |


## D11 / IR entity / ABI integration — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [CYR-DOC-0088 v0.3](specifications/CYR-DOC-0088_Frontend_IR_Boundary_Lowering_Contract_v0.3.md) | Frontend-to-IR lowering contract | Draft / Proposed | Corrects mapping authority: 0088 owns mapping relation and preservation; 0094 owns logical IR entities and semantics. Separates stable LogicalIRTypeId from the unresolved IR Type entity handle. |
| [D11 Type Identity / IR Entity / ABI Integration Audit v0.1.0](Cyrastra_P1_01_D11_Type_Identity_IR_Entity_ABI_Integration_Audit_2026-12-25.md) | Cross-specification integration audit | Non-normative | Records D11/0094 identity bridge, stale 0088 mapping ownership and bounded D12 versus general 0095 scope. |
| [P1-01 Source Specification v0.33.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.33.0.md) | Bounded source authority | Owner-authorized | Cross-links the D11 integration audit; no source syntax/semantics changed. |
| [P1-01 Conformance Matrix v0.2.39](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.39.md) | Test-design proposal | Proposed / non-executable; 341 unique scenarios, all Blocked | Adds P1-SEM-083…085 and P1-ABI-020…021. |
| [Consolidated Gate A Owner Decision Agenda v0.4.3](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.4.3.md) | Decision-preparation aid | Proposed / non-authoritative | Records D11/IR entity and D12/0095 integration boundaries. |


## D11 integration audit — corrected conformance baseline — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [P1-01 Source Specification v0.34.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.34.0.md) | Bounded source authority | Owner-authorized | Records the conformance ID uniqueness correction. |
| [P1-01 Conformance Matrix v0.2.40](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.40.md) | Test-design proposal | Proposed / non-executable; 341 unique scenario IDs, all Blocked | Renames the new D12 integration fixtures to P1-ABI-022/023 to avoid collisions. |
| [Consolidated Gate A Owner Decision Agenda v0.4.4](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.4.4.md) | Decision-preparation aid | Proposed / non-authoritative | Current D11 integration and conformance baseline. |


## Final D12 fixture identifier baseline — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [P1-01 Source Specification v0.35.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.35.0.md) | Bounded source authority | Owner-authorized | Records final unique D12 fixture identifiers. |
| [P1-01 Conformance Matrix v0.2.41](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.41.md) | Test-design proposal | Proposed / non-executable; 341 unique scenario IDs, all Blocked | New D12 integration fixtures use P1-ABI-024/025; existing P1-ABI-020…023 preserved. |
| [Consolidated Gate A Owner Decision Agenda v0.4.5](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.4.5.md) | Decision-preparation aid | Proposed / non-authoritative | Final D11/D12 conformance baseline. |


## D11/D12 conformance baseline — final unused fixture IDs — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [P1-01 Source Specification v0.36.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.36.0.md) | Bounded source authority | Owner-authorized | Records final D12 integration fixture IDs. |
| [P1-01 Conformance Matrix v0.2.42](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.42.md) | Test-design proposal | Proposed / non-executable; 341 unique scenario IDs, all Blocked | New D11/D12 integration scenarios use P1-ABI-026/027; existing P1-ABI-020…025 preserved. |
| [Consolidated Gate A Owner Decision Agenda v0.4.6](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.4.6.md) | Decision-preparation aid | Proposed / non-authoritative | Final D11/D12 conformance baseline. |


## D11 / 0089 IR type-reference integration — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [CYR-DOC-0089 v0.3](specifications/CYR-DOC-0089_IR_Core_Instruction_Set_Value_Model_v0.3.md) | IR core/value model | Draft / Proposed | Reconciles mapping authority and distinguishes stable LogicalIRTypeId from context/module-scoped IR Type ID handle. |
| [D11 Type Identity / IR Entity / ABI Integration Audit v0.2.0](Cyrastra_P1_01_D11_Type_Identity_IR_Entity_ABI_Integration_Audit_v0.2.0.md) | Cross-specification integration audit | Non-normative | Integrates 0089 type references into the D11/0088/0094/0095 pipeline. |
| [P1-01 Source Specification v0.37.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.37.0.md) | Bounded source authority | Owner-authorized | Cross-links the D11 type-reference reconciliation. |
| [P1-01 Conformance Matrix v0.2.43](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.43.md) | Test-design proposal | Proposed / non-executable; 345 unique scenarios, all Blocked | Adds P1-SEM-086…088 and P1-IR-025. |
| [Consolidated Gate A Owner Decision Agenda v0.4.7](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.4.7.md) | Decision-preparation aid | Proposed / non-authoritative | Records current D11/0089 integration state. |


## Bounded ICP-1 IR Type entity decision — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [IR Type Entity Handle and Module-Local Table Decision v0.1.0](decisions/CYR-DEC-P1-01-IR-TYPE-ENTITY-001_ICP1_IR_Type_Entity_Handle_and_Module_Local_Table_v0.1.0.md) | Owner technical decision | Accepted, ICP-1 only | Separates stable LogicalIRTypeId from module-local TypeId; selects one type table per live IRModule and one immutable signed-64 entity per logical identity. |
| [CYR-DOC-0089 v0.4](specifications/CYR-DOC-0089_IR_Core_Instruction_Set_Value_Model_v0.4.md) | IR core/value model | Draft / Proposed | Records module-local TypeId use in typed SSA values and references. |
| [CYR-DOC-0094 v0.3](specifications/CYR-DOC-0094_IR_Type_System_Layout_Semantics_v0.3.md) | IR type/layout model | Draft / Proposed | Partially resolves TYPE-001/002 for the exact ICP-1 signed-64 entity. |
| [D11 Integration Audit v0.3.0](Cyrastra_P1_01_D11_Type_Identity_IR_Entity_ABI_Integration_Audit_v0.3.0.md) | Cross-specification integration audit | Non-normative | Records accepted module-local type entity relationship and remaining handle/schema gaps. |
| [P1-01 Source Specification v0.38.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.38.0.md) | Bounded source authority | Owner-authorized | Cross-links bounded IR entity decision. |
| [P1-01 Conformance Matrix v0.2.44](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.44.md) | Test-design proposal | Proposed / non-executable; 351 unique scenarios, all Blocked | Adds P1-SEM-089…092 and P1-IR-026…027. |
| [Consolidated Gate A Owner Decision Agenda v0.4.8](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.4.8.md) | Decision-preparation aid | Proposed / non-authoritative | Records bounded TYPE-001/002 disposition. |


## ICP-1 GA-16 public code and cycle policy — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [GA-16 Diagnostic Codes / Byte Coordinates / Cycle Grouping Decision v0.1.0](decisions/CYR-DEC-GA16-DIAGNOSTIC-CODES-001_ICP1_Public_Codes_Byte_Coordinates_and_Cycle_Grouping_v0.1.0.md) | Owner technical decision | Accepted, ICP-1 only | Stable public code registry, additive compatibility, 1-based line/byte-column presentation, one diagnostic per SCC and no-recovery alignment. |
| [GA-14/15/16 Decision v0.2.1](decisions/CYR-DEC-GA14-GA15-GA16-001_ICP1_Identity_Linkage_Diagnostics_v0.2.1.md) | Owner decision reconciliation | Accepted, ICP-1 only; remaining GA-16 subcontracts Open | Updates GA-16 status and reconciles D11/D12/grammar/lexer decisions. |
| [P1-01 Source Specification v0.39.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.39.0.md) | Bounded source authority | Owner-authorized | Records accepted GA-16 diagnostic code and cycle policy. |
| [P1-01 Conformance Matrix v0.2.45](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.45.md) | Test-design proposal | Proposed / non-executable; 362 unique scenarios, all Blocked | Adds P1-DIAG-001…011. |
| [Consolidated Gate A Owner Decision Agenda v0.4.9](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.4.9.md) | Decision-preparation aid | Proposed / non-authoritative | Records partial GA-16 closure. |


## GA-16 source-byte presentation clarification — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [P1-01 Source Specification v0.40.0](specifications/Cyrastra_P1_01_Bounded_Source_Language_Specification_v0.40.0.md) | Bounded source authority | Owner-authorized | Clarifies accepted 1-based logical line and source-byte column. |
| [P1-01 Conformance Matrix v0.2.46](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.46.md) | Test-design proposal | Proposed / non-executable; 362 unique scenarios, all Blocked | Updates source baseline; fixture IDs unchanged. |
| [Consolidated Gate A Owner Decision Agenda v0.5.0](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.5.0.md) | Decision-preparation aid | Proposed / non-authoritative | Current GA-16 presentation-coordinate baseline. |


## Canonical Gate A register — current GA-05/GA-16 reconciliation — 2026-12-25

The canonical [Gate A Source Subset Owner Decision Register](Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md) now reflects the accepted bounded D11/IR Type entity/D12 decisions and GA-16 code/coordinate/SCC decisions. Its §3 is the current GA-01…GA-16 disposition table; later sections 41–42 summarize GA-16 remaining Open work and the D11/D12 implementation boundary. GA-14/15/16 decision v0.2.1 corrects stale no-recovery and status wording from v0.2.0.


## D09 Place/Cleanup proof-scope, evidence schema and VLU integration — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [D09 Proof Scope Decision v0.2.0](decisions/CYR-DEC-P1-01-D09-PROOF-SCOPE-001_ICP1_Place_and_Cleanup_Proof_Scope_v0.2.0.md) | Owner technical decision | Accepted, ICP-1 only | Complete source-unit subject, Place applicability roles, independent cleanup value/transfer coverage and one normal source exit per function. Evidence schema/validators/issuance remain Open. |
| [D09 Evidence Schema and Validation Contract v0.2.2](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.2.2.md) | Evidence schema proposal | Proposed / non-normative | Separate immutable Place and cleanup proof payloads, result states, dependencies, invalidation and VLU consumption. No wire format or implementation authorization. |
| [D09 Frontend/Snapshot/VLU Integration Audit v0.2.1](Cyrastra_P1_01_D09_Frontend_Snapshot_VLU_CrossSpec_Integration_Audit_2026-12-25.md) | Cross-specification integration audit | Non-normative | Aligns D09 with 0085/0086/0088 and accepted VLU-OD decisions; identifies remaining hosting-interface blockers. |
| [Gate B Evidence Producer Authority Matrix v0.2.9](Cyrastra_Gate_B_Evidence_Producer_Authority_Matrix_v0.2.9.md) | Cross-specification engineering analysis | Proposed / non-normative | Current EA-10/EA-11 producer, proof-scope and VLU status. |
| [Evidence Producer Conformance Coverage Audit v0.2.0](Cyrastra_P1_01_Evidence_Producer_Authority_Conformance_Fixture_Coverage_Audit_2026-12-25.md) | Conformance coverage audit | Non-normative | Reconciles historical producer status with accepted D09 decisions and current fixtures. |
| [P1-01 Conformance Matrix v0.2.47](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.47.md) | Test-design proposal | Proposed / non-executable; 376 unique scenarios, all Blocked | Adds P1-D09-001…014 and updates P1-PLC-007/008 and P1-VER-009. |


## D09 final schema-field and current fixture baseline — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [D09 Evidence Schema and Validation Contract v0.2.3](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.2.3.md) | Evidence schema proposal | Proposed / non-normative | Current opaque unit reference is compilation_unit_identity_ref → conceptual CompilationUnitId; no wire format/implementation approved. |
| [P1-01 Conformance Matrix v0.2.48](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.48.md) | Test-design proposal | Proposed / non-executable; 376 unique scenarios, all Blocked | Updates D09 schema references; no fixture IDs changed from v0.2.47. |
| [D09 Frontend/Snapshot/VLU Integration Audit v0.2.2](Cyrastra_P1_01_D09_Frontend_Snapshot_VLU_CrossSpec_Integration_Audit_v0.2.2.md) | Cross-specification integration audit | Non-normative | Current D09 schema-field, identity and fixture baseline. |
| [Gate B Evidence Producer Authority Matrix v0.2.11](Cyrastra_Gate_B_Evidence_Producer_Authority_Matrix_v0.2.11.md) | Cross-specification engineering analysis | Proposed / non-normative | Current D09 cross-specification baseline. |


## D09 final historical-status reconciliation — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [P1-01 Conformance Matrix v0.2.49](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.49.md) | Test-design proposal | Proposed / non-executable; 376 unique scenarios, all Blocked | Clarifies historical D09 producer-status note; no fixture IDs changed. |
| [D09 Frontend/Snapshot/VLU Integration Audit v0.2.3](Cyrastra_P1_01_D09_Frontend_Snapshot_VLU_CrossSpec_Integration_Audit_v0.2.3.md) | Cross-specification integration audit | Non-normative | Current D09 matrix baseline and historical-status correction. |
| [Gate B Evidence Producer Authority Matrix v0.2.12](Cyrastra_Gate_B_Evidence_Producer_Authority_Matrix_v0.2.12.md) | Cross-specification engineering analysis | Proposed / non-normative | Current D09 authority/fixture reconciliation. |


## Accepted D09 logical evidence schema — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [D09 Logical Evidence Schema Decision v0.1.0](decisions/CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001_ICP1_D09_Logical_Evidence_Schema_and_Validation_Contract_v0.1.0.md) | Owner technical decision | Accepted, ICP-1 only | Accepts logical proof envelope, independent Place/Cleanup payloads, result/validator states, invalidation, VLU consumption and lowering-preservation obligations. |
| [D09 Evidence Schema and Validation Contract v0.3.0](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.3.0.md) | Normative logical schema | Owner-authorized, ICP-1 only | Logical fields and validation obligations; concrete encodings, APIs and implementation remain Open. |
| [P1-01 Conformance Matrix v0.2.50](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.50.md) | Test-design proposal | Proposed / non-executable; 380 unique scenarios, all Blocked | Adds P1-D09-015…018 for schema versioning, independent validation state, identity ownership and lowering preservation. |

| [D09 Frontend/Snapshot/VLU Integration Audit v0.2.4](Cyrastra_P1_01_D09_Frontend_Snapshot_VLU_CrossSpec_Integration_Audit_v0.2.4.md) | Cross-specification integration audit | Non-normative | Records accepted logical schema and remaining 0085/0086/0088 blockers. |
| [Gate B Evidence Producer Authority Matrix v0.2.13](Cyrastra_Gate_B_Evidence_Producer_Authority_Matrix_v0.2.13.md) | Cross-specification engineering analysis | Proposed / non-normative | Current D09 logical schema and producer authority baseline. |


## D09 VLU/lowering owner reconciliation — 2026-12-25

| Document | Type | Status | Scope |
|---|---|---|---|
| [VLU Owner Decision Addendum v0.3.1](decisions/CYR-DEC-0088_VLU_Owner_Decision_Addendum_v0.3.1.md) | Owner technical decision reconciliation | Accepted VLU architecture; current ICP-1 status reconciled | D09 logical schema and proof-scope decisions recognized; concrete VLU hosting interfaces remain Open. |
| [CYR-DOC-0088 v0.4.0](specifications/CYR-DOC-0088_Frontend_IR_Boundary_Lowering_Contract_v0.4.md) | Frontend–IR boundary specification | Draft / Proposed | Current D09 proof/VLU/lowering reconciliation; no implementation authorization. |
| [D09 Frontend/Snapshot/VLU Integration Audit v0.2.5](Cyrastra_P1_01_D09_Frontend_Snapshot_VLU_CrossSpec_Integration_Audit_v0.2.5.md) | Cross-specification integration audit | Non-normative | Reconciles VLU addendum and 0088 current D09 state. |
| [Gate B Evidence Producer Authority Matrix v0.2.14](Cyrastra_Gate_B_Evidence_Producer_Authority_Matrix_v0.2.14.md) | Cross-specification engineering analysis | Proposed / non-normative | Current D09/VLU/lowering status. |


## Current operational navigation and audit documents — 2026-12-30

These are repository-operational documents and audit records. They do not create or renumber Canonical Language Specification IDs:

| Document | Purpose | Authority |
|---|---|---|
| [Root AGENTS.md](../AGENTS.md) | Mandatory AI-agent onboarding, branch rules, accepted bounded language context, dependency policy and engineering workflow | Operational instructions; not normative language semantics |
| [Documentation Index](INDEX.md) | Current navigation entry point for the documentation corpus | Navigation only |
| [End-to-End Repository Audit](audits/Cyrastra_End_to_End_Audit_2026-12-26.md) | Repository inventory, implementation truth, architecture dependencies and audit findings | Non-normative audit |
| [Dependency and Toolchain Audit](dependencies/Cyrastra_Dependency_Audit_2026-12-26.md) | CMake, LLVM, GoogleTest, vcpkg, Windows toolchain and C++ include graph | Non-normative audit |
| [Gate A/B Closure Readiness Audit](audits/Cyrastra_Gate_A_B_Closure_Readiness_Audit_2026-12-30.md) | Reconciles accepted ICP-1 decisions with remaining Gate B evidence and implementation blockers | Non-normative audit |

The canonical registry remains at 106 language/document Canonical IDs. Operational onboarding and audit records are indexed separately so that they do not silently alter historical source-row identity or provenance counts.


## FRONT-005 / FRONT-018 producer-result and transactional closure audit — 2026-12-30

| Document | Type | Status | Scope |
|---|---|---|---|
| [FRONT-005 / FRONT-018 Producer-Result and Transactional Closure Audit v0.1.0](audits/Cyrastra_FRONT005_FRONT018_Producer_Result_and_Transactional_Closure_Audit_2026-12-30.md) | Cross-specification closure-readiness audit | Non-normative; FRONT-005/018 remain Open | Separates subject, producer-result, snapshot and publication-generation identities; distinguishes pass-local mutation isolation from atomic producer-result publication; adds two blocked conformance fixtures. |
| [Frontend Fact Lifecycle Owner Resolution Packet v0.1.1](specifications/Cyrastra_Gate_B_Frontend_Fact_Lifecycle_Owner_Resolution_Packet_v0.1.2.md) | Owner-resolution packet | Proposed / non-normative | Adds conceptual FRONT-005 registry/query/result contract, identity separation, state dimensions, closure/freshness and seven blocked fixtures; no API/primitive approved. |
| [CYR-DOC-0085 v0.2](specifications/CYR-DOC-0085_Frontend_Pass_Manager_Semantic_Pipeline_v0.2.md) | Frontend pass-manager specification | Draft / Proposed; FRONT-005/018 remain Open | Canonical frontend lifecycle owner; semantic producer authority remains with source/type/CFG/ownership owners. |
| [P1-01 Conformance Matrix v0.2.52](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.52.md) | Test-design proposal | Proposed / non-executable; 386 unique scenarios, all Blocked | Adds P1-VER-078/079 for mutation isolation independently of publication atomicity. |


## ICP-1 semantic producer applicability audit — 2026-12-30

| Document | Type | Status | Scope |
|---|---|---|---|
| [ICP-1 Semantic Fact Producer Applicability Audit v0.1.0](audits/Cyrastra_ICP1_Semantic_Fact_Producer_Applicability_Audit_2026-12-30.md) | Non-normative profile applicability audit | No producer API/pass ID approved | Narrows the historical broad producer matrix to accepted ICP-1 obligations; preserves declaration/type/call/GA-13 facts and both independent D09 proof families. |
| [Historical Frontend Semantic Fact Producer Matrix](Cyrastra_P1_01_Frontend_Semantic_Fact_Producer_Matrix_2026-12-22.md) | Cross-specification producer/authority audit | Proposed / non-normative; §17 reconciles ICP-1 scope | Broad general-language domain inventory; use the 2026-12-30 applicability audit for first-profile requirements. |
| [P1-01 Conformance Matrix v0.2.53](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.53.md) | Test-design proposal | Superseded snapshot | 390 scenarios; retained as historical version. |
| [P1-01 Conformance Matrix v0.2.54](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.54.md) | Test-design proposal | Superseded snapshot | 397 scenarios; retained as historical version. |
| [P1-01 Conformance Matrix v0.2.55](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.2.55.md) | Test-design proposal | Proposed / non-executable; 397 unique scenarios, all Blocked | Aligns P1-VER-087 with accepted D09 outcome/validator/freshness model and owner packet v0.1.3. |


## Frontend producer registry owner packet — 2026-12-30

| Document | Type | Status | Scope |
|---|---|---|---|
| [Frontend Fact Lifecycle Owner Resolution Packet v0.1.4](specifications/Cyrastra_Gate_B_Frontend_Fact_Lifecycle_Owner_Resolution_Packet_v0.1.4.md) | Owner-resolution packet | Proposed / non-normative | Clarifies registry conflict-key dimensions versus stable producer identity, separates semantic-authority version from implementation version, aligns terminology with accepted D09 fields, and recommends an immutable built-in compiler-core registry as a non-normative candidate. No API, plugin ABI, or implementation is approved. |
