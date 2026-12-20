# Cyrastra — Managed Root Model Contract (Proposal)

**Дата:** 2026-12-20  
**Тип:** проектный контракт / decision proposal  
**Статус:** Proposed — не утверждён владельцем  
**Связанный аудит:** Cyrastra_GC_Roots_Managed_Lifecycle_Audit_2026-12-20.md  
**Нормативные зависимости:** CYR-DOC-0083, 0088, 0089, 0090, 0091, 0092, 0094, 0095, 0096; runtime/ownership/FFI specifications после проверки их исходников.

## 1. Назначение

Документ предлагает минимальный межкомпонентный Root Model для Managed references. Его задача — определить семантические обязанности root, его владельца и жизненный цикл, не выбирая алгоритм GC, формат stack maps, конкретный safepoint mechanism или heap topology.

Это proposal, а не утверждённая спецификация и не описание существующей реализации.

## 2. Термины

- **Managed object** — объект, память которого подчиняется tracing/reachability-based management.
- **Strong root** — runtime/compiler-visible reference, которая учитывается как причина достижимости объекта.
- **Weak reference** — reference, которая сама по себе не должна удерживать объект живым; точная семантика пока Open.
- **Root owner** — компонент, отвечающий за lifetime root registration.
- **Root location** — логическое место, в котором хранится root: stack slot, global, TLS slot, Task frame field, runtime handle или зарегистрированная external location.
- **Root value** — ссылка/handle на Managed object, находящаяся в root location.
- **Safepoint** — согласованная точка/состояние выполнения, в котором collector может безопасно наблюдать или обновлять необходимые roots. Способ реализации Open.
- **Root metadata** — compiler/runtime information, необходимая для идентификации root locations и интерпретации их содержимого.

Root location, Root value и object address — разные сущности. Root не должен определяться одним лишь совпадением числового адреса.

## 3. Базовые инварианты

Предлагаются следующие инварианты:

**RM-INV-01 — Explicit ownership.** У каждого root есть ровно один логический owner, отвечающий за его регистрацию и снятие. Несколько компонентов могут иметь доступ к root, но ownership обязан быть определён.

**RM-INV-02 — Valid lifetime.** Root не может удерживать ссылку после завершения lifetime соответствующего storage location или после явного unregister, если отдельный contract не определяет transfer.

**RM-INV-03 — Strong-root reachability.** Strong root удерживает referent достижимым в рамках принятой collector semantics. Root registration не предоставляет права на доступ к объекту и не заменяет borrow, ownership или synchronization checks.

**RM-INV-04 — Identity over address.** Root должен обозначать Managed object identity через определённый reference/handle contract, а не через предположение о постоянстве physical address.

**RM-INV-05 — Safe observation.** Collector не должен интерпретировать uninitialized, invalid или concurrently mutating root storage как корректную ссылку. Требуемая synchronization/publication protocol должна быть определена отдельно.

**RM-INV-06 — Transform preservation.** Любая compiler transformation обязана сохранить root semantics либо явно пересоздать и перевалидировать root metadata. Stale metadata не может использоваться как доказательство.

**RM-INV-07 — Domain ownership.** Root и referent должны иметь согласованный Runtime/Memory Domain. Cross-domain references требуют отдельного transfer/bridge contract.

**RM-INV-08 — Teardown safety.** Root unregister допустим только после прекращения всех доступов, которые могли полагаться на него, включая in-flight callbacks и cleanup paths.

**RM-INV-09 — No implicit resource finalization.** Удержание объекта root-ом не задаёт deterministic cleanup его внешних ресурсов; reclamation и resource cleanup остаются разными контрактами.

## 4. Root category matrix

| Категория | Предполагаемый owner | Root lifetime boundary | Требуемый механизм |
|---|---|---|---|
| Stack/local | текущий execution frame / compiler-generated frame owner | frame exit или scope transition, если root location больше не live | compiler metadata для live root locations |
| Register-resident value | compiler/backend execution state | до последнего live use или безопасного переноса в root-visible location | safepoint-aware liveness и register/stack mapping |
| Global/static | module/runtime global storage owner | module/runtime lifetime | global root enumeration/registration |
| TLS | thread runtime context | thread teardown после root cleanup | TLS root enumeration и ordered teardown |
| Task frame | Task/runtime owner | завершение Task и cleanup completion | task-frame root metadata, независимая от текущего worker thread |
| Runtime handle | runtime handle-table owner | explicit release или owner teardown | stable handle/root abstraction |
| FFI registration | registration token owner | unregister + callback quiescence | external root registration и race-safe teardown |
| Native callback | callback registration owner | после прекращения in-flight callbacks | registration token, retention policy, quiescence |
| Compiler temporary | IR/backend-defined owner | после последнего live use, с учётом safepoints | liveness-aware metadata; не полагаться на source lexical scope |

Эта таблица предлагает ownership boundaries, но не утверждает, что каждой категории обязательно нужен отдельный API или физический registry.

## 5. Root lifecycle proposal

Для root registration предлагается следующая абстрактная state model:

1. **Absent** — root не зарегистрирован и не учитывается как strong root.
2. **Prepared** — root location и metadata подготовлены, но referent ещё не опубликован как доступный root.
3. **Active** — root корректно опубликован и удерживает referent в рамках strong-root semantics.
4. **Transfer Pending** — ownership root переносится между frame/Task/runtime domains; старый и новый owners обязаны соблюдать согласованный handoff protocol.
5. **Quiescing** — новые операции через root запрещены, существующие in-flight uses завершаются.
6. **Released** — root больше не удерживает referent и metadata не может быть использована.

Это логические состояния, не требование реализовать enum или runtime state machine в таком виде.

### 5.1 Registration

Registration обязана определить:
- root owner;
- root location и storage lifetime;
- strong/weak classification;
- referent identity/domain;
- момент publication;
- synchronization requirements;
- способ обнаружения invalidation.

Не допускается считать root active до завершения требуемой initialization/publication protocol.

### 5.2 Transfer

Transfer не должен создавать промежуток, в котором объект ошибочно считается unreachable, если он ещё логически удерживается. Точный atomicity/handshake contract зависит от выбранной collector concurrency model и остаётся Open.

Для Task migration root должен следовать за Task state, а не исчезать только потому, что Task перестал исполняться на прежнем worker thread.

### 5.3 Release

Release должен происходить после прекращения всех допустимых uses root location. Для callback/FFI release требует quiescence; для Task release — завершения cancellation/cleanup semantics; для TLS — согласования с thread teardown.

## 6. Compiler-to-runtime contract

### 6.1 Frontend and lowering

Frontend/lowering должны передавать сведения о Managed references и ownership/borrow validity, не выводя root semantics из одного SSA ID или source variable name.

Связь с:
- 0083: Place, initialization, borrow, Move/Drop facts;
- 0088: preservation of semantic facts during lowering;
- 0089: SSA values, instructions, effects, provenance.

### 6.2 IR representation

На уровне IR необходимо различать:
- значение, являющееся Managed reference;
- storage location, в котором оно размещено;
- root eligibility/liveness;
- object identity/provenance;
- runtime operation, способную создать safepoint или изменить root state.

Не предлагается сейчас вводить конкретные opcodes. Сначала требуется решить, является ли safepoint явным IR operation, call effect/attribute, implicit runtime boundary или их комбинацией.

### 6.3 CFG and analysis

Root liveness должна учитывать:
- обычные CFG edges;
- loops и back edges;
- exceptional/unwind edges, если они поддерживаются;
- cleanup edges;
- suspension/resumption boundaries;
- calls и runtime operations, которые могут инициировать collection.

CFG revision и analysis invalidation должны учитывать изменения, способные менять root liveness. Это связывает Root Model с 0091 и 0092.

### 6.4 Optimizer

Optimizer не может:
- удалить или переместить root update, если это меняет reachability;
- считать root metadata valid после изменения liveness/CFG без доказательства;
- объединять/разделять references, теряя object identity или ownership facts;
- перемещать потенциальный safepoint через операции, если это нарушает root visibility или source semantics.

Любой pass, изменяющий operands, liveness, CFG, calls, effects, ownership metadata или memory representation, обязан invalidate или доказуемо preserve связанные root analyses.

### 6.5 Backend

Backend обязан сохранить root visibility через:
- register allocation;
- spills/reloads;
- frame layout;
- call lowering;
- prologue/epilogue;
- late machine transformations.

Если reference в register не может быть наблюдаем collector-ом в конкретном safepoint state, backend обязан обеспечить эквивалентное корректное root-visible representation до этой точки.

Формат stack maps, register maps и relocation records не выбран.

### 6.6 Runtime

Runtime получает root metadata/registrations в согласованном формате и обеспечивает collector-visible view, совместимый с выбранной concurrency model. Runtime не должен трактовать отсутствующую или stale metadata как доказательство отсутствия live references.

## 7. Safepoint contract — минимальные обязательства

Safepoint mechanism пока не выбирается. Однако любой будущий вариант должен ответить:

1. Где collection может быть initiated: allocation, explicit runtime call, loop poll, call boundary, scheduler transition или другие точки?
2. Какой набор threads/tasks обязан участвовать в handshake?
3. Как обнаруживаются live roots в registers и stack?
4. Как обрабатываются suspended Tasks и tasks, мигрирующие между workers?
5. Какие операции запрещены или ограничены во время safepoint?
6. Может ли collector relocate objects и как обновляются roots?
7. Как FFI/native threads участвуют в handshake или регистрируют external roots?
8. Как исключается зависание из-за thread, который не достигает safepoint?
9. Как safepoint взаимодействует с panic, cancellation и shutdown?
10. Какие compiler transformations обязаны сохранять safepoint boundaries/effects?

Без ответов нельзя объявлять конкретный safepoint design готовым.

## 8. Runtime domain contract

Предлагаемое базовое ограничение для дальнейшего решения: каждый Managed object и каждый strong root должны иметь определённый owner domain. До утверждения cross-instance sharing нельзя считать обычную Managed reference переносимой между Runtime Instances.

Открытые варианты transfer (не выбранные):
- запрет direct cross-instance references;
- explicit copy/clone в destination domain;
- serialization/deserialization;
- shared external handle с отдельным lifetime protocol;
- иной согласованный bridge.

Нельзя предполагать, что один collector может безопасно сканировать или освобождать память другого Runtime Instance.

## 9. Required conformance scenarios

Будущая спецификация должна определить ожидаемые результаты для тестов:

- live local root удерживает объект;
- root перестаёт удерживать объект после корректного release;
- root в register-resident value остаётся видимым через safepoint;
- spill/reload не теряет root;
- global/static root действует до завершения установленного lifetime;
- TLS root очищается в согласованном thread teardown;
- suspended Task сохраняет roots;
- Task migration не теряет roots;
- cancellation сохраняет roots до завершения обязательного cleanup;
- FFI callback registration удерживает требуемые objects;
- unregister не завершается до callback quiescence;
- runtime shutdown не освобождает referents, пока остаются действующие roots;
- stale root metadata отклоняется или инвалидируется;
- cross-domain access/transfer соблюдает утверждённую policy.

Это категории тестов, а не уже существующие tests.

## 10. Open decisions

| ID | Решение | Зависимости |
|---|---|---|
| RM-001 | Какие reference kinds являются strong/weak/ephemeron? | Type/Memory/GC semantics |
| RM-002 | Как object identity представлена независимо от address? | 0090, 0094 |
| RM-003 | Какие операции являются safepoints? | IR effects, Runtime |
| RM-004 | Safepoint representation: explicit IR, call effects, implicit boundaries или hybrid? | 0089, 0091, 0092 |
| RM-005 | Как stack/register root maps формируются и передаются backend → runtime? | 0096, ABI/runtime |
| RM-006 | Root liveness algorithm и analysis validity contract? | 0091, 0092 |
| RM-007 | Какие root updates нужны при relocation? | 0083 Pin, 0090 provenance |
| RM-008 | Как Task roots переживают suspension и worker migration? | Task/Scheduler/Async specs |
| RM-009 | Как TLS roots участвуют в thread teardown? | Runtime/TLS |
| RM-010 | Как устроены FFI external roots, token ownership и quiescence? | FFI/Runtime |
| RM-011 | Каковы Runtime Instance boundaries и cross-domain transfer rules? | 0058, Runtime |
| RM-012 | Как initialization/publication защищает collector от invalid fields? | 0083, 0090 |
| RM-013 | Как root registration ведёт себя при panic/cancellation/shutdown? | Ownership/Runtime lifecycle |
| RM-014 | Как root metadata versioned and invalidated across IR/MIR transformations? | 0091, 0092, 0096 |

## 11. Criteria for acceptance

Proposal не может стать Accepted, пока:
- каждое решение RM-001…RM-014 не имеет owner, rationale и согласованного результата;
- root category matrix согласована с Runtime, Task, TLS, FFI и multi-instance contracts;
- compiler/IR/backend/runtime handoff определён без зависимости от неявной SSA/address identity;
- safepoint and relocation policy согласованы с Pin/provenance;
- lifecycle transitions и teardown races имеют формальные guarantees;
- conformance tests и negative tests описаны;
- все затронутые specifications согласованы и их provenance проверен.

## 12. Explicit non-decisions

Этот proposal не выбирает:
- GC algorithm или heap organization;
- moving/non-moving collection;
- stop-the-world/concurrent/incremental collection;
- precise/conservative scanning;
- exact safepoint placement;
- stack map format;
- handle table design;
- root registration API;
- finalization policy;
- cross-instance sharing implementation.
