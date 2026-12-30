# BABU Roadmap

This roadmap defines phased goals without imposing completion dates or claiming future work is complete.

## Phase 1 — Reliable Telugu BABU language

- Finalize syntax and semantics, including unresolved decisions documented in [LANGUAGE_SPEC.md](LANGUAGE_SPEC.md).
- Improve parser and execution architecture; introduce clear parsing, semantic analysis, and diagnostics.
- Implement explicit declarations using `ankhe`, `akshar`, `padam`, and `bagam`, with `stiram` exclusively as a constant modifier. Do not retain `astiram` support.
- Build reliable variables, constants, functions, conditions, loops, collections, and other essential constructs.
- Develop a useful standard library.
- Create meaningful sample projects and automated tests; migrate existing examples/tests from rejected legacy syntax.
- Decide the target execution architecture and runtime deliberately.

## Phase 2 — Independently usable BABU

- Standalone executable and installer.
- Runtime and standard-library distribution.
- CLI and project structure.
- VS Code extension and language server.
- Formatting, diagnostics, autocomplete, and IntelliSense.
- Documentation and examples that help AI coding assistants use BABU effectively.
- Reproducible build and release process.

## Phase 3 — BABU Studio

- Custom development environment.
- Tutorials, challenges, XP, and achievements.
- Integrated AI assistance.

BABU Studio is a later phase, not a current implementation priority.

## Phase 4 — Regional-language expansion

- Explore additional Indian-language frontends.
- Reuse a shared language engine wherever practical.
- Let users choose their preferred language frontend and editor.
- Define language-specific syntax and conformance rather than assuming other languages share Telugu syntax.

Multilingual expansion is a later phase. Telugu remains the immediate priority.

## Immediate sequence

1. Keep the approved syntax and implementation reality unambiguous in documentation.
2. Design a sound parser, AST, and semantic/type-checking architecture.
3. Implement the agreed explicit-type declaration syntax and remove rejected legacy forms.
4. Add conditions, loops, collections, and complete essential semantics with focused tests.
5. Build the standard library, CLI, and standalone distribution.
6. Add editor and AI-assistant tooling after syntax and diagnostics stabilize.
7. Consider BABU Studio and regional-language frontends only in their later phases.
