# CYR-DEC-SESSION-009-ENV-INPUT-001 — Admitted Environment and External-Tool Dependency Semantics

**Decision ID:** CYR-DEC-SESSION-009-ENV-INPUT-001  
**Version:** 0.1.0  
**Date:** 2026-12-25  
**Status:** Accepted — conceptual admission and reuse boundary; concrete schemas remain Open  
**Authority:** Project-owner delegated technical decision authority  
**Scope:** CYR-DOC-0086 SESSION-009; environment/external-tool inputs affecting reusable compilation results  
**Branch:** `develop`

## 1. Decision

### 1.1 Default-deny input admission

Environment and external-tool state is not an implicit compilation input.

A value or observation may affect a reusable result only if its dependency is explicitly admitted by the build/compilation contract and recorded in the result's dependency closure. Examples include:
- named environment variables and their effective values;
- explicitly selected configuration files and exact revisions;
- working-directory or path-resolution context where consumed;
- locale, timezone or clock-derived values where intentionally consumed;
- filesystem probes or discovered SDK/tool locations;
- external tool invocations and the exact outputs consumed;
- process-global or host state that a producer explicitly reads.

If a producer can be influenced by an undeclared environment value, filesystem probe, clock, locale, process-global state or external tool result, the affected result is not eligible for reusable caching. The compiler must not silently treat an untracked input as stable.

### 1.2 Admitted environment dependency record

An admitted environment dependency must conceptually identify:
- the input kind and stable key/name;
- the owning producer/task and scope;
- the effective value or immutable value revision consumed;
- provenance/source of the value;
- sensitivity classification;
- the rule/version that admitted it.

This decision does not define a concrete record schema or ID encoding. The dependency manifest must identify the value actually consumed, not merely the name of the variable or a declaration that it exists.

### 1.3 Sensitive values

Secret or sensitive values must not be copied into ordinary snapshot descriptors, diagnostics, logs, cache manifests or producer-result metadata.

If a secret value can affect semantic output or artifact bytes, the affected result is non-reusable across sessions/processes under this decision. A future secure secret-dependency protocol may define protected equality/attestation without disclosure; no such protocol is accepted here.

If a secret is present but is not consumed by a producer, it is not a dependency of that result and must not invalidate it.

### 1.4 External tools

An external-tool-derived result must declare, as applicable:
- tool identity and exact version/build;
- selected executable/provider identity;
- invocation arguments and relevant configuration;
- declared input revisions;
- exact output revision/content consumed;
- relevant environment dependencies;
- provenance and completion/failure state.

Toolchain/backend components that affect target analysis or physical output belong to TargetContextId under SESSION-008. Other external tools remain explicit producer dependencies and are not automatically folded into TargetContextId.

A tool's exit status alone is not proof that its output is complete, immutable or suitable for reuse.

## 2. Invalidation and reuse

- A changed admitted environment value invalidates only results that declare that dependency and their transitive dependents.
- A changed external-tool identity, invocation, input or consumed output invalidates the dependent result closure.
- Unrelated results whose complete dependency closure excludes the changed input must not be invalidated solely because the process environment differs.
- Unknown or undeclared dependency impact is conservative: affected results are not reusable.
- A result with a secret dependency is non-reusable across sessions/processes unless a future secure protocol explicitly authorizes it.
- Reuse validation requires producer/schema compatibility, exact subject, complete dependency closure, immutable completed publication and integrity checks; environment admission alone does not establish reuse validity.

## 3. Reproducibility boundary

Reproducibility claims are limited to declared and controlled inputs. A build that consumes untracked environment state cannot claim reproducibility or reusable-cache correctness for affected outputs.

This decision does not promise byte-identical artifacts. Deterministic compilation and final artifact reproducibility remain owned by the build/reproducibility authorities.

## 4. Explicitly Open

- Concrete environment dependency schema and ID/encoding.
- Exact allowlist syntax and configuration authority.
- Secure secret dependency protocol and protected equality/attestation.
- External tool invocation schema, sandboxing and trust policy.
- Filesystem observation capture and hermetic execution.
- Environment normalization rules for paths, locale, timezone and host-specific values.
- Cache policy and persistent/remote reuse scope.
- Reproducibility levels and artifact comparison policy (build/reproducibility authorities).
- SDK/toolchain resolution policy (toolchain/SDK authorities).

## 5. Consequences

- SESSION-009 is partially disposed for default-deny admission, explicit dependency declaration and non-reuse of affected results with undeclared inputs.
- SESSION-008 owns target/toolchain context classification; SESSION-009 owns other admitted environment and external-tool dependencies.
- Secret-dependent results are not cross-session/process reusable under the current contract.
- No sandbox, environment capture, cache, external tool runner or compiler implementation is authorized.
- Gate A and Gate B remain Open; compiler implementation progress is unchanged.

## 6. Conformance obligations

Future tests must reject:
- reusing a result whose output may have depended on undeclared environment state;
- declaring only an environment variable name while omitting the effective consumed value identity;
- storing secret values in ordinary descriptors, diagnostics, logs or cache metadata;
- cross-session/process reuse of a secret-dependent result without an approved secure protocol;
- invalidating unrelated results merely because an unused environment value changed;
- reusing external-tool output without tool identity/version, invocation, inputs and consumed output provenance;
- treating external tool success status as proof of output completeness or immutability.

## 7. Changelog

- **0.1.0 — 2026-12-25:** Accepts default-deny environment admission, explicit dependency closure, secret non-reuse and external-tool provenance semantics. Concrete schemas, sandboxing and cache implementation remain Open.
