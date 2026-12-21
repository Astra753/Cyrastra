# Cyrastra — Philosophy and Positioning

**Document type:** Vision and positioning  
**Status:** Proposed project-level formulation; requires explicit owner approval before being treated as a normative specification.  
**Scope:** Explains why Cyrastra exists, what it aims to distinguish itself by, and which principles should guide language and compiler design.

> **Working tagline:** Performance without compromise.  
> **Core idea:** A programmer should control the program, not fight the language.

## 1. Executive statement

Cyrastra is designed as a general-purpose, performance-first programming language that aims to combine efficient native execution, memory safety, readable code, and explicit control over system behavior.

Its purpose is not to imitate one existing language or to claim that it is already faster, safer, or simpler than established alternatives. Cyrastra explores a coherent design in which high performance, safety, and developer productivity are treated as joint engineering goals rather than mutually exclusive choices.

The project is guided by one central ambition:

**Make efficient and safe programming a natural way to write software, without hiding important costs or removing the programmer's ability to control them.**

## 2. Why Cyrastra should exist

Modern languages make different trade-offs:

- Some provide direct low-level control but place a substantial burden on the programmer to manage memory and avoid undefined behavior.
- Some provide strong compile-time safety but require developers to work within strict ownership and type-system rules.
- Some prioritize concise syntax and rapid development while relying on a runtime or garbage collector that may not suit every workload.
- Some provide extensive interoperability, but crossing language and runtime boundaries can introduce ABI, ownership, performance, and deployment complexity.

Cyrastra is an attempt to explore a balanced alternative:

1. Native performance should be a primary design constraint.
2. Safe behavior should be the default wherever it can be enforced statically.
3. Low-level control should remain available when a task genuinely requires it.
4. Ordinary code should remain readable and unsurprising.
5. Existing libraries and platform capabilities should be accessible through explicit, well-defined interoperability mechanisms.

These are design objectives, not claims of achieved performance or completed implementation.

## 3. The five design pillars

### 3.1 Performance by design

Cyrastra is performance-first. Its architecture is intended to support efficient native code generation and predictable costs.

Relevant design elements include:

- Static typing by default, with type inference where appropriate.
- Static generics and monomorphization.
- A dedicated Cyrastra IR between semantic analysis and backend code generation.
- LLVM as the first planned backend, behind a backend interface that can permit other backends later.
- Smart Passing, separating semantic value/ownership rules from the compiler's physical argument-passing choices.
- Explicit runtime and allocation models rather than assuming that every program must depend on a large managed runtime.

Performance claims must ultimately be demonstrated with working implementations, representative benchmarks, and comparisons under reproducible conditions.

### 3.2 Safety without unnecessary friction

Cyrastra's memory model is intended to combine compile-time and runtime techniques where each is appropriate.

The documented design vocabulary includes:

- Ownership and move semantics.
- Immutable and mutable borrowing with lifetime constraints.
- Shared and atomic shared ownership forms.
- A managed-memory path associated with garbage collection.
- Explicit pointer and unsafe facilities for operations that cannot be expressed safely through the ordinary model.
- Result and Option types for explicit error and optional-value handling.

The goal is not to eliminate every unsafe operation. It is to make the safe path clear, make unsafe boundaries visible, and define the obligations associated with lower-level control.

The exact interaction between ownership, borrowing, managed memory, asynchronous execution, and FFI must be formalized and tested before the model can be considered complete.

### 3.3 Control when it matters

Cyrastra aims to make common tasks straightforward without making advanced control inaccessible.

The programmer should be able to work at several levels:

- High-level application code using standard abstractions.
- Performance-sensitive code using static types, generics, and explicit data layouts.
- Systems code using allocators, platform APIs, ABI and FFI facilities.
- Carefully isolated unsafe code when direct pointer or hardware-level operations are required.

Abstractions should not conceal costs that materially affect correctness, latency, memory use, or deployment.

### 3.4 Readability and predictability

Cyrastra aims for a clean, readable syntax and consistent language rules.

The design direction includes:

- Clear declarations and type annotations where they add value.
- Type inference where it improves readability without making behavior ambiguous.
- Consistent naming conventions.
- Optional semicolons in the documented syntax direction.
- Explicit error handling through Result and Option.
- Clear separation between language semantics and compiler optimizations.

The compiler may optimize physical execution, but such optimizations must preserve the program's specified semantics. In particular, Smart Passing must not silently change ownership, copy semantics, value preservation, or lifetime behavior.

### 3.5 Practical universality and interoperability

Cyrastra is intended as a general-purpose language rather than a language restricted to one application domain.

The broader project scope includes:

- Native applications and system software.
- Server-side and networking software.
- Cross-platform applications.
- Data processing and tooling.
- GUI applications and declarative UI tooling.
- WebAssembly and other planned targets, subject to implementation and platform validation.

Interoperability is a major part of this ambition. The project documents a Cyrastra Bridge direction with three distinct mechanisms:

1. **Native Binding** — binding to existing native interfaces and libraries.
2. **Source Translation** — translating supported source constructs where a defined translation path exists.
3. **Compatibility Runtime** — providing runtime support required by selected foreign-language environments.

The documented target-language list includes C, C++, Python, Rust, Java, C#, and JavaScript. This list describes intended compatibility scope, not a guarantee that arbitrary libraries in those languages can already be imported or translated automatically.

Cyrastra must distinguish its own ABI from public FFI contracts, and must define ownership transfer, error propagation, callbacks, threading, runtime dependencies, and deployment behavior at language boundaries.

## 4. Distinctive design mechanisms

The following mechanisms are especially important to Cyrastra's identity. Their presence in project documents does not imply implementation.

### 4.1 Smart Passing

Smart Passing separates two concerns:

- **Semantic Passing:** the language-level meaning of passing a value, including ownership, borrowing, copying, and lifetime.
- **Physical Passing:** the compiler's choice of machine-level representation and transport, such as registers, stack slots, indirect passing, temporary materialization, direct construction, or copy/move elision.

The compiler may choose an efficient physical strategy only when it preserves the specified semantic contract.

This is intended to avoid forcing programmers to encode machine ABI details into ordinary source code while retaining predictable value and ownership semantics.

### 4.2 Hybrid Memory Management

Cyrastra's design explores multiple memory-management modes rather than forcing every use case into a single mechanism:

- Ownership and borrowing for statically controlled lifetimes.
- Shared ownership where multiple owners are required.
- Atomic shared ownership for cross-thread reference-count coordination, without implying that the shared object itself is thread-safe.
- Managed memory for selected object graphs or use cases requiring tracing garbage collection.
- Explicit unsafe pointers for low-level operations under defined safety contracts.

The final model must specify how these modes interact, including destruction, cycles, pinning, asynchronous suspension, FFI, and thread safety.

### 4.3 Cyrastra IR and backend separation

Cyrastra plans a dedicated intermediate representation between the language frontend and code-generation backends.

This separation is intended to:

- Keep language semantics independent of a single code generator.
- Provide a stable place for verification and optimization.
- Allow LLVM to serve as the first backend without making the language definition identical to LLVM.
- Leave room for future backends if the project later justifies them.

The IR, its verifier, and its lowering contracts remain implementation work.

### 4.4 Task and Thread separation

The concurrency model distinguishes a logical **Task** from an operating-system **Thread**.

An asynchronous task is not defined as a promise to create a new system thread. A runtime scheduler or executor may run tasks using different execution strategies. This distinction is intended to support scalable asynchronous programs while preserving access to explicit threading where required.

The scheduler, cancellation, structured concurrency, blocking operations, and FFI thread-safety contracts still require integrated formalization.

### 4.5 Static generics and monomorphization

The documented generic model is static and uses monomorphization as its intended implementation strategy. Trait-based abstractions and dynamic dispatch may coexist where their respective contracts require them.

This is a design direction; code-size trade-offs, specialization policy, coherence rules, and object-safety constraints remain subjects for specification and testing.

### 4.6 Developer-oriented build experience

Cyrastra's build UX aims to keep ordinary project workflows simple:

- A primary `cyrastra` CLI.
- `cyrastra.toml` as the project manifest.
- `cyrastra.lock` for dependency locking.
- Incremental compilation by default.
- One primary executable in `build/` for the ordinary executable workflow.
- Internal and intermediate artifacts under `.cyrastra/`.
- An explicit full-rebuild path.

These are project requirements and planned behavior, not a claim that the build system is implemented.

### 4.7 A broader application toolchain

The project also documents a GUI and application ecosystem, including a GUI framework, declarative `.cyui` markup, `.cystyle`, and a visual GUI Designer.

These components extend the intended scope of Cyrastra, but should not distract from the prerequisite work on language semantics, compiler correctness, runtime, ABI, and a working compiler.

## 5. What Cyrastra is — and is not

Cyrastra is intended to be:

- A general-purpose, performance-first language.
- Statically typed by default, with inference where appropriate.
- Designed around explicit memory and execution semantics.
- Readable without hiding important operational costs.
- Capable of low-level work through explicit interfaces and safety boundaries.
- Interoperable through documented ABI, FFI, and Bridge mechanisms.

Cyrastra is not, at this stage:

- A completed or production-ready compiler.
- A proven faster replacement for C, C++, or Rust.
- A guarantee of automatic conversion of arbitrary foreign-language libraries.
- A promise that every runtime or memory-management mode is available in the first implementation.
- A claim that every item in the document registry is accepted, implemented, or tested.

## 6. Positioning relative to other languages

The following comparisons describe design reference points, not a ranking.

| Language | Common design reference point | What Cyrastra seeks to learn or combine |
|---|---|---|
| C and C++ | Low-level control and native performance | Efficient native execution with a more explicit, integrated safety model |
| Rust | Ownership, borrowing, and compile-time memory safety | Strong lifetime and ownership reasoning alongside a broader planned memory model |
| Go | Straightforward development and practical concurrency | A clear task/thread distinction and accessible concurrency abstractions |
| Swift | Modern syntax and expressive abstractions | Readability and high-level ergonomics without abandoning systems-level control |
| Zig | Explicitness and low-level control | Transparent costs and clear boundaries between safe and unsafe operations |

No comparison should be presented as evidence of superiority. That requires an implemented language, a defined workload, and reproducible evaluation.

## 7. Intended users and workloads

The intended audience includes developers who need one or more of the following:

- Native performance with modern language abstractions.
- Fine-grained control over memory and execution.
- Strong compile-time guarantees.
- Readable application and systems code.
- Integration with existing native libraries and platform APIs.
- A path from small utilities to larger cross-platform software.

Potential workloads include command-line tools, native applications, services, data-processing systems, systems components, and GUI applications. Each target remains subject to platform support and implementation maturity.

## 8. How the vision should guide engineering decisions

When evaluating a language or compiler feature, ask:

1. Does it preserve or improve the ability to generate efficient native code?
2. Does it provide a clear safety contract?
3. Does it keep ordinary code readable?
4. Are its costs and runtime behavior understandable?
5. Does it fit the existing ownership, type, concurrency, ABI, and runtime model?
6. Can its behavior be tested with conformance tests?
7. Is it necessary for the core language, or can it remain an ecosystem feature?

A feature should not be added merely because another language has it. It should solve a defined problem and fit Cyrastra's overall model.

## 9. Proposed concise identity

> **Cyrastra is a general-purpose, performance-first programming language designed to bring together native execution efficiency, memory safety, readable syntax, and explicit control. It aims to make safe and efficient software development the natural path, while preserving access to low-level capabilities when they are needed.**

**Working tagline:** Performance without compromise.

**Working principle:** A programmer should control the program, not fight the language.

These formulations remain proposed until explicitly approved by the project owner.

## 10. Status and evidence policy

This document is a positioning document, not a technical specification.

Use the following distinctions across the project:

- **Documented** — described in a project document.
- **Proposed / Draft** — suggested, not yet accepted.
- **Accepted** — explicitly approved by the project owner.
- **Implemented** — present in working source code.
- **Tested** — supported by relevant tests or conformance evidence.
- **Verified** — checked against the complete authoritative source or defined validation procedure.

A feature may be documented without being accepted, implemented, tested, or verified. Do not collapse these states into a single notion of "supported."

## 11. Source alignment

This document summarizes the current project direction and should be read alongside:

- `Cyrastra_Document_Registry.md` — canonical document IDs and source/design/implementation status.
- `Cyrastra_Final_Documents.md` — consolidated technical material and known design notes.
- `RoadmapCyrastra.md` — priorities, dependencies, open issues, and implementation milestones.
- The relevant individual specifications once their authoritative source texts have been verified.

If this document conflicts with a detailed accepted specification, the conflict must be recorded and resolved through the project's architecture decision process. This document must not silently override technical specifications.
