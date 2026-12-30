# AGENTS.md — BABU-LANG

## Project purpose
BABU is a Telugu-inspired programming language that uses Telugu terminology written through Latin-script transliteration. The long-term goal is a complete, independently usable language with a runtime, standard library, CLI, editor tooling, AI-friendly documentation, BABU Studio, and eventual support for additional Indian regional languages.

BABU Studio and multilingual expansion are future goals, not current implementation priorities. The immediate priority is a reliable Telugu version of BABU.

## Required reading
Before making major changes, read:

1. `docs/LANGUAGE_SPEC.md`
2. `docs/ROADMAP.md`
3. `docs/PROJECT_CONTEXT.md`
4. `AGENTS.md`

Do not treat historical `.md` files or comments in source code as more recent than the documents above.

## Language conventions

- Use explicit data types for ordinary variable declarations.
- The agreed types are:
  - `ankhe` — integer
  - `akshar` — character
  - `padam` — string/text
  - `bagam` — decimal/floating-point
- Use `stiram` only as a modifier for immutable constants.
- The new language syntax must not support `astiram`; do not preserve it as a compatibility form. Existing examples and tests using it must eventually be migrated, and the parser must reject it once the syntax migration is implemented.
- Use `kriya` for functions, `pampu` for returns, and `chupi` for output.
- Keywords, data types, variable names, and function names use Latin-script transliteration or ordinary Latin identifiers.
- Do not require users to type Telugu script.
- Preserve Unicode in strings and output, including Telugu text.
- Preserve curly-brace blocks and semicolon-terminated ordinary statements unless the language specification is explicitly revised.

Agreed declaration examples:

```babu
padam peru = "Sai";
ankhe vayasu = 21;
bagam CGPA = 7.67;
akshar grade = 'A';

stiram ankhe MAX = 100;
stiram padam peru = "Sai";
```

## Current implementation reality

The repository currently contains a C++17 interpreter MVP in `src/main.cpp`. It does not contain a complete compiler, native-code backend, standalone runtime, package manager, LSP, editor extension, or BABU Studio.

The current implementation does not implement the agreed explicit-type syntax. It currently accepts inferred declarations using `astiram` or first assignment, and English aliases `fun` and `return`. This is implementation behavior only, not a syntax compatibility promise; the new language syntax must not support `astiram`.

Before implementing language syntax changes:

- Identify whether the change is already agreed in `docs/LANGUAGE_SPEC.md`.
- If it is unresolved, stop and ask for approval rather than inventing a final rule.
- Explain trade-offs for major parser or architecture changes.
- Do not add or retain syntax that conflicts with the specification, including `astiram` declarations.
- Prefer focused changes with tests and documentation updates.

## Coding expectations

- Keep changes consistent with the existing C++17 build unless a future approved architecture explicitly changes it.
- Avoid unnecessary dependencies.
- Preserve source-file, line, and column diagnostics where practical.
- Add or update automated tests for every language change.
- Keep documentation synchronized with implemented behavior.
- Use UTF-8-safe code paths; do not treat Telugu text as ASCII.
- Separate lexer, parser, semantic analysis, AST/IR, and runtime concerns as the architecture matures.

## Testing and validation

- Read `tests/run_tests.sh` before changing or extending tests.
- Run the smallest relevant test command after implementation changes.
- Do not claim a test passed unless it was actually executed.
- Add positive and negative tests for syntax and type behavior.
- Test Unicode strings and output explicitly.

## Documentation requirements

Update documentation whenever language syntax or semantics changes. At minimum, keep these files accurate:

- `README.md`
- `docs/LANGUAGE_SPEC.md`
- `docs/ROADMAP.md`
- `docs/PROJECT_CONTEXT.md`
- `docs/decisions.md`
- `docs/mvp-syntax.md` (implementation snapshot only; never treat it as normative)

## Features agents must not assume

Do not claim that these exist unless implementation evidence is added:

- conditions or loops
- arrays or collections
- a standard library
- modules or imports
- classes or objects
- native compilation
- standalone BABU distribution
- package manager
- VS Code extension or language server
- BABU Studio
- multilingual frontend support

## Architectural safety

Explain architectural trade-offs before major refactoring. Preserve existing behavior unless the specification and tests explicitly authorize a change.

Do not perform force pushes, destructive Git operations, or source modifications in documentation-only tasks.
