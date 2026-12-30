# BABU Project Context

## What BABU is

BABU is a Telugu-inspired programming language project. It is designed to make programming more approachable by using familiar Telugu terminology expressed in Latin-script transliteration. The goal is practical use, not Telugu script transcription or novelty imitation.

The long-term vision is a complete programming language with a runtime, standard library, CLI, editor tooling, AI-friendly documentation, BABU Studio, and eventual regional-language frontends.

## Repository purpose

This repository contains:

- language design documentation
- a C++17 interpreter MVP
- examples
- a Bash regression script
- a prebuilt Windows executable
- project vision and roadmap material

## Current reality

The implementation is experimental. It is not a production-ready language or compiler. It currently supports:

- a lexer
- a parser/evaluator
- integer and floating-point literals
- string literals and UTF-8 text
- inferred mutable variables and constants in the current MVP's legacy syntax
- arithmetic and string concatenation
- `kriya`, `pampu`, and `chupi`
- limited function argument and return checking
- source filename, line, and column diagnostics
- a one-file CLI

It does not currently support:

- conditions or loops
- collections
- comments
- input
- a standard library
- modules or imports
- classes or objects
- separate AST or semantic-analysis stages
- bytecode or native compilation
- standalone runtime distribution
- package management
- VS Code extension or language server
- BABU Studio
- other regional languages

## Agreed syntax direction

- Ordinary variables require explicit types:
  - `ankhe` — integer
  - `akshar` — character
  - `padam` — string/text
  - `bagam` — decimal/floating-point
- Variables are mutable by default.
- `stiram` is a constant modifier.
- Keywords and identifiers use Latin-script transliteration or ordinary Latin identifiers.
- Telugu script can appear in Unicode strings and output.
- Existing keywords include `kriya`, `pampu`, `chupi`, and `stiram`.
- Curly-brace blocks and semicolon-terminated ordinary statements remain the baseline pending deliberate revision.

Example:

```babu
padam peru = "Sai";
ankhe vayasu = 21;
bagam CGPA = 7.67;
akshar grade = 'A';

stiram ankhe MAX = 100;
chupi("నమస్కారం");
```

The declarations above are approved syntax examples, not claims about current interpreter support. Function-signature syntax remains unresolved.

## Current parser mismatch

The current source accepts inferred declarations, `astiram`, `fun`, and `return`. These are implementation behaviors only and are not approved syntax. The new language must not support `astiram`; existing examples and tests that use it must eventually be migrated rather than maintained through a compatibility mode. The current parser also does not yet accept the agreed explicit-type declarations or `stiram` modifier placement.

## Architecture

The current architecture is:

```text
source file
  -> lexer
  -> recursive-descent parser/evaluator
  -> variant values
  -> terminal output or diagnostics
```

There is no formal AST or separate semantic-analysis phase in the implementation.

The future architecture should be selected deliberately and may separate:

- front-end/lexing
- parsing and AST
- semantic/type analysis
- intermediate representation
- interpreter or compiler backend
- runtime and standard library
- diagnostics and tooling

## Repository structure

- `src/main.cpp` — C++17 MVP implementation
- `tests/run_tests.sh` — regression and demo script
- `examples/` — BABU sample programs
- `docs/` — specification and project documentation
- `README.md` — public project introduction
- `AGENTS.md` — instructions for future AI agents
- `GNUmakefile` — existing build and test commands
- `babu.exe` — prebuilt Windows artifact

## Decision hierarchy

Future agents should prefer:

1. `docs/LANGUAGE_SPEC.md`
2. `docs/ROADMAP.md`
3. `AGENTS.md`
4. `docs/PROJECT_CONTEXT.md`
5. historical implementation documents and source evidence

## Development priorities

1. improve parser and execution architecture
2. introduce explicit data types
3. add a formal AST and semantic analysis
4. implement conditions and loops
5. implement collections and useful standard-library behavior
6. improve tests and diagnostics
7. build standalone CLI/runtime distribution
8. add language-server and editor tooling
9. add BABU Studio after the language is reliable
10. explore multilingual expansion after the Telugu core is stable

## Agent guidance

Read `AGENTS.md` before implementation. Do not implement an unresolved feature merely because it appears in a vision or roadmap. Major architecture decisions require explanation and explicit approval.
