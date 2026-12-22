Contributing to Cyrastra

Thank you for your interest in contributing to Cyrastra.

Cyrastra is a public programming-language project focused on performance, safety, and a clean, readable language design.

The project has a verified Stage 0 C++20/CMake/LLVM bootstrap and foundational compiler infrastructure, but it does not yet compile Cyrastra source. Contributions must follow the documented architecture, current implementation status and development roadmap.

1. Branching Strategy

The repository uses the following branches:

- "main" — stable branch containing reviewed and accepted changes.
- "develop" — primary development branch.

New features and substantial changes should be developed in separate branches created from "develop".

2. Pull Requests

- Do not push unfinished work directly to "main".
- Submit changes to "develop" through pull requests when practical.
- Changes should be reviewed for consistency with existing specifications.
- Changes intended for a stable release should be merged from "develop" into "main" through a pull request.
- Do not merge changes that introduce unresolved architectural conflicts.

3. Commit Guidelines

Commit messages should be concise and describe the actual change.

Recommended prefixes:

- "docs:" — documentation changes.
- "feat:" — new functionality.
- "fix:" — bug fixes.
- "refactor:" — internal restructuring.
- "test:" — tests.
- "build:" — build system changes.
- "chore:" — maintenance tasks.

Examples:

- "docs: update language roadmap"
- "feat: add lexer implementation"
- "test: add parser tests"

4. Documentation

Before implementing a major architectural component:

1. Review relevant existing specifications.
2. Check dependencies, contradictions, and missing requirements.
3. Prepare a prioritized task map.
4. Define dependencies and completion criteria.
5. Begin implementation only after the design is sufficiently clear.

Document status must distinguish between:

- Proposed
- Draft
- Accepted
- Implemented
- Tested
- Needs Source Verification

A documented feature must not automatically be considered approved or implemented.

5. Code Quality

When implementation begins:

- Keep code readable and maintainable.
- Prefer clear interfaces and explicit contracts.
- Add tests for new functionality.
- Avoid introducing unnecessary dependencies.
- Document important architectural decisions.
- Do not claim that functionality works without verification.

6. Reporting Issues

Bug reports and proposals should include:

- A clear description.
- Relevant context.
- Expected behavior.
- Actual behavior, if applicable.
- Reproduction steps, when relevant.

7. Automated documentation checks

Pull requests and pushes to `develop` that change Markdown files run the `Documentation checks` GitHub Actions workflow. It validates relative local Markdown links. It does not validate language semantics, compiler behavior, external URLs, or the completeness of a specification. A passing documentation check is not architectural approval.

8. Security reports

Do not report suspected vulnerabilities in public Issues or pull requests. Follow [SECURITY.md](SECURITY.md) for private reporting guidance.

9. License

The project's license has not yet been selected. Until a license is added, do not assume that repository contents may be reused under an open-source license. Contribution and licensing terms will be clarified separately.
