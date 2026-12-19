# Cyrastra — углублённый технический аудит архитектуры

**Контекст проекта:** Astra 6.3 in arena ai
**Дата:** 2026-12-19 UTC
**Рабочая ветка:** `arena/05ddf818-cyrastra` (закреплена Arena; ответвлена от `develop` на `414adfa863251e722ba66b8ee2ab26bef16898c5`)
**Статус:** независимый технический review черновиков и рекомендаций. Это не утверждение владельцем семантики, не source-verification sign-off и не свидетельство реализации.

## 1. Краткое заключение

Проверен фактический критический путь спецификаций в fetched PR #4: CYR-DOC-0074, 0083–0096, 0105 и 0106; дополнительно — два Smart Passing документа PR #3. Текущая ветка `develop` при этом остаётся базовым checkout, в котором нет исходников компилятора, тестов или сборки. Полные мастер-DOCX и отдельные оригиналы WritingBlock недоступны в Git checkout; их содержимое здесь не подтверждается.

**Архитектура не готова к общему компилятору**, но допускает ограниченный синхронный source-to-executable прототип. Документы содержат разумные инварианты и границы ответственности, однако существенные контракты прямо остаются Open. Не следует «закрывать» их редактурой формулировок.

Проверка не обнаружила доказанного прямого противоречия между Place Model, IR Memory/Provenance и Smart Passing. Главный дефект — **недостаточная определённость и отсутствие согласованного интерфейса доказательств**, а не наличие уже доказанной несовместимой семантики.

### Технические решения, рекомендуемые для ближайшего инженерного этапа

Это предложения для минимального прототипа, а не Accepted правила полного языка:

1. MVP синхронный, скалярный и без heap: в нём нет GC, указателей, ссылок, async и FFI.
2. Пока ownership/borrow и provenance контракты не согласованы, MVP не делает обещаний о безопасных ссылках или управлении объектами.
3. LLVM — целевой backend; LLVM отвечает за целевой codegen, register allocation и object emission. Cyrastra сохраняет собственный verifier и семантические проверки до LLVM lowering.
4. Не реализовывать отдельный MIR/register allocator до появления обоснованного требования второго backend или конкретной LLVM-ограниченности.
5. Smart Passing в MVP выключен; логический режим передачи сначала фиксируется семантикой, физическая оптимизация не меняет его.
6. Инкрементальное кеширование и bootstrap Stage 1/2 — после повторяемого однопроходного compile-link-run.

## 2. Технические находки

### TECH-01 — Ownership и hybrid GC не образуют пока проверяемый контракт

**Источники:** CYR-DOC-0083 §§2.2, 8.5, 9, 16; CYR-DOC-0090 §§4.3, 13, 17; архивные записи CYR-DOC-0048/0049; CYR-DOC-0106 §§12, 17.

**Проблема:** Place/Borrow draft оставляет Pin, async cancellation, runtime cleanup и raw-pointer/FFI открытыми. IR memory draft разделяет Place, Memory Object и Address, но не задаёт GC roots, safepoints, tracing, write barriers, relocation или interaction со ссылками и borrow. В доступном standalone corpus не обнаружен единый спецификационный контракт hybrid GC. Запись «Managed<T> + tracing GC» в истории не подкреплена доступным нормативным источником.

**Последствия:** нельзя определить, что является корнем, какие ссылки переживают collection, может ли объект перемещаться, как инвалидируются указатели, когда запускается Drop и как действуют async/FFI callbacks.

**Зависимости:** type system, ownership/borrow checker, allocator/runtime, provenance, Smart Passing, async lowering, FFI, optimizer.

**Варианты:** (A) отложить GC; (B) отделить owned deterministic значения от managed handles и определить взаимодействие; (C) сразу проектировать moving collector со всеми корнями и safepoints.

**Рекомендация:** A для MVP; B как отдельная архитектурная задача до включения managed-типа в язык. Не проектировать moving GC без pinned/handle и pointer invalidation контракта.

**Проверка:** тесты root liveness, ссылка через safepoint, relocation, Pin, borrow через suspension, Drop при освобождении, FFI ownership и конкурентный доступ. До принятия модели такие тесты не специфицируют поведение и не должны подменяться прототипом.

### TECH-02 — Place, provenance и alias analysis имеют совместимую идею, но нет evidence ABI

**Источники:** CYR-DOC-0083 §§5, 11, 13–15; CYR-DOC-0090 §§5–7, 12, 15–19; CYR-DOC-0093 §§5–7, 12, 16–18.

**Проблема:** документы намеренно различают source Place, память, адрес, указатель и alias result. Но формат доказательства, его scope/revision, lifetime, invalidation и способ переноса из frontend в IR не определены. В 0083 отдельно остаётся вопрос Unknown vs MayOverlap; 0090/0093 также оставляют Unknown vs MayAlias открытым.

**Последствия:** разные проходы могут различно понимать Unknown; оптимизатор или Smart Passing может применить устаревшее NoAlias/escape доказательство.

**Зависимости:** lowering, alias/effect analysis, optimizer, Smart Passing, target ABI и incremental cache.

**Варианты:** (A) один общий versioned evidence record; (B) раздельные схемы с явно определёнными адаптерами; (C) до формализации использовать только консервативные неизвестные результаты.

**Рекомендация:** разделить семантических владельцев и формат данных: 0083 — Place/borrow legality; 0090 — Memory Object/address/provenance/access; 0093 — alias query results; 0074 — потребитель evidence для physical plan. Для MVP выбирать C. В дальнейшем утвердить версионированный evidence contract; неизвестное не трактовать как доказательство безопасности.

**Проверка:** stale evidence после изменения CFG, layout, call summary или pointer derivation отвергается; Unknown никогда не превращается в NoAlias; тесты на same Place, field projection, dynamic index, FFI pointer и объектный lifetime.

### TECH-03 — Smart Passing не противоречит другим слоям, но не имеет исполнимого API

**Источники:** CYR-DOC-0074 §§4–14, 18–20; CYR-DOC-0088 §§4–12; CYR-DOC-0095 §§7–9, 17–20; PR #3 `Smart_Passing_Architecture_Audit.md` и `Smart_Passing_Technical_Register.md`.

**Проблема:** 0074 верно отделяет Semantic Passing от Physical Passing и объявляет compiler validator финальной властью. Но Physical Passing Plan — концептуальная схема без завершённого API/versioning. В 0095 есть отдельная ABI classification/validation, поэтому граница между семантической проверкой плана и target ABI проверкой должна быть точной. PR #3 называет package boundary принятым, но в PR нет review submission, а 0074 оставляет API открытым; текущий запрос владельца подтверждает Smart Passing как направление, но не доказывает утверждение отдельного пакета.

**Последствия:** отдельный package API может дублировать semantic validator или связывать компилятор с неутверждённым physical plan schema.

**Зависимости:** ownership, layout, ABI, frontend ordering, IR lowering, backend и build.

**Варианты:** отдельный внутренний пакет; внутренний compiler module; сначала интерфейс-плагин без обещания отдельной поставки.

**Рекомендация:** сохранить 0074 владельцем passing semantics, 0095 — владельцем target ABI classification, а compiler validator сделать композицией проверок. Отдельную упаковку считать Proposed до явного принятия. Smart Passing не включать в MVP.

**Проверка:** negative tests для borrow→move, physical indirection не равна borrow, stale PPP, incompatible ABI, missing provenance, invalid Drop/cleanup и корректно выбранный conservative fallback.

### TECH-04 — Lowering contract запрещает guessing, но IR ещё не определён до уровня реализации

**Источники:** CYR-DOC-0088 §§4–14; CYR-DOC-0089 §§4–17; CYR-DOC-0091 §§4–17; CYR-DOC-0083 §§10–16.

**Проблема:** 0088 требует готовых type/name/CFG/ownership facts и отклонять lowering при их отсутствии. Однако 0089 оставляет 18 решений открытыми: opcode/type rules, terminators, effect model, ownership/Drop encoding, verifier boundary и др. 0088 оставляет 18 lowering решений; 0091 оставляет edge/terminator/dominance details. Это достаточная архитектура для ограниченного прототипа, но не достаточная нормативная база для общего frontend lowering.

**Последствия:** frontend и backend могут независимо реализовать несовместимые операции; verifier не сможет однозначно проверить semantics-preservation.

**Зависимости:** typed AST, control flow, effect model, memory, ownership, optimizer, ABI.

**Варианты:** (A) завершить весь общий IR до кода; (B) определить минимальный закрытый core profile для MVP; (C) начать код и договориться о семантике после.

**Рекомендация:** B. Зафиксировать scalar-only профиль: module/function/block, integer/bool constants, arithmetic/comparison, direct call, branch/conditional branch, return; точные overflow/div-by-zero, typing, effects, edge arguments и verifier rejection. Не вводить Move/Borrow/Drop opcodes для типов, которых MVP не поддерживает.

**Проверка:** verifier независим от frontend; positive/negative IR fixtures; CFG/dominance проверка; compile-run corpus совпадает с oracle для скалярных выражений и вызовов.

### TECH-05 — ABI и LLVM должны иметь один выбранный target profile

**Источники:** CYR-DOC-0094 §§10–20; CYR-DOC-0095 §§7–23; CYR-DOC-0096 §§5–28; CYR-DOC-0105 §§7, 17.

**Проблема:** 0095 оставляет 34 ABI решения открытыми, включая convention/profile и parameter/result classification. 0096 одновременно описывает внутренние MIR, instruction selection, register allocation и frame layout, но называет LLVM первым backend; LLVM-specific lowering и compatibility tests остаются открытыми.

**Последствия:** риск одновременно реализовать LLVM backend и большую часть собственного backend; ABI решения нельзя проверить без конкретной target triple/data layout/OS ABI/linker.

**Зависимости:** layout, calls, Smart Passing, FFI, object/link, Stage 0.

**Варианты:** свой machine backend; LLVM as backend; LLVM IR generation через pinned CLI tools как прототип.

**Рекомендация:** LLVM as backend. Cyrastra проверяет собственные semantics до lowering; LLVM получает только валидированный IR/target config и не становится источником language rules. Отложить собственный MIR/allocator. Выбрать один target profile и закрепить LLVM major/minor, linker и sysroot до первой ABI-реализации.

**Проверка:** deterministic ABI fixtures для функций и возвращаемых значений, target mismatch rejection, LLVM verifier, object/link/run интеграционный тест, сравнение source-level ожидаемого поведения.

### TECH-06 — Stage 0 не может быть надёжно спланирован до определения supported subset и инструментов

**Источники:** CYR-DOC-0105 §§4–7, 14–17; решения SH-001…SH-024; CYR-DOC-0096.

**Проблема:** язык Stage 0, Stage 1 feature subset, target/toolchain, IR versioning и bootstrap trust остаются Open. Текущая среда не содержит `llvm-config`, `clang`, `llc`, `llvm-as`, `rustc` или `cargo`; есть C++ compiler. Это ограничение именно текущей среды, а не доказательство отсутствия этих инструментов у владельца.

**Последствия:** выбор Rust/C++/другого host языка сейчас не может быть проверен здесь; незакреплённый LLVM/ABI делает «Stage 0 готов» невоспроизводимым.

**Зависимости:** MVP language subset, IR, target profile, linker/runtime, build provenance.

**Варианты:** Rust с закреплённой LLVM binding версией; C++ с закреплённым LLVM SDK; prototype generator текста LLVM IR + pinned инструменты.

**Рекомендация:** сначала закрыть SH-002/004/005/009 — subset, backend/toolchain и target/IR identity. Для самого первого proof-of-concept предпочтителен простой Stage 0 без отдельной package infrastructure; язык выбрать по установленному toolchain и CI, а не по популярности. Не заявлять Rust/C++ выбор как утверждённый.

**Проверка:** воспроизводимая чистая сборка; toolchain/version manifest; compiler rejects unsupported syntax с диагностикой; компиляция Stage 1 subset и трассировка provenance артефактов.

### TECH-07 — Области, которые можно вести независимо

После фиксации узкой грамматики можно реализовывать source manager, diagnostics/span model, lexer, parser, AST, name resolution, базовый scalar type checker, CLI для одного файла и test harness. Можно экспериментировать с IR verifier на локальном профиле, не утверждая совместимость с будущим полным IR.

Не следует параллельно строить полноценный borrow checker, GC, raw pointers, async, FFI, incrementality или generic monomorphization: они требуют нерешённых contracts, перечисленных в TECH-01…06.

### TECH-08 — Пересекающиеся обязанности не всегда являются дублированием

- **0083 Place overlap / 0090 memory alias facts / 0093 alias results:** разделение уровней корректно только если каждое NoAlias/Disjoint доказательство имеет одного производителя и потребитель не повышает certainty.
- **0074 Smart Passing / 0095 ABI:** 0074 может выбрать только внутри ABI legality space; compiler validator проверяет семантический план, ABI слой классифицирует target call. Не дублировать оба как самостоятельный authority над layout или ownership.
- **0089 core operations / 0090 memory semantics / 0091 CFG:** 0089 задаёт операции и structural skeleton; 0090 — memory effects/provenance; 0091 — CFG facts. Требуется точный cross-reference для каждой operation family.
- **0088 lowering / 0085 frontend pipeline:** 0085 управляет стадиями и зависимостями; 0088 — preservation boundary. Не повторять правила типизации/ownership внутри lowering.
- **0096 machine code generation / выбранный LLVM backend:** для LLVM-first продукта полный контракт собственного MIR/RA преждевременен, если это не отдельный backend.
- **PR #3 internal package claim:** отдельная поставка/пакет Smart Passing — вопрос реализации/организации, не семантическая необходимость; текущие материалы не достаточны, чтобы считать его однозначно одобренным владельцем.

## 3. Точные корректировки, требующие переноса в corpus PR #4

Эти исходники отсутствуют в текущей рабочей копии; поэтому здесь зафиксирована конкретная коррекция, а не скрытая правка удалённых файлов.

1. `docs/Cyrastra_Project_Wide_Audit.md`, раздел `CYR-DOC-0083 v0.2` (старый progress entry): диапазон `PLACE-001…PLACE-020` оставить только как исторический срез с датой; добавить актуальную пометку, что 0083 v0.2 объявляет `PLACE-001…PLACE-025` открытыми, а `PLACE-021…PLACE-025` добавлены позднее/связаны с памятью и Place.
2. `docs/Cyrastra_Specification_Recovery_Plan.md`, запись CYR-DOC-0083: то же уточнение диапазона; не удалять старую запись молча и не считать решения закрытыми.
3. `CYR-DOC-0096`: для первоначальной реализации явно указать LLVM adapter path и отложить собственные MIR/RA/emission до решения о backend, чтобы не смешивать требования общего language IR с планом второго backend.
4. `CYR-DOC-0074` и PR #3 Smart Passing audit: разделить статус «Smart Passing как семантическая архитектура» и «отдельный internal system package»; второе пометить Proposed до однозначного owner decision.
5. Добавить единую заметку, что GC specification/contract отсутствует в проверенном корпусе; managed/GC направление оставить архитектурным предпочтением, а не реализуемой feature contract.

## 4. Минимальный технический план до работающего исполняемого файла

### Slice S0 — синхронный scalar compiler

Поддержка: `i32`, `bool`, literals, функции, локальные `let`/`var`, арифметика, сравнение, `if/else`, вызовы, `return`, один `main`. До тестирования принять конкретное поведение signed overflow и division by zero. Вне среза: references, pointers, heap, GC, user-defined aggregates, generics, async, FFI, `Result`.

**Pipeline:** file/source manager → lexer → parser/AST → name resolution → type checking → typed AST → minimal CFG IR → verifier → LLVM IR lowering → LLVM object/codegen → linker → executable.

**Проверяемые этапы:**

1. Lexer/parser golden tests (валидные и invalid source).
2. Resolver/typechecker diagnostics (undefined/duplicate name, argument/return mismatch, invalid condition).
3. IR verifier tests (bad type, edge arity, missing terminator, invalid return, dominance violation).
4. LLVM lowering tests for arithmetic, branch, function calls and return.
5. End-to-end compile-link-run tests; test outputs, not just successful compilation.
6. Clean rebuild reproducibility; только после этого проектировать cache/incremental mode.

### Приоритетный task map

| ID | Приоритет | Работа | Зависимости | Критерий завершения |
|---|---|---|---|---|
| T0-1 | P0 | Закрепить MVP subset и unsupported features | Owner review | Небольшой normative subset, overflow/division/return rules и отрицательные примеры определены. |
| T0-2 | P0 | Выбрать один target/ABI/LLVM toolchain profile | T0-1, доступность CI | Зафиксированы triple, data layout, ABI, LLVM, linker/sysroot; CI может проверить. |
| T0-3 | P0 | Утвердить минимальный IR op/effect/verifier profile | T0-1 | IR fixtures и verifier rules независимы от frontend и backend. |
| T1-1 | P1 | Source manager, diagnostics, lexer, parser | T0-1 | Golden tests для syntax/locations/errors. |
| T1-2 | P1 | Name resolution, scalar type checking, typed AST | T1-1 | Positive/negative semantic fixture suite. |
| T1-3 | P1 | CFG IR lowering + verifier | T0-3, T1-2 | All supported constructs lower; malformed IR rejected. |
| T1-4 | P1 | LLVM lowering, object and linker integration | T0-2, T1-3 | Executable builds and runs via CI end-to-end test. |
| T1-5 | P1 | CLI `cyrastra` single-file mode | T1-4 | Stable diagnostics, exit codes, explicit output path. |
| T2-1 | P2 | Ownership/Drop for chosen aggregate/value types | T0-3 + semantic contracts | Move/use-after-move/drop tests pass before references are introduced. |
| T2-2 | P2 | C ABI/FFI | T0-2, ownership and layout | ABI interoperability tests on initial target. |
| T3-1 | P3 | GC, async, incremental build, self-hosting, multi-target | Stable T1/T2 | Dedicated conformance, reproducibility, stress and benchmark evidence. |

## 5. Решения, которые не следует преждевременно замораживать

1. Moving vs non-moving GC, managed reference syntax, rooting and safepoints.
2. Pin semantics and async task migration/cancellation.
3. Source-level raw pointer provenance and pointer/integer round-tripping.
4. `Copy`/`Move` observability, user-defined Drop and partial moves.
5. Whether Smart Passing is separate package or compiler module.
6. Exact language-wide ABI stability promises and generic/async FFI.
7. Full standalone machine IR/backend while LLVM is the selected initial backend.
8. Incremental compilation cache key and persistence before semantic identities/dependency invalidation are implemented.

## 6. Валидация и статус

- Этот review проведён по текстам ключевых draft sections и open decision lists fetched PR #4, плюс Smart Passing audit/register из PR #3. Это не проверка оригинальных DOCX.
- Проверки репозитория ранее подтвердили отсутствие исходников, build files, test suite и CI в checkout `develop`.
- Текущая среда: C++ compiler доступен; LLVM tools и Rust/Cargo не установлены. LLVM/Stage 0 build не запускались.
- Ни один предложенный контракт в этом документе не объявляется Accepted, Implemented или Tested. Критерии выше — план будущего доказательства.
- Историческое уточнение `PLACE-001…PLACE-020` vs `…025` зафиксировано; PR #4 source-файлы не менялись в этой рабочей копии.
