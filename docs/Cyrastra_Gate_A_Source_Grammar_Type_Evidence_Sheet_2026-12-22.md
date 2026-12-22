# Gate A Source Grammar & Type Evidence Sheet

**Date:** 2026-12-22  
**Status:** Evidence inventory — Draft / Proposed; not normative  
**Branch:** `develop`  
**Primary repository evidence:** `docs/Cyrastra_Final_Documents.md` §§3–4, 27 and 30; Source Verification Matrix; CYR-DOC-0084 v0.2; Gate A decision proposal.

## 1. Purpose

This sheet records what the currently available source archive actually says about the narrow P1-01 source subset, and what it does not establish. It is not a recovered copy of CYR-DOC-0002, 0003, 0025, 0026 or 0072. Those source records remain Unverified in the Source Verification Matrix.

The archive explicitly describes itself as a consolidated working snapshot. Its overview sections are summaries; Draft / Proposed sections are not Accepted rules. Evidence is therefore classified below rather than silently promoted.

## 2. Evidence classes

- **Overview summary:** the archive reports a language feature, but does not provide a complete normative rule or production.
- **Draft / Proposed:** a detailed candidate rule exists in the archive, but it is not approved.
- **Open / absent:** no sufficiently complete rule or production is available for this slice.
- **Downstream contract:** a frontend/IR document defines representation boundaries, not source grammar or language semantics.

## 3. Seven required grammar productions

| Required production | Available evidence | Classification | Gate A conclusion |
|---|---|---|---|
| Function declaration header | §4 lists `function` and `returns Type`; §27.6 says function examples must be reconciled with `function`, `returns`, generic parameters and where clauses. No complete ordinary function declaration production is given. | Overview summary + Draft / Proposed cross-reference | Exact production absent. |
| Parameter list and parameter declarations | No complete parameter-list production or parameter declaration grammar appears in §4 or §27. | Open / absent | Exact production absent. |
| Result type annotation | §4 lists `returns Type`; §27.3 gives a FunctionType production, not a function declaration production. | Overview summary + Draft / Proposed | Keyword is mentioned; declaration grammar and placement are not fully established. |
| Function body delimiters | §4 says braces are used; §27.1 flags ambiguity around block tail expressions and statement termination. | Overview summary + Draft / Proposed | Braces are described, but body/statement grammar is not complete. |
| Return statement/expression | §27.3 proposes `ReturnStatement = "return" [ Expression ]`; §27.2 proposes requiring explicit return for returned values while block-tail rules stabilize. | Draft / Proposed | Candidate form exists, but optional expression, unit result, and function return completeness are not accepted. |
| Direct call expression and argument list | Archive mentions functions and overload resolution by parameter types/count; no complete call-expression or argument-list production is provided in the reviewed overview/§27 excerpts. | Overview summary + Open / absent | Exact production and call-resolution semantics absent. |
| Visibility/declaration ordering | §4 lists `public`; no bounded same-file visibility or declaration-order rule is supplied. | Overview summary + Open / absent | Must be decided; do not infer whole-file forward resolution. |

### 3.1 Exact grammar conclusion

The available archive is insufficient to write valid source fixtures for the proposed first slice. In particular, do not author examples by guessing whether a function looks like `function name(...)`, where `returns Type` appears, how parameters are typed, or how a call expression is spelled.

The §27 fragments are explicitly described as normalized proposals, not a complete EBNF. They do not close ordinary function declaration, parameter-list or call-expression productions.

## 4. Type evidence for the first slice

| Type question | Available archive evidence | Status / limitation |
|---|---|---|
| Integer family | §3 overview lists Int8/16/32/64/128 and UInt8/16/32/64/128. | Overview summary only; no verified source type contract. |
| Aliases | §3 says Int=Int64, UInt=UInt64, Float=Float64, Byte=UInt8, Short=Int16, Long=Int64; it flags Long duplication with Int as requiring a decision. §30.2 repeats alias proposals. | Draft/summary evidence; alias identity and final policy not accepted. |
| Integer literal default | §3 summary says integer literals default to Int. §30.2 proposes context-directed typing where unambiguous, otherwise Int, and an error if out of range without context. | §30 is Draft / Proposed; do not treat as accepted. |
| Signed integer range | §30.2 proposes the conventional IntN range. | Draft / Proposed; no acceptance evidence. |
| Overflow | §30.3 proposes checked ordinary arithmetic but leaves runtime error/panic policy unresolved; checked/wrapping/saturating/overflowing operations are proposals. | Open; irrelevant only if arithmetic is excluded. |
| Conversion | §30.4 proposes restrictions on implicit narrowing and signedness conversions. | Proposed; no conversion should be included in the first slice. |
| Bool | §3 overview lists Bool. | No source-level representation, literal, call ABI or return contract established. Do not equate it with LLVM i1. |
| Float | §3 lists Float16/32/64; §30.5 proposes IEEE behavior but leaves edge semantics. | Exclude from first slice until source and ABI mapping are approved. |
| Unit/Void/Never | §30.7 proposes empty tuple `()` as no-value result, but says Void alias vs distinct unit type is Open; Never is Proposed. | Exclude unit/void/never results initially. |
| Source type identity | 0084 v0.2 says Typed AST records type facts but does not define canonical type identity; 0094 v0.2 is an IR type/layout draft. | Source authority remains 0025, Unverified. |

### 4.1 Scalar recommendation

Do not approve an initial scalar inventory from the archive overview alone. `Int64` is a plausible candidate because it is explicitly listed and `Int` is described as its alias, but that is not enough to settle:
- source type identity and alias normalization;
- literal typing and range;
- whether a function parameter/result can use it without arithmetic semantics;
- ABI classification under the selected Windows x64 profile;
- source-level symbol and debug representation.

GA-05 remains Open pending source-type and ABI evidence. Bool and Float should not be added merely because LLVM has convenient representations for them.

## 5. Name resolution, calls and return evidence

| Concern | Available evidence | What remains unresolved |
|---|---|---|
| Name binding | CYR-DOC-0084 v0.2 proposes that Resolved AST name occurrences carry Symbol ID references; unresolved/ambiguous names are diagnosed. | This is a downstream Draft / Proposed representation contract, not the source lookup algorithm or scope rules. |
| Overloads | §4 overview says overload resolution is by parameter types and count, not return type. | First-slice policy could exclude overloads, but exclusion must be an explicit owner decision. Full overload ranking/coercion remains open. |
| Calls | §36.2 describes a proposed name/type/overload pipeline and resolved calls. | Exact call syntax, arity rules, argument evaluation order and direct-call semantics remain unverified. |
| Return | §27.3 proposes optional return expression; §30.7 has open unit/Void and proposed Never. | Return completeness, fallthrough and result compatibility require 0026/0025 authority or new owner decisions. |
| Evaluation order | §36.3 CSI-INV-003 requires preservation of established evaluation order and side effects. | It does not establish the source order itself. Exact call-argument evaluation order remains Open. |
| Recursion/declaration order | No bounded first-slice source rule found in reviewed material. | GA-07 and GA-08 remain owner decisions. |

## 6. Consequences for the Gate A register

The evidence supports the following refinements:

1. **GA-01, GA-02, GA-03, GA-04, GA-06, GA-08, GA-10, GA-11, GA-12, GA-13, GA-15** can remain candidate owner decisions. None is automatically accepted by this evidence sheet.
2. **GA-05 (scalar type inventory)** must remain Open until source type identity and target ABI mapping are reconciled.
3. **GA-07 (whole-file declaration collection / forward calls)** is a new proposed semantic rule with no supporting source evidence; it must not be silently adopted.
4. **GA-09 (single straight-line return)** is a useful bounded candidate, but its source grammar and return semantics remain Draft / Proposed.
5. **GA-14 (symbol identity handoff)** is supported as a downstream representation requirement by 0084 v0.2, but source lookup/scope semantics remain open.
6. **GA-16 (diagnostic categories)** is an implementation proposal; exact source coordinate system and parser recovery remain open.

## 7. Next evidence work

The current repository does not contain standalone verified originals for the source authorities. The next valid evidence step is to locate/verify the underlying historical source artifacts if they remain available to the project owner. If no originals can be recovered, any replacement rules must be authored as new versioned Draft / Proposed specifications and then explicitly accepted by the owner.

Do not attempt to reconstruct missing EBNF from the short archive overview. Do not start parser implementation against guessed syntax.

## 8. Changelog

- **2026-12-22:** Initial Gate A evidence inventory from archive overview §§3–4, proposed grammar §27, proposed type resolution §30, integration audit §36, registry/source matrix and CYR-DOC-0084 v0.2. No source rule was promoted to Accepted.


## 9. Bounded source contract alternative — 2026-12-22

Added `Cyrastra_P1_01_Bounded_Source_Language_Contract_Proposal_2026-12-22.md`. It provides a syntax-neutral semantic contract for the proposed P1-01 subset and records the archive-derived candidate vocabulary without freezing concrete grammar. It does not close any of the seven missing productions: concrete function, parameter, result, body, return, call and visibility syntax remains open pending historical source recovery or explicit owner approval of new syntax. GA-05 remains blocked; no source scalar type or ABI mapping is selected. The new proposal is Draft / Proposed and must not be used as a parser implementation grammar.


## 10. Additional concrete syntax evidence — 2026-12-22

A targeted review of the surviving master archive §24.2 found the example `function identity<T>(value: T) returns T { return value }` and related generic examples. This provides partial Draft / Proposed evidence for the function introducer, parenthesized parameter list, `name: Type` parameter annotation, `returns Type` result clause, braced body and `return value` form. It does not establish a complete non-generic function production: removing `<T>` is a bounded adaptation requiring owner approval. Archive §27.3 only proposes `ReturnStatement = "return" [ Expression ]`; it does not settle whether the P1-01 return operand is mandatory.

No suitable explicit ordinary direct-call example or complete call-expression production was found in the reviewed archive. Therefore `callee(argument)` remains a candidate, not recovered grammar. Visibility/defaults and declaration ordering/forward-reference rules also remain unresolved. The seven production gaps remain open; the evidence is partial and Draft / Proposed, not normative.


## 11. Direct-call syntax reconciliation — 2026-12-22

No suitable ordinary source call example or complete direct-call grammar was found in the reviewed master archive. The generic-call issue in §27.5 concerns explicit generic arguments, not ordinary call syntax. CYR-DOC-0084 §8–9 supplies resolved-symbol/callee identity constraints; CYR-DOC-0088 §§7.1–7.2 requires preserving selected callee, argument types, evaluation order, effects/cleanup and ABI. Neither defines the source token sequence.

A new reconciliation in the bounded source contract (§16) compares three unapproved forms and recommends `callee(arg1, arg2)` only as the best-supported candidate by analogy with the evidenced parenthesized parameter clause. It proposes a narrow argument domain of parameter references, exact arity/type matching, explicit resolution/order/effect decisions and separate recursion policy. These are owner-review proposals, not accepted grammar. The direct-call production remains evidence-unverified; Gate A remains Open.


## 12. Declaration-order and name-resolution evidence — 2026-12-22

The archive's Core Semantics Integration Audit §36.2 gives the generic frontend contract Name Resolution: AST + Module Graph → Resolved AST, where each name is bound or diagnosed. CYR-DOC-0084 §8 proposes explicit declaration/Symbol ID references and distinct identities, while leaving visibility/import/namespace/module rules to other specifications. The archive's Module System summary §44 describes namespaces, imports and visibility but is Draft / Proposed and outside the one-file/no-import P1-01 slice.

No reviewed source authority establishes forward function references, recursion policy, duplicate function-name behavior or exact parameter scope rules. GA-07 already proposes whole-file declaration collection and forward calls; it remains Open. GA-08 separately proposes excluding direct and mutual recursion; it remains Proposed. If both are selected, call-graph cycle detection is required, since whole-file collection does not prevent direct, mutual or longer cycles. The bounded source contract §17 records the candidate model and tests. These are owner decisions, not historical grammar evidence.


## 13. GA-05 scalar candidate follow-up — 2026-12-22

The detailed investigation is recorded in `Cyrastra_GA05_Source_Scalar_Type_and_Windows_ABI_Investigation_2026-12-22.md`. The master archive §3 lists Int64 and describes Int = Int64; §30.2 proposes fixed-width integer ranges and aliases, but remains Draft / Proposed. CYR-DOC-0025 is still Unverified. Int64 is a plausible single-type candidate for owner review only. No type is approved. Bool must not be equated with LLVM i1, and LLVM i64 must not be treated as the source type definition. GA-05 remains Open.


## 14. GA-05 receiver specification reconciliation — 2026-12-22

The current repository editions CYR-DOC-0094 v0.2, CYR-DOC-0095 v0.2 and CYR-DOC-0074 v0.2 were reviewed directly. CYR-DOC-0094 §17 assigns source type meaning/compatibility to CYR-DOC-0025 and source-to-IR mapping to CYR-DOC-0088; its TYPE-003/005/006 and GAP-0094-01/07 remain Open. CYR-DOC-0095 §§4–7/18 separates logical signatures from ABI-lowered signatures and leaves target-specific classification open (GAP-0095-03; ABI-001/002/003/004/005/007/008/010/015/016). CYR-DOC-0074 §§11–13 keeps PPP conceptual and target classification/LLVM mapping open (SP-008/010/013/014/020/021).

The v0.2 changelogs state that original v0.1 editions are Lost — Owner Declared and these are new editions, not reconstructions. They cannot be treated as recovered source-type or ABI authority. `Int64` remains a candidate only. See `Cyrastra_GA05_Source_Scalar_Type_and_Windows_ABI_Investigation_2026-12-22.md`. GA-05 remains Open.


## 14. GA-05 Windows x64 ABI evidence refinement — 2026-12-22

Microsoft's official x64 calling-convention documentation confirms the target-side integer convention relevant to the proposed Int64-only candidate: integer arguments in the first four parameter positions use RCX/RDX/R8/R9; later arguments use the stack; scalar results fitting in 64 bits use RAX; caller shadow space is reserved for the register parameter positions. References: https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention and https://learn.microsoft.com/en-us/cpp/build/x64-software-conventions.

This is platform ABI evidence only. It does not approve Cyrastra Int64, source signedness, alias identity, Cyrastra IR Type ID, LLVM mapping or compiler-generated lowering. The master archive's Int64/Int alias evidence remains overview/Draft; CYR-DOC-0025 remains Unverified. See `Cyrastra_GA05_Source_Scalar_Type_and_Windows_ABI_Investigation_2026-12-22.md`. GA-05 remains Open.


## 15. Windows x64 Int64 ABI profile and Smart Passing boundary — 2026-12-22

The bounded profile proposal is recorded in `Cyrastra_Gate_B_Windows_x64_Int64_ABI_Profile_Proposal_2026-12-22.md`. It applies only if the owner approves the GA-05 signed-Int64 source contract and the conditional Gate B IR type profile.

Microsoft Learn confirms the platform-side rules: positional integer arguments 1–4 use RCX/RDX/R8/R9; later arguments use the stack; the caller reserves 32-byte shadow/home space; stack alignment and outgoing argument layout follow the x64 ABI; scalar results fitting in 64 bits use RAX; register preservation is defined by volatile/nonvolatile sets. This is target ABI evidence, not source type evidence.

The proposal compares three Smart Passing modes: PPP for every call; direct ABI classification for formally trivial scalar calls; and a uniform Smart Passing boundary producing a canonical identity plan. It recommends considering the uniform identity-plan option only after the owner approves plain-scalar/by-value semantics and authoritative evidence that ownership/Place/Drop transformations are not applicable. No option is selected.

GA-05, Gate A and Gate B remain Open. The platform family is accepted, but this project-specific ABI profile and the related ABI/SP decisions remain Proposed/Open. Existing LLVM fixtures remain hand-authored backend smoke tests, not compiler-generated source conformance.

## 11. Call-argument and termination evidence update — 2026-12-22

The P1-01 Call Graph, Effects and Termination Closure Audit adds the following evidence classification:

| Concern | Current evidence | Remaining closure |
|---|---|---|
| Call argument domain | Bounded source proposal requires exact arity/type, but does not close parameter-reference-only vs nested call-result arguments. | GA-06 owner choice and matching concrete argument grammar |
| Call evaluation order | CSI-INV-003 requires preservation of established order, but no verified source order is available. | Explicit rule for every admitted argument category |
| Forward calls + recursion exclusion | GA-07/GA-08 are new bounded proposals, not recovered source rules. | If both selected, reject all cycles in resolved call graph |
| Normal return | Single-return body proposed; no evidence proves all callees return normally. | Exclude or represent divergence, exception, cleanup and Drop |
| Argument/result transfer | Argument-only PPP candidate does not establish call-result or function-return transfer; SP-031 remains open. | Keep logical result and ABI return responsibilities explicit unless PPP scope is formally extended |

The narrow candidate of parameter-reference-only call arguments is a recommendation, not source evidence and not an accepted rule. Acyclicity is only one part of a bounded termination proof; it does not replace proof of effect-free, normal-returning callees and approved plain-value semantics.

No historical source record is promoted. GA-05 remains Open / blocking; Gate A remains Open. This section does not authorize concrete source fixtures or parser implementation.

## 16. Seven-production closure classification — 2026-12-22

The focused [Seven Grammar Productions Closure Audit](Cyrastra_Gate_A_Seven_Grammar_Productions_Closure_Audit_2026-12-22.md) refines the evidence classification:

- Five areas have partial archive examples/summary evidence: function declaration, parameter syntax, result annotation, body delimiters/statements and return syntax.
- Two areas remain unresolved from the reviewed archive: direct-call expression/argument-list grammar and visibility/declaration ordering.
- None of the seven has a complete concrete production.
- The syntax-neutral abstract grammar is intentionally non-parseable and leaves lexical terminals, separators, comments, whitespace, tokenization and recovery open.

This classification does not promote any archive example to normative status. The authority path remains unselected, GA-05 remains Open / blocking and no source fixtures or parser implementation are authorized.

## 17. Bounded grammar approval draft — 2026-12-22

The [P1-01 Bounded Source Grammar Approval Draft](Cyrastra_P1_01_Bounded_Source_Grammar_Approval_Draft_2026-12-22.md) consolidates a candidate EBNF for function declarations, parameters, result annotations and braced return bodies, while keeping direct-call syntax and statement termination explicitly open. It also provides the lexical-contract inventory covering encoding, BOM, newlines, byte coordinates, identifiers, keywords, trivia, punctuation, tokenization and invalid input.

The draft does not upgrade evidence strength: the five archive-backed production areas remain partial; direct-call and visibility/declaration ordering remain unresolved; none of the seven is approved as a complete production. GA-05 remains unselected/blocking. The document is an approval aid, not normative grammar or parser authorization.


## 18. GA-05 source type identity and value semantics closure — 2026-12-22

The [GA-05 Source Type Identity and Value Semantics Closure Audit](Cyrastra_GA05_Source_Type_Identity_and_Value_Semantics_Closure_Audit_2026-12-22.md) consolidates archive evidence and identifies independent owner choices for source Type identity, representation, aliases, parameter/result transfer, address observability and ownership/Drop. It confirms that platform ABI evidence cannot approve a source type and that LLVM `i64` cannot define source semantics.

The candidate signed Int64 profile remains unapproved. CYR-DOC-0025 remains Unverified; GA-05 remains Open / blocking.
