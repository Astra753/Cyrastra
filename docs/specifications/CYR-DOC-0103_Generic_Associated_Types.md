<!-- CYR-DOC-0103 | 0.1 | Archive-derived standalone edition -->

# Cyrastra Generic Associated Types & Associated Type Semantics Specification v0.1

- **Canonical ID:** CYR-DOC-0103
- **Version:** 0.1
- **Lifecycle:** Draft / Proposed
- **Source verification:** Partial — complete draft section survives in the consolidated master archive; independent original WritingBlock/file not confirmed.
- **Provenance:** Extracted without substantive rewriting from `docs/Cyrastra_Final_Documents.md` (master archive v1.2), section 22. This is an archive-derived standalone edition, not a recovered original.
- **Related specifications:** CYR-DOC-0080, CYR-DOC-0082
- **Last updated:** 2026-12-19

> **Authority notice:** This document preserves the available Draft / Proposed content for independent tracking. Its presence as a standalone file does not make its proposals Accepted. Normative decisions and unresolved grammar/type-system contracts must be reconciled with the related specifications before acceptance.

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
