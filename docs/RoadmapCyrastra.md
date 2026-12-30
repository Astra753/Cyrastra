# RoadmapCyrastra.md

**Срез:** 30 декабря 2026  
**Текущая стадия:** Stage 0 bootstrap-инфраструктура реализована; компилятор остаётся на 1/10 (10%). Текущая bounded source authority — CYR-SPEC-P1-01 v0.40.0. В ICP-1 приняты лексический профиль и конкретная грамматика, а также ряд ограниченных семантических/evidence/ABI решений. Gate A и Gate B остаются открытыми, но основные ICP-1 source decisions (grammar/lexical, bounded types/calls, D09 scope/schema/producers, D11 identity/mapping entry and D12 ABI-only route) приняты в своём ограниченном scope. Остались 0085/0086/0088 hosting contracts, D09 proof issuance/independent validators, D11/D12 implementation/conformance and GA-16 presentation subcontracts. Lexer/Parser, typed frontend, Cyrastra IR, source-to-COFF lowering, runtime and executable linking are not implemented.  
**Оперативный план:** порядок архитектурных зависимостей — §7.3; полный backlog и проверяемый прогресс — [Compiler Progress Dashboard](Cyrastra_Compiler_Progress.md). P0-01B остаётся параллельным provenance workstream и не блокирует bounded slice документами вне его scope.  
**Навигация:** [AI Agent onboarding](../AGENTS.md), [Documentation Index](INDEX.md), [Project History](CyrastraHistory.md), [End-to-End Audit](audits/Cyrastra_End_to_End_Audit_2026-12-26.md), [Dependency Audit](dependencies/Cyrastra_Dependency_Audit_2026-12-26.md), [Gate A/B Closure Readiness Audit](audits/Cyrastra_Gate_A_B_Closure_Readiness_Audit_2026-12-30.md).  
**Границы доказательств:** успешный Stage 0 CI подтверждает только C++ bootstrap, unit tests и LLVM/toolchain smoke checks. LLVM IR/COFF fixtures не компилируют исходный код Cyrastra. Stage 0 source-coordinate slice is present in `SourceFile::location()` with unit coverage for LF/CRLF, tabs and EOF; Stage 0 CI run #139 (GitHub run 52705495471, source commit `a5faedb20ccac230cac86ed2a2399b46b96b4331`) passed the full bootstrap build, CTest and driver smoke. The source coordinate API is not a lexer and does not close Gate A/B.

## 1. Карта проекта

```text
Cyrastra
├── Language Core
│   ├── Lexer / Parser / Grammar
│   ├── AST / Semantic Analysis
│   ├── Type System / Inference
│   ├── Traits / Generics / Coherence / GAT
│   ├── Ownership / Borrow Checker / Lifetimes / Drop
│   └── Control Flow / Errors / Async semantics
├── Compiler
│   ├── Frontend
│   ├── Cyrastra IR
│   ├── Optimization
│   ├── Backend Interface
│   └── LLVM Backend (first)
├── Runtime
│   ├── Memory / Allocators / GC
│   ├── Task / Thread / Scheduler
│   ├── Event Loop / Async I/O
│   ├── Startup / Bootstrap / Shutdown
│   └── Dynamic Loader / Modules
├── ABI & Interoperability
│   ├── Type Layout / Calling Convention
│   ├── FFI ABI
│   ├── Bridge (C/C++/Python/Rust/Java/C#/JS)
│   └── Plugin System
├── Build & Toolchain
│   ├── cyrastra CLI / cyrastra.toml / lockfile
│   ├── Incremental Build / Cache
│   ├── Linker / Artifacts
│   ├── Workspace / Package Manager
│   └── LLVM / SDK / Toolchain Management
├── Standard Library
│   ├── System APIs
│   ├── JSON / CSV / XML / TOML / etc.
│   └── Networking / Files / Process / Memory
├── Platform
│   ├── Windows / Linux / macOS
│   ├── Android / iOS / WASM
│   └── Capabilities / HAL
└── Application Ecosystem
    ├── GUI / Application Framework
    ├── .cyui / .cystyle
    ├── GUI Designer
    ├── Diagnostics / Testing / IDE / LSP
    └── Security / Compatibility / Observability
```

## 2. Статусные определения

| Статус | Значение |
|---|---|
| Documented | Описано в одном или нескольких документах |
| Draft / Proposed | Предложено, но не утверждено |
| Accepted | Явно принято владельцем проекта |
| Implemented | Есть рабочая реализация в коде |
| Tested | Подтверждено тестами/conformance suite |
| Open | Требует решения |
| Needs Source Verification | Не сверено с полным исходником |

Нельзя считать задачу выполненной только потому, что соответствующий документ существует.

## 3. Текущее состояние по направлениям

| Направление | Документировано | Утверждено | Реализовано | Основной долг |
|---|---|---|---|---|
| Vision / naming | Да | Имя Cyrastra и общая цель — да | — | Проверка имени юридически не завершена |
| Grammar / Parser | Archive-derived full-language materials plus CYR-SPEC-P1-01 v0.40.0 | **ICP-1 concrete grammar and fail-fast parse boundary Accepted**; full-language grammar remains unresolved | Lexer/Parser not implemented | Implement the accepted ICP-1 subset only after Gate A/B closure; full-language productions and diagnostics expansion remain separate work |
| Type System | Archive-derived full-language materials plus ICP-1 source/IR decisions | **ICP-1 Int64 identity/domain/alias/equality, D05 positions and D06–D08 transfer semantics Accepted**; broader type system and operations remain Open/Proposed | No source type checker | Implement bounded ICP-1 checks after Gate A/B closure; broader numeric operations, conversions, overflow, dynamic, tuple/Void/Never and SIMD remain future scope |
| Traits / Generics | Архивные материалы + CYR-DOC-0102–0104 и связанные drafts | Static generics/monomorphization — направление; coherence policy не закрыта | Не подтверждено | Orphan/overlap, solver, GAT, specialization, negative/auto traits и object safety |
| Ownership / Lifetime | Archive-derived §§32/34/36 + CYR-DOC-0083 v0.2 | Draft / Proposed; исходник 0027 отдельно не подтверждён | Не подтверждено | Move/borrow/NLL/Drop, Pin, unsafe/provenance и negative conformance cases |
| Cyrastra IR | CYR-DOC-0088–0096 and related frontend/IR drafts | Broader IR/opcode/effect/verifier contracts remain Draft / Proposed; **ICP-1 SourceTypeId → LogicalIRTypeId mapping entry and module-local TypeId relation are accepted** | No Cyrastra IR builder/verifier | Close 0085/0086/0088 hosting contracts and implement bounded mapping, VLU acceptance, IR entities and verifier evidence |
| LLVM Backend | Backend direction and CYR-DOC-0096; target ADR | LLVM выбран первым backend; Windows x86-64 / COFF / Microsoft x64 ABI family принят | Не подтверждено | Pin LLVM/linker/Windows SDK, exact data layout, ABI lowering and executable tests |
| Runtime | Архивные и интеграционные документы | Границы первого sequential runtime предложены; детали Task/GC остаются Open | Не подтверждено | Entry/startup/shutdown, allocator, Drop, runtime ABI; conditional GC/concurrency/async |
| Async I/O / Event Loop | Draft / Proposed v0.2 (`CYR-DOC-0106`) | Нет; 32 решения AIO Open | Не подтверждено | Сверить Task/Scheduler/Ownership/Runtime/ABI; выбрать backend и cancellation policy после аудита |
| Self-hosting | Draft / Proposed v0.2 (`CYR-DOC-0105`) | Нет; 24 решения SH Open | Не подтверждено | Выбрать Stage 0 language/toolchain и закрыть bootstrap trust/reproducibility gates |
| ABI / FFI / Bridge | Архивные материалы + CYR-DOC-0095/0096 drafts; target ADR | Первый ABI family: Microsoft x64 для Windows x86-64 принят; FFI contracts остаются Open | Не подтверждено | Ownership transfer, callback lifetime, error ABI и FFI tests |
| Build / Package Manager | Архивные материалы и Roadmap UX contract | Требования к `cyrastra`, `cyrastra.toml`, `cyrastra.lock` и layout зафиксированы | Не подтверждено | Toolchain identity, linker/artifacts, clean build, cache invalidation and reproducibility |
| Standard Library / Data | Широко описано | JSON/CSV support requested | Не подтверждено | API contracts and serialization semantics |
| GUI / UI Markup | Есть спецификации/реестр | Не подтверждено полностью | Не подтверждено | Core UI contract and `.cyui` grammar |
| Diagnostics / IDE / Testing | Документация и docs-only CI | Диагностики/conformance спроектированы частично; implementation отсутствует | Не подтверждено | Executable harness, fixtures, fuzz/sanitizer strategy, compiler CI and stable diagnostics |

## 4. Приоритеты

### P0 — блокирующие задачи ядра

| ID | Задача | Зависимости | Критерий готовности |
|---|---|---|---|
| P0-01 | Канонический реестр документов, ID, версий и статусов | Все существующие документы | **Первичная инвентаризация исходного корпуса выполнена:** 101 исходная запись; с archive-derived и новыми редакциями текущий реестр содержит 106 Canonical ID. Три группы Legacy ID коллизий классифицированы. Полная сверка оригиналов не завершена. |
| P0-01B | Full-original source verification и provenance reconciliation для 106 Canonical ID | Реестр; матрица; доступные оригиналы и архивные источники | Для каждой из 101 исторической записи проверены доступность и полнота оригинала; для пяти дополнительных записей проверен provenance. Все 106 уже имеют disposition в матрице, но Unverified / Partial / Missing / Lost не повышаются без доказательств. |
| P0-02 | Full-Language Grammar Completion | Lexer/Parser, generics, async, control flow | Full-language productions and disputed syntax resolved. **ICP-1 grammar is already Accepted** under CYR-SPEC-P1-01 v0.40.0; this broader P0 item must not be used to reopen the bounded grammar |
| P0-03 | Full-Language Core Type Semantics | Grammar, Type System, LLVM lowering | Full-language aliases, overflow, conversions, Float, dynamic, tuple/Void/Never and SIMD resolved. **ICP-1's bounded Int64 type identity/domain/alias/equality and logical transfer semantics are already Accepted** and must not be reopened by this broader task |
| P0-04 | Ownership & Borrow Checker | Type System, CFG, closures, async, Drop | Формальные правила move/borrow/NLL/reborrow/pinning/partial move/cancellation |
| P0-05 | Trait & Generic Coherence | Grammar, Type Inference, GAT, ABI | Утверждены orphan/overlap/blanket/specialization/negative/auto traits |
| P0-06 | Type Layout + Smart Passing + ABI | Types, Ownership, FFI | Semantic vs Physical Passing; layout/calling convention/error ABI едины |
| P0-06A | Smart Passing package API and compiler integration | P0-04, P0-06; CYR-DOC-0074/0075/0076 and frontend/IR contracts | **Package boundary/delivery model Accepted (2026-12-19).** Define API, semantic inputs/outputs, pipeline placement, strategy legality, compiler validation, compatibility policy, and conformance; package remains bundled with compiler. |
| P0-07 | Frontend → Cyrastra IR contract | Grammar, semantics, ownership | Typed AST/HIR/IR boundaries; verifier; diagnostics; deterministic lowering |
| P0-08 | LLVM Backend conformance | IR, ABI, target model | Минимальный backend проходит IR/ABI/conformance tests |
| P0-09 | Architecture Decision Registry / ADR | P0-01 | Каждое архитектурное решение имеет ID, статус, rationale и links |

Эта таблица — карта архитектурных блоков, а не требование закрыть весь язык до первого executable. Для реализации применяется §7.3: P0-контракты закрываются для выбранного минимального подмножества; P0-01B продолжается параллельно и не блокирует bounded slice документами, не входящими в это подмножество. P0-09 (ADR) ведётся непрерывно.

### P1 — минимально работающий компилятор и Runtime

| ID | Задача | Зависимости | Критерий готовности |
|---|---|---|---|
| P1-01 | Compiler vertical slice (compile-to-object) | G1–G5; P0 subset contracts | Исходник → diagnostics → typed IR → verified IR → LLVM → object; executable linking is verified separately in P1-03 |
| P1-02 | Minimal Runtime & Startup | P0-06, P1-01 object path | Entry point, main, Runtime ABI boundary, allocation/cleanup, panic/error-to-exit path and shutdown tests for the selected subset |
| P1-03 | One-Target Linker / Artifact Pipeline | P0-06, P1-01, P1-02, explicit target/toolchain identity | Link the emitted object and minimal runtime into one executable; validate symbols, relocations and target/ABI/runtime metadata on one platform |
| P1-04 | Build CLI & manifest | P1-03 | `cyrastra`, `cyrastra.toml`, `cyrastra.lock`; one primary executable in `build/`; internals in `.cyrastra/`; clean-build correctness |
| P1-05 | Incremental Build & Cache | P1-04, complete target/toolchain/dependency identity | Complete fingerprints, sound invalidation, clean/incremental equivalence, cache isolation/corruption tests |
| P1-06 | Diagnostics / Conformance Harness | Starts with P0-02 and runs across P1-01…P1-10 | Structured diagnostics, positive/negative fixtures, golden/regression tests and target-scoped end-to-end tests; test design precedes the implementation it validates |
| P1-07 | Minimal allocator / ownership runtime | P0-04, P1-02 | Drop/cleanup invariants and allocator interface/tests; may be delivered as the R1 portion of P1-02, not a separate prerequisite for linking |
| P1-08 | Concurrency Foundation (Task / Thread / Send / Sync / atomics) | P1-02, P0-04, approved memory/runtime contracts | Task != Thread; ownership, synchronization, cancellation and shutdown contracts; conformance tests |
| P1-09 | Async Execution, Event Loop & I/O (conditional) | P1-08, async/Pin/Drop decisions, P1-02 | Task frame, suspension, cancellation, Event Loop ownership and backend conformance; only required if async is in selected subset |
| P1-10 | Reproducible Build & Release Provenance | P1-03/04/05, conformance evidence | Controlled repeated clean builds satisfy explicit equivalence policy; source/toolchain/dependency/artifact/test traceability is verifiable |

### P2 — экосистема после стабилизации ядра

- Standard Library expansion: files, networking, process, memory, JSON, CSV, XML, TOML and serialization.
- FFI and Bridge: initially C ABI, then Python and other language adapters.
- Workspace, package registry, publishing and dependency security.
- Cross-platform SDK/HAL, Android/iOS/WASM.
- GUI framework, `.cyui`, `.cystyle`, GUI Designer.
- Plugin system, hot reload, dynamic modules.
- IDE/LSP, debugger, profiler, observability and advanced diagnostics.
- Self-hosting Stage 1 and Stage 2 after compiler/IR/ABI stabilization.

## 5. Self-hosting milestone plan

| Этап | Смысл | Входные условия | Критерий готовности |
|---|---|---|---|
| Stage 0 | Bootstrap compiler written in an external implementation language | Minimal language core and LLVM pipeline | Reproducible build of a small Cyrastra compiler |
| Stage 1 | Compiler implementation written in Cyrastra, built by Stage 0 | Stable enough language/runtime/FFI | Stage 0 compiles Stage 1 compiler; tests pass |
| Stage 2 | Cyrastra compiler rebuilds itself | Stage 1 stable | Repeated bootstrap builds satisfy defined equivalence/reproducibility checks |

Bootstrap trust model, comparison policy, compiler versioning and IR compatibility remain Open.

## 6. Аудит коллизий и исправления документации

| ID | Наблюдение | Риск | Действие |
|---|---|---|---|
| AUD-01 | Титул v1.2, footer v1.1 | Неясно, какая редакция нормативная | Установить единый version field; обновить колонтитулы и changelog |
| AUD-02 | Реестр заявляет 82 записи, таблица содержит 101 строку данных | Ненадёжный inventory | Пересчитать, классифицировать документы и синхронизировать число |
| AUD-03 | Legacy ID `58326` дублируется у №12 и №72 | Неоднозначные ссылки на документы | Использовать Canonical ID; Legacy ID сохранять до контролируемой миграции |
| AUD-04 | Legacy ID `59382` дублируется у №52 и №81 | Неоднозначные ссылки на документы | Использовать Canonical ID; Legacy ID сохранять до контролируемой миграции |
| AUD-12 | Legacy ID `92741` дублируется у №24 и №31 | Неоднозначные ссылки на аудиты | Использовать Canonical ID; Legacy ID сохранять до контролируемой миграции |
| AUD-13 | `82741` ошибочно отмечался как коллизия; он встречается только у №10 | Ложное замечание в предыдущем аудите | Снять finding о коллизии; оставить ID №10 без изменений |
| AUD-05 | Есть документы без ID / с неподтверждённым ID | Потеря трассируемости | Ввести стабильный ID registry |
| AUD-06 | Два файла v1.2 идентичны | Ложное впечатление двух редакций | Пометить один как duplicate; оставить один canonical |
| AUD-07 | Реестр и полные исходники не совпадают по доступности | Краткие описания могут быть приняты за спецификации | Source verification каждого WritingBlock |
| AUD-08 | `Int` и `Long` оба обозначают Int64 | Избыточный alias и неоднозначность API | Решить alias policy |
| AUD-09 | Event Loop / Scheduler / Executor / ThreadPool пересекаются по ответственности | Архитектурная неоднозначность | Зафиксировать отдельные контракты и ownership |
| AUD-10 | Runtime Bootstrap, Artifact Metadata, Linker, Loader и Package Manifest описаны раздельно | Несовместимые форматы/идентификаторы | Единый artifact/package/runtime metadata contract |
| AUD-11 | Async cancellation, Drop и borrow lifetimes требуют общей модели | Возможные use-after-free/cleanup ошибки | Cross-spec semantics + cancellation tests |
| AUD-14 | Smart Passing, Type Layout, ABI и FFI должны совпадать | ABI instability | Единый source of truth и conformance tests |

## 7. Карта зависимостей (критический путь)

```text
Canonical Registry / ADR
          |
          v
   Grammar Completion
          |
          v
   Core Type Semantics
       /       \
      v         v
 Ownership    Traits/Generics
      \         /
       v       v
 Type Layout + Smart Passing + ABI
          |
          v
 Smart Passing Internal Package Contract
          |
          v
 Frontend / Typed AST / Cyrastra IR
          |
          v
      LLVM Backend
          |
          v
 Compiler Vertical Slice
          |
          v
 Runtime Startup + Linker + Artifacts
          |
          v
 Build CLI + Incremental Build
          |
          v
 Task/Scheduler + Async I/O
          |
          v
 Stage 1 Self-hosting
          |
          v
 Stage 2 Self-hosting
```

## 8. Definition of Done для каждого архитектурного блока

- [ ] Назначение и границы подсистемы определены.
- [ ] Термины и имена согласованы с каноническим glossary.
- [ ] Нет дублирования ответственности с соседними подсистемами.
- [ ] Все входы/выходы и инварианты формализованы.
- [ ] Связанные документы и зависимости перечислены.
- [ ] Открытые решения зарегистрированы с ID и статусом.
- [ ] Ошибки и диагностики описаны.
- [ ] Conformance tests и негативные тесты перечислены.
- [ ] Статус `Documented / Accepted / Implemented / Tested` выставлен раздельно.
- [ ] Источник и версия каждого утверждения прослеживаются.

## 9. Историческая последовательность (архивная запись)

Прежняя стратегия предполагала завершить полную source verification до начала Grammar Completion и только после полного закрытия P0 переходить к compiler vertical slice. Этот порядок **не является действующим планом**.

Единственный актуальный dependency order — §7.3. Для первого executable закрываются только контракты выбранного подмножества; P0-01B продолжается параллельно и остаётся обязательной работой по происхождению всех 106 Canonical ID. Эта секция сохранена для истории, чтобы не потерять прежнее решение и причину его замены.


## Documentation recovery and continuity

**Priority:** P0  
**Status:** Active — owner decision recorded 2026-12-19.

- [x] Establish a canonical repository policy for documentation provenance, persistence, versioning, and recovery.
- [x] Record owner-declared loss for unavailable originals in the Source Verification Matrix.
- [ ] Complete full-original source verification for the 101 historical records and provenance reconciliation for all five additional records; current disposition is assigned to all 106 IDs.
- [ ] Decide whether each missing specification requires a standalone replacement, a merged successor, or a narrower supplement.
- [x] Draft new editions for `CYR-DOC-0074`, `CYR-DOC-0083–0096`, Self-Hosting & Compiler Bootstrap (`CYR-DOC-0105`) and Async I/O & Event Loop (`CYR-DOC-0106`) — 17/17 planned core recovery drafts exist; approval, source reconciliation, and conformance remain open.
- [ ] Link every replacement to its predecessor, dependencies, Registry entry, History entry, and relevant conformance tests.
- [ ] Reconcile DOCX v1.2 and Markdown archive metadata; generate future exports from canonical repository sources.
- [ ] Establish and verify an independent repository backup outside the chat/Library context.
- [ ] Add a documentation release snapshot/tag after each reviewed milestone.

The governing procedure is [Cyrastra Documentation Continuity & Source Preservation Policy](Cyrastra_Documentation_Continuity_Policy.md). The repository-wide cross-document audit pass is recorded as completed on 2026-12-21 in [End-to-End Project Audit](Cyrastra_End_to_End_Project_Audit_2026-12-21.md). This does **not** close P0-01B: primary-source verification, owner decisions, implementation, and conformance remain separate open work.


### Archive-derived generic specifications (2026-12-19)

- [x] Inspect master archive sections 16, 22 and 24.
- [x] Preserve their complete Draft / Proposed text as standalone files CYR-DOC-0102–0104 with explicit provenance.
- [x] Register the new Canonical IDs and update the Source Verification Matrix.
- [ ] Reconcile Generic Constraints with Grammar, Type Inference, Trait Resolution and Coherence.
- [ ] Reconcile GAT with Trait Objects, Ownership/Lifetimes and projection normalization.
- [ ] Reconcile Generic Functions/Monomorphization with ABI, incremental compilation and code generation.
- [ ] Define conformance tests and explicit acceptance decisions for all three specifications.


## Specification Recovery Plan

The ordered reconstruction programme is maintained in [Cyrastra Specification Recovery Plan](Cyrastra_Specification_Recovery_Plan.md). It sequences the missing compiler contracts by dependency rather than registry number and defines exit gates for each wave.

Current source inventory after the archive-section extraction:
- Full-original verification remains open for the 101 historical records; provenance reconciliation remains open for five additional records. The current matrix assigns source-disposition categories to all 106 Canonical IDs.
- The older 101-record breakdown is historical and is not a current source-status total.
- The current snapshot is the 106-ID matrix in §7.1: 78 Unverified, 8 Partial / Missing, 17 Lost — Owner Declared for originals, and 3 Partial — archive text available.
- These source-disposition categories do not imply design approval, implementation or test completion.

These counts describe source disposition, not design approval or implementation status.


### CYR-DOC-0083 v0.2 — 2026-12-19

- [x] New edition drafted from surviving master-archive summaries; original v0.1 remains recorded as lost.
- [ ] Owner review of PLACE-001…PLACE-020.
- [ ] Cross-specification reconciliation with Ownership, Control Flow, Pointer Provenance and IR.
- [ ] Conformance tests and verifier contract.


### CYR-DOC-0083 cross-specification review — 2026-12-19

- [x] Compare against surviving Ownership & Lifetime Phase 1/2 and Core Semantics Integration Audit.
- [x] Record provisional result: no direct contradiction found in reviewed evidence.
- [x] Record evidence limitations and PLACE-021…PLACE-025.
- [ ] Formalize dependent Pointer Provenance, Type Layout, CFG and IR contracts.
- [ ] Close PLACE-001…PLACE-025 before approval.

## Documentation recovery update — 2026-12-19

- **CYR-DOC-0084 v0.2 — Typed AST & Frontend IR:** Draft / Proposed created in `docs/specifications/`; v0.1 remains owner-declared lost.
- Scope now records AST/Resolved AST/Typed AST/Frontend IR boundaries, source provenance, identity domains, error/recovery nodes, and Place/ownership/CFG handoff.
- TAST-001…TAST-018 remain Open; no implementation or test completion is claimed.
- Next dependency-sensitive contract in Wave A: CYR-DOC-0088 Frontend–IR Boundary & Lowering Contract. CYR-DOC-0085/0087 remain required for pass orchestration and conformance.

## Documentation recovery update — 2026-12-19

- **CYR-DOC-0088 v0.2 — Frontend–IR Boundary & Lowering Contract:** Draft / Proposed created in `docs/specifications/`; v0.1 remains owner-declared lost.
- The draft formalizes lowering preconditions and semantic preservation for types, evaluation order, CFG/divergence, Place/ownership/Drop, calls, generics/traits, async, Smart Passing, and source provenance.
- LOWER-001…LOWER-018 remain Open; no implementation or test completion is claimed.
- Next dependency-sensitive contract: **CYR-DOC-0089 — IR Core Instruction Set & Value Model**, the receiving representation contract needed to make lowering outputs precise.

## Documentation recovery update — 2026-12-19

- **CYR-DOC-0089 v0.2 — IR Core Instruction Set & Value Model:** Draft / Proposed created in `docs/specifications/`; v0.1 remains owner-declared lost.
- Defined proposed SSA/value/block-argument/instruction/terminator/effect boundaries and structural verifier requirements.
- IR-001…IR-018 remain Open; no implementation or test completion is claimed.
- Next dependency-sensitive contract: **CYR-DOC-0090 — IR Memory, Addressing & Pointer Semantics**.


### Documentation recovery — CYR-DOC-0090 (2026-12-19)
- [x] Create new Draft / Proposed edition of CYR-DOC-0090 v0.2; preserve v0.1 as Lost — Owner Declared.
- [x] Register provenance, scope, authority boundaries, and MEM-001…MEM-024 Open decisions.
- [x] Record provisional cross-spec review against CYR-DOC-0083, 0084, 0088 and 0089.
- [ ] Resolve memory-object identity, pointer provenance, access semantics, alias evidence, and transformation invalidation.
- [ ] Reconcile with CYR-DOC-0050/0051, CYR-DOC-0091…0096, Type Layout, ABI, and runtime contracts.
- [ ] Define verifier rules and executable conformance tests.


### Documentation recovery — CYR-DOC-0091 (2026-12-19)
- [x] Create new Draft / Proposed edition of CYR-DOC-0091 v0.2; preserve v0.1 as Lost — Owner Declared.
- [x] Define proposed CFG, reachability, dominance, post-dominance, loop and invalidation boundaries.
- [x] Record CFG-001…CFG-022 as Open decisions and provisional cross-spec review.
- [ ] Resolve exceptional/cleanup/suspension edge semantics and post-dominance exit policy.
- [ ] Reconcile with CYR-DOC-0026 and CYR-DOC-0092; add executable CFG and dominance conformance tests.


### Documentation recovery — CYR-DOC-0094 (2026-12-19)
- [x] Create new Draft / Proposed edition of CYR-DOC-0094 v0.2; preserve v0.1 as Lost — Owner Declared.
- [x] Define IR type identity, type well-formedness, logical type/layout separation, layout environment, aggregate layout boundaries, and layout cache validity.
- [x] Record TYPE-001…TYPE-030 as Open decisions and provisional cross-spec review.
- [ ] Resolve target data-layout environment, primitive/type equality rules, aggregate/variant representation, ZST/DST semantics, and layout cache invalidation.
- [ ] Reconcile with source Type Semantics/Type Layout, CYR-DOC-0092/0093/0095/0096; add executable verifier and cross-target layout conformance tests.

**Recovery-plan orientation:** 7 of 17 planned core recovery documents are complete; 10 remain. CYR-DOC-0094 is the seventh completed document in the plan. Three archive-derived documents CYR-DOC-0102–0104 are tracked separately and are not included in the 17-document denominator.


### Documentation recovery — CYR-DOC-0095 (2026-12-19)
- [x] Create new Draft / Proposed edition of CYR-DOC-0095 v0.2; preserve v0.1 as Lost — Owner Declared.
- [x] Define logical/physical signature separation, call-site model, parameter/result classification boundaries, hidden parameters, caller/callee obligations, and Smart Passing/ABI authority boundary.
- [x] Record ABI-001…ABI-034 as Open decisions and provisional cross-spec review.
- [ ] Resolve target ABI profiles, parameter/return classification, stack/register rules, varargs, FFI, unwind, tail calls, and ABI versioning.
- [ ] Integrate with CYR-DOC-0092/0093/0094/0096 and add executable caller/callee interoperability and cross-target tests.

**Recovery-plan orientation:** 8 of 17 planned core recovery documents are complete; 9 remain. CYR-DOC-0095 is the eighth completed document in the plan. Three archive-derived documents CYR-DOC-0102–0104 are tracked separately and are not included in the 17-document denominator.


### Documentation recovery — CYR-DOC-0096 (2026-12-19)
- [x] Create new Draft / Proposed edition of CYR-DOC-0096 v0.2; preserve v0.1 as Lost — Owner Declared.
- [x] Define backend input, selection/legalization boundaries, machine representation, register constraints, memory/CFG/ABI lowering, frame construction, and verifier obligations.
- [x] Record CODEGEN-001…CODEGEN-034 as Open decisions and provisional cross-spec review.
- [ ] Define target descriptions, supported target matrix, MIR schema, register allocation interface, and LLVM compatibility contract.
- [x] Draft CYR-DOC-0092 v0.2 and CYR-DOC-0093 v0.2; originals v0.1 remain Lost — Owner Declared.
- [ ] Reconcile optimization and alias contracts with CYR-DOC-0014, language/runtime semantics, target ABI profiles, and Smart Passing; implement backend verifier and executable per-target conformance tests.

**Recovery-plan orientation:** 13 of 17 planned core recovery documents are complete; 4 remain. CYR-DOC-0086 is the thirteenth completed document in the plan. Three archive-derived documents CYR-DOC-0102–0104 are tracked separately and are not included in the 17-document denominator.


### Documentation recovery — CYR-DOC-0093 (2026-12-19)
- [x] Create new Draft / Proposed edition of CYR-DOC-0093 v0.2; preserve v0.1 as Lost — Owner Declared.
- [x] Define conservative alias outcomes, location/range evidence, Mod/Ref, memory dependence, call/escape reasoning, CFG scope, and evidence invalidation.
- [x] Record ALIAS-001…ALIAS-028 as Open decisions and provisional cross-spec review.
- [ ] Define the alias query/evidence schema, object identity, range model, effect summaries, path-sensitive joins, and Memory SSA/dependence representation.
- [ ] Reconcile with CYR-DOC-0092, language provenance/concurrency contracts, and Smart Passing v0.2; add executable alias and dependence conformance tests.

**Recovery-plan orientation:** 10 of 17 planned core recovery documents are complete; 7 remain. CYR-DOC-0093 is the tenth completed document in the plan. Three archive-derived documents CYR-DOC-0102–0104 are tracked separately and are not included in the 17-document denominator.


### Documentation recovery — CYR-DOC-0092 (2026-12-19)
- [x] Create new Draft / Proposed edition of CYR-DOC-0092 v0.2; preserve v0.1 as Lost — Owner Declared.
- [x] Define pass/pipeline contracts, analysis lifecycle, preservation/invalidation, semantic legality, verifier boundaries, determinism, caching, and failure handling.
- [x] Record OPT-001…OPT-030 as Open decisions and provisional cross-spec review.
- [ ] Reconcile with CYR-DOC-0014 and finalize analysis/preservation APIs with CYR-DOC-0091 and CYR-DOC-0093.
- [ ] Define executable pass-manager and transformation conformance tests before claiming implementation readiness.

**Recovery-plan orientation:** 11 of 17 planned core recovery documents are complete; 6 remain. CYR-DOC-0102–0104 remain separately tracked archive-derived documents and are not included in the denominator.


### Documentation recovery — CYR-DOC-0085 (2026-12-19)
- [x] Create new Draft / Proposed edition of CYR-DOC-0085 v0.2; preserve v0.1 as Lost — Owner Declared.
- [x] Define frontend stages, pass contracts, semantic fact ownership, representation transitions, invalidation, error recovery, verification barriers, and lowering handoff.
- [x] Record FRONT-001…FRONT-025 as Open decisions and provisional cross-spec review.
- [ ] Reconcile exact semantic-stage ordering with full type/control-flow/ownership specifications.
- [x] Draft CYR-DOC-0086 v0.2 for compiler context, session/snapshot identity, project isolation, cache validity, cancellation, and artifact publication; original v0.1 remains Lost — Owner Declared.
- [ ] Finalize snapshot/cache schemas and session APIs; define executable frontend conformance in CYR-DOC-0087.

**Recovery-plan orientation:** 12 of 17 planned core recovery documents are complete; 5 remain. CYR-DOC-0102–0104 remain separately tracked archive-derived documents and are not included in the denominator.


### Documentation recovery — CYR-DOC-0086 (2026-12-19)
- [x] Create new Draft / Proposed edition of CYR-DOC-0086 v0.2; preserve v0.1 as Lost — Owner Declared.
- [x] Define context/session/snapshot identity, multi-project isolation, state ownership, incremental dependencies, cache validity, concurrency, cancellation, diagnostics, and artifact publication.
- [x] Record SESSION-001…SESSION-028 as Open decisions and provisional cross-spec review.
- [ ] Finalize project graph ownership with CYR-DOC-0007, IDE supersession with CYR-DOC-0011, and executable conformance with CYR-DOC-0087.

**Recovery-plan orientation:** 13 of 17 planned core recovery documents are complete; 4 remain. CYR-DOC-0102–0104 remain separately tracked archive-derived documents and are not included in the denominator.


## Исторический checkpoint — 19 декабря 2026 (заменён разделом 11)

На момент этой записи было подготовлено 14 из 17 документов. Последним был CYR-DOC-0087 v0.2; Smart Passing ещё ожидал dependency audit. Этот checkpoint сохранён для истории и больше не отражает текущий статус.

## 10. Предварительный task map для CYR-DOC-0074 v0.2 — завершён 19 декабря 2026

SP-AUD-01…SP-AUD-08 были использованы как карта предварительного аудита. Аудит подтвердил границы authority: Smart Passing выбирает только Physical Passing; ownership/Copy/Move/Borrow/Drop остаются семантикой языка; Place/Borrow, provenance, alias evidence, layout, ABI, optimizer и backend сохраняют собственных владельцев.

Сверка исходных CYR-DOC-0027, 0050, 0051, 0075, 0076 и 0043 не завершена: их статусы остаются Unverified. Поэтому CYR-DOC-0074 v0.2 сохраняет связанные вопросы открытыми, а не принимает отсутствующие правила за утверждённые.

## 11. Smart Passing — CYR-DOC-0074 v0.2 — 19 декабря 2026

**15/17 документов подготовлено**

Создана новая редакция CYR-DOC-0074 v0.2 — Smart Passing Formal Semantics. Оригинал v0.1 остаётся Lost — Owner Declared; новая редакция не является восстановлением оригинала.

Закреплены границы Semantic Passing / Physical Passing, семантическая неизменность Copy/Move/Borrow/Drop/lifetime, ограничения Copy/Move Elision, evidence для Place/ownership/provenance/alias/layout/ABI/backend, escape analysis, концептуальный Physical Passing Plan, compiler-owned validation, fallback, invalidation и conformance.

SP-001…SP-032 остаются Open. Исходные CYR-DOC-0027/0050/0051/0075/0076/0043 имеют статус Unverified и требуют сверки; пакетная архитектура Smart Passing принята, но наличие реализации не подтверждено.

**Осталось:** Self-Hosting & Compiler Bootstrap и Async I/O & Event Loop. Следующий шаг — не начинать их автоматически: сначала провести общий аудит оставшихся зависимостей и источников.


## 12. Следующий блок — Self-Hosting & Compiler Bootstrap и Async I/O — аудит от 19 декабря 2026

Проведён предварительный аудит двух оставшихся документов. Полные оригиналы v0.1 недоступны; в мастер-архиве сохранились только краткие summaries. Сначала готовится Self-Hosting & Compiler Bootstrap v0.2, затем Async I/O & Event Loop v0.2.

**Self-Hosting:** Stage 0/1/2, toolchain identity, IR/compiler compatibility, build graph, reproducibility, bootstrap trust/comparison и stage promotion. Язык Stage 0 не выбран. Compiler bootstrap не смешивается с Runtime/Process bootstrap.

**Async I/O:** Event Loop отделён от Scheduler, Executor и ThreadPool; readiness/completion abstraction остаётся открытой; Task lifecycle, cancellation, cleanup, blocking I/O, fairness, backpressure, shutdown и platform matrix требуют сверки с Runtime/Concurrency/Ownership/ABI.

Подробные задачи SH-AUD-01…07 и AIO-AUD-01…07, зависимости и критерии готовности внесены в Specification Recovery Plan и Project-Wide Audit. До создания каждой новой редакции сохраняем открытые решения и не объявляем реализацию.


## 13. Self-Hosting & Compiler Bootstrap — CYR-DOC-0105 v0.2 — 19 декабря 2026

Создана новая редакция CYR-DOC-0105 v0.2. Оригинал v0.1 остаётся Lost — Owner Declared; v0.2 не является восстановлением. Формализованы Stage 0/1/2, host/target separation, bootstrap dependency graph, language subset gates, IR/toolchain provenance, reproducibility/comparison, trust model, promotion gates и recovery. Язык Stage 0 не выбран. SH-001…SH-024 остаются Open. Самохостинг и работающий bootstrap chain не заявляются.

**Прогресс:** 16/17; остался Async I/O & Event Loop.


## 14. Async I/O & Event Loop — CYR-DOC-0106 v0.2 — 19 декабря 2026

Создана новая редакция CYR-DOC-0106 v0.2. Оригинал v0.1 остаётся Lost — Owner Declared; v0.2 не является восстановлением. Разделены Event Loop, Scheduler, Executor, ThreadPool и compiler/build task scheduler; описаны readiness/completion abstraction, I/O operation lifecycle, Task integration, cancellation races, ownership/lifetime/Pin/Drop, blocking I/O, fairness/backpressure, platform backends и shutdown.

AIO-001…AIO-032 остаются Open. Исходные runtime/concurrency/FFI документы имеют статусы Unverified или Partial / Missing; реализации Event Loop или backend не заявляются.

**Прогресс документационного восстановления:** 17/17 документов подготовлено. Это означает завершение чернового документирования, но не закрытие source verification, design approval или implementation.


## 7. Сквозная последовательность и readiness gates — аудит 20 декабря 2026

Этот раздел уточняет порядок работ из предыдущих таблиц. Старые приоритеты P0/P1 сохраняются как историческая task map, но для планирования реализации следует использовать последовательность и gates ниже. Статус документа, архитектурное принятие, реализация и тестовое доказательство — независимые оси.

### 7.1 Source inventory snapshot

По Registry и исправленной Source Verification Matrix:
- 101 исходная запись + 5 дополнительных записей = **106 уникальных Canonical ID**;
- 78 Unverified;
- 8 Partial / Missing;
- 17 Lost — Owner Declared для оригиналов (новые редакции не являются восстановлением);
- 3 Partial — archive text available.

Эти категории взаимоисключающие в текущем snapshot и дают 106. Они описывают доступность/происхождение источника, а не принятие дизайна или наличие реализации. См. [Source Verification Matrix](Cyrastra_Source_Verification_Matrix.md).

### 7.2 Readiness gates

| Gate | Область | Exit evidence |
|---|---|---|
| G0 | Source authority and governance | У каждой реализуемой семантики есть владелец, provenance, статус и список unresolved decisions; summaries не подменяют originals |
| G1 | Minimal language subset | Зафиксированы grammar, type, trait/generic, control-flow и error semantics для выбранного подмножества; positive/negative fixtures |
| G2 | Memory-safety subset | Ownership/borrow/Drop/unsafe/provenance границы согласованы для выбранных конструкций; verifier/conformance evidence |
| G3 | Frontend and IR | Typed frontend, lowering, core IR, CFG и verifier имеют проверяемые invariants и diagnostic/source mapping |
| G4 | Transformations | Optimization/alias/evidence preservation и invalidation проверяются differential/regression tests; fallback определён |
| G5 | Target and ABI | Один начальный target profile, layout, calling convention, object format и ABI tests; LLVM остаётся backend, не семантическим авторитетом |
| G6 | Minimal runtime executable | Entry/main, runtime bootstrap, allocation/cleanup, diagnostics, exit/shutdown и lifecycle tests для ограниченного профиля |
| G7 | Build and artifact pipeline | cyrastra/cyrastra.toml, linker/artifact identity, cache invalidation и clean/incremental build correctness |
| G8 | Conformance and release evidence | Повторяемая test suite, target-scoped claims, malformed-input/fuzz evidence, package validation и build provenance |
| G9 | Bootstrap/self-hosting | Stage 0/1/2 boundaries, trusted toolchain, reproducible comparison и passing bootstrap evidence |

Gate design and fixtures should be prepared before the implementation they validate. Passing a gate for one target/subset does not imply support for other targets or language features.

### 7.3 Dependency-ordered implementation programme

1. **Governance and source authority:** resolve source/decision ownership for the exact initial language subset. Keep Unverified and Lost records explicit; do not block bounded progress on unrelated ecosystem specifications.
2. **Language semantics:** grammar/parser, type checking/inference, required traits/generics, control flow and diagnostics for the chosen subset.
3. **Memory semantics:** ownership, borrowing, Drop, pointer/provenance and unsafe boundary needed by that subset; defer unsupported constructs explicitly.
4. **Frontend/IR:** typed AST, pass/session boundaries, lowering, core IR, CFG, verifier and source provenance.
5. **Optimization:** begin with conservative transformations; require semantic-preservation evidence and invalidation tests before enabling more aggressive passes.
6. **Target/ABI:** Windows x86-64 is selected as the first target (`x86_64-pc-windows-msvc`, COFF, Microsoft x64 ABI); pin LLVM/linker/Windows SDK, deployment baseline, data layout and toolchain identity.
7. **Minimal Runtime:** define process entry, Runtime ABI boundary, startup/shutdown, basic allocation, diagnostics and deterministic cleanup before expanding concurrency/async.
8. **Build/link:** emit and link one executable; add artifact metadata, dependency identity, incremental cache correctness and the required UX contract.
9. **Quality/security/release:** conformance corpus, fuzzing and malformed-input validation, threat model, reproducibility and target-scoped release evidence.
10. **Expansion:** broader concurrency/async I/O, Standard Library, FFI bridges, platforms/SDK/HAL, plugins, IDE/debugger, GUI and finally self-hosting as dependencies stabilize.

#### 7.3.1 Текущий execution order для P1-01 (2026-12-22)

Предыдущие пункты §7.3 задают крупные фазы. Для текущего состояния проекта следующий порядок является более точным и не разрешает преждевременную реализацию:

1. **Authority path (Gate A):** выбрать один путь для нормативного источника P1-01: (A) восстановить и проверить исторические CYR-DOC-0001/0002/0003/0025/0026/0072 либо (B) явно утвердить новую версионированную bounded authority. Нельзя смешивать архивные обзоры, Draft-фрагменты и неподтверждённые выдержки как будто это один утверждённый источник.
2. **GA-01…GA-16 source decisions:** закрыть границы одного source unit, function/declaration form, параметры/результат, видимость и порядок деклараций, direct calls, recursion/forward references, body/return, locals, expression subset, control-flow exclusions и diagnostics. **GA-05 остаётся отдельным блокирующим решением:** направление ICP-1 Option A уже Accepted, но это не утверждает точное имя/идентичность source Type, value domain, alias policy, representation и transfer clauses; детальный GA-05 остаётся Open / blocking.
3. **Source semantic proof bundle:** до Gate B зафиксировать by-value parameter/result semantics и отсутствие наблюдаемой address identity; signed-value preservation obligations; evaluation order; call effects/divergence/exception/cleanup boundary; source encoding/invalid-input/BOM/newline/coordinate policy; diagnostic authority/recovery. Если какое-либо исключение не доказано, соответствующая Place/ownership/effect ветка остаётся обязательной. Детальная проверка call graph, нормального возврата и argument/result границы вынесена в [P1-01 Call Graph, Effects and Termination Closure Audit](Cyrastra_P1_01_Call_Graph_Effects_and_Termination_Closure_Audit_2026-12-22.md); предложенное ограничение call arguments только parameter references пока не принято.
4. **Gate B logical IR core:** после Gate A утвердить минимальные IR-001/002/004/005/006/009/012/013 и CFG-001/002/006 invariant/017/019/021: one-block containment, SSA definition/use ordering, parameter/call-result identity, direct-call target, provenance, return terminator, conservative call effects и явную политику non-returning/exceptional exits.
5. **Gate B type/signature:** утвердить TYPE-001/002/003/005/006/007/016/017/019/022/028/029/030 и ABI-001/002/003/004/005/006/007/008/010/014/015/016/024/030/031/034 только в диапазоне реально принятого source subset. Не переносить LLVM i64 в source contract по умолчанию.
6. **Conditional Place / Smart Passing choice:** либо получить compiler-owned, type- and operation-scoped proof, что Place/Move/Borrow/init/Drop неприменимы, либо включить требуемые анализы. Отдельно выбрать PPP или формально определённый ABI-only path; если PPP выбран — определить его аргументный scope, оставить SP-031 result/return ownership явно решённым и сохранить compiler-owned fail-closed validator. ABI classification обязательна при любом варианте.
7. **Verifier/conformance closure:** согласовать владельцев verifier phases, положительные/отрицательные fixtures, source provenance, ABI classification и semantic-preservation evidence. Gate B закрывается только после утверждения контракта и наличия исполняемых проверок, а не по наличию proposal-файлов.
8. **Implementation authorization:** только после закрытия Gate A и релевантных Gate B решений разрешить conforming Lexer → Parser → resolver/type checker → typed frontend/VLU → logical IR builder/verifier → ABI classifier → LLVM lowering. COFF smoke fixtures остаются отдельным backend evidence layer.

**Текущий статус (обновлено 2026-12-23):** ICP-1 Option A direction — Accepted; это принятое профильное направление, а не закрытый детальный GA-05. AUTH-01 Path A/Path B остаётся невыбранным; GA-06/07/08/09/13 остаются без owner-selected options; PPP-vs-ABI-only и SP-031 остаются Open; Gate A/B остаются Open. Это sequencing refinement, не owner decision. P0-01B source verification продолжается параллельно и не заменяет authority path для P1-01.

**Подготовительные артефакты:** [Bounded Compiler Vertical Slice Proposal](Cyrastra_Bounded_Compiler_Vertical_Slice_Proposal.md), [ADR — First compiler target: Windows x86-64](ADR_First_Compiler_Target_Windows_x86_64.md), [Proposed Windows x86-64 toolchain profile](Proposed_Windows_x86_64_Toolchain_Profile.md) и [Windows x86-64 COFF conformance plan](Windows_x86_64_COFF_Conformance_Plan.md). [Cyrastra IR → LLVM lowering boundary proposal](Cyrastra_IR_to_LLVM_Lowering_Boundary_Proposal_2026-12-22.md). P1-01 требует LLVM для COFF object emission; MSVC/SDK/linker нужны на этапе P1-03 linking. Proposal остаётся Draft / Proposed по языковому subset; выбор платформы и ABI family зафиксирован как Accepted. Toolchain proposal рекомендует LLVM 23.1.7 (официальный Windows x64 `clang+llvm` zstd archive; SHA-256 и provenance assets зафиксированы), MSVC 14.52 и Windows SDK 10.0.26100.9457, но не принят. Предварительный кандидат на linker — `lld-link`, `link.exe` остаётся сравнительным эталоном; решение Open до P1-03 tests. Для P1-01 добавлены fixture, PowerShell harness и `.github/workflows/windows-coff-smoke.yml`. Два последовательных CI run #3 и #4 прошли: SHA-256 и LLVM provenance проверены, инструменты 23.1.7 распакованы и запущены, AMD64 COFF/symbol/section/disassembly assertions и отрицательный ARM64 fixture успешны ([run #3](https://github.com/Astra753/Cyrastra/actions/runs/50897575309), [run #4](https://github.com/Astra753/Cyrastra/actions/runs/50897826891)). Затем добавлен пятиаргументный direct-call fixture для проверки Microsoft x64 ABI и COFF relocation; он прошёл в [run #6](https://github.com/Astra753/Cyrastra/actions/runs/50898138315). В [run #8](https://github.com/Astra753/Cyrastra/actions/runs/50898344112) прошла автоматическая проверка загрузки пятого входного аргумента из `0x50(%rsp)` и передачи в `0x20(%rsp)`. В [run #10](https://github.com/Astra753/Cyrastra/actions/runs/50898723221) прошли проверки caller shadow-space/alignment reservation, callee stack offset и возврата через RAX. Добавлен шестаргументный fixture с двумя стековыми аргументами; он прошёл в [run #14](https://github.com/Astra753/Cyrastra/actions/runs/50899100493), включая два outgoing stack slots, 56-byte caller frame и callee offset шестого аргумента. Fixture `external-symbol.ll` проверяет undefined external COFF symbol и `IMAGE_REL_AMD64_REL32`; harness проверяет `IMAGE_SYM_UNDEFINED` и external storage class. Тест прошёл в [run #17](https://github.com/Astra753/Cyrastra/actions/runs/50899482038). Это подтверждает object-level symbol preservation, но не определяет Cyrastra source mangling/visibility или выбор linker. Runner `windows-2025` содержит LLVM 20.1.8, поэтому CI явно устанавливает 23.1.7; deployment baseline и CI image reproducibility остаются Open.

**Результат следующей сверки:** [First Vertical Slice Reconciliation Audit](Cyrastra_First_Vertical_Slice_Reconciliation_Audit_2026-12-21.md). Первоначальный proposal уточнён: P1-01 заканчивается object emission; process entry/runtime отнесены к P1-02/P1-03; арифметика, branching и full borrow checking не включаются без необходимых source-semantic решений. Языковые решения остаются Draft / Proposed до отдельного решения владельца; выбор Windows x86-64 как первой платформы принят в ADR.

#### 7.3.2 Seven-production grammar closure checkpoint — 2026-12-22

The [Gate A Seven Grammar Productions Closure Audit](Cyrastra_Gate_A_Seven_Grammar_Productions_Closure_Audit_2026-12-22.md) confirms that none of the seven required grammar areas has a complete concrete production. Five have partial example/summary evidence; direct-call syntax and visibility/declaration ordering remain unresolved. The syntax-neutral grammar in the bounded proposal is not parseable and cannot authorize a parser. A minimum lexical contract (identifiers, keywords, punctuation, trivia, encoding and malformed-input handling) is also required.

Next dependency is unchanged: select Path A (recover historical source authorities) or Path B (explicitly approve a new versioned bounded authority). If Path B is selected, author a separate normative P1-01 grammar/lexical contract and trace every production to GA decisions. Do not write conformance source fixtures or begin a conforming Lexer/Parser before this authority is approved. No path is selected here; Gate A/B remain Open, GA-05 remains blocking, and compiler progress remains 1/10 (10%).

#### 7.3.3 Historical authority recovery checkpoint — 2026-12-22

The [Historical Authority Recovery Check](Cyrastra_Gate_A_Historical_Authority_Recovery_Check_2026-12-22.md) found no standalone original for CYR-DOC-0001/0002/0003/0025/0026/0072 in the currently connected Library or checked repository trees/searches. This is bounded availability, not proof of permanent loss; keep all six Unverified.

Operational next step:
1. Owner may provide an exact historical export or verified external locator; then verify provenance and completeness before using it.
2. If no original is available, owner must explicitly approve Path B: a new versioned normative bounded P1-01 authority.
3. Do not infer grammar, GA-05 source types, diagnostics or semantic rules from absence of originals.
4. Keep Lexer/Parser implementation blocked until the new or recovered authority is approved.

No path is selected by this checkpoint. Gate A/B remain Open; GA-05 remains blocking; progress remains 1/10 (10%).

#### 7.3.4 P1-01 bounded grammar approval package — 2026-12-22

Created [P1-01 Bounded Source Grammar Approval Draft](Cyrastra_P1_01_Bounded_Source_Grammar_Approval_Draft_2026-12-22.md). It consolidates candidate EBNF for the narrow function/parameter/result/body/return shape, leaves direct-call syntax and statement termination explicitly OPEN, inventories the minimum lexical decisions, and traces semantic/diagnostic requirements to Gate A and Gate B.

This is an owner-review package only. It does not select Path B, turn archive examples into accepted grammar, close GA-05, or authorize Lexer/Parser implementation. Next: review the explicit OPEN items, resolve Path A/Path B, and record owner choices in the canonical Gate A register. Source fixtures remain blocked until concrete grammar and lexical policy are approved. Gate A/B remain Open; compiler progress remains 1/10 (10%).

### 7.4 Required build UX

Preserve the project requirement: one primary executable in build/; internal/intermediate artifacts under .cyrastra/; incremental builds enabled by default; CLI cyrastra; project configuration cyrastra.toml; user-facing workflow comparable in simplicity to g++.

### 7.5 Runtime staging for the first executable

The first executable is scoped to a single target and a deliberately bounded language subset. Its minimum runtime is the process contract, entry/main, required Runtime Context, allocation strategy for supported values, deterministic cleanup for owned resources, diagnostics/error-to-exit policy, and tested startup/shutdown. It does **not** automatically require a scheduler, async I/O, tracing GC, FFI callbacks, plugin loading or multi-instance hosting.

- **R0 — Process Contract:** entry/main, Runtime ABI boundary, startup/shutdown, error and exit policy.
- **R1 — Sequential Runtime:** minimal context, allocator or bounded allocation, deterministic Drop/cleanup and diagnostics.
- **R2 — Managed Runtime (conditional):** Managed<T>, roots, safepoints and reclamation only if Managed<T>/GC is included in the selected subset.
- **R3 — Concurrency Foundation:** Task/Thread, Send/Sync, atomics, scheduler interface, cancellation and shutdown.
- **R4 — Async Execution:** async lowering, Task frames, suspension, Event Loop and I/O; depends on R3 and approved borrow/Pin/Drop/cancellation contracts.
- **R5 — External Integration:** foreign-thread attachment, callbacks/quiescence, Runtime Instance isolation and plugin lifecycle.

R2 can be omitted from the first executable if Managed<T> is excluded. R3/R4 can be deferred if concurrency/async are excluded. The language frontend must reject unsupported constructs rather than exposing syntax whose runtime contract is not implemented. See [Runtime, Concurrency, Async & GC First-Executable Audit](Cyrastra_Runtime_Concurrency_Async_GC_First_Executable_Audit_2026-12-20.md).

### 7.6 Toolchain, artifact and release staging

The first executable path is one target profile with a defined toolchain/SDK/sysroot identity, one object-to-executable linker path, and minimal versioned target/ABI/runtime metadata. Runtime module loading, dynamic modules and hot reload are not prerequisites for a statically linked first executable.

The shared identity chain is:

`Target Configuration → Toolchain Identity → Build Inputs/Fingerprint → Build ID → Artifact ID → ABI/Dependency Metadata → Module Identity/Generation`.

- **P1-03:** one-target object-to-executable pipeline, including symbol/relocation validation and target/ABI/runtime metadata.
- **P1-04:** CLI and manifest after the clean build path; preserve `cyrastra`, `cyrastra.toml`, one primary executable in `build/` and internals under `.cyrastra/`.
- **P1-05:** incremental cache after clean-build correctness; fingerprints must include all semantically relevant compiler, target, toolchain, SDK/sysroot, dependency and configuration inputs.
- **P1-10 (proposed):** reproducible-build and release provenance evidence, distinct from cache correctness.
- **P2:** runtime loader, dynamic modules and hot reload; package/build-script execution trust; signing/trust-root policy before trusted distribution claims; expanded SDK/platform matrix.

Do not claim reproducibility until repeated clean builds satisfy a documented equivalence policy in a controlled environment. A hash or lockfile alone does not establish publisher identity or supply-chain security. See [Toolchain, Linker, Artifacts & Release Pipeline Audit](Cyrastra_Toolchain_Linker_Artifacts_Release_Pipeline_Audit_2026-12-20.md).

### 7.7 Explicit non-claims

- 17/17 recovery drafts means drafting completion only.
- Draft / Proposed does not mean Accepted.
- Accepted architecture does not mean a codebase or implementation exists.
- No compiler/runtime, passing conformance corpus, sanitizer campaign, fuzz campaign, cross-platform build or release pipeline is established by documentation alone.
- LLVM is the selected first backend; its version/toolchain packaging and target support still require decisions/evidence.
- Full multi-language Bridge, untrusted plugin sandbox, signing/trust-root policy and broad platform matrix remain later work.


## 10. Open Source Project Readiness

**Priority:** parallel project-operational workstream; does not replace the language/compiler critical path in §7.3.

The operational readiness of the public repository is tracked separately from compiler implementation. The goal is to establish legal clarity, reproducible contributor onboarding, CI and executable tests, maintainer/security processes, a traceable first release, and verifiable external feedback.

The detailed gate checklist and dated evidence snapshot are maintained in [Cyrastra Open Source Project Readiness](Cyrastra_Open_Source_Project_Readiness.md).

| Gate | Scope | Exit evidence |
|---|---|---|
| OSS-0 | License, repository identity, provenance | Explicit compatible license and verified provenance |
| OSS-1 | Contributor onboarding | Clean-checkout setup, build/test guide, contribution and PR process |
| OSS-2 | First executable vertical slice | Reproducible bounded source-to-executable path with tests |
| OSS-3 | CI and quality controls | Repeatable PR/default-branch checks with retained evidence |
| OSS-4 | Maintainer and security operations | Published and actively used triage, review, and vulnerability process |
| OSS-5 | Release and adoption | Traceable alpha release and verifiable external feedback |

**Current boundary (2026-12-21):** public repository and substantial design documentation exist; an explicit license, implemented compiler/runtime, executable test suite, published releases, and external adoption have not been established by the current audit. Do not treat documentation volume or repository visibility as substitutes for these gates.

License selection is an owner decision and remains open. CI and contributor documentation may begin in parallel with the compiler vertical slice; a public alpha must wait until the bounded path is reproducible and testable.


### 7.8 End-to-end audit checkpoint — 2026-12-21

The current repository-wide cross-document pass is complete. Its evidence, findings, and residual risks are recorded in [Cyrastra End-to-End Project Audit](Cyrastra_End_to_End_Project_Audit_2026-12-21.md).

- Repository snapshot audited: `develop` at baseline commit `269d9fc50b821fdf0276b4bbc5e649d4b282db60`.
- Registry: 106 unique Canonical IDs; source-disposition matrix: 78 Unverified, 8 Partial / Missing, 17 Lost — Owner Declared (originals), 3 Partial — archive text available.
- Recovery drafting: 17/17 planned core new editions exist; 0102–0104 are separately tracked archive-derived drafts. Drafting is not source verification or approval.
- Architecture decision: Smart Passing as a separate internal package bundled with the compiler is Accepted. Its API, pipeline, strategy legality, validation, compatibility, and conformance remain Open.
- Implementation: no compiler/runtime source, executable test suite, or source-to-executable build pipeline is established in the repository.
- Current critical path: approve a deliberately bounded language subset and one target/ABI profile; close only the semantic contracts required by that subset; prepare executable positive/negative fixtures; then implement compile-to-object, minimal runtime, and one-target linking. Continue P0-01B in parallel.

The audit pass is **complete for the available Git repository corpus**. It does not claim exhaustive verification of external backups, all historic chat attachments, original WritingBlocks, or source artifacts not available in the audited context.

## 12. Долгосрочная цель — Cyrastra IDE и экосистема расширений

**Горизонт:** после достижения Stage 2 self-hosting и стабилизации языка, компилятора, Runtime и базового toolchain. Это конечная продуктовая цель, а не задача текущего compiler critical path.

Создать самостоятельную интегрированную среду разработки **Cyrastra IDE**, написанную преимущественно на Cyrastra. Это не VS Code extension и не редактор, ограниченный одним языком, а отдельное приложение с собственной платформой расширений и экосистемой.

### 12.1 Базовые принципы

- **Cyrastra-first:** поддержка Cyrastra, её компилятора, LSP, диагностики, сборки, отладки и профилирования поставляется из коробки.
- **Универсальная IDE:** расширения могут добавлять поддержку других языков и инструментов; базовое приложение не должно быть архитектурно привязано только к Cyrastra.
- **Расширяемость как платформа:** публичный Extension API для команд, панелей, представлений, меню, редакторных возможностей, задач, отладчиков, источников данных и интеграций.
- **Разнообразная экосистема:** языковые серверы и дебаггеры, темы и иконки, форматтеры, линтеры, Git и CI-интеграции, контейнеры и удалённая разработка, базы данных, API-клиенты, AI-инструменты, заметки, Markdown, сниппеты и другие категории расширений.
- **Собственный Marketplace:** поиск, публикация, установка, обновление, версии, зависимости, отзывы/рейтинги и политика доверия/проверки расширений.
- **Независимость реализации расширений:** не требовать, чтобы все расширения были написаны на Cyrastra. Предусмотреть стабильный API и изолированный runtime/протокол для сторонних расширений; конкретные языки, ABI и sandbox-модель выбрать отдельным ADR.
- **Безопасность:** разрешения расширений, изоляция, контроль доступа к файлам/сети/процессам, подпись или проверяемое происхождение пакетов и управляемые обновления должны проектироваться до публичного Marketplace.

### 12.2 Предварительные этапы

1. **IDE Platform Design:** определить архитектуру workbench, extension host, API/versioning, lifecycle, permissions, isolation и compatibility policy.
2. **Cyrastra IDE Core:** создать самостоятельное приложение с редактором, workspace/file explorer, терминалом, командами, настройками, поиском и Git-интеграцией.
3. **Cyrastra Tooling Integration:** встроить LSP, compiler/build tasks, diagnostics, debugger, test explorer и profiler.
4. **Extension Host & SDK:** реализовать API, SDK, manifest, dependency resolution, activation/lifecycle, capability permissions и тестовый harness.
5. **Marketplace:** добавить каталог, публикацию, поиск, установку, обновления, совместимость и security review pipeline.
6. **Ecosystem Expansion:** развивать расширения для языков, форматирования, анализа, тестирования, DevOps, облачных сервисов, AI и пользовательских workflow.

### 12.3 Readiness gates

- Stage 2 self-hosting подтверждён повторяемыми bootstrap-тестами; Cyrastra достаточно зрел для разработки и сопровождения крупного приложения.
- Стабильны Standard Library, GUI/application framework, filesystem/process/network APIs и базовые cross-platform contracts.
- Есть надёжные package/build/release механизмы, ABI/versioning policy и диагностика.
- Extension API имеет версионирование, conformance tests, модель совместимости и security model.
- Marketplace не запускается как доверенный публичный канал до появления процессов проверки, provenance, обновлений и реагирования на уязвимости.

**Статус:** Long-term vision / Not Started. Не включать в ближайшие P0/P1 задачи и не начинать реализацию IDE до выполнения readiness gates. Архитектурные решения для IDE и расширений вести отдельными ADR, когда наступит соответствующий этап.


P1-01 update (2026-12-22): the global-data fixture and harness passed in [CI run #28](https://github.com/Astra753/Cyrastra/actions/runs/50901857786). Verified writable `.data`, read-only `.rdata`, zero-initialized writable `.bss`, five global/function symbols, section-level 8-byte alignment, `IMAGE_REL_AMD64_ADDR64` pointer relocation and code-to-data `IMAGE_REL_AMD64_REL32` relocation. LLVM 23.1.7 archive SHA-256 and provenance verification passed. This remains hand-authored LLVM IR/COFF backend evidence, not Cyrastra frontend or compiler implementation.

## First IR slice reconciliation — 2026-12-22

- Added `Cyrastra_First_IR_Slice_Specification_Reconciliation_2026-12-22.md`, reconciling CYR-DOC-0084/0088/0089/0094/0095/0096 against the proposed first P1-01 slice.
- Review found no direct contradiction in the available drafts, but this is provisional consistency only. All six specifications remain Draft / Proposed and contain unresolved P0 decisions.
- The minimum source-to-object slice is **not yet implementable** without approving the exact source subset, scalar type inventory/mapping, IR function/value/return schema, direct-call representation, effect behavior, and ABI-lowering boundary.
- Dependency order is now explicit: Gate A source subset → Gate B minimal IR/type/call contract → Gate C lowering/ABI contract → Gate D implementation and source-to-object conformance.
- Existing LLVM IR → Windows AMD64 COFF tests remain backend-only evidence. They do not establish Cyrastra frontend, IR verifier, lowering, or end-to-end compiler implementation.

## Gate A source-subset decision proposal — 2026-12-22

- Added `Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md` with 16 owner decisions covering P1-01 boundary, source-unit scope, function category, type policy, direct calls, declaration order, recursion, returns, local declarations, operators, control flow, resolution, linkage and diagnostics.
- Recommended semantic profile: one source file; ordinary non-generic explicitly typed functions; direct statically resolved calls; exact argument/result type agreement; straight-line return of an existing parameter or call result; no locals, operators, branches, runtime entry or external linkage in the first slice.
- The exact scalar type inventory remains explicitly Open. Archive mentions of Int/Int64 are evidence only, not accepted source semantics or ABI mapping.
- Exact source grammar remains blocked: CYR-DOC-0002/0003/0025/0026/0072 are Unverified and 0084 v0.2 is a Draft representation contract, not a grammar or source-semantics authority.
- Gate A exit requires verified/approved grammar productions, owner-approved decisions and a source-level type/ABI mapping. No parser implementation is authorized by this proposal.

### Gate A evidence findings — 2026-12-22

- Added `Cyrastra_Gate_A_Source_Grammar_Type_Evidence_Sheet_2026-12-22.md`.
- Archive §27 is explicitly Draft / Proposed and does not provide complete productions for ordinary function declarations, parameter lists or direct-call expressions. Its snippets are not a complete EBNF.
- Archive §30 is Draft / Proposed. It records candidate numeric types and proposed literal/overflow/conversion rules, but does not close source type identity, alias policy or Windows x64 ABI mapping.
- GA-05 (initial scalar inventory) remains Open. GA-07 (whole-file declaration collection / forward calls) is a new proposal without source evidence and requires owner approval.
- Do not author source fixtures or implement the parser from guessed syntax. Recover/verify source authorities or author and approve a new grammar contract first.

## Gate A owner-decision worksheet — 2026-12-22

- Added `Cyrastra_Gate_A_Source_Subset_Owner_Decision_Worksheet_2026-12-22.md`.
- The worksheet converts the proposed first compile-to-object subset into nine explicit decision areas: grammar, scalar types, literals, name resolution/declaration order, overloads, return/control flow, call effects/evaluation order, linkage, and diagnostics.
- Recommended P1-01 restrictions remain proposals: one source unit; ordinary non-generic explicitly typed functions; parameter/direct-call-result values; one straight-line return; no operators/literals/locals/aggregates/ownership constructs/generics/traits/FFI/process entry. Exact grammar and scalar type set are not selected.
- Historical source records 0002/0003/0025/0026/0072 remain Unverified. Archive overview sections are summaries and cannot be treated as complete normative grammar or type rules.
- Gate A is not complete until the owner decisions, source authority, and fixture oracles are explicit. Do not start a parser using guessed syntax.

### Gate A document authority clarification — 2026-12-22

- Canonical decision register: `Cyrastra_Gate_A_Source_Subset_Owner_Decision_Proposal_2026-12-22.md` (GA-01…GA-16).
- Grammar/type evidence source: `Cyrastra_Gate_A_Source_Grammar_Type_Evidence_Sheet_2026-12-22.md`.
- `Cyrastra_Gate_A_Source_Subset_Owner_Decision_Worksheet_2026-12-22.md` is now explicitly a review checklist mapped to the canonical register, not a second register.
- Gate A remains Open. The seven source grammar productions and scalar type inventory remain unresolved; no parser implementation against guessed syntax.

### Gate A evidence refinement — 2026-12-22

- Reviewed the surviving master archive's §27 Core Grammar Resolution — Phase 1 (GRR-001…010), §30 Type Semantics Resolution — Phase 1 (TSR-001…014), and §36 Core Semantics Integration Audit.
- Updated the Gate A worksheet with an evidence reconciliation. These sections remain Draft / Proposed and do not upgrade the original source records from Unverified.
- The archive supplies a proposed `return` fragment and broad function vocabulary, but no complete function declaration, parameter-list, or direct-call expression grammar. Concrete source fixtures remain blocked.
- `Int = Int64` remains a candidate from §30.2, not an accepted type decision; overflow, conversions, Void/unit, Never and common numeric type remain open/proposed. The first slice should avoid literals and arithmetic pending decisions.
- Do not silently skip semantic pipeline stages based on the bounded subset; explicitly justify any stage omitted from P1-01.

### P1-01 frontend stage applicability — 2026-12-22

- Added `Cyrastra_P1_01_Frontend_Stage_Applicability_Proposal_2026-12-22.md`, mapping the candidate Gate A subset against archive §36.2 and CYR-DOC-0084/0088 v0.2.
- Lexer, parser, name resolution, type checking, minimal control-flow validation, frontend normalization, IR lowering and verification remain required responsibilities.
- Trait/overload resolution may be absent only if the corresponding features are excluded and proven unreachable. Ownership analysis and Smart Passing are conditional on the approved scalar/type and ABI contracts; neither may be silently skipped.
- Stage responsibilities need not correspond to separate trees or passes. No implementation status changed.

### Gate B minimal IR contract proposal — 2026-12-22

- Added `Cyrastra_Gate_B_Minimal_IR_Contract_Proposal_2026-12-22.md`.
- The proposal maps the candidate one-unit/function/parameter/direct-call/return subset to conceptual IR entities: module, function/logical signature, one basic block, typed SSA parameter values, direct callee reference, call operation/result, return terminator, and source provenance.
- It defines minimum verifier obligations and separates structural/type/semantic validation from target ABI validation.
- No opcode names, serialized schema, scalar type inventory, type mapping, effect lattice, or physical ABI layout is approved.
- Gate B remains Open and depends on Gate A approval plus IR-001/002/004/005/006/009/013, TYPE-001/003/005/022 and ABI-001/006/024 closure.
- Existing LLVM IR → COFF fixtures remain backend-only; no Cyrastra IR or source-to-object implementation was added.

### Gate B dependency reconciliation — 2026-12-22

- Added `Cyrastra_Gate_B_CFG_Place_Smart_Passing_Reconciliation_2026-12-22.md`, cross-checking the minimal IR proposal against CYR-DOC-0091 (CFG/dominance), CYR-DOC-0083 (Place/ownership/borrow/Drop), and CYR-DOC-0074 (Smart Passing).
- Key boundary: parameter SSA values are not source Place identities; required semantic facts must be mapped or proven not applicable.
- The one-block candidate is a restricted profile, not a replacement for the general CFG model. Same-block SSA ordering and terminator validity remain required; source divergence, exceptional exits and cleanup are not excluded merely by the IR shape.
- Ownership/Drop omission remains conditional on Gate A's approved type/construct inventory. ABI classification remains required for physical calls; PPP applicability is still Open.
- Gate B and Gate A remain Open. No implementation status is upgraded.


## Gate B closure dependency register — 2026-12-22

Added `docs/Cyrastra_Gate_B_Closure_Decision_Dependency_Register_2026-12-22.md`, a consolidated dependency map for the Open decisions in CYR-DOC-0089 (IR), 0094 (types/layout), 0095 (ABI), 0091 (CFG), 0083 (Place/ownership) and 0074 (Smart Passing). It distinguishes hard prerequisites for the one-block function/parameter/direct-call/return slice from decisions that can be deferred only while their feature families remain excluded. Gate A's exact grammar/type/call semantics remain a hard prerequisite; no second Gate A register was created. Dominance frontiers and block arguments can be deferred, but same-block SSA ordering, terminator validity and divergence/cleanup policy cannot. Place/ownership omission requires proof from the approved type/construct inventory. ABI classification is required before physical call emission; explicit PPP use remains a separate conditional decision. Gate B remains Open and no implementation status changed.


## Gate B structural IR proposal — 2026-12-22

Added `docs/Cyrastra_Gate_B_Minimal_Structural_IR_Contract_Proposal_2026-12-22.md` to narrow IR-001/002/004/005/009. The proposed profile retains one Region per Function, one entry Block, parameter and direct-call-result SSA definitions, a direct-call-only non-terminator inventory, and a normal-return positive profile. Non-returning calls, exceptional exits and cleanup cannot be ignored; Gate A must exclude them or the IR contract must represent them. Verifier outcomes are separated into structural, type, semantic-preservation and target/ABI validity. The proposal does not define opcodes, serialization, source types, effect lattice or physical ABI. It is not implementation evidence.


### Gate A closure readiness review — 2026-12-22

Added `docs/Cyrastra_Gate_A_Closure_Dependency_Evidence_Readiness_Review_2026-12-22.md`. It maps GA-01…GA-16 by owner-decision readiness, grammar/semantic evidence gaps, type/ABI blockers and coupled decision groups. It confirms GA-05 is the principal hard blocker, while source grammar for seven productions remains incomplete. The project can either recover verified historical source records or deliberately approve a new versioned bounded grammar/type contract; archive summaries and proposed fragments must not be presented as normative. No Gate A decision was approved and no implementation status changed.


### P1-01 bounded source contract proposal — 2026-12-22

Added `docs/Cyrastra_P1_01_Bounded_Source_Language_Contract_Proposal_2026-12-22.md`. This is a syntax-neutral Draft / Proposed contract for the first source subset: ordinary explicitly typed functions, parameter references/direct calls, and one straight-line return. It does not invent concrete function/parameter/call spelling and leaves GA-05 type identity and Windows x64 ABI mapping unresolved. It defines two possible source-authority paths: recover historical originals or approve a new bounded contract. No parser implementation is authorized; Gate A remains Open.


### Concrete syntax evidence refinement — 2026-12-22

A targeted review of the surviving master archive §24.2 found the generic function example `function identity<T>(value: T) returns T { return value }`. This is partial Draft / Proposed evidence for function declarations, parenthesized parameters, `name: Type`, `returns Type`, braces and `return value`. It is not a verified non-generic grammar production; removing generic parameters is an owner-reviewed adaptation. No complete direct-call expression example/production was found, so `callee(argument)` remains a candidate only. Visibility defaults, declaration ordering, forward references, separators and statement termination remain open. The evidence sheet and bounded source proposal now record these distinctions; Gate A remains Open.


### Direct-call grammar reconciliation — 2026-12-22

The bounded source contract now includes a direct-call syntax options analysis (§16). The archive has no suitable ordinary call example or complete call production; `callee(args)` is recommended only as a candidate by analogy with parameter-list syntax. The proposal separates callee form, argument grammar/domain, arity/type checking, name resolution, forward references, recursion, evaluation order and call effects. CYR-DOC-0084/0088 provide semantic and lowering constraints, not surface grammar. No owner decision is closed and parser implementation remains unauthorized.


### Declaration collection and name-resolution reconciliation — 2026-12-22

The bounded source contract now records a candidate declaration-collection/name-resolution model (§17). General evidence supports resolving names to stable declaration identities (archive §36.2; CYR-DOC-0084 §8), but does not settle forward references, recursion, duplicate names or parameter scopes. Gate A GA-07 whole-file collection/forward calls remains Open; GA-08 recursion exclusion remains Proposed. If forward calls are allowed and recursion excluded, deterministic call-graph cycle detection is required; declaration collection alone is insufficient. No syntax/semantic decision was accepted and no parser implementation was started.


### Frontend diagnostics contract proposal — 2026-12-22

Created `docs/Cyrastra_P1_01_Frontend_Diagnostics_Contract_Proposal_2026-12-22.md`. It records the diagnostic data model, candidate error categories, source-coordinate alternatives, pass gating, cascade suppression, deterministic ordering, parser recovery boundaries and conformance tests. The standalone CYR-DOC-0008 source was not found in the current `docs/specifications` directory; CYR-DOC-0084 delegates taxonomy/code allocation/rendering to it. GA-16 remains Proposed/Open; no coordinate unit, recovery algorithm or wording was approved. No frontend implementation status changes.


### CYR-DOC-0008 source recovery review — 2026-12-22

Created `docs/Cyrastra_Diagnostics_Spec_Source_Recovery_Review_2026-12-22.md`. The repository's inspected develop tree and available Library search expose only the master archive's registry entry (legacy ID 68421) and scattered diagnostic notes, not the full standalone v0.2 specification. The archive itself warns that summaries do not replace missing original WritingBlock texts. CYR-DOC-0084 remains the available authority for source spans/provenance and recovery invariants; diagnostic code namespace, severity taxonomy, localization/rendering and full error policy remain unverified. If the original cannot be recovered, create a new explicitly versioned authority rather than mislabeling a reconstruction as recovered v0.2. GA-16 remains Open.


### P1-01 Frontend Readiness Matrix — 2026-12-22

Created `docs/Cyrastra_P1_01_Frontend_Readiness_Matrix_2026-12-22.md`. It consolidates stage applicability, current evidence, missing decisions, implementation entry criteria and evidence required to claim readiness across source decoding, Lexer, Parser, declaration collection, name resolution, call graph, type checking, control flow, conditional Place/ownership, Smart Passing/ABI, Typed AST, diagnostics, Cyrastra IR lowering/verifier, LLVM lowering and COFF integration. Conclusion: conforming frontend implementation remains blocked by Gate A and Gate B; provisional scaffolding is possible only when explicitly non-normative. Windows COFF tests remain hand-authored LLVM IR → COFF evidence, not source compiler implementation.

### Gate A owner decision consolidation — 2026-12-22

Created `docs/Cyrastra_Gate_A_Owner_Decision_Consolidation_Packet_2026-12-22.md` as a compact review aid over the canonical GA-01…GA-16 register. It distinguishes project-policy decisions that can be explicitly selected, decisions requiring precise grammar/semantic contracts, and GA-05 as a hard source-type/ABI blocker. It groups coupled decisions and defines the owner decision-recording protocol. No decisions were approved and Gate A remains Open. Conforming frontend implementation remains blocked pending exact grammar, source types/ABI, call/return semantics, diagnostics and Gate B closure.


### GA-05 scalar type and Windows ABI investigation — 2026-12-22

Created `docs/Cyrastra_GA05_Source_Scalar_Type_and_Windows_ABI_Investigation_2026-12-22.md`. The master archive lists Int64 and proposes Int = Int64, but CYR-DOC-0025 remains Unverified and the evidence is not Accepted. Int64 is the strongest minimal candidate for owner review, not an approved source type. The investigation separates source identity, IR type, layout and ABI classification; records Gate B TYPE/ABI dependencies; and distinguishes existing hand-authored LLVM IR → COFF tests from compiler conformance. GA-05 remains Open; no scalar type or mapping was approved.


### GA-05 receiver-specification reconciliation — 2026-12-22

A direct review of CYR-DOC-0094/0095/0074 v0.2 has been added to the GA-05 investigation and evidence sheet. These editions explicitly separate source type meaning, source-to-IR mapping, IR type/layout, target ABI classification and Smart Passing validation. The original v0.1 editions of 0094/0095 are marked Lost — Owner Declared; v0.2 are new editions, not recovered originals. `Int64` remains a candidate only. TYPE-003/005/006, ABI logical-signature/classification/extension/register/stack decisions, and PPP-related SP decisions remain Open. The Windows ABI family and hand-authored LLVM i64 fixtures do not establish source mapping or a compiler ABI classifier. GA-05 remains Open.


### GA-05 bounded Int64 contract proposal — 2026-12-22

Created `docs/Cyrastra_GA05_Bounded_Int64_Source_Type_Contract_Proposal_2026-12-22.md` as a decision-ready proposal, not an approved language rule. It proposes one canonical signed fixed-width `Int64` for P1-01, no aliases, parameter/result-only use, exact type identity and forwarding-only expressions. It explicitly treats no-Drop/no-reference scalar semantics as an owner decision. The proposal maps Gate B TYPE/ABI/Smart Passing dependencies and conformance tests. GA-05 remains Open; no implementation status changes.


### Conditional Gate B Int64 IR type profile — 2026-12-22

Created `docs/Cyrastra_Gate_B_Int64_IR_Type_Profile_Proposal_2026-12-22.md` as a conditional Gate B proposal aligned with the candidate GA-05 source contract. It describes one signed 64-bit logical IR primitive, exact bounded-profile equality, source-to-IR mapping, signature/call/return verifier obligations and required tests. It deliberately leaves Type ID schema, opcode/serialization, layout, LLVM attributes and ABI lowering Open. This is not Gate B approval or implementation; Gate A and Gate B remain Open.


### Windows x64 Int64 ABI profile proposal — 2026-12-22

Created `docs/Cyrastra_Gate_B_Windows_x64_Int64_ABI_Profile_Proposal_2026-12-22.md`. It narrows the accepted Windows x86-64 / Microsoft x64 target family to a candidate versioned P1-01 profile for fixed-prototype signed-Int64 functions. It records positional integer registers, stack arguments, shadow space, alignment, RAX return and relevant GPR preservation. It also compares three Smart Passing integration options and recommends considering a uniform identity-plan boundary only if plain-scalar/by-value semantics and proof of non-applicability are approved. No ABI/SP decisions are closed; Gate A and Gate B remain Open.


### Minimal Smart Passing contract for bounded Int64 — 2026-12-22

Created `Cyrastra_Gate_B_Smart_Passing_Minimal_Int64_Contract_Proposal_2026-12-22.md`. It defines a conditional `DirectValueIdentity` candidate for the bounded direct-call argument boundary, with explicit plain-by-value/no-Drop/no-reference preconditions, authoritative evidence requirements, a minimal in-memory PPP conceptual record, compiler-owned validation, fail-closed handling for unknown/stale evidence, and invalidation dependencies. ABI register/stack placement remains owned by the independent ABI classifier. The proposal does not authorize an ABI-only fallback and leaves result/return scope open under SP-031. No package API, PPP schema, validator or compiler implementation exists yet; Gate A/B and relevant SP/ABI decisions remain Open.


### Сквозной аудит Int64 Source → IR → Windows ABI → Smart Passing — 2026-12-22

Создан `Cyrastra_P1_01_Int64_Source_IR_ABI_Smart_Passing_Cross_Contract_Audit_2026-12-22.md`. Между четырьмя bounded proposals прямых противоречий в разделении ответственности не найдено: source type identity, logical IR type/signature, physical ABI classification и Smart Passing proposal остаются отдельными уровнями; compiler-owned validator утверждает PPP, а ABI classifier независимо определяет физическую передачу.

Найдены семь пунктов, которые нельзя считать закрытыми: (F-01) формальное by-value и address-identity semantics в GA-05; (F-02) доказательство сохранения signed Int64 value при mapping в LLVM `i64`; (F-03) compiler-owned Place/ownership/Drop non-applicability proof; (F-04) владелец call-result/return boundary при argument-only PPP и открытом SP-031; (F-05) обязательность PPP против ABI-only пути; (F-06) call effects/divergence/exception/cleanup для one-block slice; (F-07) versioned ABI profile и независимые toolchain/layout/cache fingerprints.

Добавлен dependency-ordered minimum owner-decision set и последовательность реализации после утверждения. Gate A/Gate B остаются Open; все четыре контракта Draft / Proposed. Это аудит согласованности, а не утверждение семантики или implementation readiness.


### P1-01 Frontend-to-IR implementation boundary — 2026-12-22

Created `Cyrastra_P1_01_Frontend_to_IR_Implementation_Contract_Proposal_2026-12-22.md`. The proposal recommends a Typed AST-backed, read-only Validated Lowering Unit (VLU) view for the first bounded function slice instead of prematurely requiring a separate materialized/serialized Frontend IR. It defines frontend phase outputs, required VLU identities/provenance/types/effects/Place-ownership evidence, source-to-logical-IR type mapping, candidate parameter/call/return lowering, rejection conditions, verification layers and future conformance tests.

This narrows TAST-010/TAST-017 and LOWER-001 for owner review only; they remain Open. Gate A grammar/types/by-value/call-effect decisions and Gate B logical type/signature/IR verifier decisions are still prerequisites. No parser, VLU, Typed AST, IR producer/verifier, ABI classifier or backend implementation is claimed.


### P1-01 Pre-Gate engineering scaffolding readiness audit — 2026-12-22

Создан `Cyrastra_P1_01_PreGate_Engineering_Scaffolding_Readiness_Audit_2026-12-22.md`. Повторная проверка root repository подтвердила отсутствие `src/`, `include/`, root build manifest, compiler executable и frontend/unit test harness. В `tests/` присутствует только hand-authored LLVM IR → Windows AMD64 COFF suite; Docs CI проверяет локальные Markdown-ссылки.

Работы разделены на три класса:
- безопасное инженерное основание после E0 (выбор host implementation language, build generator, LLVM integration mode, test framework): build/test skeleton и CI;
- только provisional prototypes: raw immutable source-byte buffer, opaque in-process source/session identities, provisional diagnostic transport, fixture metadata, lexer/parser experiments, synthetic IR/VLU;
- заблокированная conforming implementation: production decoder/SourceSpan, lexer/parser, resolver/type checker, effects/ownership, trusted VLU, IR builder/verifier, ABI classifier/Smart Passing и source-to-COFF.

Добавлены этапы E0–E4 и DoD для E1. Следующий инженерный prerequisite — выбрать host language и build generator; это не Gate A/B решение. Gate A/B остаются Open, implementation status не повышен.


### E0 — Stage 0 implementation language and build stack proposal — 2026-12-22

Создан `ADR_Stage_0_Implementation_Language_and_Build_System_Proposal_2026-12-22.md`. Рекомендация для owner review: **C++20 + CMake + LLVM C++ API (через изолированный backend adapter) + CTest/GoogleTest**. В документе сопоставлены C++20, Rust и C; разделены host language, host platform и уже принятый emitted target Windows x86-64 COFF; предложены граница LLVM integration, layout `build/` / `.cyrastra/`, dependency policy и E0 approval checklist.

Это только рекомендация, не принятое решение. CYR-DOC-0105 SH-001 (Stage 0 language), SH-004 (LLVM integration) и соответствующий SH-005 host matrix остаются Open. До owner approval root CMake/source tree не создаются. C++17/CMake/nlohmann_json эксперимент из отдельной ветки другого проекта не считается решением Cyrastra.


### E0 decision approved — Stage 0 stack — 2026-12-22

Владелец утвердил C++20 + CMake + LLVM C++ API за изолированным backend adapter + CTest/GoogleTest. Первый проверяемый host CI baseline — Windows x86-64; полный host support matrix остаётся Open. SH-001 и SH-004 приняты; SH-005 частично принят только для начального CI baseline. SH-011 bootstrap trust root остаётся Open. E1 Build/Test Skeleton разрешён. Gate A/Gate B не затронуты.


## Stage 0 / E1 implementation update — 2026-12-22

The owner-approved C++20/CMake/LLVM C++ API/CTest/GoogleTest host stack has entered E1. The repository now contains a minimal CMake project, a support library, a CLI skeleton with `--help` and `--version`, two initial GoogleTest cases, and an LLVM C++ API module construction/verifier smoke test. The primary executable is configured for `build/`; CMake intermediates remain under `.cyrastra/dev-build/`. Source compilation is explicitly not implemented. Initial CI runs verify the official LLVM 23.1.7 archive and provenance but exposed CMake package dependency/target-name integration issues; the latest patch adds a zstd imported-target compatibility bridge. E1 remains **in progress** until CI passes build, LLVM link, CTest and driver smoke steps. No P1-01 source-to-object implementation is claimed.

## E1/E2 implementation checkpoint — 2026-12-22

### E1 — Stage 0 bootstrap skeleton

Windows CI #10 passed: C++20 compiler driver built, LLVM 23.1.7 C++ API smoke target linked, CTest reported 3/3 passing, and `cyrastra --version` / `--help` smoke checks passed. Evidence: https://github.com/Astra753/Cyrastra/actions/runs/51004744579. This validates the host build skeleton and LLVM integration only; the driver explicitly reports that source compilation is not implemented.

### E2 — initial compiler core infrastructure (implementation in progress)

Implemented on `develop`:
- `SourceId` and half-open byte-based `SourceSpan`.
- Immutable `SourceFile` with bounded slicing and zero-based line index lookup by byte offset.
- `SourceManager` with stable nonzero IDs and stable heap-owned file addresses.
- Structured `Diagnostic` / `DiagnosticEngine` with severity, code, message, optional primary span, report-order preservation and error counting.
- Per-compilation `CompilationSession` owning source and diagnostic state.
- Unit tests for these invariants.

The byte offset is an internal source-storage coordinate only. User-facing line/column encoding, Unicode display width, diagnostic catalogue/text, ordering/precedence across compiler phases, parser recovery, and arena/AST identity policy remain open. No normative language semantics or grammar are introduced by this infrastructure. E2 passed Windows CI #27 on `3d98f7e05f0ad301db0f250371a14bf2c32661bd`: build succeeded, CTest reported 13/13 passing, and the driver smoke check passed. Evidence: https://github.com/Astra753/Cyrastra/actions/runs/51005780981. This verifies only the implemented infrastructure and does not imply source-to-object compilation.

### E2 continuation — arena and identity primitives

Added to `develop`:
- A monotonic `support::Arena` backed by the standard PMR resource. The initial contract permits only trivially destructible objects; reset invalidates all allocations. This avoids silently omitting destructor calls for non-trivial objects.
- Generic `StrongId<Tag>` with distinct `NameId` and `SymbolId` domains.
- `NameTable` interns exact byte sequences and returns stable IDs/views. It intentionally performs no case folding, Unicode normalization, identifier validation, or namespace lookup.
- Tests cover aligned allocations, reset/reuse, exact spelling, UTF-8 byte preservation, stable views after container growth, and ID-domain separation.

This is still infrastructure only. No AST node model, parser token model, symbol resolution policy, or language-level identifier semantics have been approved or implemented. New E2 tests are pending Windows CI.

### AST context registry follow-up

Following successful CI #46 (27/27 tests), `AstContext` now maintains a context-local registry of allocated node headers. It provides checked lookup by `AstNodeId`, ownership checks, node count and registry reset. Tests cover invalid/unknown IDs, cross-context isolation and reset. This does not yet constitute an AST tree model: node kinds, child relationships, typed node hierarchy, visitors and grammar-dependent structure remain deliberately undefined pending language-contract approval. New tests await CI.

### AST identity correction and child-edge substrate

Stage 0 CI #48 passed for the preceding registry implementation. A code review then found a real collision case: local node ID 1 from one context could be mistaken for local node ID 1 from another context. `AstNodeId` is now context-qualified (process-unique context identity + local sequence), and lookup checks both components. The context identity allocator is atomic; IDs remain unique across simultaneous contexts and across reset epochs. Reset obtains a fresh context identity before restarting the local sequence, so stale IDs cannot be reused.

An ordered child-edge store has also been added to `AstContext`, with checked same-context insertion and read-only span access. It intentionally does not yet impose single-parent, acyclic-tree, duplicate-edge, arity, or semantic-label rules. Those constraints remain pending the AST structural contract. Tests cover identity collisions, reset invalidation, edge ordering, foreign IDs, edge clearing and malformed node headers. A follow-up review corrected reset to obtain a fresh context identity (rather than reusing the old context identity with local IDs restarting at one). Registry vector growth also rolls back if allocation fails. The new code awaits CI verification.

### AST structural verifier

Added a generic `AstContext::verify_structure()` pass with structured result codes for malformed node headers, invalid child references and child cycles. It uses iterative depth-first traversal, avoiding recursive stack growth. Shared children are accepted for now; single-parent tree shape, edge labels, node-kind arity, span containment and reachability are not imposed because the language-specific AST contract is still pending. Unit tests cover empty and acyclic graphs, direct/indirect cycles and shared children. The verifier is infrastructure only, not a parser or typed AST implementation.

### AST deterministic traversal

Added a generic iterative pre-order traversal API to `AstContext`. It follows child insertion order, visits shared reachable nodes once, and reports invalid roots, malformed headers, invalid child references and cycles. The callback receives a const node header; callback exceptions propagate. This remains a generic graph traversal substrate, not a language-specific AST visitor hierarchy. New tests cover order, shared-child handling, invalid root and cycles; CI is pending.


### AST preorder traversal

Added iterative depth-first preorder traversal to `AstContext`. Child insertion order is preserved; shared DAG nodes are visited once; cycles, invalid roots and invalid child references produce explicit traversal errors. The traversal uses an explicit stack rather than recursive calls and exposes a visited-node count. Callback exceptions propagate. This is generic infrastructure only; no node-kind visitor dispatch or grammar-specific AST hierarchy has been introduced. Tests cover order, shared children, invalid root and cycles; CI is pending.

### AST infrastructure consolidation — CI correction

Stage 0 CI #60 failed during compilation; it did not verify the preorder traversal changes. Source review found duplicated traversal declarations/definitions and malformed duplicated test includes. The AST context header and tests have since been consolidated. There is now one traversal result/error contract and one iterative preorder implementation, with const visitor input, stable child order, shared-node de-duplication, cycle/reference errors and exception propagation. The verifier checks all registered components, including disconnected nodes. Reset prepares fresh registries and a new context identity before releasing old arena storage. Tests have been rewritten cleanly and expanded for visitor exceptions. The corrected code awaits a new Stage 0 CI run on the exact head; do not mark it verified until that run passes.

### AST traversal mutation boundary

Preorder traversal now establishes an RAII active-traversal guard. Public context mutation is rejected while a callback is active: child insertion returns false; node creation and reset throw `std::logic_error`. Header access through context creation/lookup is const, so ordinary clients cannot mutate node identity/provenance fields. Nested read-only traversals are supported; callback exceptions unwind the guard. This is a reentrancy boundary, not thread synchronization: `AstContext` is explicitly single-thread-confined and concurrent access requires external synchronization. A dedicated regression test covers mutation attempts inside callbacks. CI must run against the exact final commit before this change is considered verified.

### AST allocation safety and deep-graph validation

Node registration now prepares registry and child-slot capacity before allocating the Arena header. If either allocation phase throws, registry vectors roll back and the node is not published; the ID counter advances only after successful registration. A 4,096-node linear graph test covers iterative traversal and whole-context verification. A duplicate visitor-exception test was removed while retaining guard cleanup coverage. These changes are not verified by the earlier successful CI #65 and require a new Stage 0 run.

### Arena lifetime and allocation contract

Arena accepts only trivially destructible object types; it does not run individual destructors. All pointers become invalid after reset or Arena destruction. Raw allocation now rejects zero/non-power-of-two alignment. Tests cover invalid alignment and continued usability after an object constructor throws. A failed constructor may consume monotonic storage until reset, but the resource remains usable. This is a deliberate compilation-lifetime storage policy, not a general-purpose object container.

### AST / Source ownership boundary audit

Added `docs/Cyrastra_AST_Source_Ownership_Boundary_Audit_2026-12-22.md`. Current boundaries are documented: SourceManager owns immutable SourceFile objects; SourceSpan is a SourceId plus half-open byte offsets; AstNodeHeader stores only AstNodeId and SourceSpan; Arena is monotonic and accepts only trivially destructible objects. The audit flags that AstContext cannot independently validate source membership/range, borrowed SourceFile string_views must not escape into long-lived frontend records, and non-trivial grammar-dependent node types need a destructor-aware strategy or side storage. It recommends keeping AstContext decoupled from SourceManager and deferring session ownership/API integration until lifetime boundaries are chosen. No parser or language grammar is added.

### Frontend context composition proposal

Added `docs/Cyrastra_Frontend_Context_Composition_Proposal_2026-12-22.md`. It proposes a grammar-independent composition boundary for future frontend work: CompilationSession owns source/diagnostic state; a future FrontendInvocation may own AstContext and NameTable. The lifetime choice is deliberately open (session-owned vs invocation-owned AST, multiple invocations, NameTable scope, source snapshot/result lifetime). It defines dependency direction and safety invariants without introducing token kinds, grammar, AST node kinds or diagnostic wording. Gate A/B remain open and parser implementation is not authorized by this proposal.

### FrontendInvocation ownership implementation — 2026-12-22

The owner approved a session-owned, invocation-scoped frontend composition model. `CompilationSession` owns zero or more `FrontendInvocation` instances; each invocation owns its own `AstContext` and `NameTable`, while borrowing the session's immutable `SourceManager`. The session therefore bounds invocation lifetime. `FrontendInvocation::create_node_header` validates that a SourceId belongs to the session and that the half-open byte span lies within the corresponding source file before registering an AST header. The invocation exposes AST inspection as const and routes child-edge mutation through `append_child`, so the frontend API does not expose a mutable `AstContext` that could bypass source validation. Multiple invocations are supported and their AST contexts are identity-isolated. `NameId` now carries a table identity plus a local index, and `NameTable::spelling` rejects foreign-table IDs; `NameTable` is non-copyable/non-movable to prevent duplicated identity domains. Added implementation/header, session ownership and indexed accessors, CMake registration, and unit tests for independent invocations, source membership/range rejection, and indexed access. The exact final commit still requires Stage 0 CI; this infrastructure does not implement a lexer, parser, typed AST, grammar, or source-to-IR compilation. Gate A and Gate B remain Open.


### Source identity and frontend-session integration — 2026-12-22

Stage 0 CI #92 passed on commit `1140c260`: MSVC x64 / C++20 configuration, compiler and unit-test build, LLVM C++ link smoke, CTest, and compiler-driver smoke test all completed successfully. That run verifies the preceding FrontendInvocation and NameId changes only; it predates the SourceId identity correction below.

A follow-up integration audit found that `SourceId` was only a manager-local integer. Two independent `SourceManager` instances could both issue local ID 1, and a span created by one session could accidentally resolve against the other session's source file. This violated the documented session provenance boundary.

Corrected `SourceId` to carry a process-unique SourceManager identity plus a manager-local index. `SourceManager::get` now rejects foreign-manager IDs even when their local indices match. SourceManager is non-copyable and non-movable so its identity domain cannot be duplicated. Added regression coverage for cross-manager rejection and cross-session FrontendInvocation span validation.

Added `frontend_session_integration_test.cpp` to cover multiple frontend invocations sharing session-owned sources and diagnostics, cross-session isolation, stable invocation addresses across owner-vector growth, and diagnostic clearing without invalidating source or AST state. Updated the frontend composition proposal to record the resolved SourceId provenance contract.

**Current verification:** all SourceId changes, added tests and documentation are on `develop`; a fresh Stage 0 CI run is required. Do not mark this slice Tested until that exact head passes. Gate A and Gate B remain Open. No Lexer, Parser, grammar, typed AST or source-to-IR pipeline is implemented.


### Frontend ownership verification — 2026-12-22

Stage 0 CI #102 passed on the source-identity/integration-test commit. The workflow completed LLVM dependency setup, CMake configuration, compiler and unit-test build, CTest, and compiler-driver smoke test. This verifies the infrastructure slice, not source-language compilation.

The AST/source ownership audit was updated to reflect the implemented state:
- `CompilationSession` owns session-level SourceManager/DiagnosticEngine and multiple stable FrontendInvocation objects.
- Each FrontendInvocation owns its AstContext and NameTable.
- SourceId is qualified by SourceManager identity; cross-session IDs are rejected.
- `FrontendInvocation::create_node_header` validates source membership and byte-range containment.
- Integration tests verify multiple source files/invocations, cross-session isolation, diagnostic sharing/clearing, and invocation address stability.

Remaining engineering design work before grammar-dependent AST nodes:
- choose storage/destruction strategy for non-trivial AST payloads without weakening the current Arena contract implicitly;
- define source encoding, byte-coordinate, BOM and newline policy before exposing stable source coordinates;
- define frontend result/reset and diagnostic provenance behavior for later pipeline phases.

Gate A and Gate B remain open. No Lexer or Parser implementation is authorized by this infrastructure verification.


### Diagnostic provenance hardening — 2026-12-22

A follow-up integration audit found that the generic DiagnosticEngine accepted SourceSpan values without session provenance validation, and CompilationSession exposed its mutable engine. Closed this gap on `develop`: CompilationSession now exposes a const diagnostic view, validates source membership and byte-range containment in its span-bearing `report_diagnostic` overload, provides a location-free overload and `clear_diagnostics`, and rejects foreign/out-of-range spans without recording them. Added integration regression tests for both rejection cases. The standalone DiagnosticEngine remains source-manager-agnostic by design; it is not the validated session reporting interface.

This change is pending Stage 0 CI on the latest code head. Gate A/B remain open; no grammar or source-to-IR implementation is introduced.


### Gate A owner decision sheet — 2026-12-22

Created [P1-01 Gate A Owner Decision Sheet](Cyrastra_P1_01_Gate_A_Owner_Decision_Sheet_2026-12-22.md) as a consolidated, non-binding review aid for AUTH-01, GA-01…GA-16, lexical policy and cross-cutting Gate B dependencies. It exposes alternatives, engineering recommendations and downstream consequences without selecting rules on the owner's behalf. The canonical Gate A register remains the only place to record decisions.

**Next checkpoint:** obtain an explicit owner choice for AUTH-01 (historical recovery vs new bounded authority vs defer), then record each GA decision in the canonical register. GA-05 must remain blocking until source types and source-to-IR/ABI mapping are decided. After Gate A choices, close the dependent Gate B contracts (especially value/address identity, call effects, SP-031 result transfer, CFG/verifier and ABI). Do not begin Lexer/Parser or source fixtures before normative approval. This documentation work does not change implementation progress (1/10, 10%).


### Gate B result/return transfer closure — 2026-12-22

Added [Gate B Result and Return Transfer Closure Audit](Cyrastra_Gate_B_Result_Return_Transfer_Closure_Audit_2026-12-22.md). It distinguishes logical source/IR result semantics from physical ABI result transport and the optional Smart Passing result boundary. SP-031 remains open with three explicit owner alternatives: argument-only PPP (ABI lowering owns result extraction/placement), result-inclusive PPP, or a formally constrained ABI-only path. The audit supplies responsibility boundaries, required invariants and post-approval conformance families; it does not select an option.

**Next checkpoint:** record SP-031 in the canonical Gate B register, then reconcile the selected option with minimal IR, ABI lowering and verifier contracts. GA-05 source type/value semantics remains a hard prerequisite. No implementation authorization or compiler progress change follows from this audit; progress remains 1/10 (10%).


### Place / ownership non-applicability proof — 2026-12-22

Added [Gate B Place / Ownership Non-Applicability Proof Audit](Cyrastra_Gate_B_Place_Ownership_NonApplicability_Proof_Audit_2026-12-22.md). The audit formalizes the missing evidence between an SSA parameter value and the source-level Place/ownership model. It requires exact type/operation/profile scoping, approved binding and by-value semantics, an explicit excluded-feature inventory, compiler-owned evidence and fail-closed invalidation. It also distinguishes a profile-level proof from actual Place/ownership analysis facts.

**Next checkpoint:** close GA-05 and the source authority path before deciding whether P1-01 can use a narrow profile-level non-applicability proof or needs a minimum Place/ownership model. Then reconcile the approved profile with CYR-DOC-0083/CYR-DOC-0088 and decide PPP-required vs explicitly validated ABI-only vs deferred calls. SP-031 remains a separate result/return decision. No implementation is authorized; progress remains 1/10 (10%).


### Compiler-owned evidence pipeline — 2026-12-22

Added [Gate B Compiler-Owned Evidence Pipeline Audit](Cyrastra_Gate_B_Compiler_Owned_Evidence_Pipeline_Audit_2026-12-22.md). It maps the producer/consumer trust boundaries from approved source profile through frontend analyses, VLU, logical IR verification, PPP validation and ABI lowering. It also defines a snapshot-bound evidence lifecycle, explicit Unknown/Stale/Rejected/InternalFailure states, dependency invalidation requirements and negative conformance families.

**Next checkpoint:** after AUTH-01 and GA-05 close, choose the authoritative Place/ownership proof producer(s), define evidence identities/statuses/dependencies and the VLU/pass-manager invalidation protocol. Then reconcile the IR evidence-preservation contract and verifier handoffs. Do not implement an evidence API against unapproved source semantics. SP-031 and PPP-vs-ABI-only remain separate owner decisions. Progress remains 1/10 (10%).


### Evidence lifecycle and invalidation contract — 2026-12-22

Added [Gate B Evidence Lifecycle and Invalidation Contract Proposal](Cyrastra_Gate_B_Evidence_Lifecycle_and_Invalidation_Contract_Proposal_2026-12-22.md). It proposes a concrete review model for typed evidence handles, explicit positive/negative/unknown/stale outcomes, named producer authority, immutable compilation snapshots, dependency closure, VLU acceptance, IR evidence preservation and pass invalidation. It also distinguishes default invalidation from independently verified preservation certificates.

**Next checkpoint:** reconcile this candidate model with the applicable authority in CYR-DOC-0083/0084/0088/0092, then obtain owner choices for producer authority, evidence identity/status schema, VLU lifetime, mutation declarations and preservation verifier. No API or pass-manager behavior should be implemented before those decisions and GA-05 close. PPP-vs-ABI-only and SP-031 remain separate decisions. Progress remains 1/10 (10%).


### Evidence pipeline authority reconciliation — 2026-12-22

Added [Gate B Evidence Pipeline Authority Reconciliation Audit](Cyrastra_Gate_B_Evidence_Pipeline_Authority_Reconciliation_Audit_2026-12-22.md). The audit reconciles the candidate evidence lifecycle with CYR-DOC-0083/0085/0086/0088/0092 and separates semantic authority, frontend fact lifecycle, session/snapshot identity, frontend-to-IR handoff and post-IR analysis invalidation. It also confirms that CYR-DOC-0085/0086/0092 v0.2 are new Draft / Proposed editions after owner-declared loss of their v0.1 originals, not recovered originals.

**Next checkpoint:** revise the evidence lifecycle proposal so its handles reference CYR-DOC-0086 snapshot identity, frontend facts remain under CYR-DOC-0085 and semantic owners, VLU handoff follows CYR-DOC-0088, and post-IR analysis preservation/invalidation follows CYR-DOC-0092 OPT-010/013. Keep the PlaceNonApplicability producer open pending GA-05 and CYR-DOC-0083 authority. No implementation is authorized; progress remains 1/10 (10%).


### P1-01 VLU contract closure review — 2026-12-22

Added [P1-01 VLU Contract Closure Review](Cyrastra_P1_01_VLU_Contract_Closure_Review_2026-12-22.md). The review separates frontend artifacts, semantic facts, VLU acceptance verdict and read-only lowering capability. It identifies missing closure around module context, canonical snapshot identity, transitive dependency closure, lifetime, atomic acceptance, target independence and semantic-evidence preservation.

**Next checkpoint:** reconcile VLU-OD-01…11 with CYR-DOC-0084/0085/0086/0088/0092 and obtain owner decisions or explicit deferrals. Close source/type/Place prerequisites (AUTH-01 and GA-05) and Gate A call/effect assumptions before specifying a VLU API. No implementation is authorized; progress remains 1/10 (10%).


### P1-01 frontend semantic fact producer matrix — 2026-12-22

Added [Frontend Semantic Fact Producer Matrix](Cyrastra_P1_01_Frontend_Semantic_Fact_Producer_Matrix_2026-12-22.md). The audit covers snapshot, syntax/recovery, binding, types, selected operations, call graph, CFG/effects, Place, initialization/Move, borrow/reborrow, Drop, provenance, source-to-IR mapping and lowering preservation. It distinguishes semantic authority, producer, representation owner, lifecycle coordinator, validator and consumer.

**Finding:** the authority map is present, but concrete producer contracts remain incomplete. Each fact still needs producer identity/version, subject/scope, snapshot/revision, prerequisites, query/representation interface, invalidation and explicit error/unknown states. CYR-DOC-0085 §9 states these requirements but does not prove producer implementations exist.

**Next checkpoint:** close the P0 producer families by source authority and decision ID, starting with AUTH-01 and GA-05, then binding/type/call/CFG/effect and Place/ownership facts. Only after these are owner-approved should concrete C++ pass descriptors, fact types and VLU APIs be designed. No implementation is authorized; progress remains 1/10 (10%).


### P1-01 semantic fact minimum set and exclusion proofs — 2026-12-22

Added [Semantic Fact Minimum Set and Exclusion Proof Audit](Cyrastra_P1_01_Semantic_Fact_Minimum_Set_and_Exclusion_Proof_Audit_2026-12-22.md). The audit confirms that snapshot, binding, source types, callee identity, call graph, CFG/effects, provenance, source-to-IR mapping and lowering preservation remain mandatory. Place/ownership/borrow/Drop may be omitted only with an owner-approved, typed, profile-scoped proof; syntax exclusions alone are insufficient. One return statement does not prove that a callee returns normally.

**Next checkpoint:** close the source type/value/address-identity rule (GA-05), then define exact producer/proof contracts for call effects, CFG and Place/ownership. Do not design a PlaceNonApplicability shortcut, VLU API or pass implementation until those owner decisions and proof scopes are explicit. Progress remains 1/10 (10%).


### P1-01 frontend fact dependency graph and stage barriers — 2026-12-22

Added [Frontend Fact Dependency Graph and Stage Barriers Proposal](Cyrastra_P1_01_Frontend_Fact_Dependency_Graph_and_Stage_Barriers_Proposal_2026-12-22.md). The candidate B0–B7 chain runs from snapshot binding through syntax/declaration, binding, typed facts, flow/call context, ownership applicability, lowering evidence and atomic VLU acceptance. It identifies potential cycles in type/trait resolution, CFG/ownership, call/effect summaries and incremental invalidation.

**Next checkpoint:** close the source and semantic decisions that determine whether those cycles exist and what proofs are required: AUTH-01, GA-05, GA-06/07/08/09/13 and Place/ownership scope. Do not invent a total pass order or concrete pass APIs while those authorities remain open. Progress remains 1/10 (10%).


### P1-01 semantic producer closure package — 2026-12-22

Added [Semantic Producer Closure Package](Cyrastra_P1_01_Semantic_Producer_Closure_Package_2026-12-22.md). It sequences owner closure from AUTH-01 and GA-05 through declaration/binding, CFG/call/effect/cleanup, Place/ownership applicability, artifact/snapshot/provenance, producer/VLU contracts, IR/ABI/PPP reconciliation and conformance. It defines a minimum producer contract template and requires explicit typed evidence for any non-applicability claim.

**Next checkpoint:** close AUTH-01 and GA-05 in the canonical Gate A register. GA-05 must settle source Type identity and value/address semantics before typing, Place applicability or source-to-IR mapping can be specified. Then close the call/CFG/effect and ownership bundles. No generic producer API or implementation is authorized ahead of those decisions. Progress remains 1/10 (10%).


### GA-05 source type identity and value semantics closure — 2026-12-22

Added [GA-05 Source Type Identity and Value Semantics Closure Audit](Cyrastra_GA05_Source_Type_Identity_and_Value_Semantics_Closure_Audit_2026-12-22.md). The audit separates source Type identity/domain, representation, alias policy, legal positions, parameter/result transfer, address observability and ownership/Drop from downstream IR/ABI/PPP choices. It confirms that archive summaries, Microsoft ABI evidence and LLVM `i64` cannot independently approve a Cyrastra source type.

**Next checkpoint:** record AUTH-01 and GA-05 owner dispositions in the canonical Gate A register. If a new bounded authority is selected, explicitly approve the source type and value/address semantics before opening type-checker, Place-proof or source-to-IR API design. Keep SP-031 and ABI classification as separate Gate B decisions. Progress remains 1/10 (10%).


### GA-05 decision simulation — 2026-12-22

Added [GA-05 Decision Simulation](Cyrastra_GA05_Decision_Simulation_2026-12-22.md), comparing: (A) narrow immutable by-value Int64 plus typed non-applicability proof; (B) Int64 with actual Place/ownership facts; and (C) defer Int64 and re-scope P1-01. The comparison covers Gate A/Gate B dependencies, relative engineering cost, risks and stop conditions.

**Engineering recommendation (not an owner decision):** Option A, only if the owner approves all exclusions and a compiler-checkable proof. If addressability, borrowing, observable aliases or cleanup-bearing values are required in P1-01, Option B is the honest path. If no new source authority is approved and CYR-DOC-0025 remains unavailable, Option C requires an explicit milestone re-scope. AUTH-01 and GA-05 remain open; no implementation is authorized. Progress remains 1/10 (10%).


### Owner decision: ICP-1 / Option A for the first working compiler — 2026-12-22

The owner selected the narrow immutable by-value Int64 Option A for the **first working compiler only**, under the temporary profile label **ICP-1**. This is a staged implementation profile, not a permanent language ceiling. The broader Cyrastra feature vision remains in the roadmap: richer type families/aliases/conversions, generics, traits/interfaces, aggregates and user-defined types, references/pointers/addressable storage, ownership/borrowing/lifetimes, initialization/move/copy/Drop/cleanup, richer control flow/error handling, async/concurrency and I/O/event-loop capabilities. These capabilities are not all claimed as normatively closed; each requires source authority, contract reconciliation, semantic facts and conformance coverage before implementation.

**Immediate sequence:** (1) resolve AUTH-01; (2) close ICP-1 grammar/lexical and exact GA-05 type/value/transfer contract; (3) define the compiler-checkable profile-scoped Place/ownership non-applicability proof; (4) close calls/effects/termination, logical IR mapping, ABI and SP-031; (5) only then authorize conforming implementation. Preserve extensibility for later Place/ownership/borrow/Drop/effect facts. Option B is deferred, not discarded; Option C is not selected. Gate A/B remain open and implementation progress remains 1/10 (10%). See [Initial Compiler Profile A Decision](Cyrastra_Initial_Compiler_Profile_A_Decision_2026-12-22.md).


---

## 7.3.4 Owner-selected initial compiler profile — ICP-1 (2026-12-22)

**This section supersedes earlier §7.3.1 wording that described GA-05 / Int64 as wholly unselected.** The owner has since selected Option A as the temporary initial compiler profile. The canonical owner decision is [Initial Compiler Profile A Decision](Cyrastra_Initial_Compiler_Profile_A_Decision_2026-12-22.md); the canonical Gate A register records the disposition in §24.

### Accepted direction

- **ICP-1 / Option A is Accepted** for the first working compiler only.
- The intended initial profile is one canonical signed 64-bit source type, immutable logical by-value parameters/results, with no observable source storage/address identity, borrowing/references, ownership-bearing payload, Drop or hidden cleanup.
- These are profile-level scope boundaries, not a complete normative source type or grammar contract.
- The full Cyrastra language vision is preserved. Richer types, aliases/conversions, generics, traits, aggregates, references/pointers, ownership/borrowing/lifetimes, initialization/move/copy/Drop, richer control flow/error handling, async/concurrency and I/O/event-loop capabilities remain later-profile requirements.
- Option B is deferred for later profiles if their semantics require Place/ownership facts. Option C is not selected for the current P1-01 objective.

### What remains Open

ICP-1 selection does **not** close AUTH-01, the detailed GA-05 contract, Gate A or Gate B. In particular:
1. AUTH-01: recover and verify historical source authorities, or obtain explicit owner approval for a new versioned bounded authority. The historical records remain Unverified; Path B is not inferred automatically.
2. Concrete ICP-1 grammar and lexical contract: exact function, parameter, type annotation, block, call and return productions; token rules; encoding and coordinate policy; diagnostics and recovery.
3. Detailed source type contract: Type identity, exact value domain, signedness/width, alias policy, legal positions, and parameter/result transfer semantics.
4. A complete ICP-1 exclusion inventory and a compiler-checkable, typed, profile- and snapshot-scoped Place/ownership/borrow/Drop/cleanup non-applicability proof. If proof fails or is Unknown/Stale, the compiler must preserve and analyze the applicable facts rather than assume non-applicability.
5. Call graph, forward-call/recursion policy, argument domain, evaluation order, call effects, divergence, normal-return and exceptional/cleanup behavior.
6. Logical IR identity/signature/type mapping, source provenance, verifier obligations, target ABI classification and Smart Passing boundary, including SP-031 result/return transfer.
7. Conformance fixtures and independent verifier oracles for the approved subset.

### Updated execution order

1. Close AUTH-01 authority path and establish the normative ICP-1 grammar/lexical source.
2. Close detailed GA-05 source Type/value/transfer semantics under the accepted ICP-1 direction.
3. Close declaration/binding/call graph and CFG/effect/termination semantics, including forward calls and recursion.
4. Close the compiler-owned profile-scoped Place/ownership non-applicability evidence contract (or explicitly add the required semantic analyses).
5. Close logical IR, source-to-IR mapping, type/signature, provenance and verifier contracts.
6. Close Windows x64 ABI classification and Smart Passing integration; explicitly resolve SP-031 result/return responsibility.
7. Approve positive/negative conformance fixtures and independent verifier oracles.
8. Only after these gates close, authorize conforming Lexer → Parser → resolver/type checker → typed frontend/VLU → IR builder/verifier → ABI classifier → LLVM lowering.

**No source frontend or source-to-IR implementation is authorized yet.** The current implementation progress remains **1/10 (10%)**. Stage 0 infrastructure remains the only verified compiler milestone. The owner decision is a scope selection, not implementation progress.

### Current repository snapshot

Historical snapshot at develop HEAD 0fe3c0048cae84d3be02803265a1efa98dfe0746: the ICP-1 owner decision was present in the canonical registers and navigation documents. Subsequent documentation-only reconciliation commits updated additional pre-ICP-1 Gate A review artifacts, the recovery check, Registry and owner decision aids. No compiler code was changed. main remains protected at ddad7ff7db119be788a178318b68848ce66c38fa and untouched.


### Documentation reconciliation follow-up — 2026-12-22

A second consistency pass corrected pre-ICP-1 wording in the canonical Gate A and Gate B registers. Earlier candidate/recommendation text is now explicitly labeled as historical where it could be read as contradicting the later accepted ICP-1 Option A direction. The current rule remains: ICP-1 profile direction Accepted; AUTH-01 path unselected; detailed GA-05, Gate A and Gate B Open; no source frontend or source-to-IR implementation authorized. The repository snapshot recorded in §7.3.4 (0fe3c004...) is historical and is superseded by subsequent documentation-only commits. No compiler implementation progress change; still 1/10 (10%).



### Full owner-decision artifact reconciliation — 2026-12-22

The continuation audit found that several pre-ICP-1 owner review artifacts still described the profile direction as wholly unselected. These were reconciled without rewriting their historical recommendations: the P1-01 Owner Decision Packet, Gate A Consolidation Packet, Gate A Owner Decision Sheet, GA-05 Source Type Identity/Value Semantics Audit, Gate A Evidence Readiness Review, Bounded Source Grammar Approval Draft, Historical Authority Recovery Check, Gate A Worksheet and Document Registry now distinguish the accepted ICP-1 direction from still-open detailed closure. The recovery result remains bounded: six original authorities are Unverified and not presently retrievable from connected sources; this is not a permanent-loss declaration. AUTH-01 Path A/Path B remains unselected. Gate A/B remain Open; compiler progress remains 1/10 (10%). No frontend or source-to-IR implementation is authorized.



### Repository/CI checkpoint — 2026-12-22

Fresh GitHub verification: `develop` HEAD `2f74b9f8937e5b4d77b3ebaef376ec3476bf0e2e`; protected `main` remains `ddad7ff7db119be788a178318b68848ce66c38fa`; Documentation checks run `51091330621` succeeded on the current develop HEAD. The repository branch inventory includes `ai/arena`, `arena/05ddf818-cyrastra`, `develop`, documentation branches and `main`. `develop` is 995 commits ahead of `main`; this is not a request or authorization to merge. Historical-source recovery has not been exhaustively proven impossible by branch-name enumeration. Keep AUTH-01 open and do not select Path B without explicit owner approval. Continue non-normative evidence and consistency audits; do not begin gated frontend implementation. Compiler progress remains 1/10 (10%).



### AUTH-01 branch-tip evidence extension — 2026-12-22

Expanded the historical Git reference check to all nine currently listed branches and the repository's tag refs. No standalone file path for CYR-DOC-0001/0002/0003/0025/0026/0072 was found in the checked branch-tip trees; tag enumeration returned no refs. This is stronger bounded evidence, not proof that no original content exists in any historical commit, archive payload or external backup. AUTH-01 remains Open; all six records remain Unverified. Next safe action is to continue evidence/provenance checks and trace existing master-archive sections without promoting them to original authority. Path B still requires explicit owner approval.



### AUTH-01 master archive content traceability — 2026-12-22

Completed a content-level review of the consolidated archive, not just branch-tip filenames. The archive contains registry descriptions for all six AUTH-01 records; §27 provides detailed but Draft/Proposed grammar resolution evidence relevant to CYR-DOC-0002/0072; §30 provides detailed but Draft/Proposed Type Semantics resolution evidence relevant to CYR-DOC-0025; 0001/0003/0026 have foundational, registry and integration evidence but no authenticated full original established by this pass. This does not change their Unverified statuses and does not approve any archive proposal. See `Cyrastra_AUTH01_Master_Archive_Content_Traceability_Audit_2026-12-22.md`. Next: verify provenance/version of the source DOCX and trace remaining dedicated archive sections for 0003/0026; then prepare clause-level comparison tables. AUTH-01 remains Open; Path B remains unselected. No gated implementation begins.


### AUTH-01 Library inventory evidence — 2026-12-22

The currently visible Library was recursively enumerated (45 items). It contains the consolidated Markdown archive but not the referenced source DOCX or standalone source-specification DOCX files for the six target authorities. The DOCX provenance/count claims in the archive have not been independently rechecked from source bytes in this pass. This is bounded to the current Library inventory and does not exclude external cloud copies/backups. Next: if an external original/export is available, compare its bytes and metadata; otherwise continue archive-only clause traceability without declaring historical loss or choosing Path B. AUTH-01 remains Open; Path B unselected.


### AUTH-01 semantic/control-flow archive traceability — 2026-12-22

A targeted review of master archive §§36 and 38 added further evidence for CYR-DOC-0003 and CYR-DOC-0026. For 0003, §36.2–36.8 provides a later Draft/Proposed frontend stage model, cross-pass invariants and unresolved integration gaps; for 0026, it provides evaluation-order, divergence, suspension and CFG-related evidence, with additional lifecycle gaps in §38. These sections explicitly describe an integration audit of available consolidated material, not line-by-line verification of the original WritingBlock specifications. The Source Verification Matrix evidence notes were refined; both records remain Unverified. Next: continue clause-level comparison and investigate whether the master archive has further dedicated material for these records. AUTH-01 remains Open; Path B remains unselected; no implementation gate is closed.


### AUTH-01 archive-wide heading sweep — 2026-12-22

A complete heading inventory and §14 registry sweep of `Cyrastra_Final_Documents.md` found no dedicated full section for historical CYR-DOC-0003 or CYR-DOC-0026. For 0003, §§32/34 contain adjacent ownership proposals and §39 lists later frontend/IR records 84–88 only from summaries, explicitly without reconstructing their full texts. For 0026, §§36/38/41 provide later integration and runtime lifecycle evidence, not a complete source-level control-flow contract. These findings refine the bounded archive-only conclusion; they do not prove permanent loss or change either record's Unverified status. AUTH-01 remains Open; Path B unselected. See the traceability audit §9.


### AUTH-01 provenance assessment — 2026-12-22

The full archive's exact-ID/title search found CYR-DOC-0003/59317 and CYR-DOC-0026/81537 only in §14 registry rows; the CYR-DOC identifiers do not appear in the archive body. No clause-level citation chain or original metadata/checksum/revision lineage links §§32/34/36/38/41 to those sources. The related sections provide topical correspondence only, not proof of historical derivation. Keep the sections Draft/Proposed and both source records Unverified; do not label them recovered. Next: seek owner-held originals or provenance records; Path B still requires explicit approval.


### AUTH-01 foundational/grammar/type provenance — 2026-12-22

Reviewed archive §§1–15, §17, §§27/29 and §§30/31. CYR-DOC-0001 has only broad synopsis material in §§1–13 plus a registry row. CYR-DOC-0002's registry row points to a “user-edited edition” as source, but the referenced artifact is not identified by filename, revision, checksum or location; §27 is a later Draft/Proposed grammar resolution pass added in v0.7. CYR-DOC-0025's §30 is a later Draft/Proposed Type Semantics resolution pass added in v0.8, with Open TSR items; it is not an authenticated v0.1 original and does not override ICP-1. CYR-DOC-0072's §27 is likewise later Draft/Proposed and not complete EBNF. Legacy ID 58326 collides between CYR-DOC-0012 and 0072; canonical IDs stay distinct. All four source records remain Unverified. Next recovery lead: locate the user-edited CYR-DOC-0002 source edition.


### AUTH-01 prior-conversation recovery check — 2026-12-22

A targeted search of prior Cyrastra conversations for the §14 “user-edited edition” reference for CYR-DOC-0002 found no filename, location, version, content excerpt or provenance record. Earlier P0-01B work had already noted that consolidated grammar content exists but standalone source provenance/completeness are unconfirmed. Do not treat general unavailability of historical DOCX snapshots as a specific owner declaration that CYR-DOC-0002 is Lost; keep it Unverified. The next recovery lead remains the referenced user-edited edition, but its identity is not yet known.


### AUTH-01 registry integrity follow-up — legacy-ID collisions — 2026-12-22

A full scan of all 106 Document Registry records confirms three duplicate Legacy ID groups: 58326 (CYR-DOC-0012 / 0072), 59382 (CYR-DOC-0052 / 0081), and 92741 (CYR-DOC-0024 / 0031). Canonical IDs remain unique and unchanged. The 58326 collision means the Legacy ID cannot uniquely identify CYR-DOC-0072 without original-source evidence. Do not silently reassign legacy metadata. See AUTH-01 traceability audit §13 and Document Registry.

### AUTH-01 Git-history and master-source availability boundary — 2026-12-22

The master archive entered Git as a whole in the initial upload commit ddad7ff (18 December) and was renamed into docs/ in 92dc09e. The available Git history contains no pre-upload snapshots for §§27/30; those sections were already present in the initial Markdown upload. Later archive commits inspected mostly update registry/audit wording or append index entries. Therefore the internal v0.7/v0.8 changelog labels cannot be independently verified from Git. A recursive develop tree scan found no DOC/DOCX/PDF source files. Separately, the earlier Matrix claim that DOCX v1.2 remained available conflicts with the 22 December visible-Library inventory (45 items, neither named DOCX found); Matrix/History now mark that availability as historical and unverified. Next: recover the actual DOCX and the user-edited CYR-DOC-0002 edition from owner-held/external sources; do not infer permanent loss or choose Path B. See traceability audit §§14–15.
### ICP-1 cross-check against archive grammar/type proposals — 2026-12-22

Cross-checked accepted ICP-1 Option A direction against archive §§27 and 30. Both sections are Draft / Proposed and their proposals are not automatically admitted into ICP-1. §27's references/owned, generics, await/spawn, match/pattern, for, tuple and Result grammar fragments are not an approved P1-01 grammar; the exact ICP-1 grammar remains Open. §30's IntN/UIntN families and Int/UInt/Byte/Short/Long aliases are not accepted by implication: ICP-1 points to one canonical signed 64-bit source type, while source identity, alias policy and value domain remain Open. Arithmetic overflow, conversions, Float, dynamic, Tuple/Void/Never and SIMD remain Proposed/Open or outside the initial profile. Preserve them as future language scope, not permanent exclusions. AUTH-01 and GA-05 remain blocking; no frontend implementation authorized. See traceability audit §16.
### AUTH-01 archive changelog consistency — 2026-12-22

Search of the consolidated archive found a contiguous internal changelog sequence v0.1–v0.9, with v0.7 recording §27 Grammar Resolution and v0.8 recording §30 Type Semantics Resolution. This supports internal consistency of the archive's editorial narrative, but not independent provenance: the full archive entered Git in one upload, so no earlier snapshots corroborate these version dates or source lineage. Do not treat the changelog as recovery of CYR-DOC-0002/0025/0072. See traceability audit §17.

### P1-01 semantic dependency authority audit — 2026-12-22

A bounded cross-contract audit of the semantic fact producer matrix, minimum semantic fact/exclusion-proof audit, frontend dependency graph, Gate B dependency register and proposed CYR-DOC-0074/0083/0088/0091/0095 contracts found no direct authority-boundary contradiction. It confirmed that producer schemas and implementations remain absent; call effects/termination have no closed model; Place/ownership/borrow/Drop applicability remains Unknown until an approved source contract and typed proof or required analyses exist; and SP-031 result/return transfer remains Open. B0–B7 are proposed barriers, not implemented stages. AUTH-01, detailed GA-05, Gate A and Gate B remain Open as previously recorded. No normative rule or implementation was added; progress remains 1/10 (10%). See `Cyrastra_P1_01_Semantic_Dependency_Authority_Audit_2026-12-22.md`.


### GA-06/07/08/09/13 source-authority evidence audit — 2026-12-22

A bounded review of the canonical Gate A register, P1-01 grammar/source proposals, Source Verification Matrix and master archive §§27/36 confirms that no complete authenticated source authority currently closes direct-call argument semantics, declaration ordering/forward references, recursion policy, return/fallthrough semantics or call/control-flow effects. §36.2–36.4 are Draft / Proposed integration material, not normative source authority. GA-07 and GA-08 are coupled: if forward calls and recursion exclusion are both selected, resolved call-graph cycle rejection is required. GA-06/GA-13 and GA-09/GA-13 retain effect/termination dependencies. The prior Call Graph audit was reconciled with the later ICP-1 accepted direction; detailed GA-05 remains Open. AUTH-01 and Gate A/B remain Open. No rules or implementation permissions were added. See `Cyrastra_GA06_GA07_GA08_GA09_GA13_Source_Authority_Evidence_Audit_2026-12-22.md`.


### Gate A owner-review package expanded — 2026-12-22

The existing Gate A Owner Decision Consolidation Packet was expanded (rather than duplicated) with decision cards for GA-06/07/08/09/13: alternatives, minimum conformance cases, Gate B consequences, conditional dependency logic and an owner decision-record template. The P1-01 Gate A Owner Decision Sheet links to it. No options were selected; the canonical Gate A register remains authoritative. AUTH-01 Path A/Path B remains unselected, detailed GA-05 remains Open / blocking, and Gate A/B remain Open. Next work remains evidence/authority closure and owner disposition; no conforming frontend implementation is authorized.


### Gate A → Gate B crosswalk — 2026-12-22

The expanded Gate A owner packet now includes §17 mapping GA-06/07/08/09/13 to the relevant Gate B obligations: IR-004/005/006/009/013, TYPE-022, ABI-001/002/006/007/008/024/025, applicable CFG-003/004/007/011/017/021, IR-007/008, Place/Drop dependencies and SP-031. No dedicated recursion decision ID was found in the checked Gate B register; recursion policy remains a Gate A call-graph decision with downstream IR/effect/termination consequences. This is a dependency crosswalk, not closure. Gate B remains Open; SP-031 remains Open; no ABI/PPP path selected.


### Gate B readiness by GA-06/07/08/09/13 options — 2026-12-22

Completed a bounded option-by-option review of the five Gate A owner choices against the current IR/CFG/TYPE/ABI/PLACE/SP v0.2 drafts and existing P1-01 readiness audits. Result: draft topic coverage exists, but no option is Gate B-ready for implementation or closure. GA-06/07/09/13 have partial, option-dependent coverage; GA-08 has no dedicated Gate B recursion decision ID. Owner profile restrictions can narrow the source subset but still require normative clauses, deterministic rejection and conformance. Technical schemas, verifier/evidence obligations, ABI classification and Place/ownership proof require specification and compiler-verifiable evidence. See `Cyrastra_Gate_B_Readiness_GA06_GA07_GA08_GA09_GA13_Options_Audit_2026-12-22.md`. All Gate A options remain unselected; Gate A/B remain Open; no implementation authorized.


### Minimal Gate B normative change set — 2026-12-22

Completed an ID-by-ID delta review of the existing v0.2 IR/CFG/TYPE/ABI/PLACE/Smart Passing drafts. The recommended path is targeted additions in each owning specification, not wholesale rewrites or duplicate specs. Existing IR-006 conservative-unknown-effects and IR-009 structural-verifier invariants should be reused and narrowed. GA-05 type identity/value/transfer remains an upstream blocker; source call/evaluation/termination authority remains unresolved; ABI requires a versioned Windows x64 profile; CFG-017/021 remain hard; Place/Drop requires compiler-owned proof or preserved facts; Smart Passing remains conditional; recursion needs a separate call-graph contract. See `Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md`. This is a proposed change set only; no Gate B IDs closed and no implementation authorized.


### ABI target-profile completeness refinement — 2026-12-22

The minimal Gate B change-set audit was reconciled with the full TYPE/ABI decision tables. For physical P1-01 calls, the minimum target contract includes TYPE-016/017/018/019 (layout environment, target-specific layout separation, Int64 size/alignment and query semantics) and ABI-014/015/016 (caller/callee frame responsibilities, register assignment/preserved-clobbered sets, stack alignment and outgoing argument area), in addition to ABI-003/004/005/007/008/024. ABI-012/013 can be deferred only with explicit profile exclusions and negative fixtures; ABI-034 supplies executable target conformance. This narrows the exact target contract; it does not select an ABI profile or authorize implementation. See §15 of `Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md`.


### Frontend identity and lowering-boundary closure refinement — 2026-12-22

The minimum Gate B change-set review was extended after checking CYR-DOC-0084/0088 and the semantic producer closure package. The bounded contract set must explicitly include frontend declaration/Symbol/Type identity, source provenance and invalidation (TAST-004/005/009/014/015/018, with TAST-010/017 lifecycle only as needed), plus the lowering unit, total source-to-logical-IR mapping, effect/evaluation preservation, Smart Passing/ABI handoff and lowering conformance (LOWER-001/002/007/008/009/014/015/016). CYR-DOC-0085/0086 remain required coordination authorities for pass dependencies and snapshot identity. These contracts are still Draft/Open; this is a completeness correction, not permission to implement VLU, frontend passes or lowering. See §17 of `Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md`.


### Source-to-IR mapping authority reconciliation — 2026-12-22

A cross-document authority overlap was identified: CYR-DOC-0094 §17 assigns source-to-IR mapping to 0094, while CYR-DOC-0088 LOWER-002 also requires the canonical mapping and ErrorType rejection behavior. The proposed responsibility split is 0094 for logical IR Type semantics, 0088 for total source-boundary mapping/rejection/provenance, and GA-05/AUTH-01 for source Type meaning. This split is not approved; the two specifications must be reconciled explicitly and the mapping table must have one authoritative home. No decision closure or implementation follows. See §17.1 of `Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md`.


### Correction to source-to-IR mapping authority finding — 2026-12-22

Primary-text verification corrected the earlier audit wording. CYR-DOC-0094 §17 assigns mapping to 0088, but CYR-DOC-0088 §6.1 and §13.2 LOWER-CF-02 defer exact/concrete mapping to 0094; LOWER-002 separately requires canonical mapping and ErrorType rejection. Candidate reconciliation for owner review: 0094 owns the single canonical mapping table; 0088 owns total consumption/rejection/provenance/version validation; 0084 owns frontend references and ErrorType lifecycle; GA-05/AUTH-01 own source meaning and admitted inventory. This is not an accepted authority change. Amend 0094 §17 and 0088 §§4/6.1/13.2/LOWER-002 consistently before closure. The correction is recorded in §17.1 of `Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md`.


### Clause-level mapping authority reconciliation proposal — 2026-12-22

Completed a bounded redline proposal in §17.2 of `Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md`. Proposed ownership: CYR-DOC-0094 defines the canonical mapping table; CYR-DOC-0088 owns total consumer validation/rejection/provenance/revision checks; CYR-DOC-0084 owns frontend source-Type/IR-Type reference separation and ErrorType lifecycle. Proposed clause targets include 0094 §17 and TYPE decisions, 0088 §§4/6.1/13.2/LOWER-002, and 0084 TAST-005/007/018. The proposal explicitly distinguishes source semantic Type identity from logical IR Type ID and avoids inferring the detailed Int64 mapping from ICP-1 direction alone. No normative spec was edited and no decision was closed; owner review, GA-05 and AUTH-01 remain prerequisites.


### TYPE / ABI logical identity interaction audit — 2026-12-22

Completed §18 of `Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md`, reviewing CYR-DOC-0094 TYPE-001/003/005/006/007/022 against CYR-DOC-0095 ABI-001/002 and the Gate B register. Key unresolved boundary: TYPE-022 function-type constructor versus ABI-001 logical callable signature record and ABI-002 signature identity. Proposed split for owner review: 0094 owns function-type IR construction; 0095 owns logical signature schema/identity and physical ABI derivation; 0089 IR-013 owns call operation structure; 0084 owns source declaration identity. Distinct identity domains (SourceTypeId, IR Type ID, Symbol ID, LogicalSignatureId, ABI-lowered signature, backend function type) must not be collapsed. ICP-1 remains direction only; GA-05/AUTH-01 block positive fixtures. No normative spec or implementation was changed.


### End-to-end direct-call identity chain audit — 2026-12-23

Completed §19 of `Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md`, tracing CYR-DOC-0084 → 0088 → 0089 → 0094 → 0095 and backend/linkage boundary. The audit separates Source Symbol ID, IR Function ID, IR Type ID, LogicalSignatureId, SSA Value ID, ABI-lowered signature identity and backend linkage identity. Main gaps: no fully specified Symbol-to-Function binding edge; no final Function-to-LogicalSignatureId identity/reference rule; direct-call verifier tuple and snapshot/revision checks remain incomplete. TAST-004/005/007/018, LOWER handoff, TYPE-001/003/005/006/007/022, IR-001/002/005/006/009/012/013 and ABI-001/002/006 plus physical ABI decisions remain Open. GA-05/AUTH-01 block positive fixtures. No normative specification or implementation was changed.


### Direct-call identity clause redline proposal — 2026-12-23

Added §20 to `Cyrastra_Gate_B_Minimal_Normative_Change_Set_Audit_2026-12-22.md`: a bounded owner-review redline for the source declaration → IR Function → LogicalSignature → ABI-lowered signature chain. Recommended minimal model: SourceSymbolId is preserved as provenance; lowering binds it to a new IR FunctionId; each IR Function references exactly one LogicalSignatureId; multiple functions may share a signature; direct-call IR references FunctionId plus ordered SSA operands/result and obtains the signature from the function. TYPE-022 Function Type is proposed as a target-independent TypeId wrapper/reference to LogicalSignatureId. 0088 owns binding/provenance validation, 0089 owns IR Function/call structure and verifier, 0094 owns Function Type constructor, 0095 owns LogicalSignatureId and ABI derivation. Owner review only; normative specifications remain unchanged and all relevant decisions remain Open.


### Correction to direct-call redline decision mapping — 2026-12-23

Primary-text review of CYR-DOC-0088 §14 corrected §20.3 of the direct-call redline audit: LOWER-001 exclusively governs lowering-unit granularity and is not the declaration-binding owner. The proposed SourceSymbolId → IR FunctionId binding/provenance belongs in CYR-DOC-0088 §§5, 6.2, 7.2, 9–11 and is supported by LOWER-014/015/016, with LOWER-009 for call/return handoff where applicable. LOWER-002 remains solely source-to-IR Type mapping. The audit §20.9 records this correction; all IDs remain Open.


### Direct-call snapshot/pass authority cross-check — 2026-12-23

Added §20.10 to the direct-call identity audit after reviewing CYR-DOC-0085/0086. Authority split: 0086 owns canonical session/snapshot identity and artifact publication; 0085 owns frontend pass/fact lifecycle and invalidation coordination; name/scope resolution produces Symbol facts; 0084 represents Symbol references; 0088 consumes validated references/snapshot and creates IR binding/provenance; 0089 owns IR Function/call structure. The direct-call proposal must reference 0086's canonical snapshot identity, not invent another. SESSION-001/002/007/008 and FRONT-005/008/009/010 remain Open. No implementation authorized.


### Direct-call audit scope clarification — 2026-12-23

Corrected §19 heading and primary-text scope to explicitly include CYR-DOC-0088 §§4–7, 9–11 and 14 between 0084 and 0089. This aligns the audit label with the actual reviewed chain 0084 → 0088 → 0089 → 0094 → 0095. No decision status changed.


### Call effects, termination and result-transfer boundary — 2026-12-23

Added §21 to the Gate B Minimal Normative Change-Set Audit. It maps the exact P1-01 obligations across IR-004/005/006/013/017, CFG-004/007/011/017/021, ABI-006/008/021/022/024 and SP-024/031.

Key clarification: a one-block function with one syntactic return is not proof of normal return. A candidate normal-return-only proof needs an owner-approved restricted body/operation profile, complete direct-call graph, acyclicity if recursion is excluded, current compiler-owned effect/exit summaries for every reachable callee, and fail-closed handling of unknown/stale facts. Otherwise exceptional/diverging/cleanup behavior must be represented or the call rejected.

SP-031 is specifically the Smart Passing decision for non-call transfer boundaries (returns, aggregates, closure/task captures). It does not own call-effect inference or all physical call-result extraction. Logical call-result creation is IR-owned; physical caller extraction/callee result placement is ABI-008/CYR-DOC-0095-owned; source return semantics remain Gate A-owned. SP-024 remains the separate panic/unwind/abort cleanup dependency. No decision closed and no implementation authorized.


### Minimal compiler-owned semantic proof contracts — 2026-12-23

Added §22 to the Gate B Minimal Normative Change-Set Audit and synchronized the producer matrix, producer closure package, dependency register, dependency graph and evidence-pipeline authority reconciliation.

The proposed minimum is six domain-owned contract families: SnapshotCompatibility (0086 validation, not a semantic producer), CallGraphCompleteness, conditional CallGraphAcyclicity (only if GA-08 bans recursion), CallEffectSummary, NormalReturnProof and CleanupNonApplicabilityProof. ExceptionalExitClassification is a dimension of source call-effect/normal-return facts. Source CFG before lowering is distinct from CYR-DOC-0091's IR CFG. PlaceNonApplicability does not prove CleanupNonApplicability.

This is contract decomposition only. It does not create a universal evidence ledger, pass manager, snapshot identity, C++ API or pass IDs. AUTH-01, GA-05, GA-06/07/08/09/13, FRONT, SESSION, FPC, LOWER, VLU and applicable Gate B decisions remain Open. No implementation authorized; compiler progress remains 10%.


### ICP-1 Place/ownership applicability audit — 2026-12-23

Gate B Place/Ownership Non-Applicability Audit §14 evaluates the bounded Int64 candidate by exact semantic feature. A narrow profile may eventually exclude aggregate projections, borrow/NLL, partial moves, user-defined Drop, async ownership, unsafe/raw-pointer and FFI machinery, but only after explicit owner approval and compiler-enforced profile membership.

The proof cannot remove source declaration identity, exact Type identity, parameter binding semantics, call/result transfer, call escape policy or complete direct-call resolution. GA-05 remains Open: binding mutability, storage/address observability, implicit borrow, Copy/Move observability and external-call boundaries remain unresolved.

Critical correction: candidate CleanupNonApplicabilityProof covers at most source ownership/Drop cleanup. It cannot certify normal return or absence of panic/unwind/abort/cancellation/runtime cleanup; those remain CallEffectSummary / NormalReturnProof and runtime/IR responsibilities. Suggested working name OwnershipCleanupNonApplicabilityProof is not an approved API.

CYR-DOC-0027 remains Unverified; 0083 v0.2 is a new Draft/Proposed edition, not recovered original. No PLACE decisions closed, no owner Option selected, no implementation authorized; compiler progress remains 10%.


### GA-05 detailed source Type contract decision packet — 2026-12-23

Created Cyrastra_GA05_Detailed_Source_Type_Contract_Decision_Packet_2026-12-23.md with twelve review cards (D01–D12). The packet does not reopen the accepted ICP-1 Option A direction. It separates accepted premises from open detailed clauses covering canonical source Type identity, signed width/domain, representation, aliases, legal positions/expressions, parameter binding, argument/result transfer, ownership/Drop, exact compatibility and source/IR/LLVM/ABI boundaries.

The packet distinguishes owner-approved profile restrictions from normative specification work and compiler/Gate B proof obligations. AUTH-01 Path A/Path B remains unselected; CYR-DOC-0025 remains Unverified; detailed GA-05 remains Open / blocking. No owner dispositions or implementation authorization were added. Compiler progress remains 10%.


#### 7.3.5 Текущий execution queue после ICP-1 и Gate B аудитов — 2026-12-23

Этот раздел заменяет устаревшие формулировки в более ранних пунктах §7.3.1, где ICP-1 ещё назывался невыбранным кандидатом. Он не меняет ни одного owner decision.

**Принятые предпосылки**
- ICP-1 Option A direction принят для первого рабочего компилятора.
- Это не утверждает нормативно точное имя/идентичность source Type, signed domain, representation, aliases, legal syntax positions, compatibility или ABI mapping.
- Профиль ICP-1 не ограничивает будущую полноту языка Cyrastra.

**Следующая работа — в порядке зависимостей**
1. **AUTH-01:** продолжать bounded recovery/provenance work; исторические шесть source authorities остаются Unverified. Path A (верифицированное восстановление) и Path B (новая versioned authority) не выбраны. Нельзя считать молчание или «Продолжай» выбором Path B.
2. **GA-05:** использовать документ Cyrastra_GA05_Detailed_Source_Type_Contract_Decision_Packet_2026-12-23.md как review aid D01–D12. Сначала получить owner dispositions и только затем внести принятые clauses в единственную нормативную authority. Сам пакет не является authority.
3. **GA-06/07/08/09/13:** получить явные решения в canonical Gate A register. Сохранять связи: GA-07 + GA-08 (complete call graph/cycle policy); GA-06 + GA-13 (evaluation/effects); GA-09 + GA-13 (normal return and exceptional exits).
4. **Source authority bundle:** утвердить concrete grammar/lexical rules, source coordinate/encoding/diagnostic contract, call/evaluation/termination semantics. Не писать positive source fixtures и не начинать conforming Lexer/Parser до этого.
5. **Gate B owner-document amendments:** редактировать существующие owning specs, не создавать параллельные спецификации:
   - frontend identity/lifecycle: CYR-DOC-0084/0085/0086/0087;
   - source-to-IR handoff and provenance: CYR-DOC-0088;
   - logical IR and verifier: CYR-DOC-0089/0092;
   - CFG/exit model: CYR-DOC-0091;
   - logical IR type/function type: CYR-DOC-0094;
   - logical signature and Windows x64 physical ABI: CYR-DOC-0095;
   - Place/ownership/Drop only to the exact extent required by approved source profile: CYR-DOC-0083;
   - Smart Passing only if the owner selects PPP: CYR-DOC-0074.
6. **Cross-contract reconciliation:** resolve the single source-Type→IR-Type mapping authority; the TYPE-022 ↔ ABI-001/002 function-type/signature identity; SourceSymbolId → IR FunctionId binding; Snapshot/fact freshness; and separate logical call result, physical ABI result and SP-031 non-call transfer scope.
7. **Conformance and closure:** add executable positive/negative fixtures only after clauses are normative. Close Gate A/B only when owner approval, complete contracts, verifier ownership, fail-closed rejection and passing tests are all present.
8. **Implementation authorization:** then begin the bounded source compiler path: source decoding/coordinates → Lexer → Parser → name resolution/type checking → typed frontend/VLU → logical IR builder/verifier → ABI classification/lowering → LLVM COFF emission. Existing hand-authored LLVM COFF tests remain backend evidence, not source compiler evidence.

**Planning estimate:** the earlier 12–18 figure means roughly that many normative document revisions/closure edits, not 12–18 guaranteed new files. It is a working budget, not a gate criterion. The canonical Gate A/Gate B registers and owning specifications determine actual completion.

**Current blockers:** AUTH-01 path; detailed GA-05; GA-06/07/08/09/13 owner dispositions; source grammar/evaluation/effect/termination authority; IR/type/signature/ABI contracts; conditional Place/ownership proof; PPP-vs-ABI-only/SP-031; verifier and conformance evidence. Compiler implementation progress remains 1/10 (10%); no downstream implementation is authorized.


### AUTH-01 recovery recheck — 2026-12-23

The connected Library was re-enumerated and the consolidated archive's §14, §27 and §30 were rechecked. The specific §14 lead for CYR-DOC-0002 (“user-edited edition”) still has no retrievable filename or locator. §27/§30 remain Draft / Proposed and cannot substitute for original grammar/type authorities. Path A is not presently actionable from the checked Library/repository corpus; external recovery remains possible. Path B remains unselected and requires explicit owner authorization. Continue bounded recovery and provenance work without creating normative rules or changing compiler progress (10%).

### Stage 0 implementation evidence — 2026-12-23

A source-tree review confirms the implemented layer is infrastructure only: source storage/spans, manager-qualified IDs, diagnostics, compilation session, frontend invocation ownership, name interning and generic AST graph storage. The driver still exposes only help/version and explicitly states source compilation is not implemented. No Lexer, Parser, language-specific AST schema, semantic resolver/type checker, Cyrastra IR or source-to-object path exists yet. Stage 0 bootstrap CI run #112 on source commit `81dbb71037d8af5569e20f728950f4886aac13c7` succeeded, covering the configured MSVC x64/C++20 build, tests and LLVM C++ link smoke. This is infrastructure verification, not compiler frontend completion. Progress remains 10%; Gate A/B implementation gates remain unchanged.

### 2026-12-23 — проверка Windows toolchain и CI

Проверены Stage 0 workflow, Windows COFF smoke workflow, docs-check, README и CMake. Stage 0 закрепляет LLVM 23.1.7, проверяет SHA-256 архива и GitHub attestation, собирает MSVC x64/C++20, unit-тесты и LLVM link smoke, запускает CTest и проверяет исполняемый файл `build/cyrastra.exe`. Каталог пользовательского бинарника отделён от CMake metadata, зависимостей и тестовых артефактов в `.cyrastra/dev-build/`.

Исправление CLI и CTest-проверки включены в commit `25eb1647b2a7f30fcfc6b05213f7701f3019d570`. Запуск Stage 0 #121 был в состоянии in progress; выполнялась загрузка и проверка происхождения LLVM, поэтому успешный результат пока не заявляется. Зафиксирован риск воспроизводимости: zlib/zstd устанавливаются из vcpkg, предоставленного runner, без закреплённого в репозитории vcpkg baseline/manifest. Автоматически менять политику версий зависимостей не стал.

### CTest regression-test harness correction — 2026-12-23

The Stage 0 CLI regression test previously combined CTest `WILL_FAIL` and `PASS_REGULAR_EXPRESSION`. A local CTest 3.31.6 probe showed that this combination fails even when the expected text is emitted. The test now uses a small CMake script that explicitly checks both nonzero exit status and diagnostic text; the script was locally exercised with a controlled fixture. Stage 0 workflow path filters now include `tests/cmake/**` for pushes and pull requests. Windows CI for the latest commits remains unverified. This does not change the compiler milestone or authorize frontend work.

## 2026-12-23 — уточнение требований к артефактам и внутреннему пакету

Требование пользователя разделяется на две независимые архитектурные границы:

1. **Build/artifact layout (P1-04/P1-05):** в обычном сценарии в `build/` находится один основной исполняемый файл; временные объектные файлы, метаданные, тестовые бинарники и промежуточные результаты не должны появляться в корне проекта. Служебное состояние и повторно используемые данные сборки хранятся в `.cyrastra/`. Текущий `.cyrastra/dev-build/` — только каталог CMake bootstrap-разработки; это ещё не реализация пользовательского incremental cache.
2. **Smart Passing internal package (P0-06A):** граница и модель поставки уже Accepted (2026-12-19): отдельный внутренний пакет/компонент, встроенный в состав Cyrastra Compiler, а не отдельная пользовательская зависимость. Его API, semantic inputs/outputs, место в pipeline, разрешённость физических стратегий, compiler-side validator и conformance ещё требуется определить. Пакетная изоляция сама по себе не гарантирует ускорение; эффективность подтверждается корректностью и benchmarks.

Не смешивать внутренний Smart Passing package с каталогом `.cyrastra/`: первое — архитектурная граница кода компилятора, второе — файловое пространство служебных артефактов. Ни одна из этих будущих возможностей пока не реализована как готовая функция пользовательского компилятора. Прогресс остаётся 1/10 (10%).

## 2026-12-23 — подтверждение CI и уточнение implementation gaps

**CI:** Stage 0 run #124 (`51326837184`) успешно завершился для code commit `2d37c388`. Все шаги Windows x64/MSVC прошли: проверка LLVM 23.1.7 и provenance, установка zlib/zstd, CMake configure, сборка, CTest и driver smoke. Текущая вершина `develop` включает последующие документационные коммиты; код, проверенный run #124, после этого не менялся.

**Build/artifact layout — фактическое состояние:**
- `.gitignore` игнорирует `/build/` и `/.cyrastra/`.
- CMake помещает основной Stage 0 executable в `build/`.
- Stage 0 workflow размещает CMake build tree в `.cyrastra/dev-build/`.
- Пока отсутствуют пользовательская команда `cyrastra build`, нормативная схема per-project cache, правила cache key/invalidation, cleanup и end-to-end гарантия минимального набора финальных артефактов. Следовательно, требование «не засорять проект файлами» зафиксировано частично на уровне bootstrap, но не реализовано как полноценный build UX.

**Smart Passing — фактическое состояние:** текущий CMake объединяет базовые компоненты в `cyrastra_support`; отдельного Smart Passing target/package в коде пока нет. Архитектура внутреннего пакета и поставки вместе с компилятором уже Accepted. Реализация должна следовать после closure API, semantic inputs, Physical Passing Plan, compiler-side validation и ABI/layout/ownership authorities. Placeholder target до определения API не добавлять.

Не менять milestone progress: 1/10 (10%). Lexer/Parser и дальнейшая компиляция Cyrastra source остаются заблокированы открытыми AUTH-01 / GA-05 / Gate A/B решениями.


### Smart Passing contract-source reconciliation — 2026-12-23

The Smart Passing audit was corrected after locating the new Draft / Proposed v0.2 editions for CYR-DOC-0074 and CYR-DOC-0083/0084/0085/0088/0090/0094/0095/0096. Historical v0.1 editions for 0074 and 0083–0096 remain Lost — Owner Declared; source-level CYR-DOC-0027, 0075 and 0076 remain Unverified. The new editions are proposal-level evidence, not normative approval.

The dependency chain is now explicit: semantic/ownership/Place/CFG/alias/provenance producers → target layout and ABI constraints → Smart Passing PPP proposal → compiler-owned validator → validated lowering/backend. ABI classification remains independent from Smart Passing; physical indirection does not imply source Borrow and direct passing does not imply source Copy.

**Roadmap consequence:** continue source-authority reconciliation and contract closure; do not create a placeholder Smart Passing target or begin implementation. Close PPP/API, validator, strategy/fallback, invalidation, ABI/layout and conformance decisions first. No Gate A/B or frontend authorization changes; compiler progress remains 1/10 (10%).


### 2026-12-23 — матрица допустимости Smart Passing для ICP-1

Проведена сверка минимального Int64 PPP proposal, GA-05 decision packet, Place/ownership proof audit, compiler-owned evidence pipeline, ABI profile boundary и SP-031 result/return audit. В Smart Passing Architecture Audit §11 добавлена матрица ответственности и допустимости.

Текущий единственный кандидат PPP — `DirectValueIdentity` для аргументов разрешённого direct call, строго после закрытия источника типа/семантики и получения compiler-owned доказательств. Это identity mapping до ABI classifier, а не выбор регистров или stack slots. Физические register/stack/indirect/split/result формы принадлежат ABI classifier/backend и должны быть независимо проверены.

Place/ownership можно исключить только типизированным доказательством для точного профиля и snapshot; отсутствие синтаксиса или LLVM scalar type не доказывает неприменимость. Отказ PPP не разрешает ABI-only fallback без отдельного решения. Аргументный PPP не закрывает return/result path; SP-031 остаётся Open.

Следующий порядок: закрыть AUTH-01 и подробные GA-05 решения; завершить source construct/call/effect/normal-return contract; определить proof producer и evidence lifecycle; выбрать PPP vs ABI-only и SP-031; затем закрыть ABI/validator/API/conformance. До этого не создавать CMake target и не начинать frontend/Smart Passing implementation. Прогресс остаётся 1/10 (10%).

## 2026-12-23 — GA-05 D01–D12 consistency review

Added a cross-contract audit for the twelve detailed GA-05 decision cards. The review found no basis to alter the accepted ICP-1 Option A profile direction, but confirms that D05 must be reconciled with GA-06/09 expression rules; D07 depends on resolved call graph and effect/termination evidence; D08 separates logical result semantics from ABI result handling and SP-031; D09 proves only source ownership/Drop cleanup, never normal return or absence of runtime cleanup. AUTH-01 remains unselected, GA-05 and Gate A/B remain open, and frontend implementation remains gated. See [GA-05 D01–D12 Consistency and Closure Audit](Cyrastra_GA05_D01_D12_Consistency_and_Closure_Audit_2026-12-23.md). Compiler progress remains 10%.

## 2026-12-23 — GA-06/07/08/09/13 integrated closure audit

Added an integrated dependency audit for direct calls, declaration visibility, recursion, returns and control-flow/effect boundaries. Required order is stable declaration resolution (GA-07/14), recursion policy and conditional cycle validation (GA-08), call/argument/evaluation rules (GA-06), return/fallthrough rules (GA-09), and transitive effect/exit closure (GA-13). Acyclicity alone does not prove normal return. No owner choices, normative rules or implementation permissions were added. See [Integrated GA-06/07/08/09/13 Closure Audit](Cyrastra_GA06_GA07_GA08_GA09_GA13_Integrated_Closure_Audit_2026-12-23.md). Progress remains 10%.


## 2026-12-23 — GA-14/15/16 closure audit

Added the integrated [GA-14/15/16 Identity, Linkage and Diagnostics Closure Audit](Cyrastra_GA14_GA15_GA16_Identity_Linkage_Diagnostics_Closure_Audit_2026-12-23.md). Roadmap dependencies are now explicit: GA-14 stable binding depends on declaration inventory, identifier/scope rules and GA-15 visibility; GA-15 must distinguish source visibility, compiler linkage and COFF/LLVM representation; GA-16 requires recovered/approved CYR-DOC-0008 authority plus deterministic diagnostics, coordinate and recovery policy. AUTH-01 and GA-07 remain upstream blockers. No owner option selected and no frontend implementation authorized. Gate A/B remain Open; progress remains 10%.


## 2026-12-23 — Unified Gate A readiness matrix

Added [Unified Gate A GA-01…GA-16 Readiness Matrix](Cyrastra_Gate_A_Unified_GA01_GA16_Readiness_Matrix_2026-12-23.md). This is a consolidated dependency/readiness view, not a second decision register. The recommended work order is AUTH-01 → GA-05 + lexical/grammar evidence → function/type/exclusion profile → GA-07/14/15 declaration and symbol path → GA-06/08/09/13 call/return/effects → GA-16 diagnostics → Gate B acceptance → Gate A exit review. ICP-1 Option A direction remains the only explicit owner acceptance in the GA register; detailed GA-05, AUTH-01 and the remaining GA items are not closed by this matrix. No source frontend implementation is authorized; progress remains 10%.


## 2026-12-23 — Integrated Gate B readiness audit

Added [Integrated Gate B TYPE / IR / ABI / Smart Passing / Evidence Readiness Audit](Cyrastra_Gate_B_Integrated_TYPE_IR_ABI_SmartPassing_Evidence_Readiness_Audit_2026-12-23.md). Gate B's minimum chain is now recorded end-to-end: approved Gate A source authority/type semantics → frontend facts and snapshot compatibility → evidence dependency closure → accepted immutable VLU → logical IR and preservation → separate structural/type/semantic verifiers → selected Smart Passing route (if any) → independent ABI classification → backend/object validation. The audit explicitly keeps Place/ownership non-applicability distinct from normal-return and runtime-cleanup proof. No owner decision was selected; Gate A/B remain Open; compiler progress remains 10%.


## 2026-12-23 — Documentation consolidation before frontend implementation

Added [P1-01 Minimal Normative Change-Set Execution Plan](Cyrastra_P1_01_Minimal_Normative_Change_Set_Execution_Plan_2026-12-23.md). The plan confirms that existing owner specifications should receive targeted amendments instead of creating parallel normative documents. The critical first gate remains an explicit AUTH-01 Path A/Path B disposition, followed by GA-05 D01–D12 and the remaining Gate A source grammar/semantic decisions. Only after those are approved can conforming frontend fixtures and Lexer/Parser work be authorized. Gate A/B remain Open; compiler progress remains 10%.


## 2026-12-23 — Clause-level edit checklist

Added [P1-01 Clause-Level Normative Edit Checklist](Cyrastra_P1_01_Clause_Level_Normative_Edit_Checklist_2026-12-23.md). This is the current editorial execution map from Gate A/Gate B decision IDs to existing specification owners and closure tests. The plan avoids duplicate specifications and makes AUTH-01 and detailed GA-05 explicit upstream blockers. Next work is to reconcile contradictions and owner dispositions, not to start Lexer/Parser from unapproved syntax. Gate A/B remain Open; progress remains 10%.


## 2026-12-23 — Cross-specification contradiction audit

Completed the first identity/snapshot/VLU contradiction audit across 0084/0085/0086/0088/0089/0094/0095. No direct unconditional contradiction was found, but seven cross-document seams remain open and are recorded in `Cyrastra_P1_01_Identity_Snapshot_VLU_Cross_Spec_Contradiction_Audit_2026-12-23.md`. Next: resolve owner choices and amend the existing owner specifications only after AUTH-01, source grammar and detailed GA-05 closure. No implementation permission is implied. Progress remains 10%.


## 2026-12-23 — Smart Passing cross-specification audit

Audited 0074/0083/0089/0090/0094/0095 and the Smart Passing registers. The authority split is consistent, but eight closure seams remain documented in `Cyrastra_SmartPassing_ABI_Place_IR_Cross_Spec_Audit_2026-12-23.md`. Next work is to close upstream source authorities and owner choices before defining the package API or adding a CMake target. The accepted internal bundled package architecture is unchanged. Progress remains 10%.


## 2026-12-23 — Compiler pipeline and build architecture audit

The new `Cyrastra_Compiler_Pipeline_Build_Architecture_Audit_2026-12-23.md` reconciles the actual repository with the planned compiler stages. Keep Stage 0 infrastructure distinct from source compilation. Preserve the gated sequence: approved source authority → frontend → typed logical IR/verifiers → ABI/LLVM lowering → object/link path → user-facing build UX → incremental cache. Add a small independent CMake test-option cleanup; resolve vcpkg dependency reproducibility and host CI policy deliberately. The existing build/ and .cyrastra/dev-build/ arrangement is bootstrap evidence only, not completion of the future project artifact/cache contract. Progress remains 10%.


### 2026-12-23 — Stage 0 CMake maintenance

The CMake test-option seam identified in the Pipeline & Build Architecture audit was corrected in develop commit `cd0df10`. The unit-test dependency/target/discovery block now follows both `CYRASTRA_BUILD_TESTS` and CTest `BUILD_TESTING`. Await CI verification; this does not change the compiler milestone or source implementation gates.

## 2026-12-23 — Stage 0 session infrastructure follow-up

The [Compilation Session & Frontend Infrastructure Audit](Cyrastra_Compilation_Session_Frontend_Infrastructure_Audit_2026-12-23.md) records current ownership strengths and the next infrastructure boundaries. Preserve the non-movable session/invocation lifetime model and manager-qualified SourceIds. Do not equate FrontendInvocation with a module or infer multi-file compilation from SourceManager storage. Before parallel/incremental frontend work, close source snapshot/revision and evidence freshness contracts; before diagnostic expansion, close GA-16 producer/provenance/order/recovery policy. Treat session mutation as single-owner/single-threaded until a concurrency contract exists. The Stage 0 driver newline correction is committed and awaits CI. No lexer/parser/semantic implementation is authorized by this audit; Gate A/B remain Open.

## 2026-12-23 — AST and identifier infrastructure checkpoint

The new [AST, NameTable & Arena Infrastructure Audit](Cyrastra_AST_NameTable_Arena_Infrastructure_Audit_2026-12-23.md) confirms the generic AST graph and name interning foundations are tested, but not a typed Cyrastra AST or name resolver. Preserve context-qualified AST IDs and table-qualified NameIds; do not conflate interned spelling identity with SymbolId/declaration identity. The generic graph permits shared children and verifies acyclicity, not grammar-specific child roles/cardinality or strict tree structure. The Arena's trivial-destruction restriction remains intentional until node ownership is specified. Resolve identifier encoding/equivalence and empty-name behavior through source authority; benchmark NameTable before optimizing lookup. Typed AST/frontend work remains gated by AUTH-01 and Gate A/B. Stage 0 #126 passed 58/58 tests.

## 2026-12-23 — Source lifecycle and diagnostics checkpoint

The [Source Lifecycle & Diagnostics Revalidation Audit](Cyrastra_SourceLifecycle_Diagnostics_Revalidation_Audit_2026-12-23.md) confirms the current synchronous ownership model is sound in inspected paths, but invocation state is not bound to a frozen source snapshot. Source-set revision, diagnostic lifetime beyond the session, reset/reuse and incremental invalidation must be closed through the existing snapshot and diagnostic authorities before APIs or tests are added. Keep Stage 0 single-owner/single-threaded; do not infer module compilation from multiple stored files. No immediate code change; Gate A/B remain Open and compiler progress remains 10%.

## 2026-12-23 — Source coordinate checkpoint

The [SourceSpan & Byte-Coordinate Boundary Audit](Cyrastra_SourceSpan_ByteCoordinates_Boundary_Audit_2026-12-23.md) found no span arithmetic defect. Stage 0 uses byte offsets and LF-based line indexing; source encoding, accepted newline forms, display columns and diagnostic rendering remain authority-level work. Keep storage coordinates separate from editor/terminal presentation. The checked-slice API ambiguity is documented; no speculative API change was made. Gate A/B remain Open; compiler progress remains 10%.


### Diagnostic subsystem readiness audit — 2026-12-23

Added [Diagnostic Subsystem Implementation Audit](Cyrastra_Diagnostic_Subsystem_Implementation_Audit_2026-12-23.md). Current Stage 0 diagnostics are storage infrastructure, not a complete compiler diagnostic protocol: stable code registry, producer/phase/snapshot provenance, deterministic cross-producer ordering, related locations, recovery/cascade policy, emission gating and source renderer remain unimplemented. GA-16 must close these contracts before Lexer/Parser and semantic diagnostic producers are introduced. No language rule or owner decision was inferred; compiler milestone progress remains 1/10 (10%).


### Diagnostic boundary test refinement — 2026-12-23

Added tests for direct diagnostic rejection of reversed spans and acceptance of a zero-length EOF span in an empty source. Foreign-source and out-of-range rejection were already covered. This strengthens the Stage 0 session boundary without deciding language-level diagnostic policy. Awaiting Stage 0 CI; no compiler milestone change.


### SourceManager readiness audit — 2026-12-23

Added [SourceManager Identity & Source Registration Audit](Cyrastra_SourceManager_Identity_Registration_Audit_2026-12-23.md). Before project imports or multi-file name resolution, the source loader/project layer must define canonical path identity, duplicate physical-file handling, encoding, and source-set snapshot membership. SourceManager currently stores immutable in-memory byte strings under manager-qualified IDs; it is not a filesystem loader or module database. Concurrency remains uncontracted. No source-language policy or implementation authorization inferred.
\n\n## 2026-12-23 — CompilationSession / FrontendInvocation boundary\n\nThe [CompilationSession / FrontendInvocation Boundary Audit](Cyrastra_CompilationSession_Invocation_Boundary_Audit_2026-12-23.md) distinguishes current Stage 0 storage from future project compilation. An invocation currently owns only a generic AST and NameTable while borrowing the session's live source manager; it has no stable identity or source membership. Diagnostics are shared and unattributed. Before multi-file semantics, parallelism or incremental reuse, close module/source membership, snapshot/revision, SymbolId ownership, diagnostic producer provenance and lifecycle/invalidation contracts. Do not add a guessed freeze flag, InvocationId or reset API. Gate A/B remain Open; progress remains 10%.\n\n\n## 2026-12-23 — Project Context / Module / Build boundary\n\nThe [Project Context, Module & Build Boundary Audit](Cyrastra_ProjectContext_Module_BuildBoundary_Audit_2026-12-23.md) establishes the next architecture dependencies without approving APIs. Project discovery, manifest/package resolution and build graph belong above CompilationSession; source loading, module/import semantics, compiler snapshots and compilation-unit identity are distinct responsibilities. Project dependency edges must not be conflated with language import or call graphs. First close CYR-DOC-0007, source module authority and CYR-DOC-0086 snapshot/unit contracts; then implement a clean build path. Incremental cache follows only after complete dependency records and invalidation are testable. Preserve final outputs under build/ and compiler-private state under .cyrastra/. Gate A/B remain Open; progress remains 10%.\n\n\n## 2026-12-23 — CYR-DOC-0007 / CYR-DOC-0086 source and authority audit\n\nAdded [CYR-DOC-0007 / CYR-DOC-0086 Project-Build & Compiler-Context Cross-Specification Audit](Cyrastra_CYR0007_CYR0086_ProjectBuild_Context_CrossSpec_Audit_2026-12-23.md). The complete CYR-DOC-0007 v0.1 text was not present as a standalone file in the inspected develop tree; the registry classifies it Unverified. Its package/build ownership is currently a registry/0086 role assignment, not a clause-verified authority. CYR-DOC-0086 v0.2 is a Draft / Proposed new edition with 28 Open SESSION decisions. XSP-01…XSP-09 require clarification of project vs module boundaries, graph kinds, build cache vs semantic reuse, toolchain/ABI and artifact ownership, snapshot completeness, unit mapping and multi-project isolation. Next: locate/authenticate 0007 or obtain explicit owner authorization for a new edition; reconcile 0059/0064/0065/0066/0067 and compile-time module authority; only then amend 0086. No API or implementation authorized; Gate A/B remain Open and progress remains 10%.\n\n\n## 2026-12-23 — Build Cache / Orchestration / Reproducibility / Toolchain / SDK audit\n\nAdded [Build Cache, Orchestration, Reproducibility, Toolchain & SDK Boundary Audit](Cyrastra_BuildCache_Orchestration_Reproducibility_Toolchain_SDK_Audit_2026-12-23.md). CYR-DOC-0059/0064/0065/0066/0067 originals remain Unverified and absent as standalone files in the inspected tree. Their registry/recovery roles are provisional, not clause-verified authority. Before implementation, recover/authenticate sources or obtain owner approval for new editions. Keep build task scheduling distinct from semantic fact validity; separate reproducible compiler outputs from byte-identical final artifacts; bind full toolchain/SDK/sysroot identity; deliver a correct clean one-target build before local incremental cache; consider remote cache only after trust/isolation policy. Current Stage 0 and COFF CI do not prove Cyrastra source compilation. No API or implementation authorized; Gate A/B remain Open and progress remains 10%.\n\n\n## 2026-12-23 — Workspace / Module System / Runtime Reflection audit\n\nAdded [Workspace, Module System & Runtime Reflection Boundary Audit](Cyrastra_Workspace_ModuleSystem_RuntimeReflection_Boundary_Audit_2026-12-23.md). CYR-DOC-0063 and CYR-DOC-0101 originals are Unverified and absent as standalone files in the inspected tree; adjacent linker/loader/runtime authorities 0060/0061/0062 and 0097–0100 are also Unverified. Do not infer source import semantics from a title mentioning module system and runtime reflection. Close workspace/project/package identity separately from source module/import/visibility; keep linker symbols, runtime load graph and reflection metadata distinct. Resolve the actual compile-time module authority before any module implementation. No implementation authorized; Gate A/B remain Open and progress remains 10%.\n

## 2026-12-23 — Type Inference / Generics / Traits / Monomorphization audit

Added [Type Inference, Generics, Traits & Monomorphization Integrated Closure Audit](Cyrastra_TypeInference_Generics_Traits_Monomorphization_Integrated_Audit_2026-12-23.md). The available 0102–0104 archive-derived proposals are not approved language authorities; 0073 and 0077–0082 and source grammar/type/ABI documents remain Unverified. A concrete draft discrepancy exists in where-clause placement. Before implementation, close source type equality and grammar, then trait inventory/coherence and stable impl identity, then inference/constraint solving and projection normalization, then generic body checking/GAT/object-safety, followed by monomorphized instance identity, recursion budgets, export/ABI and cache invalidation. Do not introduce speculative type solver, trait resolver or monomorphization targets. AUTH-01 and Gate A/B remain Open; progress remains 10%.


## 2026-12-23 — Trait Implementation / Coherence / Supertraits audit

Added [Trait Implementation, Coherence & Supertrait Closure Audit](Cyrastra_TraitImplementation_Coherence_Supertraits_Audit_2026-12-23.md). The surviving archive summaries suggest package-local orphan checking, conservative overlap rejection and no impl specialization for v1.0, while blanket, negative and auto-trait behavior remain unresolved. Supertrait summaries mention transitive requirements, method/default conflicts, associated-item compatibility and object upcasting. Full §19/§20 text is unavailable in the inspected repository, and CYR-DOC-0081/0082 remain Unverified. Before implementation, close package/type identity, impl inventory, overlap relation, supertrait obligations, method/associated-item resolution, trait object ABI and incremental invalidation. No source rule or compiler implementation is authorized; AUTH-01 and Gate A/B remain Open; progress remains 10%.


## 2026-12-23 — Trait Objects / Dynamic Dispatch / Object Safety audit

Added [Trait Objects, Dynamic Dispatch, Object Safety & ABI Closure Audit](Cyrastra_TraitObjects_DynamicDispatch_ObjectSafety_ABI_Audit_2026-12-23.md). Available evidence is limited: 0103 proposes fixed associated-type bindings for trait objects and a conservative GAT object-safety default; 0084/0088/0095 v0.2 preserve semantic facts and distinguish physical indirection from source ownership, but do not define a trait-object model. CYR-DOC-0080 and source ABI/lifetime authorities remain Unverified. Before implementation, close object syntax/safety, method set, ownership/lifetime/Drop, VTable identity/layout, fat-pointer/metadata representation, supertrait upcast, static/dynamic dispatch policy, FFI and incremental invalidation. No VTable or dynamic dispatch implementation is authorized; AUTH-01 and Gate A/B remain Open; progress remains 10%.


## 2026-12-23 — Methods / Receivers / Dispatch audit

Added [Methods, Receivers & Dispatch Closure Audit](Cyrastra_Methods_Receivers_Dispatch_Closure_Audit_2026-12-23.md). The surviving archive §36 describes deterministic Trait / Overload Resolution but does not specify lookup precedence, receiver syntax/adjustment, conversion ranking or accepted overload policy; these are explicitly incompletely formalized. CYR-DOC-0078/0079 and related source authorities remain Unverified. Before implementation, close method grammar and identity, constructor boundary, receiver ownership/Place rules, inherent/trait candidate collection, generic inference, conversion ranking, defaults/ambiguity, static/dynamic dispatch, ABI, effects and invalidation. No method resolver or receiver API is authorized; AUTH-01 and Gate A/B remain Open; progress remains 10%.


## 2026-12-23 — Constructors / Initialization Semantics audit

Added [Constructors & Initialization Semantics Closure Audit](Cyrastra_Constructors_Initialization_Semantics_Closure_Audit_2026-12-23.md). CYR-DOC-0078 original remains Unverified. Surviving ownership summaries identify Move/reinitialization, partial initialization/Move, Drop order, panic/unwind cleanup, Pin and self-referential initialization as unresolved topics; they do not supply complete normative rules. Before implementation, close constructor grammar and lookup, field identity/completeness/evaluation order, initialization state machine, partial construction, Move/Copy, Drop and exceptional cleanup, publication, Pin/GC/FFI and ABI preservation. 0083/0094/0095 v0.2 do not replace missing source authorities. P1-01 Place/Drop non-applicability remains unproven; no constructor or initialization implementation is authorized. AUTH-01 and Gate A/B remain Open; progress remains 10%.


## 2026-12-23 — Nominal Types / Aggregates / Layout audit

Added [Nominal Types, Aggregates & Layout Closure Audit](Cyrastra_Nominal_Types_Aggregates_Layout_Closure_Audit_2026-12-23.md). Source authorities 0025/0076/0077 remain Unverified. The IR 0094 v0.2 draft deliberately does not define the source Struct/Class/Object model and leaves aggregate inventory, field order/offset/packing, enum/niche, union/overlap, zero-sized/dynamic-size and class/object representation open. 0083 v0.2 requires layout evidence for field disjointness and leaves partial Move eligibility open. Before implementation, close source type identity, aggregate kind inventory, nominal/structural equality, field identity and visibility, source representation, initialization, Place/overlap/Drop, pointer provenance, generic instantiation and target layout environment. No type registry, aggregate layout engine or object model implementation is authorized. AUTH-01 and Gate A/B remain Open; progress remains 10%.


## 2026-12-23 — Ownership / Borrowing / Lifetime / Memory integration audit

Added [Ownership, Borrowing, Lifetime & Memory Integration Closure Audit](Cyrastra_Ownership_Borrowing_Lifetime_Memory_Integration_Closure_Audit_2026-12-23.md). Source authorities 0027/0050/0051/0076 remain Unverified; 0074/0083/0090 v0.2 are Draft/Proposed representation/strategy contracts, not source-semantic replacements. Key closure dependencies: Move/Copy and Place identity; CFG lifetime/borrow inference; alias and reborrow; initialization/partial Move/Drop; exceptional cleanup; provenance/unsafe; Managed/GC roots and relocation; Pin; Task/async/Send/Sync; FFI retention; Smart Passing/ABI preservation and evidence invalidation. The P1-01 Place/ownership/Drop non-applicability proof remains unestablished. Do not implement ownership or memory passes before source-authority and Gate A/B closure. AUTH-01 and Gate A/B remain Open; progress remains 10%.


## 2026-12-23 — Runtime / GC / Allocator / Roots / Safepoints audit

Added [Runtime, GC, Allocator, Roots & Safepoints Architecture Audit](Cyrastra_Runtime_GC_Allocator_Roots_Safepoints_Architecture_Audit_2026-12-23.md). Preserve staged runtime plan: R0 process contract and R1 sequential runtime first; R2 Managed/GC is conditional on Managed<T> entering the approved source subset; R3 concurrency, R4 async and R5 external integration follow their own semantic gates. Stage 0 Arena is compiler-internal and must not be conflated with a runtime allocator. Before R2, close root ownership, safepoint taxonomy, exact machine root maps, metadata invalidation, object identity, initialization/publication, reclamation/finalization, relocation/Pin/provenance, Task/TLS/FFI roots and runtime-domain isolation. No collector or heap topology selected. Runtime source authorities remain Unverified/Partial; root and safepoint proposals remain Proposed. AUTH-01 and Gate A/B remain Open; progress remains 10%.


## 2026-12-23 — Concurrency / Threads / Tasks / Synchronization audit

Added [Concurrency, Threads, Tasks & Synchronization Architecture Audit](Cyrastra_Concurrency_Threads_Tasks_Synchronization_Architecture_Audit_2026-12-23.md). Do not choose work stealing, queue topology or worker counts before Task lifecycle, Send/Sync, memory ordering, cancellation, TaskGroup and shutdown contracts are approved. Preserve semantic boundaries among Task, OS Thread, Scheduler, Executor, ThreadPool and Event Loop. Before concurrency implementation, close 0028/0029, 0035–0040 and related ownership/runtime/FFI contracts; before async I/O, close CYR-DOC-0106 AIO decisions. AtomicShared reference-count coordination must not be described as making the referent thread-safe. First executable may remain sequential only with an enforced source capability profile excluding unsupported concurrency. AUTH-01 and Gate A/B remain Open; progress remains 10%.


## 2026-12-23 — Runtime Lifecycle / Process ABI / Executable Model audit

Added [Runtime Lifecycle, Process ABI, Bootstrap & Executable Model Audit](Cyrastra_Runtime_Lifecycle_Process_ABI_Bootstrap_Executable_Model_Audit_2026-12-23.md). Preserve the distinction between Stage 0 C++ compiler-driver entry, Windows process entry, Runtime bootstrap and Cyrastra source-level main. The accepted Windows x86-64 / Microsoft x64 ABI family does not settle Cyrastra Runtime ABI, source main signature, CRT/startup object, linker, SDK or deployment baseline. Current COFF fixtures prove object-level LLVM behavior only, not a linked/runnable Cyrastra program. R0/R1 must define process startup, minimal Runtime services, argument/environment policy if exposed, normal/failure exit, deterministic cleanup and atomic artifact publication. Defer loader/plugins, GC, concurrency, async and multi-instance hosting unless explicitly admitted. No runtime/startup implementation is authorized; AUTH-01 and Gate A/B remain Open; progress remains 10%.


## 2026-12-23 — Linker / Object Model / Artifact Metadata audit

Added [Linker, Object Model & Artifact Metadata Architecture Audit](Cyrastra_Linker_ObjectModel_ArtifactMetadata_Architecture_Audit_2026-12-23.md). Keep source declaration identity, compiler Symbol ID, IR entity ID, external linkage name, target profile, toolchain identity, Build ID and Artifact ID distinct. Existing COFF CI covers hand-authored LLVM IR object emission and inspection only; no Cyrastra object generation or executable linking exists. The first linker milestone must close source symbol/linkage and ABI authorities, supported relocation corpus, Runtime ABI/startup, target/toolchain identity and a deterministic link graph. Compare lld-link and link.exe only against the same compiler-produced objects/runtime fixture. Minimal metadata and atomic output publication are required for a trustworthy executable; LTO, DLLs, PDB, dynamic loader, remote cache, signing and hot reload may be deferred. AUTH-01 and Gate A/B remain Open; progress remains 10%.


## 2026-12-23 — FFI / ABI / Ownership / Callback / Bridge cross-specification audit

Added [FFI ABI, Ownership, Callback & Bridge Cross-Specification Audit](Cyrastra_FFI_ABI_Ownership_Callback_Bridge_CrossSpec_Audit_2026-12-23.md). FFI is a cross-layer contract spanning source semantics, internal Runtime ABI, selected public foreign ABI, platform ABI, ownership/allocator domains, errors, callbacks, threads and module lifecycle. The Microsoft x64 target decision does not approve C or C++ interop. A C-compatible profile is only a candidate, not an accepted default. Keep the first R0/R1 executable free of public FFI if possible; later stage direct calls, opaque ownership handles, callbacks, foreign-thread attachment and per-language bridges independently. Do not admit Managed<T>, Task, callbacks or foreign-thread entry across FFI until their ownership, roots, quiescence and runtime contracts are closed. No implementation authorized; AUTH-01 and Gate A/B remain Open; progress remains 10%.


## 2026-12-23 — Standard Library / Core Library / Runtime API audit

Added [Standard Library, Core Library & Runtime API Architecture Audit](Cyrastra_StandardLibrary_Core_Runtime_API_Architecture_Audit_2026-12-23.md). Establish the dependency direction: language primitives → pure Core Library → memory/ownership support → platform/system APIs → data/format libraries → async/concurrency → interop. This is a proposed architecture, not approved module/API naming. String/UTF-8, bytes, numeric semantics, Result/error, generic collections/iterators, allocator, Drop, filesystem/path, process/environment, time/math, formatting/logging and serialization contracts must close before their APIs stabilize. JSON/CSV are planned capabilities, not implemented support. The first R0/R1 executable should use only its required capability manifest and need not block on broad Standard Library, networking, async I/O, GC, FFI or plugins. No library/runtime implementation authorized; AUTH-01 and Gate A/B remain Open; progress remains 10%.


## 2026-12-23 — Stage 0 Testing / CI / Fuzzing / Sanitizer / Conformance audit

Added [Stage 0 Testing, CI, Fuzzing, Sanitizer & Conformance Evidence Audit](Cyrastra_Stage0_Testing_CI_Fuzzing_Sanitizer_Conformance_Audit_2026-12-23.md). Exact current inventory is 56 GoogleTest unit cases + 2 CLI + 1 LLVM C++ link-smoke = 59 CTest cases. The COFF workflow tests hand-authored LLVM IR; docs CI checks local Markdown links only. Recorded QA-CI, QA-LANG, QA-HARD, QA-PERF and QA-REL findings and a dependency-aware remediation sequence. No language compiler/conformance corpus, fuzz/sanitizer, benchmark or release pipeline is claimed. No code, owner decision or gate status changed; progress remains 1/10 (10%).


## 2026-12-23 — CTest labels

Added CTest labels for the existing test layers: `unit`, `cli`, and `toolchain;llvm-link`. This is a Stage 0 test-harness improvement only; it does not add language conformance tests or change compiler behavior. Verification is pending.

## 2026-12-23 — CMake test-option matrix

Added a configure-only CI matrix for the three disabled combinations of `CYRASTRA_BUILD_TESTS` and `BUILD_TESTING`. The script verifies zero CTest registrations and no GoogleTest fetch in each configuration. This improves Stage 0 build-system regression coverage without changing compiler behavior.

## 2026-12-23 — Windows toolchain inventory

Stage 0 CI now records actual Visual Studio/MSVC compiler and linker versions, installed Windows SDK versions, CMake/CTest and vcpkg package state. This improves build reproducibility evidence without selecting or enforcing proposed toolchain pins.

### Windows toolchain inventory correction — 2026-12-23

The first inventory CI attempt discovered Visual Studio/MSVC versions but failed in the `cl.exe /Bv` nested shell invocation before CMake configuration. Replaced that query with direct executable path resolution and PE version metadata for `cl.exe` and `link.exe`. This fixes the diagnostic mechanism; Stage 0 verification is pending.

## 2026-12-23 — Resolved CMake configuration capture

Added a CI step to record resolved CMake generator, Windows SDK selection, compiler identity, vcpkg triplets/manifest mode and LLVM package path from CMakeCache. This supplements the installed-toolchain inventory without pinning versions.

## 2026-12-24 — CMake configuration inventory correction

Corrected the resolved CMake configuration capture script after the first run exposed a PowerShell cache parsing/exit-state defect. This was an evidence collection failure after successful configure, not a C++ build failure. Verification is pending.

## 2026-12-24 — vcpkg reproducibility assessment

Assessed manifest mode with a pinned registry baseline as the preferred candidate for project-owned dependency declaration and version resolution. Next: prove the candidate in isolated CI while retaining the current classic-mode path. Tool executable, baseline, triplet, MSVC, SDK, CMake and LLVM remain distinct identities; no pins or manifest were adopted.

## 2026-12-24 — Visual Studio generator metadata inventory correction

Stage 0 CI passed 59/59 tests on commit `bcb3c9ce`. Follow-up log review found that the CMake inventory script was looking for compiler metadata in flat paths that the Visual Studio generator does not use. Updated the script to search nested CMakeFiles metadata and generated project XML for SDK/toolset settings. This is diagnostic-only; a fresh Stage 0 run must verify it.


## 2026-12-24 — Stage 0 CI revalidation

The latest `develop` commit `b6b0f8d2baacddc69e6691d3c987ad4559412e79` passed Stage 0 push workflow run #134 (`51439869590`). The corrected Visual Studio generator inventory step completed successfully alongside CMake configuration capture, the disabled-test-option matrix, compiler/unit-test/LLVM-link-smoke build, CTest suite and driver smoke test. Documentation checks also passed (run `51439869556`). This is bootstrap-infrastructure evidence only; it does not change the 1/10 compiler milestone, authorize Lexer/Parser work, or close Gate A/B.


## 2026-12-24 — Isolated vcpkg manifest-mode CI experiment

Added `.github/workflows/vcpkg-manifest-experiment.yml` on `develop`. It is separate from the production Stage 0 workflow and tests manifest-mode resolution for only the existing direct dependencies `zlib` and `zstd`, while retaining the current classic-mode path unchanged. The experiment derives a baseline from the actual runner vcpkg checkout, verifies LLVM 23.1.7 by SHA-256 and GitHub attestation, configures two independent build/install directories under `.cyrastra/dev-build/manifest-experiment/`, runs the build and CTest in both, and compares resolved package inventories. This is a compatibility/repeatability experiment, not a pinned dependency policy or an accepted migration. CI run #1 was queued/in progress at documentation time; no result is claimed.


## 2026-12-24 — New P1-01 source authority (Path B)

The project owner selected Path B. Created CYR-SPEC-P1-01 v0.1.0 as a new versioned bounded source-language authority. It establishes provenance, status vocabulary, the proposed P1-01 scope, grammar/type/call/diagnostic blockers and Gate A exit criteria. This is not a recovery of historical source documents. GA-01…GA-16 remain individually Proposed/Open except previously accepted decisions; detailed GA-05 remains Open/blocking. Gate A/B remain Open. No Lexer/Parser implementation begins from assumed syntax. Compiler progress remains 1/10 (10%).


## 2026-12-24 — vcpkg manifest-mode experiment result

Workflow run [#51441937400](https://github.com/Astra753/Cyrastra/actions/runs/51441937400) completed successfully on Windows x64. Both isolated manifest-mode configure/build/CTest runs passed; package inventory comparison passed and reported identical resolved package versions/architectures. The workflow run used commit `e965b971d06ea0945dc2912e24d2e43b905eee71`, before the subsequent assertion-hardening commit `ca9172048862edf32eab56071346b9e6bab1da66`. Therefore the experiment demonstrates successful repeated manifest resolution/build/test on the tested runner, while the tightened zlib-presence assertion itself still lacks a run on the corrected workflow revision. This remains an isolated experiment: production classic-mode dependency setup is unchanged, and no manifest/baseline policy is adopted.


### P1-01 grammar candidate — 2026-12-24

Created [CYR-P1-01 Grammar Candidate v0.1.0](specifications/Cyrastra_P1_01_Grammar_Candidate_v0.1.0.md), a bounded EBNF and lexical/semantic proposal for review. It proposes ordinary functions, typed parameters, one return, parameter-reference arguments and direct calls. Every grammar/semantic clause remains Proposed; GA decisions remain individually open/proposed. This is a new Path B candidate, not recovered grammar. No lexer/parser implementation is authorized; compiler progress remains 1/10 (10%).


### GA-05 and grammar consistency work — 2026-12-24

Added a GA-05 closure worksheet and a grammar consistency audit. The worksheet separates already accepted ICP-1 premises from D01–D12 owner choices and Gate B proof obligations. The grammar audit found that optional empty parameter/argument lists conflict with the proposed return-expression-only, acyclic-call subset; it recommends non-empty lists unless a terminal value expression is approved. Namespace, forward-reference, lexical and call-effect rules also remain unresolved. These findings are proposals, not owner approvals. Gate A/B remain Open; compiler progress remains 1/10 (10%).


### Stage 0 frontend foundation code audit — 2026-12-24

Completed a code-level review of SourceFile/SourceManager, SourceSpan/SourceId, NameTable, generic AstContext/IDs, CompilationSession/FrontendInvocation, DiagnosticEngine, Arena, CLI, CMake and their unit tests. No release-blocking defect was identified in the intended Stage 0 usage paths. Follow-up findings: low-level DiagnosticEngine span reporting is unvalidated; direct AstContext construction does not validate source membership/range (the FrontendInvocation path does); generic AST verification allows shared DAG children and is not language-specific; byte-coordinate/Unicode policy remains open; thread confinement should be documented for all mutable session components. No code change or compiler milestone credit. Gate A/B remain Open; progress 1/10 (10%).


### Gate B cross-contract consistency audit — 2026-12-24

Added [P1-01 Gate B Cross-Contract Consistency Audit](audits/Cyrastra_P1_01_Gate_B_Cross_Contract_Consistency_Audit_v0.1.0.md). It finds the high-level separation between source semantics, logical IR, ABI classification, optional Smart Passing and LLVM lowering coherent, but identifies unresolved blockers: exact GA-05 Type contract; call effects/normal-return semantics; SP-031 result coverage; compiler-checkable Place/ownership/Drop non-applicability; ABI profile/toolchain fingerprinting; and ordered verifier responsibilities. It records that ABI classification is mandatory for physical calls while PPP remains optional/unselected. No Gate B decision or implementation is approved; Gate A/B remain Open and compiler progress remains 1/10 (10%).

### Progress record authority-path correction — 2026-12-24

Corrected the milestone-2 wording: Path B is selected and CYR-SPEC-P1-01 v0.1.0 is the new authority track. Historical source originals remain Unverified; this is distinct from the now-resolved authority-path choice. Detailed GA-05, grammar, call/effect, ownership proof and Gate B contracts remain open. No milestone credit.


### Gate B Minimal Contract Draft — 2026-12-24

Created [Cyrastra P1-01 Gate B Minimal Normative Contract Draft v0.1.0](specifications/Cyrastra_P1_01_Gate_B_Minimal_Normative_Contract_Draft_v0.1.0.md). It consolidates proposed responsibility boundaries for logical IR/SSA, types and signatures, direct calls/effects, termination, Place/ownership proof, mandatory ABI classification, optional Smart Passing, verifier phases and conformance evidence. It does not approve any decision ID, close Gate A/B, or authorize conforming frontend/IR implementation. Path B has already been selected; remaining work is to resolve detailed Gate A source semantics and owner decisions, not to choose the authority path again. Compiler progress remains 1/10 (10%).


### 7.3.2 Decision readiness reconciliation — 2026-12-24

A cross-register audit now reconciles Path B with the canonical Gate A/Gate B registers and the P1-01 Gate B minimal contract draft: `Cyrastra_P1_01_Gate_A_Gate_B_Decision_Readiness_Reconciliation_v0.1.0.md`. Path B is selected and establishes CYR-SPEC-P1-01 v0.1.0 as a new authority track; historical source originals remain Unverified. Detailed GA-05 remains Open / blocking. GA-06/07/08/09/13, the empty-parameter/argument grammar consistency issue, Place/ownership proof, ABI profile, PPP-vs-ABI-only and SP-031 remain unresolved. The next work is owner-decision readiness and evidence closure, not frontend implementation. Gate A/B remain Open.


### 7.3.3 Gate A owner resolution packet — 2026-12-24

Created `Cyrastra_P1_01_Gate_A_Owner_Resolution_Packet_Batch_1_v0.1.0.md`. It converts the detailed GA-05 D01–D12 worksheet and call/return audits into one coherent review package. Proposed defaults include one canonical signed-64-bit mathematical value type, no aliases/conversions, immutable by-value parameters/results, direct same-unit calls with parameter-reference arguments, whole-file declaration collection, cycle rejection, one return and a closed no-locals/no-operators/no-control-flow subset. It also exposes two unresolved contract points: empty parameter/argument lists have no terminal value producer, and acyclicity does not prove normal return without an explicit call-effect contract. All items remain Proposed/Open; no owner decision or gate status changed.


### 7.3.4 Gate B owner resolution packet — 2026-12-24

Created [Cyrastra P1-01 Gate B Owner Resolution Packet, Batch 1](specifications/Cyrastra_P1_01_Gate_B_Owner_Resolution_Packet_Batch_1_v0.1.0.md). The packet maps exact decision groups to their canonical owners across IR, TYPE, CFG, PLACE, ABI and Smart Passing. It preserves unresolved states and records bounded recommendations plus closure evidence. Critical invariants include distinct source/IR/LLVM/ABI identity domains, separate call/effect/normal-return facts, explicit exit kinds, evidence-based Place/ownership applicability, mandatory ABI classification, and unresolved PPP-vs-ABI-only/SP-031 scope. No owner decision was approved; Gate A/B remain Open. Compiler progress remains 1/10 (10%).


### 7.3.5 P1-01 conformance fixture matrix — 2026-12-24

Created [Cyrastra P1-01 Conformance Fixture Matrix v0.1.0](specifications/Cyrastra_P1_01_Conformance_Fixture_Matrix_v0.1.0.md). It maps lexical/parser, semantic, IR/SSA, CFG/effects, Place/ownership, ABI, Smart Passing and cross-layer scenarios to exact decision dependencies and expected outcomes. Fixture lifecycle explicitly separates Proposed, Blocked, Ready-for-implementation, Implemented and Passing. All current entries remain Blocked pending owner decisions; this is a test-design document, not a test suite. Stage 0 CI remains infrastructure-only. Gate A/B remain Open and compiler progress remains 1/10 (10%).
## 7.4 Implementation Readiness Audit — 2026-12-24

The current `develop` tree now has a code-backed [P1-01 Implementation Readiness Audit](audits/Cyrastra_P1_01_Implementation_Readiness_Audit_v0.1.0.md). The audit confirms that the C++20 Stage 0 foundation is reusable: immutable source storage, session-qualified source IDs, byte spans, compilation sessions, invocation-local generic AST/name storage, diagnostics transport, and unit/integration test harness.

It also confirms that these components are not a Cyrastra frontend. The driver supports only help/version behavior; there is no conforming lexer/parser, language-specific AST, declaration resolver, type checker, Cyrastra IR producer/verifier, or source-to-object/executable pipeline. Existing LLVM smoke/hand-authored IR fixtures remain toolchain evidence only.

**Next critical path:**
1. Close the minimum Gate A lexical/grammar/name-resolution decisions required by the bounded source subset.
2. Close the minimum Gate B type/signature/call/CFG/Place/IR/ABI decisions required by that same subset.
3. Preserve the existing support library and implement source loading/coordinate mapping, then lexer, parser/AST, semantic analysis, Cyrastra IR, ABI classification and LLVM lowering in separately testable steps.
4. Define the entry/caller contract before claiming a standalone executable slice; the current bounded source proposal does not yet settle process entry semantics.

This is an implementation-readiness assessment, not an authorization to implement conforming language behavior. Gate A/B remain Open. Compiler progress remains 1/10 (10%); documentation and audit work do not count as implementation milestones.
## 7.5 Canonical decision register reconciliation — 2026-12-24

Added [Canonical Decision Register Reconciliation v0.1.0](audits/Cyrastra_P1_01_Canonical_Decision_Register_Reconciliation_v0.1.0.md). It found two historical Gate B crosswalk entries that still describe AUTH-01 as unselected. The later Gate B §8 and Gate A §17 already supersede those statements; a targeted note now makes that precedence explicit without rewriting historical chronology.

Current status is unchanged: Path B selected; historical source originals remain Unverified; ICP-1 Option A direction Accepted; detailed GA-05 remains Open / blocking; Gate A and Gate B remain Open. No Lexer/Parser or source-to-IR implementation is authorized. Next work remains decision closure, not parser coding.
## 7.6 Grammar candidate status reconciliation — 2026-12-24

Published [P1-01 Grammar Candidate v0.1.1](specifications/Cyrastra_P1_01_Grammar_Candidate_v0.1.1.md), superseding v0.1.0. The earlier candidate's semantic section was declarative while its unresolved section still listed the same decisions as open. Version 0.1.1 makes the status explicit: whole-file collection/forward calls (GA-07), cycle rejection (GA-08), parameter-only call arguments (GA-06), and one-return semantics (GA-09/GA-13) are proposals only, not implementation requirements.

It also clarifies that rejection families become normative only after owner approval and Gate A closure, and preserves the empty parameter/argument inconsistency recorded by GR-AUD-001. The corrected candidate does not approve syntax or authorize Lexer/Parser implementation.


## 7.7 Gate A decision dependency sequencing — 2026-12-24

Added the [P1-01 Gate A Decision Dependency and Sequencing Matrix](specifications/Cyrastra_P1_01_Gate_A_Decision_Dependency_and_Sequencing_Matrix_v0.1.0.md). It establishes the next review order without repeating Batch 1's option recommendations:

1. GA-14 stable symbol identity prerequisites.
2. Detailed GA-05 source Type and compiler-owned proof obligations.
3. Coupled GA-06/07/08 call target, argument domain, declaration order and recursion policy.
4. GA-09/10/13 result, return, effect, normal-return and CFG contract.
5. GA-11/12 explicit exclusion or expanded local/expression semantics.
6. GA-01…04 and GA-15 source/object policy clauses, followed by GA-16 and the full lexical contract.
7. Minimum Gate B logical IR/type, calls/effects/CFG, Place/ownership proof, ABI, Smart Passing and verifier closure.

This is a proposed dependency order, not owner approval. Any feature deferred from P1-01 must be explicitly excluded in the bounded authority and remain part of the wider Cyrastra roadmap where applicable. Gate A/B remain Open; compiler implementation progress remains 1/10 (10%).


## 7.8 Gate A owner review — Batch 2 — 2026-12-24

Added [P1-01 Gate A Owner Resolution Packet, Batch 2](specifications/Cyrastra_P1_01_Gate_A_Owner_Resolution_Packet_Batch_2_v0.1.0.md). It presents alternatives and consequences for GA-01/02/03/04/11/14/15 and the minimum GA-16 diagnostic boundary. The bounded recommendation is COFF-object-only, one source file, ordinary free functions, explicit annotations/exact Type identity, no locals, deterministic separate function/parameter namespaces with stable declaration IDs, and internal-only linkage. These remain recommendations, not approvals.

Next: reconcile owner dispositions only when explicitly supplied; meanwhile close evidence gaps for GA-05 and the coupled GA-06/07/08/09/10/13 package, then align Gate B contracts and exact lexical/grammar clauses. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.9 GA-05 closure proof obligations — 2026-12-24

Added [P1-01 GA-05 Closure Proof Obligations Matrix v0.1.0](specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.0.md). It decomposes D01–D12 into exact normative clause requirements, compiler-owned verification obligations, positive/negative conformance evidence and Gate B ownership. It makes explicit that no-Drop evidence is not a termination/effects proof; source Type identity, logical IR Type identity, LLVM carrier and ABI class are distinct; proof records must be snapshot-bound and invalidated when dependencies change; ABI classification precedes optional Smart Passing validation.

Next: reconcile the matrix against canonical Gate A/Gate B owner registers and close only the explicitly approved decisions. GA-05 remains Open/blocking; Gate A/B remain Open. No Lexer/Parser or source-to-IR implementation is authorized. Compiler implementation progress remains 1/10 (10%).


## 7.10 GA-05 cross-contract reconciliation — 2026-12-24

Published [P1-01 GA-05 Closure Proof Obligations Matrix v0.1.1](specifications/Cyrastra_P1_01_GA05_Closure_Proof_Obligations_Matrix_v0.1.1.md), superseding v0.1.0. The reconciliation separates ordinary call-result extraction/callee ABI return placement (ABI lowering) from SP-031 (Smart Passing at non-call transfer boundaries). It also records the unresolved sole producer for PlaceNonApplicability (profile-conformance analysis vs Place/ownership analysis) and prohibits implicit ABI-only fallback when PPP is unavailable or invalid.

Next: owner resolution of GA-05 proof criteria and the coupled Gate B evidence producer/PPP route decisions, followed by source/IR/ABI/Place/CFG contract alignment. No decision was approved by this audit. GA-05 remains Open/blocking; Gate A/B remain Open; compiler implementation progress remains 1/10 (10%).


## 7.11 Gate B evidence producer authority reconciliation — 2026-12-25

Added [Gate B Evidence Producer Authority Matrix](Cyrastra_Gate_B_Evidence_Producer_Authority_Matrix_2026-12-25.md). It distinguishes semantic authority, fact producer, representation owner, lifecycle coordinator, boundary validator, preservation validator and consumer across the frontend/VLU/logical-IR/Smart-Passing/ABI pipeline.

The reconciliation preserves the existing ownership split: CYR-DOC-0086 owns snapshot/session identity; CYR-DOC-0085 coordinates frontend facts; source semantic analyses produce binding/type/call/CFG/effect/Place facts; CYR-DOC-0088 validates the frontend-to-IR handoff and lowering preservation; CYR-DOC-0092 owns post-IR analysis validity and preservation; CYR-DOC-0074 governs PPP validation; CYR-DOC-0095 owns ABI classification and ordinary physical call/result transport.

PlaceNonApplicability remains an explicit owner choice between profile-conformance analysis and Place/ownership analysis. CleanupNonApplicability is a separate unresolved proof family and cannot be inferred from PlaceNonApplicability. No owner decision or Gate A/B status changed. No producer API, VLU validator or compiler implementation is claimed. **Compiler implementation progress remains 1/10 (10%).**


## 7.12 Evidence producer authority — conformance coverage reconciliation — 2026-12-25

Reconciled the Gate B Evidence Producer Authority Matrix against the P1-01 Conformance Fixture Matrix. Published Conformance Fixture Matrix v0.1.1: retained the original 84 IDs and added ten blocked cases for source-profile completeness, canonical SourceTypeId, effect-summary provenance, PlaceNonApplicability, independent CleanupNonApplicability, atomic VLU rejection, lowering dispositions, post-IR invalidation, PPP evidence validation and target ABI profile invalidation. Total: 94 proposed scenarios; zero executable/pass claims.

Published the [Evidence Producer Authority / Conformance Fixture Coverage Audit](Cyrastra_P1_01_Evidence_Producer_Authority_Conformance_Fixture_Coverage_Audit_2026-12-25.md), mapping all 18 authority families and recording eight residual gaps: provenance completeness, source-CFG producer completeness, frontend dependency invalidation, diagnostic provenance, atomic publication/concurrency, evidence status distinctions, independent validator trust boundary and cleanup across exit kinds.

All added fixtures remain Blocked. Gate A/B and GA-05 statuses are unchanged. Compiler implementation progress remains 1/10 (10%).


## 7.13 Compilation snapshot identity and frontend dependency invalidation — 2026-12-25

Published the [Compilation Snapshot Identity & Frontend Dependency Invalidation Audit](Cyrastra_P1_01_Compilation_Snapshot_Identity_Frontend_Dependency_Invalidation_Audit_2026-12-25.md). It reconciles CYR-DOC-0085/0086/0088/0092 and separates canonical snapshot identity, source-unit/content revision, semantic-subject IDs, immutable producer-result identity and target-context identity.

The proposed mutation matrix distinguishes source/profile, declaration/binding, type, call/CFG/effect, Place/ownership, provenance, producer-schema and target-only changes. It requires transitive dependency freshness, rejection of mixed-snapshot VLU closure, conservative invalidation when impact is unknown, and explicit proof for preservation. Target-only changes invalidate target-dependent PPP/ABI/physical-lowering results without gratuitously invalidating target-independent source semantic facts.

Updated the conformance matrix to v0.1.2, preserving all 94 previous fixture IDs and adding P1-VER-011. Total: 95 proposed scenarios; all remain Blocked. No hash algorithm, cache key, dependency schema, ID encoding, API or invalidation implementation was selected. SESSION/FRONT/VLU/LOWER/OPT decisions remain Open; Gate A/B remain Open; compiler implementation progress remains 1/10 (10%).


## 7.14 Frontend transactional publication and cyclic analysis safety — 2026-12-25

Published the [Frontend Transactional Publication & Cyclic Analysis Safety Audit](Cyrastra_P1_01_Frontend_Transactional_Publication_Cyclic_Analysis_Safety_Audit_2026-12-25.md). It distinguishes an acyclic dependency DAG from admitted/unresolved SCCs, and producer-private candidates from validated and atomically published evidence. It sets candidate invariants for no partial visibility, generation-consistent dependency closure, stale-writer rejection, fail-closed cancellation/failure, immutable publication, consistent invalidation visibility and snapshot-pinned VLU reads.

The audit maps type/trait inference, call/effect, CFG/ownership, normalization/fact and incremental-cache cycles without selecting a universal fixed-point algorithm. It requires each admitted cycle to have an owner-defined domain, producer set, convergence/completion criterion, resource boundary, failure semantics and publication condition. Four fixtures were added in matrix v0.1.3: P1-VER-012/013 and P1-CFG-011/012. Total 99 proposed scenarios, all Blocked.

No transaction mechanism, lock, scheduler, SCC implementation, worklist, fixed-point domain, iteration bound, API or storage schema was selected. FRONT/SESSION/VLU/LOWER/OPT decisions remain Open; Gate A/B remain Open; compiler implementation progress remains 1/10 (10%).


## 7.15 Semantic producer contract closure audit — 2026-12-25

Published the [P1-01 Semantic Producer Contract Closure Audit](Cyrastra_P1_01_Semantic_Producer_Contract_Closure_Audit_2026-12-25.md), reviewing six producer families and their authority, inputs, outputs, completeness, failure states, freshness and consumer boundaries.

The audit separates declaration/binding, source typing/selected operations, call graph/effects/normal-return, source CFG, Place/ownership and source-profile conformance. It emphasizes that call graph completeness, effect summaries and normal-return proofs are distinct; source CFG is not IR CFG; Profile Conformance is not a Place/ownership or cleanup proof; PlaceNonApplicability and CleanupNonApplicability remain separate. GA-05 remains the hard source-type blocker, while GA-06/07/08/09/13 and PLACE decisions remain open.

Conformance Fixture Matrix v0.1.4 retains all 99 prior IDs and adds five producer-contract scenarios. Total 104 proposed scenarios, all Blocked. No producer API, pass ID, schema or implementation authorization was created. Gate A/B remain Open; compiler implementation progress remains 1/10 (10%).


## 7.16 GA-05 source type identity and value-preservation boundary — 2026-12-25

Published the [GA-05 Source Type Identity & Value-Preservation Boundary Audit](Cyrastra_P1_01_GA05_Source_Type_Identity_Value_Preservation_Boundary_Audit_2026-12-25.md). It reconciles source Type identity, logical IR Type identity, LLVM carrier representation and target ABI classification as distinct domains. It reviews D01–D05 and D10–D12, including identity scope/equality, signed-64 domain, representation observability, alias policy, legal positions, conversion rules, source-to-IR mapping and preservation obligations.

The audit finds directional consistency but no closed normative mapping or value-preservation relation. SourceTypeId allocation scope, exact Int64 domain, conversion/alias policy, and logical IR mapping remain open. CYR-DOC-0084 requires resolved types but leaves canonical identity open; CYR-DOC-0094 separates logical type/layout but leaves equality and primitive rules open; CYR-DOC-0088 requires type preservation but delegates exact mapping to CYR-DOC-0094; CYR-DOC-0095 owns physical ABI classification. No carrier or ABI class can define source semantics.

Conformance Fixture Matrix v0.1.5 retains 104 prior IDs and adds six scenarios. Total 110 proposed scenarios, all Blocked. GA-05 D01–D12, Gate A and Gate B remain Open. No SourceTypeId schema, type-checker API or lowering implementation authorized. Compiler implementation progress remains 1/10 (10%).


## 7.17 GA-05 D06–D09 transfer and ownership boundary — 2026-12-25

Published the [GA-05 D06–D09 Parameter, Argument, Result & Ownership Boundary Audit](Cyrastra_P1_01_GA05_D06_D09_Parameter_Argument_Result_Ownership_Boundary_Audit_2026-12-25.md). It distinguishes immutable logical parameter bindings from physical storage, logical by-value argument semantics from ABI transport, logical result provenance from physical ABI result extraction, and ownership/Drop absence from unrelated runtime cleanup.

The audit records that ParameterId is declaration identity rather than a register/stack location; exact call eligibility and ordered argument mapping remain coupled to GA-06/07/08; result provenance and normal-return/effect semantics remain coupled to GA-09/13; PlaceNonApplicability and CleanupNonApplicability are separate proof families with unresolved producer authority. No scalar LLVM carrier, ABI class, no-Drop claim or profile-conformance result can substitute for the required independent proofs.

Conformance Fixture Matrix v0.1.6 retains 110 IDs and adds six scenarios. Total 116 proposed scenarios, all Blocked. D06–D09 detailed wording/proof remains Open; Gate A/B remain Open. No call/type/ownership API or implementation authorized. Compiler implementation progress remains 1/10 (10%).


## 7.18 Integrated GA-06/07/08/09/13 owner-resolution packet — 2026-12-25

Published [Gate A Owner Resolution Packet, Batch 3](specifications/Cyrastra_P1_01_Gate_A_Owner_Resolution_Packet_Batch_3_v0.1.0.md). It presents three coherent owner-review bundles: (A) narrow acyclic normal-return-only profile; (B) nested call arguments with explicit evaluation sequencing; (C) recursion and/or broader control flow with explicit divergence/effect semantics. It formalizes the dependency order GA-07 + GA-14 → GA-08 → GA-06 → GA-09 → GA-13 and keeps GA-16 diagnostics downstream of semantic error classes.

The packet derives a conditional structural normal-return argument for Bundle A by induction over a complete acyclic call graph, but only if every premise is owner-approved and compiler-checked: exact closed body/argument forms, internal-only resolved calls, exact signatures, current callee evidence, and independent Place/ownership/cleanup proof. Acyclicity, one syntactic return, or no-Drop evidence alone remain insufficient. The packet also records the unresolved non-empty parameter/argument policy when no terminal literal/constant producer exists. All options remain Proposed; canonical GA statuses are unchanged.

Conformance Fixture Matrix v0.1.7 retains 116 prior IDs and adds eight blocked scenarios for argument domains, forward resolution, cycle completeness, normal-return proof and explicit effect/exit representation. Total 124; none implemented or passing. Gate A/B remain Open. No compiler implementation authorized; progress remains 1/10 (10%).


## 7.19 GA-14 identity and GA-16 diagnostic protocol — 2026-12-25

Published [Gate A Owner Resolution Packet, Batch 4](specifications/Cyrastra_P1_01_Gate_A_Owner_Resolution_Packet_Batch_4_v0.1.0.md). It distinguishes source spelling, source occurrence, AST node identity, SymbolId, CompilationSnapshotId and backend symbol. It proposes snapshot-local SymbolId for P1-01 while explicitly leaving owner, allocation scope, equality, invalidation and stale-handle rules open. It preserves the Batch 2 candidate namespace bundle but does not approve it.

For GA-16, the packet compares byte, Unicode scalar, UTF-16 and dual coordinate strategies; recommends canonical UTF-8 byte ranges plus explicit snapshot-bound display/editor conversion as a proposal; and identifies the minimum diagnostic contract: stable machine code, producer/phase/schema provenance, snapshot identity, deterministic ordering, recovery-state propagation and object-emission gating. CYR-DOC-0008 remains unrecovered/unverified; no public diagnostic code or severity policy is invented.

Conformance Fixture Matrix v0.1.8 retains 124 prior IDs and adds eight identity/diagnostic scenarios. Total 132; all Blocked. GA-14/16 remain Proposed; GA-07 Open; GA-15 Proposed; GA-05 Open/blocking; Gate A/B remain Open. No implementation authorized; progress remains 1/10 (10%).


## 7.20 Gate A Batch 1–4 cross-packet reconciliation — 2026-12-25

Completed [Gate A Owner Packets Batch 1–4 Cross-Packet Reconciliation Audit](audits/Cyrastra_P1_01_Gate_A_Owner_Packets_Batch_1_to_4_Cross_Reconciliation_Audit_v0.1.0.md). The four packets are mutually coherent when treated as non-binding proposals and read against the canonical Gate A register. One documentary discrepancy was found: Batch 2 v0.1.0 marked GA-16 Open while the canonical register marks it Proposed. Corrected in Batch 2 v0.1.1; v0.1.0 retained unchanged and superseded. Batch 3 has a minor dependency-list numbering gap. Other findings preserve key distinctions: snapshot-local SymbolId vs cross-revision identity; namespace policy vs lexical/Unicode policy; parameter-only vs nested-call argument alternatives; non-empty parameter restrictions remain unapproved; and the conditional normal-return proof is valid only for its closed profile and independent Place/Cleanup premises.

The audit maps all GA-01…GA-16 statuses to the canonical register and confirms that Path B is selected, ICP-1 Option A direction is Accepted, detailed GA-05 remains Open/blocking, Gate A/B remain Open. Conformance Fixture Matrix v0.1.8 has 132 unique scenarios, all Blocked; none implemented or passing. No new fixtures were needed for a documentation-only correction. No implementation authorized; progress remains 1/10 (10%).


## 7.21 AUTH-01 stale checklist reconciliation — 2026-12-25

A deeper scan found that the older Clause-Level Normative Edit Checklist still described AUTH-01 Path A/Path B as unselected and left the owner action unchecked, despite the 2026-12-24 Path B selection. Created checklist v0.2.0 with the correct state: Path B selected; CYR-SPEC-P1-01 v0.1.0 is the new bounded authority; historical originals remain Unverified. The old checklist remains unchanged and is superseded. Cross-packet audit v0.1.1 now includes finding DOC-GA-007 and the correction. This is status/documentation hygiene only; no source-language rule or gate status changed. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.22 P1-01 normative change package for owner review — 2026-12-25

Created [P1-01 Normative Change Package for Owner Review](specifications/Cyrastra_P1_01_Normative_Change_Package_v0.1.0.md). It maps the current CYR-SPEC-P1-01 clauses to GA-01…GA-16, supplies status-labelled candidate clause intents, reconciles the coupled GA-06/07/08/09/13 alternatives, distinguishes GA-05 D01–D12 accepted directions from unresolved details, maps Gate B ownership and traces the existing 132 fixtures. It explicitly does **not** create CYR-SPEC-P1-01 v0.2.0 or approve new language rules. The only accepted dispositions remain AUTH-01 Path B and the high-level ICP-1 Option A direction; detailed GA-05 remains Open/blocking; all other statuses remain as in the canonical register. All 132 fixtures remain Blocked. Gate A/B remain Open; no source frontend implementation authorized; progress remains 1/10 (10%).


## 7.23 GA-15 source-linkage fixture closure — 2026-12-25

The normative change-package review identified that GA-15 had no dedicated source-level visibility/linkage fixture. Added P1-SEM-030 in Conformance Fixture Matrix v0.1.9: a source declaration or annotation requests public/exported/external visibility or linkage; the expected rejection applies only if the owner approves GA-15's internal-only source contract. The fixture explicitly separates source visibility from LLVM/COFF object symbol representation. It remains Blocked. Updated Normative Change Package to v0.1.1, mapping GA-15 to P1-SEM-030 and updating the inventory to 133 unique scenarios, all Blocked. No GA-15 decision was approved, and no implementation was added. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.24 Consolidated Gate A Owner Decision Agenda — 2026-12-25

Published [Consolidated Gate A Owner Decision Agenda](specifications/Cyrastra_P1_01_Consolidated_Gate_A_Owner_Decision_Agenda_v0.1.0.md). It groups existing GA-01…GA-16 and LEX dependencies into six ordered stages: P1-01 boundary; names/identity and lexical prerequisites; GA-05 D01–D12; integrated calls/declarations/returns/effects; GA-16 diagnostics; and Gate A closure review. It preserves canonical statuses and distinguishes recommended options from owner-approved decisions. It explicitly treats GA-05 PlaceNonApplicability and CleanupNonApplicability as separate proof questions, and keeps normal-return evidence distinct from acyclicity/no-Drop. The agenda does not approve any decision, close Gate A/B or authorize implementation. Conformance Matrix v0.1.9 remains 133 unique scenarios, all Blocked. Compiler implementation progress remains 1/10 (10%).


## 7.25 Gate A closure simulation — source-to-COFF vertical slice — 2026-12-25

Completed a non-normative dependency-oriented simulation from source bytes through Windows x86-64 COFF object emission: snapshot/invocation, lex/parse, declaration collection, binding, typing, call graph, source CFG, effects/normal-return, independent Place/Cleanup evidence, profile conformance/VLU, source-to-IR lowering, logical IR verification, ABI classification and object emission. The audit confirms that a coherent narrow profile is possible only under a consistent owner-selected contract; it does not close Gate A/B or authorize implementation.

Key finding: the candidate EBNF permits empty parameter/argument lists, but the candidate return operand has no terminal producer other than a parameter reference or direct call. Under finite acyclic calls and exact arity, a zero-parameter call chain has no possible leaf return. Owner must explicitly select non-empty lists or add a terminal producer. Also clarified that acyclicity alone does not prove normal return; an inductive proof requires complete current callee summaries and a closed no-hidden-exit contract. Source result provenance is distinct from physical ABI return transport; PlaceNonApplicability and CleanupNonApplicability remain separate; target-only changes should invalidate ABI-dependent facts, not source semantics.

Added P1-E2E-001…004 to Conformance Fixture Matrix v0.2.0. Matrix now has 137 unique scenarios, all Blocked. Gate A/B remain Open, CYR-SPEC-P1-01 remains v0.1.0, no normative v0.2.0 was published, no source frontend/source-to-IR implementation is authorized. Compiler implementation progress remains 1/10 (10%).


## 7.26 Fixture and simulation version-history reconciliation — 2026-12-25

Issued Conformance Fixture Matrix v0.2.1 and Gate A Closure Simulation Audit v0.1.1 to correct document-version traceability after the four P1-E2E scenarios were added. Matrix v0.2.1 explicitly records both v0.2.0's addition and the 0.2.1 reconciliation; the total is 137 unique scenarios, all Blocked. Audit v0.1.1 points to the reconciled matrix. No technical finding, owner decision, Gate A/B status or implementation authorization changed. Compiler implementation progress remains 1/10 (10%).


## 7.27 Gate B source-to-COFF contract readiness audit — 2026-12-25

Published [Gate B Source-to-COFF Contract Readiness Audit](audits/Cyrastra_Gate_B_Source_to_COFF_Contract_Readiness_Audit_v0.1.0.md). Cross-checked the current CYR-DOC-0085/0086/0088/0092/0095 v0.2 drafts with 0074/0083/0087/0089/0091/0094 and the existing 137-fixture matrix. Seven hard closure areas remain: snapshot compatibility, frontend producer lifecycle, operational VLU acceptance, per-fact lowering preservation, logical IR/verifier acceptance, concrete Windows x64 ABI profile and explicit Smart Passing route. The audit maps existing fixture families rather than creating duplicate IDs. It defines dependency-ordered closure criteria and safe-vs-blocked work.

No owner decision was approved, no normative specification was changed, Gate A/B remain Open, and no source frontend/VLU/source-to-IR/ABI/source-to-COFF implementation is authorized. All 137 fixtures remain Blocked. Compiler implementation progress remains 1/10 (10%).


## 7.28 Snapshot identity and dependency-scoped compatibility — 2026-12-25

Published [Gate B Snapshot Identity and Compatibility Owner Resolution Packet](specifications/Cyrastra_Gate_B_Snapshot_Identity_Owner_Resolution_Packet_v0.1.0.md). The packet proposes distinct CompilerContextId, CompilationSessionId, SourceSnapshotId, TargetContextId, CompilationSnapshotId, SourceFileId/SourceRevision, DependencyGraphRevision, ProducerResultId and ArtifactId domains. It recommends dependency-scoped compatibility rather than universal snapshot-ID equality, explicit environment/toolchain dependencies, and preservation of target-independent source facts across target-only changes while invalidating ABI/physical results.

Added P1-VER-021…024 in Conformance Fixture Matrix v0.2.2. Matrix total is 141 unique scenarios, all Blocked. SESSION-001/007/008/009/010/012/013/023/027/028 remain Proposed/Open; no canonical 0086 clauses or implementation APIs were approved. Gate A/B remain Open. Compiler implementation progress remains 1/10 (10%).


## 7.29 Frontend fact lifecycle owner-resolution — 2026-12-25

Published [Gate B Frontend Fact Lifecycle Owner Resolution Packet](specifications/Cyrastra_Gate_B_Frontend_Fact_Lifecycle_Owner_Resolution_Packet_v0.1.0.md) for FRONT-001…025. The proposal consolidates pass descriptor groups, typed producer-result provenance, dependency-scoped invalidation, atomic publication, generation consistency, read/write isolation, stage-barrier acceptance, owner-defined cycle convergence, recovery/cancellation and deterministic diagnostic requirements. It preserves semantic producer authority boundaries: 0085 coordinates frontend lifecycle, 0086 owns snapshot compatibility, semantic authorities own facts, 0088 owns VLU/lowering handoff and 0092 owns post-IR lifecycle.

Added P1-VER-025…028 in Conformance Fixture Matrix v0.2.3. Matrix total is 145 unique scenarios, all Blocked. FRONT-001…025 remain Proposed/Open; no descriptor schema, API, transaction primitive, scheduler algorithm or implementation was approved. Gate A/B remain Open. Compiler implementation progress remains 1/10 (10%).


## 7.30 VLU architecture decisions accepted — 2026-12-25

Under the project owner's explicit delegation of technical decision authority, accepted VLU-OD-01…10 in [CYR-DEC-0088 VLU Owner Decision Addendum](decisions/CYR-DEC-0088_VLU_Owner_Decision_Addendum_v0.1.0.md), with a conservative partial-output default for OD-11. P1-01 uses one function VLU plus immutable module-validation context, a read-only Typed-AST-backed view, canonical 0086 snapshot identity, complete transitive dependency closure, retained immutable snapshot lifetime, atomic fail-closed acceptance, target-independent semantic payload and per-fact Preserve/Recompute/Invalidate dispositions. This avoids duplicate frontend representation and target/ABI contamination while preserving future extension points.

Added P1-VER-029…035 in Conformance Fixture Matrix v0.2.4; total 152 unique scenarios, all Blocked. These decisions do not close Gate A/B, GA-05, Place/Cleanup proof producer choices, call/effect/termination semantics, PPP-vs-ABI-only or SP-031; no concrete API or implementation is authorized. Compiler implementation progress remains 1/10 (10%).


## 7.31 Source-to-logical-IR type mapping architecture accepted — 2026-12-25

Accepted bounded architecture in [CYR-DEC-TYPE-MAP-001](decisions/CYR-DEC-TYPE-MAP-001_Source_to_Logical_IR_Type_Mapping_v0.1.0.md). CYR-DOC-0025/source semantic owners define source type meaning; 0073 resolves inference/substitution; 0084 carries typed references; 0088 owns the explicit versioned mapping relation and preservation obligations; 0089/0094 own logical IR type entities; 0095 owns target ABI classification. SourceTypeId, LogicalIRTypeId, LLVM type identity and ABI class remain distinct.

Mapping must preserve admitted source semantics, never perform implicit conversions, require proof before non-injective representation sharing, remain target-independent and fail closed for missing/ambiguous/stale mappings. Concrete source/IR type inventories, Type ID schemas, exact Int64 mapping, LLVM carriers and ABI classes remain Open; GA-05 remains blocking. Added P1-IR-021…024 in Conformance Fixture Matrix v0.2.5; total 156 unique scenarios, all Blocked. Gate A/B remain Open. No source frontend or lowering implementation is authorized. Compiler implementation progress remains 1/10 (10%).


## 7.32 ICP-1 type core partially resolved — 2026-12-25

Accepted [CYR-DEC-GA05-TYPE-CORE-001](decisions/CYR-DEC-GA05-TYPE-CORE-001_ICP1_Type_Core_Decisions_v0.1.0.md) under the delegated technical-decision authority, after cross-checking the canonical Gate A register, Path B authority, D01–D12 packet/audits, proof matrix and Gate B identity/mapping contracts.

Within ICP-1 only, D01 selects exact case-sensitive spelling Int64 and a profile-authority-generation-scoped semantic identity; D02 selects signed fixed-width 64-bit mathematical domain −2^63…2^63−1; D03 selects representation-independent value semantics without a two's-complement or physical-layout guarantee; D04 selects an empty source alias set; D10 selects exact canonical source identity compatibility and excludes promotions/conversions/casts/reinterpretation. These restrictions do not permanently constrain the full Cyrastra language: aliases, conversions, representation-aware operations and richer types remain future-profile capabilities requiring their own semantics.

CYR-SPEC-P1-01 advanced to v0.2.0. Canonical Gate A register updated. P1-SEM-031…035 added in Conformance Fixture Matrix v0.2.6; total 161 unique scenarios, all Blocked. D05–D09 and D11–D12 remain open; GA-05, Gate A and Gate B remain Open. No conforming frontend or lowering implementation authorized. Compiler implementation progress remains 1/10 (10%).


## 7.33 ICP-1 logical transfer semantics — 2026-12-25

Accepted [CYR-DEC-GA05-TRANSFER-001](decisions/CYR-DEC-GA05-TRANSFER-001_ICP1_Logical_Transfer_Semantics_v0.1.0.md) after cross-checking the D06–D09 boundary audit, proof-obligation matrix, canonical Gate A register and Gate B producer/ABI boundaries.

Within ICP-1: D06 establishes immutable logical parameter bindings without source-observable storage identity; D07 establishes logical by-value argument transfer without source borrow/reference/Place/caller-storage capabilities; D08 establishes logical by-value results with expression provenance separate from physical ABI return transport. Physical copies are not mandated; unobservable backend spills, materialization and storage sharing remain permitted. Ordinary call-result extraction/placement belongs to ABI lowering, not SP-031.

CYR-SPEC-P1-01 advanced to v0.3.0; GA-05 Closure Proof Obligations Matrix v0.1.2 reconciles the accepted D06–D08 semantics while preserving D09 as Open. P1-SEM-036…038 added in Conformance Fixture Matrix v0.2.7; total 164 unique scenarios, all Blocked. D05, D09, D11/D12 and coupled GA-06/07/08/09/13 remain open. GA-05, Gate A and Gate B remain Open. No frontend/lowering implementation authorized; compiler progress remains 1/10 (10%).


## 7.34 ICP-1 Int64 type-level no-Drop property — 2026-12-25

Accepted [CYR-DEC-GA05-DROP-001](decisions/CYR-DEC-GA05-DROP-001_ICP1_Int64_Ownership_and_Drop_Property_v0.1.0.md) for the exact canonical built-in ICP-1 Int64 type: its source-semantic payload is only the abstract mathematical integer value; it contains no embedded reference/ownership-bearing payload and has no user Drop or per-value source ownership destruction obligation. This is derived from the exact built-in source type semantics, not from LLVM i64, machine width or ABI class.

D09 remains Open at function/profile level. PlaceNonApplicability and OwnershipCleanupNonApplicability are independent proof families; both require complete, compiler-owned, snapshot-bound evidence and consumer validation. PlaceNonApplicability producer (Profile Conformance vs Place/Ownership Analysis) and OwnershipCleanupNonApplicability producer/coverage remain unresolved. Exceptional/runtime cleanup, effects and normal return are not discharged. No Place/ownership analysis omission is authorized.

CYR-SPEC-P1-01 advanced to v0.4.0. GA-05 Closure Proof Obligations Matrix v0.1.4 records the corrected partial D09 proof obligations. P1-PLC-013/014 added in Conformance Fixture Matrix v0.2.8; total 166 unique scenarios, all Blocked. Gate A/B remain Open; compiler implementation progress remains 1/10 (10%).


## 7.35 Gate B Place/Cleanup producer authority — 2026-12-25

Accepted two bounded producer-authority decisions under the owner's delegation:

- [CYR-DEC-GATEB-PLACE-NA-001](decisions/CYR-DEC-GATEB-PLACE-NA-001_P1_01_Place_NonApplicability_Producer_v0.1.0.md): Frontend Profile Conformance Analysis under CYR-DOC-0085 is the sole producer of profile-scoped PlaceNonApplicability. Positive Place/ownership facts remain with the source Place/ownership analyses under CYR-DOC-0027/0083.
- [CYR-DEC-GATEB-CLEANUP-NA-001](decisions/CYR-DEC-GATEB-CLEANUP-NA-001_P1_01_Ownership_Cleanup_NonApplicability_Producer_v0.1.0.md): Source Ownership/Drop Cleanup Analysis under CYR-DOC-0027/0083 is the sole producer of OwnershipCleanupNonApplicability, as a distinct source ownership/Drop analysis result.

The two proofs are independent. CYR-DOC-0085 coordinates frontend scheduling/invalidation; CYR-DOC-0086 owns snapshot identity/compatibility; CYR-DOC-0088/VLU validates and consumes the handoff but does not produce semantic facts. Ownership cleanup proof does not establish absence of runtime exceptional cleanup, effects, divergence or normal return.

Updated Gate B Evidence Producer Authority Matrix to v0.2.0, GA-05 Closure Proof Obligations Matrix to v0.1.5, CYR-SPEC-P1-01 to v0.5.0, VLU Owner Decision Addendum to v0.2.0, Evidence Lifecycle Proposal to v0.2.0 and Conformance Fixture Matrix to v0.2.9. The conformance matrix now has 170 unique scenarios, all Blocked. Exact profile inventory, exit coverage, evidence schemas, validators and proof issuance remain Open. D09 producer authorities are selected, not proof instances. Gate A/B remain Open; compiler implementation progress remains 1/10 (10%).

## 2026-12-25 — Gate A / GA-05 status reconciliation

Reconciled the current Gate A register and supporting review artifacts after accepting the bounded source-to-logical-IR mapping architecture in CYR-DEC-TYPE-MAP-001.

- D01/D02/D03/D04/D10 remain Accepted within ICP-1 under CYR-DEC-GA05-TYPE-CORE-001.
- D06/D07/D08 remain Accepted within their bounded logical transfer semantics under CYR-DEC-GA05-TRANSFER-001.
- D09's exact Int64 type-level no-ownership-payload/no-user-Drop property is Accepted; function/profile-level PlaceNonApplicability and OwnershipCleanupNonApplicability proofs remain Open. Their producer authorities are selected independently; schemas, full subject/exit coverage, validators and proof issuance remain Open.
- D11 identity separation and explicit versioned source-to-logical-IR mapping architecture are Accepted; concrete SourceTypeId/LogicalIRTypeId schemas and ICP-1 mapping entries remain Open.
- D12 target-independent source-to-logical-IR mapping architecture is Accepted; physical ABI classification and PPP-vs-ABI-only/no-call route remain Open.
- D05 remains Open. GA-05 remains Open/blocking; Gate A and Gate B remain Open.

Updated the canonical Gate A register, GA-05 proof matrix v0.1.6 and Consolidated Gate A Owner Decision Agenda v0.1.2. Registry and project history record this reconciliation. Conformance Matrix remains v0.2.9 with 170 unique scenarios, all Blocked. No source frontend, VLU, Place/Drop analysis, lowering or PPP implementation is claimed. Compiler implementation progress remains 1/10 (10%).


## 7.36 ICP-1 D05 type-position and value-expression inventory — 2026-12-25

Accepted CYR-DEC-GA05-D05-001 within ICP-1/P1-01. Type annotations are permitted only on ordinary function parameters and function results, and only the exact canonical Int64 type is admitted there. The closed value-expression node inventory is ParameterReference and DirectCallResult. Other expression families and all other type-annotation positions are excluded from this first profile.

The decision is deliberately context-limited: DirectCallResult does not authorize nested calls in argument positions. GA-06 owns call arguments/evaluation; GA-07/08 own declaration ordering/recursion; GA-09/13 own return placement, effects and normal-return guarantees. Concrete grammar remains Open. The D05 decision does not close GA-05: D09 function-level Place/Cleanup proof schemas and coverage, concrete D11 mapping entries and D12 ABI/Smart Passing route remain open.

Updated CYR-SPEC-P1-01 to v0.6.0, canonical Gate A register, GA-05 proof matrix v0.1.7, decision agenda v0.1.3 and Conformance Fixture Matrix v0.2.10. Added P1-SEM-039…044; matrix total is 176 unique scenarios, all Blocked. Gate A/B remain Open. No source frontend, VLU, lowering or ABI implementation is authorized. Compiler implementation progress remains 1/10 (10%).


## 7.37 ICP-1 call, return and effect profile accepted — 2026-12-25

Accepted [CYR-DEC-GA-CALL-RETURN-001](decisions/CYR-DEC-GA-CALL-RETURN-001_ICP1_Call_Return_and_Effect_Profile_v0.1.0.md) under the delegated technical-decision authority after cross-checking the canonical Gate A register, D05/D06–D08 decisions, call/effects/termination audit, Gate A closure simulation, Gate B CFG/Place/Smart Passing reconciliation and source/IR/ABI cross-contract audit.

Within ICP-1/P1-01, GA-06/07/08/09/13 now have one coherent accepted profile: direct same-unit statically resolved calls; exact arity/type; ordered ParameterReference-only arguments; whole-unit declaration collection with forward calls; rejection of every cycle in the complete resolved graph; exactly one return as the only executable body operation; at least one parameter per function; no empty argument lists; empty source-effect set; and snapshot-bound compositional normal-return evidence that fails closed on unknown, stale, foreign or incomplete facts.

The non-empty parameter restriction resolves the zero-parameter terminal-producer contradiction without changing the D05 value-expression inventory or adding literals. It is an ICP-1 restriction, not a permanent full-language rule. Host/environment failures such as process termination, hardware faults and resource exhaustion are outside the source-level normal-return guarantee.

Independent D09 PlaceNonApplicability and OwnershipCleanupNonApplicability proofs remain mandatory; the call/effect decision does not waive them. Concrete grammar, GA-10/11/12/14/15/16, diagnostic taxonomy, effect/CFG schemas, VLU, concrete D11 mappings, D12 ABI/Smart Passing route and implementation authorization remain Open.

Updated CYR-SPEC-P1-01 to v0.8.1; canonical Gate A register; agenda v0.1.6; Conformance Matrix v0.2.13; Registry and project history. Added P1-CALL-004…015. Matrix total remains 188 unique scenarios, all Blocked. Gate A/B remain Open. No source frontend, call-graph/effect analysis, VLU, lowering or source-to-object implementation is claimed. Compiler implementation progress remains 1/10 (10%).


## 7.38 ICP-1 result, local and expression boundaries accepted — 2026-12-25

Accepted [CYR-DEC-GA-EXPR-BOUNDARY-001](decisions/CYR-DEC-GA-EXPR-BOUNDARY-001_ICP1_Result_Local_and_Expression_Boundaries_v0.1.0.md) under the delegated technical-decision authority after cross-checking CYR-SPEC-P1-01, the D05 and call/return decisions, the canonical Gate A register, grammar consistency audit and conformance matrix.

Within ICP-1/P1-01, GA-10 requires every function to explicitly return exact canonical Int64; Unit/Void/Never/inferred/omitted result categories are excluded. GA-11 excludes all source local declarations and source local storage, while unobservable backend temporaries/spills remain permitted. GA-12 closes the value-expression context map: ParameterReference is allowed only as a call argument or sole return operand; DirectCallResult only as the sole return operand; every other literal/operator/cast/aggregate/address/control-flow/closure/function-value expression family is excluded. These are first-profile boundaries only, not restrictions on the full language.

Updated CYR-SPEC-P1-01 to v0.9.0; canonical Gate A register; agenda v0.1.8; Conformance Matrix v0.2.14; Grammar Candidate v0.1.2; Grammar Consistency Audit reconciliation; Registry and project history. Added P1-SEM-045…052; matrix now contains 196 unique scenarios, all Blocked. Concrete grammar and lexical rules remain Proposed/Open; GA-14/15/16, D09 proof issuance, D11/D12 concrete contracts, Gate B and implementation authorization remain open. Gate A/B remain Open. Compiler implementation progress remains 1/10 (10%).


## 7.39 ICP-1 identity, visibility and minimum diagnostics accepted — 2026-12-25

Accepted [CYR-DEC-GA14-GA15-GA16-001](decisions/CYR-DEC-GA14-GA15-GA16-001_ICP1_Identity_Linkage_Diagnostics_v0.1.0.md) under delegated technical-decision authority after cross-checking the canonical Gate A register, P1-01 v0.9.0, GA-14/15/16 audit, Owner Decision Agenda v0.1.8, diagnostic proposal, snapshot/identity audits and Stage 0 span/diagnostic architecture.

**GA-14:** ICP-1 has one source-unit function namespace and one parameter namespace per function. Names are unique within each namespace; function/parameter same-spelling is legal because reference categories are distinct. Lookup is exact and case-sensitive, without case folding or Unicode normalization. Whole-unit declaration collection precedes resolution. Declaration identities are opaque and bound to the immutable CompilationSnapshotId/SourceUnitId; no cross-revision persistence is promised. Concrete SymbolId schema/allocation remains Open.

**GA-15:** all source functions are internal to the one source compilation unit. Public/exported/external/imported/cross-unit declarations and references are excluded. LLVM/COFF linkage, mangling, symbol collision and dead-function emission remain backend-owned/Open.

**GA-16 minimum:** structured stable diagnostic categories, producer phase, primary/related spans and snapshot/unit provenance; canonical half-open UTF-8 byte spans; deterministic ordering independent of scheduling/hash order/localized text; Error-only severity; invalid/recovery isolation; internal-failure separation; and no COFF object emission after frontend errors or failed required proofs. Public code allocation, localization, invalid-encoding/display conversion, grammar-dependent parser recovery, cycle grouping/edge policy, independent-error precedence and CYR-DOC-0008 reconciliation remain Open.

Updated CYR-SPEC-P1-01 to v0.10.0, canonical Gate A register, decision agenda v0.1.9, grammar candidate v0.1.3, Conformance Matrix v0.2.15, GA-14/15/16 audit, diagnostics proposal, Document Registry and project history. Added P1-SEM-053…064; matrix now contains 208 unique scenarios, all Blocked. Concrete grammar/lexical rules remain Proposed/Open. GA-05 D09 function proofs and concrete D11/D12 contracts remain open; Gate A/B remain Open. Compiler implementation progress remains 1/10 (10%).


## 7.40 ICP-1 milestone, source-unit, function and annotation boundaries accepted — 2026-12-25

Accepted [CYR-DEC-GA01-GA04-001](decisions/CYR-DEC-GA01-GA04-001_ICP1_Object_Unit_Function_and_Annotation_Boundary_v0.1.0.md) under delegated technical-decision authority after cross-checking Owner Resolution Packet Batch 2 v0.1.1, the Gate A sequencing matrix, canonical register and current P1-01/GA-05…GA-16 contracts.

**GA-01:** P1-01 promises a Windows x86-64 MSVC/COFF object only; it does not promise executable linking, process entry, startup/runtime initialization, runtime packaging or deployment. Object emission remains gated by frontend and required Gate B proof success.

**GA-02:** one physical source file is one compilation unit per invocation. Multi-file units, imports, modules, packages, dependency graphs and cross-unit references are excluded.

**GA-03:** ordinary free functions only. Generic functions, methods/receivers, closures/captures, function values/indirect calls, overloads, async/coroutines, variadics, traits/operator overloads and nested functions are excluded from ICP-1.

**GA-04:** every parameter and function result requires an explicit annotation. Exact canonical source Type identity only; no inference, promotion, implicit conversion, casts, reinterpretation or conversion ranking. Int64 remains the only admitted source type under GA-05.

Updated CYR-SPEC-P1-01 to v0.11.0, canonical Gate A register, decision agenda v0.2.0, grammar candidate v0.1.4, Conformance Matrix v0.2.16, sequencing matrix reconciliation, Registry and History. Added P1-SEM-065…072; matrix now contains 216 unique scenarios, all Blocked. Concrete grammar/lexical rules remain Proposed/Open. GA-05 D09 function proofs and concrete D11/D12 contracts remain open. Gate A/B remain Open; compiler implementation progress remains 1/10 (10%).


## 7.41 ICP-1 bounded lexical profile accepted — 2026-12-25

Accepted [CYR-DEC-P1-01-LEX-001](decisions/CYR-DEC-P1-01-LEX-001_ICP1_Lexical_Profile_v0.1.0.md) under delegated technical-decision authority after reconciling Grammar Candidate v0.1.4, the grammar approval draft, seven-production closure audit, Gate A sequencing matrix, GA-14/GA-16, and the SourceSpan byte-coordinate audit.

The ICP-1 lexical contract now defines:
- ASCII-only source bytes; bytes 0x80–0xFF, including BOM and non-ASCII UTF-8, are rejected; original bytes are preserved without normalization.
- LF and CRLF accepted; CRLF is one logical line break; standalone CR rejected.
- Canonical half-open byte spans; SP/HT/LF/CRLF whitespace; tab display width and editor coordinates remain open.
- ASCII identifiers `[A-Za-z_][A-Za-z0-9_]*`; exact case-sensitive reserved words `function`, `returns`, `return`, `Int64`; maximal identifier scan before keyword classification.
- No comments; punctuation exactly `(){},:` (without a semicolon token); no literals or operators.
- First unsupported byte emits one structured lexical error and terminates lexing; parser is not invoked. EOF is implicit at `[N,N)`.

Updated CYR-SPEC-P1-01 to v0.12.0, Grammar Candidate v0.1.5, canonical Gate A register, Owner Decision Agenda v0.2.1, Conformance Matrix v0.2.17, sequencing matrix, seven-production audit, SourceSpan audit, Registry and History. Added P1-LEX-010…020; matrix now contains 227 unique scenarios, all Blocked.

The lexical decision does not approve the seven parser productions. Empty-source validity, parser recovery, display/editor coordinates, tab expansion, public diagnostic code/localization policy, GA-05 D09/D11/D12 and Gate B remain open. No Lexer/Parser implementation is authorized. Compiler implementation progress remains 1/10 (10%).


## 7.42 ICP-1 concrete parser grammar accepted — 2026-12-25

Accepted [CYR-DEC-P1-01-GRAMMAR-001](decisions/CYR-DEC-P1-01-GRAMMAR-001_ICP1_Concrete_Grammar_and_Parse_Boundary_v0.1.0.md). The seven parser production areas are now closed within ICP-1/P1-01. The normative EBNF is in CYR-SPEC-P1-01 v0.13.0 §§3.4–3.5 and [CYR-P1-01-CONCRETE-GRAMMAR v0.1.0](specifications/Cyrastra_P1_01_Concrete_Grammar_v0.1.0.md).

The grammar requires one or more ordinary free functions, non-empty parameter/argument lists, explicit Int64 annotations, one return per function and bare same-unit direct calls only in return position. Empty source is rejected. No trailing commas, semicolons, comments, literals, operators, modifiers, attributes, generics or other excluded forms are admitted. Parser must consume EOF and is fail-fast: first syntax error stops parsing, with no recovery or partial AST publication.

Updated P1-01 to v0.13.0, added the separate concrete grammar authority, marked Grammar Candidate v0.1.6 superseded, updated the canonical Gate A register, Owner Decision Agenda v0.2.2, Conformance Matrix v0.2.18 and Registry/History. Added P1-PAR-010…018; matrix now contains 236 unique scenarios, all Blocked as executable tests.

This closes grammar design within ICP-1, not Gate A. GA-05 D09 function-level proofs and D11/D12 concrete mapping/ABI route remain open; GA-16 public codes/localization/display coordinates remain open; Gate B remains open. No Lexer/Parser implementation is authorized. Compiler implementation progress remains 1/10 (10%).


## 7.43 ICP-1 D09 applicability and proof-subject scope accepted — 2026-12-25

Accepted [CYR-DEC-P1-01-D09-PROOF-SCOPE-001](decisions/CYR-DEC-P1-01-D09-PROOF-SCOPE-001_ICP1_Place_and_Cleanup_Proof_Scope_v0.1.0.md) after reconciling the v0.13.0 source authority, accepted lexical/concrete grammar, D06–D08 transfer semantics, GA-13 call/normal-return profile and the independent producer-authority decisions.

The complete ICP-1 typed source inventory and exact subjects are now fixed for both D09 proof families. PlaceNonApplicability covers every declaration/binding/reference/call/argument/result/return role with explicit applicability dispositions and preserves source identity. OwnershipCleanupNonApplicability independently covers every parameter/reference/argument/result/return value, transitive same-unit callee and the single normal source exit per function. The accepted Int64 no-Drop property is necessary but not sufficient; GA-13 normal-return evidence remains a separate dependency. Runtime exceptional cleanup is outside this proof.

Published CYR-SPEC-P1-01 v0.14.0, Conformance Matrix v0.2.19 (14 new blocked scenarios; 250 unique fixture IDs), Agenda v0.2.3, and reconciled the canonical Gate A register, sequencing matrix, D09 audit and Registry. Evidence schemas, validators, proof issuance and implementation remain Open; GA-05 remains Open for D11/D12 and GA-16 subcontracts. Gate A/B remain Open. No proof instance or compiler implementation is claimed; implementation progress remains 1/10 (10%).


## 7.44 ICP-1 D11 concrete type identities and Int64 mapping accepted — 2026-12-25

Accepted [CYR-DEC-P1-01-D11-TYPE-IDENTITY-001](decisions/CYR-DEC-P1-01-D11-TYPE-IDENTITY-001_ICP1_Type_Identity_and_Mapping_Entry_v0.1.0.md) after cross-checking the accepted D01–D04/D10 source type contract, D06–D08 transfer semantics, CYR-DEC-TYPE-MAP-001, CYR-DOC-0084/0086/0088/0094 and the current Gate A identity audit.

The decision defines separate typed tuple schemas for SourceTypeId and LogicalIRTypeId, with authority/profile/catalog generations distinct from CompilationSnapshotId. ICP-1 has one canonical SourceTypeId for BuiltinInt64 and one backend-independent LogicalIRTypeId for SignedInteger{bit_width=64}; the sole mapping rule is P1-01-SOURCE-INT64-TO-IR-SIGNED-I64 v1. Full tuple equality, typed identity wrappers, conflict rejection, explicit cross-generation compatibility and snapshot-bound mapping evidence are required. No LLVM carrier or ABI class is selected.

Published CYR-SPEC-P1-01 v0.15.0, GA-05 Proof Matrix v0.1.7, Conformance Matrix v0.2.20 (10 new Blocked scenarios; 260 unique fixture IDs), Agenda v0.2.4, and reconciled the canonical Gate A register, sequencing matrix, type-mapping decision, GA-05 identity audit and Registry. D09 proof schemas/validators/issuance, D11 registry implementation and conformance, D12 ABI/Smart Passing route and GA-16 public presentation details remain open. GA-05 and Gate A/B remain Open. No compiler implementation is claimed; progress remains 1/10 (10%).


## 7.45 ICP-1 D12 Windows x64 ABI profile and ABI-only route accepted — 2026-12-25

Accepted [CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001](decisions/CYR-DEC-P1-01-D12-WINDOWS-X64-ABI-ROUTE-001_ICP1_Windows_x64_ABI_and_ABI_only_Route_v0.1.0.md) after reviewing CYR-DOC-0074 v0.2, CYR-DOC-0095 v0.2, the Smart Passing minimal Int64 proposal, the Windows x64 ABI profile proposal, the GA-05 identity/value audit, and Microsoft's current x64 calling-convention documentation.

The bounded project profile is cyrastra.windows-x86_64.microsoft-x64.int64.v1 for x86_64-pc-windows-msvc/COFF. It accepts LLVM i64 as the backend carrier for the signed-64 logical type without collapsing identity domains; positional RCX/RDX/R8/R9 and stack argument classification; 32-byte shadow space; 16-byte stack alignment; RAX scalar result; register preservation; and platform-required COFF unwind metadata.

The route is explicitly ABI-only for ICP-1 direct calls and ordinary call results. No PPP is required for this trivial scalar boundary because there is no separate physical strategy choice after source/logical semantics and ABI classification are fixed. The no-call route is rejected because direct calls are admitted. Smart Passing remains a separate shipped internal package for future profiles with genuine strategy choices; SP-031 remains open globally. ABI-only is not an implicit fallback.

Published CYR-SPEC-P1-01 v0.16.0, GA-05 Proof Matrix v0.1.8, Conformance Matrix v0.2.21 (15 new Blocked scenarios; 275 unique fixture IDs), Agenda v0.2.5, and reconciled the canonical Gate A register, sequencing matrix, Windows ABI proposal, Smart Passing proposal, CYR-DOC-0074/0095, GA-05 audit and Registry. D09 proof issuance, D11 registry/mapping implementation, D12 ABI classifier/LLVM lowering/frame-unwind emission and all source-generated conformance remain open. GA-05 and Gate A/B remain Open. No compiler implementation is claimed; progress remains 1/10 (10%).


## 7.46 ICP-1 D09 evidence schema and validation contract proposed — 2026-12-25

Continued from the accepted D09 applicability/subject decision and reviewed CYR-DEC-P1-01-D09-PROOF-SCOPE-001, the separate Place and cleanup producer decisions, the GA-05 no-Drop type property, CYR-DOC-0085/0086/0088 drafts, the snapshot/frontend invalidation audit and the evidence producer authority matrix.

Published [P1-01 D09 Proof Evidence Schema and Validation Contract v0.1.0](specifications/Cyrastra_P1_01_D09_Proof_Evidence_Schema_and_Validation_Contract_v0.1.1.md). It proposes a shared immutable evidence envelope with typed snapshot/source-unit/profile/provenance/dependency references; separate Place and OwnershipCleanup payloads; exact per-role coverage; explicit non-success states; transitive dependency closure and invalidation; independent completeness validation; and two separate VLU-accepted proof handles. It explicitly prevents Place/cleanup substitution and rejects inference from LLVM carrier or ABI metadata. GA-13 normal-return evidence remains a separate required cleanup dependency for call-returning functions. Target-only changes do not invalidate D09 by default.

Published CYR-SPEC-P1-01 v0.17.0, GA-05 proof matrix v0.1.9, conformance matrix v0.2.22 (15 new Blocked scenarios; 290 unique fixture IDs), Evidence Producer Authority Matrix v0.2.1 and Agenda v0.2.6. Updated the D09 proof audit, sequencing matrix and Registry.

The schema proposal remains Proposed/non-normative. CYR-DOC-0085/0086/0088 still own pass lifecycle, identity/dependency records and VLU acceptance/preservation. Exact ID encodings, cache keys, serialization, APIs, validators and proof issuance remain Open. No proof instance or compiler implementation is claimed. GA-05 and Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.47 D09 evidence immutability and validator-state separation — 2026-12-25

A schema review identified an important lifecycle ambiguity: an immutable proof record must not be mutated to Stale when one of its dependencies changes. Refined the D09 evidence proposal to v0.1.1:

- immutable producer outcome is stored in the proof record;
- independent Place and cleanup validators issue their own verdicts;
- current freshness is resolved through the session/frontend lifecycle and does not mutate the proof;
- NotRun/Missing are lookup states, while Stale is a validation state;
- Place and cleanup validation contracts remain distinct, although internal validation utilities may be shared.

Published CYR-SPEC-P1-01 v0.18.0, GA-05 proof matrix v0.1.10, Conformance Matrix v0.2.23 (one additional scenario; 291 unique fixtures, all Blocked), Evidence Producer Authority Matrix v0.2.2 and Agenda v0.2.7. Reconciled the owner register, D09 proof audit, GA-05 transfer/ownership audit and Registry.

The refinement remains Proposed/non-normative. No proof issuance, compiler API, cache key, serialized ID, validator implementation or VLU implementation is claimed. CYR-DOC-0085/0086/0088 hosting contracts remain Open. GA-05 and Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.48 D09 proof subject remains source-unit scoped across VLU granularity — 2026-12-25

A final interface review against CYR-DOC-0088 and the VLU closure audit identified a potential scope mismatch: D09 proofs cover the complete typed source unit, while VLU-01 has not yet selected function- versus module-level lowering units. Updated D09 evidence proposal v0.1.2 to make the boundary explicit. If VLU later uses function-level units, each function VLU must retain its parent SourceUnitId/module-validation context and validate membership in the complete source-unit proof coverage; it cannot narrow, clone or reissue the D09 proof. This does not decide VLU-01.

Reconciled the VLU Contract Closure Review, Frontend Semantic Fact Producer Matrix, CYR-DOC-0088, GA-05 boundary audit and owner register. Published CYR-SPEC-P1-01 v0.19.0, GA-05 Proof Matrix v0.1.11, Conformance Matrix v0.2.24 (292 unique scenarios, all Blocked), Evidence Producer Authority Matrix v0.2.3 and Agenda v0.2.8. The schema remains Proposed; D09 proof issuance, VLU-01/03/04/05/09/10, CYR-DOC-0085/0086/0088 hosting contracts and implementation remain Open. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.49 D09 and accepted function-VLU/module-context reconciliation — 2026-12-25

Cross-contract audit found that the VLU closure review retained a stale VLU-01-open statement despite the accepted CYR-DEC-0088-VLU-001 v0.2.0. Corrected the current status: one function per VLU and a separately validated immutable module-validation context are accepted (VLU-OD-01/08). The context covers profile-required module-wide premises and has its own subject, snapshot, dependency closure and verdict. Each function VLU consumes that context and the complete source-unit-scoped D09 proofs, verifying exact membership without narrowing/reissuing either proof.

The audit also found that D09 v0.1.2 used `SourceUnitId` even though CYR-DOC-0086 v0.2 lists Compilation Unit ID and leaves SESSION-001 identity format open. D09 v0.1.3 now uses an opaque `source_unit_identity_ref` resolved by the 0086 identity owner; no competing identity or alias is created.

Published CYR-SPEC-P1-01 v0.20.0, D09 schema v0.1.3, Conformance Matrix v0.2.25 (295 unique scenarios, all Blocked), GA-05 Proof Matrix v0.1.12, Evidence Producer Authority Matrix v0.2.4 and Agenda v0.2.9. Reconciled the VLU closure review, snapshot/fact invalidation audit and CYR-DOC-0088. SESSION-001 and FRONT-001…025 remain Open; D09 proof issuance and VLU/producer implementation remain blocked. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.50 D09 canonical unit identity reference correction — 2026-12-25

A follow-up line-by-line review found residual wording in D09 v0.1.3 that still described SourceUnitId as if CYR-DOC-0086 already defined it. The current 0086 v0.2 draft lists a Compilation Unit ID and leaves SESSION-001 identity mapping/encoding Open. D09 v0.1.4 now consistently carries an opaque `source_unit_identity_ref` resolved by the 0086 owner; it does not create or assume a SourceUnitId field. Accepted VLU-OD-01/08 and the source-unit proof/function-VLU membership boundary are unchanged.

Published source spec v0.21.0, D09 schema v0.1.4, Conformance Matrix v0.2.26 (295 unique scenarios, all Blocked), GA-05 Matrix v0.1.13, Evidence Producer Authority Matrix v0.2.5 and Agenda v0.3.0. Corrected the historical fixture-count entry for matrix v0.2.23 to 291. Reconciled the VLU closure review, snapshot identity audit and CYR-DOC-0088. SESSION-001, FRONT-001…025 and D09 proof issuance remain Open; Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.51 D09 snapshot, producer-result and publication-generation identity separation — 2026-12-25

A further line-by-line pass found that D09 v0.1.4 still assumed the field names `CompilationSnapshotId`, `EvidenceId` and `issued_at_revision`, although the canonical 0086/0085 schemas remain open. The 0086 draft names a Snapshot ID; its owner packet's CompilationSnapshotId is only Proposed. The 0085 lifecycle packet proposes ProducerResultId but FRONT-005/018 remain Open. D09 v0.1.5 now uses opaque owner-resolved references for snapshot identity (0086), producer-result identity (0085) and publication generation (0085 bound to 0086). Source revision, snapshot identity, producer result and publication generation are distinct. No new ID domain or encoding is approved.

Published source spec v0.22.0, D09 schema v0.1.5, Conformance Matrix v0.2.27 (298 unique scenarios, all Blocked), GA-05 Matrix v0.1.14, Evidence Producer Authority Matrix v0.2.6 and Agenda v0.3.1. Reconciled VLU review, snapshot identity audit and CYR-DOC-0088. SESSION-001 and FRONT-005/018 remain Open; D09 proof issuance and compiler implementation remain blocked. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.52 D09 final canonical identity-reference reconciliation — 2026-12-25

A final pass identified residual active prose in D09 v0.1.5 that still assumed the canonical names CompilationSnapshotId and a finalized 0086 unit-identity mapping. D09 v0.1.6 now uses only opaque references resolved by the owning specifications: snapshot/unit identity through CYR-DOC-0086; producer-result identity and publication generation through CYR-DOC-0085 bound to 0086 context. It creates no ID domain, canonical spelling, encoding, allocator, hash or cache key. SESSION-001 and FRONT-005/018 remain Open.

Published source spec v0.23.0, D09 schema v0.1.6, Conformance Matrix v0.2.28 (298 unique scenarios, all Blocked), GA-05 Matrix v0.1.15, Evidence Producer Authority Matrix v0.2.7 and Agenda v0.3.2. Updated VLU review, snapshot audit and CYR-DOC-0088 references. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.53 SESSION-001 / FRONT-005 / FRONT-018 identity-publication reconciliation — 2026-12-25

Cross-contract audit of CYR-DOC-0085/0086/0088 and the two owner-resolution packets found four blockers. First, the generic Snapshot ID in 0086 v0.2 must not be silently replaced by the packet's candidate SourceSnapshotId/CompilationSnapshotId names; their binding remains an SESSION-001/007/008 owner decision. Second, SESSION-001 does not resolve source-unit identity: compilation-unit granularity and mapping belong to SESSION-002. Third, producer-result identity belongs to FRONT-005/0085, while publication generation belongs to the FRONT-018 lifecycle and must remain distinct from subject, source revision and snapshot identity. Fourth, FRONT-018 was inconsistently summarized: 0085 §18 says transactional pass mutation/recovery, while the owner packet said producer publication. The packet v0.1.1 now separates these into independently verifiable obligations.

Published Snapshot Identity Owner Packet v0.1.1, Frontend Fact Lifecycle Owner Packet v0.1.1, cross-specification audit, source authority v0.24.0, Conformance Matrix v0.2.29 (302 unique scenarios, all Blocked), and Agenda v0.3.3. Corrected the D09 v0.1.6 link target in the source specification. SESSION-001/002/007/008 and FRONT-005/018 remain Open; D09 proof issuance remains blocked. No implementation authorization or compiler progress change; Gate A/B remain Open and compiler progress remains 1/10 (10%).


## 7.54 Stage 0 source-handle versus durable identity boundary — 2026-12-25

Inspected the actual C++ implementation and tests for CompilationSession, FrontendInvocation, SourceManager and SourceId. CompilationSession currently owns source/diagnostic state and frontend invocations; each invocation owns AST/name-table state. SourceManager identity is allocated from a process-local atomic counter; SourceId combines that manager identity with a local file index. Existing tests cover local state isolation, foreign-source rejection, source-span containment, invocation ownership and diagnostics.

This is a sound narrow in-memory ownership mechanism, but it is not a durable identity system and must not become a cache key or stand in for CompilerContextId, CompilationSessionId, Snapshot ID, SourceFileId/Revision, CompilationUnitId, TargetContextId or ProducerResultId. No internal SourceId replacement is required; the future 0086 layer must define explicit durable-to-runtime handle mapping. The implementation currently has no canonical snapshot binding, target context, dependency revision, producer-result registry, publication generation or cross-session compatibility validation.

Published audit v0.1.1, source authority v0.25.0, Conformance Matrix v0.2.30 (303 unique scenarios, all Blocked) and Agenda v0.3.4. SESSION-001/002/007/008 and FRONT-005/018 remain Open. Gate A/B remain Open; compiler progress remains 1/10 (10%). No implementation authorization was added.


## 7.55 SESSION-001 conceptual identity semantics — 2026-12-25

Accepted CYR-DEC-SESSION-001-IDENTITY-001 under delegated technical authority. CompilerContextId now has the conceptual meaning of one logical compiler-context instance (not process identity or a compatibility fingerprint); CompilationSessionId identifies one logical compilation request/lifecycle (not source/cache identity); SnapshotId identifies one immutable binding of all admitted inputs relevant to a compilation view (not a universal cache key). Context compatibility and result reuse require explicit checks; identity equality alone proves neither.

This is a partial SESSION-001 disposition only. Concrete ID widths, representation, allocation, collision handling, serialization, persistence and cross-process equality remain Open. SESSION-002 owns compilation-unit identity; SESSION-007 source/generated input revision and snapshot canonicalization; SESSION-008 target/configuration context identity/versioning. Updated CYR-DOC-0086 v0.3, Snapshot Identity Packet v0.1.2, cross-contract audit v0.1.2, source spec v0.26.0, matrix v0.2.31 (307 unique scenarios, all Blocked), agenda v0.3.5 and registry. Also reconciled stale agenda D11/D12 status: their bounded ICP-1 identity/mapping and ABI-route decisions are Accepted, while implementation/conformance remain Open. No implementation authorized; Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.56 SESSION-002 ICP-1 compilation-unit identity — 2026-12-25

Accepted CYR-DEC-SESSION-002-UNIT-001. ICP-1 admits exactly one physical source file per compilation invocation, and that file forms exactly one compilation unit. The canonical hosting identity is 0086 CompilationUnitId, distinct from SourceFile identity, SourceRevision, SnapshotId and declaration identity. It is opaque and snapshot-scoped within ICP-1; no cross-snapshot persistence is promised. Older P1-01 SourceUnitId wording is descriptive only, not a second canonical type.

Published CYR-DOC-0086 v0.4, Snapshot Identity Packet v0.1.3, identity/publication audit v0.1.3, source authority v0.27.0, matrix v0.2.32 (311 unique scenarios, all Blocked), agenda v0.3.6 and registry. SESSION-002 remains partial because concrete allocation/encoding, source revision, future multi-file identity and resolver implementation are Open. D09 proof issuance remains blocked. Gate A/B remain Open; no compiler implementation authorization; progress remains 1/10 (10%).


## 7.57 SESSION-007 source revision and SESSION-008 target context — 2026-12-25

Accepted two bounded Gate B decisions:

- SESSION-007: SourceFileId identifies a logical source resource; SourceRevision binds exact admitted bytes; SourceSnapshotId binds source-semantic inputs and generated-source provenance. SESSION-001 SnapshotId remains the complete compilation-input view. CompilationSnapshotId is not a second canonical identity.
- SESSION-008: TargetContextId identifies an immutable versioned target/ABI/backend context. Target-only changes invalidate target-dependent ABI/physical results, not source facts whose complete dependency closure excludes target dimensions. VLU cross-target acceptance reuse remains owned by CYR-DOC-0088.

Published CYR-DOC-0086 v0.5, Snapshot Identity Packet v0.1.4, snapshot/dependency audit v0.1.1, P1-01 source authority v0.28.0, matrix v0.2.33 (318 unique scenarios, all Blocked), agenda v0.3.7 and registry updates. SESSION-007/008 remain partial because concrete ID schemas, allocation, hashing, serialization, persistence, source rename/move, target descriptor canonicalization and cache/reuse implementation remain Open. SESSION-006 and SESSION-009 remain Open. Gate A/B remain Open; no compiler implementation authorization; progress remains 1/10 (10%).


## 7.58 SESSION-009 environment and external-tool input semantics — 2026-12-25

Accepted CYR-DEC-SESSION-009-ENV-INPUT-001. Environment and external-tool state is default-deny for reusable results: every input capable of affecting a result must be explicitly admitted and represented in its dependency closure. Undeclared environment/filesystem/clock/locale/process/external-tool influence makes affected results non-reusable. Changes invalidate only dependent results and transitive dependents; unknown impact is conservative. Secret values are excluded from ordinary descriptors/logs/diagnostics/cache metadata, and secret-dependent results are non-reusable across sessions/processes absent a future secure protocol. External-tool results require exact tool/version, invocation/configuration, inputs and consumed-output provenance.

Published CYR-DOC-0086 v0.6, Snapshot Identity Packet v0.1.5, snapshot/dependency audit v0.1.2, source authority v0.29.0, matrix v0.2.34 (325 unique scenarios, all Blocked), agenda v0.3.8 and registry. SESSION-009 remains partial because concrete schemas, allowlist, sandboxing, secure secret protocol, filesystem capture, cache and reproducibility remain Open. Gate A/B remain Open; no compiler implementation authorization; progress remains 1/10 (10%).


## 7.59 SESSION-006 dependency-graph taxonomy and authority blockers — 2026-12-25

Completed a non-normative SESSION-006 taxonomy audit. Workspace membership, package/project dependencies, source module/imports, build task scheduling, frontend semantic facts, IR analyses, declaration/name resolution and call graph are distinct graph families. Their nodes, edges, revision domains, cycle policies and validity authorities are not interchangeable. CYR-DOC-0007 and CYR-DOC-0063 originals remain Source Verification Unverified and were not found as standalone files; therefore package/project/workspace identity, dependency edges, interface selection and cycle policy cannot be approved from 0086 alone.

Updated CYR-DOC-0086 v0.7 with explicit authority limitations, Snapshot Identity Packet v0.1.6, added P1-VER-063…066 in matrix v0.2.35 (329 unique scenarios, all Blocked), agenda v0.3.9 and registry. SESSION-006 remains Open; no generic DependencyGraphRevision or graph schema was created. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.60 D09 evidence reconciliation with source snapshot, target context and admitted inputs — 2026-12-25

Audited the existing accepted D09 applicability decision, producer-authority decisions and D09 evidence schema proposal against SESSION-007/008/009. The accepted proof subjects and independent Place/Cleanup producers remain unchanged. Identified historical use of CompilationSnapshotId in the D09 proof-scope decision as terminology that must resolve to the opaque canonical snapshot identity owned by CYR-DOC-0086, not a new identity field/domain.

Published D09 evidence schema proposal v0.1.8: it binds both complete snapshot identity and source-semantic snapshot identity; retains source revision/provenance separately; treats TargetContextId as non-dependency by default; and adds explicit admitted environment/external-tool dependency references under SESSION-009 default-deny semantics. Secret-dependent results are not reusable across sessions/processes absent a future secure protocol. Updated P1-01 source authority v0.30.0, conformance matrix v0.2.36 (334 unique scenarios, all Blocked), agenda v0.4.0 and registry. The schema remains Proposed/non-normative; proof validators, schemas, issuance and implementation remain Open. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.61 D09 immutable issuing snapshot versus VLU consuming snapshot — 2026-12-25

A consistency audit found that immutable D09 proof issuance under an earlier complete snapshot and SESSION-008 target-only compatibility could be misread as requiring byte-identical complete snapshot IDs at VLU consumption. Refined the non-normative D09 schema to v0.2.0: proof records retain their immutable issuing snapshot identity; the VLU binds to its current consuming snapshot; CYR-DOC-0086 independently validates source-semantic snapshot and complete declared dependency compatibility. Place/Cleanup proofs must cover the same typed source unit and source-semantic snapshot; complete snapshot references may differ only under an explicitly validated compatibility transition. No proof is mutated or reissued.

Published source authority v0.32.0, matrix v0.2.38 (336 unique scenarios, all Blocked), agenda v0.4.2 and registry. D09 schema remains Proposed/non-normative; SESSION-001, proof issuance and implementation remain Open. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.62 D09 / frontend / snapshot / VLU integration audit — 2026-12-25

Completed a cross-specification integration audit of D09 evidence schema v0.2.0 against CYR-DOC-0085 v0.2, CYR-DOC-0086 v0.7, CYR-DOC-0088 v0.2 and accepted VLU-OD-01…11. No direct architectural contradiction remains after separating immutable D09 issuing snapshots from the current VLU consuming snapshot and requiring explicit 0086 compatibility validation.

Recorded residual blockers: 0085 FRONT-002/003/005/008/009 producer/fact/dependency lifecycle schemas; 0086 SESSION-001/002/007/008/009 concrete identity and dependency schemas plus cache/reuse policy; 0088 VLU handle, atomic acceptance, lifetime and per-fact preservation schemas. SESSION-009 default-deny input rules apply to D09 producers and validators. Published non-normative integration audit and updated registry. D09 schema remains Proposed, proof issuance/validators remain Open, Gate A/B remain Open, compiler progress remains 1/10 (10%).


## 7.63 D11 logical identity, IR entity handle and ABI integration — 2026-12-25

Completed a line-by-line cross-spec audit of accepted D11 and D12 decisions against CYR-DOC-0088, 0094 and 0095.

Found a real stale ownership statement in CYR-DOC-0088 v0.2: §6.1 and LOWER-CF-02 assigned source-to-IR mapping to 0094, while 0094 §17 and accepted CYR-DEC-TYPE-MAP-001 assign the mapping relation to 0088 and logical IR type entities/references to 0094. Published proposed CYR-DOC-0088 v0.3 to reconcile the authority split.

Identified a separate unresolved identity bridge: D11's stable, snapshot-independent LogicalIRTypeId is not automatically interchangeable with 0094's context/module-scoped IR Type ID handle. TYPE-001/002 and the 0089/0094 integration must define the entity/reference resolution, handle scope and table ownership. No duplicate identity domain or storage schema was invented.

Confirmed D12's accepted ICP-1 Windows x64 ABI-only profile does not close the general CYR-DOC-0095 ABI schema. Mandatory ABI classification remains required; ABI-only only means no PPP for this bounded scalar call route. SP-031 remains Open.

Published non-normative integration audit, source authority v0.33.0, matrix v0.2.39 (341 unique scenarios, all Blocked), agenda v0.4.3 and registry updates. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.64 Conformance fixture ID uniqueness correction — 2026-12-25

The post-publication matrix audit found that the newly introduced D12 integration rows reused P1-ABI-020 and P1-ABI-021, which already existed. Renamed only the new rows to P1-ABI-022 and P1-ABI-023. Matrix v0.2.40 now has 341 unique fixture IDs (all Blocked), with no duplicate identifiers. Published source authority v0.34.0 and agenda v0.4.4. This is a traceability correction only; no semantic decision changed. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.65 Final D12 fixture ID collision resolution — 2026-12-25

A second uniqueness check found that P1-ABI-022/023 were also occupied by earlier D12 fixtures. Preserved all existing P1-ABI-020…023 and assigned the new integration cases P1-ABI-024/025. Published Conformance Matrix v0.2.41 with 341 unique fixture IDs (all Blocked), source authority v0.35.0, agenda v0.4.5 and registry update. This is a traceability-only correction. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.66 D11/D12 conformance fixture IDs — final allocation — 2026-12-25

The matrix audit established that P1-ABI-020 through P1-ABI-025 were already occupied by earlier D12 fixtures. Preserved all existing rows and allocated P1-ABI-026/027 to the two new D11/D12 integration scenarios. Published Conformance Matrix v0.2.42 with 341 unique IDs (all Blocked), source authority v0.36.0, agenda v0.4.6 and registry. This is a traceability correction only. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.67 D11 / CYR-DOC-0089 type-reference integration — 2026-12-25

Extended the D11 cross-spec audit through CYR-DOC-0089. Found and corrected another stale mapping-owner statement: 0089 v0.2 §5 identity/use and §6.1/IR-CF-04 assigned source-to-IR mapping to 0094. Proposed 0089 v0.3 now assigns mapping relation to 0088, logical IR entities/references to 0094 and typed SSA references to 0089.

The stable D11 LogicalIRTypeId remains distinct from 0089/0094's context/module-scoped IR Type ID handle. TYPE-001/002 still must define the exact resolution/reference relation, handle scope, table ownership, allocation and lifetime. No persistent or serialized handle schema was invented.

Published audit v0.2.0, source authority v0.37.0, matrix v0.2.43 (345 unique scenarios, all Blocked), agenda v0.4.7 and registry. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.68 Bounded ICP-1 IR Type entity handle and module-local table — 2026-12-25

After reconciling D11 with 0088/0089/0094, accepted CYR-DEC-P1-01-IR-TYPE-ENTITY-001. For ICP-1 only, LogicalIRTypeId is the stable semantic/catalog identity; each live IRModule resolves it through its own module-local type table to an opaque TypeId handle. Each module has at most one immutable entity per full logical identity. The sole entity is SignedInteger{bit_width=64}. The 0088 mapping result remains separate from the module-local TypeId consumed by 0089 typed SSA references.

CYR-DOC-0094 v0.3 partially resolves TYPE-001/002 for ICP-1; 0089 v0.4 records the consumer boundary. Numeric handle representation, allocation, IRModule stable identity, serialization, reclamation and future type inventory remain Open. Published integration audit v0.3.0, source authority v0.38.0, matrix v0.2.44 (351 unique scenarios, all Blocked), agenda v0.4.8 and registry. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.69 GA-05 historical audit status reconciliation — 2026-12-25

Updated the 2026-12-25 GA-05 source identity/value-preservation boundary audit with a current-status addendum so its historical Open statements are not mistaken for current authority. The addendum records accepted D11 identity/mapping, the 0088 mapping versus 0094 entity authority split, the bounded module-local TypeId decision and accepted D12 Windows x64 ABI-only profile. GA-05 remains Open pending D09 proof issuance/validation, implementation evidence and remaining source/diagnostic contracts. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.70 GA-16 public diagnostic codes, coordinates and cycle grouping — 2026-12-25

Accepted CYR-DEC-GA16-DIAGNOSTIC-CODES-001 for ICP-1. It fixes stable public code strings and additive compatibility, 1-based line/byte-column presentation over the accepted ASCII/LF/CRLF source profile, one diagnostic per cyclic SCC with deterministic primary/related edge ordering, and exact fail-fast/no-recovery alignment with the accepted lexer/parser contracts. Internal compiler failures remain distinct from user-source diagnostics; any source error or failed required proof suppresses COFF emission.

Reconciled the earlier GA14/15/16 decision to v0.2.0. Remaining Open: localized message catalogue/parameters, renderer/source excerpts, display columns/tab expansion, external UTF-16/LSP conversion, independent-error precedence, exact duplicate-event suppression identity and historical CYR-DOC-0008 recovery/replacement. Published source authority v0.39.0, matrix v0.2.45 (362 unique scenarios, all Blocked), agenda v0.4.9 and registry. GA-16 is partially closed within ICP-1; Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.71 GA-16 presentation-coordinate clarification and audit reconciliation — 2026-12-25

Reconciled the current GA-16 decisions with the historical identity/linkage/diagnostic audit, frontend diagnostics proposal, SourceSpan boundary audit and Stage 0 diagnostic implementation audit. Updated each with an explicit current-status addendum so earlier candidate/Open statements do not override the accepted ICP-1 diagnostic code, cycle grouping and fail-fast decisions.

Clarified presentation coordinates: 1-based logical line and 1-based source-byte column, derived from canonical byte spans; LF/CRLF each advance one logical line; tabs count as one source byte column. Display columns, tab-stop expansion, source excerpts/carets and external UTF-16/LSP conversion remain Open. Published source authority v0.40.0, matrix v0.2.46 (362 unique scenarios, all Blocked), agenda v0.5.0 and registry. Diagnostic storage/renderer implementation remains incomplete. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.72 Canonical Gate A register and historical readiness matrix reconciliation — 2026-12-25

Updated the canonical Gate A owner register §3 and current reconciliations to reflect D11, the module-local IR Type entity decision, D12 and GA-16 diagnostic-code/coordinate/SCC acceptance. Corrected GA14/15/16 decision v0.2.1 to remove stale parser-recovery and Open-status statements. The 2026-12-23 unified readiness matrix now has an explicit historical-status addendum pointing to the canonical register rather than presenting its old Proposed table as current.

Current remaining Gate A blockers include D09 proof issuance/validation, GA-16 message/renderer/display/external-coordinate/independent-error precedence and duplicate-event identity subcontracts, plus implementation/conformance evidence. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.73 D09 proof-scope and evidence-lifecycle reconciliation — 2026-12-25

Completed a current cross-document reconciliation of D09. Published D09 proof-scope decision v0.2.0, updating the admitted source authority to CYR-SPEC-P1-01 v0.40.0 and aligning its identity references with the accepted CompilationUnitId/SnapshotId concepts. The exact proof subjects remain Accepted: PlaceNonApplicability covers every admitted typed source-unit role; OwnershipCleanupNonApplicability independently covers every parameter/value/reference/argument/call-result/return transfer, all transitive callees and the single normal source exit per function. The two proof families cannot substitute for one another.

Updated the Proposed D09 evidence schema to v0.2.2, correcting historical source-baseline and unit-identity wording. It remains a logical schema proposal, not a wire format. Reconciled the D09 frontend/snapshot/VLU integration audit to v0.2.1 and the Gate B Evidence Producer Authority Matrix to v0.2.9. Updated the producer coverage audit and registered all current artifacts.

Conformance Matrix v0.2.47 now contains 376 unique scenarios, all Blocked. It adds 14 dedicated D09 cases for complete coverage, unsupported roles, source identity preservation, canonical type identity, cleanup coverage/exit rules, non-substitution, GA-13 dependency, immutable proof snapshot compatibility, target-only reuse, environment admission, function/module VLU context, invalidation and atomic publication.

Remaining Gate B blockers: concrete 0085 producer/fact lifecycle interfaces; 0086 identity/dependency/compatibility schemas; 0088 VLU capability, atomic publication and lowering-preservation interfaces; independent proof-family validators; proof issuance and executable conformance. Gate A/B remain Open. No compiler implementation was added; progress remains 1/10 (10%).


## 7.74 D09 evidence schema field and traceability correction — 2026-12-25

Completed a final cross-reference pass on the D09 logical evidence schema. Published v0.2.3 with the current field name compilation_unit_identity_ref, resolving to the accepted conceptual CompilationUnitId domain under SESSION-002. Concrete identity representation/allocation, serialization and persistence remain Open; the schema remains Proposed/non-normative and does not authorize implementation.

Published Conformance Matrix v0.2.49 with 376 unique fixture IDs (all Blocked), updating the D09 schema cross-references without changing the scenario set. Published D09 integration audit v0.2.2 and Evidence Producer Authority Matrix v0.2.11; updated the coverage audit, canonical Gate A owner register, document registry, roadmap and history.

The accepted D09 proof subjects and separate producer authorities are not the remaining blocker. Remaining blockers are the proposed schema's owner acceptance, concrete 0085/0086/0088 hosting interfaces, independent validators, immutable proof issuance/publication and executable conformance. Gate A/B remain Open; no compiler implementation was added; progress remains 1/10 (10%).


## 7.75 D09 historical-status and fixture-baseline correction — 2026-12-25

A final review found a historical statement in the Conformance Matrix's earlier v0.1.1 section that said D09 producer authority was unresolved. That statement predated the accepted Place/Cleanup producer decisions and D09 proof-scope decision. Matrix v0.2.49 now explicitly marks it as historical/superseded, preserving the original history without allowing it to be mistaken for current status.

Updated the D09 integration audit to v0.2.3, Evidence Producer Authority Matrix to v0.2.12, coverage audit and registry. The matrix remains at 376 unique scenarios, all Blocked. D09 schema v0.2.3 remains Proposed; proof issuance, independent validators and 0085/0086/0088 hosting interfaces remain Open. Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.76 D09 logical evidence schema accepted — 2026-12-25

Accepted CYR-DEC-P1-01-D09-EVIDENCE-SCHEMA-001 and published CYR-P1-01-D09-EVIDENCE-SCHEMA v0.3.0 as the normative logical evidence contract for ICP-1. It fixes the immutable shared envelope, separate Place/Cleanup payloads, exact typed coverage, producer outcome versus independent validator verdict, owner-resolved identity references, dependency/freshness/invalidation rules, VLU consumption and source-to-IR preservation obligations.

The acceptance deliberately stops before wire formats and implementation. CYR-DOC-0085/0086/0088 retain ownership of concrete pass/fact/identity/dependency/VLU interfaces, encodings, publication/lifetime and preservation APIs. Proof producer implementation, independent validators, proof issuance and executable conformance remain Open.

Conformance Matrix v0.2.50 now contains 380 unique scenarios, all Blocked; four new P1-D09 fixtures cover proof-family schema versioning, producer/validator state separation, owner-resolved identity references and lowering preservation. Published D09 integration audit v0.2.4 and Evidence Producer Authority Matrix v0.2.13; updated coverage audit, canonical Gate A register and registry. Gate A/B remain Open; compiler implementation progress remains 1/10 (10%).


## 7.77 VLU and lowering owner reconciliation with D09 — 2026-12-25

Reconciled the VLU owner addendum to v0.3.1 and CYR-DOC-0088 lowering specification to v0.4.0. Their current text now recognizes the accepted D09 proof subjects, separate Place/Cleanup producers and normative logical evidence schema v0.3.0. It also aligns the accepted one-function-VLU plus immutable module-context architecture, atomic acceptance, proof lifetime and per-fact Preserve/Recompute/Invalidate obligations.

Remaining Open work is now more precisely bounded: concrete CYR-DOC-0085 producer/fact lifecycle interfaces; CYR-DOC-0086 identity/dependency/compatibility encodings; CYR-DOC-0088 VLU capability/handle, atomic publication/pinning, lifetime/reclamation and lowering-preservation record representations; proof producer/validator algorithms, proof issuance and executable conformance. Published D09 integration audit v0.2.5 and Evidence Producer Authority Matrix v0.2.14; updated coverage audit, register and registry. Gate A/B remain Open; compiler implementation progress remains 1/10 (10%).


## Current repository and dependency audit — 26 December 2026

The current repository-wide audit is recorded in [Cyrastra_End_to_End_Audit_2026-12-26.md](audits/Cyrastra_End_to_End_Audit_2026-12-26.md), with detailed build/dependency findings in [Cyrastra_Dependency_Audit_2026-12-26.md](dependencies/Cyrastra_Dependency_Audit_2026-12-26.md).

- The audited Git tree contained 498 tracked files, including 440 documentation files. A new [documentation index](INDEX.md) and root [AGENTS.md](../AGENTS.md) provide a safe navigation layer. Historical paths and versioned specifications were retained to avoid breaking provenance and relative links.
- Stage 0 dependencies remain intentionally small. LLVM 23.1.7 and GoogleTest 1.15.2 are hash-pinned; zlib/zstd and the vcpkg tool/registry remain runner-controlled. The manifest-mode experiment is not production adoption and does not prove cross-runner reproducibility.
- The missing direct <iterator> include for std::distance in src/source/source_file.cpp was corrected. No new external dependency was added.
- No language implementation milestone is credited by this audit. Compiler progress remains 1/10 (10%); Gate A/B remain open.


## Gate A/B closure-readiness reconciliation — 30 December 2026

The accepted ICP-1 decisions are now distinguished from the remaining Gate B implementation blockers. See [the full closure-readiness audit](audits/Cyrastra_Gate_A_B_Closure_Readiness_Audit_2026-12-30.md). The next dependency order is 0086 identity/snapshot/dependency contracts → 0085 fact-result and transaction/publication contracts → 0088 VLU/preservation → D09 proof producers/validators → D11 mapping registry → D12 ABI backend/conformance → remaining GA-16 presentation contracts. Lexer/Parser implementation remains gated until the canonical Gate A/B criteria are evidenced and closed.

The Stage 0 `SourceFile::location()` utility now provides one-based logical line and source-byte column for byte offsets through EOF. It does not normalize bytes, lex source, expand visual tabs or convert to editor coordinates. Compiler milestone progress remains 1/10 (10%).


## 7.78 SESSION-006 bounded ICP-1 graph non-applicability — 30 December 2026

Accepted CYR-DEC-SESSION-006-ICP1-GRAPH-SCOPE-001: an ICP-1 invocation admits one physical source file and one CompilationUnitId, excludes imports/modules/packages/cross-unit references, and therefore does not require a project/package dependency graph revision. This removes a non-applicable project-graph premise from the bounded ICP-1 session contract without inventing a graph schema.

The decision does not waive complete frontend semantic-fact dependency closure for VLU acceptance, and it does not conflate source call, build-task or IR-analysis graphs. General SESSION-006 remains Open because CYR-DOC-0007 and CYR-DOC-0063 remain Unverified and broader project/workspace/package identity, dependency edges, resolution and cycle rules are not established. CYR-DOC-0086 v0.8 and Conformance Matrix v0.2.51 record the decision and four blocked conformance scenarios (384 unique scenarios total). Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.79 FRONT-005 / FRONT-018 transactional closure audit — 30 December 2026

Completed a non-normative closure-readiness audit of CYR-DOC-0085. FRONT-005 still requires an owner-approved typed fact handle/query schema and authoritative producer registry. The contract must keep fact family/schema, producer authority/version, subject/scope, ProducerResultId, canonical 0086 SnapshotId, complete prerequisite/dependency closure, outcome/completeness and publication generation distinct.

FRONT-018 has two independent obligations: (1) pass-local mutation isolation, so failed/cancelled/rejected passes cannot expose partially applied AST/Typed AST/Frontend IR changes; and (2) atomic publication of a complete immutable producer-result unit, so consumers cannot observe partial bundles or mixed/stale generations. No storage, rollback, lock-free, copy-on-write, MVCC or other implementation primitive was selected.

Added P1-VER-078/079 to Conformance Matrix v0.2.52. It now contains 386 unique fixture IDs, all Blocked. FRONT-005/018 remain Open; the lifecycle owner packet remains Proposed; no frontend code or Gate A/B closure is claimed. Compiler progress remains 1/10 (10%).


## 7.82 FRONT-005 cross-owner reconciliation — 30 December 2026

Reconciled the proposed producer contract with accepted SESSION-001/002/007/008/009, D09 logical evidence schema v0.3.0 and VLU-OD decisions. The packet v0.1.3 distinguishes settled D09/VLU requirements from the still-open generic 0085 producer registry, typed subject handles, dependency record/closure view, producer publication unit, result-handle lifetime/reclamation and Preserve-proof contract. The previous generic four-axis state proposal is corrected; D09's immutable producer outcome, independent validator verdict and external freshness semantics are normative, while VLU acceptance is a separate verdict. No implementation API or primitive is selected. Matrix v0.2.55 remains 397 unique fixtures, all Blocked; FRONT-005/018 and Gate A/B remain Open; compiler progress remains 1/10 (10%).


## 7.81 FRONT-005 producer contract candidate — 30 December 2026

Expanded the frontend lifecycle owner packet to v0.1.2 with a typed conceptual contract for producer registration, fact query/handles, identity domains, result-state dimensions, complete dependency closure, freshness/invalidation and atomic publication. Kept ProducerResultId, SnapshotId, FactSubjectRef and PublicationGenerationId distinct. Added P1-VER-084…090 in Conformance Matrix v0.2.54 (397 unique fixtures, all Blocked), including registry conflict, foreign/mismatched query, incomplete closure, stale/partial result, invalidation, atomic bundle failure and D09 cross-snapshot rejection.

This remains a Proposed owner-review packet. It does not approve concrete API/serialized schema/enums, publication unit, handle lifetime or transaction primitive. FRONT-005/018 and Gate A/B remain Open; no frontend implementation is claimed; compiler progress remains 1/10 (10%).


## 7.80 ICP-1 semantic producer applicability — 30 December 2026

Reconciled the historical broad Frontend Semantic Fact Producer Matrix with the accepted P1-01 v0.40.0 profile. ICP-1 requires a narrow set of semantic facts: declaration/binding identity, exact Int64 source-type/signature validation, same-unit direct-call resolution and ordered argument binding, complete acyclic call-graph validation (including unreachable declarations), compositional GA-13 effect/normal-return summaries, D11's exact Int64 mapping, provenance/snapshot identity, and two independent D09 non-applicability proofs.

General overload/trait/conversion, branch/merge CFG, Move, Borrow/NLL, positive Place projection, Drop dataflow and module/package graph producers are not independent ICP-1 prerequisites. This does not remove general-language obligations from later profiles. Crucially, the D09 PlaceNonApplicability and OwnershipCleanupNonApplicability proofs remain mandatory, separate and non-substitutable.

Published the non-normative [ICP-1 Semantic Fact Producer Applicability Audit](audits/Cyrastra_ICP1_Semantic_Fact_Producer_Applicability_Audit_2026-12-30.md), reconciled the historical matrix §17 and added P1-VER-080…083 to Conformance Matrix v0.2.53 (390 unique fixtures, all Blocked). FRONT-005 concrete producer interfaces remain Open; no producer API/pass ID or frontend implementation was approved. Gate A/B remain Open; progress remains 1/10 (10%).


## 7.83 Producer registry identity clarification — 2026-12-30

Reconciled the FRONT-005 registry candidate against CYR-DOC-0085, CYR-DOC-0092 and the accepted D09 v0.3.0 envelope. Packet v0.1.4 clarifies that the registry tuple is a conflict/lookup key, not producer identity; semantic-authority version and producer implementation version must remain distinct; schema version does not implicitly replace ProducerId. An immutable built-in compiler-core registry is a Proposed performance-oriented candidate only. No concrete descriptor schema, API, runtime plugin ABI, or implementation is authorized. All conformance fixtures remain Blocked; Gate A/B remain Open.
