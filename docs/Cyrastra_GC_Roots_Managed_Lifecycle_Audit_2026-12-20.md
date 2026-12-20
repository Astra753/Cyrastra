# Cyrastra — GC Roots & Managed Object Lifecycle Audit

**Дата:** 2026-12-20  
**Тип:** междокументный аудит и карта решений  
**Статус:** Working Audit / Proposed Findings  
**Область:** GC roots, reachability, Managed<T>, reclamation boundaries, runtime/thread/task/FFI integration  
**Не является:** нормативной спецификацией GC, утверждением алгоритма сборки или доказательством реализации.

## 1. Цель и метод

Этот проход проверяет, какие требования к GC roots и жизненному циклу Managed-объектов поддерживаются доступными материалами Cyrastra, где между документами отсутствуют контракты и какие решения необходимо принять до выбора алгоритма GC.

Непосредственно проверены:
- CYR-DOC-0083 v0.2 — Place Model & Borrow Checking IR Contract;
- CYR-DOC-0090 v0.2 — IR Memory, Addressing & Pointer Semantics;
- CYR-DOC-0094 v0.2 — IR Type System & Layout Semantics;
- Document Registry, Source Verification Matrix и checkpoint от 2026-12-20.

Runtime, Ownership, FFI и multi-instance сведения используются только в пределах доступных архивных сводок и ранее зафиксированных выдержек. Самостоятельные полные оригиналы соответствующих документов этим проходом не подтверждаются.

## 2. Provenance и ограничения источников

| Источник | Доступность / статус | Использование |
|---|---|---|
| 0083 v0.2 | Полный standalone-файл; Draft / Proposed; оригинал v0.1 Lost — Owner Declared | Place, borrow, initialization, Drop |
| 0090 v0.2 | Полный standalone-файл; Draft / Proposed; оригинал v0.1 Lost — Owner Declared | Memory Object, provenance, lifetime, access evidence |
| 0094 v0.2 | Полный standalone-файл; Draft / Proposed; оригинал v0.1 Lost — Owner Declared | Type/Layout и границы layout facts |
| 0027 Ownership & Lifetime | Архивные resolution sections §32/§34; отдельный оригинал не подтверждён | Исторические предложения, не окончательная нормативная база |
| 0041 Runtime Architecture & Lifecycle | Registry: Unverified; самостоятельный оригинал не подтверждён | Только доступная архивная сводка |
| 0056 Application Lifecycle & Service Management | Registry: Unverified; самостоятельный оригинал не подтверждён | Только доступная архивная сводка |
| 0058 Application Hosting & Multi-Instance Runtime | Registry: Unverified; самостоятельный оригинал не подтверждён | Только доступная архивная сводка |
| 0032 Concurrency–FFI Integration | Registry: Unverified; полный оригинал не подтверждён | Только доступные integration summaries |

Ни один вывод не повышает Draft / Proposed до Accepted. Архивная сводка не заменяет оригинал документа.

## 3. Что поддерживается доступными контрактами

### 3.1 Place и ownership

0083 определяет Place как семантическое обозначение storage location, не являющееся raw pointer и не подразумевающее materialized address. Place Root может происходить от local, parameter, temporary, static, captured closure storage или dereference. Place identity и projection path должны оставаться пригодными для анализа.

Из 0083 следуют ограничения:
- Place identity не выводится только из machine address;
- borrow region определяется по CFG program points, а не только lexical scope;
- borrow не продлевает lifetime владельца автоматически;
- Move переносит ownership и связанное Drop Obligation;
- initialized owned value имеет ровно одно активное Drop Obligation, если оно применимо;
- async suspension требует сохранения сведений о живых values/borrows;
- окончательные Pin, async cancellation и runtime cleanup rules остаются открытыми.

GC root registration не может подменять ownership/borrow validity. Объект может быть достижим для GC, но конкретный borrow или access всё равно может быть недействителен.

### 3.2 Memory Object и pointer provenance

0090 разделяет SSA Value, Place, Address, Memory Object и Pointer. Их identity domains неэквивалентны. Memory Object имеет identity и lifetime domain; address bits или SSA ID сами по себе не доказывают object identity, lifetime или non-aliasing.

0090 требует:
- сохранять traceable relation между derived pointer/address и исходной provenance;
- представлять lifetime/validity scope и, где применимо, range/access permissions;
- Unknown provenance обрабатывать консервативно;
- не считать ownership facts и pointer provenance взаимозаменяемыми;
- не выводить legal access из одного лишь физического address;
- не считать object lifetime, borrow lifetime, lexical scope и stack-slot reuse одним событием.

Следствие для GC: root должен удерживать корректную ссылку/handle на объект в согласованном identity domain. Numeric address сам по себе не является достаточным root contract, особенно если relocation допускается будущей стратегией.

### 3.3 Type/Layout

0094 разделяет Type identity, type semantics, data layout и ABI classification. Layout query зависит от layout environment и версии; target-specific layout нельзя незаметно использовать как target-independent факт.

Для GC это означает:
- tracing не может полагаться на неутверждённые offsets/representation;
- pointer-bearing fields должны быть распознаваемы по согласованному type/layout metadata;
- opaque/unsized/dynamic types требуют явного representation contract;
- ZST и allocation elision могут иметь identity/address implications, которые остаются Open;
- layout cache/version invalidation должна распространяться на зависимые GC metadata, если такие metadata будут вычисляться из layout.

0094 не определяет GC descriptor format, precise scanning maps или object header layout.

### 3.4 Runtime/Ownership archive summaries

В доступных сводках записано:
- Managed<T> предполагает tracing GC;
- GC управляет reachability, но не отменяет access и synchronization rules;
- для Managed objects не обещан deterministic Drop как для обычных Owned values;
- deterministic resources предлагается оборачивать в отдельные handles;
- borrowed pointer не должен переживать гарантированный lifetime без retain/clone/registration contract;
- callback, сохраняющий Cyrastra reference, требует registration lifetime и безопасного unregister/quiescence;
- FFI Owned transfer требует явного transfer contract и согласованного allocator/deallocator ownership;
- Runtime init включает Runtime Context, Memory Manager и Thread Context до optional Scheduler/Async services;
- TLS создаётся на поток и очищается по thread lifecycle;
- shutdown summary запрещает новые задачи, затем drain/cancel, завершает callbacks/resources, делает global cleanup и освобождает Runtime Context.

Эти положения являются archive-derived evidence, а не проверенным полным текстом нормативных спецификаций.

## 4. GC root categories: аудит полноты

Таблица перечисляет категории, которые должны быть явно рассмотрены. Она не утверждает, что все категории реализованы или что выбран конкретный root representation.

| Root category | Что известно | Что не определено |
|---|---|---|
| Stack/local roots | Place roots включают locals/temporaries; borrow и ownership facts CFG-based | Stack maps, safepoint maps, precise vs conservative scanning, register spill/root visibility |
| Registers | 0090 разделяет SSA и memory; machine values не равны storage objects | Как live pointer values в registers становятся roots при GC safepoint |
| Globals/statics | Place Root допускает static/global storage | Global root registry, module load/unload, initialization order, mutable globals |
| Thread-local storage | Runtime summary говорит о TLS lifecycle | TLS root enumeration, cleanup order, root visibility во время thread exit |
| Task/async state | Suspension points должны сохранять live values/borrows | Task frame layout, suspended task roots, migration between workers, cancellation transition |
| Runtime/internal handles | Runtime Context и Memory Manager упомянуты в summaries | Handle table, root ownership, handle stability, weak/strong semantics |
| FFI handles | Callback registration lifetime и quiescence отмечены в summaries | Pinning/retention API, external root registration, unregister race protocol |
| Native callbacks | Cyrastra references могут сохраняться callback-ами | Кто владеет callback root, как доказать quiescence, что происходит при module unload |
| Static/immortal objects | Static Place roots допустимы в 0083 | Immortal lifetime semantics и отличия от обычных GC roots |
| Temporary/compiler-generated values | 0083 допускает compiler temporaries | Какие temporaries survive safepoints и как IR сообщает об их root status |

**ROOT-01 (P0):** нет единого root inventory + ownership contract, связывающего категории с runtime safepoints и lifecycle transitions.

**ROOT-02 (P0):** register/SSA liveness и GC root visibility не соединены явным IR-to-runtime contract. Это критично, если runtime может собирать память во время выполнения compiled code.

**ROOT-03 (P0):** Task state, TLS и FFI callback roots должны быть согласованы с cancellation, thread exit и runtime shutdown. Сейчас это только частично представлено архивными сводками.

## 5. Managed object lifecycle

Доступные источники подтверждают tracing GC и reachability-based reclamation как общее направление для Managed<T>, но не задают полную state machine. Следующая модель — перечень состояний для анализа, а не утверждённая семантика:

1. **Allocated** — storage/object identity создана.
2. **Initializing** — object initialization ещё не завершена.
3. **Published/Reachable** — объект доступен через один или несколько допустимых roots/references.
4. **Unreachable candidate** — текущий tracing pass не обнаружил сильных roots.
5. **Reclamation eligible** — выполнены дополнительные условия безопасности, если они существуют.
6. **Reclaimed** — storage возвращено соответствующему allocator/domain.

Неизвестно, являются ли эти состояния observable, атомарными, runtime-only или вообще реализуются именно такой последовательностью.

### 5.1 Initialization и publication

0083 различает Initialized/Uninitialized/MaybeInitialized и требует tracking partial initialization, но не задаёт GC publication protocol.

Открытые вопросы:
- Может ли GC safepoint возникнуть во время object initialization?
- Как collector отличает initialized pointer fields от незаполненных storage bytes?
- Когда объект считается опубликованным для другого Thread/Task?
- Может ли constructor allocate recursively и вызвать collection до завершения outer initialization?
- Кто отвечает за cleanup при failed initialization?

**LIFE-ROOT-01 (P0):** нужен initialization/publication invariant, совместимый с 0083 initialization state и 0090 object lifetime.

### 5.2 Reachability и reclamation

Наличие Managed<T> и tracing GC не определяет:
- strong/weak/ephemeron references;
- root discovery precision;
- collection trigger;
- момент, когда unreachable object становится reclaimable;
- handling concurrent mutator changes;
- object resurrection/finalization;
- reclamation ordering.

**LIFE-ROOT-02 (P0):** unreachable и reclaimable нельзя считать синонимами до определения collector synchronization и finalization policy.

### 5.3 Finalization и deterministic resources

Архивная сводка не обещает deterministic Drop для Managed objects. Поэтому GC reclamation нельзя использовать как единственный механизм освобождения file handles, sockets, locks, FFI resources или иных внешних ресурсов.

Нужен отдельный contract для deterministic handle:
- explicit close/dispose semantics;
- ownership transfer;
- idempotency/double-close behavior;
- behavior при panic/error/cancellation;
- interaction с object lifetime и finalization;
- fallback policy при забытом explicit cleanup.

Не определено, будет ли у Managed object finalizer и какие гарантии порядка, потока и ошибок он получит.

**LIFE-ROOT-03 (P0):** разделить object memory reclamation и deterministic resource cleanup; не привязывать correctness внешних ресурсов к timing GC.

## 6. Relocation, Pin и raw pointer boundary

0083 оставляет окончательный Pin/self-referential contract открытым. 0090 требует provenance и object lifetime tracking, но не выбирает moving или non-moving storage strategy.

Перед выбором relocation strategy нужно определить:
- какие reference/handle forms могут пережить safepoint;
- какие raw pointers запрещено удерживать через safepoint;
- как отслеживаются derived pointers и interior pointers;
- как обновляются roots при relocation;
- как Pin блокирует relocation и на какой scope;
- что происходит с pinned object после завершения pin region;
- как FFI/native code получает стабильный address;
- как object identity сохраняется при изменении address;
- как optimizer сохраняет provenance и root metadata.

**RELOC-01 (P0):** relocation contract должен связать 0083 borrow/Pin, 0090 provenance/object identity и runtime root updates.

**RELOC-02 (P0):** пока не определены root representation и relocation protocol, нельзя выбирать moving collector или обещать стабильность address для всех Managed references.

Это не означает, что moving GC предпочтительнее. Non-moving также требует root inventory, lifetime, allocator ownership и reclamation safety.

## 7. Runtime domains, Threads, Tasks и FFI

### 7.1 Runtime Instance isolation

Архивная сводка 0058 описывает ApplicationHost/ApplicationInstance, runtime isolation и resource domains, но 0058 остаётся Unverified.

Нужно определить:
- принадлежит ли каждый Managed object ровно одному Runtime Instance;
- может ли reference перейти в другой instance;
- если да, то через copy, serialization, shared external handle или другой механизм;
- может ли один collector scan/reclaim objects другого instance;
- как устроены cross-instance cycles;
- что происходит при shutdown instance с внешними references;
- разделяются ли allocator и GC heaps.

**DOMAIN-01 (P0):** owner/domain принадлежность Managed object и cross-instance transfer должны быть определены до multi-instance-safe GC.

### 7.2 Threads и Tasks

Task и Thread различаются в архивных summaries; async task может мигрировать между worker threads в рамках scheduler proposal. Но GC root contract для миграции не установлен.

Нужно определить:
- является ли root registration thread-affine или task-affine;
- как suspended task frame удерживает references;
- как roots переносятся при task migration;
- как worker thread exit координируется с root unregister;
- как cancellation сохраняет roots до завершения cleanup;
- как исключается reclaim во время перехода между executors.

**DOMAIN-02 (P0):** Task roots не должны зависеть только от текущего OS thread, если Task может переживать thread или мигрировать.

### 7.3 FFI и callbacks

Archive-derived rules требуют explicit registration lifetime и unregister/quiescence для callbacks, удерживающих Cyrastra references. Это не задаёт конкретный API.

Нужно определить:
- strong vs weak external root registration;
- owner registration token;
- concurrency-safe unregister;
- callback in-flight accounting/quiescence;
- interaction с module unloading и Runtime shutdown;
- поведение при callback re-entry;
- может ли external native storage содержать traced references и как collector узнаёт о них.

**DOMAIN-03 (P0):** FFI roots должны иметь explicit lifetime protocol; нельзя полагаться на scanning произвольной native memory.

## 8. Междокументные зависимости и authority gaps

| Concern | Primary owner / required sources | Missing contract |
|---|---|---|
| Place and initialized state | 0083 | GC-visible initialization/publication state |
| Object identity/lifetime/provenance | 0090, 0050, 0051 | GC handle/root relation and relocation |
| Pointer-bearing field discovery | 0094, 0076, 0077 | Trace descriptors and representation guarantees |
| Stack/register liveness | 0089, 0091, 0092, 0096 | Safepoint/root map contract |
| Borrow and Pin | 0027, 0083 | Pin scope, relocation prohibition, raw pointer escape |
| Task frame roots | 0039, 0040, 0041, 0106 | Suspension/migration/cancellation integration |
| TLS roots | 0041, 0044 | Root enumeration and thread teardown ordering |
| FFI/callback roots | 0015, 0030, 0032, 0043, 0051 | Registration, quiescence, allocator/domain contract |
| Runtime instance ownership | 0058, 0041 | Per-instance heap/collector/handle ownership |
| Shutdown | 0041, 0044, 0056 | Root drain, callback quiescence, final cleanup ordering |
| Deterministic resources | 0027, 0041, 0056 | Handle semantics separate from GC finalization |

Authority table is a work allocation proposal, not an accepted normative ownership map.

## 9. Consolidated findings and priorities

| ID | Priority | Finding | Required outcome |
|---|---|---|---|
| ROOT-01 | P0 | Root categories have no unified ownership/enumeration contract | Root inventory and root lifecycle model |
| ROOT-02 | P0 | SSA/register liveness not connected to runtime safepoints | Compiler/runtime safepoint and root-map contract |
| ROOT-03 | P0 | Task/TLS/FFI roots not integrated with lifecycle transitions | Root registration and teardown protocol |
| LIFE-ROOT-01 | P0 | Initialization/publication visibility is undefined | Safe construction and publication invariant |
| LIFE-ROOT-02 | P0 | Unreachable vs reclaimable distinction is undefined | Collector synchronization and reclamation eligibility |
| LIFE-ROOT-03 | P0 | GC reclamation vs deterministic resource cleanup | Separate Managed memory and resource handle semantics |
| RELOC-01 | P0 | Pin/provenance/root updates are not integrated | Relocation and pointer validity contract |
| RELOC-02 | P0 | Collector movement policy cannot yet be chosen | Resolve representation and address stability constraints |
| DOMAIN-01 | P0 | Managed object Runtime Instance ownership undefined | Heap/domain ownership and transfer contract |
| DOMAIN-02 | P0 | Task roots and worker migration are not reconciled | Task-affine root persistence and migration rules |
| DOMAIN-03 | P0 | FFI callback root lifecycle incomplete | Registration token, quiescence, shutdown and unload contract |

P0 означает prerequisite для sound cross-component GC design, а не утверждение, что в проекте уже существует failing implementation.

## 10. Рекомендуемая последовательность решений

1. **Root inventory and ownership:** перечислить root categories, владельца каждого root, регистрацию и момент освобождения.
2. **Safepoints and compiler metadata:** определить точки возможной collection и представление live references в stack/register/SSA/Task state.
3. **Object identity and handles:** определить stable object identity отдельно от physical address и классы handle/reference.
4. **Initialization/publication:** определить, когда partially initialized objects становятся видимыми collector и другим потокам.
5. **Pin/provenance/relocation:** определить address stability и raw-pointer rules до выбора movement policy.
6. **Runtime domains:** определить per-instance heap ownership и cross-instance reference/transfer.
7. **Task/TLS/FFI lifecycle:** определить migration, cancellation, thread exit, callback unregister и quiescence.
8. **Reclamation/finalization/resources:** определить переход unreachable → reclaimable и отделить deterministic resource cleanup.
9. **Only then evaluate collector strategies:** сравнить варианты после закрытия семантических и runtime constraints.

## 11. Критерии закрытия аудита

Аудит можно считать разрешённым только когда:
- каждая root category имеет явное ownership/lifetime rule;
- compiler/runtime interface определяет safepoints и root visibility для stack, registers, Task frames и globals;
- object identity независима от address и стабильна при разрешённых transformations;
- initialization/publication не допускает tracing invalid/uninitialized reference fields;
- Pin, provenance, raw pointers и relocation согласованы;
- Runtime Instance ownership и cross-instance transfer определены;
- TLS, callbacks, FFI handles и cancellation имеют race-safe teardown contracts;
- Managed reclamation отделён от deterministic resource cleanup;
- conformance tests покрывают root retention/removal, task migration, thread exit, callback quiescence, shutdown и invalid pointer/root transitions;
- решения явно помечены Proposed/Accepted и привязаны к owning specifications.

## 12. Явные не-решения

Этот аудит не выбирает:
- mark-sweep, copying, mark-compact, generational, concurrent, incremental или region-based GC;
- moving или non-moving collection;
- precise или conservative scanning;
- stop-the-world или concurrent safepoints;
- finalizers, resurrection semantics или finalizer ordering;
- object header, handle table, stack map или root descriptor format;
- per-thread, per-task, per-instance или process-global heap topology.

Эти вопросы остаются открытыми до разрешения зависимостей выше.
