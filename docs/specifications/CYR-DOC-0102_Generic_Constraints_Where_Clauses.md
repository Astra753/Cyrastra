<!-- CYR-DOC-0102 | 0.1 | Archive-derived standalone edition -->

# Cyrastra Generic Constraints & Where Clauses Semantics Specification v0.1

- **Canonical ID:** CYR-DOC-0102
- **Version:** 0.1
- **Lifecycle:** Draft / Proposed
- **Source verification:** Partial — complete draft section survives in the consolidated master archive; independent original WritingBlock/file not confirmed.
- **Provenance:** Extracted without substantive rewriting from `docs/Cyrastra_Final_Documents.md` (master archive v1.2), section 16. This is an archive-derived standalone edition, not a recovered original.
- **Related specifications:** CYR-DOC-0073, CYR-DOC-0082
- **Last updated:** 2026-12-19

> **Authority notice:** This document preserves the available Draft / Proposed content for independent tracking. Its presence as a standalone file does not make its proposals Accepted. Normative decisions and unresolved grammar/type-system contracts must be reconciled with the related specifications before acceptance.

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
