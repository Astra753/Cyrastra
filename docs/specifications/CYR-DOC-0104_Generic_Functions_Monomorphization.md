<!-- CYR-DOC-0104 | 0.1 | Archive-derived standalone edition -->

# Cyrastra Generic Functions & Monomorphization Semantics Specification v0.1

- **Canonical ID:** CYR-DOC-0104
- **Version:** 0.1
- **Lifecycle:** Draft / Proposed
- **Source verification:** Partial — complete draft section survives in the consolidated master archive; independent original WritingBlock/file not confirmed.
- **Provenance:** Extracted without substantive rewriting from `docs/Cyrastra_Final_Documents.md` (master archive v1.2), section 24. This is an archive-derived standalone edition, not a recovered original.
- **Related specifications:** CYR-DOC-0073, CYR-DOC-0075, CYR-DOC-0059
- **Last updated:** 2026-12-19

> **Authority notice:** This document preserves the available Draft / Proposed content for independent tracking. Its presence as a standalone file does not make its proposals Accepted. Normative decisions and unresolved grammar/type-system contracts must be reconciled with the related specifications before acceptance.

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
